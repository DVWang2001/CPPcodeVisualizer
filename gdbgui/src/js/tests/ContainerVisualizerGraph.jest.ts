// 真的掛載 ContainerVisualizer，驗證圖模式（@layout graph:）從容器資料一路接到畫面：
// 開了才畫圖、沒開照舊是表格、dist 變動時標出舊值、缺資料時沿用上一次的值、重新執行時清空記憶。
import React from "react";
import * as TestRenderer from "react-test-renderer";
const { act } = TestRenderer;
import ContainerVisualizer from "../ContainerVisualizer";
import { global_variable } from "../global_variable";
import { store } from "statorgfc";
import initialStoreData from "../InitialStoreData";

const g = global_variable as any;

const W = [
  ["0", "7", "9", "0", "0", "14"],
  ["7", "0", "10", "15", "0", "0"],
  ["9", "10", "0", "11", "0", "2"],
  ["0", "15", "11", "0", "6", "0"],
  ["0", "0", "0", "6", "0", "9"],
  ["14", "0", "2", "0", "9", "0"],
];
const DIST_BEFORE = ["0", "7", "9", "20", "99", "11"];
const DIST_AFTER = ["0", "7", "9", "20", "20", "11"];
const DONE = ["true", "true", "true", "false", "false", "true"];
const CONFIG = { matrix: "w", dist: "dist", done: "done", inf: 99 };

const payload = (name: string, values: any[]) => ({ name: `main::${name}`, type: "vector", isContainer: true, values });

/** 一次停駐：換上這一行抓到的容器與高亮。 */
function seed(containers: Record<string, any[]>, highlights: Record<string, any[]> = {}) {
  g.__latest_containers = new Map(Object.keys(containers).map(k => [k, payload(k, containers[k])] as [string, any]));
  g.__latest_highlights = new Map(Object.keys(highlights).map(k => [k, highlights[k]] as [string, any]));
}

let renderer: any = null;

function mount() {
  act(() => {
    renderer = TestRenderer.create(React.createElement(ContainerVisualizer as any));
  });
}
const setGraph = (enabled = true, config: any = CONFIG) =>
  act(() => {
    (window as any).gdbgui_set_graph_mode(config, enabled);
  });
const rerender = () =>
  act(() => {
    (window as any).gdbgui_request_render();
  });

function findAll(node: any, pred: (n: any) => boolean): any[] {
  const found: any[] = [];
  const walk = (n: any) => {
    if (!n || typeof n !== "object") return;
    if (Array.isArray(n)) { n.forEach(walk); return; }
    if (pred(n)) found.push(n);
    (n.children || []).forEach(walk);
  };
  walk(node);
  return found;
}
const textOf = (n: any): string => (typeof n === "string" ? n : ((n && n.children) || []).map(textOf).join(""));

/** 某個容器的那張卡片。 */
const card = (name: string) => {
  const cards = findAll(renderer.toJSON(), n => n.props && n.props["data-testid"] === `container-${name}`);
  expect(cards).toHaveLength(1);
  return cards[0];
};
const svgs = (name: string) => findAll(card(name), n => n.type === "svg");
const tableCells = (name: string) => findAll(card(name), n => n.props && n.props["data-cell"] !== undefined);
const nodeGroup = (id: number) => {
  const groups = findAll(card("w"), n => n.props && n.props["data-graph-node"] === id);
  expect(groups).toHaveLength(1);
  return groups[0];
};
const struck = () => findAll(card("w"), n => n.props && n.props.textDecoration === "line-through");

beforeAll(() => {
  // @ts-expect-error statorgfc's old declarations omit initialize.
  store.initialize({ ...initialStoreData }, { immutable: false, debounce_ms: 0 });
});

beforeEach(() => {
  g.__run_generation = 1;
});

afterEach(() => {
  if (renderer) act(() => { renderer.unmount(); });
  renderer = null;
  delete g.__line_visit_count;
});

test("開圖模式：w 畫成 svg，六個節點、距離標籤、正在鬆弛的邊是紅色粗線、節點外框用 dist 的高亮色", () => {
  // index 34 = 第 5 列第 4 欄 → 邊 4–5
  seed(
    { w: W, dist: DIST_BEFORE, done: DONE },
    { w: [{ index: 34, color: "red" }], dist: [{ index: 5, color: "lightblue" }] }
  );
  mount();
  setGraph();

  expect(svgs("w")).toHaveLength(1);
  expect(tableCells("w")).toHaveLength(0);
  expect(findAll(card("w"), n => n.props && n.props["data-graph-node"] !== undefined)).toHaveLength(6);
  expect(textOf(nodeGroup(5))).toContain("d=11");
  expect(textOf(nodeGroup(4))).toContain("d=∞");
  expect([0, 3, 4].map(i => nodeGroup(i).props["data-state"])).toEqual(["done", "tentative", "unreached"]);

  const lines = findAll(card("w"), n => n.props && n.props["data-graph-edge"] !== undefined);
  expect(lines).toHaveLength(9);
  // #b42318 = highlightColors.ts 裡 red 的框色
  const red = lines.filter(n => n.props.stroke === "#b42318");
  expect(red.map(n => n.props["data-graph-edge"])).toEqual(["4-5"]);
  const plain = lines.filter(n => n.props["data-graph-edge"] === "0-1")[0];
  expect(red[0].props.strokeWidth).toBeGreaterThan(plain.props.strokeWidth);

  // #2f7fc8 = highlightColors.ts 裡 lightblue 的框色
  expect(findAll(nodeGroup(5), n => n.type === "circle" && n.props.stroke === "#2f7fc8")).toHaveLength(1);
  expect(findAll(nodeGroup(3), n => n.type === "circle" && n.props.stroke === "#2f7fc8")).toHaveLength(0);

  // dist、done 自己的卡片照舊顯示
  card("dist");
  card("done");
});

