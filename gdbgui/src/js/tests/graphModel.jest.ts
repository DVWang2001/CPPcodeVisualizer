// 圖模式（@layout graph:w,dist,done,99）的純函式：token 解析與「容器值 → 圖」的換算。
// 預期值全部手算寫死，不呼叫實作來算預期值。
import {
  parseGraphToken,
  parseGraphPosToken,
  buildGraphModel,
  countCrossings,
  forceLayout,
  observeStop,
  GRAPH_VIEW_WIDTH,
  GRAPH_VIEW_HEIGHT,
} from "../graphModel";

// examples/lessons/圖論_Dijkstra最短路徑/dijkstra.cpp 的鄰接矩陣
const W = [
  [0, 7, 9, 0, 0, 14],
  [7, 0, 10, 15, 0, 0],
  [9, 10, 0, 11, 0, 2],
  [0, 15, 11, 0, 6, 0],
  [0, 0, 0, 6, 0, 9],
  [14, 0, 2, 0, 9, 0],
];
const DIST = [0, 7, 9, 20, 99, 11];
const DONE = [true, true, true, false, false, true];

const build = (input: any) => {
  const model = buildGraphModel(input);
  if (!model) throw new Error("buildGraphModel 不該回傳 null");
  return model;
};

describe("parseGraphToken", () => {
  test("完整四欄", () => {
    expect(parseGraphToken("w,dist,done,99")).toEqual({ matrix: "w", dist: "dist", done: "done", inf: 99 });
  });

  test("只有矩陣：選填欄位都是 undefined", () => {
    const cfg = parseGraphToken("w")!;
    expect(cfg.matrix).toBe("w");
    expect(cfg.dist).toBeUndefined();
    expect(cfg.done).toBeUndefined();
    expect(cfg.inf).toBeUndefined();
  });

  test("中間的選填欄位可以留空", () => {
    const cfg = parseGraphToken("w,dist,,99")!;
    expect(cfg.dist).toBe("dist");
    expect(cfg.done).toBeUndefined();
    expect(cfg.inf).toBe(99);
  });

  test.each<[string, string]>([
    ["空字串", ""],
    ["矩陣名空白", ",dist,done,99"],
    ["矩陣名只有空格", "  ,dist"],
    ["INF 不是整數（文字）", "w,dist,done,INF"],
    ["INF 不是整數（小數）", "w,dist,done,9.5"],
    ["INF 後面黏了別的字", "w,dist,done,99x"],
    ["欄位太多", "w,dist,done,99,extra"],
  ])("%s → null", (_name, val) => {
    expect(parseGraphToken(val)).toBeNull();
  });
});

describe("buildGraphModel：邊", () => {
  test("Dijkstra 教案的矩陣是無向圖，九條邊，端點與權重逐一相同", () => {
    const { edges } = build({ matrix: W });
    expect(edges.map(e => [e.a, e.b, e.weight])).toEqual([
      [0, 1, 7],
      [0, 2, 9],
      [0, 5, 14],
      [1, 2, 10],
      [1, 3, 15],
      [2, 3, 11],
      [2, 5, 2],
      [3, 4, 6],
      [4, 5, 9],
    ]);
    expect(edges.every(e => e.directed === false)).toBe(true);
    expect(edges.every(e => e.highlight === undefined)).toBe(true);
  });

  test("不對稱矩陣：每個非零格一條有向邊，對角線不算", () => {
    const { edges } = build({ matrix: [[5, 3, 0], [0, 0, 4], [8, 2, 0]] });
    expect(edges.map(e => [e.a, e.b, e.weight, e.directed])).toEqual([
      [0, 1, 3, true],
      [1, 2, 4, true],
      [2, 0, 8, true],
      [2, 1, 2, true],
    ]);
  });

  test("矩陣高亮 index 5*6+4：無向邊 4–5 有顏色，其他邊沒有", () => {
    const { edges } = build({ matrix: W, matrixHighlights: [{ index: 34, color: "red" }] });
    expect(edges.filter(e => e.highlight !== undefined).map(e => [e.a, e.b, e.highlight])).toEqual([[4, 5, "red"]]);
  });

  test("有向圖的高亮只塗那一個方向", () => {
    // index 7 = 第 2 列第 1 欄 → 2→1；反方向 1→2 不塗
    const { edges } = build({ matrix: [[0, 3, 0], [0, 0, 4], [8, 2, 0]], matrixHighlights: [{ index: 7, color: "red" }] });
    expect(edges.filter(e => e.highlight !== undefined).map(e => [e.a, e.b])).toEqual([[2, 1]]);
  });
});

