import { stageHeight, STAGE_MIN_H, STAGE_MAX_H } from "../callGraphStage";

const size = (el: Element, props: Record<string, number>) =>
  Object.keys(props).forEach(k => Object.defineProperty(el, k, { configurable: true, value: props[k] }));

// jsdom has no layout, so every height is set by hand.
function sidebar(o: { client: number; panels: number; stage: number; quiz?: number; body?: number; content?: number }) {
  const host = document.createElement("div");
  host.innerHTML = `<div class="right-sidebar-content">
    <div class="live-quiz-slot-flex" style="min-height:40px">${o.quiz ? "<div class='q'></div>" : ""}</div>
    <div class="sidebar-collapsers"><div id="callgraph"><div class="cg"><div class="stage"></div></div></div></div></div>`;
  document.body.appendChild(host);
  const q = (s: string) => host.querySelector(s) as HTMLElement;
  // short content: the browser reports scrollHeight === clientHeight
  size(q(".right-sidebar-content"), { clientHeight: o.client, scrollHeight: o.client });
  size(q(".sidebar-collapsers"), { offsetHeight: o.panels });
  size(q(".stage"), { offsetHeight: o.stage });
  if (o.quiz) size(q(".q"), { offsetHeight: o.quiz });
  if (o.body) {
    q("#callgraph").style.height = `${o.body}px`;
    size(q("#callgraph"), { clientHeight: o.body });
    size(q(".cg"), { offsetHeight: o.content! });
  }
  return q(".stage");
}

test("a stage that shrank grows back once the sidebar has room", () => {
  // 434 - 40 (quiz slot minimum) - (320 - 170) = 244
  expect(stageHeight(sidebar({ client: 434, panels: 320, stage: 170 }))).toBe(244);
});

test("the result does not depend on the current stage height", () => {
  expect(stageHeight(sidebar({ client: 434, panels: 394, stage: 244 }))).toBe(244);
});

test("an open live quiz keeps the height its content needs", () => {
  expect(stageHeight(sidebar({ client: 700, panels: 320, stage: 170, quiz: 200 }))).toBe(350);
});

test("a panel whose height RightSidebar assigned is filled", () => {
  // 380 - (260 - 170) = 290
  expect(stageHeight(sidebar({ client: 434, panels: 434, stage: 170, body: 380, content: 260 }))).toBe(290);
});

test("clamped to the minimum and maximum; null outside the sidebar", () => {
  expect(stageHeight(sidebar({ client: 300, panels: 600, stage: 170 }))).toBe(STAGE_MIN_H);
  expect(stageHeight(sidebar({ client: 2000, panels: 320, stage: 170 }))).toBe(STAGE_MAX_H);
  expect(stageHeight(document.createElement("div"))).toBeNull();
});
