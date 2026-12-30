import { store } from "statorgfc";
import { clampView, GraphView, ViewMode } from "./cameraTransform";
import { nearestRunnableLine } from "./runToLine";

/**
 * 「記住布局」與呼叫歷史圖的「記憶」都寫進程式碼的 //@ @layout 註解，看得到也能手改：
 *   sidebar:55                         右側欄寬度（%），原有指令，停到那一行才套用
 *   rows:77                            上半部高度（%）
 *   caption:off                        執行時收起底部的字幕黑框
 *   heights:callgraph=60,locals=20     右側面板高度（沒有勾選設定時是佔右側欄的 %，有勾選設定時是分配比重）
 *   callview:local=130,-6.5,13;global=100,0,0   圖的視角：大小%、焦點左右%、焦點上下%；寫在最前面的是一開始的模式
 * 除了 sidebar，其餘是整份教案共用的設定，寫在哪一行都一樣，註解一改就套用。
 */
export interface CallGraphLayout {
  mode: ViewMode;
  global: GraphView;
  local: GraphView;
}

export interface LessonLayout {
  rows?: number;
  captionHidden?: boolean;
  heights?: Record<string, number>;
  callgraph?: CallGraphLayout;
}

export const REMEMBER_EVENT = "gdbgui-layout-remember";
const DEFAULT_ROWS = 70;

const tenth = (n: number) => Math.round(n * 10) / 10;

function parseHeights(value: string): Record<string, number> | undefined {
  const out: Record<string, number> = {};
  value.split(",").forEach(pair => {
    const [key, n] = pair.split("=");
    if (key && n && isFinite(Number(n)) && Number(n) >= 0) out[key] = Number(n);
  });
  return Object.keys(out).length ? out : undefined;
}

function parseCallview(value: string): CallGraphLayout | undefined {
  const out: CallGraphLayout = { mode: "global", global: clampView(null), local: clampView(null) };
  let first = true;
  value.split(";").forEach(part => {
    const [mode, nums] = part.split("=");
    if ((mode !== "global" && mode !== "local") || !nums) return;
    const [zoom, dx, dy] = nums.split(",").map(n => Number(n) / 100);
    out[mode] = clampView({ zoom, dx, dy });
    if (first) out.mode = mode;
    first = false;
  });
  return first ? undefined : out;
}

/** 從整份教案的 @layout（行號 → 字串）讀出共用設定；同一種寫了兩次以前面的行為準，寫壞的忽略。 */
export function parseLessonLayout(layoutMap: Record<string, string>): LessonLayout | undefined {
  const out: LessonLayout = {};
  Object.keys(layoutMap).sort((a, b) => Number(a) - Number(b)).forEach(line => {
    layoutMap[line].trim().split(/\s+/).forEach(token => {
      const at = token.indexOf(":");
      const key = token.slice(0, at), value = token.slice(at + 1);
      if (key === "rows" && out.rows === undefined) {
        const n = parseFloat(value);
        if (n >= 10 && n <= 95) out.rows = n;
      } else if (key === "caption" && out.captionHidden === undefined) out.captionHidden = value === "off";
      else if (key === "heights" && !out.heights) out.heights = parseHeights(value);
      else if (key === "callview" && !out.callgraph) out.callgraph = parseCallview(value);
    });
  });
  (Object.keys(out) as (keyof LessonLayout)[]).forEach(k => { if (out[k] === undefined) delete out[k]; });
  return Object.keys(out).length ? out : undefined;
}

/**
 * 註解改了（載入教案、按記憶、手改）就套用。只套用真的變了的那幾項：打字改別的註解時，
 * 使用者正在調的畫面不會被拉回去。教學頁的窗格固定，不套用。
 */
export function syncLessonLayout(layoutMap: Record<string, string>) {
  if ((window as any).initial_data?.tutorial) return;
  const prev: LessonLayout = store.get("lesson_layout") || {};
  const next: LessonLayout = parseLessonLayout(layoutMap) || {};
  const same = (k: keyof LessonLayout) => JSON.stringify(prev[k]) === JSON.stringify(next[k]);
  if (same("rows") && same("captionHidden") && same("heights") && same("callgraph")) return;
  // 沒變的項目沿用同一個物件，RightSidebar 與 CallGraph 靠物件是否相同判斷要不要重新套用。
  if (same("heights") && prev.heights) next.heights = prev.heights;
  if (same("callgraph") && prev.callgraph) next.callgraph = prev.callgraph;
  if (!same("captionHidden")) store.set("caption_hidden", !!next.captionHidden);
  store.set("lesson_layout", next);
  if (!same("rows")) {
    const split: any = store.get("rows_split_obj");
    const rows = next.rows ?? DEFAULT_ROWS;
    if (split && typeof split.setSizes === "function") split.setSizes([rows, 100 - rows]);
  }
}

// 面板高度是 RightSidebar 自己的 state，由它登記讀取方式。
let captureHeights: (() => Record<string, number>) | null = null;
export function registerHeightsCapture(fn: (() => Record<string, number>) | null) {
  captureHeights = fn;
}

function splitSizes(key: string): number[] {
  const split: any = store.get(key);
  const sizes = split && typeof split.getSizes === "function" ? split.getSizes() : [];
  return sizes.every((n: any) => typeof n === "number" && isFinite(n)) ? sizes : [];
}