describe("buildGraphModel：節點", () => {
  test("已確定、暫定、還沒碰到三種狀態與標籤", () => {
    const { nodes } = build({ matrix: W, dist: DIST, done: DONE, inf: 99 });
    expect(nodes.map(n => n.id)).toEqual([0, 1, 2, 3, 4, 5]);
    expect(nodes.map(n => n.state)).toEqual(["done", "done", "done", "tentative", "unreached", "done"]);
    expect(nodes.map(n => n.label)).toEqual(["0", "7", "9", "20", "∞", "11"]);
  });

  test("只給矩陣：節點都是中性色、沒有距離", () => {
    const { nodes } = build({ matrix: W });
    expect(nodes.map(n => n.state)).toEqual(["plain", "plain", "plain", "plain", "plain", "plain"]);
    expect(nodes.every(n => n.label === undefined)).toBe(true);
  });

  test("GDB 給的字串值跟數字值結果相同", () => {
    const { nodes, edges } = build({
      matrix: W.map(row => row.map(String)),
      dist: ["0", "7", "9", "20", "99", "11"],
      done: ["true", "true", "true", "false", "false", "true"],
      inf: 99,
    });
    expect(nodes.map(n => n.state)).toEqual(["done", "done", "done", "tentative", "unreached", "done"]);
    expect(nodes.map(n => n.label)).toEqual(["0", "7", "9", "20", "∞", "11"]);
    expect(edges).toHaveLength(9);
    expect(edges[2]).toMatchObject({ a: 0, b: 5, weight: 14, directed: false });
  });

  test("dist 高亮 index 5：只有節點 5 有外框色", () => {
    const { nodes } = build({ matrix: W, dist: DIST, inf: 99, distHighlights: [{ index: 5, color: "lightblue" }] });
    expect(nodes.map(n => n.ring)).toEqual([undefined, undefined, undefined, undefined, undefined, "lightblue"]);
  });

  test("同一格同時有預設色與指定色（{dist[u]} 和 {dist[u]:lightblue}）：用指定色", () => {
    const { nodes } = build({
      matrix: W, dist: DIST, inf: 99,
      distHighlights: [{ index: 2, color: "default" }, { index: 2, color: "lightblue" }],
    });
    expect(nodes[2].ring).toBe("lightblue");
  });

  test("上一次第 4 格是 99、這次是 20：只有節點 4 有舊標籤 ∞", () => {
    const { nodes } = build({
      matrix: W, dist: [0, 7, 9, 20, 20, 11], done: DONE, inf: 99, prevDist: ["0", "7", "9", "20", "99", "11"],
    });
    expect(nodes[4].label).toBe("20");
    expect(nodes.map(n => n.prevLabel)).toEqual([undefined, undefined, undefined, undefined, "∞", undefined]);
  });

  test("沒有設 INF 時，舊標籤照原本的數字", () => {
    const { nodes } = build({ matrix: W, dist: [0, 7, 9, 20, 20, 11], prevDist: [0, 7, 9, 20, 99, 11] });
    expect(nodes[4].prevLabel).toBe("99");
    expect(nodes[4].state).toBe("tentative");
  });
});

