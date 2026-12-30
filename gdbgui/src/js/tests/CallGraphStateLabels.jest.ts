import * as React from "react";
import * as ReactDOM from "react-dom";
import { act } from "react-dom/test-utils";
import { store } from "statorgfc";
import CallGraph from "../CallGraph";

beforeAll(() => {
  // @ts-expect-error statorgfc's old declarations omit initialize.
  store.initialize(
    { call_graph_updated: 0, locals: [], paused_on_frame: null, expressions: [], lesson_layout: undefined },
    { immutable: false, debounce_ms: 0 }
  );
});

const node = (invId: number, parentInvId: number | null, extra: any = {}) => ({
  invId,
  sig: `s${invId}`,
  func: "f",
  args: [{ name: "n", value: String(invId) }],
  line: 5,
  parentInvId,
  returned: false,
  ...extra
});

function mount(opts: {
  path: number[];
  active: number;
  nodes: any[];
  ghost?: boolean;
}): HTMLDivElement {
  const edges = opts.nodes
    .filter(n => n.parentInvId != null)
    .map(n => ({ id: `${n.parentInvId}->${n.invId}`, from: n.parentInvId, to: n.invId }));
  const gv = (window as any).gdbgui_global_variable;
  gv.__call_graph_nodes = opts.nodes;
  gv.__call_graph_edges = edges;
  gv.__active_node_id = opts.active;
  gv.__active_path = opts.path;
  gv.__just_returned = [];
  gv.__ghost = opts.ghost
    ? {
        posBySig: new Map([
          ["s1", { x: 0, y: 0 }],
          ["s2", { x: 0, y: 80 }],
          ["s3", { x: 100, y: 80 }],
          ["s9", { x: 200, y: 80 }]
        ]),
        nodes: [...opts.nodes, { ...node(9, 1), sig: "s9" }],
        edges: [],
        width: 300,
        height: 200
      }
    : null;
  const host = document.createElement("div");
  document.body.appendChild(host);
  act(() => {
    ReactDOM.render(React.createElement(CallGraph), host);
  });
  return host;
}

const stateOf = (host: HTMLElement, id: number) =>
  (
    host.querySelector(`[data-invid="${id}"] [data-role="state"]`) || {
      textContent: null
    }
  ).textContent;

describe("CallGraph state labels", () => {
  // 1 (waiting) -> 2 (current), 3 (returned child of 1)
  const nodes = [
    node(1, null),
    node(2, 1),
    node(3, 1, { returned: true, retValue: "7" })
  ];

  test("global: current / waiting / returned / ghost / legend", () => {
    const host = mount({ path: [1, 2], active: 2, nodes, ghost: true });
    expect(stateOf(host, 2)).toBe("現在");
    expect(stateOf(host, 1)).toBe("等下一層");
    expect(stateOf(host, 3)).toBe("回傳 7");
    expect(host.querySelector('[data-ghost="1"]')!.textContent).toBe("還沒發生");
    const legend = host.querySelector('[data-testid="cg-legend"]')!.textContent!;
    ["現在", "等下一層", "回傳", "還沒發生"].forEach(w => expect(legend).toContain(w));
    // data contract preserved
    expect(host.querySelector('[data-invid="3"]')!.getAttribute("data-state")).toBe(
      "returned"
    );
    expect(host.querySelector('[data-invid="3"]')!.getAttribute("data-ret")).toBe("7");
  });

  test("local mode: child of current is not 等下一層", () => {
    // current = 1; its children 2 (live) and 3 (returned) are onPath in local mode
    const host = mount({ path: [1], active: 1, nodes });
    (Array.from(host.querySelectorAll("button")).find(
      b => b.textContent === "局部"
    ) as HTMLElement).dispatchEvent(new MouseEvent("click", { bubbles: true }));
    expect(stateOf(host, 1)).toBe("現在");
    expect(host.querySelector('[data-invid="2"]')!.getAttribute("data-state")).toBe(
      "active"
    );
    expect(stateOf(host, 2)).toBeNull();
    expect(stateOf(host, 3)).toBe("回傳 7");
  });
});