test("沒開圖模式：w 照舊是表格，也沒有圖模式的切換鈕", () => {
  seed({ w: W, dist: DIST_BEFORE, done: DONE });
  mount();
  expect(svgs("w")).toHaveLength(0);
  expect(tableCells("w")).toHaveLength(36);
  expect(textOf(card("w"))).not.toContain("圖模式");
});

test("標題列的切換鈕可以切回表格，再切回圖", () => {
  seed({ w: W, dist: DIST_BEFORE, done: DONE });
  mount();
  setGraph();
  const toggle = () => {
    const label = findAll(card("w"), n => n.type === "label" && textOf(n).includes("圖模式"));
    expect(label).toHaveLength(1);
    return findAll(label[0], n => n.type === "input")[0];
  };
  expect(toggle().props.checked).toBe(true);
  act(() => { toggle().props.onChange(); });
  expect(svgs("w")).toHaveLength(0);
  expect(tableCells("w")).toHaveLength(36);
  expect(toggle().props.checked).toBe(false);
  act(() => { toggle().props.onChange(); });
  expect(svgs("w")).toHaveLength(1);
});

/** 跟 Actions.inferior_program_paused 一樣：停在某行，就把同一個物件裡那一行的計數加 1。 */
const stopAt = (line: number) => {
  g.__line_visit_count[line] = (g.__line_visit_count[line] || 0) + 1;
};

test("dist[4] 從 99 變 20：那次停駐標出舊值，重畫不會消失；下一次停駐只剩 d=20", () => {
  g.__line_visit_count = {};
  stopAt(36);
  seed({ w: W, dist: DIST_BEFORE, done: DONE });
  mount();
  setGraph();
  expect(struck()).toHaveLength(0);

  // 停到第 38 行：新資料到之前先用舊資料重畫一次，還沒有舊值可標
  stopAt(38);
  rerender();
  expect(struck()).toHaveLength(0);

  seed({ w: W, dist: DIST_AFTER, done: DONE });
  rerender();
  expect(struck().map(textOf)).toEqual(["∞"]);
  expect(textOf(nodeGroup(4))).toContain("d=∞ → 20");
  rerender();
  rerender();
  expect(struck().map(textOf)).toEqual(["∞"]);

  // 舊值、新值的字級跟其他節點的 d= 標籤一樣
  const sizeOf = (n: any) => n.props.fontSize;
  const plainLabel = findAll(nodeGroup(5), n => n.type === "text" && textOf(n) === "d=11")[0];
  const spans = findAll(nodeGroup(4), n => n.type === "tspan");
  expect(spans.map(textOf)).toEqual(["∞", "20"]);
  expect(spans.map(sizeOf)).toEqual([sizeOf(plainLabel), sizeOf(plainLabel)]);

  stopAt(41);
  rerender();
  expect(struck()).toHaveLength(0);
  expect(textOf(nodeGroup(4))).toContain("d=20");
  expect(textOf(nodeGroup(4))).not.toContain("→");
});

