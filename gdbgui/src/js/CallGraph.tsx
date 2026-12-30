import React from "react";
import { store } from "statorgfc";
import type { CallNode, CallEdge } from "./callTree";
import { CALL_TREE_MAX_DEPTH } from "./callTree";
import { layoutTree, Placed, NODE_W, NODE_H } from "./callGraphLayout";
import { cameraTransform, applyView, clampView, DEFAULT_VIEW, GraphView, MIN_ZOOM, MAX_ZOOM, ViewMode } from "./cameraTransform";
import { CallGraphLayout, callviewTokens, requestRemember } from "./lessonLayout";
import { stageHeight, STAGE_MAX_H } from "./callGraphStage";
import { resolveGuideSegments } from "./guideText";
import { highlightStyle } from "./highlightColors";

// Same function + same argument values = the same subproblem.
function argKey(node: CallNode): string {
    return `${node.func}(${(node.args || []).map(a => String(a.value)).join(",")})`;
}

// A rising "⇒value" token animating from a returned child node up to its
// parent (mockup's flyValue()). `phase: "start"` is the just-spawned frame
// (positioned at the child, opacity 1); the next tick flips it to "end"
// (positioned at the parent, opacity 0) so the CSS transition animates the
// move + fade. Removed from state once the transition finishes.
type RisingToken = { id: number; childX: number; childY: number; parentX: number; parentY: number; value: any; phase: "start" | "end" };

type CallGraphState = {
    call_graph_updated: number;
    locals: any[];
    paused_on_frame: any;
    expressions: any[];
    hoverKey: string | null;
    viewMode: ViewMode;
    views: Record<ViewMode, GraphView>;
    dragging: boolean;
    lesson_layout?: any;
    stageSize: { w: number; h: number };
    stageH: number;
    hasMeasured: boolean;
    activeH: number;
    risingTokens: RisingToken[];
};

// Returned calls: white card + green outline (green is already the "return value" colour).
const RETURNED_STYLE: React.CSSProperties = { background: "var(--surface)", border: "1px solid var(--ok)", color: "var(--ink-soft)", fontWeight: 400 };

const LEGEND: { word: string; style: React.CSSProperties }[] = [
    { word: "現在", style: { background: "var(--highlight)", border: "2px solid var(--highlight-strong)" } },
    { word: "等下一層", style: { background: "var(--accent-soft)", border: "1px solid var(--accent)" } },
    { word: "回傳", style: RETURNED_STYLE },
    { word: "還沒發生", style: { background: "transparent", border: "1.5px dashed var(--struct-border)" } },
];

const RISE_DURATION_MS = 700;

function prefersReducedMotion(): boolean {
    return typeof window !== "undefined" && typeof window.matchMedia === "function"
        ? window.matchMedia("(prefers-reduced-motion: reduce)").matches
        : false;
}

class CallGraph extends React.Component<{}, CallGraphState> {
    stageRef = React.createRef<HTMLDivElement>();
    activeRef = React.createRef<HTMLDivElement>();
    private _mounted = false;
    private riseTimers = new Map<number, { raf: number; timeout: any }>();
    // Positions from the most recent render (post-ghost-override), cached so
    // spawnRisingTokens (called from componentDidUpdate, after render) can
    // place tokens exactly where the nodes were actually drawn.
    private lastPosById: Map<number, Placed> | null = null;
    // Current line of the active node's operation area, from the previous
    // render — compared to detect a line change so the area can flash once.
    private lastOpLine: string | number | null = null;

    constructor(props: any) {
        super(props);
        // stageSize.w is unknown until mount (fix 1): rather than animating
        // the transform from an sc=0 guess to the real measured scale (a
        // visible zoom-from-nothing pop), `hasMeasured` gates the CSS
        // transition off until the first real measurement lands, so the
        // very first paint jumps straight to the correct transform.
        this.state = {
            call_graph_updated: 0, locals: [], paused_on_frame: null, expressions: [], hoverKey: null,
            viewMode: "global", views: { global: DEFAULT_VIEW, local: DEFAULT_VIEW }, dragging: false, stageSize: { w: 0, h: 360 }, stageH: STAGE_MAX_H,
            hasMeasured: false, activeH: NODE_H, risingTokens: [],
        };
        // @ts-expect-error statorgfc augmentation
        store.connectComponentState(this, ["call_graph_updated", "locals", "paused_on_frame", "expressions", "lesson_layout"]);
    }

