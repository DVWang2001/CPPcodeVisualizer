#!/bin/bash
# Thesis section 4.3 re-measured with the current default model (2026-12-08), on lab-david.
# 1. run_eval.py five variants (6 lessons x 2), 2. route eval before the guide-prose fix (6 x 3).
# Throwaway --rm containers from the live image; the live container and DB are not touched.
set -u
D=~/iris-a-tests/lesson-eval
IMG=cppcodevisualizer-gdbgui:latest
MODEL=nvidia/nemotron-3.5-super-vl-120b-a12b
echo $$ > "$D/thesis43.pid"
LOG=$D/thesis43.log
{
  echo "start $(date -Is) image=$IMG $(docker inspect -f '{{.Id}}' $IMG | cut -c8-19) model=$MODEL"
  set -a; . ~/CPPcodeVisualizer/.env; set +a
  mkdir -p "$D/out-variants" && chmod 777 "$D/out-variants"
  docker run --rm --name lesson-eval-variants --cpus 1 -m 800m --security-opt no-new-privileges:true \
    -e LESSON_AI_API_KEY -e PYTHONUNBUFFERED=1 -e PYTHONDONTWRITEBYTECODE=1 \
    -v "$D/run_eval.py:/app/experiments_eval/run_eval.py:ro" \
    -v "$D/score_lesson.py:/app/scripts/score_lesson.py:ro" \
    -v "$D/out-variants:/tmp/eval" \
    --entrypoint python "$IMG" /app/experiments_eval/run_eval.py baseline nothink np nr npr \
    --reps 2 --workers 3 --model "$MODEL"
  echo "variants EXIT=$? $(date -Is)"
  mkdir -p "$D/out-before-rule12" && chmod 777 "$D/out-before-rule12"
  docker run --rm --name lesson-eval-before --cpus 1 -m 800m --security-opt no-new-privileges:true \
    -e LESSON_AI_API_KEY -e EVAL_OUT=/out -e PYTHONUNBUFFERED=1 -e PYTHONDONTWRITEBYTECODE=1 \
    -v "$D/run_eval.py:/app/experiments_eval/run_eval.py:ro" \
    -v "$D/run_route_eval.py:/app/experiments_eval/run_route_eval.py:ro" \
    -v "$D/score_lesson.py:/app/scripts/score_lesson.py:ro" \
    -v "$D/lesson_gen_before_rule12.py:/app/gdbgui/server/lesson_gen.py:ro" \
    -v "$D/out-before-rule12:/out" \
    --entrypoint python "$IMG" /app/experiments_eval/run_route_eval.py --reps 3 --workers 3 --model "$MODEL"
  echo "before-rule12 EXIT=$? $(date -Is)"
  echo "EXIT=0"
} >> "$LOG" 2>&1
