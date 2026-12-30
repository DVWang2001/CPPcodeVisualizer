// Pure camera-transform math for the CallGraph "global / local" view toggle.
// The tree layout itself is fixed (see callGraphLayout.ts); only the camera
// (translate + scale of the whole tree) changes between modes and as the
// active node changes. Kept side-effect free so it's trivially unit-testable
// and reusable for the render-time transform string.

export type ViewMode = "global" | "local";

// Minimal box for the currently-active node, in the fixed layout's
// coordinate space (top-left x/y + node width/height).
export interface CameraBox {
    x: number;
    y: number;
    w: number;
    h: number;
}

export interface CameraResult {
    tx: number;
    ty: number;
    sc: number;
}

// Local mode shows the whole active box, enlarged to fill the stage but never
// more than LOCAL_MAX_SCALE, and keeps LOCAL_CONTEXT px (tree coordinates) above
// and below it so the caller and the callee stay partly in view.
const LOCAL_MAX_SCALE = 1.8;
const LOCAL_CONTEXT = 44;
const LOCAL_SIDE_MARGIN = 0.92;
// Global mode pads 10px from the top when fitting.
const GLOBAL_TOP_PAD = 10;
const GLOBAL_FIT_MARGIN = 0.92;

export function cameraTransform(
    mode: ViewMode,
    treeW: number,
    treeH: number,
    vw: number,
    vh: number,
    activeNode: CameraBox | null
): CameraResult {
    if (mode === "local" && activeNode) {
        const sc = Math.min(
            LOCAL_MAX_SCALE,
            vh / (activeNode.h + 2 * LOCAL_CONTEXT),
            (vw * LOCAL_SIDE_MARGIN) / activeNode.w
        );
        const tx = vw / 2 - (activeNode.x + activeNode.w / 2) * sc;
        const ty = vh / 2 - (activeNode.y + activeNode.h / 2) * sc;
        return { tx, ty, sc };
    }
    // Global mode (and local mode with no active node yet): fit the whole
    // fixed-layout tree into the viewport, centered horizontally.
    const sc = Math.min(vw / treeW, vh / treeH) * GLOBAL_FIT_MARGIN;
    const tx = (vw - treeW * sc) / 2;
    const ty = GLOBAL_TOP_PAD;
    return { tx, ty, sc };
}
