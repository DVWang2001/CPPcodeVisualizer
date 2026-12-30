// 停不下來的程式：引擎因為步數、紀錄大小、輸出量或時間上限把程式停下時，從軌跡找出是哪個迴圈。
// withLoopStop 在交給 LocalGdb 之前補一筆「可繼續的錯誤」，讓回放在那個迴圈的第 10 圈暫停；
// loopDiag / limitDiag 是「執行錯誤」面板的內容。只有被引擎停下的執行才會走到這裡，正常跑完的程式不受影響。
//
// 「確定停不下來」要求從前幾圈起，每一圈經過的行與看得到的變數都一模一樣，而且沒有軌跡看不到的狀態
// （輸入、亂數、時間、static、指標、浮點數、沒有紀錄的變數）。少一個條件就只說「可能」。
import { RtRun, RtDiag, RtStep, RtOrigin, RtFixLine, codeOnly, matchClose, writesVar, stripComment, same, own, makeOrigin, Ctx } from "./runtimeDiag";

export const PAUSE_TURN = 10;
const STEADY_BY = 5;
const LIMIT_REASONS = ["step-limit", "trace-limit", "output-limit"];

export interface Loop {
  kind: "while" | "for" | "do";
  /** 迴圈的第一行與最後一行（1 起算） */
  line: number;
  endLine: number;
  /** 條件的原始碼；沒有寫條件是 "" */
  cond: string;
  /** 條件所在的行，以及它在那一行裡的範圍 */
  condLine: number;
  bad: [number, number] | null;
  /** 迴圈本體：大括號、單一敘述，或只有一個分號 */
  body: "block" | "single" | "empty";
}

export interface LoopCol {
  name: string;
  /** 前 10 圈與最後一圈的值 */
  cells: string[];
  last: string;
  /** 每圈固定增減多少；0 是沒有變，null 是沒有固定的量 */
  delta: number | null;
  list: boolean;
}

export interface LoopInfo {
  loop: Loop;
  turns: number;
  /** 第 10 圈開始的那一步 */
  step: number;
  certain: boolean;
  /** 從第幾圈起每一圈都一樣（certain 時才有意義） */
  steadyFrom: number;
  cols: LoopCol[];
  condVars: string[];
}

export function limited(exit: any): boolean {
  return !!exit && LIMIT_REASONS.indexOf(exit.reason) >= 0;
}

