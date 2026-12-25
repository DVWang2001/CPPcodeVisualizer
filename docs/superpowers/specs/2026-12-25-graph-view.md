# 規格：資料結構面板的「圖上著色」模式（graph view）

狀態：待實作（2026-12-25，使用者指定方法 1「圖上著色」）。設計示意圖：
`C:/碩士/研究/AI再版論文/AI再版論文簡報/最短路徑視覺化/方法1.png`（只是示意，不是 IRIS 截圖）。

## 0. 目標

Dijkstra 教案（`examples/lessons/圖論_Dijkstra最短路徑/dijkstra.cpp`）目前只能把鄰接矩陣 `w` 畫成表格。
要讓資料結構視覺化面板把鄰接矩陣畫成「圖」：

- 節點三種狀態：已確定（藍）、暫定＝有距離但還沒確定（黃）、還沒碰到＝距離是 INF（灰、虛線框）。
- 每個節點旁邊標距離 `d=11`；INF 顯示 `∞`。
- 距離跟上一次停駐不同時，標成 `99 → 20`（舊值劃掉、新值紅字），讓學生看到「鬆弛」改了哪一格。
- 正在鬆弛的那條邊畫紅色粗線；剛確定的節點加紅色外框。

IRIS 顯示的是「這一行執行後」的狀態（不是 GDB 的執行前），所以停在第 38 行 `dist[v] = ...` 時
dist 已經是新值，舊值要靠元件自己記住上一次看到的 dist。

## 1. 教案作者的寫法（新 `@layout` token）

```
@layout graph:w,dist,done,99
```

- 第 1 個名稱（必填）：鄰接矩陣容器（二維、方陣）。`0` 表示沒有邊，對角線忽略。
- 第 2 個（選填）：距離容器（一維，長度 = 節點數）。
- 第 3 個（選填）：確定與否容器（一維 bool，`true`/`1` = 已確定）。
- 第 4 個（選填）：INF 的數值；距離等於它時顯示 `∞`，節點狀態為「還沒碰到」。
- 只寫 `graph:w` 也要能畫（節點全部用中性色、不標距離）。
- 格式錯（例如矩陣名空白、第 4 個不是整數）→ 忽略這個 token，`console.warn`，不要丟例外。
- 它是「設定/面板切換」類 token，跟 `maze:`、`bst:` 一樣立即生效，不受 `[anim]` 延後。

高亮沿用既有的 guide token，不另發明語法：

- `{w[u][v]:red}`：矩陣格 (u,v) 的高亮 → 圖上 u–v 這條邊塗這個顏色（無向圖時 (v,u) 也算同一條邊）。
- `{dist[u]:lightblue}`：距離容器第 u 格的高亮 → 節點 u 的外框塗這個顏色。
- 顏色一律經過既有 `highlightColors.ts` 的 `highlightStyle()`，不要自訂色票。

## 2. 架構（照既有 maze 模式的路子）

既有做法可以參考：
- `gdbgui/src/js/SourceCode.tsx` 約 1222–1238 行：`maze:` / `bst:` 在 `applyLayout` 呼叫 `window.gdbgui_set_maze_mode` / `gdbgui_set_bst_mode`。
- `gdbgui/src/js/ContainerVisualizer.tsx`：`state.mazeMode`、`gdbgui_set_maze_mode`（約 278 行）、
  `renderContainerShape`（約 557 行）依模式交給 plugin 畫；`render()` 讀
  `global_variable.__latest_containers`（名稱 → {type, values}）與 `__latest_highlights`
  （名稱 → [{index, color}]，二維容器的 index = row * cols + col）。
- `MazePlugin.tsx`：二維容器的另一種畫法，可以當範本。
- `ContainerPluginRegistry.jest.ts` 釘住了 plugin 登錄順序，不要改登錄順序。

要新增：

