import { attachTutorialGuard } from "../tutorialGuard";

/** 夠用的 Monaco 替身：一份文字、選取、唯讀旗標，以及三種事件。 */
function fakeEditor(initial: string) {
  let text = initial;
  let sel: any = { startLineNumber: 1, startColumn: 1, endLineNumber: 1, endColumn: 1, positionLineNumber: 1, positionColumn: 1, isEmpty: () => true };
  const options: any = { readOnly: false };
  const onContent: Array<() => void> = [];
  const onCursor: Array<(e: any) => void> = [];
  const model = {
    getLineContent: (n: number) => text.split("\n")[n - 1],
    getLinesContent: () => text.split("\n"),
    getFullModelRange: () => ({}),
    pushEditOperations: (_a: any, ops: any[]) => { text = ops[0].text; onContent.forEach(f => f()); }
  };
  const editor = {
    getModel: () => model,
    getValue: () => text,
    getSelections: () => [sel],
    setSelections: () => {},
    getSelection: () => sel,
    setPosition: (p: any) => { sel = { ...sel, positionLineNumber: p.lineNumber, positionColumn: p.column, startColumn: p.column, endColumn: p.column }; },
    updateOptions: (o: any) => Object.assign(options, o),
    onDidChangeModelContent: (f: () => void) => onContent.push(f),
    onDidChangeCursorSelection: (f: (e: any) => void) => onCursor.push(f),
    onMouseUp: () => {}
  };
  return {
    editor,
    options,
    /** 使用者打字：整份換成 next，觸發內容變更事件。 */
    type(next: string) { text = next; onContent.forEach(f => f()); },
    /** 游標移到 (line, col)，觸發選取變更事件。 */
    caret(line: number, col: number) {
      sel = { startLineNumber: line, endLineNumber: line, startColumn: col, endColumn: col, positionLineNumber: line, positionColumn: col, isEmpty: () => true };
      onCursor.forEach(f => f({ source: "mouse" }));
    },
    text: () => text
  };
}

const LESSON = "int main() {\n    int sum = 0;\n    return 0;\n}";

describe("attachTutorialGuard", () => {
  test("a locked lesson reverts a code edit but keeps a comment edit", () => {
    const f = fakeEditor(LESSON);
    attachTutorialGuard(f.editor, () => false);
    const commented = LESSON.replace("int sum = 0;", "int sum = 0;   //@ @tts [next] hi");
    f.type(commented);
    expect(f.text()).toBe(commented);
    f.type(commented.replace("int sum = 0;", "int sum = 5;"));
    expect(f.text()).toBe(commented);
  });

  test("a locked lesson goes read-only while the caret sits in code", () => {
    const f = fakeEditor(LESSON);
    attachTutorialGuard(f.editor, () => false);
    f.caret(2, 6);
    expect(f.options.readOnly).toBe(true);
  });

  test("an editable lesson keeps code edits, added lines and never goes read-only", () => {
    const f = fakeEditor(LESSON);
    attachTutorialGuard(f.editor, () => true);
    const changed = LESSON.replace("int sum = 0;", "int sum = 5;\n    sum += 1;");
    f.type(changed);
    expect(f.text()).toBe(changed);
    f.caret(2, 6);
    expect(f.options.readOnly).toBe(false);
  });

  test("leaving the editable lesson locks the next one against its own code", () => {
    let editable = true;
    const f = fakeEditor(LESSON);
    const reset = attachTutorialGuard(f.editor, () => editable);
    f.type(LESSON.replace("int sum = 0;", "int sum = 9;"));
    // 換到一般的課：TutorialShell 先關旗標，gdbgui_apply_bundle 先重設基準再整份換掉
    editable = false;
    reset();
    const next = "int main() {\n    int k = 1;\n    return 0;\n}";
    f.type(next);
    expect(f.text()).toBe(next);
    f.type(next.replace("int k = 1;", "int k = 2;"));
    expect(f.text()).toBe(next);
  });
});
