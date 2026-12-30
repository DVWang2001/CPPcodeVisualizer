/**
 * A component to render source code, assembly, and break points
 */

import { store } from "statorgfc";
import React from "react";
import MonacoEditor from "@monaco-editor/react";
import FileOps from "./FileOps";
import Breakpoints from "./Breakpoints";
import Memory from "./Memory";
import MemoryLink from "./MemoryLink";
import constants from "./constants";
import Actions from "./Actions";
import { global_variable } from "./global_variable";
import VisualizerHelper from "./VisualizerHelper";
import GdbApi from "./GdbApi";
import { parseAnnotations, parseLineAnnotation, upsertLineAnnotation } from "./sourceAnnotations";
import { nearestRunnableLine, isRunnableLine, decideEnter, Visit } from "./runToLine";
import { lineVisitCount } from "./localEngine";
import { attachTutorialGuard } from "./tutorialGuard";
import { normalizeBundle } from "./bundleAdapter";
import { toFrontendBreakpoints } from "./lessonGen";
import { dropOutOfRange, shiftBreakpoints } from "./breakpointShift";
import ReactDOM from "react-dom";
import LineAnnotationPanel, { LinePanelDraft } from "./LineAnnotationPanel";
import { lineIdentifiers } from "./lineIdentifiers";
import { parseForHeader, segRange } from "./forHeader";
import { parsePullToken, parseCrossPullToken } from "./pullAnim";
import { parseGraphPosToken, parseGraphToken } from "./graphModel";
import LessonGenPanel from "./LessonGenPanel";
import LessonCommitDialog from "./LessonCommitDialog";
import LessonHistoryDialog from "./LessonHistoryDialog";
import QuizAuthoringDialog from "./QuizAuthoringDialog";
import LessonSaveDialog from "./LessonSaveDialog";
import AutosavePromptDialog from "./AutosavePromptDialog";
import ToolbarHost from "./ToolbarHost";
import { firstStopLine, REMEMBER_EVENT, syncLessonLayout, writeLayoutTokens } from "./lessonLayout";
import LayoutMenu from "./LayoutMenu";
import LiveQuizPanel from "./LiveQuizPanel";
import { resolveContainerAutoOpenSuppression } from "./containerAutoOpenGate";
import { cloneQuiz, QuizSpec, validateQuiz } from "./quizSchema";
import { forcePanelChecked } from "./sidebarSelection";
import {
  hasSnapshotChanges,
  LessonBundle,
  needsLessonVersionReload,
  LessonSnapshot,
  mergeLessonBundle,
  VersionSummary,
  HELLO_WORLD_TEMPLATE,
  isUntouchedTemplate,
  newDraftBundle,
} from "./lessonVersion";

type State = any;

/**
 * 側欄裡即時課堂面板的掛載點。
 *
 * 面板以前是程式碼上方的常駐橫幅，整堂課佔著約 250px，而其中最大的 QR 只有開場
 * 那 30 秒有人看。搬進側欄之後程式碼區拿回完整高度。
 */
function liveQuizSlot(): Element | null {
  return document.getElementById("live-quiz-slot");
}


// 空白編輯器顯示的預設程式。存檔路徑也要看它，才擋得住「開了編輯器就按儲存」
// 產出的一堆 Hello World 教案。
// 模板字串搬到 lessonVersion.ts，和存檔守門用的是同一份——分成兩地遲早會有
// 一邊被改掉，而症狀是守門默默失效。
const DEFAULT_TEMPLATE = HELLO_WORLD_TEMPLATE;

const escapeHtml = (s: string) =>
  s.replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;");

class SourceCode extends React.Component<{}, State> {
  static el_code_container = null; // todo: no jquery
  static el_code_container_node = null;
  static code_container_node = null;
  static view_more_top_node = null;
  static view_more_bottom_node = null;

  private initialFullname: string | null = null;

  /** pop:/pull: 動畫類 @layout token 若被 [anim] 標記延後，暫存在這裡等 TTS
   *  播到那個點再一起觸發（見 applyLayout 跟 _flushPendingAnimTokens）。 */
  private _pendingAnimTokens: Array<{ key: string; val: string }> = [];

  /** componentDidMount 發現本機有自動存檔時，先存在這裡、彈 AutosavePromptDialog
   *  問使用者要不要用，不直接套用（見那邊的註解為什麼）。使用者選「繼續」才由
   *  _continueAutosaveDraft 真的套進編輯器；選「捨棄」就丟掉，維持空白範本。 */
  private _pendingAutosaveBundle: LessonBundle | null = null;

  constructor() {
    // @ts-expect-error ts-migrate(2554) FIXME: Expected 1-2 arguments, but got 0.
    super();

    this.state = {
      lineCount: 0,
      hoverLine: null as number | null, // gutter breakpoint-hover highlight (not panel-related)
      linePanel: null as null | {
        lineNum: number;
        mode: "simple" | "advanced";
        draft: LinePanelDraft;
        candidates: string[];
      },
      showLessonGen: false,
      showLessonCommit: false,
      showLessonHistory: false,
      showAutosavePrompt: false,
      autosaveSavedAt: null as number | null,
      showQuizAuthoring: false,
      // 預設勾選：面板一開始就在側欄等著，教師按「重新執行」就能開課。
      // 勾選只是「顯示面板」，不會自己建立課堂——建立課堂會產 QR、讓學生加入、
      // 寫進資料庫，那必須由重新執行（或面板裡的按鈕）明確觸發。
      showLiveQuiz: true,
    };
    // @ts-expect-error ts-migrate(2339) FIXME: Property 'connectComponentState' does not exist on... Remove this comment to see the full error message
    store.connectComponentState(this, [
      "fullname_to_render",
      "cached_source_files",
      "missing_files",
      "disassembly_for_missing_file",
      "line_of_source_to_flash",
      "paused_on_frame",
      "breakpoints",
      "source_code_state",
      "make_current_line_visible",
      "source_code_selection_state",
      "inferior_binary_path",
      "source_linenum_to_display_start",
      "source_linenum_to_display_end",
      "max_lines_of_code_to_fetch",
      "source_code_infinite_scrolling",
      "tts_subtitle",
      "edit_mode",
      "inferior_program",
      "compile_errors",
      "runtime_error",
      "user_source_fullname",
      "monaco_font_size",
      "for_sub_step",
    ]);

    // bind methods
    this.get_body_assembly_only = this.get_body_assembly_only.bind(this);
    this._get_source_line = this._get_source_line.bind(this);
    this._get_assm_row = this._get_assm_row.bind(this);
    this.click_gutter = this.click_gutter.bind(this);
    this.is_gdb_paused_on_this_line = this.is_gdb_paused_on_this_line.bind(this);
  }

  /**
   * 教學頁：在任何一行按 Enter，直接執行到那一行並停住。
   *  - 那一行不會被執行（空行、標頭…）就改停在往下第一個會執行的行。
   *  - 斷點只留目標行這一個，教案原有的斷點不會半路攔下來。
   *  - 目標行以前所有行的 open:/close: 先套一遍（中間沒停過，面板不會自己開），
   *    停下來時目標行自己的 @layout 由 componentDidUpdate 照常再套。
   */
  replayToLine = (clicked: number) => {
    this.refreshAnnotationGlobals();
    const lines: string[] = this.editorInstance?.getModel?.()?.getLinesContent?.() || [];
    const line = nearestRunnableLine(lines, clicked);
    const code: string = this.editorInstance?.getValue?.() || "";
    const pausedLine =
      this.state.inferior_program === constants.inferior_states.paused && this.state.paused_on_frame
        ? Number(this.state.paused_on_frame.line)
        : null;

    // 旁白的 [next]/[continue] 不可以把「停在這一行」推走；按 Restart 才會放開（見 gdbgui_before_run）。
    (window as any).gdbgui_tutorial_hold = true;

    // 同一行、程式沒改、還停在那裡 → 進到下一次（-exec-continue 就是下一次命中）。
    if (decideEnter(this._visit, line, code, pausedLine) === "continue" && this._visit) {
      this._visit.k += 1;
      this._emitVisit();
      GdbApi.click_continue_button();
      return;
    }

    this._applyLayoutsBefore(line);
    store.set("breakpoints", []);
    Breakpoints.add_breakpoint(this.state.fullname_to_render, line);
    // n 要等這次停下來、引擎軌迹錄好才數得出來（見 componentDidUpdate）。
    this._visit = { requested: line, line, code, k: 1, n: null };
    this._visitPending = true;
    this._emitVisit();
    this._replaying = true;
    GdbApi.click_run_button();
  };

  /**
   * 教學頁：程式碼不能改，只能改 `//@` 註解（見 tutorialGuard.ts 的 attachTutorialGuard）。
   * chapters.json 標了 `editable` 的課（自由練習），TutorialShell 會把
   * window.gdbgui_tutorial_editable 設成 true，這時程式碼也能改。
   * 換課（程式整份換掉）時基準要重設，見 gdbgui_apply_bundle。
   */
  _resetTutorialBase: (() => void) | null = null;
  _installTutorialGuard = (editor: any) => {
    this._resetTutorialBase = attachTutorialGuard(editor, () => (window as any).gdbgui_tutorial_editable === true);
  };

  _visit: Visit | null = null;
  _visitPending = false;
  _replaying = false;
  _lessonBreakpoints: any[] = [];

  /** 教學頁目錄上的「第 k / n 次進入」徽章靠這個事件更新。 */
  _emitVisit = () => {
    const v = this._visit;
    window.dispatchEvent(
      new CustomEvent("tutorial-visit", { detail: v ? { line: v.line, k: v.k, n: v.n } : null })
    );
  };

  /** Run/Restart 之前呼叫（GdbApi.click_run_button）。自己按 Enter 觸發的 Run 放行；
   *  使用者按 Restart：換回教案原本的起點斷點、放開旁白的自動播放，讓它從頭播到尾。 */
  _beforeRun = () => {
    if (this._replaying) {
      this._replaying = false;
      return;
    }
    (window as any).gdbgui_tutorial_hold = false;
    this._visit = null;
    this._visitPending = false;
    this._emitVisit();
    const bps = this._lessonBreakpoints.map(b => ({ ...b }));
    store.set("breakpoints", bps);
    // 起點斷點之前的行（例如 `int main() {` 上寫的 @layout open:…）不會被停到，
    // 它們的面板設定要先套一遍，跟按 Enter 時一樣。
    this.refreshAnnotationGlobals();
    this._applyHeaderLayouts();
  };

