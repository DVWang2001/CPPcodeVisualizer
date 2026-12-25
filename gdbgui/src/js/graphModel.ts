// 圖模式（@layout graph:w,dist,done,99）的純函式：不碰 React、store、window，方便單元測試。
// 畫面在 GraphView.tsx，接線在 ContainerVisualizer.tsx 與 SourceCode.tsx 的 applyLayout。

/** `graph:矩陣,距離,確定與否,INF`；後三個選填。 */
export interface GraphConfig {
  matrix: string;
  dist?: string;
  done?: string;
  inf?: number;
}

export type GraphHighlight = { index: number; color: string };

/** done 已確定／tentative 有距離但還沒確定／unreached 距離是 INF／plain 沒有給距離與確定與否。 */
export type GraphNodeState = "done" | "tentative" | "unreached" | "plain";

export interface GraphNode {
  id: number;
  x: number;
  y: number;
  state: GraphNodeState;
  /** 距離的文字（INF 是 ∞）；沒有給 dist 就是 undefined。 */
  label?: string;
  /** 上一份 dist 的文字；跟現在一樣就是 undefined。 */
  prevLabel?: string;
  /** 外框的顏色「名稱」，上色前要經過 highlightStyle()。 */
  ring?: string;
}

export interface GraphEdge {
  a: number;
  b: number;
  weight: number;
  directed: boolean;
  /** 顏色「名稱」，上色前要經過 highlightStyle()。 */
  highlight?: string;
}

export interface GraphModel {
  nodes: GraphNode[];
  edges: GraphEdge[];
  nodeRadius: number;
  /** 點太多、自動排版不容易看清楚，作者又沒給座標：建議用 graphpos。 */
  suggestPositions: boolean;
}

export interface GraphInput {
  matrix: unknown;
  dist?: unknown;
  done?: unknown;
  inf?: number;
  matrixHighlights?: GraphHighlight[];
  distHighlights?: GraphHighlight[];
  prevDist?: unknown;
  /** 作者座標；數量跟節點數不同就整組忽略。 */
  positions?: GraphPoint[];
}

export const GRAPH_VIEW_WIDTH = 360;
export const GRAPH_VIEW_HEIGHT = 300;
export const GRAPH_AUTO_LAYOUT_MAX = 10;
/** 四周留邊：節點半徑 18，加上節點上方或下方的距離標籤。 */
const MARGIN = 42;
const MAX_NODE_RADIUS = 18;
/** 作者把兩點放得很近時的下限，節點不會小到看不見。 */
const MIN_AUTHORED_RADIUS = 6;

/** 解析 graph: 後面的字串；不合法（矩陣名空白、INF 不是整數、欄位太多）回傳 null。 */
export function parseGraphToken(val: string): GraphConfig | null {
  const parts = String(val).split(",").map(s => s.trim());
  if (!parts[0] || parts.length > 4) return null;
  const infText = parts[3] || "";
  if (infText && !/^[+-]?\d+$/.test(infText)) return null;
  return {
    matrix: parts[0],
    dist: parts[1] || undefined,
    done: parts[2] || undefined,
    inf: infText ? parseInt(infText, 10) : undefined,
  };
}

/** 作者用 graphpos: 指定的座標，0–100 的百分比，左上角是 0,0。 */
export type GraphPoint = { x: number; y: number };

/** 解析 graphpos: 後面的 `矩陣名:0=x,y;1=x,y;…`；節點要從 0 開始、不缺不重複，否則回傳 null。 */
export function parseGraphPosToken(val: string): { matrix: string; positions: GraphPoint[] } | null {
  const colon = val.indexOf(":");
  const matrix = val.slice(0, Math.max(0, colon)).trim();
  if (!matrix) return null;
  const items = val.slice(colon + 1).split(";");
  const positions: GraphPoint[] = [];
  for (const item of items) {
    const hit = /^\s*(\d+)\s*=\s*(\d+(?:\.\d+)?)\s*,\s*(\d+(?:\.\d+)?)\s*$/.exec(item);
    if (!hit) return null;
    const id = Number(hit[1]);
    const x = Number(hit[2]);
    const y = Number(hit[3]);
    // id 超過項目數就一定有缺；項目數相同又不重複，就剛好是 0..n-1
    if (id >= items.length || positions[id] || x > 100 || y > 100) return null;
    positions[id] = { x, y };
  }
  return { matrix, positions };
}

