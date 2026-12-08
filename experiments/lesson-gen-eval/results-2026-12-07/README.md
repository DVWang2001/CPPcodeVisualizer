# AI 教案生成：換掉已下架的預設模型（2026-12-07）

原預設 `deepseek-ai/deepseek-v4.1-flash` 在 2026-11-16 下架，NVIDIA 端點對它一律回 410
（`"The model 'deepseek-ai/deepseek-v4.1-flash' has reached its end of life on 2026-11-16T08:00:00Z"`）。
這一輪在正式機（lab-david）上比較 NVIDIA 目錄裡還在的模型，選出新的預設。

## 做法

1. `GET https://integrate.api.nvidia.com/v1/models`：目錄剩 32 個模型，沒有任何 deepseek。
2. 小探測（`nv_probe.py`，結果 `nvprobe.log`）：每個候選送一題一句話的中文問答，帶路由同樣的
   `chat_template_kwargs.thinking=false`，看能不能用、要多久、思考關不關得掉。
3. 端到端評測：和 2026-10-26 那輪同一支 `run_route_eval.py`（真正的 `/api/generate_lesson`、
   同樣 6 題、同一份 `scripts/score_lesson.py`），在由上線映像 `fff03ef6eff4` 開的拋棄式容器裡跑
   （`lesson_eval.sh`；`--rm`、資料庫在容器 /tmp、3 個並行），不碰上線容器與正式資料庫。
   伺服器金鑰從 `~/CPPcodeVisualizer/.env` 讀進環境變數，沒有寫進任何檔案或指令列。

## 小探測

| 模型 | 結果 |
|---|---|
| minimaxai/minimax-m3.1-flash | 503「content safety screening is temporarily unavailable」 |
| z-ai/glm-5.3-flash | 200，1.4 秒，但仍有 302 字的思考（thinking=false 無效） |
| moonshotai/kimi-k3.1-pro | 200，28.4 秒 |
| mistralai/mistral-large-4-1t-a52b | 200，171.5 秒（一句話）；太慢，沒有進端到端 |
| nvidia/nemotron-3-ultra-550b-a55b | 200，0.5 秒 |
| nvidia/nemotron-3.5-super-vl-120b-a12b | 200，0.4 秒 |
| nvidia/nemotron-3.5-lightning-30b-a3b | 200，0.4 秒 |
| thinkingmachines/inkling-2-small | 200，18.8 秒，有思考；沒有進端到端 |

## 端到端評測

| 模型（輸出資料夾） | 份數 | 回傳教案 | 通過 G | 第一次就乾淨 | S 平均 | S 標準差 | 平均秒數 | 失敗原因 |
|---|---|---|---|---|---|---|---|---|
| **nemotron-3.5-super-vl-120b-a12b**（`out-super3`） | 18 | 18 | **18** | 11 | **82.6** | 13.0 | **8** | 無 |
| 同上，改過預設的預覽映像、請求不指定模型（`out-default-preview`） | 6 | 5 | 5 | 4 | 85.0 | — | 8 | recursion 一份改了第 1 行（刪掉開頭註解），被路由拒絕 |
| nemotron-3-ultra-550b-a55b（`out-ultra3`） | 18 | 15 | 14 | 11 | 80.0 | 24.7 | 20 | 3 份改了行數被拒、1 份 G3 |
| nemotron-3-ultra-550b-a55b（`out-ultra`，第一輪） | 6 | 6 | 5 | 4 | 70.8 | 33.2 | 16 | recursion G3（停駐行缺 @tts） |
| nemotron-3.5-lightning-30b-a3b（`out-light3`） | 18 | 15 | 14 | 8 | 78.4 | 25.3 | 6 | 3 份改了行數被拒、1 份 G3 |
| kimi-k3.1-pro（`out-kimi`） | 6 | 1 | 1 | 1 | 75 | — | 19 | 5 份 503（閘道排隊逾時 15 秒） |
| glm-5.3-flash（`out-glm`） | 6 | 0 | 0 | 0 | — | — | 298 | 6 份都只有思考、沒有程式碼（路由回報「輸出額度都用在思考上」） |
| 對照：deepseek-v4.1-flash（2026-10-26，`../results-2026-10-26`） | 18 | 18 | 18 | 5 | 88.7 | 9.7 | 261 | — |

super-vl-120b 各題三次的 S：dp 100/100/100、for 90/80/80、recursion 90/90/90（三次都修一輪）、
string 70/70/70、vector 62/62/62、while 90/90/90。扣分來自 S1（for、string、while 標在不會停的行）、
S6 覆蓋率（recursion、string、vector 各漏 1–2 行）、S3（vector 與兩次 for 在 for 行引用自己的迴圈變數）
與 S4（string 讀資料的行有旁白）。

結論：預設改為 `nvidia/nemotron-3.5-super-vl-120b-a12b`。它是唯一 18/18 都回傳教案且通過 G 門檻的候選；
S 平均比 deepseek 低 6.1 分，平均耗時從 261 秒降到 8 秒。用改過預設的預覽映像（請求不帶模型，走 `DEFAULT_MODEL`）
再跑一輪，6 份中 5 份通過；recursion 那份刪掉了第 1 行註解，被路由的「程式碼不得改動」檢查拒絕，使用者會看到錯誤訊息、可以重按。
上線中的映像（`fff03ef6eff4`）不指定模型時，6 份都沒有回傳教案（看過的那一則錯誤訊息是 410；這一輪的輸出沒有保留）。

