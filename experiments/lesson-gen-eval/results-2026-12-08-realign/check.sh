#!/bin/bash
# realign change (2026-12-08): the route puts the source's comment and blank lines back when only those differ.
# Files under test are LF copies in $D/files; the live container is not touched.
#   red   : base image + only the new test files  -> the new tests must fail
#   green : base image + new code and tests       -> the two test files, then the full suite base vs change,
#           the replay of every saved rejected output, and a 6-run gate through the real route (live image)
# usage: nohup bash ~/iris-a-tests/lessongen-realign/check.sh red|green > /dev/null 2>&1 < /dev/null &
set -u
PHASE=${1:?red or green}
D=~/iris-a-tests/lessongen-realign
E=~/iris-a-tests/lesson-eval
MODEL=nvidia/nemotron-3.5-super-vl-120b-a12b
echo $$ > "$D/$PHASE.pid"
exec >> "$D/$PHASE.log" 2>&1
echo "== $PHASE start $(date -Is)"
echo "live StartedAt: $(docker inspect -f '{{.State.StartedAt}}' cppcodevisualizer-gdbgui-1)"
TESTS="tests/test_lesson_gen.py tests/test_generate_lesson_flow.py"
NEWTESTS=(-v "$D/files/tests/test_lesson_gen.py:/app/tests/test_lesson_gen.py:ro"
          -v "$D/files/tests/test_generate_lesson_flow.py:/app/tests/test_generate_lesson_flow.py:ro")
NEWCODE=(-v "$D/files/gdbgui/server/lesson_gen.py:/app/gdbgui/server/lesson_gen.py:ro"
         -v "$D/files/gdbgui/server/http_routes.py:/app/gdbgui/server/http_routes.py:ro")
pyt() {  # pyt OUTFILE "pytest args" [docker args...]
  local out="$1" args="$2"; shift 2
  local t1; t1=$(date +%s)
  docker run --rm --network none --cpus 2 -m 2g "$@" iris-preview:pyt sh -c "cd /app && python -m pytest -q -p no:cacheprovider -rf $args" > "$out" 2>&1
  echo "$(basename "$out"): rc=$? in $(( $(date +%s) - t1 )) s | $(tail -1 "$out")"
}

if [ "$PHASE" = red ]; then
  cd ~/iris-preview || { echo "EXIT=4"; exit 4; }
  if [ -n "$(git status --short)" ]; then git status --short; echo "EXIT=5"; exit 5; fi
  git -C ~/CPPcodeVisualizer fetch -q origin
  git checkout -q --detach "$(cat "$D/BASE")" || { echo "EXIT=6"; exit 6; }
  echo "worktree at $(git rev-parse --short HEAD), status: '$(git status --short)'"
  t0=$(date +%s)
  docker build -q -f Dockerfile.gdbgui --target test -t iris-preview:pyt-base . > /dev/null || { echo "EXIT=8"; exit 8; }
  printf 'FROM iris-preview:pyt-base\nRUN pip install -q pytest\n' | docker build -q -t iris-preview:pyt - > /dev/null || { echo "EXIT=8"; exit 8; }
  echo "images built in $(( $(date +%s) - t0 )) s"
  pyt "$D/red.txt" "$TESTS" "${NEWTESTS[@]}"
  echo "== failing tests (expected: the 5 new ones)"; grep '^FAILED' "$D/red.txt" | cut -c1-160
  echo "EXIT=0 $(date -Is)"
  exit 0
fi

pyt "$D/green.txt" "$TESTS" "${NEWTESTS[@]}" "${NEWCODE[@]}"
pyt "$D/py-base.txt" "tests"
pyt "$D/py-new.txt" "tests" "${NEWTESTS[@]}" "${NEWCODE[@]}"
grep '^FAILED' "$D/py-base.txt" | sort > "$D/py-base-failed.txt"
grep '^FAILED' "$D/py-new.txt" | sort > "$D/py-new-failed.txt"
echo "FAILED lines: base $(wc -l < "$D/py-base-failed.txt"), new $(wc -l < "$D/py-new-failed.txt")"
echo "== only with the change:"; comm -13 "$D/py-base-failed.txt" "$D/py-new-failed.txt"
echo "== replay of the saved rejected outputs with the new lesson_gen.py"
docker run --rm --network none "${NEWCODE[@]}" -v "$D/replay_rejections.py:/tmp/replay.py:ro" iris-preview:pyt \
  sh -c 'cd /app && python /tmp/replay.py' > "$D/replay.txt" 2>&1
echo "replay rc=$? | $(tail -1 "$D/replay.txt")"
docker rmi iris-preview:pyt iris-preview:pyt-base > /dev/null 2>&1
echo "== gate: 6 lessons x 1 through /api/generate_lesson (live image + the changed lesson_gen.py and http_routes.py)"
set -a; . ~/CPPcodeVisualizer/.env; set +a
mkdir -p "$D/out-gate" && chmod 777 "$D/out-gate"
t2=$(date +%s)
docker run --rm --name lesson-eval-gate --cpus 1 -m 800m --security-opt no-new-privileges:true \
  -e LESSON_AI_API_KEY -e EVAL_OUT=/out -e PYTHONUNBUFFERED=1 -e PYTHONDONTWRITEBYTECODE=1 \
  -v "$E/run_eval.py:/app/experiments_eval/run_eval.py:ro" \
  -v "$E/run_route_eval.py:/app/experiments_eval/run_route_eval.py:ro" \
  -v "$E/score_lesson.py:/app/scripts/score_lesson.py:ro" \
  "${NEWCODE[@]}" -v "$D/out-gate:/out" \
  --entrypoint python cppcodevisualizer-gdbgui:latest \
  /app/experiments_eval/run_route_eval.py --reps 1 --workers 3 --model "$MODEL"
echo "gate rc=$? in $(( $(date +%s) - t2 )) s"
echo "live StartedAt: $(docker inspect -f '{{.State.StartedAt}}' cppcodevisualizer-gdbgui-1)"
echo "EXIT=0 $(date -Is)"