1. `gdbgui/src/js/graphModel.ts`（純函式，無 React、無 store，可單元測試）
   - `parseGraphToken(val)`：把 `w,dist,done,99` 解析成 `{ matrix, dist, done, inf }`（選填欄位缺就是 undefined）；不合法回傳 null。
   - `buildGraphModel(input)`：輸入矩陣值、選填的 dist 值、done 值、inf、矩陣高亮、dist 高亮、上一次的 dist 值；輸出
     `nodes`（id、x、y、state：done / tentative / unreached / plain、label、prevLabel 或 undefined、ring 顏色或 undefined）與
     `edges`（a、b、weight、directed、highlight 顏色或 undefined）。
   - 版面：節點平均放在圓周上（節點 0 在左邊，順時針），固定的 viewBox（例如 360×300），同樣輸入一定得到同樣座標。
   - 矩陣對稱 → 無向，每條邊只出一次（a 小於 b）；不對稱 → 有向，每個非零格一條有向邊。
   - 不是方陣、空矩陣、或 dist／done 長度跟節點數不符 → 回傳 null（呼叫端就退回原本的表格畫法），不要丟例外。
   - 值可能是字串（GDB 給的是字串，例如 `"99"`、`"true"`），要自己轉數字／布林。
2. `gdbgui/src/js/GraphView.tsx`：把 model 畫成 SVG（節點圓、編號、`d=` 標籤、邊與權重、圖例三種狀態）。
   深淺色主題都要看得清楚：顏色用 CSS 變數或 `highlightStyle()`，不要寫死白底黑字。
3. `ContainerVisualizer.tsx`
   - state 加 `graphMode`：矩陣名 → 設定（parseGraphToken 的結果）。
   - `window.gdbgui_set_graph_mode(config, enabled)`；`componentWillUnmount` 若有清理其他 window 函式，照做。
   - `renderContainerShape`：二維容器且在 `graphMode` 裡 → 用 GraphView；dist/done 先從 `__latest_containers` 拿，
     拿不到就用這個元件上一次看到的值（`__latest_containers` 只含這一行 guide 有引用的容器）；model 為 null → 照舊畫表格。
   - 上一次 dist 的記憶：每次 dist 內容真的變了才更新「上一份」；程式重新執行（跟 `_lastResetRunGen` 同一套重置時機）時清空。
   - 容器標題列要有一個切換鈕（跟迷宮模式的切換一樣的樣式與位置），可以切回表格。
   - dist、done 容器本身照舊顯示，不要藏起來。
4. `SourceCode.tsx` 的 `applyLayout`：加 `graph` 分支，用 `parseGraphToken` 解析後呼叫 `gdbgui_set_graph_mode`。
5. `AUTHORING_GUIDE.md`：在 §4.6 迷宮模式後面加一節「圖模式 `graph:`」（語法、四個欄位、高亮對應、範例＝Dijkstra 教案），
   並把第 555 行那份「不受 [anim] 影響」清單補上 `graph:`。
6. 教案（`examples/lessons/圖論_Dijkstra最短路徑/`）
   - `dijkstra.cpp`：**行數不可變、既有 `{...}` token 一個都不能刪**（它們決定抓哪個容器、亮哪一格）。
     在第 30 行的註解加 `@layout open:container graph:w,dist,done,99`；第 30、34、36、38、41 行的 `@guide` 補上
     `{w}`、`{dist}`、`{done}`，讓這幾個停駐點都抓得到三個容器；第 34 行加 `{dist[u]:lightblue}`；第 38 行加
     `{w[u][v]:red}`。第 46 行原本的 `@layout sidebar:52 open:container` 保留。`@tts` 不要改。
   - 新增同資料夾的 `dijkstra.json` bundle（v2 五欄位：`version:"2.0"`、`fullname_to_render:""`、`source_code` 與 .cpp
     逐字相同、`breakpoints`＝`int main() {` 那一行、`program_input:""`），用 Python `json.dumps(ensure_ascii=False, indent=2)` 的格式。

不要動：引擎（`gdbgui/static/engine/**`）、`VisualizerHelper.js` 的 polling（不可改成 store 訂閱，見既有教訓）、
其他 plugin、其他教案、伺服器 Python、正式站教案庫。

## 3. 測試（這是「之後別人改壞這裡會被抓到」的保證）

全部放在 repo 既有的測試位置，命名清楚：

