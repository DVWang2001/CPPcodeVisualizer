# 說明註解與空行依原始碼排回（2026-12-08）

上線的 AI 生成教案路由多了一步：`lesson_gen.realign_comment_lines`（commit `e9508db2`）。模型輸出的程式碼行若與原始碼內容、順序都相同，只有說明註解或空行對不上，伺服器就以原始碼為準排回。說明註解與空行用原始碼的；每個程式碼行用模型輸出的那一行，連同它的 `//@`。程式碼行只要有一行不同（改寫、合併、增刪、換順序），就原樣交回，仍由 `code_unchanged` 拒絕。已經通過 `code_unchanged` 的輸出不會被改動。路由在兩輪輸出都先跑 `restore_dropped_comments`，再跑這一步；有改回時，警告寫「模型改動或移動了 N 行 // 註解或空行，已改回原樣」。原本刪行的警告不變。

起因：`../results-2026-12-08-pitfalls` 被拒絕的輸出，凡是遞迴題，全都是模型把 `#include` 搬到開頭的 `// 教案：…` 說明前面。行數沒變，第 1 行對不上，修正一輪仍是如此。`restore_dropped_comments` 只補被刪的行，補不回來。

模型一律是 `nvidia/nemotron-3.5-super-vl-120b-a12b`，全部在 lab-david 的拋棄式容器裡跑，沒有動到上線中的容器。

## 部署前（`check.sh`）

| 步驟 | 結果 | 紀錄 |
|---|---|---|
| RED：只換新測試、程式不變 | 新加的 5 個測試全部失敗：4 個是函式不存在，1 個路由測試被拒絕（「模型修改了第 1 行」），其餘 49 個通過 | `red.log`、`red.txt` |
| GREEN：兩個測試檔 | 54 個全部通過 | `green.txt` |
| 全部 Python 測試 | 基準 477 通過、1 失敗；改動後 482 通過、同一個失敗（`test_routes_swap` 的分頁測試，基準也失敗） | `py-*.txt` |
| 重放已存的被拒輸出 | 18 次被拒中，9 次現在可通過 `code_unchanged`，全是上述的搬動。其餘 9 次是模型真的改了程式碼：把兩行併成一行、把 `return true;` 改成 `int result = true; return result;`、刪掉一個 `}`、增減程式行 | `replay_rejections.py`、`replay.txt` |
| 經實際路由跑 6 份（當時上線映像 + 改動的檔案） | 6/6 通過 G | `out-gate/` |

## 部署

05:15 UTC `prepare`：備份標籤 `pre-deploy-20261208-0514` 指向 `c9422060d661`，建出新映像 `1f7279638976`。05:16 UTC `switch`：當時 0 人在線，重建後 1677 ms 回 200。`verify` 通過。備份保留最新兩份（`c9422060d661`、`8a39d588649b`），刪除 `fff03ef6eff4`。

## 論文 4.3 重測（部署後，`measure3.sh`，05:16–05:18 UTC）

| 項目 | 對照組（拿掉提示規則 12 與只有 main 時移除 @guide） | 上線版 |
|---|---|---|
| 通過 G | 18/18 | 18/18 |
| S 平均（樣本標準差） | 77.6（10.2） | 81.1（12.5） |
| 免修正／需修正一輪／有警告 | 9/9/4 | 12/6/6 |
| 純敘述 @guide（有文字、沒有 `{…}`、不是呼叫圖標籤）／@guide 總行數 | 16/190 | 5/187 |
| 只有 main 的 for、while、dp 中的呼叫圖標籤 | 4 | 0 |
| 平均秒數 | 8 | 8 |

上線版各題三次的 S：for 80/80/80、while 90/90/90、recursion 70/80/90、vector 62/75/62、dp 100/100/100、string 70/70/70。

這一輪裡，新的一步在 5 次的第一輪輸出生效：上線版 recursion 第 1、2 次，對照組 recursion 第 2、3 次與 dp 第 1 次。這 5 次後來都因為檢查器的其他問題修正了一輪，修正後的輸出也通過，最後採用的是修正後的版本，所以最終警告裡沒有「已改回原樣」。換句話說，這一輪的 18/18 不能直接算成這個修正的效果；修正救回多少次被拒，看上面的重放（18 次中 9 次）。

變體（論文表 4-2）只用提示與修正一輪，不經過路由的程式修正，所以沒有重跑，仍用 `../results-2026-12-08-pitfalls/out-variants`。

## 檔案

- `sec43_numbers.py`：計算本頁數字，輸出存於 `sec43_numbers.out.txt`。計法同 `../results-2026-12-08-pitfalls`。
- `lesson_gen_before_rule12.py`：對照組掛入的 `lesson_gen.py`。和 `e9508db2` 的版本只差兩處：拿掉提示規則 12；`drop_prose_guides` 不移除任何行。
- `check.sh`（red／green）、`measure3.sh`、`BASE`（測試的基準 commit `caebfefc`）。
- `out-*/`：逐份 `.json`、`.cpp`、`.events.ndjson`、`summary.json`。`.json` 與 `.cpp` 被 `.gitignore` 排除，用 `git add -f` 加入。
