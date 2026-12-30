import * as React from "react";
import * as ReactDOM from "react-dom";
import { act } from "react-dom/test-utils";
import { store } from "statorgfc";
import LayoutMenu from "../LayoutMenu";
import {
  callviewTokens, currentLayoutTokens, firstStopLine, parseLessonLayout, registerHeightsCapture,
  REMEMBER_EVENT, syncLessonLayout, writeLayoutTokens
} from "../lessonLayout";
import { parseAnnotations } from "../sourceAnnotations";
import { applyView, clampView } from "../cameraTransform";

const split = (sizes: number[]) => ({ getSizes: () => sizes, setSizes: jest.fn() });
const CODE = [
  "int fact(int n) {",
  "    if (n <= 1) {        //@ @guide g @tts [next] t @layout sidebar:50 open:callgraph",
  "    }",
  "}",
  "int main() {",
  "    int num;",
  "    std::cin >> num;     //@ @tts [next] hi @layout sidebar:50 open:callgraph @bug b",
  "    return 0;",
  "}",
];
const apply = (lines: string[], changed: Record<number, string>) => lines.map((l, i) => changed[i + 1] ?? l);
const settings = (lines: string[]) => parseLessonLayout(parseAnnotations(lines.join("\n")).layout);

beforeAll(() => {
  (store as any).initialize(
    { lesson_layout: undefined, caption_hidden: false, edit_mode: true, middle_panes_split_obj: {}, rows_split_obj: {} },
    { immutable: false, debounce_ms: 0 }
  );
});
beforeEach(() => {
  store.set("lesson_layout", undefined);
  store.set("caption_hidden", false);
  store.set("middle_panes_split_obj", split([0.4, 40.7, 58.2]));
  store.set("rows_split_obj", split([76.8, 23.2]));
  registerHeightsCapture(() => ({ callgraph: 60.04, locals: 0 }));
  delete (window as any).initial_data;
});

test("remembering rewrites every sidebar: and leaves the rest of each line untouched", () => {
  const changed = writeLayoutTokens(CODE, currentLayoutTokens(), 7);
  expect(changed).toEqual({
    2: "    if (n <= 1) {        //@ @guide g @tts [next] t @layout sidebar:58 open:callgraph rows:77 heights:callgraph=60",
    7: "    std::cin >> num;     //@ @tts [next] hi @layout sidebar:58 open:callgraph @bug b",
  });
});

test("remembering twice changes nothing; a new value replaces the old one", () => {
  const once = apply(CODE, writeLayoutTokens(CODE, currentLayoutTokens(), 7));
  expect(writeLayoutTokens(once, currentLayoutTokens(), 7)).toEqual({});
  const next = apply(once, writeLayoutTokens(once, { rows: "50", heights: null }, 7));
  expect(settings(next)).toEqual({ rows: 50 });
});

test("without any sidebar: the first stop gets the tokens, with or without an existing comment", () => {
  const lines = ["int main() {", "  int a = 1;", "  return 0;  //@ @tts x", "}"];
  expect(writeLayoutTokens(lines, { sidebar: "40", caption: "off" }, 2)).toEqual({ 2: "  int a = 1;  //@ @layout sidebar:40 caption:off" });
  expect(writeLayoutTokens(lines, { sidebar: "40" }, 3)).toEqual({ 3: "  return 0;  //@ @tts x @layout sidebar:40" });
  expect(writeLayoutTokens(["  f();  //@ @tts x @layout caption:off"], { caption: null }, 1)).toEqual({ 1: "  f();  //@ @tts x" });
});

test("the first stop: a breakpoint in main, else any breakpoint, else the first runnable line of main", () => {
  expect(firstStopLine(CODE, [2, 8, 7])).toBe(7);
  expect(firstStopLine(CODE, [2])).toBe(2);
  expect(firstStopLine(CODE, [])).toBe(6);
  expect(firstStopLine(["void f();"], [])).toBeNull();
});