  /**
   * 程式一開始真正執行的是 main 的第一個可執行行；在它之前、本身不會被停到的行
   * （`int main() {` 標頭、空行…）寫的 @layout 沒有機會觸發，這裡先套一遍。
   * 會被停到的行等停到時自己套，不在這裡重複。
   */
  _applyHeaderLayouts = () => {
    const lines: string[] = this.editorInstance?.getModel?.()?.getLinesContent?.() || [];
    const mainIdx = lines.findIndex(l => /^\s*int\s+main\s*\(/.test(l));
    if (mainIdx < 0) return;
    const first = nearestRunnableLine(lines, mainIdx + 2);
    const layoutMap: Record<string, string> = (global_variable as any).__layout || {};
    Object.keys(layoutMap)
      .map(Number)
      .filter(k => k < first && !isRunnableLine(lines[k - 1] || ""))
      .sort((a, b) => a - b)
      .forEach(k => this.applyLayout(k, { panelsOnly: true }));
  };

  /** 套用第 line 行以前所有行的 @layout（只要面板狀態，不重播 pop/pull 動畫）。 */
  _applyLayoutsBefore = (line: number) => {
    const layoutMap: Record<string, string> = (global_variable as any).__layout || {};
    Object.keys(layoutMap)
      .map(Number)
      .filter(k => k < line)
      .sort((a, b) => a - b)
      .forEach(k => this.applyLayout(k, { panelsOnly: true }));
  };

  /** 這次停下來之後算出 n（這一行總共會被停到幾次）。 */
  _finishVisit = () => {
    const v = this._visit;
    if (!v || !this._visitPending) return;
    const f = this.state.paused_on_frame;
    if (!f) return;
    this._visitPending = false;
    v.line = Number(f.line);
    v.n = lineVisitCount(v.line);
    this._emitVisit();
  };

  refreshAnnotationGlobals = () => {
    const code = this.editorInstance?.getValue?.() || "";
    const { guide, tts, layout, bug } = parseAnnotations(code);
    (global_variable as any).__line = guide;
    (global_variable as any).__tts = tts;
    (global_variable as any).__layout = layout;
    (global_variable as any).__bug = bug;
    // 右側欄（教學頁預告 layout 會開的面板）要立刻重畫，不必等到下一次 Enter／Restart。
    window.dispatchEvent(new CustomEvent("gdbgui-layout-updated"));
    syncLessonLayout(layout);
  };

  componentDidMount() {
    // 側欄的即時課堂掛載點是兄弟元件畫出來的，掛載順序不保證。第一次 render 時
    // 它可能還不存在，portal 會被略過；排一次重畫把面板補上去。
    setTimeout(() => this.forceUpdate(), 0);
    window.addEventListener(REMEMBER_EVENT, this._onRememberLayout);

    // @tts 裡的 [anim] 標記播到時，VisualizerHelper 呼叫這裡把延後的 pop:/pull:
    // 一次觸發（見 applyLayout 怎麼判斷要不要延後）。gdbgui_flush_pending_anim
    // 是保險：如果這次選中的 tts 變體其實沒有 [anim]（例如多次進入語法 @N 選到
    // 別的分支），播放正常結束時還是要把延後的動畫補放出來，不能讓它憑空消失。
    (window as any).gdbgui_on_tts_anim_marker = () => this._flushPendingAnimTokens();
    (window as any).gdbgui_flush_pending_anim = () => this._flushPendingAnimTokens();
    // /?lesson=<id>：從教案庫或個人檔案頁點進來的。伺服器上的那一篇優先於
    // localStorage 的 autosave——使用者剛剛才明確選了要開哪一篇教案。
    // 教學頁：章節目錄（TutorialShell）用這個橋把靜態教案 bundle 套進編輯器，
    // 並且不讀 autosave（見 saveAutosave）。
    if ((window as any).initial_data?.tutorial) {
      (window as any).gdbgui_apply_bundle = (b: any) => {
        this._resetTutorialBase?.(); // 整份程式換掉：下一次內容變更當作新的基準
        const r = this.applyProjectBundle(b);
        // Restart 要回到的起點斷點（見 _beforeRun）；換教案就清掉上一個教案的步進狀態。
        this._lessonBreakpoints = (store.get("breakpoints") || []).map((x: any) => ({ ...x }));
        this._visit = null;
        this._visitPending = false;
        (window as any).gdbgui_tutorial_hold = false;
        this._emitVisit();
        return r;
      };
      (window as any).gdbgui_before_run = this._beforeRun;
      return;
    }
    const requestedLesson = this.lessonIdFromUrl();
    if (requestedLesson !== null) {
      window.addEventListener("beforeunload", this.saveAutosave);
      this.loadLessonFromServer(requestedLesson);
      return;
    }

    // 本機有自動存檔：不要默默套用。它跟教案庫載入的畫面長得一模一樣，
    // 使用者沒有任何辦法從畫面上分辨現在看到的是本機草稿還是教案庫的哪一篇
    // ——這正是「教案明明更新了，重新整理卻還是看到舊的」那類回報的根源
    // （Ctrl+Shift+R 只清 HTTP cache，不會清這份 localStorage）。改成明確問
    // 一次：安全網還在，但「要不要用它」變成看得到、自己選的動作（見
    // AutosavePromptDialog、_continueAutosaveDraft/_discardAutosaveDraft）。
    try {
      const raw = JSON.parse(localStorage.getItem("gdbgui_autosave") || "null");
      if (raw && (raw.source_code || raw.line_data)) {
        const v2 = normalizeBundle(raw);
        // if we upgraded a v1 bundle, persist the v2 form back
        if (raw.line_data) localStorage.setItem("gdbgui_autosave", JSON.stringify(v2));
        this._pendingAutosaveBundle = v2;
        this.setState({
          showAutosavePrompt: true,
          autosaveSavedAt: typeof raw.savedAt === "number" ? raw.savedAt : null,
        } as any);
        window.addEventListener("beforeunload", this.saveAutosave);
        return;
      }
    } catch (_) {}

    // No autosave found: guide/tts/layout now live inside the source text itself
    // (as trailing //@ comments), so there is nothing separate to restore here.
    // refreshAnnotationGlobals() (called on editor mount) will parse whatever
    // source text loads and populate the globals from it.
    window.addEventListener("beforeunload", this.saveAutosave);
  }

  editorInstance: any = null;
  monaco: any = null;
  decorations: any[] = [];
  directiveDecorations: string[] = [];
  _autosaveTimer: any = null;
  panelZoneId: string | null = null;
  panelDomNode: HTMLDivElement | null = null;
  panelListeners: { dispose: () => void }[] = [];
  annotWidget: any = null;
  annotWidgetDom: HTMLElement | null = null;
  annotWidgetLine: number | null = null;

  // Column the ✎ widget anchors to on a line: at the `//@` start if present,
  // else just past the end of the code (where a new //@ would be added).
  _annotWidgetColumn = (line: number): number => {
    const model = this.editorInstance?.getModel();
    if (!model) return 1;
    const text = model.getLineContent(line);
    const idx = text.indexOf("//@");
    if (idx !== -1) return idx + 1;
    return text.replace(/\s+$/, "").length + 2;
  };

  refreshDirectiveDecorations = () => {
    if (!this.editorInstance || !this.monaco) return;
    const model = this.editorInstance.getModel();
    if (!model) return;
    const decos: any[] = [];
    const total = model.getLineCount();
    for (let ln = 1; ln <= total; ln++) {
      const text = model.getLineContent(ln);
      const idx = text.indexOf("//@");
      if (idx === -1) continue;
      decos.push({
        range: new this.monaco.Range(ln, idx + 1, ln, text.length + 1),
        options: { inlineClassName: "gdbgui-directive-comment" },
      });
    }
    this.directiveDecorations = this.editorInstance.deltaDecorations(this.directiveDecorations, decos);
  };

  componentWillUnmount() {
    window.removeEventListener("beforeunload", this.saveAutosave);
    window.removeEventListener(REMEMBER_EVENT, this._onRememberLayout);
    if (this._autosaveTimer) clearTimeout(this._autosaveTimer);
    this.closeLinePanel();
  }

  /** 按了「記住布局」或呼叫歷史圖的「記憶」：把設定寫進 //@ @layout 註解。 */
  _onRememberLayout = (e: Event) => {
    const { what, tokens } = (e as CustomEvent).detail;
    const say = (text: string, ok: boolean) => this.setState({ lessonSaveNotice: { text, ok } } as any);
    if (this.liveQuizVersionLock) return say("課堂進行中不能修改教案。", false);
    if (this.isReadOnlyLesson()) return say("這是別人的教案，請先「存到我的帳號」複製一份，再記住布局。", false);
    const model = this.editorInstance?.getModel?.();
    if (!model || !this.monaco) return say("編輯器還沒準備好，請稍後再試。", false);
    const lines: string[] = model.getLinesContent();
    const breakpoints = ((store.get("breakpoints") as any[]) || [])
      .filter(b => b.enabled !== "n" && !b.is_child_breakpoint)
      .map(b => Number(b.line));
    const firstStop = firstStopLine(lines, breakpoints);
    if (firstStop === null) return say("找不到 main，不知道註解要寫在哪一行。", false);
    this.closeLinePanel();
    const changed = writeLayoutTokens(lines, tokens, firstStop);
    const numbers = Object.keys(changed).map(Number);
    // 跟 saveLinePanel 一樣改 model：執行模式的編輯器是唯讀的，executeEdits 不會生效。
    model.pushStackElement();
    model.pushEditOperations(
      [],
      numbers.map(n => ({ range: new this.monaco.Range(n, 1, n, lines[n - 1].length + 1), text: changed[n] })),
      () => null
    );
    model.pushStackElement();
    say(
      numbers.length
        ? `已把${what}寫進第 ${numbers.join("、")} 行的 @layout 註解。再按「存到我的帳號」存檔，學生打開這份教案就會看到。`
        : `註解裡已經是${what}，沒有需要改的地方。`,
      true
    );
  };

  saveAutosave = () => {
    // 教學頁不碰 gdbgui_autosave：否則學習者在教學頁亂改的內容會在 /edit 變成草稿提示。
    if ((window as any).initial_data?.tutorial) return;
    try {
      const source_code = this.editorInstance?.getValue?.() || "";
      if (!source_code.trim()) {
        // Editor is in a transient empty state (e.g. right after run/exit toggles edit_mode).
        // Don't overwrite the full autosave, but patch the breakpoints + fullname so they
        // survive an F5 reload even when the source text is momentarily unavailable.
        try {
          const raw = localStorage.getItem("gdbgui_autosave");
          if (raw) {
            const existingAs = JSON.parse(raw);
            if (existingAs && existingAs.version) {
              existingAs.breakpoints = store.get("breakpoints") || [];
              existingAs.fullname_to_render =
                this.state.fullname_to_render ||
                existingAs.fullname_to_render ||
                "";
              localStorage.setItem("gdbgui_autosave", JSON.stringify(existingAs));
            }
          }
        } catch (_) {}
        return;
      }

      localStorage.setItem("gdbgui_autosave", JSON.stringify({
        version: "2.0",
        fullname_to_render: this.state.fullname_to_render || "",
        source_code,
        breakpoints: store.get("breakpoints") || [],
        program_input: store.get("program_input") || "",
        sidebar_panels: store.get("sidebar_selection"),
        // 下次沒有 ?lesson= 開啟時，AutosavePromptDialog 要秀給使用者看，
        // 讓「要不要繼續用這份草稿」是看得到時間點的選擇，不是憑空猜。
        savedAt: Date.now(),
      }));
    } catch (_) {}
  };

  /** AutosavePromptDialog「繼續編輯這份草稿」：真的把暫存的自動存檔套進編輯器
   *  （以前 componentDidMount 找到自動存檔時直接做的事，現在要使用者自己選）。 */
  _continueAutosaveDraft = () => {
    const v2 = this._pendingAutosaveBundle;
    this._pendingAutosaveBundle = null;
    this.setState({ showAutosavePrompt: false } as any);
    if (!v2) return;
    if (v2.fullname_to_render) this.setState({ fullname_to_render: v2.fullname_to_render } as any);
    (global_variable as any).__pending_source_code = v2.source_code;
    if (v2.breakpoints) store.set("breakpoints", v2.breakpoints);
    if (v2.program_input) store.set("program_input", v2.program_input);
    store.set("sidebar_selection", v2.sidebar_panels);
    this.forceUpdate();
  };

  /** AutosavePromptDialog「捨棄，用空白範本」：丟掉暫存的自動存檔，編輯器
   *  維持掛載時的預設空白內容（Monaco 還沒讀過 __pending_source_code，
   *  所以不用另外清什麼）。使用者可以自己按左上角「回首頁」選一篇。 */
  _discardAutosaveDraft = () => {
    this._pendingAutosaveBundle = null;
    this.setState({ showAutosavePrompt: false } as any);
  };

  _debouncedSaveAutosave = () => {
    if (this._autosaveTimer) clearTimeout(this._autosaveTimer);
    this._autosaveTimer = setTimeout(this.saveAutosave, 800);
  };
  fileInputRef: React.RefObject<HTMLInputElement> = React.createRef();

  ttsWidget: any = null;
  ttsTimeout: any = null;

  showTtsBubble() {
    if (!this.state.tts_subtitle) return;

    // 清除舊的 ContentWidget（相容舊版殘留）
    if (this.ttsWidget && this.editorInstance) {
      this.editorInstance.removeContentWidget(this.ttsWidget);
      this.ttsWidget = null;
    }
    if (this.ttsTimeout) { clearTimeout(this.ttsTimeout); this.ttsTimeout = null; }

    // TTS 結束時清除字幕 state，React 會自動隱藏字幕列
    const clearSubtitle = () => {
      store.set("tts_subtitle", null);
      if (this.ttsTimeout) { clearTimeout(this.ttsTimeout); this.ttsTimeout = null; }
      (window as any).gdbgui_on_tts_end = null;
    };

    (window as any).gdbgui_on_tts_end = clearSubtitle;
    // 依據需求：完全依賴 TTS 音訊播放完畢的 onended/onerror 回呼事件清除字幕，不設定固定計時器自動消失
  }

  handleEditorDidMount = (_getValue: any, editor: any) => {
    this.editorInstance = editor;
    const pending = (global_variable as any).__pending_source_code;
    if (typeof pending === "string") {
      editor.setValue(pending);
      (global_variable as any).__pending_source_code = undefined;
    }
    this.refreshAnnotationGlobals();
    this.monaco = (window as any).monaco;
    this.refreshDirectiveDecorations();
    if ((window as any).initial_data?.tutorial) {
      this._installTutorialGuard(editor);
      editor.onKeyDown((e: any) => {
        const K = this.monaco?.KeyCode;
        if (!K || e.keyCode !== K.Enter || e.shiftKey || e.altKey || e.metaKey) return;
        const pos = editor.getPosition();
        if (!pos) return;
        // Shift+Enter 保留給「插入新行」。
        e.preventDefault();
        e.stopPropagation();
        this.replayToLine(pos.lineNumber);
      });
    }
    // Expose editor content getter for GdbApi to use
    (window as any).gdbgui_get_editor_value = () => this.editorInstance.getValue();
    (window as any).gdbgui_get_editor_filename = () => this.state.fullname_to_render;
    // Navigate to a compile error line and set cursor
    (window as any).gdbgui_navigate_to_error = (line: number, col: number) => {
      if (!this.editorInstance) return;
      this.editorInstance.revealLineInCenter(line);
      this.editorInstance.setPosition({ lineNumber: line, column: col || 1 });
      this.editorInstance.focus();
    };
    // 不在這裡設 last_compiled_code：
    // 只有 GdbApi 成功編譯後才設，確保 "code unchanged" 判斷對應的是真正跑過的 binary，
    // 而不是 editor 的初始顯示值（可能來自 localStorage，與現有 binary 不一致）。
    this.updateDecorations();

    // 若 editor 掛載前已有 tts_subtitle（第一次 TTS 時 editor 尚未 ready），補顯字幕
    if (this.state.tts_subtitle) {
      setTimeout(() => this.showTtsBubble(), 100);
    }

    // Read Monaco's actual computed line height and content height so Visualizer
    // can use the exact same values for row sizing and scroll-area height.
    const _syncMonacoMetrics = () => {
      if (!this.editorInstance || !this.monaco) return;
      const actualLH: number = this.editorInstance.getOption(
        this.monaco.editor.EditorOption.lineHeight
      );
      if (actualLH > 0) store.set("monaco_line_height", actualLH);
      const h: number = this.editorInstance.getLayoutInfo().height;
      if (h > 0) store.set("monaco_content_height", h);
    };
    setTimeout(_syncMonacoMetrics, 100);
    // Keep height in sync when the pane is resized (e.g., Split.js drag)
    editor.onDidLayoutChange(() => _syncMonacoMetrics());

    // Sync scroll
    editor.onDidScrollChange((e: any) => {
      // Sync right-sidebar Visualizer scroll so line numbers align with Monaco
      if (typeof (window as any).gdbgui_set_visualizer_scroll === "function") {
        (window as any).gdbgui_set_visualizer_scroll(e.scrollTop);
      }
    });

    // Persist source text for Visualizer (survives code_body view switches)
    const syncSourceText = () => {
      try { (global_variable as any).__source_text = editor.getValue(); } catch (_) {}
    };
    syncSourceText();
    editor.onDidChangeModelContent(syncSourceText);

    // Dynamic line count sync
    const updateLineCount = () => {
      const model = editor.getModel();
      if (model) {
        const newLineCount = model.getLineCount();
        if (newLineCount !== this.state.lineCount) {
          this.setState({ lineCount: newLineCount });
        }
      }
    };
    // Initial set
    updateLineCount();

    // 編輯時斷點要跟著程式碼走：行號平移、被刪掉那一行的斷點一起刪、不得超出程式末尾。
    // 細節與歷史 bug 見 breakpointShift.ts。guide/tts/layout 已內嵌於原始碼，會隨程式碼
    // 一起移動，不需要額外對齊機制。只更新 store 的前端表示，不重新呼叫 GDB。
    let trackedLineCount = editor.getModel()?.getLineCount() ?? 0;
    const shiftBreakpointsOnLineChange = (e: any) => {
      const model = editor.getModel();
      if (!model) return;
      const lineCount = model.getLineCount();
      const current: any[] = store.get("breakpoints") || [];
      const next = shiftBreakpoints(current, e.changes, {
        prevLineCount: trackedLineCount,
        lineCount,
        isFlush: !!e.isFlush,
      });
      trackedLineCount = lineCount;
      if (next !== current) store.set("breakpoints", next);
    };

    // Listen for changes
    let saveTimeout: any;
    editor.onDidChangeModelContent((e: any) => {
      shiftBreakpointsOnLineChange(e);
      updateLineCount();
      const lessonDirty = Boolean(
        this.lessonBaseline && editor.getValue() !== this.lessonBaseline.bundle.source_code
      );
      if (lessonDirty !== this.liveQuizContentDirty) {
        this.liveQuizContentDirty = lessonDirty;
        this.setState({} as any);
      }
      this.refreshAnnotationGlobals();
      this.refreshDirectiveDecorations();
      if (saveTimeout) clearTimeout(saveTimeout);
      saveTimeout = setTimeout(() => {
        if (this.editorInstance && this.state.fullname_to_render) {
          const fn = this.state.fullname_to_render;
          localStorage.setItem("gdbgui_editor_code_" + fn, this.editorInstance.getValue());
          localStorage.setItem("gdbgui_editor_filename_" + fn, fn);
          localStorage.setItem("gdbgui_last_edited_filename", fn);
        }
      }, 500);
    });

    // The ✎ annotation-edit affordance is a content widget (created below) that
    // follows the hovered line; it handles its own click, so onMouseDown only
    // needs the breakpoint gutter behaviour.
    editor.onMouseDown((e: any) => {
      if (this.monaco && e.target.position) {
        const t = e.target.type;
        const M = this.monaco.editor.MouseTargetType;
        // 允許點擊 glyph margin 或行號區域都能切換斷點
        if (t === M.GUTTER_GLYPH_MARGIN || t === M.GUTTER_LINE_NUMBERS || t === M.GUTTER_LINE_DECORATIONS) {
          const lineNum = e.target.position.lineNumber;
          this.click_gutter(lineNum);
        }
      }
    });

    editor.onMouseMove((e: any) => {
      const pos = e.target && e.target.position;
      // ✎ widget: reveal on ANY part of a line the mouse is over (content or gutter).
      // When the mouse is over the widget itself, target.position is null, so the
      // widget stays put on its line (and remains clickable).
      // 別人的教案不顯示 ✎：留著會是一個點了沒反應的假入口。
      // content widget 的 DOM 節點是常駐的，只把位置設 null 仍會留在 DOM 裡，
      // 所以直接把節點藏掉，狀態才明確。
      if (this.isReadOnlyLesson()) {
        if (this.annotWidgetDom) this.annotWidgetDom.style.display = "none";
      } else if (pos && this.annotWidget && this.annotWidgetLine !== pos.lineNumber) {
        if (this.annotWidgetDom) this.annotWidgetDom.style.display = "";
        this.annotWidgetLine = pos.lineNumber;
        this.editorInstance.layoutContentWidget(this.annotWidget);
      }
      // breakpoint hover glyph: gutter only (unchanged)
      if (this.monaco && pos) {
        const t = e.target.type;
        const M = this.monaco.editor.MouseTargetType;
        if (t === M.GUTTER_GLYPH_MARGIN || t === M.GUTTER_LINE_NUMBERS || t === M.GUTTER_LINE_DECORATIONS) {
          if (this.state.hoverLine !== pos.lineNumber) this.setState({ hoverLine: pos.lineNumber });
          return;
        }
      }
      if (this.state.hoverLine !== null) this.setState({ hoverLine: null });
    });

    editor.onMouseLeave(() => {
      if (this.annotWidgetLine !== null && this.annotWidget) {
        this.annotWidgetLine = null;
        this.editorInstance.layoutContentWidget(this.annotWidget);
      }
      if (this.state.hoverLine !== null) this.setState({ hoverLine: null });
    });

    // ✎ content widget — sits at the //@ start (or just past end of code) of the
    // hovered line; clicking it opens that line's annotation panel.
    {
      const dom = document.createElement("span");
      this.annotWidgetDom = dom;
      dom.className = "gdbgui-annot-edit-glyph";
      dom.title = "編輯此行註釋 (guide / TTS / layout)";
      dom.style.pointerEvents = "auto";
      dom.style.zIndex = "40";
      dom.onmousedown = (ev) => {
        ev.preventDefault(); ev.stopPropagation();
        if (this.annotWidgetLine) this.openLinePanel(this.annotWidgetLine);
      };
      this.annotWidget = {
        getId: () => "gdbgui.annot.edit.widget",
        getDomNode: () => dom,
        getPosition: () => (this.annotWidgetLine == null || !this.monaco) ? null : {
          position: { lineNumber: this.annotWidgetLine, column: this._annotWidgetColumn(this.annotWidgetLine) },
          preference: [this.monaco.editor.ContentWidgetPositionPreference.EXACT],
        },
      };
      editor.addContentWidget(this.annotWidget);
    }
  };

  updateDecorations = () => {
    if (!this.editorInstance || !this.monaco) return;
    try {
      this._updateDecorationsImpl();
    } catch (e) {
      console.warn("[updateDecorations] caught error:", e);
    }
  };

  _updateDecorationsImpl = () => {
    if (!this.editorInstance || !this.monaco) return;

    const { paused_on_frame, fullname_to_render } = this.state;
    // Normalize null → "" so post-F5 breakpoints (fullname_to_display="") are found
    const effectiveFTR = fullname_to_render || "";

    const bkpt_lines = Breakpoints.get_breakpoint_lines_for_file(effectiveFTR) || [];
    const disabled_bkpt_lines = Breakpoints.get_disabled_breakpoint_lines_for_file(effectiveFTR) || [];
    const conditional_bkpt_lines = Breakpoints.get_conditional_breakpoint_lines_for_file(effectiveFTR) || [];

    const newDecorations: any[] = [];

    // Current execution line
    if (paused_on_frame && paused_on_frame.fullname === fullname_to_render) {
      const line = parseInt(paused_on_frame.line);
      newDecorations.push({
        range: new this.monaco.Range(line, 1, line, 1),
        options: {
          isWholeLine: true,
          className: "paused_on_line",
          glyphMarginClassName: "fas fa-arrow-right"
        },
      });
      // for 迴圈三段式單步：在整行 paused_on_line 之上「多疊一層」字元範圍高亮，
      // 標出目前停在 A / B / C 哪一段。整行高亮本身完全不動。
      // for_sub_step 為 null（非 for 行、或該行解析不出三段）時什麼都不加。
      const sub = this.state.for_sub_step;
      if (sub && sub.line === line) {
        const model = this.editorInstance.getModel();
        // getLineContent 會對超出範圍的行號丟例外（整行裝飾的 Range 則會被 Monaco
        // 容忍），所以停在別的檔案或程式已結束時必須先擋掉，否則 render 會炸。
        const lineInModel = !!model && line >= 1 && line <= model.getLineCount();
        const segs = lineInModel ? parseForHeader(model.getLineContent(line)) : null;
        if (segs) {
          const [seg_start, seg_end] = segRange(segs, sub.seg);
          if (seg_end > seg_start) {
            newDecorations.push({
              range: new this.monaco.Range(line, seg_start + 1, line, seg_end + 1),
              options: { inlineClassName: "for_seg_active" },
            });
          }
        }
      }
      // Scroll Monaco to the current line if make_current_line_visible is true
      if (this.state.make_current_line_visible) {
        this.editorInstance.revealLineInCenter(line);
      }
    }

    // Breakpoints
    bkpt_lines.forEach((line: any) => {
      newDecorations.push({
        range: new this.monaco.Range(line, 1, line, 1),
        options: {
          glyphMarginClassName: "monaco-breakpoint",
        },
      });
    });

    // Disabled Breakpoints
    disabled_bkpt_lines.forEach((line: any) => {
      newDecorations.push({
        range: new this.monaco.Range(line, 1, line, 1),
        options: {
          glyphMarginClassName: "monaco-disabled-breakpoint",
        },
      });
    });

    // Conditional Breakpoints
    conditional_bkpt_lines.forEach((line: any) => {
      newDecorations.push({
        range: new this.monaco.Range(line, 1, line, 1),
        options: {
          glyphMarginClassName: "monaco-conditional-breakpoint",
        },
      });
    });

    // Hover Hint
    const { hoverLine } = this.state;
    if (hoverLine !== null) {
      const hasAnyBkpt = bkpt_lines.includes(hoverLine) ||
                         disabled_bkpt_lines.includes(hoverLine) ||
                         conditional_bkpt_lines.includes(hoverLine);
      if (!hasAnyBkpt) {
        newDecorations.push({
          range: new this.monaco.Range(hoverLine, 1, hoverLine, 1),
          options: {
            glyphMarginClassName: "monaco-breakpoint-hover",
          },
        });
      }
    }

    // Compile error/warning decorations and markers
    const compileErrors: any[] = store.get("compile_errors") || [];
    const model = this.editorInstance.getModel();
    const totalLines = model ? model.getLineCount() : 0;

    // Only include errors whose line is within the current model (code may have changed since last compile)
    const validErrors = compileErrors.filter(
      (err: any) => typeof err.line === "number" && err.line >= 1 && err.line <= totalLines
    );

    // Whole-line background decorations
    validErrors.forEach((err: any) => {
      if (err.severity === "error") {
        newDecorations.push({
          range: new this.monaco.Range(err.line, 1, err.line, 1),
          options: { isWholeLine: true, className: "monaco-compile-error-line" },
        });
      } else if (err.severity === "warning") {
        newDecorations.push({
          range: new this.monaco.Range(err.line, 1, err.line, 1),
          options: { isWholeLine: true, className: "monaco-compile-warning-line" },
        });
      }
    });

    // Runtime error (P2): while stopped on the step that failed, mark the line and underline the failing span
    // (only when the editor shows the same source line — another file, or code edited since the run, is left alone)
    const rt: any = store.get("runtime_error");
    if (rt && rt.here && rt.diag && model && rt.diag.line >= 1 && rt.diag.line <= totalLines && model.getLineContent(rt.diag.line) === rt.diag.code) {
      const ln = rt.diag.line;
      newDecorations.push({
        range: new this.monaco.Range(ln, 1, ln, 1),
        // zIndex: drawn over the paused-line highlight (Monaco stacks whole-line decorations by zIndex, then by class name)
        options: { isWholeLine: true, className: "monaco-runtime-error-line", zIndex: 1 },
      });
      const bad = rt.diag.bad;
      if (bad && bad[1] > bad[0]) {
        newDecorations.push({
          range: new this.monaco.Range(ln, bad[0] + 1, ln, bad[1] + 1),
          options: { inlineClassName: "monaco-runtime-error-span" },
        });
      }
    }

    this.decorations = this.editorInstance.deltaDecorations(this.decorations, newDecorations);

    // Monaco model markers — squiggly underlines, hover tooltips, overview ruler indicators
    if (model) {
      try {
        const markers = validErrors.map((err: any) => ({
          severity: err.severity === "error"
            ? this.monaco.MarkerSeverity.Error
            : err.severity === "warning"
            ? this.monaco.MarkerSeverity.Warning
            : this.monaco.MarkerSeverity.Info,
          startLineNumber: err.line,
          startColumn: Math.max(1, err.col || 1),
          endLineNumber: err.line,
          endColumn: model.getLineMaxColumn(err.line),
          message: err.message,
          source: "GCC",
        }));
        this.monaco.editor.setModelMarkers(model, "gcc", markers);
      } catch (e) {
        // Ignore marker errors (e.g., model replaced between calls)
        this.monaco.editor.setModelMarkers(model, "gcc", []);
      }
    }
  };

  get_monaco_value(source_code_obj: any, num_lines: any) {
    const defaultTemplate = DEFAULT_TEMPLATE;
    const fn = this.state.fullname_to_render;
    const isDefaultFile = !!(fn && fn.includes("default_hello_"));

    if (fn) {
        const savedCode = localStorage.getItem("gdbgui_editor_code_" + fn);
        const savedFilename = localStorage.getItem("gdbgui_editor_filename_" + fn);
        if (savedCode !== null && savedFilename === fn) {
            return savedCode;
        }
        // Fallback: server 可能派了新的 default_hello_*.cpp，
        // 但使用者上次的程式碼存在另一個 key 裡。
        // 找到最後一次編輯的 filename，把那份程式碼搬過來並回傳。
        const lastFn = localStorage.getItem("gdbgui_last_edited_filename");
        if (lastFn && lastFn !== fn) {
            const lastCode = localStorage.getItem("gdbgui_editor_code_" + lastFn);
            if (lastCode && lastCode.trim()) {
                // 同步到新的 filename key，讓之後的查詢直接命中
                localStorage.setItem("gdbgui_editor_code_" + fn, lastCode);
                localStorage.setItem("gdbgui_editor_filename_" + fn, fn);
                return lastCode;
            }
        }
        // 後端是預設檔案且找不到使用者的程式碼 → 直接顯示預設模板
        if (isDefaultFile) {
            return defaultTemplate;
        }
    }

    if (!source_code_obj) {
        // NONE_AVAILABLE: try last edited code from localStorage
        const lastFn = localStorage.getItem("gdbgui_last_edited_filename");
        if (lastFn) {
            const lastCode = localStorage.getItem("gdbgui_editor_code_" + lastFn);
            if (lastCode && lastCode.trim()) return lastCode;
        }
        // Ultimate fallback: default C++ template
        return defaultTemplate;
    }
    const lines = [];

    // Helper to strip HTML tags and decode HTML entities
    const stripHtml = (html: string) => {
      if (!html) return "";

      if (html.includes('<span') || html.includes('&lt;') || html.includes('&gt;') || html.includes('&amp;') || html.includes('&quot;') || html.includes('&#39;')) {
        let temp_el = document.createElement("div");
        temp_el.innerHTML = html;
        let text = temp_el.textContent || temp_el.innerText || "";
        // Replace non-breaking spaces with normal spaces if Pygments added them
        text = text.replace(/\u00A0/g, ' ');
        return text;
      }

      return html;
    };

    for (let i = 1; i <= num_lines; i++) {
      let lineContent = source_code_obj[i] || "";
      if (typeof lineContent === 'string' && lineContent.endsWith('\n')) {
        lineContent = lineContent.slice(0, -1);
      }
      lines.push(stripHtml(lineContent));
    }
    return lines.join("\n");
  }

  // ── Line annotation (guide/tts/layout) parse/build helpers, shared by openLinePanel/saveLinePanel ──

  /** 將 TTS 字串拆解為 speed / continue / 本文 三個欄位 */
  _parseTts(tts: string) {
    let text = tts || '';
    let speed = '';
    let hasContinue = false;
    const speedM = /\[speed:([\d.]+)\]/.exec(text);
    if (speedM) { speed = speedM[1]; text = text.replace(speedM[0], ''); }
    if (text.includes('[continue]')) { hasContinue = true; text = text.replace('[continue]', ''); }
    return { speed, hasContinue, text: text.replace(/^\s+/, "") };
  }

  /** 將三個欄位重新組合成 TTS 字串 */
  _buildTts(speed: string, hasContinue: boolean, text: string) {
    let result = '';
    const s = parseFloat(speed);
    if (!isNaN(s) && s !== 1.0) result += `[speed:${s}]`;
    if (hasContinue) result += '[continue]';
    if (text.trim()) result += (result ? '' : '') + text;
    return result;
  }

  /** 將 Layout 字串拆解為結構化欄位 */
  _parseLayout(layout: string) {
    const fields: any = { sidebar: '', open: '', close: '', maze: '', bst: '' };
    (layout || '').trim().split(/\s+/).forEach(token => {
      const c = token.indexOf(':');
      if (c < 0) return;
      const k = token.slice(0, c), v = token.slice(c + 1);
      if (k in fields) fields[k] = v;
    });
    return fields;
  }

  /** 將結構化欄位重新組合成 Layout 字串 */
  _buildLayout(sidebar: string, open: string, close: string, maze: string, bst: string = '') {
    const parts: string[] = [];
    if (sidebar.trim()) parts.push(`sidebar:${sidebar.trim()}`);
    if (open.trim())    parts.push(`open:${open.trim()}`);
    if (close.trim())   parts.push(`close:${close.trim()}`);
    if (maze.trim())    parts.push(`maze:${maze.trim()}`);
    if (bst.trim())     parts.push(`bst:${bst.trim()}`);
    return parts.join(' ');
  }

  /** Candidate variable names offered as insertable chips in the panel's advanced mode:
   *  real frame locals when paused, else identifiers parsed off the line being edited. */
  candidatesFor = (lineNum: number): string[] => {
    const locals = (store.get("locals") as any[]) || [];
    const names = locals.map(l => l && l.name).filter(Boolean);
    if (names.length > 0) return names;                 // paused: real frame vars
    const model = this.editorInstance?.getModel();
    return model ? lineIdentifiers(model.getLineContent(lineNum)) : []; // editing: parse the line
  };

  /** Open the inline view-zone panel for a line, pre-filled from that line's //@ annotation. */
  /**
   * 目前載入的是別人的教案嗎？
   *
   * 只有「從教案庫載入、而且不是自己的」才算。currentLessonId 為 null 表示是
   * 匯入或全新的工作區，那本來就該能編輯。存到自己的帳號（fork）之後
   * currentLessonIsMine 會變 true，編輯就解鎖。
   */
  isReadOnlyLesson = (): boolean =>
    this.currentLessonId !== null && !this.currentLessonIsMine;

  openLinePanel = (lineNum: number) => {
    if (this.liveQuizVersionLock) return;
    // 別人的教案不提供 //@ 指導編輯。內容本來就以註解形式寫在原始碼裡看得見，
    // 所以關掉編輯入口不會藏住任何資訊。
    if (this.isReadOnlyLesson()) return;
    if (!this.editorInstance || !this.monaco) return;
    this.closeLinePanel();
    const model = this.editorInstance.getModel();
    const a = parseLineAnnotation(model.getLineContent(lineNum));
    const t = this._parseTts(a.tts);
    const l = this._parseLayout(a.layout);
    const draft: LinePanelDraft = {
      guide: a.guide, ttsSpeed: t.speed, ttsContinue: t.hasContinue, ttsText: t.text,
      layoutSidebar: l.sidebar, layoutOpen: l.open, layoutClose: l.close, layoutMaze: l.maze, layoutBst: l.bst,
    };
    const mode = (store.get("annot_panel_mode") === "advanced" ? "advanced" : "simple") as "simple" | "advanced";
    const dom = document.createElement("div");
    this.panelDomNode = dom;
    this.editorInstance.changeViewZones((acc: any) => {
      this.panelZoneId = acc.addZone({ afterLineNumber: lineNum, heightInPx: 120, domNode: dom });
    });
    // view zone 預設跟整份內容一樣寬（含橫向捲動），✕ 會被推到畫面外；
    // 讓面板只佔編輯器可見寬度，並隨橫向捲動貼在左緣。
    this.fitPanelToViewport();
    this.panelListeners = [
      this.editorInstance.onDidScrollChange(this.fitPanelToViewport),
      this.editorInstance.onDidLayoutChange(this.fitPanelToViewport),
    ];
    this.setState({ linePanel: { lineNum, mode, draft, candidates: this.candidatesFor(lineNum) } });
    // 面板在視野外（例如點到最底下幾行）時把它捲進來，右上角的按鈕才看得到。
    setTimeout(() => {
      const ed = this.editorInstance;
      if (!ed || !this.panelDomNode) return;
      ed.revealLinesInCenterIfOutsideViewport(lineNum, Math.min(lineNum + 5, model.getLineCount()));
      this.fitPanelToViewport();
    }, 0);
  };

  fitPanelToViewport = () => {
    const ed = this.editorInstance, dom = this.panelDomNode;
    if (!ed || !dom) return;
    // contentWidth 會一路延伸到 minimap（右側欄）底下，面板右上角的「進階／簡單」
    // 與 ✕ 就被蓋住按不到；寬度要收在 minimap 左緣之前。
    const li: any = ed.getLayoutInfo();
    const mmLeft = li.minimap?.minimapLeft ?? li.minimapLeft ?? 0;
    const mmWidth = li.minimap?.minimapWidth ?? li.minimapWidth ?? 0;
    let w = li.contentWidth;
    if (mmWidth > 0 && mmLeft > li.contentLeft) w = Math.min(w, mmLeft - li.contentLeft);
    dom.style.width = `${Math.max(w - 8, 200)}px`;
    dom.style.transform = `translateX(${ed.getScrollLeft()}px)`;
  };

  closeLinePanel = () => {
    this.panelListeners.forEach(d => d.dispose()); this.panelListeners = [];
    if (this.panelZoneId && this.editorInstance) {
      const id = this.panelZoneId;
      this.editorInstance.changeViewZones((acc: any) => acc.removeZone(id));
    }
    this.panelZoneId = null; this.panelDomNode = null;
    if (this.state.linePanel) this.setState({ linePanel: null });
  };

  setPanelHeight = (px: number) => {
    if (!this.panelZoneId || !this.editorInstance) return;
    const id = this.panelZoneId, dom = this.panelDomNode, ln = this.state.linePanel?.lineNum;
    this.editorInstance.changeViewZones((acc: any) => { acc.removeZone(id); if (dom && ln) this.panelZoneId = acc.addZone({ afterLineNumber: ln, heightInPx: px + 8, domNode: dom }); });
  };

  /** Save the panel's draft by upserting the line's //@ comment directly in Monaco.
   *  onDidChangeModelContent then refreshes globals + autosave automatically. */
  saveLinePanel = () => {
    if (this.liveQuizVersionLock) return;
    const p = this.state.linePanel; if (!p || !this.editorInstance || !this.monaco) return;
    const d = p.draft;
    const model = this.editorInstance.getModel();
    const oldLine = model.getLineContent(p.lineNum);
    // 面板只編輯這五種指令；同一行其他的（graph:、pair:、rows:、callview:…）原樣留著。
    const otherTokens = parseLineAnnotation(oldLine).layout.split(/\s+/)
      .filter(t => t && !/^(sidebar|open|close|maze|bst):/.test(t));
    const annotation = {
      guide: d.guide || "",
      tts: this._buildTts(d.ttsSpeed, d.ttsContinue, d.ttsText),
      layout: [this._buildLayout(d.layoutSidebar, d.layoutOpen, d.layoutClose, d.layoutMaze, d.layoutBst), ...otherTokens]
        .filter(Boolean).join(" "),
      // the simple/advanced panel does not edit @bug; keep whatever the line already carries
      bug: parseLineAnnotation(oldLine).bug || "",
    };
    const newLine = upsertLineAnnotation(oldLine, annotation);
    // Use a model-level edit (not editor.executeEdits, which is a no-op when the
    // editor is readOnly) so save works in play mode too, where the editor is
    // mounted with readOnly: !edit_mode.
    model.pushEditOperations([], [{ range: new this.monaco.Range(p.lineNum, 1, p.lineNum, oldLine.length + 1), text: newLine }], () => null);
    this.closeLinePanel();
  };

  // ─────────────────────────────────────────────────────────────────────────

  applyLayout = (lineNum: string | number, opts: { panelsOnly?: boolean } = {}) => {
    const layoutMap = (global_variable as any).__layout || {};
    if (!layoutMap) return;
    const layoutStr: string = layoutMap[String(lineNum)];
    if (!layoutStr) return;

    console.log("[applyLayout] line:", lineNum, "layout:", layoutStr);

    // 換到新的一行了：上一行如果有 [anim] 延後、但標記一直沒播到（例如中途
    // 被打斷、跳去別的行）就留在原地沒用了，丟掉，不要留到這一行才誤觸發。
    this._pendingAnimTokens = [];
    // 這一行的 @tts 原始文字（跟 VisualizerHelper.play_tts 讀的是同一份，見
    // refreshAnnotationGlobals）裡只要出現 [anim]，pop:/pull: 就改成等 TTS
    // 播到那裡才觸發，而不是像其他 @layout token 一樣一停到這行就立刻動。
    const ttsStr: string = ((global_variable as any).__tts || {})[String(lineNum)] || "";
    const hasAnimMarker = /\[anim\]/.test(ttsStr);

    const registry = (window as any).gdbgui_collapser_registry || {};
    console.log("[applyLayout] registry keys:", Object.keys(registry));

    // 面板別名：UI 提示與教案常用 "memory"/"pointer"，但實際 Collapser id 是 "memory_watch"。
    // 不解析別名的話 open:memory 既開不到面板，又會被「關閉其他面板」邏輯把真正的
    // 記憶體與指標追蹤面板關掉。
    const PANEL_ALIASES: Record<string, string> = { memory: "memory_watch", pointer: "memory_watch" };
    const resolveId = (id: string) => PANEL_ALIASES[id] || id;

    // 先收集所有 open: 指定的 id，再關閉其他所有面板，達到「只顯示指定面板」的效果
    const tokens = layoutStr.trim().split(/\s+/);
    const idsToOpen = new Set<string>();
    for (const token of tokens) {
      const colonIdx = token.indexOf(":");
      if (colonIdx < 0) continue;
      if (token.slice(0, colonIdx) === "open") {
        token.slice(colonIdx + 1).split(",").forEach((id: string) => idsToOpen.add(resolveId(id.trim())));
      }
    }
    if (idsToOpen.size > 0) {
      Object.keys(registry).forEach((id: string) => {
        if (!idsToOpen.has(id) && registry[id]) registry[id].close();
      });
    }

    // ContainerVisualizer 的輪詢會在有資料時自動把 container 面板撐回來，
    // 跟這裡的 close:container 打架（applyLayout 剛關掉，下一次輪詢馬上又
    // 開回去，使用者連手動收合都收不住）——用獨立的
    // gdbgui_container_auto_open_suppressed 旗標壓住輪詢，見
    // containerAutoOpenGate.ts。不能借用 gdbgui_table_quiz_hides_container：
    // 那支旗標同時門控「確認出題」對話框，借用會在題目還沒確認出來之前
    // 就把對話框壓住（曾經是真的線上 bug）。
    const containerSuppression = resolveContainerAutoOpenSuppression(tokens, idsToOpen, resolveId);
    if (containerSuppression !== null) {
      (window as any).gdbgui_container_auto_open_suppressed = containerSuppression;
    }

    for (const token of tokens) {
      const colonIdx = token.indexOf(":");
      if (colonIdx < 0) continue;
      const key = token.slice(0, colonIdx);
      const val = token.slice(colonIdx + 1);

      if (key === "sidebar") {
        const pct = parseFloat(val);
        // 教學頁三個窗格的寬度是固定的，不跟著教案的 sidebar:N 動。
        if (!isNaN(pct) && !(window as any).initial_data?.tutorial) {
          try {
            const splitObj = store.get("middle_panes_split_obj");
            console.log("[applyLayout] splitObj:", splitObj, "hasSizes:", typeof splitObj?.setSizes);
            if (splitObj && typeof splitObj.setSizes === "function") {
              const showFs = store.get("show_filesystem");
              if (showFs) {
                const fsPct = 30;
                splitObj.setSizes([fsPct, Math.max(0, 69 - pct), pct]);
              } else {
                splitObj.setSizes([0, Math.max(0, 99 - pct), pct]);
              }
            }
          } catch (e) {
            console.warn("[applyLayout] sidebar setSizes failed:", e);
          }
        }
      } else if (key === "open") {
        val.split(",").forEach((raw: string) => {
          const id = resolveId(raw.trim());
          console.log("[applyLayout] opening:", raw, "→", id, "exists:", !!registry[id]);
          forcePanelChecked(id); // 沒勾也要看得到：這一行的 layout 點名要開它
          if (registry[id]) registry[id].open();
        });
      } else if (key === "close") {
        val.split(",").forEach((raw: string) => {
          const id = resolveId(raw.trim());
          if (registry[id]) registry[id].close();
        });
      } else if (key === "maze") {
        // maze:containerName1,containerName2 → 自動勾選迷宮模式
        const setMazeMode = (window as any).gdbgui_set_maze_mode;
        if (setMazeMode) {
          val.split(",").forEach((containerName: string) => {
            setMazeMode(containerName.trim(), true);
          });
        }
      } else if (key === "bst") {
        // bst:containerName1,containerName2 → 自動勾選 BST 模式
        const setBstMode = (window as any).gdbgui_set_bst_mode;
        if (setBstMode) {
          val.split(",").forEach((containerName: string) => {
            setBstMode(containerName.trim(), true);
          });
        }
      } else if (key === "graph") {
        // graph:矩陣[,距離[,確定與否[,INF]]] → 把鄰接矩陣畫成圖
        const graphConfig = parseGraphToken(val);
        const setGraphMode = (window as any).gdbgui_set_graph_mode;
        if (!graphConfig) console.warn("[applyLayout] graph: 格式錯誤，忽略：", token);
        else if (setGraphMode) setGraphMode(graphConfig, true);
      } else if (key === "graphpos") {
        // graphpos:矩陣:0=x,y;1=x,y;… → 作者指定節點位置（0–100 的百分比）
        const graphPos = parseGraphPosToken(val);
        const setGraphPositions = (window as any).gdbgui_set_graph_positions;
        if (!graphPos) console.warn("[applyLayout] graphpos: 格式錯誤，忽略：", token);
        else if (setGraphPositions) setGraphPositions(graphPos.matrix, graphPos.positions);
      } else if (key === "pair") {
        // pair:nameA,nameB[,nameC] → 讓這 2~3 個容器並排顯示，方便比較兩個資料結構
        // （例如走方格教案的 dp 表跟原始地圖）
        const setPair = (window as any).gdbgui_set_pair_mode;
        if (setPair) {
          const names = val.split(",").map((s: string) => s.trim()).filter(Boolean);
          if (names.length === 2 || names.length === 3) setPair(...names);
        }
      } else if (key === "pop" || key === "pull") {
        // 教學頁補套「路過的行」時只要面板狀態，不重播它們的動畫。
        if (opts.panelsOnly) continue;
        // pop:/pull: 預設在真的停到新的一行時立刻觸發（見本函式的呼叫端）。
        // 但如果這一行的 @tts 裡寫了 [anim] 標記，代表作者想「等 TTS 講到那裡
        // 才動」——這裡先記下來，改由 _flushPendingAnimTokens 在標記播到時觸發
        // （見下方 hasAnimMarker 的判斷、以及 componentDidMount 註冊的
        // gdbgui_on_tts_anim_marker）。
        if (hasAnimMarker) {
          this._pendingAnimTokens.push({ key, val });
        } else {
          this._runAnimLayoutToken(key, val);
        }
      } else if (key === "font") {
        // font:1.5 → 設定 Container Visualizer 字體大小（em）
        const size = parseFloat(val);
        if (!isNaN(size) && size > 0) {
          store.set("container_font_size", size);
          localStorage.setItem("container_font_size", String(size));
        }
      }
    }
  };

  /** pop:/pull: 實際的觸發動作，applyLayout 立即執行跟延後執行共用同一份。
   *  動畫要閃的是「這一行新算出來的高亮格」，而高亮要向 GDB 來回好幾次才算得完
   *  （見 VisualizerHelper 的 gdbgui_graphics_done）。停到這一行就立刻閃，閃到的
   *  是上一次留在畫面上的舊格子（迴圈第二次進同一行、旁白又很短時最明顯），
   *  所以先等視覺化算完（上限 4 秒，避免卡死）再觸發。 */
  private _runAnimLayoutToken(key: string, val: string) {
    const graphicsDone = (window as any).gdbgui_graphics_done as Promise<void> | null | undefined;
    if (!graphicsDone) {
      this._triggerAnimLayoutToken(key, val);
      return;
    }
    Promise.race([graphicsDone, new Promise<void>((resolve) => setTimeout(resolve, 4000))]).then(() =>
      // 高亮換上去之後要等一次重繪，動畫才會落在新的格子上
      setTimeout(() => this._triggerAnimLayoutToken(key, val), 50)
    );
  }

  private _triggerAnimLayoutToken(key: string, val: string) {
    if (key === "pop") {
      // pop:容器名1,容器名2 → 這些容器目前有高亮的格子放大再縮小一次。
      // pop:容器名:顏色 → 只有這個顏色的格子跳（例如 pop:dp:orange 只跳橘色的
      // 「上面」那格，同容器裡的綠色「左邊」不受影響）。
      const bumpPop = (window as any).gdbgui_bump_pop_gen;
      if (bumpPop) {
        val.split(",").forEach((entry: string) => {
          const c = entry.indexOf(":");
          const containerName = (c < 0 ? entry : entry.slice(0, c)).trim();
          const color = c < 0 ? undefined : entry.slice(c + 1).trim() || undefined;
          if (containerName) bumpPop(containerName, color);
        });
      }
    } else if (key === "pull") {
      // pull:容器名:來源色1,來源色2->目標色 → 這兩個顏色標的格子飛向目標色的
      // 格子、變成結果（例如 dp 表填值時，上面/左邊兩個來源格飛進當前格）。
      // 只對 2D 容器有意義。
      const triggerPull = (window as any).gdbgui_trigger_pull;
      const parsed = parsePullToken(val);
      if (triggerPull && parsed) {
        triggerPull(parsed.containerName, parsed.colorA, parsed.colorB, parsed.targetColor);
      } else {
        // 來源在不同容器的寫法：pull:cost:orange,dp:lime->dp:lightblue
        const cross = parseCrossPullToken(val);
        const triggerCross = (window as any).gdbgui_trigger_cross_pull;
        if (triggerCross && cross) triggerCross(cross);
      }
    }
  }

  /** [anim] 延後的 pop:/pull: 一次全部觸發（見 applyLayout 的 hasAnimMarker）。
   *  由 VisualizerHelper 在 TTS 真的播到 [anim] 那一點，或播放正常結束卻始終
   *  沒播到（保險，見 gdbgui_flush_pending_anim 的註冊處）時呼叫。 */
  private _flushPendingAnimTokens() {
    if (this._pendingAnimTokens.length === 0) return;
    const tokens = this._pendingAnimTokens;
    this._pendingAnimTokens = [];
    tokens.forEach(({ key, val }) => this._runAnimLayoutToken(key, val));
  }

  clearAllBreakpoints = () => {
    store.set("breakpoints", []);
    localStorage.setItem("breakpoints", JSON.stringify([]));
    GdbApi.run_gdb_command(["-interpreter-exec console \"delete\"", GdbApi.get_break_list_cmd()]);
  };

  // 目前編輯中的內容做成一份 bundle。Export JSON（下載成檔案）與
  // 「存到我的帳號」（存進伺服器）送出去的是同一份東西。
  buildProjectBundle = () => {
    // Mirror saveAutosave's v2 bundle shape exactly: source_code already carries
    // the //@ comments inline, so there is no separate line_data to emit. Emitting
    // line_data here would make normalizeBundle() re-append every directive on
    // import, corrupting the source and compounding on each export/import cycle.
    const source_code = this.editorInstance ? this.editorInstance.getValue() : "";
    const programInput = localStorage.getItem("gdbgui_program_input") || store.get("program_input") || "";
    const breakpoints = store.get("breakpoints") || [];
    const sourceFile =
      this.state.fullname_to_render ||
      (this.lessonBundleTemplate && this.lessonBundleTemplate.fullname_to_render) ||
      "";

    const bundle: LessonBundle = {
      version: "2.0",
      fullname_to_render: sourceFile || (this.lessonQuizDraft ? "imported_code.cpp" : ""),
      source_code: source_code,
      breakpoints: breakpoints,
      program_input: programInput,
      // 右側欄勾選了哪些面板；undefined（沒設定過）時 JSON 會省略，載入時回到舊行為。
      sidebar_panels: store.get("sidebar_selection"),
    };
    if (this.lessonQuizDraft) bundle.quiz = cloneQuiz(this.lessonQuizDraft);
    return bundle;
  };

  exportProject = () => {
    const projectData = this.buildProjectBundle();

    const jsonStr = JSON.stringify(projectData, null, 2);

    // 優先使用 File System Access API（支援另存新檔 / 覆蓋本地檔案）
    if ((window as any).showSaveFilePicker) {
      (async () => {
        try {
          const fileHandle = await (window as any).showSaveFilePicker({
            suggestedName: "project.gdbgui.json",
            types: [{
              description: "gdbgui project",
              accept: { "application/json": [".json"] },
            }],
          });
          const writable = await fileHandle.createWritable();
          await writable.write(jsonStr);
          await writable.close();
        } catch (err) {
          if (err.name !== "AbortError") {
            console.error("Save failed", err);
            Actions.add_console_entries("儲存失敗：" + err.message, constants.console_entry_type.STD_ERR);
          }
        }
      })();
    } else {
      // Fallback：瀏覽器不支援 File System Access API 時降級為下載
      const dataStr = "data:text/json;charset=utf-8," + encodeURIComponent(jsonStr);
      const downloadAnchorNode = document.createElement('a');
      downloadAnchorNode.setAttribute("href", dataStr);
      downloadAnchorNode.setAttribute("download", "project.gdbgui.json");
      document.body.appendChild(downloadAnchorNode);
      downloadAnchorNode.click();
      downloadAnchorNode.remove();
    }
  };

  triggerImport = () => {
    if (this.fileInputRef && this.fileInputRef.current) {
      this.fileInputRef.current.click();
    }
  };

  applyGeneratedCode = (code: string, breakpointLines: number[] = []) => {
    const model = this.editorInstance?.getModel?.();
    if (!model || !this.editorInstance) return;
    this.editorInstance.pushUndoStop();
    // Model-level edit (not editor.executeEdits, which is a no-op when the
    // editor is readOnly) so apply works in play mode too, like saveLinePanel.
    model.pushEditOperations([], [{ range: model.getFullModelRange(), text: code }], () => null);
    this.editorInstance.pushUndoStop();
    // 教案的斷點就是教案應該有的斷點（跟 Import JSON 一樣整組取代）：舊斷點的行號是
    // 對著舊程式碼放的，程式換掉之後留著只會停在不相干的行。
    // 沒推導出斷點（沒有 [continue] 跳行、沒有遞迴）就不動使用者自己放的斷點。
    if (breakpointLines.length > 0) {
      const bps = toFrontendBreakpoints(breakpointLines);
      store.set("breakpoints", bps);
      localStorage.setItem("breakpoints", JSON.stringify(bps));
    }
  };

  /**
   * 「＋ 新草稿」：把編輯器換成一份空骨架，並解除目前的教案身分。
   *
   * 走 applyProjectBundle 是為了繼承它已經處理好的事（殺掉執行中的 gdb、清空
   * 課堂題目、重設斷點與程式輸入）。但那條路徑不會動 currentLessonId——那是
   * 從首頁選教案進來（?lesson= 網址）在外層設的。不在這裡清掉的話，接著按「儲存教案」會覆蓋掉
   * 使用者剛才開著的那一篇。
   */
  startNewDraft = () => {
    this.applyProjectBundle(newDraftBundle());
    this.currentLessonId = null;
    this.currentLessonIsMine = false;
    this.lessonVersionSummaries = [];
    this.forceUpdate();
  };

  handleImport = (event: React.ChangeEvent<HTMLInputElement>) => {
    const file = event.target.files?.[0];
    if (!file) return;

    const reader = new FileReader();
    reader.onload = (e) => {
      try {
        const content = e.target?.result as string;
        this.applyProjectBundle(JSON.parse(content));
      } catch (err) {
        console.error("Error parsing project file", err);
        Actions.add_console_entries("解析專案檔案時發生錯誤", constants.console_entry_type.STD_ERR);
      }
    };
    reader.readAsText(file);
    event.target.value = '';
  };

  // 把一份 bundle 套進編輯器。「Import JSON」（本機檔案）與從首頁選教案開啟
  // （伺服器上的教案）走同一條路徑：兩邊拿到的是同一種 bundle 物件，拆成兩份
  // 實作就會有一天只有其中一邊懂新的欄位。
  applyProjectBundle = (projectData: any): LessonBundle => {
        // 若 GDB inferior 正在執行或暫停中，先強制終止，再套用新的 bundle
        const infState = store.get("inferior_program");
        if (
          infState === constants.inferior_states.running ||
          infState === constants.inferior_states.paused
        ) {
          GdbApi.run_gdb_command("kill");
          Actions.inferior_program_exited();
        }

        // Legacy (v1) projects carry guide/tts/layout separately in line_data;
        // normalizeBundle merges that into //@ comments on the matching source lines
        // so the imported source text becomes the single source of truth. Projects
        // already exported in the new format (no line_data) pass through unchanged.
        const v2 = normalizeBundle(projectData);
        const mergedSource = v2.source_code;
        const quizValidation = validateQuiz(
          projectData && projectData.quiz,
          mergedSource,
          v2.fullname_to_render || "imported_code.cpp"
        );
        this.lessonQuizErrors = quizValidation.errors;
        this.lessonQuizDraft = quizValidation.quiz;
        if (
          quizValidation.errors.length > 0 &&
          projectData &&
          projectData.quiz &&
          quizValidation.errors.every(error =>
            /錨點|來源檔案|同一程式碼行/.test(error)
          )
        ) {
          this.lessonQuizDraft = cloneQuiz(projectData.quiz as QuizSpec);
        }
        if (quizValidation.errors.length > 0) {
          Actions.add_console_entries(
            `課堂題目需要修正：${quizValidation.errors.join(" ")}`,
            constants.console_entry_type.STD_ERR
          );
        }

        if (this.editorInstance) {
          this.editorInstance.setValue(mergedSource);
          // 強制下次 Start 一定重新編譯（不論程式碼內容是否與上次相同）
          (window as any).last_compiled_code = null;
        } else {
          // Monaco 尚未掛載（FILE_MISSING / NONE_AVAILABLE 狀態）
          //
          // 交棒給 handleEditorDidMount。少了這一行，/?lesson= 在暖快取下會
          // 靜默失敗：bundle 已經收到、也寫進了下面的 cache 與 localStorage，
          // 但 Monaco 早一步用預設值建好 model，之後沒有任何東西再回頭去讀。
          // 冷載入時 Monaco 慢、教案先落地，所以看起來是間歇性的——實際上
          // 只取決於 fetch 與 Monaco 掛載誰先到。
          (global_variable as any).__pending_source_code = mergedSource;

          // 將 source_code 直接注入 FileOps cache，讓 Monaco 立刻顯示
          const lines = mergedSource.split("\n");
          const source_code_obj: any = {};
          lines.forEach((line: string, idx: number) => {
            source_code_obj[idx + 1] = escapeHtml(line);
          });
          const numLines = lines.length;
          // 用現有 fullname 或建立一個合成名稱
          const syntheticFullname = this.state.fullname_to_render || "imported_code.cpp";
          FileOps.add_source_file_to_cache(syntheticFullname, source_code_obj, Date.now() / 1000, numLines);
          store.set("fullname_to_render", syntheticFullname);
          store.set("source_code_state", constants.source_code_states.SOURCE_CACHED);
          store.set("source_code_selection_state", constants.source_code_selection_states.USER_SELECTION);
          // 存入 localStorage，讓 click_run_button 的 fallback 也能找到
          localStorage.setItem("gdbgui_editor_code_" + syntheticFullname, mergedSource);
          // 清除 last_compiled_code，避免 Run 誤判「程式碼未變」而跳過重新 compile
          (window as any).last_compiled_code = null;
        }
        // 把 import 進來的程式碼存進 localStorage 的 fallback 鏈：
        // get_monaco_value 在 Monaco 重新 mount 時會先查 gdbgui_last_edited_filename，
        // 若不存此處，Monaco 重 mount 後會撈回舊檔案，導致 Run 時跑舊程式碼。
        const _importKey = "__imported__";
        localStorage.setItem("gdbgui_editor_code_" + _importKey, mergedSource);
        localStorage.setItem("gdbgui_editor_filename_" + _importKey, _importKey);
        localStorage.setItem("gdbgui_last_edited_filename", _importKey);

        // refreshAnnotationGlobals() will also run via onDidChangeModelContent once
        // Monaco processes the setValue() above; call it directly too so
        // global_variable.__line/__tts/__layout are correct even if Monaco isn't
        // mounted yet (it re-parses on mount in that case).
        if (this.editorInstance) {
          this.refreshAnnotationGlobals();
        }

        let programInput = localStorage.getItem("gdbgui_program_input") || store.get("program_input") || "";
        if (projectData.program_input !== undefined) {
          programInput = projectData.program_input;
          localStorage.setItem("gdbgui_program_input", programInput);
          store.set("program_input", programInput);
        }
        // 沒有 sidebar_panels 的舊教案設成 undefined，等於回到全部面板可見的舊行為。
        store.set("sidebar_selection", projectData.sidebar_panels);

        // import 後的 fullname_to_render（可能是合成名稱或舊路徑）
        const currentFullname = this.state.fullname_to_render || "imported_code.cpp";

        const normalizeBkpts = (bkpts: any[]) =>
          bkpts
            .filter((b: any) => b.is_normal_breakpoint !== false && !b.is_child_breakpoint)
            .map((b: any, idx: number) => ({
              ...b,
              // import 後 fullname_to_render 會被重設為 ""，用 "" 才能讓
              // get_breakpoint_lines_for_file("") 找到並在 Monaco gutter 顯示標記。
              // Run 後 save_breakpoints 的 dedup-by-line 會自動換成 GDB 確認的路徑。
              fullname: "",
              fullname_to_display: "",
              enabled: b.enabled ?? "y",
              number: typeof b.number === 'string' && b.number.startsWith('frontend_')
                ? b.number
                : `frontend_${idx + 1}`
            }));

        let breakpoints = store.get("breakpoints") || [];
        if (projectData.breakpoints !== undefined && Array.isArray(projectData.breakpoints)) {
          // JSON 有 breakpoints 欄位：匯入時一律套用（教案的斷點就是教案應該有的斷點）
          const frontendBkpts = normalizeBkpts(projectData.breakpoints);
          breakpoints = frontendBkpts;
          store.set("breakpoints", frontendBkpts);
          localStorage.setItem("breakpoints", JSON.stringify(frontendBkpts));
        }
        // JSON 沒有 breakpoints 欄位：保留現有斷點，不做任何更改

        Actions.add_console_entries("Project imported successfully. Please click Run/Restart to recompile.", constants.console_entry_type.GDBGUI_OUTPUT);

        // 清除 fullname 與 initialFullname，讓 render 回到 NONE_AVAILABLE 空白狀態，
        // Monaco 路徑的 isMonacoMainFile 條件（initialFullname===null）因此成立，
        // edit_mode 才能正確生效並顯示匯入的程式碼
        this.initialFullname = null;
        store.set("fullname_to_render", "");
        store.set("source_code_state", constants.source_code_states.NONE_AVAILABLE);
        store.set("edit_mode", true);
        return {
          version: "2.0",
          fullname_to_render: v2.fullname_to_render || currentFullname,
          source_code: mergedSource,
          breakpoints,
          program_input: programInput,
        };
  };

  // ── 教案分享 ───────────────────────────────────────────────────────────────
  //
  // Import JSON / Export JSON（本機檔案）保留不動——備份與離線交換仍然有用。
  // 底下這顆是另一條路：存進自己的帳號。開別人的教案改從首頁的教案庫選。
  //
  // 擁有權仍由伺服器決定；前端的 is_mine 只用來決定是否先顯示差異確認。

  //: 目前這份內容對應到伺服器上的哪一篇教案（沒有就是還沒存過）。
  currentLessonId: number | null = null;
  currentLessonTitle: string | null = null;
  currentLessonIsMine = false;
  currentLessonVersion: number | null = null;
  selectedLessonParentVersion: number | null = null;
  lessonBaseline: LessonSnapshot | null = null;
  lessonBundleTemplate: LessonBundle | null = null;
  lessonQuizDraft: QuizSpec | null = null;
  lessonQuizErrors: string[] = [];
  pendingLessonCommit: { title: string; bundle: LessonBundle } | null = null;
  lessonVersionSummaries: VersionSummary[] = [];
  lessonHistoryHeadVersion: number | null = null;
  selectedLessonVersion: LessonSnapshot | null = null;
  selectedLessonVersionParent: LessonSnapshot | null = null;
  lessonHistoryRequest = 0;
  liveQuizContentDirty = false;
  liveQuizVersionLock = false;

  lessonSnapshot = (title: string, bundle: LessonBundle, version: number): LessonSnapshot => ({
    title,
    bundle: JSON.parse(JSON.stringify(bundle)),
    version,
    parentVersion: null,
    createdAt: "",
  });

  lessonBundleForSave = (): LessonBundle =>
    mergeLessonBundle(this.lessonBundleTemplate, this.buildProjectBundle() as LessonBundle);

  liveQuizStartError = (): string | null => {
    if (this.liveQuizVersionLock) return null;
    if (!this.lessonBaseline || !this.currentLessonTitle) return "教案仍在載入，請稍後再開始。";
    const bundle = this.lessonBundleForSave();
    const checked = validateQuiz(
      this.lessonQuizDraft,
      bundle.source_code,
      bundle.fullname_to_render || "imported_code.cpp"
    );
    if (checked.errors.length) return `課堂題目需要修正：\n${checked.errors.join("\n")}`;
    const sessionBundle = (value: LessonBundle): LessonBundle => ({
      version: value.version,
      fullname_to_render: value.fullname_to_render,
      source_code: value.source_code,
      quiz: value.quiz || null,
    });
    return hasSnapshotChanges(
      { ...this.lessonBaseline, bundle: sessionBundle(this.lessonBaseline.bundle) },
      { title: this.currentLessonTitle, bundle: sessionBundle(bundle) }
    )
      ? "請先儲存目前的教案修改，再開始即時課堂。"
      : null;
  };

  // 播放模式（Run 之後）編輯器唯讀；教學頁例外——學習者要能改完 //@ 再按 Enter 連續重播。
  playModeLocksEditor = () => !this.state.edit_mode && !(window as any).initial_data?.tutorial;

  setLiveQuizVersionLock = (locked: boolean) => {
    this.liveQuizVersionLock = locked;
    if (locked) {
      this.closeLinePanel();
      store.set("edit_mode", false);
    }
    if (this.editorInstance) {
      const readOnly = locked || this.playModeLocksEditor();
      this.editorInstance.updateOptions({
        readOnly,
        extraEditorClassName: readOnly ? "gdbgui-readonly-editor" : "",
      });
    }
    this.setState({
      showLessonGen: false,
      showQuizAuthoring: false,
      showLessonCommit: false,
      showLessonHistory: false,
    } as any);
  };

  prepareLiveQuizVersion = (version: number): Promise<void> => {
    if (this.currentLessonId === null || !Number.isInteger(version) || version <= 0) {
      return Promise.reject(new Error("課堂版本無效，無法開始。"));
    }
    // 已經載著同一個版本就只上鎖，不重載。重載會換掉編輯器裡的原始碼與 binary，
    // 若此時程式正在跑，下一步會得到 "The program is not being run."
    if (!needsLessonVersionReload(this.currentLessonVersion, version, Boolean(this.lessonBaseline))) {
      this.setLiveQuizVersionLock(true);
      return Promise.resolve();
    }
    return fetch(`/api/lessons/${this.currentLessonId}/versions/${version}`, {
      credentials: "same-origin"
    })
      .then(response =>
        response.ok ? response.json() : Promise.reject(new Error("無法載入課堂版本。"))
      )
      .then(payload => {
        const snapshot = this.lessonSnapshotFromApi(payload);
        if (!snapshot || snapshot.version !== version) {
          throw new Error("課堂版本資料無效。");
        }
        const hydratedBundle = this.applyProjectBundle(snapshot.bundle);
        this.lessonBundleTemplate = mergeLessonBundle(snapshot.bundle, hydratedBundle);
        this.setLiveQuizVersionLock(true);
      });
  };

  finishLiveQuiz = (): Promise<void> => {
    if (this.currentLessonId === null) {
      this.setLiveQuizVersionLock(false);
      return Promise.resolve();
    }
    return this.loadLessonFromServer(this.currentLessonId).then(loaded => {
      if (!loaded) throw new Error("無法載回最新教案版本。");
      this.setLiveQuizVersionLock(false);
    });
  };

  lessonSnapshotFromApi = (payload: any): LessonSnapshot | null => {
    if (
      !payload ||
      !Number.isInteger(payload.version) ||
      payload.version <= 0 ||
      typeof payload.title !== "string" ||
      !payload.bundle ||
      typeof payload.bundle !== "object" ||
      Array.isArray(payload.bundle) ||
      (payload.parent_version !== null &&
        (!Number.isInteger(payload.parent_version) || payload.parent_version <= 0))
    ) {
      return null;
    }
    return {
      ...this.lessonSnapshot(payload.title, payload.bundle as LessonBundle, payload.version),
      parentVersion: payload.parent_version,
      createdAt: typeof payload.created_at === "string" ? payload.created_at : "",
    };
  };

  lessonSummaryFromApi = (payload: any): VersionSummary | null => {
    if (
      !payload ||
      !Number.isInteger(payload.version) ||
      payload.version <= 0 ||
      (payload.parent_version !== null &&
        (!Number.isInteger(payload.parent_version) || payload.parent_version <= 0))
    ) {
      return null;
    }
    return {
      version: payload.version,
      parentVersion: payload.parent_version,
      createdAt: typeof payload.created_at === "string" ? payload.created_at : "",
    };
  };

  lessonIdFromUrl = (): number | null => {
    try {
      const raw = new URLSearchParams(window.location.search).get("lesson");
      if (!raw) return null;
      const id = parseInt(raw, 10);
      return Number.isFinite(id) && id > 0 ? id : null;
    } catch (_) {
      return null;
    }
  };

  loadLessonFromServer = (lessonId: number): Promise<boolean> => {
    return fetch(`/api/lessons/${lessonId}`, { credentials: "same-origin" })
      .then((response) =>
        response.ok ? response.json() : Promise.reject(new Error("load failed"))
      )
      .then((payload) => {
        this.currentLessonId = payload.id;
        this.currentLessonTitle = payload.title;
        this.currentLessonIsMine = Boolean(payload.is_mine);
        this.currentLessonVersion = Number.isInteger(payload.current_version)
          ? payload.current_version
          : null;
        const bundle = payload.bundle || {};
        const hydratedBundle = this.applyProjectBundle(bundle);
        this.lessonBundleTemplate = mergeLessonBundle(bundle as LessonBundle, hydratedBundle);
        this.lessonBaseline = null;
        this.selectedLessonParentVersion = null;
        const version = this.currentLessonVersion;
        if (version !== null) {
          this.lessonBaseline = this.lessonSnapshot(
            payload.title,
            this.lessonBundleTemplate,
            version
          );
        }
        this.liveQuizContentDirty = false;
        this.setState({} as any);
        Actions.add_console_entries(
          `已載入教案「${payload.title}」（作者：${payload.author_display_name}）。` +
            (payload.is_mine ? "" : " 儲存時會存成你自己的一份副本。"),
          constants.console_entry_type.GDBGUI_OUTPUT
        );
        return true;
      })
      .catch(() => {
        Actions.add_console_entries(
          "無法載入教案。",
          constants.console_entry_type.STD_ERR
        );
        return false;
      });
  };

  /**
   * 存檔前的阻擋理由，沒有就回 null。
   *
   * 以前這些各自用 window.alert 講，而瀏覽器可以把對話框整個關掉——關掉之後
   * 使用者按了按鈕什麼都不會發生，也不知道為什麼。現在一律顯示在頁面內的
   * 存檔對話框裡。
   */
  lessonSaveBlockedReason = (): string | null => {
    if (this.lessonQuizDraft) {
      const checked = validateQuiz(
        this.lessonQuizDraft,
        this.editorInstance?.getValue?.() || "",
        this.state.fullname_to_render ||
          (this.lessonBundleTemplate && this.lessonBundleTemplate.fullname_to_render) ||
          "imported_code.cpp"
      );
      this.lessonQuizErrors = checked.errors;
      if (checked.quiz) this.lessonQuizDraft = checked.quiz;
    }
    if (this.lessonQuizErrors.length > 0) {
      return `課堂題目需要修正後才能儲存：\n${this.lessonQuizErrors.join("\n")}`;
    }
    // 開了編輯器直接按儲存 = 發布一篇 Hello World；教案庫裡大部分垃圾都是這樣來的。
    // ponytail: 只比對預設模板。不擋空白——空白教案是 lesson-version 明確支援的情況。
    if (isUntouchedTemplate(this.editorInstance?.getValue?.() || "")) {
      return "這還是預設的範例程式。請先寫下自己的程式碼，或從教案庫載入一篇教案，再儲存。";
    }
    return null;
  };

  saveLessonToAccount = () => {
    this.setState({ showLessonSave: true } as any);
  };

  /** 使用者在存檔對話框按下「儲存」。 */
  confirmLessonSave = (trimmed: string) => {
    this.setState({ showLessonSave: false } as any);
    const candidate = { title: trimmed, bundle: this.lessonBundleForSave() };
    if (this.currentLessonId !== null && this.currentLessonIsMine) {
      if (!this.lessonBaseline) {
        Actions.add_console_entries(
          "教案仍在載入，請稍後再儲存。",
          constants.console_entry_type.STD_ERR
        );
        return;
      }
      const parentVersion = this.selectedLessonParentVersion || this.currentLessonVersion;
      if (
        parentVersion === this.currentLessonVersion &&
        !hasSnapshotChanges(this.lessonBaseline, candidate)
      ) {
        Actions.add_console_entries(
          "教案沒有變更，沒有建立新版本。",
          constants.console_entry_type.GDBGUI_OUTPUT
        );
        return;
      }
      this.pendingLessonCommit = candidate;
      this.setState({ showLessonCommit: true } as any);
      return;
    }

    this.persistLesson(candidate);
  };

  persistLesson = (
    candidate: { title: string; bundle: LessonBundle },
    parentVersion?: number
  ) => {
    const isUpdate = this.currentLessonId !== null;
    const body: any = { title: candidate.title, bundle: candidate.bundle };
    if (isUpdate && this.currentLessonIsMine && parentVersion !== undefined) {
      body.parent_version = parentVersion;
    }
    fetch(isUpdate ? `/api/lessons/${this.currentLessonId}` : "/api/lessons", {
      method: isUpdate ? "PUT" : "POST",
      credentials: "same-origin",
      headers: {
        "Content-Type": "application/json",
        "x-csrftoken": (window as any).initial_data?.csrf_token || "",
      },
      body: JSON.stringify(body),
    })
      .then((response) =>
        response
          .json()
          .catch(() => ({}))
          .then((payload: any) => {
            if (!response.ok) {
              throw new Error(payload.message || "儲存失敗。");
            }
            return payload;
          })
      )
      .then((payload: any) => {
        this.currentLessonId = payload.id;
        this.currentLessonTitle = candidate.title;
        this.currentLessonIsMine = true;
        this.currentLessonVersion = Number.isInteger(payload.version)
          ? payload.version
          : this.currentLessonVersion || 1;
        this.lessonBaseline = this.lessonSnapshot(
          candidate.title,
          candidate.bundle,
          this.currentLessonVersion || 1
        );
        this.lessonBundleTemplate = JSON.parse(JSON.stringify(candidate.bundle));
        this.liveQuizContentDirty = false;
        this.selectedLessonParentVersion = null;
        this.pendingLessonCommit = null;
        this.setState({ showLessonCommit: false } as any);

        // 網址跟著換成實際儲存的那一篇。
        //
        // fork 之後畫面上完全看不出差別——內容一樣、標題一樣、網址還指著原作者
        // 那篇。使用者會以為根本沒存。換掉網址之後「我現在在自己的副本上」變成
        // 自明的，重新整理也不會又回到原作者那篇。第一次儲存新教案同理。
        try {
          const url = new URL(window.location.href);
          if (payload.id && url.searchParams.get("lesson") !== String(payload.id)) {
            url.searchParams.set("lesson", String(payload.id));
            window.history.replaceState({}, "", url.toString());
          }
        } catch {
          // 網址更新只是輔助，失敗不該影響已經成功的儲存。
        }

        const message = payload.forked
          ? `這篇教案不是你的，已在你名下另存一份「${candidate.title}」（原作者的版本沒有被更動）。\n\n` +
            `你現在編輯的是自己的副本，可以改指導、改題目、開即時課堂。`
          : `教案「${candidate.title}」已儲存到你的帳號。`;
        Actions.add_console_entries(message, constants.console_entry_type.GDBGUI_OUTPUT);
        // console 面板可能是收合的，而瀏覽器可以把 alert 整個關掉。存檔結果一律
        // 顯示在頁面內。
        this.setState({ lessonSaveNotice: { text: message, ok: true } } as any);
      })
      .catch((err: any) => {
        const text = err && err.message ? err.message : "儲存失敗。";
        Actions.add_console_entries(text, constants.console_entry_type.STD_ERR);
        this.setState({ lessonSaveNotice: { text, ok: false } } as any);
      });
  };

  confirmLessonCommit = () => {
    const candidate = this.pendingLessonCommit;
    const parentVersion = this.selectedLessonParentVersion || this.currentLessonVersion;
    if (!candidate || parentVersion === null) return;
    this.pendingLessonCommit = null;
    this.setState({ showLessonCommit: false } as any);
    this.persistLesson(candidate, parentVersion);
  };

  cancelLessonCommit = () => {
    this.pendingLessonCommit = null;
    this.setState({ showLessonCommit: false } as any);
  };

  openLessonHistory = () => {
    if (this.currentLessonId === null || !this.currentLessonIsMine) return;
    const lessonId = this.currentLessonId;
    fetch(`/api/lessons/${lessonId}/versions`, { credentials: "same-origin" })
      .then(response =>
        response.ok ? response.json() : Promise.reject(new Error("history failed"))
      )
      .then(payload => {
        const summaries = Array.isArray(payload.versions)
          ? payload.versions.map(this.lessonSummaryFromApi).filter(Boolean) as VersionSummary[]
          : [];
        const currentVersion = payload.current_version;
        if (
          !Number.isInteger(currentVersion) ||
          !summaries.some(summary => summary.version === currentVersion)
        ) {
          throw new Error("invalid history");
        }
        this.lessonVersionSummaries = summaries;
        this.lessonHistoryHeadVersion = currentVersion;
        this.selectedLessonVersion = null;
        this.selectedLessonVersionParent = null;
        this.lessonHistoryRequest++;
        this.setState({ showLessonHistory: true } as any);
        this.selectLessonVersion(currentVersion);
      })
      .catch(() => {
        Actions.add_console_entries(
          "無法讀取版本紀錄。",
          constants.console_entry_type.STD_ERR
        );
      });
  };

  selectLessonVersion = (version: number) => {
    if (this.currentLessonId === null || !this.currentLessonIsMine) return;
    const lessonId = this.currentLessonId;
    const request = ++this.lessonHistoryRequest;
    this.selectedLessonVersion = null;
    this.selectedLessonVersionParent = null;
    this.setState({} as any);
    fetch(`/api/lessons/${lessonId}/versions/${version}/diff`, {
      credentials: "same-origin"
    })
      .then(response =>
        response.ok ? response.json() : Promise.reject(new Error("diff failed"))
      )
      .then(payload => {
        if (request !== this.lessonHistoryRequest) return;
        const selected = this.lessonSnapshotFromApi(payload.version);
        const parent = payload.parent === null ? null : this.lessonSnapshotFromApi(payload.parent);
        if (!selected || (payload.parent !== null && !parent)) {
          throw new Error("invalid diff");
        }
        this.selectedLessonVersion = selected;
        this.selectedLessonVersionParent = parent;
        this.setState({} as any);
      })
      .catch(() => {
        if (request !== this.lessonHistoryRequest) return;
        Actions.add_console_entries(
          "無法讀取版本差異。",
          constants.console_entry_type.STD_ERR
        );
      });
  };

  restoreSelectedLessonVersion = () => {
    const selected = this.selectedLessonVersion;
    if (!selected) return;
    const hydratedBundle = this.applyProjectBundle(selected.bundle);
    this.currentLessonTitle = selected.title;
    this.lessonBundleTemplate = mergeLessonBundle(selected.bundle, hydratedBundle);
    this.selectedLessonParentVersion = selected.version;
    this.pendingLessonCommit = null;
    this.setState({ showLessonHistory: false, showLessonCommit: false } as any);
    Actions.add_console_entries(
      `已還原到 v${selected.version}；下次確認儲存會從此版本建立分支。`,
      constants.console_entry_type.GDBGUI_OUTPUT
    );
  };

  closeLessonHistory = () => {
    this.lessonHistoryRequest++;
    this.setState({ showLessonHistory: false } as any);
  };

  tempFullname = '';
  lastLoadedFilename: string | null = null;
  render() {
    if (this.tempFullname !== this.state.fullname_to_render) {
      this.tempFullname = this.state.fullname_to_render;
      console.log(this.tempFullname);
    }
    if (this.initialFullname === null) {
      this.initialFullname = this.state.fullname_to_render;
    }

    // Monaco always renders — code_body table view is eliminated.
    const obj = FileOps.get_source_file_obj_from_cache(this.state.fullname_to_render);

    const ftrForMonaco = this.state.fullname_to_render || "";

    // Keep initialFullname in sync so future checks remain stable
    this.initialFullname = ftrForMonaco;

    let value = "";
    if (this.editorInstance && this.lastLoadedFilename !== null) {
      // Monaco is already mounted — always prefer the live editor content
      let gotEditorValue = false;
      try {
        const editorValue = this.editorInstance.getValue();
        if (typeof editorValue === "string") {
          value = editorValue;
          gotEditorValue = true;
        }
      } catch (e) {}
      if (!gotEditorValue) {
        // Only a failed editor read falls back to storage/cache; an intentional
        // empty source is still a valid program and must remain empty.
        value = this.get_monaco_value(obj?.source_code_obj ?? null, obj?.num_lines_in_file ?? 0);
      } else if (this.lastLoadedFilename !== ftrForMonaco && this.lastLoadedFilename !== "" && ftrForMonaco !== "") {
        // Filename changed while Monaco was mounted — persist code under new key
        // so that a future remount (e.g. after assembly view) still finds it
        // Guard: skip when transitioning from NONE_AVAILABLE ("") to real file
        localStorage.setItem("gdbgui_editor_code_" + ftrForMonaco, value);
        localStorage.setItem("gdbgui_editor_filename_" + ftrForMonaco, ftrForMonaco);
      }
    } else {
      // Monaco is (re)mounting. A pending bundle may intentionally carry an
      // empty source, so distinguish that string from a missing pending value.
      const pending = (global_variable as any).__pending_source_code;
      value = typeof pending === "string"
        ? pending
        : this.get_monaco_value(obj?.source_code_obj ?? null, obj?.num_lines_in_file ?? 0);
    }
    this.lastLoadedFilename = ftrForMonaco;

      const monacoFontSize: number = (this.state as any).monaco_font_size || 14;
      const LINE_HEIGHT = Math.round(monacoFontSize * 1.5);
      const liveQuizStartError = this.liveQuizStartError();

      return (
        <div style={{ display: "flex", flexDirection: "column", height: "100%", width: "100%", position: "relative" }}>
          <div style={{ padding: "6px 8px", backgroundColor: "var(--surface)", borderBottom: "1px solid var(--line)", fontSize: "14px", fontFamily: "var(--font-body)", flexShrink: 0, display: "flex", flexDirection: "column", gap: "6px" }}>
            <div style={{ display: "flex", alignItems: "center", gap: "10px", minWidth: 0, fontFamily: "var(--font-mono)" }}>
              <strong>{(this.state.fullname_to_render || "").split(/[\\/]/).pop() || this.state.fullname_to_render}</strong>
              {/* 內容來源指示：不管教案在正式機上怎麼更新，這個編輯器顯示的其實是
                  哪一份，永遠一眼就看得出來——「未載入教案」是本機自動存檔（見
                  componentDidMount 的 autosave 還原邏輯），重新整理只會回到自己
                  上次編輯的內容，不會拿到教案庫最新版本。這正是「教案明明更新了、
                  重新整理卻還是看到舊的」這類回報的根源：以前完全沒有畫面上的提示，
                  兩種狀態長得一模一樣。 */}
              {this.currentLessonId !== null ? (
                <span
                  title={`從教案庫載入：${this.currentLessonTitle}`}
                  style={{ fontSize: "12px", color: "var(--ink-soft, #666)", whiteSpace: "nowrap", overflow: "hidden", textOverflow: "ellipsis" }}>
                  教案：{this.currentLessonTitle}
                  {this.currentLessonVersion !== null ? ` · v${this.currentLessonVersion}` : ""}
                </span>
              ) : (
                <span
                  className="draft-chip"
                  title="這是瀏覽器本機自動存檔的內容，不是教案庫裡的任何一篇。重新整理不會拿到教案庫的最新版本——要看最新內容，請按左上角「回首頁」重新選一次。"
                  style={{ fontSize: "12px", color: "#8a5a00", background: "#fff3cd", border: "1px solid #ffe08a", borderRadius: "4px", padding: "1px 6px", whiteSpace: "nowrap" }}>
                  ⚠ 本機草稿（未載入教案）
                </span>
              )}
            </div>
            <ToolbarHost>
              <span className="toolbar-group">
                <button
                  onClick={this.startNewDraft}
                  disabled={this.liveQuizVersionLock}
                  data-testid="new-draft"
                  className="btn btn-default btn-sm toolbar-btn"
                  title="清空編輯器，從一份空白的程式開始（不影響教案庫裡已儲存的教案）">
                  <span className="glyphicon glyphicon-file" />新草稿
                </button>
                <button
                  onClick={() => this.setState({ showLessonGen: !(this.state as any).showLessonGen } as any)}
                  disabled={this.liveQuizVersionLock}
                  className="btn btn-default btn-sm toolbar-btn"
                  title="用 AI 模型為目前程式碼生成 //@ 教案註解">
                  <span className="glyphicon glyphicon-magic" />AI 生成教案
                </button>
                <button
                  onClick={this.triggerImport}
                  disabled={this.liveQuizVersionLock}
                  className="btn btn-default btn-sm toolbar-btn">
                  <span className="glyphicon glyphicon-import" />Import JSON
                </button>
                <input
                  type="file"
                  accept=".json"
                  style={{ display: "none" }}
                  ref={this.fileInputRef}
                  onChange={this.handleImport}
                />
                <button
                  onClick={this.exportProject}
                  className="btn btn-default btn-sm toolbar-btn">
                  <span className="glyphicon glyphicon-export" />Export JSON
                </button>
              </span>
              {/* Import/Export JSON 讀寫本機檔案（備份與離線交換）；下一組是
                  帳號那條路：存進伺服器、以及瀏覽別人的教案。 */}
              <span className="toolbar-group">
                <button
                  onClick={() => this.setState({ showQuizAuthoring: true } as any)}
                  disabled={this.liveQuizVersionLock}
                  data-testid="quiz-authoring-open"
                  className="btn btn-default btn-sm toolbar-btn"
                  title={
                    this.isReadOnlyLesson()
                      ? "檢視這篇教案的課堂題目（別人的教案不能修改）"
                      : "編輯播放時自動出現的課堂單選題"
                  }>
                  <span className="glyphicon glyphicon-question-sign" />課堂題目
                </button>
                {this.currentLessonId !== null &&
                  this.currentLessonIsMine &&
                  this.lessonQuizDraft &&
                  this.lessonQuizDraft.questions.length > 0 && (
                    // 從按鈕改成預設勾選的勾選框：面板本來就該在側欄等著，不必先按一次
                    // 才出現。勾選只控制「面板顯不顯示」——真正開課（產 QR、學生可加入、
                    // 寫進資料庫）由「重新執行」觸發。
                    // data-testid 沿用舊值：那是 e2e 的契約，改名會靜默地讓測試失去目標。
                    <label
                      className="toolbar-toggle"
                      title={liveQuizStartError || "重新執行時開一堂新課；播放停在綁定行時自動出題"}
                      style={{ opacity: liveQuizStartError ? 0.5 : 1 }}>
                      <input
                        type="checkbox"
                        data-testid="live-quiz-open"
                        checked={Boolean((this.state as any).showLiveQuiz)}
                        disabled={Boolean(liveQuizStartError)}
                        onChange={event =>
                          this.setState({ showLiveQuiz: event.target.checked } as any)
                        }
                      />
                      <span className="glyphicon glyphicon-qrcode" />即時課堂
                    </label>
                  )}
              </span>
              <span className="toolbar-group">
                <button
                  onClick={this.saveLessonToAccount}
                  disabled={this.liveQuizVersionLock}
                  data-testid="save-lesson-to-account"
                  className="btn btn-default btn-sm toolbar-btn"
                  title="把目前的程式碼與斷點存成你帳號底下的一篇教案">
                  <span className="glyphicon glyphicon-floppy-save" />存到我的帳號
                </button>
                <LayoutMenu disabled={this.liveQuizVersionLock} />
                {this.currentLessonId !== null && this.currentLessonIsMine && (
                  <button
                    onClick={this.openLessonHistory}
                    disabled={this.liveQuizVersionLock}
                    data-testid="lesson-history-open"
                    className="btn btn-default btn-sm toolbar-btn"
                    title="檢視自己的教案版本歷史">
                    <span className="glyphicon glyphicon-time" />版本歷史
                  </button>
                )}
              </span>
              {/* 「清空全部中斷點」先收起來，之後真的需要再打開。
              <span className="toolbar-group">
                <button
                  onClick={this.clearAllBreakpoints}
                  className="btn btn-default btn-sm toolbar-btn"
                  title="Clear all breakpoints"
                  style={{ color: "#c0392b" }}>
                  <span className="glyphicon glyphicon-trash" />Breakpoints
                </button>
              </span>
              */}
            </ToolbarHost>
          </div>
          {(this.state as any).showLessonGen && (
            <LessonGenPanel
              getSource={() => this.editorInstance?.getValue?.() || ""}
              onApply={(code, breakpoints) => {
                this.applyGeneratedCode(code, breakpoints);
                this.setState({ showLessonGen: false } as any);
              }}
              onClose={() => this.setState({ showLessonGen: false } as any)}
            />
          )}
          {(this.state as any).showAutosavePrompt && (
            <AutosavePromptDialog
              savedAt={(this.state as any).autosaveSavedAt}
              filename={this._pendingAutosaveBundle?.fullname_to_render || null}
              onContinue={this._continueAutosaveDraft}
              onDiscard={this._discardAutosaveDraft}
            />
          )}
          {(this.state as any).showLessonSave && (
            <LessonSaveDialog
              initialTitle={this.currentLessonTitle || "我的教案"}
              blockedReason={this.lessonSaveBlockedReason()}
              isFork={this.isReadOnlyLesson()}
              onConfirm={this.confirmLessonSave}
              onClose={() => this.setState({ showLessonSave: false } as any)}
            />
          )}
          {(this.state as any).lessonSaveNotice && (
            <div
              data-testid="lesson-save-notice"
              onClick={() => this.setState({ lessonSaveNotice: null } as any)}
              title="點一下關閉"
              style={{
                position: "fixed",
                right: "16px",
                bottom: "16px",
                zIndex: 2500,
                maxWidth: "420px",
                padding: "12px 16px",
                cursor: "pointer",
                whiteSpace: "pre-wrap",
                fontSize: "13px",
                color: "var(--ink, #1e1b2e)",
                background: "#fff",
                border: "1px solid var(--line, #e5e2ef)",
                borderLeft: `3px solid ${
                  (this.state as any).lessonSaveNotice.ok ? "var(--ok, #2d7a4e)" : "var(--danger, #b42318)"
                }`,
                boxShadow: "0 10px 30px rgba(16,24,40,.18)",
              }}
            >
              {(this.state as any).lessonSaveNotice.text}
            </div>
          )}
          {(this.state as any).showQuizAuthoring && (
            <QuizAuthoringDialog
              readOnly={this.isReadOnlyLesson()}
              quiz={this.lessonQuizDraft}
              sourceCode={this.editorInstance?.getValue?.() || value}
              sourceFile={
                this.state.fullname_to_render ||
                (this.lessonBundleTemplate && this.lessonBundleTemplate.fullname_to_render) ||
                "imported_code.cpp"
              }
              getCursorLine={() =>
                Number(this.editorInstance?.getPosition?.()?.lineNumber) || 0
              }
              onSave={quiz => {
                this.lessonQuizDraft = cloneQuiz(quiz);
                this.lessonQuizErrors = [];
                const template = this.lessonBundleTemplate || this.buildProjectBundle();
                this.lessonBundleTemplate = {
                  ...template,
                  quiz: cloneQuiz(quiz)
                };
                this.setState({ showQuizAuthoring: false } as any);
              }}
              onClose={() => this.setState({ showQuizAuthoring: false } as any)}
            />
          )}
          {(this.state as any).showLiveQuiz &&
            this.currentLessonId !== null &&
            this.currentLessonIsMine &&
            this.lessonQuizDraft &&
            this.lessonQuizDraft.questions.length > 0 &&
            // 畫進側欄的掛載點，而不是留在程式碼上方。props 全是這個元件的方法，
            // 用 portal 就不必把這些狀態往上提到 RightSidebar。
            // 掛載點還沒出現時先不畫；side bar 掛好之後的下一次 render 就會補上。
            liveQuizSlot() !== null &&
            ReactDOM.createPortal(
              <LiveQuizPanel
                lessonId={this.currentLessonId}
                startError={this.liveQuizStartError}
                prepareVersion={this.prepareLiveQuizVersion}
                onSessionEnded={this.finishLiveQuiz}
                onClose={() => this.setState({ showLiveQuiz: false } as any)}
              />,
              liveQuizSlot() as Element
            )}
          {(this.state as any).showLessonCommit && this.lessonBaseline && this.pendingLessonCommit && (
            <LessonCommitDialog
              baseline={this.lessonBaseline}
              candidate={this.pendingLessonCommit}
              onConfirm={this.confirmLessonCommit}
              onCancel={this.cancelLessonCommit}
            />
          )}
          {(this.state as any).showLessonHistory && this.lessonHistoryHeadVersion !== null && (
            <LessonHistoryDialog
              versions={this.lessonVersionSummaries}
              currentVersion={this.lessonHistoryHeadVersion}
              selected={this.selectedLessonVersion}
              parent={this.selectedLessonVersionParent}
              onSelect={this.selectLessonVersion}
              onRestore={this.restoreSelectedLessonVersion}
              onClose={this.closeLessonHistory}
            />
          )}
          <div style={{ flex: 1, width: "100%", display: "flex", overflow: 'hidden' }}>
            {/* minWidth: 0 很重要：flex 子項預設 min-width:auto，Monaco 之前算出的像素寬度會把它撐住，
                窗格變窄後縮不回來，右邊一截（minimap、捲軸、指導面板的按鈕）就被相鄰面板蓋住。 */}
            <div style={{ flex: 1, minWidth: 0, height: "100%", position: 'relative' }}>
              <MonacoEditor
                height="100%"
                language="cpp"
                theme="light"
                value={value}
                editorDidMount={(getValue: any, editor: any) => {
                  this.handleEditorDidMount(getValue, editor);
                }}
                options={{
                  readOnly: this.liveQuizVersionLock || this.playModeLocksEditor(),
                  extraEditorClassName: this.liveQuizVersionLock || this.playModeLocksEditor() ? 'gdbgui-readonly-editor' : '',
                  glyphMargin: true,
                  lineNumbers: 'on',
                  scrollBeyondLastLine: false,
                  automaticLayout: true,
                  fontFamily: "monospace",
                  fontSize: monacoFontSize,
                  lineHeight: LINE_HEIGHT
                }}
              />
            </div>
          </div>
          {/* TTS 字幕已移至底部大字幕區顯示 */}
          {this.state.linePanel && this.panelDomNode && ReactDOM.createPortal(
            <LineAnnotationPanel
              lineNum={this.state.linePanel.lineNum}
              mode={this.state.linePanel.mode}
              draft={this.state.linePanel.draft}
              candidates={this.state.linePanel.candidates}
              onDraftChange={(patch) => this.setState({ linePanel: { ...this.state.linePanel!, draft: { ...this.state.linePanel!.draft, ...patch } } })}
              onToggleMode={() => { const m = this.state.linePanel!.mode === "simple" ? "advanced" : "simple"; store.set("annot_panel_mode", m); this.setState({ linePanel: { ...this.state.linePanel!, mode: m } }); }}
              onSave={this.saveLinePanel}
              onClose={this.closeLinePanel}
              onHeight={this.setPanelHeight}
            />,
            this.panelDomNode
          )}
        </div>
      );
  }

  componentDidUpdate(prevProps: any, prevState: any) {
    this.updateDecorations();

    // Autosave whenever breakpoints change. (Guide/TTS/layout edits go through
    // Monaco model edits, not React state, and beforeunload/saveAutosave already
    // captures the live source text — including any //@ comments — separately.)
    if (prevState.breakpoints !== this.state.breakpoints) {
      this._debouncedSaveAutosave();
    }

    // Sync Monaco readOnly / cursor class when edit_mode changes
    if (prevState.edit_mode !== this.state.edit_mode && this.editorInstance) {
      this.editorInstance.updateOptions({
        readOnly: this.liveQuizVersionLock || this.playModeLocksEditor(),
        extraEditorClassName: this.liveQuizVersionLock || this.playModeLocksEditor() ? 'gdbgui-readonly-editor' : '',
      });
    }

    // Sync Monaco font size when monaco_font_size changes
    if ((prevState as any).monaco_font_size !== (this.state as any).monaco_font_size && this.editorInstance) {
      const fs = (this.state as any).monaco_font_size || 14;
      this.editorInstance.updateOptions({
        fontSize: fs,
        lineHeight: Math.round(fs * 1.5),
      });
      // Read back Monaco's actual computed line height after options are applied
      if (this.monaco) {
        const actualLH: number = this.editorInstance.getOption(
          this.monaco.editor.EditorOption.lineHeight
        );
        if (actualLH > 0) store.set("monaco_line_height", actualLH);
      }
    }

    // 當 FILE_MISSING 時，嘗試從 localStorage 恢復程式碼（例如 Docker container 重啟後舊 temp 檔消失）
    if (this.state.source_code_state === constants.source_code_states.FILE_MISSING && this.state.fullname_to_render) {
      const fn = this.state.fullname_to_render;
      // 先找精確 key，再找任何 gdbgui_editor_code_* key
      let savedCode = localStorage.getItem("gdbgui_editor_code_" + fn);
      if (!savedCode || !savedCode.trim()) {
        for (let i = 0; i < localStorage.length; i++) {
          const key = localStorage.key(i);
          if (key && key.startsWith("gdbgui_editor_code_")) {
            const val = localStorage.getItem(key);
            if (val && val.trim()) { savedCode = val; break; }
          }
        }
      }
      if (savedCode && savedCode.trim()) {
        const lines = savedCode.split("\n");
        const source_code_obj: any = {};
        lines.forEach((line: string, idx: number) => { source_code_obj[idx + 1] = escapeHtml(line); });
        FileOps.add_source_file_to_cache(fn, source_code_obj, Date.now() / 1000, lines.length);
        const missing = store.get("missing_files").filter((f: string) => f !== fn);
        store.set("missing_files", missing);
        store.set("source_code_state", constants.source_code_states.SOURCE_CACHED);
        (window as any).last_compiled_code = null; // 強制重新編譯，避免 stale binary
      }
    }

    // Note: guide/tts/layout no longer need a per-file restore step on filename
    // change — they live inside the source text itself and refreshAnnotationGlobals()
    // (triggered by onDidChangeModelContent whenever Monaco's content changes, which
    // it does when switching files) keeps global_variable.__line/__tts/__layout in sync.

    // 當 GDB 暫停行號改變時，套用對應的 layout
    const prevLine = prevState.paused_on_frame ? prevState.paused_on_frame.line : null;
    const curLine  = this.state.paused_on_frame  ? this.state.paused_on_frame.line  : null;
    if (curLine && curLine !== prevLine) {
      this.applyLayout(curLine);
    }
    // 教學頁：按 Enter 的那次 Run 停下來了 → 數出這一行共會停到幾次。
    if (
      this._visitPending &&
      this.state.inferior_program === constants.inferior_states.paused &&
      this.state.paused_on_frame &&
      (prevState.inferior_program !== constants.inferior_states.paused ||
        prevState.paused_on_frame !== this.state.paused_on_frame)
    ) {
      this._finishVisit();
    }

    // 檢查是否有新的 TTS 語音發送過來
    if (this.state.tts_subtitle) {
      const isNew = !prevState.tts_subtitle || prevState.tts_subtitle.timestamp !== this.state.tts_subtitle.timestamp;
      if (isNew) {
        console.log("[SourceCode] New tts_subtitle detected:", this.state.tts_subtitle);
        this.showTtsBubble();
      }
    }

    let source_is_displayed =
      this.state.source_code_state === constants.source_code_states.SOURCE_CACHED ||
      this.state.source_code_state ===
      constants.source_code_states.ASSM_AND_SOURCE_CACHED;

    if (source_is_displayed) {
      // 將源代碼存儲到global_variable以供Visualizer使用
      let obj = FileOps.get_source_file_obj_from_cache(this.state.fullname_to_render);

      let fn = this.state.fullname_to_render;
      let isMainEditorFile = (this.initialFullname === null) || (fn === this.initialFullname) || (typeof fn === "string" && (fn.includes("uploaded_scripts") || fn.includes("uploads/")));

      if (obj && obj.source_code_obj && isMainEditorFile) {
        // Dynamically update the known main file to support re-compilation
        this.initialFullname = obj.fullname;

        if (this.editorInstance) {
          const lines = this.editorInstance.getValue().split(/\r?\n/);
          const source_obj: any = {};
          for (let i = 0; i < lines.length; i++) {
            source_obj[i + 1] = lines[i] + "\n";
          }
          (global_variable as any).__source_code = source_obj;
        } else {
          (global_variable as any).__source_code = obj.source_code_obj;
        }
        (global_variable as any).__source_code_fullname = obj.fullname;
      }

      if (this.state.make_current_line_visible) {
        // console.log(`還沒捲動過`);
        // console.trace();
        let success = SourceCode.make_current_line_visible();
        if (success) {
          store.set("make_current_line_visible", false);
        }
      }
    }

  }

  get_body() {
    const states = constants.source_code_states;
    switch (this.state.source_code_state) {
      case states.ASSM_AND_SOURCE_CACHED: // fallthrough
      case states.SOURCE_CACHED: {
        let obj = FileOps.get_source_file_obj_from_cache(this.state.fullname_to_render);
        if (!obj) {
          console.error("expected to find source file");
          return this.get_body_empty();
        }
        let paused_addr = this.state.paused_on_frame
          ? this.state.paused_on_frame.addr
          : null,
          start_linenum = store.get("source_linenum_to_display_start"),
          end_linenum = store.get("source_linenum_to_display_end");
        return this.get_body_source_and_assm(
          obj.fullname,
          obj.source_code_obj,
          obj.assembly,
          paused_addr,
          start_linenum,
          end_linenum,
          obj.num_lines_in_file
        );
      }
      case states.FETCHING_SOURCE: {
        return (
          <tr>
            <td>正在讀取原始碼，請稍候</td>
          </tr>
        );
      }
      case states.ASSM_CACHED: {
        let paused_addr = this.state.paused_on_frame
          ? this.state.paused_on_frame.addr
          : null,
          assm_array = this.state.disassembly_for_missing_file;
        return this.get_body_assembly_only(assm_array, paused_addr);
      }
      case states.FETCHING_ASSM: {
        return (
          <tr>
            <td>正在讀取組合語言，請稍候</td>
          </tr>
        );
      }
      case states.ASSM_UNAVAILABLE: {
        let paused_addr = this.state.paused_on_frame
          ? this.state.paused_on_frame.addr
          : null;
        return (
          <tr>
            <td>cannot access address {paused_addr}</td>
          </tr>
        );
      }
      case states.FILE_MISSING: {
        return (
          <tr>
            <td>file not found: {this.state.fullname_to_render}</td>
          </tr>
        );
      }
      case states.NONE_AVAILABLE: {
        return this.get_body_empty();
      }
      default: {
        console.error("developer error: unhandled state");
        return this.get_body_empty();
      }
    }
  }
  click_gutter(line_num: any) {
    // 以前遺留的殘影（行號超出程式末尾的斷點，Monaco 把它畫在最後一行）會讓使用者點最後
    // 一行時只是多加一個、舊的永遠點不掉。這是使用者主動點擊、內容已穩定的時機，順手清掉。
    const lineCount = this.editorInstance?.getModel?.()?.getLineCount?.();
    if (lineCount) {
      const current = store.get("breakpoints") || [];
      const cleaned = dropOutOfRange(current, lineCount);
      if (cleaned !== current) store.set("breakpoints", cleaned);
    }
    Breakpoints.add_or_remove_breakpoint(this.state.fullname_to_render || "", line_num);
  }

  _get_source_line(
    source: any,
    line_should_flash: any,
    is_gdb_paused_on_this_line: any,
    line_num_being_rendered: any,
    has_bkpt: any,
    has_disabled_bkpt: any,
    has_conditional_bkpt: any,
    assembly_for_line: any,
    paused_addr: any
  ) {
    let row_class = ["srccode"];

    if (is_gdb_paused_on_this_line) {
      row_class.push("paused_on_line");
    } else if (line_should_flash) {
      row_class.push("flash");
    }

    // Compile error/warning highlighting for code_body rows
    // Only show when currently displaying the user's own source file (not a library header)
    const _userSrcFn: string = (this.state as any).user_source_fullname || "";
    const _ftrNow: string = this.state.fullname_to_render || "";
    const _onUserFile = _userSrcFn !== "" && _ftrNow === _userSrcFn;
    const compileErrors: any[] = _onUserFile ? ((this.state as any).compile_errors || []) : [];
    const lineErrors = compileErrors.filter((e: any) => e.line === line_num_being_rendered);
    const hasError   = lineErrors.some((e: any) => e.severity === "error");
    const hasWarning = lineErrors.some((e: any) => e.severity === "warning");
    if (hasError)        row_class.push("compile-error-tr");
    else if (hasWarning) row_class.push("compile-warning-tr");

    let id = "";
    if (
      this.state.source_code_selection_state ===
      constants.source_code_selection_states.PAUSED_FRAME
    ) {
      if (is_gdb_paused_on_this_line) {
        id = "scroll_to_line";
      }
    } else if (
      this.state.source_code_selection_state ===
      constants.source_code_selection_states.USER_SELECTION
    ) {
      if (line_should_flash) {
        id = "scroll_to_line";
      }
    }

    let gutter_cls = "";
    if (has_disabled_bkpt) {
      gutter_cls = "disabled_breakpoint";
    } else if (has_conditional_bkpt) {
      gutter_cls = "conditional_breakpoint";
    } else if (has_bkpt) {
      gutter_cls = "breakpoint";
    }

    let assembly_content = [];
    if (assembly_for_line) {
      let i = 0;
      for (let assm of assembly_for_line) {
        assembly_content.push(SourceCode._get_assm_content(i, assm, paused_addr));
        assembly_content.push(<br key={"br" + i} />);
        i++;
      }
    }

    // Build inline error/warning badges for this line
    const errorBadges = lineErrors.map((e: any, i: number) => {
      const isErr = e.severity === "error";
      return (
        <span
          key={i}
          className="compile-error-badge"
          style={{
            marginLeft: "10px",
            fontSize: "0.82em",
            color: isErr ? "#b71c1c" : "#e65100",
            background: isErr ? "rgba(211,47,47,0.10)" : "rgba(245,124,0,0.10)",
            borderRadius: "3px",
            padding: "0 5px",
            fontFamily: "sans-serif",
            fontStyle: "italic",
            whiteSpace: "nowrap",
          }}
        >
          {isErr ? "✖" : "⚠"} {e.message}
        </span>
      );
    });

    return (
      <tr id={id} key={line_num_being_rendered} className={`${row_class.join(" ")}`}>
        {this.get_linenum_td(line_num_being_rendered, gutter_cls)}

        <td style={{ verticalAlign: "top" }} className="loc">
          <span className="wsp" dangerouslySetInnerHTML={{ __html: source }} />
          {errorBadges}
        </td>

        <td className="assembly">{assembly_content}</td>
      </tr>
    );
  }
  get_linenum_td(linenum: any, gutter_cls = "") {
    let dotColor = "";
    if (gutter_cls === "breakpoint") dotColor = "#E53935";
    else if (gutter_cls === "disabled_breakpoint") dotColor = "#EF9A9A";
    else if (gutter_cls === "conditional_breakpoint") dotColor = "#FB8C00";

    return (
      <td
        style={{ verticalAlign: "top", width: "55px", minWidth: "55px", userSelect: "none", cursor: "pointer", padding: 0 }}
        className="line_num"
        onClick={() => this.click_gutter(linenum)}
      >
        <div style={{ display: "flex", alignItems: "center", height: "19px" }}>
          {/* glyph margin — 與 Monaco glyphMargin 對齊 */}
          <span style={{ display: "inline-flex", alignItems: "center", justifyContent: "center", width: "20px", height: "19px", flexShrink: 0 }}>
            {dotColor && (
              <span style={{ display: "inline-block", width: "12px", height: "12px", borderRadius: "50%", backgroundColor: dotColor, flexShrink: 0 }} />
            )}
          </span>
          {/* line number */}
          <span style={{ color: "#ababab", fontSize: "0.9em", paddingRight: "6px" }}>{linenum}</span>
        </div>
      </td>
    );
  }

  /**
   * example return value: mov $0x400684,%edi(00) main+8 0x0000000000400585
   */
  static _get_assm_content(key: any, assm: any, paused_addr: any) {
    let opcodes = assm.opcodes ? (
      <span className="instrContent">{`(${assm.opcodes})`}</span>
    ) : (
        ""
      ),
      instruction = Memory.make_addrs_into_links_react(assm.inst),
      func_name = assm["func-name"],
      offset = assm.offset,
      addr = assm.address,
      on_current_instruction = paused_addr === assm.address,
      cls = on_current_instruction ? "current_assembly_command" : "",
      asterisk = on_current_instruction ? (
        <span
          className="glyphicon glyphicon-chevron-right"
          style={{ width: "10px", display: "inline-block" }}
        />
      ) : (
          <span style={{ width: "10px", display: "inline-block" }}> </span>
        );
    return (
      <span key={key} style={{ whiteSpace: "nowrap" }} className={cls}>
        {/* @ts-expect-error ts-migrate(2769) FIXME: Property 'fontFamily' is missing in type '{ paddin... Remove this comment to see the full error message */}
        {asterisk} <MemoryLink addr={addr} style={{ paddingRight: "5px" }} />
        {opcodes /* i.e. mov */}
        <span className="instrContent">{instruction}</span>
        {func_name ? (
          <span>
            {func_name}+{offset}
          </span>
        ) : (
            ""
          )}
      </span>
    );
  }

  _get_assm_row(key: any, assm: any, paused_addr: any) {
    return (
      <tr key={key} className="srccode">
        <td className="assembly loc">
          {SourceCode._get_assm_content(key, assm, paused_addr)}
        </td>
      </tr>
    );
  }

  is_gdb_paused_on_this_line(line_num_being_rendered: any, line_gdb_is_paused_on: any) {
    if (this.state.paused_on_frame) {
      return (
        line_num_being_rendered === line_gdb_is_paused_on &&
        this.state.paused_on_frame.fullname === this.state.fullname_to_render
      );
    } else {
      return false;
    }
  }


  get_view_more_tr(fullname: any, linenum: any, node_key: any) {
    return (
      // @ts-expect-error ts-migrate(7053) FIXME: Element implicitly has an 'any' type because expre... Remove this comment to see the full error message
      <tr key={linenum} className="srccode" ref={el => (SourceCode[node_key] = el)}>
        <td />
        <td
          onClick={() => {
            Actions.view_file(fullname, linenum);
          }}
          style={{ fontStyle: "italic", paddingLeft: "10px" }}
          className="pointer"
        >
          view more
        </td>
      </tr>
    );
  }
  get_end_of_file_tr(linenum: any) {
    return (
      <tr key={linenum}>
        <td />
        <td style={{ fontStyle: "italic", paddingLeft: "10px", fontSize: "0.8em" }}>
          (end of file)
        </td>
      </tr>
    );
  }
  get_line_nums_to_render(
    source_code_obj: any,
    start_linenum: any,
    line_to_flash: any,
    end_linenum: any
  ) {
    let start_linenum_to_render = start_linenum;
    let end_linenum_to_render = end_linenum;
    let linenum = start_linenum;

    // go backwards from center until missing element is found
    // linenum >= start_linenum &&
    while (linenum < end_linenum) {
      if (source_code_obj.hasOwnProperty(linenum)) {
        start_linenum_to_render = linenum;
        break;
      } else {
        linenum++;
      }
    }

    linenum = end_linenum;
    while (linenum > start_linenum) {
      if (source_code_obj.hasOwnProperty(linenum)) {
        end_linenum_to_render = linenum;
        break;
      } else {
        linenum--;
      }
    }
    return { start_linenum_to_render, end_linenum_to_render };
  }
  get_body_source_and_assm(
    fullname: any,
    source_code_obj: any,
    assembly: any,
    paused_addr: any,
    start_linenum: any,
    end_linenum: any,
    num_lines_in_file: any
  ) {
    let body = [];

    let bkpt_lines = Breakpoints.get_breakpoint_lines_for_file(
      this.state.fullname_to_render
    ),
      disabled_breakpoint_lines = Breakpoints.get_disabled_breakpoint_lines_for_file(
        this.state.fullname_to_render
      ),
      conditional_breakpoint_lines = Breakpoints.get_conditional_breakpoint_lines_for_file(
        this.state.fullname_to_render
      ),
      line_gdb_is_paused_on = this.state.paused_on_frame
        ? parseInt(this.state.paused_on_frame.line)
        : 0;

    const line_of_source_to_flash = this.state.line_of_source_to_flash;
    const {
      start_linenum_to_render,
      end_linenum_to_render
    } = this.get_line_nums_to_render(
      source_code_obj,
      start_linenum,
      line_of_source_to_flash,
      end_linenum
    );

    let line_num_being_rendered = start_linenum_to_render;
    while (line_num_being_rendered <= end_linenum_to_render) {
      let cur_line_of_code = source_code_obj[line_num_being_rendered];
      let has_bkpt = bkpt_lines.indexOf(line_num_being_rendered) !== -1,
        has_disabled_bkpt =
          disabled_breakpoint_lines.indexOf(line_num_being_rendered) !== -1,
        has_conditional_bkpt =
          conditional_breakpoint_lines.indexOf(line_num_being_rendered) !== -1,
        is_gdb_paused_on_this_line = this.is_gdb_paused_on_this_line(
          line_num_being_rendered,
          line_gdb_is_paused_on
        ),
        assembly_for_line = assembly[line_num_being_rendered];

      body.push(
        this._get_source_line(
          cur_line_of_code,
          line_of_source_to_flash === line_num_being_rendered,
          is_gdb_paused_on_this_line,
          line_num_being_rendered,
          has_bkpt,
          has_disabled_bkpt,
          has_conditional_bkpt,
          assembly_for_line,
          paused_addr
        )
      );
      line_num_being_rendered++;
    }

    SourceCode.view_more_top_node = null;
    SourceCode.view_more_bottom_node = null;

    // add "view more" buttons if necessary
    if (start_linenum_to_render > start_linenum) {
      body.unshift(
        this.get_view_more_tr(fullname, start_linenum_to_render - 1, "view_more_top_node")
      );
    } else if (start_linenum !== 1) {
      body.unshift(
        this.get_view_more_tr(fullname, start_linenum - 1, "view_more_top_node")
      );
    }

    if (end_linenum_to_render < end_linenum) {
      body.push(
        this.get_view_more_tr(
          fullname,
          end_linenum_to_render + 1,
          "view_more_bottom_node"
        )
      );
    } else if (end_linenum < num_lines_in_file) {
      body.push(
        this.get_view_more_tr(fullname, line_num_being_rendered, "view_more_bottom_node")
      );
    }

    if (end_linenum_to_render === num_lines_in_file) {
      body.push(this.get_end_of_file_tr(num_lines_in_file + 1));
    }
    return body;
  }

  get_body_assembly_only(assm_array: any, paused_addr: any) {
    let body = [],
      i = 0;
    for (let assm of assm_array) {
      body.push(this._get_assm_row(i, assm, paused_addr));
      i++;
    }
    return body;
  }

  get_body_empty() {
    return (
      <tr>
        <td>沒有原始碼或組合語言可顯示</td>
      </tr>
    );
  }

  static make_current_line_visible() {
    return SourceCode._make_jq_selector_visible($("#scroll_to_line"));
  }
  static is_source_line_visible(jq_selector: any) {
    if (jq_selector.length !== 1) {
      throw "Unexpected jquery selector";
    }

    let scroll_container = jq_selector.closest("div");
    let container_top = scroll_container.offset() ? scroll_container.offset().top : 0;
    let container_height = scroll_container.height() || 100;
    let container_bottom = container_top + container_height;

    let line_top = jq_selector.offset() ? jq_selector.offset().top : 0;
    let line_height = jq_selector.height() || 20;
    let line_bottom = line_top + line_height;

    let is_visible = line_top >= container_top && line_bottom <= container_bottom;

    return { is_visible, line_top, container_top, height_of_container: container_height, scroll_container };
  }

  /**
   * Scroll to a jQuery selection in the source code table
   * Used to jump around to various lines
   * returns true on success
   */
  static _make_jq_selector_visible(jq_selector: any) {
    if (jq_selector.length === 1) {
      // make sure something is selected before trying to scroll to it
      const {
        is_visible,
        line_top,
        container_top,
        height_of_container,
        scroll_container
      } = SourceCode.is_source_line_visible(jq_selector);

      if (!is_visible) {
        // line is out of view, scroll so it's in the middle of the table
        const time_to_scroll = 0;
        let scroll_adjustment = line_top - container_top - (height_of_container / 2);
        let new_scroll_top = scroll_container.scrollTop() + scroll_adjustment;

        scroll_container.animate({ scrollTop: new_scroll_top }, time_to_scroll);
      }
      return true;
    } else {
      return false;
    }
  }
}

export default SourceCode;
