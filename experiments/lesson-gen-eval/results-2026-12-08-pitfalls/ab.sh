#!/bin/bash
# A/B before deploying the pitfalls list (2026-12-08): the gate had 2 of 6 outputs rejected (changed lines).
# Same live image, same hour: "without" = the image as is (current live prompt), "with" = + the changed lesson_gen.py.
# 6 lessons x 3 each through /api/generate_lesson; throwaway containers, the live container is not touched.
set -u
D=~/iris-a-tests/lessongen-pitfalls
E=~/iris-a-tests/lesson-eval
IMG=cppcodevisualizer-gdbgui:latest
MODEL=nvidia/nemotron-3.5-super-vl-120b-a12b
echo $$ > "$D/ab.pid"
exec >> "$D/ab.log" 2>&1
echo "start $(date -Is) image=$IMG $(docker inspect -f '{{.Id}}' "$IMG" | cut -c8-19) model=$MODEL"
set -a; . ~/CPPcodeVisualizer/.env; set +a
COMMON=(--rm --cpus 1 -m 800m --security-opt no-new-privileges:true
        -e LESSON_AI_API_KEY -e EVAL_OUT=/out -e PYTHONUNBUFFERED=1 -e PYTHONDONTWRITEBYTECODE=1
        -v "$E/run_route_eval.py:/app/experiments_eval/run_route_eval.py:ro"
        -v "$E/score_lesson.py:/app/scripts/score_lesson.py:ro")
for arm in without with; do
  OUT="$D/out-ab-$arm"; mkdir -p "$OUT" && chmod 777 "$OUT"
  EXTRA=(-v "$E/run_eval.py:/app/experiments_eval/run_eval.py:ro")
  if [ "$arm" = with ]; then
    EXTRA=(-v "$D/files/experiments/lesson-gen-eval/run_eval.py:/app/experiments_eval/run_eval.py:ro"
           -v "$D/files/gdbgui/server/lesson_gen.py:/app/gdbgui/server/lesson_gen.py:ro")
  fi
  docker run "${COMMON[@]}" "${EXTRA[@]}" --name "lesson-eval-ab-$arm" -v "$OUT:/out" \
    --entrypoint python "$IMG" /app/experiments_eval/run_route_eval.py --reps 3 --workers 3 --model "$MODEL"
  echo "$arm EXIT=$? $(date -Is)"
done
echo "live StartedAt: $(docker inspect -f '{{.State.StartedAt}}' cppcodevisualizer-gdbgui-1)"
echo "EXIT=0 $(date -Is)"
