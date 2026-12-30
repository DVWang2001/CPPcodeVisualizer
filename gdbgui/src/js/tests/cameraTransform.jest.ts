import { cameraTransform } from "../cameraTransform";

test("global mode fits the whole tree, centered horizontally", () => {
    const r = cameraTransform("global", 300, 200, 600, 400, null);
    // sc = min(600/300, 400/200) * 0.92 = 1.84
    expect(r.sc).toBeCloseTo(1.84, 5);
    // tx = (600 - 300*1.84)/2 = 24
    expect(r.tx).toBeCloseTo(24, 5);
    expect(r.ty).toBe(10);
});

test("global mode ignores an active node (whole tree still fits)", () => {
    const withActive = cameraTransform("global", 300, 200, 600, 400, { x: 100, y: 80, w: 150, h: 50 });
    const withoutActive = cameraTransform("global", 300, 200, 600, 400, null);
    expect(withActive).toEqual(withoutActive);
});

test("local mode enlarges the active node and centers it, up to 1.8x", () => {
    const r = cameraTransform("local", 300, 200, 600, 400, { x: 100, y: 80, w: 150, h: 50 });
    expect(r.sc).toBe(1.8);
    // the box center (175, 105) lands on the stage center (300, 200)
    expect(175 * r.sc + r.tx).toBeCloseTo(300, 5);
    expect(105 * r.sc + r.ty).toBeCloseTo(200, 5);
});

test.each([[710, 170, 103], [710, 170, 220], [710, 300, 90], [150, 400, 60]])(
    "local mode never cuts the active box (stage %ix%i, box height %i)", (vw, vh, h) => {
        const box = { x: 500, y: 300, w: 150, h };
        const r = cameraTransform("local", 900, 700, vw, vh, box);
        expect(box.y * r.sc + r.ty).toBeGreaterThanOrEqual(0);
        expect((box.y + h) * r.sc + r.ty).toBeLessThanOrEqual(vh);
        expect(box.x * r.sc + r.tx).toBeGreaterThanOrEqual(0);
        expect((box.x + box.w) * r.sc + r.tx).toBeLessThanOrEqual(vw);
    });

test("local mode with no active node falls back to global fit", () => {
    const r = cameraTransform("local", 300, 200, 600, 400, null);
    expect(r.sc).toBeCloseTo(1.84, 5);
    expect(r.tx).toBeCloseTo(24, 5);
    expect(r.ty).toBe(10);
});