1. `gdbgui/src/js/tests/graphModel.jest.ts`（純函式）
   - parseGraphToken：完整四欄、只有矩陣、空字串、矩陣名空白、INF 不是整數 → 各自的結果。
   - 用 Dijkstra 教案的 6×6 矩陣：無向、恰好 8 條邊，權重與端點逐一比對。
   - 不對稱矩陣 → 有向邊數等於非零格數。
   - dist = [0,7,9,20,99,11]、done = [true,true,true,false,false,true]、inf=99 → 節點 0,1,2,5 是 done、3 是 tentative、4 是 unreached 且 label 為 ∞。
   - GDB 字串值（`"99"`、`"true"`、`"false"`）與數字值得到相同結果。
   - 矩陣高亮 index = 5*6+4 → 邊 4–5 有顏色；dist 高亮 index 5 → 節點 5 有 ring。
   - 上一次 dist 的第 4 格是 99、這次是 20 → 節點 4 的 prevLabel 是 ∞（或 99 依 inf 規則）、label 是 20；沒變的節點 prevLabel 為 undefined。
   - 座標：同輸入兩次結果相同；所有節點在 viewBox 內；任兩節點距離大於節點直徑。
   - 非方陣、空矩陣、dist 長度不符 → null。
2. `gdbgui/src/js/tests/ContainerVisualizerGraph.jest.ts`（真的掛載元件，寫法照 `ContainerVisualizerPop.jest.ts`）
   - 種入 w/dist/done 與高亮、呼叫 `gdbgui_set_graph_mode` → 樹裡有 svg、6 個節點、`d=11`、有一條紅色邊。
   - 沒開圖模式 → w 照舊是表格（沒有 svg），這是迴歸保護。
   - 下一次停駐 dist[4] 從 99 變 20 → 出現劃掉的舊值與新值。
   - 這一行的 `__latest_containers` 沒有 dist/done → 仍用上一次的值畫圖，不會退回表格也不會丟例外。
   - 矩陣不是方陣 → 退回表格、不丟例外。
   - 同一個元件裡另一個容器開迷宮模式仍然是迷宮（兩種模式互不干擾）。
   - 程式重新執行（照既有 reset 時機）→ 上一次 dist 記憶被清空，不會出現舊的劃掉值。
3. `applyLayout` 的 `graph:` 分支：找既有測 `applyLayout`／`@layout` token 的 jest 檔（例如 grep `gdbgui_set_maze_mode` 或 `applyLayout`），
   照它的寫法加測試：`graph:w,dist,done,99` 會用正確設定呼叫 `gdbgui_set_graph_mode`；格式錯不呼叫也不丟例外；有 `[anim]` 時仍立即生效。
   若沒有現成可掛的測試，新增 `gdbgui/src/js/tests/layoutGraphToken.jest.ts`。
4. `tests/test_graph_lessons.py`（pytest，寫法照 `tests/test_dp_course_lessons.py`，可重用它用的 `scripts/check_lesson` 與編譯方式）
   - bundle 的 `source_code` 與 `dijkstra.cpp` 逐字相同、v2 五欄位都在。
   - 編譯執行後 stdout 完全等於 `0 到各點的最短距離：0 7 9 20 20 11 \n`。
   - 原始碼裡有 `@layout` 含 `graph:w,dist,done`，且 w、dist、done 三個名稱都是程式裡真的宣告的變數。
   - 第 38 行的 guide 含 `{w[u][v]:` 高亮、第 34 行含 `{dist[u]:` 高亮（守住「改教案時把 token 刪掉」這種事故）。
   - 自動播放規則與 DP 課程測試同一套（每個 `@tts` 以 `[next]`／`[step-in]`／`[continue]` 開頭等，照 check_lesson 的檢查）。
     若既有教案本身就不符合 check_lesson 的某條規則，**不要為了過測試改教案旁白**，在回覆中列出，測試以 `xfail` 標記並寫原因。

TDD 順序：先寫測試、再實作。測試不可以寫成一定會過（不可以只檢查函式存在、不可以把預期值算自實作本身）。

## 4. 驗收（主編在正式機 lab-david 上跑，不是你）

主編會在正式機的建置映像裡跑：新測試在「沒有實作的 base」上要失敗（RED）、在你的版本上要通過（GREEN）；
完整 jest（serial）全部通過、與 base 相比沒有新的 tsc 5.4.5 錯誤；pytest 新測試通過；預覽站實際開 Dijkstra 教案看圖。
**你不能在本機跑 node、npm、npx、jest、docker，也不要 ssh 到任何主機**（使用者規定所有測試只在正式機跑）。
本機只可以用 `g++` 編譯執行 dijkstra.cpp 確認輸出，以及 `python -m py_compile` 檢查 Python 語法。