## 論文 4.3 重測（2026-12-08）

> 這一節的數據已被取代：上線版當天加上常見錯誤清單（`ca954b9c`），論文 4.3 改用 `../results-2026-12-08-pitfalls` 在部署後同一輪量到的上線版、對照組與五種變體。這一節保留，作為清單上線前的紀錄。

論文第四章 4.3 改用現行預設模型的數據。全部在 lab-david 以上線映像 `8a39d588649b`（commit `e0ad526d`）的拋棄式容器跑（`thesis43.sh`，`thesis43.log`）：

1. `out-variants/`：`run_eval.py` 五種設定（baseline、nothink、np、nr、npr），6 份 × 2 次。
2. `out-before-rule12/`：路由評測的對照組，掛入 `lesson_gen_before_rule12.py`。它與 HEAD 的 `lesson_gen.py` 只差兩處：拿掉提示規則 12，`drop_prose_guides` 不移除任何行。6 份 × 3 次。
3. 上線版沿用 `out-super3/`（2026-12-07，同一模型、同一映像流程）。

三份遇到 NVIDIA 503，沒有模型輸出：`nr/for_1`、對照組 `string_1` 與 `vector_1`。用 `rerun503.sh` 各重跑一次（`rerun503.log`），原紀錄移到各自的 `replaced_503/`。重跑後 `string_1` 在修正一輪後仍少一行，被路由拒絕；這是模型行為，計入結果。

| 項目 | 對照組（拿掉 guide 處理） | 上線版（`out-super3`） |
|---|---|---|
| 通過 G | 17/18 | 18/18 |
| S 平均（樣本標準差；失敗以 0 分計） | 74.7（22.4） | 82.6（13.4） |
| 免修正／需修正一輪／有警告 | 11/7/7（被拒的那份算需修正一輪） | 11/7/9 |
| 純敘述 guide 行／guide 總行數 | 21/180（17 份） | 14/173（18 份） |
| 只有 main 的 for、while、dp 的純敘述 guide 行 | 9 | 0 |
| 平均秒數 | 9 | 8 |

| 變體（每種 12 次） | 通過 G | S 平均（失敗以 0 分計） | 首次即通過 | 失敗的門檻 |
|---|---|---|---|---|
| baseline（保留思考） | 5 | 32.9 | 5 | G1×5（其中 4 份思考用完輸出額度、沒有程式碼）、G3×2、G4×1 |
| nothink | 4 | 26.7 | 4 | G1×7（都是行數改變）、G3×2、G4×1 |
| np | 6 | 40.0 | 6 | G1×3、G4×4 |
| nr | 5 | 34.2 | 3 | G1×7 |
| npr | 8 | 54.2 | 6 | G1×4 |

變體不含路由的 `restore_dropped_comments`。把它套在 26 份 G1 失敗的輸出上，11 份可通過 G1 的比對（`check_claims.py`）。

數字由 `sec43_numbers.py` 計算。同一程式重算 2026-10-26 的 deepseek 數據，與當時論文的數字一致（88.7／10.0、5/13/4、169/43、261 秒；修正後 88.6／10.5、3/15/3、146/16、185 秒）。上方模型比較表的「標準差」是母體標準差（super3 為 13.0），論文用樣本標準差（13.4）。

這一節的逐份 `.json`、`.cpp` 與 `summary*.json` 都被 `.gitignore` 排除；要留在 git 裡必須 `git add -f`。2026-10-26 那輪的變體逐份資料就是這樣遺失的。

## 限制

1. 同 2026-10-26 那輪：6 題、每題 3 次，S 是啟發式靜態判斷，教學品質（Q）沒有量。
2. kimi 與 glm 只跑 1 次；kimi 的結果主要反映當下的閘道負載，不是模型本身。
3. 模型目錄與限流隨時會變；換模型前先查 `/v1/models`。

## 檔案

- `lesson_eval.sh`：一個模型一次端到端評測（拋棄式容器，評測程式唯讀掛入；`IMG=` 可換映像）。
- `default-preview.log`、`out-default-preview/`：改過預設的預覽映像、請求不帶模型的那一輪。
- `nv_probe.py`、`nvprobe.log`：小探測。
- `*.log`：每次評測的起訖時間與映像；`out-*/`：`summary.json`、逐份 `.json`（分數）、`.cpp`（生成結果）、
  `.events.ndjson`（完整串流事件）。`.gitignore` 排除 `*.json` 與 `*.cpp`，所以 git 裡只有 `.events.ndjson`；
  有回傳教案的那幾份，最後一個事件含完整教案、警告與斷點，分數可以用 `scripts/score_lesson.py` 重算。
- 評測程式 `run_eval.py`、`run_route_eval.py` 與 `scripts/score_lesson.py` 用的是 commit `6020df8e` 的版本，未修改。