/** 上下比例是量畫面得來的；黑框收起時量不到，先放回來量（同一個 frame 內，畫面不會閃）。 */
function rowSizes(): number[] {
  const cls = document.body.classList;
  const hidden = cls.contains("caption-hidden");
  if (hidden) cls.remove("caption-hidden");
  const rows = splitSizes("rows_split_obj");
  if (hidden) cls.add("caption-hidden");
  return rows;
}

/** @layout 指令名 → 值；null 表示把這個指令拿掉（等於預設）。 */
export type LayoutTokens = Record<string, string | null>;

export function currentLayoutTokens(): LayoutTokens {
  const out: LayoutTokens = {};
  const panes = splitSizes("middle_panes_split_obj");
  const rows = rowSizes();
  if (panes.length === 3) out.sidebar = String(Math.round(panes[2]));
  if (rows.length === 2) out.rows = String(Math.round(rows[0]));
  out.caption = store.get("caption_hidden") ? "off" : null;
  const heights = captureHeights ? captureHeights() : {};
  const keys = Object.keys(heights).filter(k => heights[k] > 0);
  out.heights = keys.length ? keys.map(k => `${k}=${tenth(heights[k])}`).join(",") : null;
  return out;
}

export function callviewTokens(view: CallGraphLayout): LayoutTokens {
  const isDefault = (v: GraphView) => v.zoom === 1 && v.dx === 0 && v.dy === 0;
  const text = (mode: ViewMode) => {
    const v = view[mode];
    return `${mode}=${tenth(v.zoom * 100)},${tenth(v.dx * 100)},${tenth(v.dy * 100)}`;
  };
  const other: ViewMode = view.mode === "local" ? "global" : "local";
  if (view.mode === "global" && isDefault(view.global) && isDefault(view.local)) return { callview: null };
  return { callview: [text(view.mode), ...(isDefault(view[other]) ? [] : [text(other)])].join(";") };
}

const FIELD_AFTER = /@(guide|tts|layout|bug)\b/;

/** 只換掉這一行 @layout 的值，其他文字與對齊的空白原封不動；值變成空的就連 @layout 一起拿掉。 */
function editLineLayout(line: string, edit: (tokens: string[]) => string[]): string {
  const directive = line.indexOf("//@");
  const at = directive < 0 ? -1 : line.lastIndexOf("@layout");
  if (at < 0) {
    const tokens = edit([]);
    if (!tokens.length) return line;
    return `${line.replace(/\s+$/, "")}${directive < 0 ? "  //@" : ""} @layout ${tokens.join(" ")}`;
  }
  const from = at + "@layout".length;
  const next = line.slice(from).search(FIELD_AFTER);
  const to = next < 0 ? line.length : from + next;
  const before = line.slice(from, to).trim().split(/\s+/).filter(Boolean);
  const after = edit(before);
  if (after.join(" ") === before.join(" ")) return line;
  const tail = line.slice(to);
  if (!after.length) return line.slice(0, at).replace(/\s+$/, "") + (tail ? " " + tail : "");
  return `${line.slice(0, from)} ${after.join(" ")}${tail ? " " + tail : ""}`;
}

/**
 * 把指令寫進程式碼，回傳改過的行 {行號: 新內容}。
 * sidebar：所有已經寫了 sidebar 的行一起改；其餘指令全份只留一個。
 * 新指令加在第一個寫了 sidebar 的行，都沒有就加在 firstStop。
 */
export function writeLayoutTokens(lines: string[], tokens: LayoutTokens, firstStop: number): Record<number, string> {
  const keyOf = (t: string) => t.slice(0, t.indexOf(":"));
  const hasSidebar = (line: string) => {
    let found = false;
    editLineLayout(line, ts => { found = ts.some(t => keyOf(t) === "sidebar"); return ts; });
    return found;
  };
  const sidebarLines = lines.map((l, i) => (hasSidebar(l) ? i + 1 : 0)).filter(Boolean);
  const anchor = sidebarLines[0] || firstStop;
  const changed: Record<number, string> = {};
  lines.forEach((line, i) => {
    const next = editLineLayout(line, current => {
      const kept = current
        .filter(t => keyOf(t) === "sidebar" || !(keyOf(t) in tokens))
        .map(t => (keyOf(t) === "sidebar" && tokens.sidebar ? `sidebar:${tokens.sidebar}` : t));
      if (i + 1 !== anchor) return kept;
      const added = Object.keys(tokens)
        .filter(k => tokens[k] !== null && !(k === "sidebar" && sidebarLines.length))
        .map(k => `${k}:${tokens[k]}`);
      return [...kept, ...added];
    });
    if (next !== line) changed[i + 1] = next;
  });
  return changed;
}

/** 程式最先停下的那一行：main 裡最前面的斷點；main 裡沒有就取最前面的斷點；沒有斷點就是 main 的第一個可執行行。 */
export function firstStopLine(lines: string[], breakpointLines: number[]): number | null {
  const main = lines.findIndex(l => /^\s*(int|auto)\s+main\s*\(/.test(l)) + 1;
  const sorted = breakpointLines.filter(n => n >= 1 && n <= lines.length).sort((a, b) => a - b);
  if (sorted.length) return sorted.find(n => main > 0 && n >= main) || sorted[0];
  return main > 0 ? nearestRunnableLine(lines, main + 1) : null;
}

/** 按鈕在別的元件上，程式碼在 SourceCode 手上：用事件請它寫進註解。 */
export function requestRemember(what: string, tokens: LayoutTokens) {
  window.dispatchEvent(new CustomEvent(REMEMBER_EVENT, { detail: { what, tokens } }));
}