/** 某個容器最近看到的值，與「上一次停駐」看到的值（標舊值用）。 */
export interface SeenValues {
  stop: number;
  values?: unknown[];
  prev?: unknown[];
}

/**
 * 每次重畫都呼叫：stop 是第幾次停駐，values 是現在抓到的值（這一行沒抓就是 undefined，沿用上一次的）。
 * 停駐序號變了才把手上的值移到 prev，所以同一次停駐重畫幾次、新資料晚一點才到，結果都一樣。
 */
export function observeStop(seen: SeenValues | undefined, stop: number, values: unknown[] | undefined): SeenValues {
  if (!seen) return { stop, values };
  return { stop, values: values || seen.values, prev: seen.stop === stop ? seen.prev : seen.values };
}

/** GDB 給的值多半是字串（"99"、"true"、double 的 "inf"）；看不懂回傳 NaN。 */
function toNumber(v: unknown): number {
  if (typeof v === "number") return v;
  if (typeof v === "boolean") return v ? 1 : 0;
  if (typeof v !== "string") return NaN;
  const s = v.trim();
  if (s === "true") return 1;
  if (s === "false") return 0;
  if (/^\+?inf(inity)?$/i.test(s)) return Infinity;
  return s === "" ? NaN : Number(s);
}

/** 長度為 n 的一維數字陣列；長度不符或有看不懂的值回傳 null。 */
function toNumbers(values: unknown, n: number): number[] | null {
  if (!Array.isArray(values) || values.length !== n) return null;
  const out = values.map(toNumber);
  return out.some(x => isNaN(x)) ? null : out;
}

/** 落在指定格子的高亮色。同一格既有預設色又有指定色時用指定色（{dist[u]} {dist[u]:lightblue}）。 */
function colorAt(highlights: GraphHighlight[] | undefined, size: number, cells: number[]): string | undefined {
  const hits = (highlights || []).filter(h => cells.indexOf(h.index < 0 ? size + h.index : h.index) >= 0);
  const named = hits.filter(h => h.color !== "default");
  const hit = named[0] || hits[0];
  return hit ? hit.color : undefined;
}

// ── 排版：力導向（Fruchterman–Reingold） ─────────────────────────────────────

type EdgePair = [number, number];

const LAYOUT_SEEDS = 16;
const LAYOUT_ITERATIONS = 300;

/** 固定種子的亂數（mulberry32），同樣的種子永遠得到同一串數字。 */
function seededRandom(seed: number): () => number {
  let s = seed | 0;
  return () => {
    s = (s + 0x6d2b79f5) | 0;
    let t = Math.imul(s ^ (s >>> 15), 1 | s);
    t = (t + Math.imul(t ^ (t >>> 7), 61 | t)) ^ t;
    return ((t ^ (t >>> 14)) >>> 0) / 4294967296;
  };
}

/** 有幾對邊互相交叉；共用端點的邊不算。 */
export function countCrossings(points: GraphPoint[], edges: EdgePair[]): number {
  // c 在直線 ab 的哪一側
  const side = (a: number, b: number, c: number) =>
    (points[b].x - points[a].x) * (points[c].y - points[a].y) -
    (points[b].y - points[a].y) * (points[c].x - points[a].x);
  let count = 0;
  for (let i = 0; i < edges.length; i++) {
    const [a, b] = edges[i];
    for (let j = i + 1; j < edges.length; j++) {
      const [c, d] = edges[j];
      if (a === c || a === d || b === c || b === d) continue;
      if (side(a, b, c) * side(a, b, d) < 0 && side(c, d, a) * side(c, d, b) < 0) count++;
    }
  }
  return count;
}

