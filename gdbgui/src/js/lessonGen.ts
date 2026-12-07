export type LessonCfg = { preset: string; baseUrl: string; model: string; apiKey: string };

export const PRESETS: Record<string, { baseUrl: string; model: string }> = {
  // NVIDIA 是預設，也是唯一能用伺服器金鑰的一家（見 lesson_gen.ENV_KEY_BASE_URLS）。
  // 其他家仍然可選，但要自己在面板填 key——伺服器的金鑰不會送去別家。
  nvidia: { baseUrl: "https://integrate.api.nvidia.com/v1", model: "nvidia/nemotron-3.5-super-vl-120b-a12b" },
  zen: { baseUrl: "https://opencode.ai/zen/v1", model: "big-pickle" },
  mistral: { baseUrl: "https://api.mistral.ai/v1", model: "mistral-small-latest" },
  // Google AI Studio 的 OpenAI 相容端點（後端會接上 /chat/completions，所以不含尾斜線）。
  // gemini-flash-latest 是 Google 維護的別名，免得型號一汰換就失效；想固定型號可在面板直接改。
  google: { baseUrl: "https://generativelanguage.googleapis.com/v1beta/openai", model: "gemini-flash-latest" },
  custom: { baseUrl: "", model: "" },
};

const LS_KEY = "gdbgui_lesson_ai_config";

/**
 * NVIDIA 目錄已經下架的舊預設模型。改過面板的人會把整份設定（含模型）存進 localStorage，
 * 預設換了他們也還在用舊的，每次生成都拿到 410；讀設定時換成現在的預設。
 */
const RETIRED_NVIDIA_MODELS = new Set([
  "meta/llama-3.3-70b-instruct",
  "deepseek-ai/deepseek-v4-flash-0731",
  "deepseek-ai/deepseek-v4.1-flash",
]);

export function defaultCfg(): LessonCfg {
  return { preset: "nvidia", ...PRESETS.nvidia, apiKey: "" };
}

export function applyPreset(cfg: LessonCfg, preset: string): LessonCfg {
  if (preset === "custom" || !PRESETS[preset]) return { ...cfg, preset: "custom" };
  return { ...cfg, preset, ...PRESETS[preset] };
}

export function loadCfg(): LessonCfg {
  try {
    const raw = JSON.parse(localStorage.getItem(LS_KEY) || "null");
    if (raw && typeof raw === "object") {
      const cfg = { ...defaultCfg(), ...raw };
      if (cfg.baseUrl === PRESETS.nvidia.baseUrl && RETIRED_NVIDIA_MODELS.has(cfg.model)) {
        cfg.model = PRESETS.nvidia.model;
      }
      return cfg;
    }
  } catch (e) {
    /* 壞資料回預設 */
  }
  return defaultCfg();
}

export function saveCfg(cfg: LessonCfg): void {
  localStorage.setItem(LS_KEY, JSON.stringify(cfg));
}

export function buildRequestBody(cfg: LessonCfg, source: string, instruction: string): object {
  const body: any = { source };
  if (instruction.trim()) body.instruction = instruction.trim();
  if (cfg.baseUrl.trim()) body.base_url = cfg.baseUrl.trim();
  if (cfg.model.trim()) body.model = cfg.model.trim();
  if (cfg.apiKey.trim()) body.api_key = cfg.apiKey.trim();
  return body;
}

/** 後端推導出的「自動播放一定要有」的斷點（見 lesson_gen.derive_breakpoints）。 */
export type LessonBreakpoint = { line: number; why: string };

/**
 * 把行號變成編輯器 store 裡的斷點物件。形狀跟 Import JSON 套用斷點時一致
 * （SourceCode.applyProjectBundle 的 normalizeBkpts）：fullname 留空字串，
 * Monaco gutter 才找得到；Run 之後會自動換成 GDB 確認的路徑。
 */
export function toFrontendBreakpoints(lines: number[]): any[] {
  return lines.map((line, idx) => ({
    line: String(line),
    fullname: "",
    fullname_to_display: "",
    enabled: "y",
    number: `frontend_${idx + 1}`,
    is_parent_breakpoint: false,
    is_child_breakpoint: false,
    is_normal_breakpoint: true,
  }));
}

/** 串流事件：後端每行一個 JSON 物件（見 http_routes.generate_lesson 的 relay）。 */
export type StreamEvent =
  | { delta: string }
  | { thinking: string }
  | { done: true; code: string; warnings?: string[]; repaired?: boolean; breakpoints?: LessonBreakpoint[] }
  | { status: string }
  | { reset: true }
  | { error: string };

/**
 * 從串流緩衝區切出「完整的行」，尾巴那段還沒收完的留著。
 *
 * 網路切塊不會剛好落在換行上——一個 JSON 物件可能橫跨兩次 read。沒有把殘段
 * 留下來的話，中文字被切一半就會 parse 失敗，串流看起來像隨機掉字。
 */
export function takeCompleteLines(buffer: string): { events: StreamEvent[]; rest: string } {
  const parts = buffer.split("\n");
  const rest = parts.pop() ?? "";
  const events: StreamEvent[] = [];
  for (const line of parts) {
    const text = line.trim();
    if (!text) continue;
    try {
      events.push(JSON.parse(text) as StreamEvent);
    } catch {
      // 壞掉的一行不該讓整段串流中斷；略過，繼續收下一行。
    }
  }
  return { events, rest };
}