/** 原始碼裡所有的迴圈。 */
export function findLoops(source: string): Loop[] {
  const lines = source.split(/\r?\n/);
  const text = lines.map((l) => { const c = codeOnly(l); return c + " ".repeat(Math.max(0, l.length - c.length)); }).join("\n");
  const raw = lines.join("\n");
  const starts = [0];
  for (let i = 0; i < text.length; i++) if (text[i] === "\n") starts.push(i + 1);
  const lineOf = (pos: number) => { let l = 0; while (l + 1 < starts.length && starts[l + 1] <= pos) l++; return l + 1; };
  const skip = (p: number) => { while (p < text.length && /\s/.test(text[p])) p++; return p; };
  const doWhiles: { [pos: number]: true } = {};
  const word = (p: number) => { const m = /^[A-Za-z_]\w*/.exec(text.slice(p, p + 12)); return m ? m[0] : ""; };
  const parenEnd = (p: number) => { const o = text.indexOf("(", p); return o < 0 ? -1 : matchClose(text, o); };
  /** 從 p 開始的一個敘述，最後一個字的位置；看不懂回傳 -1 */
  const stmtEnd = (p: number): number => {
    p = skip(p);
    if (text[p] === "{") return matchClose(text, p);
    const w = word(p);
    if (w === "if" || w === "while" || w === "for" || w === "switch") {
      const c = parenEnd(p);
      if (c < 0) return -1;
      const e = stmtEnd(c + 1);
      if (w !== "if" || e < 0) return e;
      const n = skip(e + 1);
      return word(n) === "else" ? stmtEnd(n + 4) : e;
    }
    if (w === "do") {
      const e = stmtEnd(p + 2);
      return e < 0 ? -1 : text.indexOf(";", parenEnd(e + 1));
    }
    let depth = 0;
    for (let i = p; i < text.length; i++) {
      if ("([{".indexOf(text[i]) >= 0) depth++;
      else if (")]}".indexOf(text[i]) >= 0) depth--;
      else if (text[i] === ";" && depth === 0) return i;
      if (depth < 0) return -1;
    }
    return -1;
  };
  const out: Loop[] = [];
  const re = /\b(while|for|do)\b/g;
  let m: RegExpExecArray | null;
  while ((m = re.exec(text))) {
    if (doWhiles[m.index]) continue;
    const kind = m[1] as Loop["kind"];
    let open: number, close: number, end: number, bodyAt: number;
    if (kind === "do") {
      bodyAt = skip(m.index + 2);
      const e = stmtEnd(bodyAt);
      const w = e < 0 ? -1 : skip(e + 1);
      if (w < 0 || word(w) !== "while") continue;
      doWhiles[w] = true;
      open = text.indexOf("(", w);
      close = open < 0 ? -1 : matchClose(text, open);
      end = close;
    } else {
      open = skip(m.index + kind.length);
      close = text[open] === "(" ? matchClose(text, open) : -1;
      bodyAt = close < 0 ? -1 : skip(close + 1);
      end = close < 0 ? -1 : stmtEnd(bodyAt);
    }
    if (close < 0 || end < 0) continue;
    let a = open + 1;
    let b = close;
    if (kind === "for") {
      const cuts: number[] = [];
      let depth = 0;
      for (let i = open + 1; i < close; i++) {
        if ("([{".indexOf(text[i]) >= 0) depth++;
        else if (")]}".indexOf(text[i]) >= 0) depth--;
        else if (text[i] === ";" && depth === 0) cuts.push(i);
      }
      if (cuts.length !== 2) continue; // for (auto x : v) 一定會停
      a = cuts[0] + 1;
      b = cuts[1];
    }
    const cond = raw.slice(a, b).trim();
    const from = cond ? skip(a) : open;
    const to = cond ? from + cond.length : close + 1;
    const condLine = lineOf(from);
    const s0 = starts[condLine - 1];
    const inner = text[bodyAt] === "{" ? text.slice(bodyAt + 1, matchClose(text, bodyAt)).trim() : text[bodyAt];
    out.push({
      kind, line: lineOf(m.index), endLine: lineOf(end), cond, condLine,
      bad: lineOf(to - 1) === condLine ? [from - s0, to - s0] : null,
      body: text[bodyAt] === "{" ? (inner ? "block" : "empty") : inner === ";" ? "empty" : "single",
    });
  }
  return out;
}

