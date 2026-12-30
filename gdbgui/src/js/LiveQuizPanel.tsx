import * as React from "react";
import { store } from "statorgfc";
import {
  closeLiveQuestion,
  connectTeacherQuizSocket,
  createLiveSession,
  downloadLiveSessionExport,
  endLiveSession,
  LiveQuizStats,
  triggerLiveQuestion,
  fetchQuestionResponses,
  StudentTableResponse,
  unsavedStats
} from "./liveQuizClient";
import { focusQuestion } from "./liveQuizEngine";
import { lessonQuizRuntime, LiveQuizSession, RuntimeState } from "./lessonQuizRuntime";
import { global_variable } from "./global_variable";
import { CapturedTable, tableFromContainer } from "./tableFromContainer";
import TableHeatmap from "./TableHeatmap";
import TableAnswerReview from "./TableAnswerReview";
import GdbApi from "./GdbApi";
import { currentStepIndex, engineQuery, engineSourceLine } from "./localEngine";

type Props = {
  lessonId: number;
  startError: () => string | null;
  prepareVersion: (version: number) => Promise<void>;
  onSessionEnded: () => Promise<void>;
  onClose: () => void;
};

const ink = "var(--ink, #1e1b2e)";
const muted = "var(--ink-soft, #5c5873)";
const amber = "var(--highlight, #f2be0f)";

const answerKeyHead: React.CSSProperties = {
  padding: "2px",
  color: "var(--accent, #4a3aa0)",
  background: "var(--accent-soft, #ece9f8)",
  font: "700 10px/1.2 ui-monospace, Menlo, Consolas, monospace",
  textAlign: "center",
  border: "1px solid var(--line, #e5e2ef)"
};
const answerKeyCell: React.CSSProperties = {
  padding: "3px 2px",
  border: "1px solid var(--line, #e5e2ef)",
  font: "700 11px/1.2 ui-monospace, Menlo, Consolas, monospace",
  textAlign: "center",
  color: "#237a3b"
};

export function closeQuizContainer(): boolean {
  (window as any).gdbgui_table_quiz_hides_container = true;
  const entry = ((window as any).gdbgui_collapser_registry || {}).container;
  if (!entry || !entry.isOpen || !entry.isOpen()) return false;
  entry.close();
  return true;
}

export function restoreQuizContainer(closedByQuiz: boolean) {
  (window as any).gdbgui_table_quiz_hides_container = false;
  if (!closedByQuiz) return;
  const entry = ((window as any).gdbgui_collapser_registry || {}).container;
  if (entry) entry.open();
}

import { randomTestDataFor } from "./randomTestData";

export function TestInputPreview({ onRandomize }: { onRandomize?: () => void }) {
  const [inputVal, setInputVal] = React.useState(
    () => localStorage.getItem("gdbgui_program_input") || store.get("program_input") || ""
  );
  const [justRandomized, setJustRandomized] = React.useState(false);
  const generator = randomTestDataFor(store.get("fullname_to_render"));

  const handleRandomize = React.useCallback(() => {
    if (!generator) return;
    const newVal = generator();
    setInputVal(newVal);
    store.set("program_input", newVal);
    localStorage.setItem("gdbgui_program_input", newVal);
    setJustRandomized(true);
    if (onRandomize) onRandomize();
  }, [generator, onRandomize]);

  // 如果這題需要測資但目前是空的，自動幫老師產生一組，避免 C++ 讀到垃圾值而 bad_alloc
  React.useEffect(() => {
    if (generator && (!inputVal || !inputVal.trim())) {
      handleRandomize();
    }
  }, [generator, inputVal, handleRandomize]);

  const lines = (inputVal || "").trim().split("\n");

  return (
    <div style={{ marginTop: "6px", marginBottom: "8px", padding: "8px 10px", background: "#f8fafc", border: "1px solid #cbd5e1", borderRadius: "4px" }}>
      <div style={{ display: "flex", justifyContent: "space-between", alignItems: "center", marginBottom: "4px" }}>
        <strong style={{ fontSize: "12px", color: "#334155" }}>📋 題目測資 (Standard Input)</strong>
        {generator && (
          <button
            type="button"
            className="btn btn-default btn-xs text-blue-600"
            style={{ fontSize: "11px", padding: "1px 6px", color: "var(--accent, #4a3aa0)" }}
            onClick={handleRandomize}
            title="換一組隨機測資"
          >
            🎲 隨機測資
          </button>
        )}
      </div>
      {justRandomized && (
        <div style={{ fontSize: "11px", color: "var(--accent, #4a3aa0)", marginBottom: "4px", background: "var(--accent-soft, #ece9f8)", padding: "3px 6px", borderRadius: "3px" }}>
          💡 已更新測資！請點擊上方 <strong>Run (↻)</strong> 重跑程式，停在題目行時點擊「確認出題」即可。
        </div>
      )}
      {lines.length === 0 || !lines[0] ? (
        <div style={{ color: "var(--ink-faint, #6c6885)", fontSize: "12px" }}>(無設定測資)</div>
      ) : (
        <pre style={{ margin: 0, padding: "4px 8px", background: "#fff", border: "1px solid #e2e8f0", fontSize: "12px", fontFamily: "monospace", color: "#0f172a", borderRadius: "3px", overflow: "auto", maxHeight: "180px" }}>
          {lines.join("\n")}
        </pre>
      )}
    </div>
  );
}