function minDistance(points: GraphPoint[]): number {
  let min = Infinity;
  for (let i = 0; i < points.length; i++) {
    for (let j = i + 1; j < points.length; j++) {
      const dx = points[i].x - points[j].x;
      const dy = points[i].y - points[j].y;
      min = Math.min(min, Math.sqrt(dx * dx + dy * dy));
    }
  }
  return min;
}

/** 每個節點是不是都連得到節點 0。 */
function isConnected(n: number, edges: EdgePair[]): boolean {
  const reached = [true];
  let count = 1;
  for (let grew = true; grew; ) {
    grew = false;
    for (const [a, b] of edges) {
      if (!!reached[a] === !!reached[b]) continue;
      reached[a] = reached[b] = true;
      count++;
      grew = true;
    }
  }
  return count === n;
}

/** 比例 0–1 → 畫面座標（扣掉四周留邊）。 */
const toView = (fx: number, fy: number): GraphPoint => ({
  x: MARGIN + fx * (GRAPH_VIEW_WIDTH - 2 * MARGIN),
  y: MARGIN + fy * (GRAPH_VIEW_HEIGHT - 2 * MARGIN),
});

/** 從一個隨機起點跑一次力導向，縮放到畫面大小。 */
function forceRun(n: number, edges: EdgePair[], gravity: number, seed: number): GraphPoint[] {
  const random = seededRandom(seed);
  const p: GraphPoint[] = [];
  for (let i = 0; i < n; i++) p.push({ x: random(), y: random() });
  const k = 1 / Math.sqrt(n); // 理想邊長

  for (let step = 0; step < LAYOUT_ITERATIONS; step++) {
    const maxMove = 0.1 * (1 - step / LAYOUT_ITERATIONS); // 溫度：每一步能移動的距離，越來越小
    const move = p.map(q => ({ x: (0.5 - q.x) * gravity, y: (0.5 - q.y) * gravity }));
    const pull = (i: number, j: number, strength: (d: number) => number) => {
      const dx = p[j].x - p[i].x;
      const dy = p[j].y - p[i].y;
      const d = Math.max(0.01, Math.sqrt(dx * dx + dy * dy));
      const f = strength(d) / d;
      move[i].x += dx * f;
      move[i].y += dy * f;
      move[j].x -= dx * f;
      move[j].y -= dy * f;
    };
    // 任兩點相斥
    for (let i = 0; i < n; i++) for (let j = i + 1; j < n; j++) pull(i, j, d => -(k * k) / d);
    // 有邊的相吸
    edges.forEach(([a, b]) => pull(a, b, d => (d * d) / k));
    p.forEach((q, i) => {
      const length = Math.sqrt(move[i].x * move[i].x + move[i].y * move[i].y);
      const scale = length > 0 ? Math.min(length, maxMove) / length : 0;
      q.x += move[i].x * scale;
      q.y += move[i].y * scale;
    });
  }

  const xs = p.map(q => q.x);
  const ys = p.map(q => q.y);
  const minX = Math.min(...xs);
  const minY = Math.min(...ys);
  const spanX = Math.max(...xs) - minX;
  const spanY = Math.max(...ys) - minY;
  return p.map(q => toView(spanX > 0 ? (q.x - minX) / spanX : 0.5, spanY > 0 ? (q.y - minY) / spanY : 0.5));
}

/** 跑多個起點，挑邊交叉最少的；同分挑最近兩點距離最大的。同樣輸入永遠得到同樣座標。 */
export function forceLayout(n: number, edges: EdgePair[]): GraphPoint[] {
  // 不相連的部分之間只有斥力，會越推越遠，縮放後各自擠成一團：加一點往中心的力
  const gravity = isConnected(n, edges) ? 0 : 0.3;
  // 點很多時少跑幾個起點，畫面才不會卡住（40 點以內都跑滿）
  const seeds = Math.max(1, Math.min(LAYOUT_SEEDS, Math.floor((LAYOUT_SEEDS * 1600) / (n * n))));
  let best = forceRun(n, edges, gravity, 1);
  if (seeds === 1) return best;
  let bestCrossings = countCrossings(best, edges);
  let bestGap = minDistance(best);
  for (let seed = 2; seed <= seeds; seed++) {
    const points = forceRun(n, edges, gravity, seed);
    const crossings = countCrossings(points, edges);
    const gap = minDistance(points);
    if (crossings < bestCrossings || (crossings === bestCrossings && gap > bestGap)) {
      best = points;
      bestCrossings = crossings;
      bestGap = gap;
    }
  }
  return best;
}