const HIDDEN = /\b(cin|scanf|getline|getchar|gets|fgets|read|rand|srand|random_device|mt19937\w*|time|clock|chrono|static|new|delete|malloc|free|ifstream|fstream|next_permutation)\b|->|\.\s*(push|push_back|push_front|pop|pop_back|pop_front|insert|erase|clear|emplace\w*|assign|resize|swap|append|next|reset)\s*\(/;
const plain = (n: string) => !/\.(capacity|ref)\(\)$/.test(n);
function opaque(v: any): boolean {
  if (typeof v === "string") return /^<.*>$/.test(v);
  if (v && typeof v === "object") return own(v, "__vgp") || Object.keys(v).some((k) => opaque(v[k]));
  return false;
}
function varsSame(a: any, b: any): boolean {
  if (a === b) return true;
  const ka = Object.keys(a);
  return ka.length === Object.keys(b).length && ka.every((k) => own(b, k) && (a[k] === b[k] || same(a[k], b[k])));
}

/** 被引擎停下的這次執行停在哪個迴圈裡、跑了幾圈。找不到跑滿 10 圈的迴圈回傳 null。 */
export function analyseLoop(run: RtRun): LoopInfo | null {
  const steps = run.steps;
  const n = steps.length;
  if (!n) return null;
  const loops = findLoops(run.source);
  if (!loops.length) return null;
  // 停下時還沒結束的每一層呼叫，各自經過的步（由新到舊）
  const chain: number[][] = [];
  const byFrame: { [frame: number]: number[] } = {};
  let min = Infinity;
  for (let k = n - 1; k >= 0; k--) {
    const s = steps[k];
    if (byFrame[s.frame]) byFrame[s.frame].push(k);
    else if (s.depth < min) {
      min = s.depth;
      chain.push((byFrame[s.frame] = [k]));
    }
  }
  let best: { loop: Loop; marks: number[] } | null = null;
  for (const idxs of chain) {
    const at = steps[idxs[0]].line;
    for (const loop of loops) {
      if (at < loop.line || at > loop.endLine) continue;
      let len = 0;
      let mark = Infinity;
      while (len < idxs.length && steps[idxs[len]].line >= loop.line && steps[idxs[len]].line <= loop.endLine) {
        mark = Math.min(mark, steps[idxs[len]].line);
        len++;
      }
      const marks = idxs.slice(0, len).filter((k) => steps[k].line === mark).reverse();
      if (marks.length > PAUSE_TURN && (!best || marks.length > best.marks.length)) best = { loop, marks };
    }
  }
  if (!best) return null;
  const { loop, marks } = best;
  // 最後一次回到迴圈開頭時不一定又進了迴圈，所以完整的圈數少一；每一圈的值取「進了迴圈之後」的那一步
  const turns = marks.length - 1;
  const frame = steps[marks[0]].frame;
  const inTurn = (i: number): RtStep => {
    for (let k = marks[i] + 1; k <= marks[i + 1]; k++) if (steps[k].frame === frame) return steps[k];
    return steps[marks[i]];
  };

  // 從後面往前比：哪一圈起，經過的行與變數都和最後一圈一樣
  const L0 = marks[turns - 1];
  const size = marks[turns] - L0;
  let steadyFrom = turns;
  for (let i = turns - 2; i >= 0; i--) {
    if (marks[i + 1] - marks[i] !== size) break;
    let eq = true;
    for (let j = 0; j < size && eq; j++) {
      const a = steps[marks[i] + j];
      const b = steps[L0 + j];
      // 第一圈的 for 標頭還看不到迴圈變數，那一步只比之後的
      if (a.line !== b.line || a.fn !== b.fn || a.depth !== b.depth || (!(i === 0 && j === 0) && !varsSame(a.vars, b.vars))) eq = false;
    }
    if (!eq) break;
    steadyFrom = i + 1;
  }

  const srcLines = run.source.split(/\r?\n/);
  const range = (a: number, b: number) => srcLines.slice(a - 1, b).map(codeOnly).join("\n");
  let certain = steadyFrom <= STEADY_BY;
  if (certain) {
    let text = range(loop.line, loop.endLine);
    const called: { [fn: string]: true } = {};
    for (let k = L0; k < marks[turns]; k++) {
      const s = steps[k];
      if (Object.keys(s.vars).some((v) => opaque(s.vars[v]))) certain = false;
      const f = run.functions && run.functions[s.fn];
      if (s.frame !== frame && f && !called[s.fn]) {
        called[s.fn] = true;
        text += "\n" + range(f.line, f.closeLine);
      }
    }
    if (HIDDEN.test(text)) certain = false;
    // 被寫入的變數都要看得到，而且值要精確（浮點數、超過 2^53 的整數在紀錄裡可能看起來沒變）
    const re = /([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*|\.\s*\w+\s*)*(?:(?:[-+*/%&|^]|<<|>>)?=(?!=)|\+\+|--)|(?:\+\+|--)\s*([A-Za-z_]\w*)/g;
    let m: RegExpExecArray | null;
    while (certain && (m = re.exec(text))) {
      const name = m[1] || m[2];
      let seen = false;
      for (let k = L0; k < marks[turns]; k++) {
        const s = steps[k];
        if (!own(s.vars, name)) continue;
        seen = true;
        const v = s.vars[name];
        const d = run.decls && run.decls[s.fn] ? run.decls[s.fn][name] : "";
        if (/\b(float|double)\b/.test(String(Array.isArray(d) ? d[0] : d)) || (typeof v === "number" && !Number.isSafeInteger(v))) certain = false;
      }
      if (!seen) certain = false;
    }
  }

  // 表格的欄：條件裡的變數，再來是有在變的變數，最多三欄
  const first = inTurn(0).vars;
  const last = inTurn(turns - 1).vars;
  const shown = Array.from({ length: PAUSE_TURN }, (_, i) => inTurn(i).vars);
  const usable = (v: any) => (typeof v !== "object" || v === null ? v !== undefined && !opaque(v) : Array.isArray(v));
  const visible = Object.keys(last).filter((v) => plain(v) && usable(last[v]) && shown.every((x) => own(x, v) && usable(x[v])));
  const condVars = visible.filter((v) => new RegExp("\\b" + v + "\\b").test(codeOnly(loop.cond)));
  const moving = visible.filter((v) => condVars.indexOf(v) < 0 && shown.concat([last]).some((x) => !same(x[v], first[v])));
  const cols = condVars.concat(moving).slice(0, 3).map((name): LoopCol => {
    const list = Array.isArray(last[name]);
    const val = (x: any) => (list ? x[name].length : x[name]);
    const cell = (x: any) => (list ? `${val(x)} 個元素` : typeof x[name] === "string" ? JSON.stringify(x[name]) : String(x[name]));
    let delta: number | null = null;
    if (typeof val(first) === "number") {
      const d = val(shown[1]) - val(first);
      if (shown.every((x, i) => val(x) === val(first) + d * i) && val(last) === val(first) + d * (turns - 1)) delta = d;
    } else if (shown.concat([last]).every((x) => same(x[name], first[name]))) delta = 0;
    return { name, cells: shown.map(cell), last: cell(last), delta, list };
  });
  return { loop, turns, step: marks[PAUSE_TURN - 1], certain, steadyFrom, cols, condVars };
}

/** 引擎的執行結果加上「在第 10 圈暫停」；不是被引擎停下、或找不到迴圈，就原封不動。 */
export function withLoopStop(r: any, source: string): any {
  if (!r || !limited(r.exit) || !Array.isArray(r.steps)) return r;
  let info: LoopInfo | null = null;
  try {
    info = analyseLoop({ errors: [], exit: r.exit, steps: r.steps, source, functions: r.functions, decls: r.decls });
  } catch (e) {
    console.warn("[runtime-error] 找不到停不下來的迴圈：", e);
  }
  if (!info) return r;
  const message = info.certain ? "infinite loop: every iteration is identical" : "this loop may never end (stopped by the engine)";
  const err = { kind: info.certain ? "infinite-loop" : "endless-loop", fatal: false, step: info.step, line: info.loop.condLine, col: null, inUser: true, file: "main.cpp", values: { loop: info }, message };
  return { ...r, runtimeErrors: (r.runtimeErrors || []).concat([err]) };
}

// ── 面板內容 ────────────────────────────────────────────────

export function countText(n: number): string {
  return n >= 10000 ? `約 ${String(Math.round(n / 1000) / 10)} 萬` : String(n).replace(/\B(?=(\d{3})+$)/g, ",");
}

function limitText(exit: any): string {
  if (exit && exit.reason === "output-limit") return "輸出超過 1 MB 時";
  if (exit && (exit.reason === "trace-limit" || /size limit/.test(String(exit.message)))) return "執行紀錄滿 20 MB 時";
  return " 20 萬步時";
}

const quote = (s: string) => "`" + s + "`";
const NATIVE_END = "真的停不下來的話，要按 Ctrl+C 才會停；會停的迴圈在原生 Linux 上可以跑完。";

function setLine(C: Ctx, d: RtDiag, loop: Loop) {
  d.line = loop.condLine;
  d.code = C.lines[loop.condLine - 1] || "";
  d.bad = loop.bad;
}

/** 迴圈原始碼加上一行 add（放在本體最後）；只有大括號寫法、而且不太長時才給。 */
function loopFix(C: Ctx, loop: Loop, add: string): RtFixLine[] {
  if (loop.body !== "block" || loop.endLine - loop.line < 2 || loop.endLine - loop.line > 7) return [];
  const ls = C.lines.slice(loop.line - 1, loop.endLine).map(stripComment);
  const lead = (s: string) => s.length - s.replace(/^\s+/, "").length;
  const cut = lead(ls[0]);
  const out: RtFixLine[] = ls.map((s) => ({ text: s.slice(Math.min(cut, lead(s))) }));
  const pad = ls[1].slice(Math.min(cut, lead(ls[1])), lead(ls[1])) || "  ";
  out.splice(out.length - 1, 0, { text: pad + add, add: true });
  return out;
}

const semicolonFix = (loop: Loop) =>
  `${loop.kind} 的括號後面直接接了分號，所以迴圈裡什麼都沒有做。如果不是故意的，把那個分號拿掉。`;

/** 停在第 10 圈的面板。 */
export function loopDiag(C: Ctx, d: RtDiag, info: LoopInfo, step: number): RtDiag {
  const { loop, turns, cols, condVars, certain } = info;
  setLine(C, d, loop);
  d.step = step;
  d.fatal = false;
  d.rawWhere = "引擎回報";
  d.raw = String((C.run.exit && C.run.exit.message) || (C.run.exit && C.run.exit.reason) || d.raw);
  const cond = loop.cond || "沒有寫條件";
  const always = !loop.cond || /^(true|1)$/.test(loop.cond);
  const N = countText(turns);
  const ran = `跑了${/^\d/.test(N) ? " " : ""}${N} 圈`.replace("萬 圈", "萬圈");
  d.pic = { cond, cols, turns: N, certain, pause: PAUSE_TURN, steadyFrom: info.steadyFrom };
  const simple = /^\s*([A-Za-z_]\w*)\s*(<=|>=|<|>)\s*([\w.]+(?:\(\))?)\s*$/.exec(loop.cond);
  const main = simple && condVars.indexOf(simple[1]) >= 0 ? simple[1] : condVars[0];
  const body = C.codes.slice(loop.line - 1, loop.endLine);
  const written = (name: string) => body.some((c) => !!writesVar(c, name));
  const col = (name: string) => cols.filter((c) => c.name === name)[0];
  const origins: (RtOrigin | null)[] = [];

  if (certain) {
    d.title = "迴圈停不下來";
    d.en = "infinite loop";
    d.native = "程式也不會自己結束，要按 Ctrl+C 才會停。";
    const since = info.steadyFrom > 1 ? `從第 ${info.steadyFrom} 圈起` : "";
    if (always || !main) {
      d.what = [`${ran}，${since}每一圈的變數都一模一樣，迴圈裡也沒有走到離開的路，所以永遠停不下來。`];
      d.fix = { text: "讓迴圈有離開的路：把條件改成總有一圈會不成立，或在迴圈裡加上 `if (…) break;`。", code: [] };
    } else {
      const c = col(main);
      const list = condVars.filter((v) => !!col(v)).map((v) => `${quote(v)} ${since}一直是 ${col(v).last}`).join("，");
      d.what = [
        `${ran}，${list}，${quote(cond)} 每一圈都成立。` +
          (condVars.some(written) ? `迴圈裡雖然有寫到 ${quote(main)} 的地方，但它的值沒有改變，所以永遠停不下來。` : `迴圈裡沒有任何一行改到 ${quote(main)}，所以永遠停不下來。`),
      ];
      const up = simple && simple[1] === main ? simple[2][0] === "<" : null;
      const canAdd = up !== null && !written(main) && !c.list;
      const add = `${main}${up ? "++" : "--"};`;
      d.fix = {
        text: canAdd ? `在迴圈裡加上會改變 ${quote(main)} 的一行，讓條件總有一圈不成立。` : `檢查迴圈裡 ${quote(main)} 有沒有真的改變，讓條件總有一圈不成立。`,
        code: canAdd ? loopFix(C, loop, add) : [],
      };
      condVars.forEach((v) => {
        const o = makeOrigin(C, step, v, `${v} = ${col(v) ? col(v).last : ""}`, v === main);
        if (o) origins.push({ ...o, desc: o.desc + (info.steadyFrom === 1 ? "，之後再也沒有變過" : "") });
      });
    }
  } else {
    d.title = "執行太多步，可能停不下來";
    d.en = "step limit";
    d.native = NATIVE_END;
    const moving = cols.filter((c) => c.delta !== 0);
    const away = simple && col(simple[1]) && typeof col(simple[1]).delta === "number" ? (col(simple[1]).delta as number) : 0;
    const wrongWay = !!simple && away !== 0 && !written(simple[3]) && (simple[2][0] === "<") === away < 0;
    const lead = `${ran}還沒結束，引擎在${limitText(C.run.exit)}把它停下。`;
    const moves = moving.length ? `${moving.map((c) => quote(c.name)).join("、")} 每一圈都在變，所以有兩種可能：` : "有兩種可能：";
    d.what = [
      lead + moves,
      wrongWay && simple
        ? `① 方向相反：條件是 ${quote(cond)}，但 ${quote(simple[1])} 每一圈${away < 0 ? "少" : "多"} ${Math.abs(away)}，離 ${quote(simple[3])} 越來越遠。`
        : "① 迴圈的條件永遠成立，真的停不下來。",
      "② 迴圈其實會停，只是要跑的步數超過引擎的上限。這不是程式的錯。",
    ];
    if (moving.some((c) => c.delta === null)) d.what[0] = d.what[0].replace("每一圈都在變", "一直在變");
    d.fix = {
      text: wrongWay && simple
        ? `檢查 ${quote(simple[1])} 是不是該${away < 0 ? "增加" : "減少"}，讓它一圈一圈靠近 ${quote(simple[3])}。`
        : "先確認迴圈有離開的路：條件會變成不成立，或迴圈裡有 `break`。如果迴圈本來就會停，把輸入的數字改小再看。",
      code: [],
    };
    moving.forEach((c) => origins.push(makeOrigin(C, step, c.name, c.name)));
  }
  d.origins = origins.filter((o): o is RtOrigin => !!o);
  if (!d.origins.length) d.originNote = "條件裡沒有可以往回追的變數。";
  return d;
}

/** 沒有逐圈紀錄可看的情況：整個迴圈寫在一行、不是迴圈造成的，或完全沒有停點的空轉。 */
export function limitDiag(C: Ctx, d: RtDiag): RtDiag {
  const run = C.run;
  const idle = !!run.exit && run.exit.reason === "timeout";
  const S = run.steps[run.steps.length - 1];
  const loops = findLoops(run.source);
  const inside = S ? loops.filter((l) => S.line >= l.line && S.line <= l.endLine) : [];
  const empties = loops.filter((l) => l.body === "empty");
  const loop: Loop | undefined = S ? inside[inside.length - 1] : empties.length === 1 ? empties[0] : loops.length === 1 ? loops[0] : undefined;
  d.title = idle ? "程式空轉超過 5 秒" : "執行太多步，可能停不下來";
  d.en = idle ? "timeout" : "step limit";
  d.raw = String((run.exit && (run.exit.message || run.exit.reason)) || "");
  d.rawWhere = "引擎回報";
  d.native = NATIVE_END;
  d.step = run.steps.length - 1;
  d.line = 0;
  if (loop) setLine(C, d, loop);
  else if (S) {
    d.line = S.line;
    d.code = C.lines[S.line - 1] || "";
  }
  const stopped = idle ? "程式跑了 5 秒還沒結束，引擎把它停下。" : `程式還沒結束，引擎在${limitText(run.exit)}把它停下。`;
  if (loop && loop.body === "empty") {
    d.what = [stopped + `停下時正在第 ${loop.condLine} 行的迴圈，這個迴圈裡什麼都沒有做，條件就沒有機會改變，很可能停不下來。`];
    const semi = /\)\s*;/.test(C.codes[loop.endLine - 1] || "") && loop.kind !== "do";
    d.fix = { text: semi ? semicolonFix(loop) : "在迴圈裡加上會讓條件改變的動作，或加上離開迴圈的 `break`。", code: [] };
  } else {
    d.what = [
      stopped + (loop ? `停下時正在第 ${loop.condLine} 行的迴圈。` : "") + "有兩種可能：",
      loop ? "① 迴圈的條件永遠成立，真的停不下來。" : "① 有迴圈或遞迴停不下來。",
      "② 程式其實會停，只是要跑的步數超過引擎的上限。這不是程式的錯。",
    ];
    d.fix = { text: "先確認每個迴圈都有離開的路。如果程式本來就會停，把輸入的數字改小再看。", code: [] };
  }
  d.originNote = !S ? "這次執行沒有留下逐步紀錄，不能往回追。" : loop && loop.line === loop.endLine ? "整個迴圈寫在同一行，只算一個停點，看不到每一圈的值。把迴圈的內容換行寫，就能一圈一圈看。" : "這裡沒有單一的變數可以往回追。";
  return d;
}