    private appliedLayout: CallGraphLayout | undefined = undefined;
    /** 教案存的視角換了（載入教案、按記憶）就套用；沒有存過的教案回到預設。 */
    private applySavedView() {
        const saved: CallGraphLayout | undefined = this.state.lesson_layout?.callgraph;
        if (saved === this.appliedLayout) return;
        this.appliedLayout = saved;
        this.setState({
            viewMode: saved ? saved.mode : "global",
            views: { global: clampView(saved?.global), local: clampView(saved?.local) },
        });
    }

    private setView(change: Partial<GraphView>) {
        this.setState(s => ({ views: { ...s.views, [s.viewMode]: clampView({ ...s.views[s.viewMode], ...change }) } }));
    }

    // 拖曳舞台移動焦點。位移超過 4px 才算拖曳，否則放開時照舊是點節點跳行。
    private drag: { x: number; y: number; view: GraphView; moved: boolean } | null = null;
    private suppressClick = false;

    private onStageDown = (e: React.MouseEvent) => {
        if (e.button !== 0) return;
        e.preventDefault();
        this.suppressClick = false;
        this.drag = { x: e.clientX, y: e.clientY, view: this.state.views[this.state.viewMode], moved: false };
        window.addEventListener("mousemove", this.onDragMove);
        window.addEventListener("mouseup", this.endDrag);
    };

    private onDragMove = (e: MouseEvent) => {
        const d = this.drag;
        if (!d) return;
        const px = e.clientX - d.x, py = e.clientY - d.y;
        if (!d.moved && Math.abs(px) + Math.abs(py) <= 4) return;
        if (!d.moved) { d.moved = true; this.setState({ dragging: true }); }
        const { w, h } = this.state.stageSize;
        this.setView({ dx: d.view.dx + px / ((w || 1) * d.view.zoom), dy: d.view.dy + py / ((h || 1) * d.view.zoom) });
    };

    private endDrag = () => {
        window.removeEventListener("mousemove", this.onDragMove);
        window.removeEventListener("mouseup", this.endDrag);
        if (this.drag?.moved) {
            this.suppressClick = true;
            if (this._mounted) this.setState({ dragging: false });
        }
        this.drag = null;
    };

    componentDidMount() {
        this._mounted = true;
        this.measureStage();
        window.addEventListener("resize", this.measureStage);
        // 同側欄的資料結構視覺化等面板高度會變（有沒有 vector、長了幾格），
        // 所以監看側欄本身與面板區的尺寸，隨時重算舞台該多高。
        const RO = (window as any).ResizeObserver;
        const scroller = this.stageRef.current?.closest(".right-sidebar-content") as HTMLElement | null;
        if (RO && scroller) {
            this.sidebarRO = new RO(() => this.fitStageHeight());
            this.sidebarRO.observe(scroller);
            const panels = scroller.querySelector(".sidebar-collapsers");
            if (panels) this.sidebarRO.observe(panels);
        }
        this.fitStageHeight();
        this.applySavedView();
    }

    private sidebarRO: any = null;

    /** 舞台高度跟著側欄剩下的空間走，算法見 callGraphStage.ts。 */
    fitStageHeight = () => {
        const stage = this.stageRef.current;
        if (!stage || !this._mounted) return;
        const h = stageHeight(stage);
        if (h === null) return;
        if (Math.abs(h - this.state.stageH) >= 2) this.setState({ stageH: h });
    };

    componentWillUnmount() {
        this._mounted = false;
        window.removeEventListener("resize", this.measureStage);
        this.sidebarRO?.disconnect();
        this.endDrag();
        this.riseTimers.forEach(t => { cancelAnimationFrame(t.raf); clearTimeout(t.timeout); });
        this.riseTimers.clear();
    }

    componentDidUpdate() {
        this.measureStage();
        this.fitStageHeight();
        this.spawnRisingTokens();
        this.applySavedView();
    }

    // Dedup rising tokens per SNAPSHOT (via the call_graph_updated timestamp),
    // not per invId. invIds reset to 1 on program restart (createCallTree), so a
    // per-invId Set would wrongly suppress tokens after the first run; each
    // snapshot instead carries a fresh timestamp, making this restart-safe.
    private lastRiseUpdate = -1;

