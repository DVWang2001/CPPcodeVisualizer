import { PRESETS, defaultCfg, applyPreset, buildRequestBody, loadCfg, takeCompleteLines, toFrontendBreakpoints } from "../lessonGen";

describe("applyPreset", () => {
  test("switching to google fills the Gemini OpenAI-compatible endpoint", () => {
    const cfg = applyPreset(defaultCfg(), "google");
    expect(cfg.preset).toBe("google");
    expect(cfg.baseUrl).toBe("https://generativelanguage.googleapis.com/v1beta/openai");
    expect(cfg.model).toBe("gemini-flash-latest");
  });

  test("switching to mistral fills its baseUrl/model", () => {
    const cfg = applyPreset(defaultCfg(), "mistral");
    expect(cfg.preset).toBe("mistral");
    expect(cfg.baseUrl).toBe("https://api.mistral.ai/v1");
    expect(cfg.model).toBe("mistral-small-latest");
  });

  test("custom keeps existing baseUrl/model", () => {
    const cfg = applyPreset(
      { preset: "nvidia", baseUrl: "https://x/v1", model: "m", apiKey: "k" },
      "custom"
    );
    expect(cfg.baseUrl).toBe("https://x/v1");
    expect(cfg.model).toBe("m");
    expect(cfg.apiKey).toBe("k");
  });

  test("apiKey survives preset switch", () => {
    const cfg = applyPreset({ ...defaultCfg(), apiKey: "sk-1" }, "mistral");
    expect(cfg.apiKey).toBe("sk-1");
  });
});

describe("buildRequestBody", () => {
  test("includes only non-empty fields", () => {
    const body: any = buildRequestBody(
      { preset: "custom", baseUrl: " ", model: "", apiKey: "" },
      "int main(){}",
      "  "
    );
    expect(body).toEqual({ source: "int main(){}" });
  });

  test("passes trimmed values through", () => {
    const body: any = buildRequestBody(
      { preset: "nvidia", ...PRESETS.nvidia, apiKey: " sk-2 " },
      "code",
      " 重點放在遞迴 "
    );
    expect(body.base_url).toBe(PRESETS.nvidia.baseUrl);
    expect(body.model).toBe(PRESETS.nvidia.model);
    expect(body.api_key).toBe("sk-2");
    expect(body.instruction).toBe("重點放在遞迴");
  });
});

describe("預設要指向能用伺服器金鑰的那一家", () => {
  test("預設的 baseUrl 與後端白名單一致", () => {
    // 這個字串要和 gdbgui/server/lesson_gen.py 的 DEFAULT_BASE_URL 一模一樣。
    // 對不上的話，會員按下生成會被後端擋成「自訂 base_url 請填自己的 key」，
    // 而那個訊息完全看不出真正的原因。
    expect(defaultCfg().preset).toBe("nvidia");
    expect(defaultCfg().baseUrl).toBe("https://integrate.api.nvidia.com/v1");
    expect(defaultCfg().model).toBe("nvidia/nemotron-3.5-super-vl-120b-a12b");
  });
});

describe("loadCfg — 存著已下架模型的設定改用現在的預設", () => {
  const LS_KEY = "gdbgui_lesson_ai_config";
  afterEach(() => localStorage.removeItem(LS_KEY));

  test("存的是已下架的 deepseek-v4.1-flash：換成現在的預設，其餘欄位不動", () => {
    localStorage.setItem(LS_KEY, JSON.stringify({
      preset: "nvidia", baseUrl: "https://integrate.api.nvidia.com/v1",
      model: "deepseek-ai/deepseek-v4.1-flash", apiKey: "sk-9",
    }));
    const cfg = loadCfg();
    expect(cfg.model).not.toBe("deepseek-ai/deepseek-v4.1-flash");
    expect(cfg.model).toBe(PRESETS.nvidia.model);
    expect(cfg.apiKey).toBe("sk-9");
  });

  test("使用者自己填的其他 NVIDIA 模型不動", () => {
    localStorage.setItem(LS_KEY, JSON.stringify({
      preset: "nvidia", baseUrl: "https://integrate.api.nvidia.com/v1",
      model: "nvidia/nemotron-3-ultra-550b-a55b", apiKey: "",
    }));
    expect(loadCfg().model).toBe("nvidia/nemotron-3-ultra-550b-a55b");
  });

  test("別家服務即使模型名稱相同也不動", () => {
    localStorage.setItem(LS_KEY, JSON.stringify({
      preset: "custom", baseUrl: "https://example.org/v1", model: "deepseek-ai/deepseek-v4.1-flash", apiKey: "k",
    }));
    expect(loadCfg().model).toBe("deepseek-ai/deepseek-v4.1-flash");
  });
});

describe("takeCompleteLines — 串流切塊不會剛好落在換行上", () => {
  test("完整的行解析出來，殘段留在 rest", () => {
    const r = takeCompleteLines('{"delta":"甲"}\n{"delta":"乙"}\n{"del');
    expect(r.events).toEqual([{ delta: "甲" }, { delta: "乙" }]);
    expect(r.rest).toBe('{"del');
  });

  test("殘段接上下一塊之後才成為一行", () => {
    const first = takeCompleteLines('{"delta":"甲');
    expect(first.events).toEqual([]);
    const second = takeCompleteLines(first.rest + ' 乙"}\n');
    expect(second.events).toEqual([{ delta: "甲 乙" }]);
    expect(second.rest).toBe("");
  });

  test("壞掉的一行被略過，不會讓整段串流中斷", () => {
    const r = takeCompleteLines('{"delta":"好"}\n這不是JSON\n{"done":true,"code":"x"}\n');
    expect(r.events).toEqual([{ delta: "好" }, { done: true, code: "x" }]);
  });

  test("空行照樣略過", () => {
    expect(takeCompleteLines('\n\n{"delta":"甲"}\n').events).toEqual([{ delta: "甲" }]);
  });
});

describe("toFrontendBreakpoints", () => {
  test("builds the same shape the Import JSON path produces (fullname empty so the gutter finds them)", () => {
    const bps = toFrontendBreakpoints([7, 12]);
    expect(bps.map((b) => b.line)).toEqual(["7", "12"]);
    expect(bps[0]).toMatchObject({
      fullname: "", fullname_to_display: "", enabled: "y",
      is_normal_breakpoint: true, is_child_breakpoint: false, number: "frontend_1",
    });
    expect(bps[1].number).toBe("frontend_2");
  });

  test("no lines → empty list", () => {
    expect(toFrontendBreakpoints([])).toEqual([]);
  });
});
