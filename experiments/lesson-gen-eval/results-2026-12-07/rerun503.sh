#!/bin/bash
# Rerun the three runs that failed with NVIDIA 503 (infrastructure, no model output) in thesis43.sh:
# variants nr/for_1, and route-eval-before-rule12 string_1 and vector_1. Separate output dirs; merged locally.
set -u
D=~/iris-a-tests/lesson-eval
IMG=cppcodevisualizer-gdbgui:latest
MODEL=nvidia/nemotron-3.5-super-vl-120b-a12b
echo $$ > "$D/rerun503.pid"
LOG=$D/rerun503.log
{
  echo "start $(date -Is) image=$IMG $(docker inspect -f '{{.Id}}' $IMG | cut -c8-19) model=$MODEL"
  set -a; . ~/CPPcodeVisualizer/.env; set +a
  mkdir -p "$D/out-variants-rerun" "$D/out-before-rule12-rerun" && chmod 777 "$D/out-variants-rerun" "$D/out-before-rule12-rerun"
  docker run --rm --name lesson-eval-rerun1 --cpus 1 -m 800m --security-opt no-new-privileges:true \
    -e LESSON_AI_API_KEY -e PYTHONUNBUFFERED=1 -e PYTHONDONTWRITEBYTECODE=1 \
    -v "$D/run_eval.py:/app/experiments_eval/run_eval.py:ro" \
    -v "$D/score_lesson.py:/app/scripts/score_lesson.py:ro" \
    -v "$D/out-variants-rerun:/tmp/eval" \
    --entrypoint python "$IMG" /app/experiments_eval/run_eval.py nr --tasks for --reps 1 --workers 1 --model "$MODEL"
  echo "variants-rerun EXIT=$? $(date -Is)"
  docker run --rm --name lesson-eval-rerun2 --cpus 1 -m 800m --security-opt no-new-privileges:true \
    -e LESSON_AI_API_KEY -e EVAL_OUT=/out -e PYTHONUNBUFFERED=1 -e PYTHONDONTWRITEBYTECODE=1 \
    -v "$D/run_eval.py:/app/experiments_eval/run_eval.py:ro" \
    -v "$D/run_route_eval.py:/app/experiments_eval/run_route_eval.py:ro" \
    -v "$D/score_lesson.py:/app/scripts/score_lesson.py:ro" \
    -v "$D/lesson_gen_before_rule12.py:/app/gdbgui/server/lesson_gen.py:ro" \
    -v "$D/out-before-rule12-rerun:/out" \
    --entrypoint python "$IMG" /app/experiments_eval/run_route_eval.py --tasks string vector --reps 1 --workers 2 --model "$MODEL"
  echo "before-rule12-rerun EXIT=$? $(date -Is)"
  echo "EXIT=0"
} >> "$LOG" 2>&1
