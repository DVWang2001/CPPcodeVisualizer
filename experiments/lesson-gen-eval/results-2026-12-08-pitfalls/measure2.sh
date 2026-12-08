#!/bin/bash
# Thesis 4.3 with the pitfalls list (2026-12-08), all in one session on one image.
# Image: cppcodevisualizer-gdbgui:latest = the image built from dc0c37c4 (the list is in it), switched live
# just before this run. Throwaway --rm containers; the live container is not touched.
#  1. live:     the image as is, 6 lessons x 3 through /api/generate_lesson
#  2. control:  the image + lesson_gen without prompt rule 12 and with drop_prose_guides disabled, 6 x 3
#  3. variants: all five run_eval.py variants (np/npr now use the corrected list), 6 x 2 each
#  4. the plain prompt (pitfalls=False) on the new image equals the old image's prompt
# usage: OLD_IMG=cppcodevisualizer-gdbgui:pre-deploy-<tag> nohup bash measure2.sh > /dev/null 2>&1 < /dev/null &
set -u
D=~/iris-a-tests/lessongen-pitfalls
E=~/iris-a-tests/lesson-eval
IMG=cppcodevisualizer-gdbgui:latest
OLD=${OLD_IMG:?set OLD_IMG}
MODEL=nvidia/nemotron-3.5-super-vl-120b-a12b
echo $$ > "$D/measure2.pid"
exec >> "$D/measure2.log" 2>&1
echo "start $(date -Is) image=$IMG $(docker inspect -f '{{.Id}}' "$IMG" | cut -c8-19) old=$OLD $(docker inspect -f '{{.Id}}' "$OLD" | cut -c8-19) model=$MODEL"
echo "live container image: $(docker inspect -f '{{.Image}}' cppcodevisualizer-gdbgui-1 | cut -c8-19), StartedAt $(docker inspect -f '{{.State.StartedAt}}' cppcodevisualizer-gdbgui-1)"
echo "lesson_gen.py in the image: $(docker run --rm --network none --entrypoint sh "$IMG" -c 'sha256sum gdbgui/server/lesson_gen.py' | cut -c1-12), tested copy: $(sha256sum "$D/files/gdbgui/server/lesson_gen.py" | cut -c1-12)"
set -a; . ~/CPPcodeVisualizer/.env; set +a
COMMON=(--rm --cpus 1 -m 800m --security-opt no-new-privileges:true
        -e LESSON_AI_API_KEY -e PYTHONUNBUFFERED=1 -e PYTHONDONTWRITEBYTECODE=1
        -v "$D/files/experiments/lesson-gen-eval/run_eval.py:/app/experiments_eval/run_eval.py:ro"
        -v "$E/run_route_eval.py:/app/experiments_eval/run_route_eval.py:ro"
        -v "$E/score_lesson.py:/app/scripts/score_lesson.py:ro")

mkdir -p "$D/m2-live" && chmod 777 "$D/m2-live"
docker run "${COMMON[@]}" --name lesson-eval-live -e EVAL_OUT=/out -v "$D/m2-live:/out" \
  --entrypoint python "$IMG" /app/experiments_eval/run_route_eval.py --reps 3 --workers 3 --model "$MODEL"
echo "live EXIT=$? $(date -Is)"

mkdir -p "$D/m2-control" && chmod 777 "$D/m2-control"
docker run "${COMMON[@]}" --name lesson-eval-control -e EVAL_OUT=/out -v "$D/m2-control:/out" \
  -v "$D/lesson_gen_before_rule12.py:/app/gdbgui/server/lesson_gen.py:ro" \
  --entrypoint python "$IMG" /app/experiments_eval/run_route_eval.py --reps 3 --workers 3 --model "$MODEL"
echo "control EXIT=$? $(date -Is)"

mkdir -p "$D/m2-variants" && chmod 777 "$D/m2-variants"
docker run "${COMMON[@]}" --name lesson-eval-variants -v "$D/m2-variants:/tmp/eval" \
  --entrypoint python "$IMG" /app/experiments_eval/run_eval.py baseline nothink np nr npr --reps 2 --workers 3 --model "$MODEL"
echo "variants EXIT=$? $(date -Is)"

PY='import hashlib, sys
sys.path.insert(0, "/app")
from gdbgui.server import lesson_gen as g
guide = open("/app/AUTHORING_GUIDE.md", encoding="utf-8").read()
kw = {} if sys.argv[1] == "old" else {"pitfalls": False}
m = g.build_messages(guide, "int main(){}", **kw)
print(sys.argv[1], "plain system prompt sha", hashlib.sha256(m[0]["content"].encode()).hexdigest()[:12], "guide sha", hashlib.sha256(guide.encode()).hexdigest()[:12])'
docker run --rm --network none --entrypoint python "$OLD" -c "$PY" old
docker run --rm --network none --entrypoint python "$IMG" -c "$PY" new
echo "live StartedAt after: $(docker inspect -f '{{.State.StartedAt}}' cppcodevisualizer-gdbgui-1)"
echo "EXIT=0 $(date -Is)"