describe("buildGraphModel：座標", () => {
  const emptyMatrix = (n: number) => Array.from({ length: n }, () => Array.from({ length: n }, () => 0));

  // W 的九條邊
  const W_EDGES: [number, number][] = [[0, 1], [0, 2], [0, 5], [1, 2], [1, 3], [2, 3], [2, 5], [3, 4], [4, 5]];
  const xy = (input: any) => build(input).nodes.map(n => [n.x, n.y]);

  const expectReadable = (nodes: { x: number; y: number }[], r: number) => {
    expect(r).toBeGreaterThan(0);
    nodes.forEach(p => {
      expect(p.x - r).toBeGreaterThanOrEqual(0);
      expect(p.x + r).toBeLessThanOrEqual(GRAPH_VIEW_WIDTH);
      expect(p.y - r).toBeGreaterThanOrEqual(0);
      expect(p.y + r).toBeLessThanOrEqual(GRAPH_VIEW_HEIGHT);
    });
    for (let i = 0; i < nodes.length; i++) {
      for (let j = i + 1; j < nodes.length; j++) {
        expect(Math.hypot(nodes[i].x - nodes[j].x, nodes[i].y - nodes[j].y)).toBeGreaterThan(2 * r);
      }
    }
  };

  test("Dijkstra 教案的圖：0 個邊交叉，節點都在畫面內、互不重疊", () => {
    const { nodes, nodeRadius, suggestPositions } = build({ matrix: W });
    expect(countCrossings(nodes, W_EDGES)).toBe(0);
    expectReadable(nodes, nodeRadius);
    expect(suggestPositions).toBe(false);
  });

  test("同樣的輸入得到完全相同的座標（直接算兩次，不經過快取）", () => {
    expect(forceLayout(6, W_EDGES)).toEqual(forceLayout(6, W_EDGES));
  });

  test("權重、dist、done 改變時節點不動", () => {
    const heavier = W.map(row => row.map(v => v * 3));
    expect(xy({ matrix: heavier })).toEqual(xy({ matrix: W }));
    expect(xy({ matrix: W, dist: DIST, done: DONE, inf: 99 })).toEqual(xy({ matrix: W }));
  });

  test.each([1, 2, 6, 20, 40])("%d 個孤立節點：都在 viewBox 內，任兩個不重疊", n => {
    const { nodes, nodeRadius } = build({ matrix: emptyMatrix(n) });
    expect(nodes).toHaveLength(n);
    expectReadable(nodes, nodeRadius);
  });

  test("12 個節點的圖：不丟例外、在畫面內，並建議作者指定座標", () => {
    // 0–1–2–…–11–0 的環
    const ring = [
      "010000000001",
      "101000000000",
      "010100000000",
      "001010000000",
      "000101000000",
      "000010100000",
      "000001010000",
      "000000101000",
      "000000010100",
      "000000001010",
      "000000000101",
      "100000000010",
    ].map(row => row.split("").map(Number));
    const { nodes, edges, nodeRadius, suggestPositions } = build({ matrix: ring });
    expect(edges).toHaveLength(12);
    expectReadable(nodes, nodeRadius);
    expect(suggestPositions).toBe(true);
  });

  test("剛好 10 點不建議，11 點才建議；作者給了座標就不建議", () => {
    expect(build({ matrix: emptyMatrix(10) }).suggestPositions).toBe(false);
    expect(build({ matrix: emptyMatrix(11) }).suggestPositions).toBe(true);
    const positions = [0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100].map(x => ({ x, y: 50 }));
    expect(build({ matrix: emptyMatrix(11), positions }).suggestPositions).toBe(false);
  });

  test("作者座標：0–100 對應到四周留邊後的畫面，左上角是 0,0", () => {
    // 畫面 360×300，四周各留 42：x = 42 + 百分比 × 276，y = 42 + 百分比 × 216
    const positions = [{ x: 0, y: 0 }, { x: 100, y: 100 }, { x: 50, y: 50 }, { x: 25, y: 75 }];
    expect(xy({ matrix: emptyMatrix(4), positions })).toEqual([[42, 42], [318, 258], [180, 150], [111, 204]]);
  });

  test("作者座標的點數跟節點數不同：整組忽略，照力導向排", () => {
    const positions = [{ x: 0, y: 0 }, { x: 100, y: 100 }];
    expect(xy({ matrix: W, positions })).toEqual(xy({ matrix: W }));
  });
});

