#!/bin/bash
# Route eval of one NVIDIA model through the real /api/generate_lesson (Flask test client,
# throwaway DB inside a --rm container from the live image; the live container is not touched).
# usage: bash lesson_eval.sh <tag> <model> [reps] [tasks...]
set -u
TAG=$1; MODEL=$2; REPS=${3:-1}; shift 3 2>/dev/null || shift $#
TASKS=("$@")
D=~/iris-a-tests/lesson-eval
OUT=$D/out-$TAG
mkdir -p "$OUT" && chmod 777 "$OUT"
echo $$ > "$D/$TAG.pid"
LOG=$D/$TAG.log
IMG=${IMG:-cppcodevisualizer-gdbgui:latest}
{
  echo "start $(date -Is) model=$MODEL reps=$REPS tasks=${TASKS[*]:-all} image=$IMG $(docker inspect -f '{{.Id}}' "$IMG" | cut -c8-19)"
  set -a; . ~/CPPcodeVisualizer/.env; set +a
  EXTRA=()
  if [ ${#TASKS[@]} -gt 0 ]; then EXTRA=(--tasks "${TASKS[@]}"); fi
  docker run --rm --name "lesson-eval-$TAG" --cpus 1 -m 800m --security-opt no-new-privileges:true \
    -e LESSON_AI_API_KEY -e EVAL_OUT=/out -e PYTHONUNBUFFERED=1 -e PYTHONDONTWRITEBYTECODE=1 \
    -v "$D/run_eval.py:/app/experiments_eval/run_eval.py:ro" \
    -v "$D/run_route_eval.py:/app/experiments_eval/run_route_eval.py:ro" \
    -v "$D/score_lesson.py:/app/scripts/score_lesson.py:ro" \
    -v "$OUT:/out" \
    --entrypoint python "$IMG" \
    /app/experiments_eval/run_route_eval.py --reps "$REPS" --workers 3 --model "$MODEL" "${EXTRA[@]}"
  echo "EXIT=$? $(date -Is)"
} >> "$LOG" 2>&1