/** 連線樣式 → 排版結果。同一張圖只算一次，每次重畫都拿同一份，節點不會跳動。 */
const layoutCache = new Map<string, GraphPoint[]>();

function cachedLayout(n: number, edges: EdgePair[]): GraphPoint[] {
  const key = `${n}|${edges.map(e => e.join("-")).join()}`;
  let points = layoutCache.get(key);
  if (!points) {
    // 程式邊跑邊改矩陣時會一直有新樣式，別讓快取無限長大
    if (layoutCache.size >= 50) layoutCache.clear();
    points = forceLayout(n, edges);
    layoutCache.set(key, points);
  }
  return points;
}

/** 容器值 → 圖。畫不出圖（不是方陣、空的、dist／done 長度不符、值看不懂）回傳 null，呼叫端退回表格。 */
export function buildGraphModel(input: GraphInput): GraphModel | null {
  if (!Array.isArray(input.matrix) || input.matrix.length === 0) return null;
  const n = input.matrix.length;
  const m: number[][] = [];
  for (const row of input.matrix as unknown[]) {
    const nums = toNumbers(row, n);
    if (!nums) return null;
    m.push(nums);
  }

  const dist = input.dist === undefined ? undefined : toNumbers(input.dist, n);
  const done = input.done === undefined ? undefined : toNumbers(input.done, n);
  if (dist === null || done === null) return null;
  // 上一份 dist 只影響「舊值」的標示：對不上就當作沒有上一份，不影響畫圖
  const prev = input.prevDist === undefined ? null : toNumbers(input.prevDist, n);

  const isInf = (d: number) => d === Infinity || (input.inf !== undefined && d === input.inf);
  const text = (d: number) => (isInf(d) ? "∞" : String(d));
  const stateOf = (i: number): GraphNodeState => {
    if (done && done[i] !== 0) return "done";
    if (!dist) return "plain";
    return isInf(dist[i]) ? "unreached" : "tentative";
  };

  // 排版只看有沒有連線，不看權重與方向
  const linked: EdgePair[] = [];
  for (let i = 0; i < n; i++) {
    for (let j = i + 1; j < n; j++) if (m[i][j] !== 0 || m[j][i] !== 0) linked.push([i, j]);
  }
  const authored = input.positions && input.positions.length === n ? input.positions : undefined;
  const points = authored ? authored.map(q => toView(q.x / 100, q.y / 100)) : cachedLayout(n, linked);
  // 直徑是最近兩點距離的 0.8 倍以下，節點才不會疊在一起
  const nodeRadius = Math.max(authored ? MIN_AUTHORED_RADIUS : 0, Math.min(MAX_NODE_RADIUS, minDistance(points) * 0.4));

  const nodes: GraphNode[] = points.map((point, i) => ({
    id: i,
    x: point.x,
    y: point.y,
    state: stateOf(i),
    label: dist ? text(dist[i]) : undefined,
    prevLabel: dist && prev && prev[i] !== dist[i] ? text(prev[i]) : undefined,
    ring: colorAt(input.distHighlights, n, [i]),
  }));

  const directed = m.some((row, i) => row.some((v, j) => v !== m[j][i]));
  const edges: GraphEdge[] = [];
  for (let i = 0; i < n; i++) {
    for (let j = directed ? 0 : i + 1; j < n; j++) {
      if (i === j || m[i][j] === 0) continue;
      const cells = directed ? [i * n + j] : [i * n + j, j * n + i];
      edges.push({ a: i, b: j, weight: m[i][j], directed, highlight: colorAt(input.matrixHighlights, n * n, cells) });
    }
  }

  return { nodes, edges, nodeRadius, suggestPositions: !authored && n > GRAPH_AUTO_LAYOUT_MAX };
}
