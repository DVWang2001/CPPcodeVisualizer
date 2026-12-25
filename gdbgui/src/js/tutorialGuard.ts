/**
 * 教學頁：程式碼不能改，只能改 `//@` 註解（自由練習那一課例外，見 attachTutorialGuard）。
 * 「程式碼」＝每一行第一個 `//` 之前的部分（去掉行尾空白）；`//` 之後都算註解，可以自由編輯。
 * 純函式，方便測試；SourceCode.tsx 負責接到 Monaco 上。
 */

/** 一行的程式碼部分（第一個 `//` 之前，去掉行尾空白）。 */
export function codePart(line: string): string {
  const i = line.indexOf("//");
  return (i >= 0 ? line.slice(0, i) : line).replace(/\s+$/, "");
}

/** 整份程式的「骨架」：每一行的程式碼部分。 */
export function skeletonOf(text: string): string[] {
  return text.split("\n").map(codePart);
}

/**
 * 新的內容只動了註解嗎？行數要一樣，每一行的程式碼部分要跟基準一樣。
 * 例外：行尾正在輸入第一個 `/`（`//@` 還沒打完）也算，不然沒辦法一個字一個字打出 `//@`。
 */
export function isCommentOnlyEdit(base: string[], text: string): boolean {
  const lines = text.split("\n");
  if (lines.length !== base.length) return false;
  return lines.every((l, i) => {
    if (codePart(l) === base[i]) return true;
    // 行尾剛打的第一個 `/`（可以前面隔著空白）
    const t = l.replace(/\s+$/, "");
    return t.endsWith("/") && t.slice(0, -1).replace(/\s+$/, "") === base[i];
  });
}

/**
 * 光標（沒選取）如果停在程式碼裡，要移到哪一欄？移到這一行的行尾（註解的位置）；
 * 不在程式碼裡就維持原欄位。行還是同一行，所以「點一行再按 Enter 執行到那一行」不受影響。
 */
export function snapColumn(line: string, col: number): number {
  const codeLen = codePart(line).length;
  return codeLen > 0 && col <= codeLen ? line.length + 1 : col;
}

export type Sel = { startLineNumber: number; startColumn: number; endLineNumber: number; endColumn: number };

/**
 * 這些選取範圍有沒有碰到程式碼的字元？有的話編輯器要暫時唯讀。
 * 游標在程式碼結尾之後（第 codeLen+1 欄起）是安全的：可以在那裡接上 `//@ …`。
 */
export function selectionTouchesCode(lines: string[], sels: Sel[]): boolean {
  return sels.some(s => {
    const isCaret = s.startLineNumber === s.endLineNumber && s.startColumn === s.endColumn;
    for (let ln = s.startLineNumber; ln <= s.endLineNumber; ln++) {
      const line = lines[ln - 1] ?? "";
      const codeLen = codePart(line).length;
      if (codeLen === 0) continue;
      // 這一行被選到的欄位區間 [a, b)（欄位從 1 起算，落在字元「之間」）。
      const a = ln === s.startLineNumber ? s.startColumn : 1;
      const b = ln === s.endLineNumber ? s.endColumn : line.length + 1;
      if (a === b) {
        // 游標（沒選取）：落在程式碼中間或剛好貼著第一個字元前面，打字會改到程式碼。
        if (isCaret && a <= codeLen) return true;
        continue;
      }
      // 有選取：只要選到的字元裡有程式碼的字元（起點落在程式碼內）就算。
      if (a <= codeLen) return true;
    }
    return false;
  });
}

/**
 * 把守門接到 Monaco 編輯器上（SourceCode.tsx 在教學頁掛載時呼叫）。兩層：
 * 游標碰到程式碼時編輯器自動唯讀（打字沒反應）；再加一道保險，任何改到程式碼的
 * 內容變更（貼上、拖放、undo…）一律還原到上一個合法狀態。
 * isEditable() 回傳 true 時（chapters.json 標了 `editable` 的課，例如自由練習）
 * 兩層都放開：程式碼和註解都能改，光標也不會被推到行尾。每次變更時才問，
 * 所以換課不用重新掛。回傳的函式在換課（程式整份換掉）時呼叫，讓下一次內容變更當作新的基準。
 */
export function attachTutorialGuard(editor: any, isEditable: () => boolean): () => void {
  const model = editor.getModel();
  let base: string[] | null = skeletonOf(editor.getValue());
  let lastGood: string = editor.getValue();
  let lastSel: any = editor.getSelections();
  let reverting = false;
  editor.onDidChangeModelContent(() => {
    if (reverting) return;
    const text: string = editor.getValue();
    if (isEditable()) {
      // 自由練習：什麼都能改。基準跟著走，之後若換回鎖住的課，換課時會重設。
      base = skeletonOf(text);
      lastGood = text;
      editor.updateOptions({ readOnly: false });
      return;
    }
    if (base === null) { base = skeletonOf(text); lastGood = text; return; }
    if (isCommentOnlyEdit(base, text)) { lastGood = text; return; }
    reverting = true;
    try {
      // executeEdits 在唯讀時會直接失敗；用 model 層的 pushEditOperations 才一定做得到。
      model.pushEditOperations([], [{ range: model.getFullModelRange(), text: lastGood }], () => null);
      if (lastSel) editor.setSelections(lastSel);
    } finally {
      reverting = false;
    }
  });
  // 光標不要停在程式碼裡（反正不能改）：移到同一行的行尾。行不變，所以點一行再按 Enter 照舊。
  // 滑鼠只在放開時才移，這樣拖曳選取（想複製程式碼）不會被打斷；方向鍵移進去就立刻移出。
  const snapCaret = () => {
    if (isEditable()) return;
    const sel = editor.getSelection();
    if (!sel || !sel.isEmpty()) return;
    const line: string = model.getLineContent(sel.positionLineNumber);
    const col = snapColumn(line, sel.positionColumn);
    if (col !== sel.positionColumn) editor.setPosition({ lineNumber: sel.positionLineNumber, column: col });
  };
  editor.onMouseUp(() => snapCaret());
  editor.onDidChangeCursorSelection((e: any) => {
    if (e && e.source === "keyboard") snapCaret();
    if (!reverting) lastSel = editor.getSelections();
    const touches = !isEditable() && selectionTouchesCode(model.getLinesContent(), editor.getSelections() || []);
    editor.updateOptions({ readOnly: touches, readOnlyMessage: { value: "教學頁的程式碼不能改，只能改 //@ 註解" } });
  });
  return () => { base = null; };
}