    // Spawn a rising "⇒value" token (mockup's flyValue()) for the nodes that
    // returned in the current snapshot. Reduced-motion users get the static
    // ↑value instead (see render), so skip the animation for them.
    private spawnRisingTokens() {
        if (!this._mounted || prefersReducedMotion()) return;
        const upd = this.state.call_graph_updated;
        if (upd === this.lastRiseUpdate) return;   // already handled this snapshot
        const posById = this.lastPosById;
        if (!posById) return;
        this.lastRiseUpdate = upd;
        const gv = (window as any).gdbgui_global_variable || {};
        const justReturned: number[] = gv.__just_returned || [];

        const toSpawn: RisingToken[] = [];
        justReturned.forEach(id => {
            const n = posById.get(id);
            if (!n || n.parentInvId == null || n.retValue === undefined) return;
            const p = posById.get(n.parentInvId);
            if (!p) return;
            toSpawn.push({
                id,
                childX: n.x + NODE_W / 2, childY: n.y,
                parentX: p.x + NODE_W / 2, parentY: p.y + NODE_H,
                value: n.retValue, phase: "start",
            });
        });
        if (toSpawn.length === 0) return;

        this.setState(s => ({ risingTokens: [...s.risingTokens, ...toSpawn] }));
        toSpawn.forEach(tok => {
            const raf = requestAnimationFrame(() => {
                if (!this._mounted) return;
                this.setState(s => ({
                    risingTokens: s.risingTokens.map(t => t.id === tok.id ? { ...t, phase: "end" } : t),
                }));
            });
            const timeout = setTimeout(() => {
                this.riseTimers.delete(tok.id);
                if (!this._mounted) return;
                this.setState(s => ({ risingTokens: s.risingTokens.filter(t => t.id !== tok.id) }));
            }, RISE_DURATION_MS + 150);
            this.riseTimers.set(tok.id, { raf, timeout });
        });
    }

    // The camera math needs the stage's actual pixel size (it's laid out at
    // width:100% by the surrounding panel, so it isn't known until mounted).
    measureStage = () => {
        const el = this.stageRef.current;
        if (!el || !this._mounted) return;
        // The active box grows with its @guide text; local mode needs its real height to show all of it.
        const boxH = this.activeRef.current ? this.activeRef.current.offsetHeight : 0;
        if (boxH > 0 && boxH !== this.state.activeH) this.setState({ activeH: boxH });
        const w = el.clientWidth, h = el.clientHeight;
        if (w !== this.state.stageSize.w || h !== this.state.stageSize.h || !this.state.hasMeasured) {
            this.setState({ stageSize: { w, h }, hasMeasured: true });
        }
    };

    // Expand an array/vector arg or local into [v0, v1, …] when expressions has
    // child values for it; otherwise return the raw value.
    private expand(funcName: string, varName: string, rawValue: any): string {
        const expressions = store.get("expressions") as any[] || [];
        const displayKey = funcName ? `${funcName}::${varName}` : varName;
        const exprObj = expressions.find((o: any) =>
            (o.expression === displayKey || o.expression === varName) && o.in_scope === "true");
        if (exprObj && exprObj.children && exprObj.children.length > 0) {
            return `[${exprObj.children.map((c: any) => c.value ?? "?").join(", ")}]`;
        }
        return rawValue ?? "?";
    }

    // Resolve the text + optional color override for one node.
    private resolveLabel(node: CallNode, isActive: boolean, showLine: boolean): { lines: string[]; color: string | null; ret: string | null } {
        const gv = (window as any).gdbgui_global_variable || {};
        const argsStr = (node.args || [])
            .map((a: any) => `${a.name}=${this.expand(node.func, a.name, a.value)}`)
            .join(", ");
        let lines = [`${node.func}(${argsStr})`];
        if (showLine && node.line) lines.push(`L${node.line}`);
        let color: string | null = null;

        // Teacher-authored custom labels for the active frame's current line.
        const custom = gv.__call_graph_custom_labels;
        if (isActive && custom && node.line && custom[node.line]) {
            const data = custom[node.line];
            const expressions = store.get("expressions") as any[] || [];
            let labelName: string = data.labelName;
            const extra: string[] = [];
            (data.vars || []).forEach((varName: string) => {
                const key = node.func ? `${node.func}::${varName}` : varName;
                const exprObj = expressions.find((o: any) => o.expression === key && o.in_scope === "true")
                    || expressions.find((o: any) => o.expression === varName && o.in_scope === "true");
                const value = exprObj ? this.expand(node.func, varName, exprObj.value) : "...";
                const ph = `{${varName}}`;
                if (labelName.includes(ph)) labelName = labelName.split(ph).join(value);
                else extra.push(`${varName} = ${value}`);
            });
            lines = [`[${labelName}]`, ...extra];
            if (data.color) color = String(data.color);
        }
        const ret = node.returned && node.retValue !== undefined ? `⇒ ${node.retValue}` : null;
        return { lines, color, ret };
    }

