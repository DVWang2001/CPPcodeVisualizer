// SourceCode.applyLayout 的 graph: 分支：@layout graph:w,dist,done,99 要用正確的設定呼叫
// ContainerVisualizer 註冊的 window.gdbgui_set_graph_mode。
//
// 這裡跑的是真正的 SourceCode.tsx。它的 import 會牽進 Monaco、GdbApi、Actions 等一大串跟
// applyLayout 無關的模組，所以自己轉譯這一個檔案，只接上 applyLayout 真的用到的模組，其他給空殼。
import { store } from "statorgfc";
import initialStoreData from "../InitialStoreData";
import { global_variable } from "../global_variable";

const g = global_variable as any;
const w = window as any;

function loadSourceCode(): any {
  const fs = require("fs");
  const path = require("path");
  const ts = require("typescript");
  const text = fs.readFileSync(path.resolve(__dirname, "../SourceCode.tsx"), "utf8");
  const js = ts.transpileModule(text, {
    fileName: "SourceCode.tsx",
    compilerOptions: {
      module: ts.ModuleKind.CommonJS,
      target: ts.ScriptTarget.ES5,
      jsx: ts.JsxEmit.React,
      downlevelIteration: true,
      esModuleInterop: true,
    },
  }).outputText;

  const fakeRequire = (id: string): any => {
    switch (id) {
      case "react": return require("react");
      case "statorgfc": return require("statorgfc");
      case "./global_variable": return require("../global_variable");
      case "./containerAutoOpenGate": return require("../containerAutoOpenGate");
      case "./pullAnim": return require("../pullAnim");
      case "./graphModel": return require("../graphModel");
      case "./sidebarSelection": return { __esModule: true, forcePanelChecked: () => {} };
      default: return { __esModule: true, default: {} };
    }
  };
  const mod: any = { exports: {} };
  new Function("require", "module", "exports", js)(fakeRequire, mod, mod.exports);
  return mod.exports.default;
}

let sourceCode: any;
let setGraph: jest.Mock;
let setPositions: jest.Mock;
let setMaze: jest.Mock;
let bumpPop: jest.Mock;
let warn: jest.SpyInstance;

beforeAll(() => {
  // @ts-expect-error statorgfc's old declarations omit initialize.
  store.initialize({ ...initialStoreData }, { immutable: false, debounce_ms: 0 });
  const SourceCode = loadSourceCode();
  sourceCode = new SourceCode();
}, 60000);

beforeEach(() => {
  jest.spyOn(console, "log").mockImplementation(() => {});
  warn = jest.spyOn(console, "warn").mockImplementation(() => {});
  w.gdbgui_set_graph_mode = setGraph = jest.fn();
  w.gdbgui_set_graph_positions = setPositions = jest.fn();
  w.gdbgui_set_maze_mode = setMaze = jest.fn();
  w.gdbgui_bump_pop_gen = bumpPop = jest.fn();
  g.__tts = {};
});

afterEach(() => {
  jest.restoreAllMocks();
  delete w.gdbgui_set_graph_mode;
  delete w.gdbgui_set_graph_positions;
  delete w.gdbgui_set_maze_mode;
  delete w.gdbgui_bump_pop_gen;
  delete g.__layout;
  delete g.__tts;
});

test("graph:w,dist,done,99 → 用解析後的設定開啟圖模式", () => {
  g.__layout = { "30": "open:container graph:w,dist,done,99" };
  sourceCode.applyLayout(30);
  expect(setGraph).toHaveBeenCalledTimes(1);
  expect(setGraph).toHaveBeenCalledWith({ matrix: "w", dist: "dist", done: "done", inf: 99 }, true);
});

test("只寫矩陣名也可以", () => {
  g.__layout = { "30": "graph:w" };
  sourceCode.applyLayout("30");
  expect(setGraph).toHaveBeenCalledTimes(1);
  expect(setGraph.mock.calls[0][0].matrix).toBe("w");
  expect(setGraph.mock.calls[0][0].dist).toBeUndefined();
});

test.each(["graph:", "graph:,dist,done,99", "graph:w,dist,done,INF"])(
  "格式錯（%s）：不呼叫、不丟例外、留一筆警告，同一行後面的 token 照常生效",
  token => {
    g.__layout = { "30": `${token} maze:m` };
    expect(() => sourceCode.applyLayout(30)).not.toThrow();
    expect(setGraph).not.toHaveBeenCalled();
    expect(warn).toHaveBeenCalledTimes(1);
    expect(setMaze).toHaveBeenCalledWith("m", true);
  }
);

test("@tts 有 [anim]：graph: 仍然立即生效，只有 pop: 被延後", () => {
  g.__tts = { "30": "[next] 先看圖，[anim]再看這一格" };
  g.__layout = { "30": "graph:w,dist,done,99 pop:dist" };
  sourceCode.applyLayout(30);
  expect(setGraph).toHaveBeenCalledTimes(1);
  expect(bumpPop).not.toHaveBeenCalled();
});

test("補套路過的行（panelsOnly）：graph: 也要套用", () => {
  g.__layout = { "30": "graph:w,dist,done,99" };
  sourceCode.applyLayout(30, { panelsOnly: true });
  expect(setGraph).toHaveBeenCalledTimes(1);
});

test("ContainerVisualizer 還沒掛載（沒有 window 函式）：不丟例外", () => {
  delete w.gdbgui_set_graph_mode;
  delete w.gdbgui_set_graph_positions;
  g.__layout = { "30": "graph:w,dist,done,99 graphpos:w:0=1,2" };
  expect(() => sourceCode.applyLayout(30)).not.toThrow();
});

test("graphpos: → 用解析後的座標呼叫 gdbgui_set_graph_positions，graph: 照常", () => {
  g.__layout = { "30": "graph:w graphpos:w:0=0,50;1=100,25.5" };
  sourceCode.applyLayout(30);
  expect(setPositions).toHaveBeenCalledTimes(1);
  expect(setPositions).toHaveBeenCalledWith("w", [{ x: 0, y: 50 }, { x: 100, y: 25.5 }]);
  expect(setGraph).toHaveBeenCalledTimes(1);
  expect(warn).not.toHaveBeenCalled();
});

test.each(["graphpos:w", "graphpos:w:0=1,2;2=3,4", "graphpos:w:0=1,101", "graphpos:w:0=a,b"])(
  "graphpos: 格式錯（%s）：不呼叫、不丟例外、留一筆警告，後面的 token 照常生效",
  token => {
    g.__layout = { "30": `${token} maze:m` };
    expect(() => sourceCode.applyLayout(30)).not.toThrow();
    expect(setPositions).not.toHaveBeenCalled();
    expect(warn).toHaveBeenCalledTimes(1);
    expect(setMaze).toHaveBeenCalledWith("m", true);
  }
);

test("@tts 有 [anim]：graphpos: 仍然立即生效，只有 pop: 被延後", () => {
  g.__tts = { "30": "[next] 先看圖，[anim]再看這一格" };
  g.__layout = { "30": "graphpos:w:0=1,2 pop:dist" };
  sourceCode.applyLayout(30);
  expect(setPositions).toHaveBeenCalledTimes(1);
  expect(bumpPop).not.toHaveBeenCalled();
});
