// 圖模式的畫面：把 graphModel.ts 算好的 model 畫成 SVG。顏色一律走 CSS 變數或 highlightStyle()。
import React from "react";
import { highlightStyle } from "./highlightColors";
import {
  GraphEdge,
  GraphModel,
  GraphNode,
  GraphNodeState,
  GRAPH_AUTO_LAYOUT_MAX,
  GRAPH_VIEW_HEIGHT,
  GRAPH_VIEW_WIDTH,
} from "./graphModel";

type NodePaint = { fill: string; stroke: string; dash?: string };

const DONE_PAINT = highlightStyle("blue");
const TENTATIVE_PAINT = highlightStyle("yellow");
const CHANGED_COLOR = highlightStyle("red").border;

const NODE_PAINT: Record<GraphNodeState, NodePaint> = {
  done: { fill: DONE_PAINT.bg, stroke: DONE_PAINT.border },
  tentative: { fill: TENTATIVE_PAINT.bg, stroke: TENTATIVE_PAINT.border },
  unreached: { fill: "var(--empty-bg)", stroke: "var(--ink-faint)", dash: "4 3" },
  plain: { fill: "var(--surface)", stroke: "var(--ink-soft)" },
};

const LEGEND: { state: GraphNodeState; text: string }[] = [
  { state: "done", text: "已確定" },
  { state: "tentative", text: "暫定" },
  { state: "unreached", text: "還沒碰到" },
];

/** 字的外圍描一圈底色，壓在線上也讀得到。 */
const HALO = { stroke: "var(--surface)", strokeWidth: 4, paintOrder: "stroke" };
/** 距離標籤的字級；舊值與新值也用同一個。 */
const LABEL_SIZE = 14;

function renderEdge(edge: GraphEdge, model: GraphModel) {
  const from = model.nodes[edge.a];
  const to = model.nodes[edge.b];
  const length = Math.hypot(to.x - from.x, to.y - from.y) || 1;
  const ux = (to.x - from.x) / length;
  const uy = (to.y - from.y) / length;
  // 兩個方向都有邊時各往自己的左手邊彎，才不會疊成一條
  const twoWay = edge.directed && model.edges.some(e => e.a === edge.b && e.b === edge.a);
  const bend = twoWay ? 28 : 0;
  const cx = (from.x + to.x) / 2 + uy * bend;
  const cy = (from.y + to.y) / 2 - ux * bend;

  const color = edge.highlight ? highlightStyle(edge.highlight).border : "var(--ink-faint)";
  const width = edge.highlight ? 5 : 1.5;

  // 有向邊停在箭頭底部；箭頭尖端碰到節點邊緣
  const tangent = Math.hypot(to.x - cx, to.y - cy) || 1;
  const tx = (to.x - cx) / tangent;
  const ty = (to.y - cy) / tangent;
  const head = edge.highlight ? 13 : 9;
  const tip = { x: to.x - tx * (model.nodeRadius + 1), y: to.y - ty * (model.nodeRadius + 1) };
  const base = { x: tip.x - tx * head, y: tip.y - ty * head };
  const end = edge.directed ? base : to;

  // 權重放在靠起點 42% 處：兩條長度相近的邊交叉時，放正中間會疊在一起
  const t = 0.42;
  const lx = (1 - t) * (1 - t) * from.x + 2 * t * (1 - t) * cx + t * t * to.x;
  const ly = (1 - t) * (1 - t) * from.y + 2 * t * (1 - t) * cy + t * t * to.y;

  const key = `${edge.a}-${edge.b}`;
  return {
    line: (
      <g key={key}>
        <path data-graph-edge={key} d={`M ${from.x} ${from.y} Q ${cx} ${cy} ${end.x} ${end.y}`}
          fill="none" stroke={color} strokeWidth={width} />
        {edge.directed && (
          <polygon fill={color}
            points={`${tip.x},${tip.y} ${base.x - ty * head * 0.5},${base.y + tx * head * 0.5} ${base.x + ty * head * 0.5},${base.y - tx * head * 0.5}`} />
        )}
      </g>
    ),
    weight: (
      <text key={key} x={lx} y={ly} textAnchor="middle" dominantBaseline="central" fontSize={12}
        fontWeight={edge.highlight ? 700 : 500} fill={edge.highlight ? color : "var(--ink-soft)"} {...HALO}>
        {String(edge.weight)}
      </text>
    ),
  };
}