    render() {
        const gv = (window as any).gdbgui_global_variable || {};
        const nodes: CallNode[] = gv.__call_graph_nodes || [];
        const edges: CallEdge[] = gv.__call_graph_edges || [];
        const activeNodeId: number | null = gv.__active_node_id ?? null;
        const activeSet = new Set<number>(gv.__active_path || []);

        // Threads sets this when the stack at this stop was too deep to fold (runaway recursion, callTree.ts).
        const tooDeep: number = gv.__call_graph_too_deep || 0;
        if (tooDeep > 0) {
            return (
                <div data-testid="cg-too-deep" style={{ padding: "12px", color: "var(--ink-soft)", fontSize: "0.9em" }}>
                    這一步的呼叫堆疊有 {tooDeep} 層，超過 {CALL_TREE_MAX_DEPTH} 層，呼叫歷史圖畫不下，這一步先不畫。
                </div>
            );
        }

        if (nodes.length === 0) {
            return (
                <div style={{ padding: "12px", color: "var(--ink-soft)", fontStyle: "italic", fontSize: "0.9em" }}>
                    執行並逐步追蹤後，這裡會畫出函式呼叫樹。
                </div>
            );
        }

        const { placed, width, height } = layoutTree(nodes);

        // Ghost layout override: pin live nodes to their final positions (spec F7).
        const ghost = gv.__ghost as (import("./ghostTree").Ghost | null);
        let liveW = width, liveH = height, usingGhost = false;
        if (ghost) {
            const matched = placed.filter(p => ghost.posBySig.has(p.sig)).length;
            if (matched / placed.length >= 0.6) {
                usingGhost = true;
                placed.forEach(p => {
                    const pos = ghost.posBySig.get(p.sig);
                    if (pos) { p.x = pos.x; p.y = pos.y; }
                });
                liveW = Math.max(width, ghost.width);
                liveH = Math.max(height, ghost.height);
            }
        }
        const placedSigSet = new Set(placed.map(p => p.sig));

        const posById = new Map<number, Placed>(placed.map(p => [p.invId, p]));
        this.lastPosById = posById;

        // Active node's locals (excluding params) for the detail strip below.
        const activeNode = activeNodeId != null ? posById.get(activeNodeId) : undefined;
        const locals = (store.get("locals") as any[]) || [];
        let activeLocals: { name: string; value: string }[] = [];
        if (activeNode) {
            const paramNames = (activeNode.args || []).map((a: any) => a.name);
            activeLocals = locals
                .filter((l: any) => !paramNames.includes(l.name))
                .map((l: any) => ({ name: l.name, value: this.expand(activeNode.func, l.name, l.value) }));
        }

        // Active node's current-line @guide, focused in an "operation" area
        // below its header (local view only — spec P... node-operation-focus).
        const opLine: string | number | null = activeNode ? activeNode.line : null;
        const lineGuide = (gv.__line || {}) as Record<string | number, string>;
        const opRaw: string | undefined = opLine != null
            ? (lineGuide[opLine] ?? lineGuide[String(opLine)])
            : undefined;
        const opChanged = opLine !== this.lastOpLine;
        this.lastOpLine = opLine;
        // Frame-accurate {var} values for the active node's operation area: its
        // own args + that frame's locals, NOT the shared expressions store (whose
        // `knap::i`-style names collide across recursion frames — see guideText).
        const opOverrides: Record<string, string> = {};
        if (activeNode) {
            (activeNode.args || []).forEach((a: any) => { opOverrides[a.name] = String(a.value); });
            activeLocals.forEach(l => { opOverrides[l.name] = l.value; });
        }

        // Repeated-subproblem index and recursion depth — recomputed per render (≤30 nodes).
        const keyCounts = new Map<string, number>();
        placed.forEach(p => keyCounts.set(argKey(p), (keyCounts.get(argKey(p)) || 0) + 1));
        const currentKey = activeNode ? argKey(activeNode) : null;
        const recDepth = activeNode
            ? ((gv.__active_path as number[]) || []).filter(id => posById.get(id)?.func === activeNode.func).length
            : 0;

        // Call-site labels: L<line>, with ①② ordinals when siblings share a line.
        const CIRCLED = ["①", "②", "③", "④", "⑤", "⑥"];
        const siteLabels = new Map<string, string>();
        {
            const kidsByParent = new Map<number, Placed[]>();
            placed.forEach(p => {
                if (p.parentInvId == null) return;
                if (!kidsByParent.has(p.parentInvId)) kidsByParent.set(p.parentInvId, []);
                kidsByParent.get(p.parentInvId)!.push(p);
            });
            kidsByParent.forEach(children => {
                const byLine = new Map<string, Placed[]>();
                children.forEach(c => {
                    if (c.callSiteLine == null || c.callSiteLine === "") return;
                    const L = String(c.callSiteLine);
                    if (!byLine.has(L)) byLine.set(L, []);
                    byLine.get(L)!.push(c);
                });
                byLine.forEach((sibs, L) => {
                    sibs.sort((a, b) =>
                        parseInt(String(a.callSiteAddr ?? "0"), 16) - parseInt(String(b.callSiteAddr ?? "0"), 16));
                    sibs.forEach((c, i) => {
                        siteLabels.set(`${c.parentInvId}->${c.invId}`,
                            sibs.length > 1 ? `L${L}${CIRCLED[i] ?? i + 1}` : `L${L}`);
                    });
                });
            });
        }

        const { viewMode, stageSize } = this.state;
        const showGhost = usingGhost && viewMode === "global";
        const view = this.state.views[viewMode];
        const camera = applyView(cameraTransform(
            viewMode, liveW, liveH, stageSize.w, stageSize.h,
            activeNode ? { x: activeNode.x, y: activeNode.y, w: NODE_W, h: Math.max(NODE_H, this.state.activeH) } : null
        ), view, stageSize.w, stageSize.h);
        const tutorial = !!(window as any).initial_data?.tutorial;

        return (
            <div style={{ width: "100%", padding: "6px" }}>
                <div style={{ display: "flex", justifyContent: "space-between", alignItems: "center", flexWrap: "wrap", gap: "4px 10px", marginBottom: "4px" }}>
                    <div data-testid="cg-legend" style={{ display: "flex", gap: "10px", fontSize: "0.78em", color: "var(--ink-soft)" }}>
                        {LEGEND.map(l => (
                            <span key={l.word} style={{ whiteSpace: "nowrap" }}>
                                <span style={{
                                    display: "inline-block", width: "12px", height: "9px", borderRadius: "3px",
                                    marginRight: "4px", verticalAlign: "middle", boxSizing: "border-box", ...l.style,
                                }} />
                                {l.word}
                            </span>
                        ))}
                    </div>
                    <div style={{ display: "flex", alignItems: "center", gap: "6px", marginLeft: "auto", fontSize: "0.78em", color: "var(--ink-soft)" }}>
                        <label style={{ display: "flex", alignItems: "center", gap: "4px", margin: 0, fontWeight: 400, whiteSpace: "nowrap" }}
                            title="調整視角大小；在圖上按住滑鼠拖曳可以移動焦點">
                            大小
                            <input
                                type="range" data-testid="cg-zoom" aria-label="視角大小"
                                min={MIN_ZOOM * 100} max={MAX_ZOOM * 100} step={10}
                                value={Math.round(view.zoom * 100)}
                                onChange={e => this.setView({ zoom: Number(e.target.value) / 100 })}
                                style={{ width: "90px", margin: 0 }}
                            />
                            <span style={{ width: "36px", textAlign: "right" }}>{Math.round(view.zoom * 100)}%</span>
                        </label>
                        <button type="button" className="btn btn-default btn-sm" data-testid="cg-reset"
                            title="視角大小與焦點回到預設"
                            onClick={() => this.setView(DEFAULT_VIEW)}>重設</button>
                        {!tutorial && (
                            <button type="button" className="btn btn-default btn-sm" data-testid="cg-remember"
                                title="把全局、局部各自的大小與焦點寫進 //@ @layout 註解（再按「存到我的帳號」才會存檔）"
                                onClick={() => requestRemember("呼叫歷史圖的視角", callviewTokens({ mode: viewMode, ...this.state.views }))}>記憶</button>
                        )}
                    </div>
                    <div className="btn-group" role="group">
                        <button
                            type="button"
                            className={`btn btn-default btn-sm${viewMode === "global" ? " active" : ""}`}
                            onClick={() => this.setState({ viewMode: "global" })}
                        >全局</button>
                        <button
                            type="button"
                            className={`btn btn-default btn-sm${viewMode === "local" ? " active" : ""}`}
                            onClick={() => this.setState({ viewMode: "local" })}
                        >局部</button>
                    </div>
                </div>
                <div
                    ref={this.stageRef}
                    data-testid="cg-stage"
                    onMouseDown={this.onStageDown}
                    onClickCapture={e => {
                        if (this.suppressClick) { this.suppressClick = false; e.stopPropagation(); }
                    }}
                    style={{
                        cursor: this.state.dragging ? "grabbing" : "grab",
                        width: "100%", height: `${this.state.stageH}px`, overflow: "hidden",
                        border: "1px solid var(--line)", borderRadius: "10px",
                        background: "var(--paper)", position: "relative",
                    }}
                >
                    <div style={{
                        position: "absolute", top: 0, left: 0, width: `${liveW}px`, height: `${liveH}px`,
                        transformOrigin: "top left",
                        transform: `translate(${camera.tx}px, ${camera.ty}px) scale(${camera.sc})`,
                        // Suppress the transition on the very first render (fix 1): before
                        // measureStage() runs, stageSize is only a fallback guess, and
                        // animating from that guess to the real measurement would look
                        // like an unwanted pop/zoom. Only animate once a real measurement
                        // has landed.
                        transition: this.state.hasMeasured && !this.state.dragging ? "transform 0.6s cubic-bezier(0.33,0,0.2,1)" : "none",
                    }}>
                        <svg width={liveW} height={liveH} style={{ position: "absolute", inset: 0, pointerEvents: "none" }}>
                            <defs>
                                <marker id="cg-arrow" markerWidth="7" markerHeight="7" refX="6" refY="3" orient="auto">
                                    <path d="M0,0 L6,3 L0,6 Z" fill="var(--struct-border)" />
                                </marker>
                                <marker id="cg-arrow-active" markerWidth="7" markerHeight="7" refX="6" refY="3" orient="auto">
                                    <path d="M0,0 L6,3 L0,6 Z" fill="var(--accent)" />
                                </marker>
                            </defs>
                            {showGhost && ghost!.edges.map(e => {
                                const gn = ghost!.nodes;
                                const a = gn.find(n => n.invId === e.from);
                                const b = gn.find(n => n.invId === e.to);
                                if (!a || !b) return null;
                                const liveHasBoth = placedSigSet.has(a.sig) && placedSigSet.has(b.sig);
                                if (liveHasBoth) return null;
                                const pa = ghost!.posBySig.get(a.sig)!, pb = ghost!.posBySig.get(b.sig)!;
                                return (
                                    <line key={`ghost-${e.id}`}
                                        x1={pa.x + NODE_W / 2} y1={pa.y + NODE_H}
                                        x2={pb.x + NODE_W / 2} y2={pb.y}
                                        stroke="var(--struct-border)" strokeWidth={1}
                                        strokeDasharray="4 4" opacity={0.35} />
                                );
                            })}
                            {edges.map(e => {
                                const a = posById.get(e.from);
                                const b = posById.get(e.to);
                                if (!a || !b) return null;
                                // Global mode lights up the whole active ancestor path; local mode
                                // only lights the edge from the current node to its direct children.
                                const onPath = viewMode === "local"
                                    ? e.from === activeNodeId
                                    : activeSet.has(e.from) && activeSet.has(e.to);
                                const x1 = a.x + NODE_W / 2, y1 = a.y + NODE_H;
                                const x2 = b.x + NODE_W / 2, y2 = b.y;
                                return (
                                    <g key={e.id}>
                                        <line
                                            x1={x1} y1={y1} x2={x2} y2={y2 - 7}
                                            stroke={onPath ? "var(--accent)" : "var(--struct-border)"}
                                            strokeWidth={onPath ? 2 : 1}
                                            markerEnd={`url(#${onPath ? "cg-arrow-active" : "cg-arrow"})`}
                                        />
                                        {siteLabels.get(e.id) && (
                                            <text
                                                x={x1 + (x2 - x1) * 0.35 + 5}
                                                y={y1 + (y2 - y1) * 0.35}
                                                fill="var(--ink-faint)" fontSize={10}
                                                fontFamily="var(--font-mono)"
                                            >
                                                {siteLabels.get(e.id)}
                                            </text>
                                        )}
                                    </g>
                                );
                            })}
                            {/* Reduced-motion fallback: a static ↑value on the edge instead of
                                the animated rising token (see spawnRisingTokens). */}
                            {prefersReducedMotion() && ((gv.__just_returned as number[]) || []).map(id => {
                                const n = posById.get(id);
                                if (!n || n.parentInvId == null || n.retValue === undefined) return null;
                                const p = posById.get(n.parentInvId);
                                if (!p) return null;
                                const mx = (n.x + p.x) / 2 + NODE_W / 2 + 6;
                                const my = (n.y + p.y + NODE_H) / 2 + 4;
                                return (
                                    <text key={`ret-${id}`} x={mx} y={my} fill="var(--ok)"
                                        fontWeight={700} fontSize={12} fontFamily="var(--font-mono)">
                                        {`↑${n.retValue}`}
                                    </text>
                                );
                            })}
                        </svg>

                        {showGhost && ghost!.nodes.filter(n => !placedSigSet.has(n.sig)).map(n => {
                            const pos = ghost!.posBySig.get(n.sig)!;
                            return (
                                <div key={`ghost-${n.sig}`} data-ghost="1"
                                    style={{
                                        position: "absolute", left: `${pos.x}px`, top: `${pos.y}px`,
                                        width: `${NODE_W}px`, minHeight: `${NODE_H}px`, boxSizing: "border-box",
                                        borderRadius: "8px", border: "1.5px dashed var(--struct-border)",
                                        opacity: 0.4, background: "transparent", pointerEvents: "none",
                                        display: "flex", alignItems: "center", justifyContent: "center",
                                        fontSize: "0.7em", color: "var(--ink-soft)",
                                    }}>還沒發生</div>
                            );
                        })}

                        {placed.map(node => {
                            const isCurrent = node.invId === activeNodeId;
                            // Global mode: highlight the whole active ancestor path (indigo).
                            // Local mode: highlight only the current node's direct children —
                            // everything else (including ancestors) dims (design spec P4).
                            const onPath = viewMode === "local"
                                ? node.parentInvId === activeNodeId && !isCurrent
                                : activeSet.has(node.invId) && !isCurrent;
                            // Waiting = a caller on the current stack (active path) with a call still
                            // running below it. Mode-independent: local mode's onPath (direct children)
                            // is only a highlight and never means "waiting".
                            const isWaiting = activeSet.has(node.invId) && !isCurrent;
                            const { lines, color } = this.resolveLabel(node, isCurrent, viewMode === "global");
                            const stateWord = isCurrent ? "現在" : isWaiting ? "等下一層" : null;
                            const k = argKey(node);
                            const twins = (keyCounts.get(k) || 0) > 1;
                            const isTwin = this.state.hoverKey === k && twins;
                            const isRepeatHit = twins && !isCurrent && node.returned && currentKey === k;

                            let style: React.CSSProperties;
                            if (color) {
                                // 表裡的顏色是淡底，字用 --ink；表外的自訂色維持白字（可能是深色）。
                                const paint = highlightStyle(color);
                                style = { background: paint.bg, border: `1px solid ${paint.border}`, color: paint.known ? "var(--ink)" : "#fff", fontWeight: 600 };
                            } else if (isCurrent) {
                                style = { background: "var(--highlight)", border: "2px solid var(--highlight-strong)", color: "var(--ink)", fontWeight: 700 };
                            } else if (node.returned && !isWaiting) {
                                style = RETURNED_STYLE;
                            } else if (onPath || isWaiting) {
                                // isWaiting too: in local mode a waiting caller is not onPath, but the legend's
                                // 「等下一層」 swatch promises this style, so the word and the colour must agree.
                                style = { background: "var(--accent-soft)", border: "1px solid var(--accent)", color: "var(--ink)", fontWeight: 600 };
                            } else {
                                style = { background: "var(--empty-bg)", border: "1px solid var(--struct-border)", color: "var(--ink-faint)", fontWeight: 400 };
                            }

                            return (
                                <div
                                    key={node.invId}
                                    ref={isCurrent ? this.activeRef : undefined}
                                    title={lines.join("\n")}
                                    data-invid={node.invId}
                                    data-state={isCurrent ? "current" : onPath ? "active" : node.returned ? "returned" : "live"}
                                    data-ret={node.retValue}
                                    data-argkey={k}
                                    onMouseEnter={() => this.setState({ hoverKey: k })}
                                    onMouseLeave={() => this.setState({ hoverKey: null })}
                                    onClick={() => {
                                        const line = Number(node.line);
                                        const nav = (window as any).gdbgui_navigate_to_error;
                                        if (line > 0 && typeof nav === "function") nav(line, 1);
                                    }}
                                    style={{
                                        position: "absolute", left: `${node.x}px`, top: `${node.y}px`,
                                        width: `${NODE_W}px`, minHeight: `${NODE_H}px`, boxSizing: "border-box",
                                        padding: "6px 8px", borderRadius: "8px", fontFamily: "var(--font-mono)",
                                        fontSize: "0.78em", lineHeight: 1.35, textAlign: "center",
                                        display: "flex", flexDirection: "column", justifyContent: "center",
                                        overflow: "hidden", transition: "background 0.15s ease, border-color 0.15s ease, color 0.15s ease",
                                        cursor: "pointer",
                                        ...style,
                                        ...(isTwin ? { outline: "2px dashed var(--highlight-strong)", outlineOffset: 2 } : {}),
                                        ...(isRepeatHit ? { outline: "2px solid var(--danger)", outlineOffset: 2, boxShadow: "0 0 6px rgba(180, 35, 24, 0.45)" } : {}),
                                    }}
                                >
                                    {lines.map((l, i) => (
                                        <span key={i} style={{
                                            whiteSpace: "nowrap", overflow: "hidden", textOverflow: "ellipsis",
                                            fontSize: i === 0 ? "1em" : "0.86em",
                                            opacity: i === 0 ? 1 : 0.8,
                                        }}>{l}</span>
                                    ))}
                                    {stateWord && (
                                        <span style={{ fontSize: "0.82em", whiteSpace: "nowrap" }}>
                                            <span data-role="state">{stateWord}</span>
                                            {isCurrent && recDepth > 1 && `・第 ${recDepth} 層`}
                                        </span>
                                    )}
                                    {!stateWord && node.returned && (
                                        <span data-role="state" style={{ color: "var(--ok)", fontWeight: 700, fontSize: "0.9em", whiteSpace: "nowrap" }}>
                                            {node.retValue !== undefined ? `回傳 ${node.retValue}` : "回傳"}
                                        </span>
                                    )}
                                    {twins && (
                                        <span style={{
                                            position: "absolute", top: 1, right: 3, background: "var(--danger)",
                                            color: "#fff", fontSize: 10, fontWeight: 700,
                                            borderRadius: 8, padding: "0 5px", lineHeight: "15px",
                                        }}>
                                            ×{keyCounts.get(k)}
                                        </span>
                                    )}
                                    {isCurrent && viewMode === "local" && opRaw && (
                                        <div
                                            key={`op-${opLine}`}
                                            className={opChanged && !prefersReducedMotion() ? "cg-op-flash" : undefined}
                                            style={{
                                                borderTop: "1px dashed var(--highlight-strong)", marginTop: "4px", paddingTop: "4px",
                                                fontSize: "0.85em", lineHeight: 1.4, textAlign: "left", whiteSpace: "normal",
                                            }}
                                        >
                                            {resolveGuideSegments(opRaw, undefined, opOverrides).map((seg, i) => (
                                                <span key={i} style={seg.isValue ? { color: "var(--ok)", fontWeight: 700, background: "var(--surface)", borderRadius: 3, padding: "0 3px" } : undefined}>
                                                    {seg.text}
                                                </span>
                                            ))}
                                        </div>
                                    )}
                                </div>
                            );
                        })}

                        {this.state.risingTokens.map(tok => {
                            const atEnd = tok.phase === "end";
                            return (
                                <div key={`rise-${tok.id}`}
                                    style={{
                                        position: "absolute",
                                        left: `${atEnd ? tok.parentX : tok.childX}px`,
                                        top: `${atEnd ? tok.parentY : tok.childY}px`,
                                        transform: "translate(-50%, -100%)",
                                        opacity: atEnd ? 0 : 1,
                                        color: "var(--ok)", fontWeight: 700, fontSize: "12px",
                                        fontFamily: "var(--font-mono)", whiteSpace: "nowrap",
                                        pointerEvents: "none", zIndex: 5,
                                        transition: "top 0.7s ease-out, left 0.7s ease-out, opacity 0.7s ease-out",
                                    }}
                                >
                                    {`⇒${tok.value}`}
                                </div>
                            );
                        })}
                    </div>
                </div>

                {activeNode && activeLocals.length > 0 && (
                    <div style={{
                        marginTop: "6px", padding: "6px 10px", borderRadius: "8px",
                        background: "var(--accent-soft)", border: "1px solid var(--line)",
                        fontFamily: "var(--font-mono)", fontSize: "0.78em", color: "var(--ink)",
                    }}>
                        <span style={{ color: "var(--accent)", fontWeight: 600, marginRight: "8px" }}>
                            {activeNode.func} 區域變數
                        </span>
                        {activeLocals.map((l, i) => (
                            <span key={i} style={{ marginRight: "12px", whiteSpace: "nowrap" }}>
                                {l.name} = {l.value}
                            </span>
                        ))}
                    </div>
                )}
            </div>
        );
    }
}

export default CallGraph;
