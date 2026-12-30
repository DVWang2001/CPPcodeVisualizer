// 停不下來的程式：找迴圈、判斷「確定」或「可能」、第 10 圈暫停、面板內容。
// 軌跡的形狀照瀏覽器引擎實測（while／for 每圈回到標頭一次；do 沒有自己的停點；寫在同一行的迴圈併成一步）。
import * as React from "react";
import * as ReactDOM from "react-dom";
import { act } from "react-dom/test-utils";
import { findLoops, analyseLoop, withLoopStop, countText } from "../loopDiag";
import { diagnose } from "../runtimeDiag";
import { RuntimeErrorView } from "../RuntimeErrorView";

const LIMIT = { reason: "step-limit", code: 124, message: "stopped after 200000 recorded steps" };
const step = (line: number, vars: any, frame = 1, depth = 1, fn = "main") => ({ line, fn, depth, frame, vars });
const prog = (...body: string[]) => ["int main() {", ...body, "}"].join("\n");
function runOf(source: string, steps: any[], exit: any = LIMIT, decls: any = {}) {
  const r = withLoopStop({ exit, steps, runtimeErrors: [], decls }, source);
  return { errors: r.runtimeErrors, exit, steps, source, decls };
}
/** 每圈 [標頭, 本體] 兩步。 */
const spin = (n: number, head: number, body: number, vars: (i: number) => any) =>
  [step(2, {})].concat(...Array.from({ length: n }, (_, i) => [step(head, vars(i)), step(body, vars(i))]));

const FORGOT = prog("  int i = 0;", "  while (i < 5) {", "    cout << i << endl;", "  }");
const COUNT = prog("  int x = 0;", "  while (true) {", "    x++;", "  }");

describe("findLoops", () => {
  test("while、for、do 的範圍與條件；字串和註解裡的不算；do 結尾的 while 不另外算", () => {
    const src = ['// while (a)', 'cout << "for (;;)";', "for (int i = 0; i < 5; i++)", "  if (i) x++; else {", "    y++;", "  }", "do {", "  z++;", "} while (z < 3);", "while (q);", "for (;;) {", "}", "for (auto v : vs) {}"].join("\n");
    expect(findLoops(src).map((l) => [l.kind, l.line, l.endLine, l.cond, l.condLine, l.body])).toEqual([
      ["for", 3, 6, "i < 5", 3, "single"],
      ["do", 7, 9, "z < 3", 9, "block"],
      ["while", 10, 10, "q", 10, "empty"],
      ["for", 11, 12, "", 11, "empty"],
    ]);
  });
});

describe("判斷", () => {
  test("變數完全沒變：確定停不下來，指出沒有改到的變數，教補上 i++", () => {
    const run = runOf(FORGOT, spin(1000, 3, 4, () => ({ i: 0 })));
    expect(run.errors).toHaveLength(1);
    expect(run.errors[0]).toMatchObject({ kind: "infinite-loop", fatal: false, step: 1 + 9 * 2, line: 3 });
    const d = diagnose(run as any, 0);
    expect(d.title).toBe("迴圈停不下來");
    expect(d.code.slice(d.bad![0], d.bad![1])).toBe("i < 5");
    expect(d.what[0]).toContain("`i` 一直是 0");
    expect(d.what[0]).toContain("沒有任何一行改到 `i`");
    expect(d.origins[0]).toMatchObject({ name: "i", line: 2 });
    expect(d.fix!.code).toEqual([{ text: "while (i < 5) {" }, { text: "  cout << i << endl;" }, { text: "  i++;", add: true }, { text: "}" }]);
  });

  test("變數還在變：只說可能", () => {
    const run = runOf(COUNT, spin(1000, 3, 4, (x) => ({ x })));
    const d = diagnose(run as any, 0);
    expect(run.errors[0].kind).toBe("endless-loop");
    expect(d.title).toBe("執行太多步，可能停不下來");
    expect(d.pic.cols[0]).toMatchObject({ name: "x", delta: 1 });
    expect(d.pic.cols[0].cells[9]).toBe("9");
    expect(d.what.join("")).toContain("這不是程式的錯");
  });

  test("方向相反的 for：說明離目標越來越遠", () => {
    const src = prog("  for (int i = 0; i < 5; i--) {", "    g += 1;", "  }");
    const steps: any[] = [step(2, {})];
    for (let i = 0; i < 1000; i++) steps.push(step(3, { i: -i }), step(2, { i: -i }));
    const d = diagnose(runOf(src, steps) as any, 0);
    expect(d.what[1]).toContain("`i` 每一圈少 1，離 `5` 越來越遠");
  });

  test.each([
    ["讀輸入", "    cin >> i;", { i: 0 }, {}],
    ["浮點數", "    i += 1e-20;", { i: 1 }, { main: { i: "double" } }],
    ["超過 2^53 的整數", "    i++;", { i: 9007199254740993 }, {}],
    ["沒有紀錄的變數", "    hidden++;", { i: 0 }, {}],
    ["指標", "    p = next(p);", { i: 0, p: "<ptr>" }, {}],
  ])("%s：看起來沒變也不說「確定」", (_name, body, vars, decls) => {
    const src = prog("  int i = 0;", "  while (i < 5) {", body as string, "  }");
    expect(runOf(src, spin(1000, 3, 4, () => vars), LIMIT, decls).errors[0].kind).toBe("endless-loop");
  });

  test("外層停不下來、內層會停：選跑最多圈的外層；內層停不下來選內層", () => {
    const src = prog("  while (true) {", "    for (int j = 0; j < 3; j++) {", "      k++;", "    }", "  }");
    const outer: any[] = [];
    for (let i = 0; i < 200; i++) {
      outer.push(step(2, { k: i }));
      for (let j = 0; j < 3; j++) outer.push(step(3, { k: i }), step(4, { k: i, j }));
      outer.push(step(3, { k: i }));
    }
    expect(analyseLoop(runOf(src, outer) as any)!.loop.line).toBe(2);
    const inner = [step(2, { k: 0 })];
    for (let i = 0; i < 200; i++) inner.push(step(3, { k: i }), step(4, { k: i }));
    expect(analyseLoop(runOf(src, inner) as any)!.loop.line).toBe(3);
  });

  test("停在迴圈呼叫的函式裡：算到呼叫它的迴圈", () => {
    const src = ["int f(int a) {", "  return a;", "}", "int main() {", "  int i = 0;", "  while (i < 5) {", "    f(i);", "  }", "}"].join("\n");
    const steps: any[] = [step(5, {})];
    for (let i = 0; i < 100; i++) steps.push(step(6, { i: 0 }), step(7, { i: 0 }), step(2, { a: 0 }, i + 2, 2, "f"));
    const info = analyseLoop(runOf(src, steps) as any)!;
    expect(info.loop.line).toBe(6);
    expect(info.certain).toBe(true);
  });

  test("正常結束的執行、不到 10 圈、寫在同一行：不加暫停", () => {
    const steps = spin(1000, 3, 4, () => ({ i: 0 }));
    expect(runOf(FORGOT, steps, { reason: "exit", code: 0 }).errors).toEqual([]);
    expect(runOf(FORGOT, spin(9, 3, 4, () => ({ i: 0 }))).errors).toEqual([]);
    expect(runOf(prog("  int i = 0;", "  while (i < 5) cout << i;"), [step(2, {}), step(3, { i: 0 })]).errors).toEqual([]);
  });

  test("20 萬步在一秒內分析完", () => {
    const steps = spin(100000, 3, 4, () => ({ i: 0, a: 1, b: "x" }));
    const t = Date.now();
    expect(runOf(FORGOT, steps).errors[0].values.loop.turns).toBe(99999);
    expect(Date.now() - t).toBeLessThan(1000);
    expect(countText(99999)).toBe("約 10 萬");
    expect(countText(4386)).toBe("4,386");
  });
});