describe("作者指定座標（graphpos:）", () => {
  // 畫面 360×300，四周各留 42：x = 42 + 百分比 × 276，y = 42 + 百分比 × 216
  const POSITIONS = [
    { x: 0, y: 50 }, { x: 25, y: 0 }, { x: 50, y: 50 }, { x: 75, y: 0 }, { x: 100, y: 50 }, { x: 50, y: 100 },
  ];
  const EXPECTED = [[42, 150], [111, 42], [180, 150], [249, 42], [318, 150], [180, 258]];
  const setPositions = (positions: any[]) =>
    act(() => {
      (window as any).gdbgui_set_graph_positions("w", positions);
    });
  const centers = () =>
    [0, 1, 2, 3, 4, 5].map(i => {
      const circle = findAll(nodeGroup(i), n => n.type === "circle")[0];
      return [circle.props.cx, circle.props.cy];
    });

  test("先設座標或先開圖模式都可以，節點照作者的位置", () => {
    seed({ w: W, dist: DIST_BEFORE, done: DONE });
    mount();
    setPositions(POSITIONS);
    expect(svgs("w")).toHaveLength(0); // 只給座標不會自己開圖模式
    setGraph();
    expect(centers()).toEqual(EXPECTED);
  });

  test("只給部分節點：整組忽略，警告一次", () => {
    const warn = jest.spyOn(console, "warn").mockImplementation(() => {});
    seed({ w: W, dist: DIST_BEFORE, done: DONE });
    mount();
    setGraph();
    const auto = centers();
    setPositions(POSITIONS.slice(0, 5));
    rerender();
    expect(centers()).toEqual(auto);
    expect(warn.mock.calls.filter(c => String(c[0]).includes("graphpos"))).toHaveLength(1);
    warn.mockRestore();
  });

  test("重新執行後，這一輪剛設的座標留著；沒再設就回到自動排版", () => {
    g.__line_visit_count = {};
    seed({ w: W, dist: DIST_BEFORE, done: DONE });
    mount();
    setGraph();
    const auto = centers();
    g.__line_visit_count = {}; // 新的一輪，第一件事就是套 graphpos:
    setPositions(POSITIONS);
    expect(centers()).toEqual(EXPECTED);
    g.__line_visit_count = {}; // 再一輪，教案已經拿掉 graphpos:
    rerender();
    expect(centers()).toEqual(auto);
  });
});

test("超過 10 個節點而且沒有座標：圖下方提示用 graphpos；10 點以內不提示", () => {
  const isolated = Array.from({ length: 11 }, () => Array.from({ length: 11 }, () => "0"));
  seed({ w: W, big: isolated });
  mount();
  setGraph(true, { matrix: "w" });
  setGraph(true, { matrix: "big" });
  const hint = "點數超過 10，建議用 graphpos 指定座標";
  expect(textOf(card("big"))).toContain(hint);
  expect(textOf(card("w"))).not.toContain(hint);
});

test("這一行沒抓到 dist/done：用上一次看到的值畫，不退回表格", () => {
  seed({ w: W, dist: DIST_BEFORE, done: DONE });
  mount();
  setGraph();

  seed({ w: W });
  rerender();
  expect(svgs("w")).toHaveLength(1);
  expect(textOf(nodeGroup(5))).toContain("d=11");
  expect([0, 3, 4].map(i => nodeGroup(i).props["data-state"])).toEqual(["done", "tentative", "unreached"]);
});

test("矩陣不是方陣：退回表格、不丟例外", () => {
  seed({ w: [["0", "1", "2"], ["1", "0", "3"]], dist: DIST_BEFORE, done: DONE });
  mount();
  setGraph();
  expect(svgs("w")).toHaveLength(0);
  expect(tableCells("w")).toHaveLength(6);
});

test("另一個容器開迷宮模式仍然是迷宮，兩種模式互不干擾", () => {
  seed({ w: W, dist: DIST_BEFORE, done: DONE, maze: [["0", "1"], ["1", "0"]] });
  mount();
  setGraph();
  act(() => {
    (window as any).gdbgui_set_maze_mode("maze", true);
  });
  // MazePlugin 的格子帶 title="[列][欄] = 值"，沒有 data-cell
  expect(findAll(card("maze"), n => n.props && n.props.title === "[0][1] = 1")).toHaveLength(1);
  expect(tableCells("maze")).toHaveLength(0);
  expect(svgs("maze")).toHaveLength(0);
  expect(svgs("w")).toHaveLength(1);
});

describe("程式重新執行：上一次的 dist 記憶清空，不會拿上一輪的結果當舊值", () => {
  const showChange = () => {
    g.__line_visit_count = {};
    stopAt(36);
    seed({ w: W, dist: DIST_BEFORE, done: DONE });
    mount();
    setGraph();
    stopAt(38);
    seed({ w: W, dist: DIST_AFTER, done: DONE });
    rerender();
    expect(struck()).toHaveLength(1);
  };
  const FRESH = ["0", "99", "99", "99", "99", "99"];

  test("執行代數 __run_generation 變了", () => {
    showChange();
    g.__run_generation = 2;
    stopAt(30); // 停駐序號也往前：沒清空的話 dist 會跟上一輪比，標出舊值
    seed({ w: W, dist: FRESH, done: DONE });
    act(() => { renderer.getInstance()._pollContainers(); });
    expect(svgs("w")).toHaveLength(1);
    expect(struck()).toHaveLength(0);
    expect(textOf(nodeGroup(1))).toContain("d=∞");
  });

  // 本地引擎每次 Run 都重做交握，run_initial_commands 會清掉 __run_generation，代數可能前後
  // 兩次都一樣；__line_visit_count 每次 Run 都換成新物件，要靠它認出新的一輪。
  test("執行代數沒變、但 __line_visit_count 換了新物件", () => {
    showChange();
    g.__line_visit_count = {};
    stopAt(30);
    seed({ w: W, dist: FRESH, done: DONE });
    rerender();
    expect(svgs("w")).toHaveLength(1);
    expect(struck()).toHaveLength(0);
  });
});
