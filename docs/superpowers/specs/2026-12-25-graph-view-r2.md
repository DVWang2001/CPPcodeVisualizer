# 第二輪：力導向排版與預覽站發現的問題（2026-12-25）

第一輪（`2026-12-25-graph-view.md`）已完成：jest 53 個新測試、完整 jest、tsc、pytest 都在正式機通過。
主編接著在正式機預覽站實際開 Dijkstra 教案逐步執行，發現下列問題；使用者另外選定了排版方式。
這一輪只改第一輪的檔案（graphModel.ts、GraphView.tsx、ContainerVisualizer.tsx、SourceCode.tsx、
AUTHORING_GUIDE.md、教案 dijkstra.cpp／dijkstra.json、四個測試檔），可以新增測試檔。

## A. 預覽站實測到的兩個 bug 與根因（主編已在瀏覽器確認證據）

1. **已確定的節點不會變藍。** 執行時 `__latest_containers` 只有 `dist` 與 `w`，沒有 `done`。
   `done` 是 `std::vector<bool>`，資料結構面板讀不到它（libstdc++ 的 vector<bool> 是位元壓縮的特化，
   沒有一般的元素子節點）。主編在第 38 行看到 console：`[GI] TIMEOUT task=20 "done" line=38`。
2. **正在鬆弛的邊不會變紅。** `__latest_highlights` 在第 38 行沒有 `w` 的項目。
   根因與第 1 點相同：`VisualizerHelper.graphics_instruction` 用 `Promise.all` 等這一行全部 token，
   2D 高亮（`{w[u][v]:red}`）要等全部 token 都完成才在 `_hlStage.flush()` 一次換上（見 VisualizerHelper.js 約 1258–1282 行）。
   `{done}` 這個 token 要等大約 150 次輪詢（第 994–998 行）才逾時，學生在那之前按下一步，新任務取代舊任務，
   舊任務的 flush 就被跳過（第 1260 行的 `_graphics_task_id === myGraphicsTaskId` 判斷），所以紅邊永遠不會出現。

**這一輪的處理（主編決定的低風險做法，會告知使用者）：**
- 教案把 `std::vector<bool> done(N, false);` 改成 `std::vector<int> done(N, 0);`，`done[u] = true;` 改成 `done[u] = 1;`，
  `!done[v]` 保持不變（int 也能用）。行數不可變，輸出不可變（仍是 `0 到各點的最短距離：0 7 9 20 20 11 ` 加換行）。
  dijkstra.json 的 source_code 同步。
- **不要改 VisualizerHelper.js**（不支援 vector<bool> 是既有限制，另案處理）。
- AUTHORING_GUIDE 的 graph: 一節寫明：dist／done 必須是 `vector<int>`（或陣列），不能用 `vector<bool>`，並說明原因（讀不到，且會拖住同一行的其他高亮）。
- 測試 `tests/test_graph_lessons.py` 加一條：教案原始碼裡，`@layout graph:` 指名的三個容器都不是 `vector<bool>` 宣告。

## B. 顯示修正

3. 劃掉的舊值太小，看起來像「=」：舊值與新值的字級要和 `d=` 標籤一樣大，舊值灰色加刪除線，中間用「→」，整個標籤寫成 `d=∞ → 20`。
4. 「舊值 → 新值」只出現在**距離真的改變的那一次停駐**。下一次停駐（例如第 41 行、下一輪第 30 行）就只顯示 `d=20`。
   每次停駐的識別：`global_variable.__line_visit_count`（Actions.ts 第 124、161–163 行：每次 Run 換新物件、每停一次某行的計數加 1），
   用它所有計數的總和當作「第幾次停駐」。上一份 dist 要記成「上一次停駐時看到的 dist」，不是「上一次內容改變前的 dist」。
   同一次停駐重畫多次，結果要一樣。

## C. 排版：改用力導向（使用者選定）

使用者看過 11 種排法（`C:/碩士/研究/AI再版論文/AI再版論文簡報/最短路徑視覺化/排版比較/`）與各自最醜情況
（`.../最醜情況/`）後選定：

5. **預設：力導向（Fruchterman–Reingold）**，在 graphModel.ts 裡自己實作（不要加新的 npm 套件）：
   - 亂數用固定種子的簡單 PRNG（例如 mulberry32），同樣輸入永遠得到同樣座標。
   - 跑多個起點（建議 16 個種子，每個 300 次迭代），用「邊交叉數」挑最好的；同分時挑「最近兩點距離最大」的。
     交叉數用線段相交判斷（共用端點的邊不算）。
   - 只看圖的連線，不看權重（權重只標在邊上）。
   - 結果縮放到現有的 viewBox，四周留邊，節點不可超出畫面。
   - 同一張圖（同一個矩陣的 0／非 0 樣式）在一次執行中只算一次排版並快取；權重或 dist 改變不重算，節點不會跳動。
   - 參考數據：主編用 networkx 對這張 6 點圖跑 400 個起點，399 次 0 交叉、1 次 4 交叉；挑最好的就是 0 交叉。
6. **作者指定座標**：新 `@layout` token `graphpos:矩陣名:0=x,y;1=x,y;…`，x、y 是 0–100 的百分比座標。
   有給就完全照作者座標（不跑力導向）；格式錯就忽略並 `console.warn`，退回力導向。只給部分節點時，整個 token 忽略（不要混用）。
   跟 `graph:` 一樣立即生效，不受 `[anim]` 延後。
7. **節點超過 10 個且作者沒給座標**：圖下方顯示一行小字「點數超過 10，建議用 graphpos 指定座標」。
8. 舊的圓形排版刪掉（不保留選項）。

## D. 測試（照第一輪的位置與寫法擴充）

- graphModel.jest.ts：
  - 力導向：Dijkstra 6 點圖結果 0 交叉；同輸入兩次座標完全相同；所有節點在 viewBox 內；任兩點距離大於節點直徑。
  - 交叉數函式本身：手算的小例子（一個 X 形 = 1、共用端點 = 0、平行 = 0）。
  - 一張 10 點以上的圖（自己在測試裡寫死矩陣）：不丟例外、座標在 viewBox 內，且回傳「建議指定座標」的旗標。
  - graphpos 解析：完整、只給部分節點（忽略）、座標超出 0–100、格式錯。給了座標時 model 的節點位置照作者座標換算。
  - 舊值標示：同一次停駐重算兩次結果相同；下一次停駐（停駐序號變了、dist 沒變）prevLabel 消失。
- ContainerVisualizerGraph.jest.ts：補上停駐序號的情境（距離改變那次有劃掉值、下一次停駐沒有），graphpos 生效。
- layoutGraphToken.jest.ts：`graphpos:` 的解析與呼叫（含格式錯、[anim] 時仍立即生效）。
- test_graph_lessons.py：A 節那條 vector<bool> 檢查；預期輸出不變。

第一輪的測試若因為改了行為（圓形座標、prevLabel 規則）要改，改成新規則並在回覆中逐一列出改了哪些測試、為什麼。
其他禁止事項同第一輪（不跑 node／npm／jest／docker、不 ssh、不 commit、不碰正式站、不用 execute_code／rm／mv／cp）。