/** 距離標籤放節點上方（-1）還是下方（1）：挑邊離得比較遠的那一側。 */
function labelSide(node: GraphNode, model: GraphModel): 1 | -1 {
  let up = 0;
  let down = 0;
  model.edges.forEach(e => {
    if (e.a !== node.id && e.b !== node.id) return;
    const other = model.nodes[e.a === node.id ? e.b : e.a];
    const dy = (other.y - node.y) / (Math.hypot(other.x - node.x, other.y - node.y) || 1);
    up = Math.max(up, -dy);
    down = Math.max(down, dy);
  });
  return down < up ? 1 : -1;
}

function renderNode(node: GraphNode, model: GraphModel) {
  const r = model.nodeRadius;
  const paint = NODE_PAINT[node.state];
  const changed = node.prevLabel !== undefined;
  const label = {
    x: node.x,
    y: node.y + labelSide(node, model) * (r + 14),
    textAnchor: "middle" as const,
    dominantBaseline: "central" as const,
    fontSize: LABEL_SIZE,
    fontWeight: 600,
  };
  return (
    <g key={node.id} data-graph-node={node.id} data-state={node.state}>
      {node.ring && (
        <circle cx={node.x} cy={node.y} r={r + 4} fill="none" stroke={highlightStyle(node.ring).border} strokeWidth={4} />
      )}
      <circle cx={node.x} cy={node.y} r={r} fill={paint.fill} stroke={paint.stroke} strokeWidth={2} strokeDasharray={paint.dash} />
      <text x={node.x} y={node.y} textAnchor="middle" dominantBaseline="central"
        fontSize={Math.max(7, r * 0.85)} fontWeight={700} fill="var(--ink)">
        {String(node.id)}
      </text>
      {/* 描邊另外畫在下面一層：跟字畫在一起的話，後一段字的描邊會蓋掉前一段的字 */}
      {node.label !== undefined && (
        <text {...label} {...HALO} fill="var(--surface)" aria-hidden="true">
          {changed ? `d=${node.prevLabel} → ${node.label}` : `d=${node.label}`}
        </text>
      )}
      {node.label !== undefined && (
        <text {...label} fill="var(--ink)">
          {changed ? (
            <React.Fragment>
              {"d="}
              <tspan fontSize={LABEL_SIZE} textDecoration="line-through" fill="var(--ink-soft)">{node.prevLabel}</tspan>
              {" → "}
              <tspan fontSize={LABEL_SIZE} fill={CHANGED_COLOR}>{node.label}</tspan>
            </React.Fragment>
          ) : (
            `d=${node.label}`
          )}
        </text>
      )}
    </g>
  );
}

export default function GraphView({ name, model }: { name: string; model: GraphModel }) {
  const edges = model.edges.map(e => renderEdge(e, model));
  const showLegend = model.nodes.some(node => node.state !== "plain");
  return (
    <div style={{ width: "100%", textAlign: "center" }}>
      <svg viewBox={`0 0 ${GRAPH_VIEW_WIDTH} ${GRAPH_VIEW_HEIGHT}`} role="img" aria-label={`${name} 的圖`}
        style={{ width: "100%", maxWidth: 560, overflow: "visible", fontFamily: "var(--font-mono)" }}>
        {edges.map(e => e.line)}
        {edges.map(e => e.weight)}
        {model.nodes.map(node => renderNode(node, model))}
      </svg>
      {showLegend && (
        <div style={{ display: "flex", justifyContent: "center", flexWrap: "wrap", gap: "14px", fontSize: "0.82em", color: "var(--ink-soft)" }}>
          {LEGEND.map(({ state, text }) => (
            <span key={state} style={{ display: "inline-flex", alignItems: "center", gap: "5px" }}>
              <span style={{
                width: 14, height: 14, borderRadius: "50%", boxSizing: "border-box", display: "inline-block",
                background: NODE_PAINT[state].fill,
                border: `2px ${NODE_PAINT[state].dash ? "dashed" : "solid"} ${NODE_PAINT[state].stroke}`,
              }} />
              {text}
            </span>
          ))}
        </div>
      )}
      {model.suggestPositions && (
        <div style={{ marginTop: "4px", fontSize: "0.75em", color: "var(--ink-soft)" }}>
          {`點數超過 ${GRAPH_AUTO_LAYOUT_MAX}，建議用 graphpos 指定座標`}
        </div>
      )}
    </div>
  );
}
