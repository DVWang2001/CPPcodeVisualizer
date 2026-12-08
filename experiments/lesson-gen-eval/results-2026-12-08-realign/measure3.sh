#!/bin/bash
# Thesis 4.3 after the realign fix went live (2026-12-08): live and control, 6 lessons x 3 each, in one session on
# the deployed image. The five run_eval.py variants do not use the route's fixes, so they are not re-run.
# Throwaway --rm containers; the live container is not touched.
#  1. live:    the deployed image as is, through /api/generate_lesson
#  2. control: the deployed image + lesson_gen without prompt rule 12 and with drop_prose_guides disabled
# usage: nohup bash ~/iris-a-tests/lessongen-realign/measure3.sh > /dev/null 2>&1 < /dev/null &
set -u
D=~/iris-a-tests/lessongen-realign
E=~/iris-a-tests/lesson-eval
IMG=cppcodevisualizer-gdbgui:latest
MODEL=nvidia/nemotron-3.5-super-vl-120b-a12b
echo $$ > "$D/measure3.pid"
exec >> "$D/measure3.log" 2>&1
echo "start $(date -Is) image=$IMG $(docker inspect -f '{{.Id}}' "$IMG" | cut -c8-19) model=$MODEL"
echo "live container image: $(docker inspect -f '{{.Image}}' cppcodevisualizer-gdbgui-1 | cut -c8-19), StartedAt $(docker inspect -f '{{.State.StartedAt}}' cppcodevisualizer-gdbgui-1)"
echo "lesson_gen.py in the image: $(docker run --rm --network none --entrypoint sh "$IMG" -c 'sha256sum gdbgui/server/lesson_gen.py' | cut -c1-12), tested copy: $(sha256sum "$D/files/gdbgui/server/lesson_gen.py" | cut -c1-12)"
set -a; . ~/CPPcodeVisualizer/.env; set +a
COMMON=(--rm --cpus 1 -m 800m --security-opt no-new-privileges:true
        -e LESSON_AI_API_KEY -e EVAL_OUT=/out -e PYTHONUNBUFFERED=1 -e PYTHONDONTWRITEBYTECODE=1
        -v "$HOME/iris-a-tests/lessongen-pitfalls/files/experiments/lesson-gen-eval/run_eval.py:/app/experiments_eval/run_eval.py:ro"
        -v "$E/run_route_eval.py:/app/experiments_eval/run_route_eval.py:ro"
        -v "$E/score_lesson.py:/app/scripts/score_lesson.py:ro")

mkdir -p "$D/m3-live" && chmod 777 "$D/m3-live"
docker run "${COMMON[@]}" --name lesson-eval-live -v "$D/m3-live:/out" \
  --entrypoint python "$IMG" /app/experiments_eval/run_route_eval.py --reps 3 --workers 3 --model "$MODEL"
echo "live EXIT=$? $(date -Is)"

mkdir -p "$D/m3-control" && chmod 777 "$D/m3-control"
docker run "${COMMON[@]}" --name lesson-eval-control -v "$D/m3-control:/out" \
  -v "$D/lesson_gen_before_rule12.py:/app/gdbgui/server/lesson_gen.py:ro" \
  --entrypoint python "$IMG" /app/experiments_eval/run_route_eval.py --reps 3 --workers 3 --model "$MODEL"
echo "control EXIT=$? $(date -Is)"
echo "live StartedAt after: $(docker inspect -f '{{.State.StartedAt}}' cppcodevisualizer-gdbgui-1)"
echo "EXIT=0 $(date -Is)"