export function TableTriggerConfirm({
  pending,
  busy,
  isRerunning,
  onConfirm
}: {
  pending: NonNullable<RuntimeState["pendingTable"]>;
  busy: boolean;
  isRerunning?: boolean;
  // captured 是 null 代表測資不新鮮、要靠重跑後在題目行自動擷取，不是這裡
  // 手上這份（已經要丟掉的）舊資料。
  onConfirm: (captured: CapturedTable | null, varHint: string) => void;
}) {
  const [, forceUpdate] = React.useReducer(x => x + 1, 0);
  React.useEffect(() => {
    const timer = setInterval(forceUpdate, 100);
    return () => clearInterval(timer);
  }, []);

  const containers = ((global_variable as any).__latest_containers as Map<string, any> | undefined) || new Map();
  const names = Array.from(containers.keys());
  const preferred = containers.has(pending.tableSpec.var_hint)
    ? pending.tableSpec.var_hint
    : (names[0] || pending.tableSpec.var_hint);
  const [selected, setSelected] = React.useState(preferred);

  React.useEffect(() => {
    if (preferred && (!selected || !containers.has(selected))) {
      setSelected(preferred);
    }
  }, [preferred, containers]);

  const activeKey = selected && containers.has(selected) ? selected : preferred;
  const selectedCaptured = containers.get(activeKey);
  // 一定要經過 tableFromContainer：它是唯一會把容器原始 payload 正規化成伺服器
  // 期待的 {rows, cols, row_labels, col_labels, values} 的地方（見 live_quiz.py 的
  // 嚴格 key-set 檢查）。直接把容器 payload 拼一拼送出去，缺 row_labels/col_labels
  // 又多了 name/type/isContainer 這些欄位，伺服器一定拒收——按下確認出題就會出錯。
  const capture = activeKey
    ? tableFromContainer(selectedCaptured, pending.tableSpec.max_cells)
    : null;
  const captureError = capture && capture.ok === false ? capture.reason : "";

  // 換了隨機測資、但還沒真的按 Run 重跑：__latest_containers 裡的還是上一次
  // 執行留下的舊資料，跟畫面上「題目測資」框顯示的新輸入對不上。曾經讓
  // 「確認出題」直接把舊資料拿去出題——老師看畫面上明明是新測資，出的題
  // 卻悄悄用了舊的。與其擋住按鈕要老師自己記得先手動按 Run，不如按鈕本身
  // 就觸發重跑：這條「重跑＋在題目行自動擷取」的路徑（reRunningForTriggerRef
  // 那個 useEffect）本來就存在、也在「重試」用過，只是沒有接到這裡。
  const currentProgramInput = store.get("program_input") || "";
  const lastRunProgramInput = (global_variable as any).__last_run_program_input ?? currentProgramInput;
  const inputStale = currentProgramInput !== lastRunProgramInput;

  // 測資不新鮮時，畫面上那張表格反正要被丟掉重擷取，不需要它驗證通過才能按——
  // 按下去是去重跑，不是直接拿它出題。
  const disabled = busy || Boolean(isRerunning) ||
    (!inputStale && (names.length === 0 || !capture || capture.ok !== true));

  // 跟 QR 全螢幕彈窗同一套視覺語言：這一步（確認測資、出題）跟「讓學生掃碼」
  // 一樣重要，理當佔滿整個畫面讓老師專心處理，不該埋在側欄一張小卡片裡，
  // 旁邊還有程式碼、資料結構視覺化在搶注意力。
  return (
    <div
      role="dialog"
      aria-label="確認出題"
      data-testid="table-trigger-confirm-overlay"
      style={{
        position: "fixed", inset: 0, zIndex: 1060, background: "rgba(15, 23, 42, .62)",
        display: "flex", alignItems: "center", justifyContent: "center", padding: "20px"
      }}
    >
      <div
        style={{
          background: "#fff", borderRadius: "12px", boxShadow: "0 16px 48px rgba(0,0,0,.28)",
          width: "min(720px, 96vw)", maxHeight: "92vh", overflowY: "auto",
          padding: "26px 30px"
        }}
      >
        <div style={{ color: "var(--accent, #4a3aa0)", fontWeight: 700, fontSize: "20px", marginBottom: "16px" }}>
          🎯 即將觸發題目（請確認測資）
        </div>

        {names.length === 0 ? (
          <div style={{ color: "#a61b1b", fontSize: "14px", marginBottom: "10px" }}>
            程式需先停在容器有值的位置
          </div>
        ) : (
          <div style={{ marginBottom: "14px" }}>
            <select
              className="form-control"
              style={{ fontSize: "14px", height: "36px" }}
              value={activeKey}
              onChange={e => setSelected(e.target.value)}
            >
              {names.map(name => (
                <option key={name} value={name}>{name}</option>
              ))}
            </select>
          </div>
        )}

        {/* 測資不新鮮時這張表格反正要被丟掉重擷取，畫出來只會誤導老師以為
            這是新測資的結果——不畫，等重跑完再畫新的。
            資料新鮮時：一定要畫 capture.table.values（經過 tableFromContainer
            驗證過的），不能直接畫 selectedCaptured.values 這個容器原始
            payload：容器輪詢是逐列更新的，擷取到的那一瞬間可能有的列還是
            舊欄數、有的列已經是新欄數，直接畫原始資料會出現鋸齒狀、格數
            對不齊的表格（這正是「超出格子」的根因）。tableFromContainer
            已經檢查過每列欄數一致，不一致就會回 ok:false，交給下面的
            captureError 訊息處理，不會把半新半舊的資料端出來給老師看。 */}
        {!inputStale && capture && capture.ok === true && (
          <div style={{ overflowX: "auto", marginBottom: "14px" }}>
            <table style={{ borderCollapse: "collapse", fontSize: "15px" }}>
              <tbody>
                {capture.table.values.map((row, r) => (
                  <tr key={r}>
                    {row.map((cell, c) => (
                      <td key={c} style={{ border: "1px solid #cbd5e1", padding: "6px 12px", textAlign: "center" }}>{cell}</td>
                    ))}
                  </tr>
                ))}
              </tbody>
            </table>
          </div>
        )}

        {!inputStale && captureError ? (
          <div style={{ color: "#a61b1b", fontSize: "13px", marginBottom: "10px" }}>
            {captureError}
          </div>
        ) : null}

        {/* 測資區塊 (主要顯示與調整區) */}
        <TestInputPreview />

        {inputStale ? (
          <div style={{ fontSize: "13px", color: "var(--accent, #4a3aa0)", margin: "10px 0 14px", background: "var(--accent-soft, #ece9f8)", padding: "8px 10px", borderRadius: "4px" }}>
            💡 測資已更新。按下面的按鈕會自動帶入新測資重新執行程式，停在題目行後直接擷取新的
            DP 表格出題——不用自己手動按 Run。
          </div>
        ) : (
          <div style={{ fontSize: "13px", color: "#475569", margin: "10px 0 14px", background: "var(--accent-soft, #ece9f8)", padding: "8px 10px", borderRadius: "4px" }}>
            💡 上面的表格是<strong>目前這次執行</strong>算出來的結果。按下面的<strong>「確認出題」</strong>就會用它出題。
          </div>
        )}

        <button
          type="button"
          className="btn btn-primary"
          style={{ width: "100%", fontWeight: 600, fontSize: "16px", padding: "10px" }}
          disabled={disabled}
          onClick={() => {
            if (!inputStale && (!capture || capture.ok !== true)) return;
            onConfirm(
              !inputStale && capture && capture.ok === true ? capture.table : null,
              activeKey || pending.tableSpec.var_hint
            );
          }}
        >
          {isRerunning
            ? "🔄 正在重跑程式並擷取 DP 表格..."
            : inputStale
            ? "🔄 帶入新測資重新執行並出題"
            : "確認出題"}
        </button>
      </div>
    </div>
  );
}

/** 統計還沒保存到伺服器時的說明：結束畫面與被阻擋的「重新執行」都用這段。 */
const UNSAVED_NOTICE =
  "匿名題目統計還沒有保存到伺服器，這堂的資料只在這個分頁裡。請先按「匯出作答」存到本機；匯出後才能開新堂。";
const EXPORTED_NOTICE = "統計已匯出到本機。現在可以按「重新執行」開新堂。";
/** restartSession 的結果：shown＝新堂已開、QR 已跳出；skipped＝沒有開新堂，程式照常執行；blocked＝統計未保存，程式不執行。 */
type RestartOutcome = "shown" | "skipped" | "blocked";

/** 老師端「目前這題」：進行中的題（active_question，與引擎的 open 題相同）優先，否則與統計同一條規則（見 focusQuestion）。 */
function latestQuestion(session: LiveQuizSession | null): any {
  if (!session) return null;
  if (session.active_question) return session.active_question;
  return focusQuestion(session.questions) || null;
}

