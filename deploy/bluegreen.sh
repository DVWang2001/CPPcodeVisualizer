#!/usr/bin/env bash
# 正式機的無感更新（藍綠部署），架構見 docker-compose.bluegreen.yml。
#   status              目前服務的顏色、容器與進行中的課堂數
#   deploy [等待分鐘]   把 cppcodevisualizer-gdbgui:latest 換上線；有課堂進行就等下課（預設最多 90 分鐘）
#   rollback            換回上一版（另一個顏色的映像檔還在）
#   init                第一次從單一容器改成藍綠，只做一次；網站會中斷一兩秒
# 結束碼：0 完成，2 有課堂而沒有切換，3 新版啟動失敗（網站仍是舊版），4 資料庫結構有變更、需要人判斷。
set -euo pipefail
cd "$(dirname "$0")/.."
REPO=${IRIS_REPO:-cppcodevisualizer-gdbgui}
STATE=${ROUTER_STATE:-./deploy/state}
DRAIN_SECONDS=${DRAIN_SECONDS:-600}
dc() { docker compose ${IRIS_PROJECT:+-p "$IRIS_PROJECT"} -f docker-compose.bluegreen.yml "$@" 2> >(grep -v 'orphan containers' >&2); }
say() { echo "$(date '+%T') $*"; }

active() { sed -n 's/^set \$iris \(blue\|green\);$/\1/p' "$STATE/active.conf"; }
other() { [ "$1" = blue ] && echo green || echo blue; }
set_active() { echo "set \$iris $1;" > "$STATE/active.tmp"; mv "$STATE/active.tmp" "$STATE/active.conf"; }

# 進行中的課堂數；讀不到就讓腳本停下來，不當成 0。
classes() {
  dc exec -T "$1" python -c "
import sqlite3
from gdbgui.server import db
print(sqlite3.connect(str(db.db_path()), timeout=10).execute(\"SELECT count(*) FROM live_quiz_sessions WHERE state='lobby'\").fetchone()[0])" | tail -n 1
}

wait_healthy() {
  for _ in $(seq 1 60); do
    dc exec -T "$1" python -c "
import urllib.request as u
assert u.urlopen('http://127.0.0.1:5000/login', timeout=3).status == 200
assert len(u.urlopen('http://127.0.0.1:5000/static/js/main.js', timeout=10).read()) > 100000" > /dev/null 2>&1 && return 0
    sleep 1
  done
  return 1
}

migrations() { docker run --rm --network none --entrypoint sh "$1" -c 'cd gdbgui/server/migrations && sha256sum *.sql'; }

start_color() {  # 啟動並確認健康；失敗就收掉（給了第二個參數就把標籤還給那個映像檔），網站不受影響
  dc up -d --no-deps --force-recreate "$1"
  if ! wait_healthy "$1"; then
    say "$1 沒有正常啟動，網站仍是舊版："; dc logs --tail 20 "$1"; dc stop "$1"
    [ -z "${2:-}" ] || docker tag "$2" "$REPO:$1"
    exit 3
  fi
}

switch_to() {  # switch_to 新顏色 舊顏色
  set_active "$1"
  if ! dc exec -T router nginx -t 2> /dev/null; then set_active "$2"; dc stop "$1"; say "router 設定有誤，沒有切換"; exit 3; fi
  dc exec -T router nginx -s reload 2> /dev/null
  say "已切換到 $1，等 $2 把手上的請求做完"
  local start=$SECONDS
  sleep 2
  while dc top router | grep -q 'shutting down'; do
    [ $((SECONDS - start)) -lt "$DRAIN_SECONDS" ] || { say "超過 ${DRAIN_SECONDS} 秒，不再等"; break; }
    # 切換的瞬間剛好開課：老師的連線會自動換到新容器，舊容器要在 30 秒寬限期之前停掉，
    # 否則它會以為老師離開而結束課堂。
    if [ $((SECONDS - start)) -ge 5 ] && [ "$(classes "$1")" != 0 ]; then say "切換時剛好開課，提早停掉 $2"; break; fi
    sleep 1
  done
  dc stop "$2"
  say "$2 已停止（映像檔留著，可用 rollback 換回）"
}

wait_no_class() {  # wait_no_class 顏色 分鐘
  local deadline=$((SECONDS + $2 * 60)) n
  while n=$(classes "$1"); [ "$n" != 0 ]; do
    [ $SECONDS -lt $deadline ] || { say "還有 $n 堂課在進行，沒有切換"; return 1; }
    say "有 $n 堂課在進行，等下課"; sleep 30
  done
}

case "${1:-}" in
status)
  echo "服務中：$(active)"; dc ps -a --format 'table {{.Service}}\t{{.Image}}\t{{.Status}}'
  echo "進行中的課堂：$(classes "$(active)")"
  ;;
deploy)
  old=$(active); new=$(other "$old")
  if [ "$(migrations "$REPO:$old")" != "$(migrations "$REPO:latest")" ] && [ "${ALLOW_MIGRATION:-}" != 1 ]; then
    say "資料庫結構有變更。新容器一啟動就會套用，而舊版還在服務：確認舊版也能用新結構後，加 ALLOW_MIGRATION=1 再執行"; exit 4
  fi
  wait_no_class "$old" "${2:-90}" || exit 2
  previous=$(docker image inspect -f '{{.Id}}' "$REPO:$new" 2> /dev/null || true)
  docker tag "$REPO:latest" "$REPO:$new"
  start_color "$new" "$previous"
  if ! wait_no_class "$old" 0; then dc stop "$new"; exit 2; fi
  switch_to "$new" "$old"
  ;;
rollback)
  old=$(active); new=$(other "$old")
  docker image inspect "$REPO:$new" > /dev/null
  wait_no_class "$old" "${2:-90}" || exit 2
  start_color "$new"
  switch_to "$new" "$old"
  ;;
init)
  [ ! -e "$STATE/active.conf" ] || { say "已經初始化過（服務中：$(active)）"; exit 1; }
  mkdir -p "$STATE"
  docker tag "$REPO:latest" "$REPO:blue"
  start_color blue
  set_active blue
  dc create router
  # 舊的單一容器佔著 router 要用的埠：停掉它和啟動 router 之間就是最後一次中斷。
  [ -z "${LEGACY_CONTAINER:-}" ] || docker stop "$LEGACY_CONTAINER" > /dev/null
  dc start router
  say "已改成藍綠部署，服務中：blue"
  ;;
*) sed -n '2,8p' "$0"; exit 64 ;;
esac