test("the graph view survives the comment round trip, opening in the remembered mode", () => {
  const view = { mode: "local" as const, global: { zoom: 1.2, dx: 0, dy: 0 }, local: { zoom: 1.3, dx: -0.065, dy: 0.13 } };
  const tokens = callviewTokens(view);
  expect(tokens).toEqual({ callview: "local=130,-6.5,13;global=120,0,0" });
  expect(settings(apply(CODE, writeLayoutTokens(CODE, tokens, 7)))!.callgraph).toEqual(view);
  const plain = { zoom: 1, dx: 0, dy: 0 };
  expect(callviewTokens({ mode: "global", global: plain, local: plain })).toEqual({ callview: null });
});

test("hand-typed mistakes are ignored or clamped", () => {
  expect(parseLessonLayout({ "1": "rows:abc heights:x callview:foo=1 sidebar:50" })).toBeUndefined();
  expect(parseLessonLayout({ "1": "callview:local=9999,x" })!.callgraph!.local).toEqual({ zoom: 3, dx: 0, dy: 0 });
});

test("only settings that changed are applied, and removing the token restores the default", () => {
  const setSizes = store.get("rows_split_obj").setSizes;
  syncLessonLayout({ "3": "rows:80 caption:off heights:callgraph=60" });
  expect(setSizes).toHaveBeenLastCalledWith([80, 20]);
  expect(store.get("caption_hidden")).toBe(true);
  const heights = store.get("lesson_layout").heights;
  store.set("caption_hidden", false);
  syncLessonLayout({ "3": "rows:75 caption:off heights:callgraph=60" });
  expect(setSizes).toHaveBeenLastCalledWith([75, 25]);
  expect(store.get("caption_hidden")).toBe(false);
  expect(store.get("lesson_layout").heights).toBe(heights);
  syncLessonLayout({});
  expect(setSizes).toHaveBeenLastCalledWith([70, 30]);
  (window as any).initial_data = { tutorial: true };
  syncLessonLayout({ "3": "rows:40" });
  expect(setSizes).toHaveBeenCalledTimes(3);
});

test("the caption box hides only while running; remembering still measures the rows", () => {
  const host = document.createElement("div");
  document.body.appendChild(host);
  act(() => { store.set("edit_mode", true); ReactDOM.render(React.createElement(LayoutMenu), host); });
  const hidden = () => document.body.classList.contains("caption-hidden");
  act(() => { (host.querySelector('[data-testid="caption-toggle"]') as HTMLElement).click(); });
  expect(hidden()).toBe(false);
  act(() => { store.set("edit_mode", false); });
  expect(hidden()).toBe(true);
  // like the real split, which measures the DOM: nothing to measure while the box is hidden
  store.set("rows_split_obj", { getSizes: () => (hidden() ? [NaN, NaN] : [80, 20]), setSizes: jest.fn() });
  const seen = jest.fn();
  const listen = (e: Event) => seen((e as CustomEvent).detail.tokens);
  window.addEventListener(REMEMBER_EVENT, listen);
  act(() => { (host.querySelector('[data-testid="remember-layout"]') as HTMLElement).click(); });
  window.removeEventListener(REMEMBER_EVENT, listen);
  expect(seen).toHaveBeenCalledWith({ sidebar: "58", rows: "80", caption: "off", heights: "callgraph=60" });
  expect(hidden()).toBe(true);
  act(() => { ReactDOM.unmountComponentAtNode(host); });
  expect(hidden()).toBe(false);
});

test("zooming keeps the point at the stage center in place, also after panning", () => {
  const cam = { tx: 40, ty: 10, sc: 0.8 };
  const at = (zoom: number) => {
    const r = applyView(cam, clampView({ zoom, dx: 0.2, dy: -0.1 }), 600, 300);
    return [(300 - r.tx) / r.sc, (150 - r.ty) / r.sc];
  };
  expect(at(2.5)[0]).toBeCloseTo(at(1)[0], 5);
  expect(at(2.5)[1]).toBeCloseTo(at(1)[1], 5);
  expect(applyView(cam, clampView(undefined), 600, 300)).toEqual(cam);
});
