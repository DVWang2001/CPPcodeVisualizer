import { parseGraphToken, parseGraphPosToken } from "../graphModel";

/** 教學頁的章節目錄與兩課圖模式範例：改了 gen_tutorial.py 卻忘了重新產生，或 token 寫錯時，畫面不會報錯，只會默默畫成表格。 */
const fs = require("fs"), path = require("path");
const dir = path.resolve(__dirname, "../../../static/tutorial");
const chapters = JSON.parse(fs.readFileSync(path.join(dir, "chapters.json"), "utf8"));
const projects: any[] = chapters.features.flatMap((f: any) => f.projects);
const source = (id: string) =>
  JSON.parse(fs.readFileSync(path.join(dir, projects.find(p => p.id === id).file), "utf8")).source_code as string;

test("only the free-practice lesson lets students edit code", () => {
  expect(projects.filter(p => p.editable).map(p => p.id)).toEqual(["h1"]);
  expect(projects.filter(p => "editable" in p && p.editable !== true)).toEqual([]);
});

test("every lesson file listed in chapters.json exists", () => {
  for (const p of projects) expect(fs.existsSync(path.join(dir, p.file))).toBe(true);
});

test.each(["c7", "c8"])("%s turns on graph mode with a token the panel accepts", id => {
  const tokens = source(id).match(/\bgraph:\S+/g) || [];
  expect(tokens).toHaveLength(1);
  expect(parseGraphToken(tokens[0]!.slice("graph:".length))).not.toBeNull();
});

test("c8 gives a valid position to every node of w", () => {
  const token = (source("c8").match(/\bgraphpos:(\S+)/) || [])[1];
  const pos = parseGraphPosToken(token);
  expect(pos).not.toBeNull();
  expect(pos!.matrix).toBe("w");
  const rows = source("c8").match(/vector<vector<int>> w = \{(.*)\};/)![1].match(/\{[^{}]*\}/g)!;
  expect(pos!.positions).toHaveLength(rows.length);
});