describe("CallGraph — text on the current box", () => {
  const nodes = [node(1, null), node(2, 1)];
  const box = (host: HTMLElement) => host.querySelector('[data-invid="2"]')!.textContent!;

  test("the depth shares one line with 現在; local mode drops the line number", () => {
    const host = mount({ path: [1, 2], active: 2, nodes });
    expect(box(host)).toBe("f(n=2)L5現在・第 2 層");
    act(() => {
      (Array.from(host.querySelectorAll("button")).find(
        b => b.textContent === "局部"
      ) as HTMLElement).dispatchEvent(new MouseEvent("click", { bubbles: true }));
    });
    expect(box(host)).toBe("f(n=2)現在・第 2 層");
  });
});

describe("CallGraph — adjustable view", () => {
  const nodes = [node(1, null), node(2, 1)];
  const q = (host: HTMLElement, id: string) => host.querySelector(`[data-testid="${id}"]`) as HTMLElement;
  const zoomOf = (host: HTMLElement) => (q(host, "cg-zoom") as HTMLInputElement).value;
  const mouse = (el: EventTarget, type: string, x: number, y: number) =>
    act(() => { el.dispatchEvent(new MouseEvent(type, { bubbles: true, clientX: x, clientY: y })); });
  const click = (el: HTMLElement) => act(() => { el.dispatchEvent(new MouseEvent("click", { bubbles: true })); });
  afterEach(() => { act(() => { store.set("lesson_layout", undefined); }); });

  test("a saved view is applied, and 重設 returns the current mode to the default", () => {
    const host = mount({ path: [1, 2], active: 2, nodes });
    expect(zoomOf(host)).toBe("100");
    act(() => {
      store.set("lesson_layout", { callgraph: { mode: "local", global: { zoom: 1, dx: 0, dy: 0 }, local: { zoom: 2, dx: 0, dy: 0 } } });
    });
    expect(zoomOf(host)).toBe("200");
    click(q(host, "cg-reset"));
    expect(zoomOf(host)).toBe("100");
  });

  test("dragging moves the focus without triggering the node click; 記憶 stores it", () => {
    const nav = jest.fn();
    (window as any).gdbgui_navigate_to_error = nav;
    const host = mount({ path: [1, 2], active: 2, nodes });
    const box = host.querySelector('[data-invid="2"]') as HTMLElement;
    mouse(box, "mousedown", 0, 0);
    mouse(window, "mousemove", 30, 0);
    mouse(window, "mouseup", 30, 0);
    click(box);
    expect(nav).not.toHaveBeenCalled();
    mouse(box, "mousedown", 0, 0);
    mouse(window, "mouseup", 0, 0);
    click(box);
    expect(nav).toHaveBeenCalledTimes(1);
    const seen = jest.fn();
    const listen = (e: Event) => seen((e as CustomEvent).detail.tokens.callview);
    window.addEventListener("gdbgui-layout-remember", listen);
    click(q(host, "cg-remember"));
    window.removeEventListener("gdbgui-layout-remember", listen);
    expect(seen.mock.calls[0][0]).toMatch(/^global=100,[1-9]/);
    delete (window as any).gdbgui_navigate_to_error;
  });
});

describe("CallGraph — a call stack too deep to draw", () => {
  test("says how deep the stack is instead of drawing it (Threads sets __call_graph_too_deep)", () => {
    const gv = (window as any).gdbgui_global_variable;
    gv.__call_graph_too_deep = 62128;
    try {
      const host = mount({ path: [1], active: 1, nodes: [node(1, null)] });
      expect(host.querySelector("[data-invid]")).toBeNull();
      expect(host.textContent).toContain("62128 層");
      expect(host.textContent).toContain("呼叫歷史圖畫不下");
    } finally {
      gv.__call_graph_too_deep = 0;
    }
  });
});
