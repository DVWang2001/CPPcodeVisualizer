// Breakpoints.save_breakpoints: merging the breakpoint list that GDB (LocalGdb) returns after Run into the
// editor's breakpoints. A lesson opened from the library or imported as JSON carries its breakpoints without a
// file (SourceCode.applyProjectBundle stores fullname "" so the gutter shows them before Run); the breakpoint GDB
// confirms on the same line must replace that marker, or the 中斷點 panel lists the line twice.
(global as any)._ = require("lodash");

jest.mock("../GdbApi", () => ({
  __esModule: true,
  default: {
    run_gdb_command: jest.fn(),
    get_delete_break_cmd: (n: string) => `-break-delete ${n}`,
    get_break_list_cmd: () => "-break-list",
  },
}));
jest.mock("../Actions", () => ({
  __esModule: true,
  default: new Proxy({} as any, { get: (t: any, k: string) => (k in t ? t[k] : (t[k] = jest.fn())) }),
}));
jest.mock("../FileOps", () => ({ __esModule: true, default: { line_is_cached: () => false, get_line_from_file: () => "" } }));
jest.mock("../Links", () => ({ __esModule: true, FileLink: () => null }));

import { store } from "statorgfc";
import initialStoreData from "../InitialStoreData";
import Breakpoints from "../Breakpoints";

// @ts-expect-error statorgfc's old declarations omit initialize.
store.initialize({ ...initialStoreData }, { immutable: false, debounce_ms: 0 });

// One row of LocalGdb's -break-list answer (session.js bkpt()) for a breakpoint in the lesson's source file.
const confirmed = (line: string, number: string) => ({
  number,
  type: "breakpoint",
  disp: "keep",
  enabled: "y",
  addr: "0x0000000000000000",
  func: "main()",
  file: "/vgdb-wasm/main.cpp",
  fullname: "/workspace/main.cpp",
  line,
  "thread-groups": ["i1"],
  times: "1",
  "original-location": `/vgdb-wasm/main.cpp:${line}`,
});
const breakList = (...rows: any[]) => ({
  BreakpointTable: { nr_rows: String(rows.length), nr_cols: "6", hdr: [], body: rows },
});

// A lesson breakpoint as applyProjectBundle stores it: no file yet.
const lessonMarker = (line: string, number: string) => ({
  is_normal_breakpoint: true,
  line,
  fullname: "",
  fullname_to_display: "",
  enabled: "y",
  number,
});
// A breakpoint clicked in the gutter of a named file (Breakpoints.add_breakpoint).
const gutterMarker = (file: string, line: string, number: string) => ({
  fullname: file,
  fullname_to_display: file,
  line,
  number,
  enabled: "y",
  is_parent_breakpoint: false,
  is_child_breakpoint: false,
  is_normal_breakpoint: true,
});

const rows = () => (store.get("breakpoints") as any[]).map((b) => [b.number, b.line, b.fullname_to_display]);

beforeEach(() => {
  store.set("breakpoints", []);
});

describe("a lesson breakpoint that has no file yet", () => {
  test("is replaced by the breakpoint GDB confirms on its line", () => {
    store.set("breakpoints", [lessonMarker("8", "frontend_1")]);
    Breakpoints.save_breakpoints(breakList(confirmed("8", "1")));
    expect(rows()).toEqual([["1", "8", "/workspace/main.cpp"]]);
  });

  test("leaves one row per line when GDB confirms several of them", () => {
    store.set("breakpoints", [lessonMarker("8", "frontend_1"), lessonMarker("12", "frontend_2")]);
    Breakpoints.save_breakpoints(breakList(confirmed("8", "1"), confirmed("12", "2")));
    expect(rows()).toEqual([
      ["1", "8", "/workspace/main.cpp"],
      ["2", "12", "/workspace/main.cpp"],
    ]);
  });
});

// Regression guards: these pass before the change and must keep passing.
describe("unchanged merging", () => {
  test("a gutter breakpoint of the same file is replaced by the confirmed one", () => {
    store.set("breakpoints", [gutterMarker("/workspace/main.cpp", "8", "frontend_a")]);
    Breakpoints.save_breakpoints(breakList(confirmed("8", "1")));
    expect(rows()).toEqual([["1", "8", "/workspace/main.cpp"]]);
  });

  test("a breakpoint of another file on the same line is kept", () => {
    store.set("breakpoints", [gutterMarker("/workspace/other.cpp", "8", "frontend_b")]);
    Breakpoints.save_breakpoints(breakList(confirmed("8", "1")));
    expect(rows()).toEqual([
      ["frontend_b", "8", "/workspace/other.cpp"],
      ["1", "8", "/workspace/main.cpp"],
    ]);
  });

  test("a lesson breakpoint on a line GDB did not confirm stays as an editor marker", () => {
    store.set("breakpoints", [lessonMarker("5", "frontend_1")]);
    Breakpoints.save_breakpoints(breakList(confirmed("8", "1")));
    expect(rows()).toEqual([
      ["frontend_1", "5", ""],
      ["1", "8", "/workspace/main.cpp"],
    ]);
  });
});