export default function LiveQuizPanel({
  lessonId,
  startError,
  prepareVersion,
  onSessionEnded,
  onClose
}: Props) {
  const [session, setSession] = React.useState<LiveQuizSession | null>(null);
  // restartSession 由 window 橋接呼叫，不重新綁定，所以不能靠閉包讀 session——
  // 那會永遠讀到掛載當下的值。用 ref 拿「現在」的 session。
  const sessionRef = React.useRef<LiveQuizSession | null>(null);
  sessionRef.current = session;
  /** QR 放大層。開新課堂時自動打開，讓學生馬上重掃。 */
  const [showQr, setShowQr] = React.useState(false);
  /** 面板本體（連線狀態、題目內容那一大塊，不含全螢幕 QR）收合狀態。
   *  預設收合——這塊東西展開時可以很長（熱區圖、個別作答清單），沒事不用
   *  一直佔著側欄版面，跟資料結構視覺化搶學生的注意力。 */
  const [panelCollapsed, setPanelCollapsed] = React.useState(true);
  /** 出題當下捕獲的「題目資料」容器（正解以外的那些）。
   *
   * 圖論題需要老師的投影畫面上留著鄰接矩陣，學生才有依據作答；把它塞進手機題幹會
   * 吃掉半個螢幕。容器面板在出題時整個關掉——那是既有且有多條競態測試守著的行為，
   * 不動它，改成在這裡自己畫。
   *
   * 捕獲而不是即時讀 __latest_containers：出題後程式仍可能前進，讀即時值會讓畫面上的
   * 題目資料跟學生手上那題對不起來。
   */
  const [questionData, setQuestionData] = React.useState<Array<[string, string[][]]>>([]);
  /** 收卷後的個別作答（僅填表題）。伺服器只在 closed 之後才給。 */
  const [reviews, setReviews] = React.useState<StudentTableResponse[] | null>(null);
  const [openReview, setOpenReview] = React.useState<string | null>(null);
  const [stats, setStats] = React.useState<LiveQuizStats | null>(null);
  const [runtimeState, setRuntimeState] = React.useState<RuntimeState>(
    lessonQuizRuntime.state()
  );
  const [busy, setBusy] = React.useState(false);
  const [connected, setConnected] = React.useState(false);
  const [error, setError] = React.useState<string | null>(null);
  /** 課堂不是老師按結束、而是伺服器那邊已經結束時的說明（顯示在已結束畫面）。 */
  const [endedNotice, setEndedNotice] = React.useState<string | null>(null);
  const [endedNote, setEndedNote] = React.useState<string | null>(null);
  const disconnectRef = React.useRef<(() => void) | null>(null);
  const endedRef = React.useRef(false);
  /** 正在把舊課堂換成新的：收課的收尾（載回最新教案）此時是有害的。 */
  const restartingRef = React.useRef(false);
  const restorationRef = React.useRef<Promise<void> | null>(null);
  const containerClosedRef = React.useRef(false);
  const mountedRef = React.useRef(true);
  const triggerGenerationRef = React.useRef(0);
  const reRunningForTriggerRef = React.useRef<{ questionId: string; varHint: string } | null>(null);
  const [isRerunningForTrigger, setIsRerunningForTrigger] = React.useState(false);
  /** 每題開題時播放器停在第幾步（引擎的步序）。收卷後「跳到寫入那格的步驟」以它為上界。 */
  const triggerStepRef = React.useRef<Record<string, number>>({});
  /** 老師點了熱區圖某格後待確認的跳步；error 代表引擎找不到。 */
  const [jump, setJump] = React.useState<
    { varName: string; row: number; col: number; step?: number; line?: number; text?: string; error?: string } | null
  >(null);

  const restoreHiddenContainer = () => {
    restoreQuizContainer(containerClosedRef.current);
    containerClosedRef.current = false;
  };

  // 當按下「確認出題」觸發 GDB 自動重跑後，停在題目行時自動擷取最新 DP 表格並出題
  React.useEffect(() => {
    const req = reRunningForTriggerRef.current;
    if (!req || !runtimeState.pendingTable || runtimeState.pendingTable.questionId !== req.questionId) {
      return;
    }
    let cancelled = false;
    const attemptCapture = () => {
      if (cancelled) return false;
      const containers = ((global_variable as any).__latest_containers as Map<string, any> | undefined) || new Map();
      const targetVar = req.varHint || runtimeState.pendingTable!.tableSpec.var_hint;
      const container = containers.get(targetVar);
      const capture = container ? tableFromContainer(container, runtimeState.pendingTable!.tableSpec.max_cells) : null;
      if (capture && capture.ok === true) {
        reRunningForTriggerRef.current = null;
        setIsRerunningForTrigger(false);
        const stepAtTrigger = currentStepIndex();
        if (stepAtTrigger !== null) triggerStepRef.current[req.questionId] = stepAtTrigger;
        setQuestionData(
          Array.from(containers.entries())
            .filter(([name, data]) =>
              name !== targetVar &&
              Array.isArray(data?.values) &&
              Array.isArray(data.values[0])
            )
            .map(([name, data]) => [
              name,
              (data.values as any[][]).map(row => row.map((cell: any) => String(cell)))
            ] as [string, string[][]])
        );
        containerClosedRef.current = closeQuizContainer();
        if (!lessonQuizRuntime.confirmTable(capture.table, targetVar)) {
          restoreHiddenContainer();
        }
        return true;
      }
      return false;
    };

    if (!attemptCapture()) {
      const timer = setInterval(() => {
        if (attemptCapture()) clearInterval(timer);
      }, 200);
      const timeout = setTimeout(() => {
        clearInterval(timer);
        if (reRunningForTriggerRef.current) {
          reRunningForTriggerRef.current = null;
          setIsRerunningForTrigger(false);
        }
      }, 4000);
      return () => {
        cancelled = true;
        clearInterval(timer);
        clearTimeout(timeout);
      };
    }
  }, [runtimeState.pendingTable]);

  const restoreLatest = (): Promise<void> => {
    // 換課途中不要載回最新版本：那會換掉編輯器裡的原始碼，而程式正在跑——換掉原始碼
    // 等於換掉 binary，下一步就會得到 "The program is not being run."。
    // 新課堂緊接著會用 prepareVersion 鎖定同一個版本，這裡什麼都不必做。
    if (restartingRef.current) return Promise.resolve();
    setBusy(true);
    setError(null);
    return onSessionEnded()
      .catch(reason => {
        setError(reason.message || "無法載回最新教案版本，請重試。");
      })
      .then(() => setBusy(false));
  };

  const startRestore = (): Promise<void> => {
    const restoration = Promise.resolve().then(restoreLatest);
    restorationRef.current = restoration;
    return restoration;
  };

  const finishEnded = (ended: LiveQuizSession, options?: { restore?: boolean }): Promise<void> => {
    // 換課時舊課堂的 ended 事件會晚一步從 socket 回來。照常收尾就會 deactivate 掉
    // 剛為**新**課堂啟用的 runtime——播放到綁定行時不再開題，而畫面上一切看起來正常。
    // 用「這個 ended 屬於哪一堂」判斷而不是靠旗標：事件早到或晚到都判得對。
    const current = sessionRef.current;
    if (current && ended.id !== current.id) return Promise.resolve();
    if (restorationRef.current) return restorationRef.current;
    endedRef.current = true;
    triggerGenerationRef.current += 1;
    lessonQuizRuntime.deactivate();
    restoreHiddenContainer();
    if (disconnectRef.current) disconnectRef.current();
    disconnectRef.current = null;
    setConnected(false);
    setSession(ended);
    setStats(null);
    // 統計未保存的阻擋不還原教案：老師正要執行的程式不能在這時被換掉。
    if (options && options.restore === false) return Promise.resolve();
    return startRestore();
  };

  const connect = (initial: LiveQuizSession): Promise<void> => {
    if (initial.state === "ended") return finishEnded(initial);
    // 課堂剛由 createLiveSession 建立、引擎也剛用它初始化，不必再向伺服器核對一次。
    return prepareVersion(initial.lesson_version)
      .then(() => initial)
      .then(current => {
        endedRef.current = false;
        setEndedNotice(null);
        restorationRef.current = null;
        // 同步更新 ref，不等下一次 render：舊課堂的 ended 事件可能在這之間就到，
        // 而 finishEnded 要靠 ref 判斷「這個 ended 屬於哪一堂」。
        sessionRef.current = current;
        setSession(current);
        setError(null);
        lessonQuizRuntime.activate(current, {
          trigger: (sessionId, questionId, sourceFile, line, capture) => {
            const requestGeneration = triggerGenerationRef.current;
            const currentTestInput = localStorage.getItem("gdbgui_program_input") || store.get("program_input") || "";
            return triggerLiveQuestion(sessionId, questionId, sourceFile, line, capture, currentTestInput).then(
              updated => updated,
              reason => {
                if (!capture || !mountedRef.current || endedRef.current) throw reason;
                if (triggerGenerationRef.current !== requestGeneration) {
                  const reconciled = lessonQuizRuntime.state().session;
                  if (reconciled) return reconciled;
                  throw reason;
                }
                if (reason.status === 400) {
                  restoreHiddenContainer();
                  throw reason;
                }
                // 引擎在本機同步計分，runtime 手上的 session 就是最新的（每次狀態改變
                // client 都會推 onState 進來），不需要再向伺服器核對。
                const latest = lessonQuizRuntime.state().session;
                if (!latest) throw reason;
                setSession(latest);
                lessonQuizRuntime.syncSession(latest);
                const question = latest.questions.find(value => value.id === questionId);
                const tableOpen = latest.questions.some(
                  value => value.kind === "table" && value.state === "open"
                );
                if (question && question.state === "ready" && !tableOpen) {
                  throw reason;
                }
                return latest;
              }
            );
          },
          setGate: value => store.set("quiz_playback_gate", value),
          // 把指令寫回 autoplay_pending_command 是不夠的：那個槽只有「使用者按恢復」
          // 那條路徑會消費，沒有任何東西在輪詢它，所以收卷後畫面就是不動。
          // 走 gdbgui_execute_autoplay_command 才是真的讓它跑起來，而且沿用它既有的
          // 全部守衛：閘門是否已開、autoplay 是否仍啟用、目前是否暫停（暫停時它會
          // 自己把指令放回槽裡等恢復）、以及動畫 barrier。
          resumeAutoplay: command => (window as any).gdbgui_execute_autoplay_command?.(command),
          onChange: next => {
            setRuntimeState(next);
            if (next.session) setSession(next.session);
          }
        });
        if (disconnectRef.current) disconnectRef.current();
        disconnectRef.current = connectTeacherQuizSocket(current.id, {
          onState: next => {
            if (next.state === "ended") {
              finishEnded(next);
              return;
            }
            const runtime = lessonQuizRuntime.state();
            const protectedQuestionId = runtime.inFlightQuestionId ||
              (runtime.pendingTable && runtime.error ? runtime.pendingTable.questionId : null);
            const requestStillReady = protectedQuestionId !== null && next.questions.some(
              question => question.id === protectedQuestionId && question.state === "ready"
            );
            if (!requestStillReady) triggerGenerationRef.current += 1;
            setSession(next);
            lessonQuizRuntime.syncSession(next);
            if (
              !requestStillReady &&
              !next.active_question &&
              !next.questions.some(question => question.state === "open")
            ) {
              restoreHiddenContainer();
            }
          },
          onStats: setStats,
          onRefused: () =>
            finishServerEnded("課堂已由伺服器結束（連線中斷超過 30 秒），或伺服器拒絕了老師連線。"),
          onIdleEnd: () => endClass("課堂超過 1 小時沒有動靜，已自動結束。"),
          onConnection: value => {
            // 斷線只是暫時的（Socket.IO 會自動重連，中繼保留 30 秒寬限期），
            // 不再向伺服器查場次是否已結束：課堂狀態以這個分頁為準。
            setConnected(value);
          }
        });
      });
  };

  React.useEffect(() => {
    // 不還原先前的課堂（D4）：課堂只活在這個分頁的記憶體裡，重新整理 = 結束。
    mountedRef.current = true;
    return () => {
      mountedRef.current = false;
      triggerGenerationRef.current += 1;
      if (disconnectRef.current) disconnectRef.current();
      lessonQuizRuntime.deactivate();
      restoreHiddenContainer();
    };
  }, [lessonId]);

  // 課堂進行中，離開或重新整理 = 結束課堂（狀態只在這個分頁的記憶體裡）。
  // 註冊瀏覽器原生的離開確認，避免誤按；課堂結束或面板卸載就移除。
  const classRunning = !!session && session.state !== "ended";
  React.useEffect(() => {
    if (!classRunning) return;
    const warn = (event: BeforeUnloadEvent) => {
      event.preventDefault();
      event.returnValue = "";
    };
    window.addEventListener("beforeunload", warn);
    return () => window.removeEventListener("beforeunload", warn);
  }, [classRunning]);

  // 「重新執行」＝開一堂新的課堂。這是刻意選的行為：每按一次就換一個 session。
  //
  // 代價是已加入的學生會被踢出（他們的裝置憑證綁在舊 session 上），必須重掃 QR，
  // 所以開好之後直接把 QR 放大層彈出來——否則全班要去側欄裡找那個小 QR。
  //
  // 教案不符開課資格時靜靜地什麼都不做：重新執行是除錯的基本動作，不該因為
  // 「這份教案沒有題目」就跳錯誤打斷它。
  // 回傳值表示「這次有沒有真的跳出 QR」——gateRun 要知道這件事，才能決定
  // 遞延的 runNow 該死等 handleCloseQr，還是在這裡就直接兜底送出。
  /** 統計還沒保存：這一堂切到已結束畫面（有匯出鈕與原因），面板展開好讓老師看得到。 */
  const blockForUnsaved = (): RestartOutcome => {
    const current = sessionRef.current;
    setError(null);
    setPanelCollapsed(false);
    setEndedNotice(UNSAVED_NOTICE);
    if (current && !endedRef.current) {
      finishEnded({ ...current, state: "ended", active_question: null }, { restore: false });
    }
    return "blocked";
  };

  /** 結束畫面的匯出：存到本機之後，統計未保存的阻擋就解除。 */
  const exportThisSession = () => {
    const waiting = unsavedStats() !== null;
    downloadLiveSessionExport();
    if (waiting && unsavedStats() === null) setEndedNotice(EXPORTED_NOTICE);
  };

  const restartSession = React.useCallback((): Promise<RestartOutcome> => {
    if (startError()) return Promise.resolve("skipped");
    // 上一堂的統計還沒保存：不開新堂，也不讓程式執行（新堂會沖掉那份統計）。
    if (unsavedStats()) return Promise.resolve(blockForUnsaved());
    restartingRef.current = true;
    setBusy(true);
    setError(null);
    const previous = sessionRef.current;
    // 已在面板結束的那一堂不再送出結束：伺服器那邊已經是 ended。
    const ending = previous && !endedRef.current
      ? Promise.resolve(endLiveSession(previous.id)).then(() => undefined, () => undefined)
      : Promise.resolve();
    return ending
      .then((): RestartOutcome | Promise<RestartOutcome> => {
        // 這一堂結束時統計沒有保存（上傳被拒或兩次都失敗）：停在這裡，等老師匯出。
        if (unsavedStats()) return blockForUnsaved();
        return createLiveSession(lessonId) // 不沿用舊 session，這裡要的就是一堂新的
          .then(connect)
          .then((): RestartOutcome => {
            if ((window as any).gdbgui_rerunning_for_quiz) {
              return "skipped";
            }
            setShowQr(true);
            // 暫停播放，把「學生掃碼」的空檔交給老師控制。不暫停的話播放會直接往前跑，
            // 到達綁定行時題目就開了——而學生此刻連 QR 都還沒掃到。
            // 沿用既有的 autoplay_paused：老師掃完按原本的播放鍵繼續，不必新學一個操作。
            store.set("autoplay_paused", true);
            return "shown";
          });
      })
      .catch((reason): RestartOutcome => {
        setError(reason.message || "無法開始課堂。");
        return "skipped";
      })
      .then(outcome => {
        restartingRef.current = false;
        setBusy(false);
        return outcome;
      });
  }, [lessonId]);


  React.useEffect(() => {
    (window as any).gdbgui_live_quiz_restart = restartSession;
    return () => {
      (window as any).gdbgui_live_quiz_restart = undefined;
    };
  }, [restartSession]);

  // 真正送出 -exec-run（連同 GdbVariable 佇列重置、UML 狀態清空等一整包
  // Actions.inferior_program_starting 的副作用）被 GdbApi.click_run_button
  // 卡住，改成呼叫這裡：程式在勾了即時課堂時不能「按 Run 就立刻正式開始
  // 跑、TTS 立刻念」，要等老師把全螢幕 QR 關掉才算數。
  //
  // pendingRunRef 記著那包被卡住的動作；沒跳出 QR（開課失敗、被判定為
  // 不用跳 QR 的悄悄重跑等）就沒有人會去關閉不存在的 QR，runNow 在這裡
  // 直接兜底送出，不能讓「按 Run」看起來完全沒反應。
  const pendingRunRef = React.useRef<(() => void) | null>(null);

  const gateRun = React.useCallback((runNow: () => void) => {
    // 「確認出題」發現測資不新鮮而自動重跑：這是同一堂課的同一題，不是老師要開新課堂。
    // 換 session 會把學生踢掉（他們看到「課堂已結束」），所以直接重跑、不開新課堂。
    if ((window as any).gdbgui_rerunning_for_quiz === true) {
      runNow();
      return;
    }
    pendingRunRef.current = runNow;
    restartSession().then(outcome => {
      if (outcome === "blocked") {
        // 上一堂的統計還沒匯出：這次不執行程式，等老師匯出後再按一次。
        if (pendingRunRef.current === runNow) pendingRunRef.current = null;
        return;
      }
      if (outcome !== "shown" && pendingRunRef.current === runNow) {
        pendingRunRef.current = null;
        runNow();
      }
    });
  }, [restartSession]);


  React.useEffect(() => {
    (window as any).gdbgui_live_quiz_gate_run = gateRun;
    return () => {
      (window as any).gdbgui_live_quiz_gate_run = undefined;
    };
  }, [gateRun]);

  // 註冊進跟 RightSidebar 那些 Collapser 共用的同一個登記簿，讓教案的
  // //@ @layout open:live_quiz / close:live_quiz 也能開關這個面板——
  // 跟 open:container、open:callgraph 是同一套機制，applyLayout 那邊
  // 不用另外認得這個面板，寫法完全一樣。
  React.useEffect(() => {
    const registry = (window as any).gdbgui_collapser_registry || {};
    (window as any).gdbgui_collapser_registry = registry;
    registry["live_quiz"] = {
      open: () => setPanelCollapsed(false),
      close: () => setPanelCollapsed(true),
      isOpen: () => !panelCollapsed,
    };
    return () => {
      delete (window as any).gdbgui_collapser_registry?.["live_quiz"];
    };
  }, [panelCollapsed]);

  const handleCloseQr = React.useCallback(() => {
    setShowQr(false);
    store.set("autoplay_paused", false);
    const pendingRun = pendingRunRef.current;
    if (pendingRun) {
      // 這次的 QR 是 gateRun 卡住的：程式現在才真的要開始跑，還沒有
      // 「上一步」可以續，不需要也不能補一個 autoplay 續播指令——
      // 第一次停下來會自然播 TTS，播放鏈接得下去（autoplay_paused
      // 剛剛已經解除）。
      pendingRunRef.current = null;
      pendingRun();
      return;
    }
    const pendingCmd = store.get("autoplay_pending_command") || "next";
    if (typeof (window as any).gdbgui_execute_autoplay_command === "function") {
      (window as any).gdbgui_execute_autoplay_command(pendingCmd);
    }
  }, []);

  // 收卷後抓個別作答。條件必須跟伺服器的三道守衛一致（table + closed + 擁有者），
  // 否則會在每次狀態更新時打出一連串必然 409 的請求。
  React.useEffect(() => {
    const current = session;
    const target = latestQuestion(current);
    if (!current || !target || target.kind !== "table" || target.state !== "closed") {
      setReviews(null);
      setOpenReview(null);
      return;
    }
    let cancelled = false;
    fetchQuestionResponses(current.id, target.id)
      .then(payload => { if (!cancelled) setReviews(payload.responses); })
      .catch(() => { if (!cancelled) setReviews([]); });
    return () => { cancelled = true; };
  }, [session]);

  const closeQuestion = () => {
    const question = session && session.active_question;
    if (!session || !question) return;
    setBusy(true);
    closeLiveQuestion(session.id, question.id)
      .then(updated => {
        setSession(updated);
        setStats(null);
        lessonQuizRuntime.questionClosed(updated);
        restoreHiddenContainer();
      })
      .catch(reason => setError(reason.message || "無法關閉題目。"))
      .then(() => setBusy(false));
  };

  // 伺服器已經把這堂結束了（老師斷線超過 30 秒的寬限期，或登入失效）：引擎的資料還在，
  // 所以只在面板上收尾（釋放 runtime 與離開確認），匯出仍可用。
  const finishServerEnded = (reason: string) => {
    const current = sessionRef.current;
    if (!current || endedRef.current) return;
    setEndedNotice(unsavedStats() ? `${reason}${UNSAVED_NOTICE}` : reason);
    finishEnded({ ...current, state: "ended", active_question: null });
  };

  // 用 ref 取目前的課堂：閒置收場是從 socket 回呼進來的，那時閉包裡的 session 是舊的。
  const endClass = (notice?: string) => {
    const current = sessionRef.current;
    if (!current || endedRef.current) return;
    setBusy(true);
    endLiveSession(current.id)
      .then(ended => {
        if (notice) setEndedNotice(notice);
        if (ended.aggregatesSaved === false) {
          setEndedNotice("匿名題目統計沒有保存（伺服器拒絕了上傳）。請按「匯出作答」把這堂的資料存到本機；匯出後才能開新堂。");
        } else if (ended.hint_saved === false) {
          setEndedNote("變數提示未保存。");
        }
        return finishEnded(ended);
      })
      .catch(reason => {
        // /end 兩次都 404 = 伺服器說這堂已經不在了
        if (reason && reason.status === 404) {
          finishServerEnded("課堂已由伺服器結束（連線中斷超過 30 秒）。");
          return;
        }
        setError(reason.message || "無法結束課堂。");
      })
      .then(() => setBusy(false));
  };
  const end = () => endClass();

  // 還沒有 session：不再顯示「開始即時課堂」啟動卡片——按「重新執行」就會
  // 自動開課並跳出全螢幕 QR（見 restartSession），這張卡片本來就多餘。
  // 只有自動開課失敗時才需要露出錯誤，讓老師知道發生了什麼事。
  if (!session) {
    const pending = unsavedStats();
    if (!error && !pending) return null;
    return (
      <section style={{ padding: "14px 18px", borderBottom: "1px solid var(--line, #e5e2ef)", background: "var(--paper, #f4f3f9)" }}>
        {pending && <span style={{ color: muted }}>{endedNotice || UNSAVED_NOTICE}</span>}
        {pending && (
          <button type="button" className="btn btn-default btn-sm" data-testid="live-quiz-export" onClick={exportThisSession} style={{ marginLeft: "10px" }}>
            匯出作答
          </button>
        )}
        {error && <div role="alert" style={{ color: "#a61b1b" }}>{error}</div>}
      </section>
    );
  }

  if (session.state === "ended") {
    return (
      <section style={{ padding: "14px 18px", borderBottom: "1px solid var(--line, #e5e2ef)", background: "var(--paper, #f4f3f9)" }}>
        <strong style={{ color: ink }}>本次課堂已結束</strong>
        <span style={{ color: muted, marginLeft: "10px" }}>
          {endedNotice || `匿名題目統計已保留，學生資料已清除。${endedNote ? endedNote : ""}`}
        </span>
        <span style={{ float: "right", display: "flex", gap: "8px" }}>
          {endedNotice && (
            <button
              type="button"
              className="btn btn-default btn-sm"
              data-testid="live-quiz-export"
              onClick={exportThisSession}
              title="這堂的作答還在這個分頁裡，關閉前可以下載。"
            >
              匯出作答
            </button>
          )}
          {error && <span role="alert" style={{ color: "#a61b1b" }}>{error}</span>}
          {error && <button type="button" className="btn btn-default btn-sm" disabled={busy} onClick={startRestore}>重試載入</button>}
          <button type="button" className="btn btn-default btn-sm" disabled={busy || !!error} onClick={onClose}>關閉</button>
        </span>
      </section>
    );
  }

  const question = latestQuestion(session);
  const counts = (stats && stats.option_counts) || (question && question.option_counts) || {};
  const answerCount = (stats && stats.answer_count) || (question && question.answer_count) || 0;
  const correctCount = (stats && stats.correct_count) || (question && question.correct_count) || 0;
  const cellStats = (stats && stats.cell_stats) || (question && question.cell_stats) || [];

  // 收卷後點熱區圖答錯的格子：問引擎哪一步最後寫了這格，確認後才真的跳過去（只動老師端播放器，不送學生）。
  const askJump = (varName: string, questionId: string, row: number, col: number) => {
    const before = triggerStepRef.current[questionId];
    const r = engineQuery(`-vg-cell-last-write ${varName} ${row} ${col}${before === undefined ? "" : " " + before}`);
    const cell = `${varName}[${row}][${col}]`;
    if (!r || !r.ok) {
      setJump({ varName, row, col, error: `找不到 ${cell} 是哪一步寫入的${r ? `（${r.payload.msg}）` : ""}。` });
      return;
    }
    const line = Number(r.payload.line);
    setJump({ varName, row, col, step: Number(r.payload.step), line, text: engineSourceLine(line).replace(/\s*\/\/.*$/, "") });
  };

  // 題目進行中／閒置兩種畫面各自獨立（題目進行中是全螢幕彈窗，蓋住側欄，
  // 閒置時退回側欄的精簡版），但這兩顆按鈕兩邊都要能按到——閒置時要能
  // 結束課堂／匯出資料，題目進行中也要能結束作答。抽成共用的 JSX，
  // 避免同一段按鈕在兩個地方各寫一次、改一次忘記改另一次。
  const actionButtons = (
    <div style={{ display: "flex", justifyContent: "flex-end", gap: "8px", marginTop: "14px" }}>
      {/* 結束課堂會刪光逐筆作答，所以匯出擺在它旁邊——要按錯之前先看到。 */}
      <button
        type="button"
        className="btn btn-default btn-sm"
        data-testid="live-quiz-export"
        onClick={downloadLiveSessionExport}
        title="下載逐筆作答。結束課堂後這些資料就會被清除。"
      >
        匯出作答
      </button>
      <button type="button" className="btn btn-default btn-sm" disabled={busy} onClick={end}>結束課堂</button>
      <button
        type="button"
        className="btn btn-primary btn-sm"
        disabled={busy || !session.active_question}
        onClick={closeQuestion}
      >
        結束作答並繼續
      </button>
    </div>
  );

  const errorBanner = (runtimeState.error || error) && (
    <div role="alert" style={{ color: "#a61b1b", marginTop: "8px" }}>
      {runtimeState.error || error}
      {runtimeState.error && (
        <button
          type="button"
          className="btn btn-default btn-xs"
          style={{ marginLeft: "8px" }}
          onClick={() => {
            if (runtimeState.pendingTable) {
              containerClosedRef.current = closeQuizContainer() || containerClosedRef.current;
              if (!lessonQuizRuntime.retryTrigger()) restoreHiddenContainer();
            } else lessonQuizRuntime.retryTrigger();
          }}
        >
          重試
        </button>
      )}
    </div>
  );

  return (
    <section
      aria-label="即時課堂控制"
      style={{ padding: "12px 14px", background: "var(--paper, #f4f3f9)", color: ink }}
    >
      {showQr && (
        <div
          role="dialog"
          aria-label="放大的加入 QR Code"
          data-testid="live-quiz-qr-overlay"
          onClick={handleCloseQr}
          style={{
            position: "fixed", inset: 0, zIndex: 1050, background: "rgba(0,0,0,.55)",
            display: "flex", alignItems: "center", justifyContent: "center"
          }}
        >
          {/* 放大是暫時的：學生掃完就關掉，不像常駐橫幅那樣整堂課擋著程式碼。 */}
          <div
            onClick={event => event.stopPropagation()}
            style={{ background: "#fff", padding: "18px", borderRadius: "8px", textAlign: "center" }}
          >
            <img
              src={session.qr_url}
              alt="學生加入課堂的 QR Code"
              style={{ display: "block", width: "min(60vmin, 420px)", height: "min(60vmin, 420px)" }}
            />
            <div style={{ marginTop: "10px", fontSize: "13px", wordBreak: "break-all" }}>{session.join_url}</div>
            <button type="button" className="btn btn-default btn-sm" style={{ marginTop: "10px" }}
              onClick={handleCloseQr}>關閉</button>
          </div>
        </div>
      )}
      {/* 確認出題也是全螢幕彈窗，跟上面的 QR 同一個位置：不能放在下面
          panelCollapsed 收合的那個 div 裡——面板收合著的話會被 display:none
          連帶蓋掉，這一步（該不該用這份測資出題）不該因為使用者剛好收合了
          面板就悄悄消失，跟 QR 一樣，該跳出來的時候一定要跳出來。 */}
      {runtimeState.pendingTable && runtimeState.inFlightQuestionId === null &&
        !(window as any).gdbgui_table_quiz_hides_container && (
        <TableTriggerConfirm
          key={runtimeState.pendingTable.questionId}
          pending={runtimeState.pendingTable}
          busy={busy}
          isRerunning={isRerunningForTrigger}
          onConfirm={(captured, varHint) => {
            if (!runtimeState.pendingTable) return;
            const questionId = runtimeState.pendingTable.questionId;

            // 1. 確保最新測資寫入 store & localStorage
            const currentInput = localStorage.getItem("gdbgui_program_input") || store.get("program_input") || "";
            store.set("program_input", currentInput);

            // captured 是 null：TableTriggerConfirm 判定測資不新鮮（換了隨機
            // 測資但還沒真的重跑過），手上那份是要丟掉的舊資料，交給這裡觸發
            // 重跑，在題目行自動擷取新的（見下面 reRunningForTriggerRef 那個
            // useEffect，跟「重試」共用同一條路）。
            if (captured === null) {
              lessonQuizRuntime.prepareReRunForQuestion(questionId);
              reRunningForTriggerRef.current = { questionId, varHint };
              setIsRerunningForTrigger(true);
              (window as any).gdbgui_rerunning_for_quiz = true;
              GdbApi.click_run_button();
            } else {
              const cap = captured || (((global_variable as any).__latest_containers as Map<string, any> | undefined)?.get(varHint));
              if (cap) {
                containerClosedRef.current = closeQuizContainer() || containerClosedRef.current;
                lessonQuizRuntime.confirmTable(cap, varHint);
              }
            }
          }}
        />
      )}
      {/* 題目一開（不管是還在作答、還是已經收卷等著檢討），畫面也整個
          蓋掉——跟確認出題、QR 同一套視覺語言：這是老師此刻該專心盯著的
          東西，不該只是側欄裡一小塊、旁邊還有程式碼在搶注意力。閒置時
          （沒有 question）才退回下面 panelCollapsed 那個精簡的側欄版本。 */}
      {question && (
        <div
          role="dialog"
          aria-label="即時課堂進行中"
          data-testid="live-quiz-active-overlay"
          style={{
            position: "fixed", inset: 0, zIndex: 1055, background: "rgba(15, 23, 42, .62)",
            display: "flex", alignItems: "center", justifyContent: "center", padding: "20px"
          }}
        >
          <div
            style={{
              background: "#fff", borderRadius: "12px", boxShadow: "0 16px 48px rgba(0,0,0,.28)",
              width: "min(820px, 96vw)", maxHeight: "92vh", overflowY: "auto",
              padding: "26px 30px", color: ink
            }}
          >
            <div style={{ display: "flex", alignItems: "center", justifyContent: "space-between", gap: "8px", marginBottom: "14px" }}>
              <span style={{ fontSize: "14px", color: connected ? "#237a3b" : "#a65f00" }}>
                {connected ? "● 即時連線中" : "● 重新連線中"}
              </span>
              <span style={{ fontSize: "14px", color: muted }}>{session.joined_count || 0} 位學生已加入</span>
              <button type="button" className="btn btn-default btn-sm" onClick={() => setShowQr(true)}>顯示 QR</button>
            </div>
            <code style={{ display: "inline-block", marginBottom: "14px", padding: "5px 8px", fontSize: "13px", color: ink, background: "#fff7df", border: "1px solid #f2d38b" }}>
              {question.source_file} · L{question.line}
            </code>

            {(() => {
              const capturedContainers = question.captured_containers
                ? Object.entries(question.captured_containers)
                : Array.from((((global_variable as any).__latest_containers as Map<string, any> | undefined) || new Map()).entries());
              const items = capturedContainers.filter(([name, data]) =>
                name !== (question.table_spec?.var_hint || "") &&
                data && Array.isArray((data as any).values) && Array.isArray((data as any).values[0])
              );
              if (items.length === 0) return null;
              return (
                <div style={{ marginBottom: "16px" }}>
                  <div style={{ color: muted, fontSize: "13px", marginBottom: "4px" }}>
                    題目資料（投影給學生看，正解不在其中）
                  </div>
                  {items.map(([name, data]: [string, any]) => {
                    const values: any[][] = data && data.values ? data.values : [];
                    return (
                      <div key={name} style={{ marginBottom: "8px" }}>
                        <code style={{ fontSize: "13px", color: ink }}>{name}</code>
                        <table style={{ borderCollapse: "collapse", marginTop: "4px" }}>
                          <tbody>
                            {values.map((row, r) => (
                              <tr key={r}>
                                {row.map((cell, c) => (
                                  <td key={c} style={{
                                    border: "1px solid var(--line, #e5e2ef)", padding: "4px 10px",
                                    font: "600 14px/1.3 ui-monospace, Menlo, Consolas, monospace",
                                    textAlign: "center", background: "#fff", color: ink
                                  }}>{cell}</td>
                                ))}
                              </tr>
                            ))}
                          </tbody>
                        </table>
                      </div>
                    );
                  })}
                </div>
              );
            })()}

            <TestInputPreview />
            <strong style={{ fontSize: "16px" }}>{question.prompt}</strong>
            <div style={{ display: "flex", gap: "18px", margin: "10px 0", color: muted, fontSize: "14px" }}>
              <span>已作答 {answerCount}</span>
              <span>答對 {correctCount}</span>
            </div>
            {question.kind === "table" ? (
              <React.Fragment>
                <TableHeatmap
                  rows={question.rows}
                  cols={question.cols}
                  rowLabels={question.row_labels || []}
                  colLabels={question.col_labels || []}
                  stats={cellStats}
                  answerCount={answerCount}
                  varName={question.table_spec?.var_hint}
                  onCellClick={
                    question.state === "closed" && question.table_spec?.var_hint
                      ? (row, col) => askJump(question.table_spec.var_hint, question.id, row, col)
                      : undefined
                  }
                />
                {question.state === "closed" && jump && (
                  <div role="alert" data-testid="live-quiz-jump-confirm" style={{ margin: "8px 0", padding: "8px 10px", background: "#fff7df", border: "1px solid #f2d38b", fontSize: "14px" }}>
                    {jump.error ? (
                      <span>{jump.error}</span>
                    ) : (
                      <span>
                        跳到第 {jump.step} 步（第 {jump.line} 行：<code>{jump.text}</code>）？
                      </span>
                    )}{" "}
                    {!jump.error && (
                      <button
                        type="button"
                        className="btn btn-primary btn-sm"
                        onClick={() => { GdbApi.seek_to_step(jump.step as number); setJump(null); }}
                      >
                        跳過去
                      </button>
                    )}{" "}
                    <button type="button" className="btn btn-default btn-sm" onClick={() => setJump(null)}>
                      {jump.error ? "關閉" : "取消"}
                    </button>
                  </div>
                )}
                {/* 熱區圖只顯示答錯集中在哪，不會透出正確的值本身——老師結束作答
                    後需要另外一份答案卷才看得到正解，不能只靠展開某一位學生的
                    個別作答去猜。只在結束作答（state==="closed"）後才顯示：
                    題目還開著時先亮出正解，等於直接洩題給還在作答的學生看。 */}
                {question.state === "closed" && question.correct_values && (
                  <div style={{ marginTop: "10px" }}>
                    <div style={{ color: muted, fontSize: "13px", marginBottom: "4px" }}>正確答案</div>
                    <table style={{ borderCollapse: "collapse", tableLayout: "fixed", width: "100%" }}>
                      <tbody>
                        <tr>
                          <th style={{ width: "22px" }} aria-hidden="true" />
                          {(question.col_labels || []).map((label: string, col: number) => (
                            <th key={col} scope="col" style={answerKeyHead}>{label}</th>
                          ))}
                        </tr>
                        {question.correct_values.map((row: string[], r: number) => (
                          <tr key={r}>
                            <th scope="row" style={answerKeyHead}>{(question.row_labels || [])[r]}</th>
                            {row.map((value, c) => (
                              <td key={c} style={answerKeyCell}>{value}</td>
                            ))}
                          </tr>
                        ))}
                      </tbody>
                    </table>
                  </div>
                )}
                {question.state === "closed" && reviews !== null && (
                  <div style={{ marginTop: "14px" }}>
                    <div style={{ color: muted, fontSize: "13px", marginBottom: "5px" }}>
                      個別作答（{reviews.length}）· 答對最少的排最前
                    </div>
                    {reviews.length === 0 && (
                      <div style={{ fontSize: "13px", color: muted }}>沒有人送出作答。</div>
                    )}
                    {reviews.map(item => (
                      <div key={item.nickname} style={{ marginBottom: "7px" }}>
                        <button
                          type="button"
                          className="btn btn-default btn-sm"
                          data-testid="live-quiz-review-item"
                          style={{ width: "100%", textAlign: "left", fontSize: "13px" }}
                          onClick={() =>
                            setOpenReview(openReview === item.nickname ? null : item.nickname)
                          }
                        >
                          {item.nickname} · {item.correct_cells}/{item.total_cells}
                        </button>
                        {openReview === item.nickname && (
                          <TableAnswerReview
                            response={item}
                            correctValues={question.correct_values || []}
                            rowLabels={question.row_labels || []}
                            colLabels={question.col_labels || []}
                          />
                        )}
                      </div>
                    ))}
                  </div>
                )}
              </React.Fragment>
            ) : (question.options || []).map((option: any, index: number) => {
              const value = Number(counts[option.id]) || 0;
              const width = answerCount ? Math.round((value / answerCount) * 100) : 0;
              // 題目還開著時不能標正解，會直接洩題給還在作答的學生看。
              const isCorrect = question.state === "closed" && option.id === question.correct_option_id;
              return (
                <div key={option.id} style={{ marginBottom: "8px" }}>
                  <div style={{ display: "flex", justifyContent: "space-between", fontSize: "13px" }}>
                    <span style={isCorrect ? { color: "#237a3b", fontWeight: 700 } : undefined}>
                      {index + 1}. {isCorrect && "✓ "}{option.text}
                    </span>
                    <span>{value}</span>
                  </div>
                  <div style={{ height: "8px", background: "#e6eaf0" }}>
                    <div style={{ width: `${width}%`, height: "100%", background: isCorrect ? "#237a3b" : "var(--accent, #4a3aa0)" }} />
                  </div>
                </div>
              );
            })}

            {errorBanner}
            {actionButtons}
          </div>
        </div>
      )}
      {/* 面板本體收合與否不影響上面的全螢幕 QR——QR 是另一回事，該跳出來的
          時候一定要跳出來，不能因為這裡收合著就被連帶蓋掉。 */}
      <div
        className="pointer titlebar"
        onClick={() => setPanelCollapsed(!panelCollapsed)}
        style={{ margin: "-12px -14px 0", cursor: "pointer" }}
      >
        <span
          className={`glyphicon glyphicon-chevron-${panelCollapsed ? "right" : "down"}`}
          style={{ marginRight: "6px" }}
        />
        <span className="lighttext">即時課堂</span>
      </div>
      <div className={panelCollapsed ? "hidden" : ""}>
      {/* 側欄只有一欄寬，原本的三欄 grid 會把每欄擠成不可讀的細條。 */}
      <div style={{ display: "flex", flexDirection: "column", gap: "12px", marginTop: "12px" }}>
        <div>
          {/* 題目進行中的內容（統計、熱區圖、個別作答……）搬到上面的全螢幕
              彈窗了；這裡閒置時（沒有 question）才會看到，只留連線狀態、
              QR 快捷鈕、以及管理整堂課用的按鈕（結束課堂／匯出），維持
              精簡——不需要因為只是想看一眼連線狀態，就被一整組題目資料
              擋住視野。 */}
          <div style={{ display: "flex", alignItems: "center", justifyContent: "space-between", gap: "8px" }}>
            <span style={{ fontSize: "12px", color: connected ? "#237a3b" : "#a65f00" }}>
              {connected ? "● 即時連線中" : "● 重新連線中"}
            </span>
            <button type="button" className="btn btn-default btn-sm" style={{ fontSize: "11px", padding: "1px 8px" }}
              onClick={() => setShowQr(true)}>顯示 QR</button>
          </div>
          <div style={{ marginTop: "7px", fontSize: "26px", fontWeight: 700 }}>{session.joined_count || 0}</div>
          <div style={{ color: muted, fontSize: "12px" }}>位學生已加入</div>
        </div>

        <div style={{ borderLeft: `4px solid ${amber}`, paddingLeft: "16px" }}>
          {/* 題目進行中時，errorBanner/actionButtons 已經畫在上面的全螢幕
              彈窗裡了；這裡只在閒置（沒有 question）時才顯示同一份，
              避免兩邊同時掛著同一顆「結束課堂」按鈕、同一個匯出連結。 */}
          {!question && (
            <React.Fragment>
              <div style={{ color: muted, padding: "24px 0" }}>等待播放到下一個題目綁定行。</div>
              {errorBanner}
              {actionButtons}
            </React.Fragment>
          )}
        </div>
      </div>
      </div>
    </section>
  );
}