describe("沒有逐圈紀錄（run-limit）與層數上限", () => {
  test("while 後面多一個分號：指出那一行與分號", () => {
    const run = runOf(prog("  int i = 0;", "  while (i < 5);"), [step(2, {}), step(3, { i: 0 })]);
    const d = diagnose(run as any, "run-limit");
    expect(d.line).toBe(3);
    expect(d.fix!.text).toContain("分號");
  });

  test("空轉逾時、沒有任何一步：唯一的迴圈就是它；找不到迴圈時不指行號", () => {
    const exit = { reason: "timeout", code: null, message: "killed after 5000 ms (wall clock)" };
    const d = diagnose(runOf(prog("  for (;;) {}"), [], exit) as any, "run-limit");
    expect(d).toMatchObject({ title: "程式空轉超過 5 秒", line: 2, step: -1 });
    expect(diagnose(runOf(prog("  f();"), [], exit) as any, "run-limit").line).toBe(0);
  });

  test("遞迴超過 2,000 層：說明是引擎的上限", () => {
    const src = ["int f(int n) {", "  return f(n - 1);", "}", "int main() {", "  f(5);", "}"].join("\n");
    const steps = [step(5, {})];
    for (let k = 2; k <= 2000; k++) steps.push(step(2, { n: 7 - k }, k, k, "f"));
    const d = diagnose({ errors: [], exit: { reason: "stack-overflow", limit: "depth" }, steps, source: src, functions: { f: { line: 1, closeLine: 3, params: ["n"] } } } as any, "stack-overflow");
    expect(d.title).toBe("遞迴停不下來");
    expect(d.what[0]).toContain("呼叫超過 2,000 層，引擎把它停下");
    expect(d.pic.top[0].note).toContain("上限");
  });
});

test("面板：每圈的值、同色的列、現在這一圈與狀態標籤", () => {
  const host = document.createElement("div");
  const show = (run: any) => act(() => { ReactDOM.render(React.createElement(RuntimeErrorView, { diag: diagnose(run, 0), stepNow: 19, onJump: () => undefined }), host); });
  show(runOf(FORGOT, spin(1000, 3, 4, () => ({ i: 0 }))));
  expect(Array.from(host.querySelectorAll('[data-testid="rt-turn"]')).map((r) => r.textContent)).toEqual([
    "10成立", "20成立", "30成立", "⋮0成立", "10（現在）0成立", "⋮0成立", "9990成立，被引擎停下",
  ]);
  expect(host.querySelectorAll(".rt-turn-same")).toHaveLength(5);
  expect(host.querySelector('[data-testid="rt-chip"]')!.textContent).toBe("第 10 圈，自動播放已暫停");
  show(runOf(COUNT, spin(1000, 3, 4, (x) => ({ x }))));
  expect(host.querySelectorAll(".rt-turn-same")).toHaveLength(0);
  expect(host.textContent).toContain("每圈多 1");
  ReactDOM.unmountComponentAtNode(host);
});