describe("countCrossings", () => {
  const SQUARE = [{ x: 0, y: 0 }, { x: 10, y: 0 }, { x: 10, y: 10 }, { x: 0, y: 10 }];

  test.each<[string, [number, number][], number]>([
    ["X 形（兩條對角線）", [[0, 2], [1, 3]], 1],
    ["共用端點", [[0, 1], [0, 2]], 0],
    ["平行", [[0, 1], [3, 2]], 0],
    ["正方形四邊加兩條對角線：只有對角線互相交叉", [[0, 1], [1, 2], [2, 3], [3, 0], [0, 2], [1, 3]], 1],
  ])("%s", (_name, edges, expected) => {
    expect(countCrossings(SQUARE, edges)).toBe(expected);
  });

  test("延長線會相交、但線段沒碰到：不算", () => {
    const points = [{ x: 0, y: 0 }, { x: 10, y: 0 }, { x: 5, y: 1 }, { x: 5, y: 9 }];
    expect(countCrossings(points, [[0, 1], [2, 3]])).toBe(0);
  });
});

describe("parseGraphPosToken", () => {
  test("完整：依節點編號排好，順序寫亂、有小數也可以", () => {
    expect(parseGraphPosToken("w:0=10,20;2=100,0;1=33.5,50")).toEqual({
      matrix: "w",
      positions: [{ x: 10, y: 20 }, { x: 33.5, y: 50 }, { x: 100, y: 0 }],
    });
  });

  test.each<[string, string]>([
    ["空字串", ""],
    ["沒有座標", "w"],
    ["座標是空的", "w:"],
    ["矩陣名空白", ":0=1,2"],
    ["中間缺節點 1", "w:0=1,2;2=3,4"],
    ["沒有從 0 開始", "w:1=1,2;2=3,4"],
    ["節點重複", "w:0=1,2;0=3,4"],
    ["座標大於 100", "w:0=1,101"],
    ["座標小於 0", "w:0=-1,50"],
    ["少一個數字", "w:0=1"],
    ["不是數字", "w:0=a,b"],
    ["數字後面黏了別的字", "w:0=1,2px"],
  ])("%s → null", (_name, val) => {
    expect(parseGraphPosToken(val)).toBeNull();
  });
});

describe("observeStop：上一份是「上一次停駐時看到的值」", () => {
  const BEFORE = ["0", "99"];
  const AFTER = ["0", "20"];

  test("距離改變的那次停駐有上一份；同一次停駐重算結果相同；下一次停駐就跟現在一樣", () => {
    const s1 = observeStop(undefined, 1, BEFORE);
    expect(s1.prev).toBeUndefined();

    // 剛停下來、新資料還沒到：先看到舊值，之後才換成新值
    const loading = observeStop(s1, 2, BEFORE);
    const s2 = observeStop(loading, 2, AFTER);
    expect([s2.prev, s2.values]).toEqual([["0", "99"], ["0", "20"]]);
    const again = observeStop(s2, 2, AFTER);
    expect([again.prev, again.values]).toEqual([["0", "99"], ["0", "20"]]);

    const s3 = observeStop(again, 3, AFTER);
    expect([s3.prev, s3.values]).toEqual([["0", "20"], ["0", "20"]]);
    const matrix = [[0, 1], [1, 0]];
    expect(build({ matrix, dist: s2.values, prevDist: s2.prev, inf: 99 }).nodes[1].prevLabel).toBe("∞");
    expect(build({ matrix, dist: s3.values, prevDist: s3.prev, inf: 99 }).nodes[1].prevLabel).toBeUndefined();
  });

  test("下一次停駐沒抓到這個容器：沿用值，但不再標舊值", () => {
    const s2 = observeStop(observeStop(undefined, 1, BEFORE), 2, AFTER);
    const s3 = observeStop(s2, 3, undefined);
    expect([s3.prev, s3.values]).toEqual([["0", "20"], ["0", "20"]]);
  });
});

describe("buildGraphModel：畫不出圖時回傳 null（呼叫端退回表格）", () => {
  test.each<[string, any]>([
    ["空矩陣", { matrix: [] }],
    ["不是陣列", { matrix: undefined }],
    ["一維", { matrix: [1, 2, 3] }],
    ["列數與欄數不同", { matrix: [[0, 1, 2], [1, 0, 3]] }],
    ["某一列比較短", { matrix: [[0, 1], [1]] }],
    ["格子不是數字", { matrix: [["0", "<error>"], ["1", "0"]] }],
    ["dist 長度不符", { matrix: W, dist: [0, 7, 9] }],
    ["done 長度不符", { matrix: W, dist: DIST, done: [true] }],
  ])("%s", (_name, input) => {
    expect(buildGraphModel(input)).toBeNull();
  });
});
