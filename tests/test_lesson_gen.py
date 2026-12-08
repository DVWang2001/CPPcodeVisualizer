from gdbgui.server import lesson_gen


def test_validate_base_url_empty_falls_back_to_default():
    assert lesson_gen.validate_base_url("") == lesson_gen.DEFAULT_BASE_URL
    assert lesson_gen.validate_base_url(None) == lesson_gen.DEFAULT_BASE_URL


def test_validate_base_url_https_normalized():
    assert (
        lesson_gen.validate_base_url("https://api.mistral.ai/v1/")
        == "https://api.mistral.ai/v1"
    )


def test_validate_base_url_rejects_non_https():
    assert lesson_gen.validate_base_url("http://169.254.169.254/v1") is None
    assert lesson_gen.validate_base_url("file:///etc/passwd") is None


def test_resolve_api_key_priority():
    env = {"LESSON_AI_API_KEY": "env-lesson", "NVIDIA_API_KEY": "env-nvidia"}
    assert lesson_gen.resolve_api_key("req-key", env) == "req-key"
    assert lesson_gen.resolve_api_key("", env) == "env-lesson"
    assert lesson_gen.resolve_api_key("", {"NVIDIA_API_KEY": "env-nvidia"}) == "env-nvidia"
    assert lesson_gen.resolve_api_key("  ", {}) is None


def test_strip_code_fences():
    code = 'int main() {  //@ @guide hi\n  return 0;\n}'
    assert lesson_gen.strip_code_fences(f"```cpp\n{code}\n```") == code
    assert lesson_gen.strip_code_fences(f"```\n{code}\n```") == code
    assert lesson_gen.strip_code_fences(code) == code  # 沒圍欄原樣返回
    assert lesson_gen.strip_code_fences("") == ""


def test_build_messages_shape():
    msgs = lesson_gen.build_messages("GUIDE-TEXT", "int main(){}", "語速放慢")
    assert msgs[0]["role"] == "system"
    assert "GUIDE-TEXT" in msgs[0]["content"]
    assert "//@" in msgs[0]["content"]  # 輸出規則有提到 //@
    assert msgs[1]["role"] == "user"
    assert "int main(){}" in msgs[1]["content"]
    assert "語速放慢" in msgs[1]["content"]


def test_build_messages_without_instruction():
    msgs = lesson_gen.build_messages("G", "code")
    assert "額外指示" not in msgs[1]["content"]


def test_build_messages_ends_with_the_pitfalls_list():
    msgs = lesson_gen.build_messages("G", "code")
    assert msgs[0]["content"].endswith(lesson_gen.PITFALLS)
    assert "常見錯誤" in msgs[0]["content"]


def test_build_messages_without_pitfalls_is_the_plain_template():
    """實驗的對照組（nothink、nr）要的是不帶清單的提示，其餘一字不差。"""
    with_list = lesson_gen.build_messages("G", "code")[0]["content"]
    without = lesson_gen.build_messages("G", "code", pitfalls=False)[0]["content"]
    assert "常見錯誤" not in without
    assert with_list == without + lesson_gen.PITFALLS


def test_pitfalls_follow_the_after_state_rule():
    """停駐時顯示執行後的狀態：一般宣告行引用自己的變數沒問題，只有 [step-in] 呼叫行要避開。

    舊版清單寫「宣告行不得引用該行才宣告的變數」，和系統提示的規則 6 互相矛盾。
    """
    rule_a = lesson_gen.PITFALLS.split("B.")[0]
    assert "[step-in]" in rule_a
    assert "宣告行不得引用" not in lesson_gen.PITFALLS


def test_env_key_allowed_default_base_url():
    assert lesson_gen.env_key_allowed(lesson_gen.DEFAULT_BASE_URL) is True


def test_env_key_not_shared_with_other_real_providers():
    """伺服器金鑰只屬於一家，別家再有名也不給。

    白名單多放一家，就多一個把金鑰以 Bearer 送出去的對象——對方會拒絕，但金鑰
    已經離開機器了。這幾家都是貨真價實的供應商，正因如此才容易被順手加進名單。
    """
    for other in (
        "https://api.mistral.ai/v1",
        "https://opencode.ai/zen/v1",
        "https://api.openai.com/v1",
        "https://generativelanguage.googleapis.com/v1beta/openai",
    ):
        assert lesson_gen.env_key_allowed(other) is False


def test_env_key_allowed_rejects_arbitrary_host():
    assert lesson_gen.env_key_allowed("https://evil.example.com/v1") is False


def test_sse_delta_extracts_content():
    line = 'data: {"choices":[{"delta":{"content":"你好"}}]}'
    assert lesson_gen.sse_delta(line) == ("content", "你好")
    assert lesson_gen.sse_delta(line.encode("utf-8")) == ("content", "你好")


def test_sse_delta_separates_reasoning_from_the_answer():
    """推理型模型先吐思考過程才吐答案，兩者不能混在一起。

    deepseek-v4-flash 的串流實測長這樣：先 7 塊 reasoning_content、才 2 塊
    content。把 reasoning 當成答案會讓思考過程被寫進學生看到的教案裡；把它
    整個丟掉則會讓畫面在推理的那幾分鐘完全空白。所以要分開回報。
    """
    reasoning = 'data: {"choices":[{"delta":{"role":"assistant","reasoning_content":"我們"}}]}'
    assert lesson_gen.sse_delta(reasoning) == ("reasoning", "我們")

    # 同一塊同時有兩種時，答案優先——content 才是要留下來的東西。
    both = 'data: {"choices":[{"delta":{"reasoning_content":"想","content":"答"}}]}'
    assert lesson_gen.sse_delta(both) == ("content", "答")


def test_sse_delta_ignores_everything_that_is_not_content():
    """串流裡的雜訊不該讓解析器中斷——只要安靜略過。"""
    for noise in (
        "",
        "\n",
        ": heartbeat",
        "data: [DONE]",
        "data: ",
        "data: {不是JSON",
        'data: {"choices":[]}',
        'data: {"choices":[{"delta":{}}]}',
        'data: {"choices":[{"delta":{"content":null}}]}',
        'data: {"choices":[{"delta":{"role":"assistant"}}]}',
        'event: ping',
    ):
        assert lesson_gen.sse_delta(noise) is None, noise


def test_code_unchanged_ignores_annotations_only():
    src = "int main() {\n  int x = 1;\n}\n"
    out = "int main() {\n  int x = 1;  //@ @tts [next] 好\n}  //@ @tts [continue] 結束"
    assert lesson_gen.code_unchanged(src, out) is None


def test_code_unchanged_rejects_edit_and_line_count():
    src = "int a = 1;\nint b = 2;\n"
    assert "行數" in lesson_gen.code_unchanged(src, "int a = 1;\n")
    assert "第 2 行" in lesson_gen.code_unchanged(src, "int a = 1;\nint b = 3;\n")


_ROOT = __import__("pathlib").Path(__file__).resolve().parent.parent
# 停下來時畫面顯示這一行執行後的值，一般的行引用它剛賦值的變數是對的；
# 標了 [step-in] 的呼叫行例外：停在呼叫當下、這一行還沒執行，同一行的 {n} 是垃圾值。
_DECL_BUG = (
    "int twice(int x) {\n"
    "   return 2 * x;  //@ @tts [next] 回傳兩倍\n"
    "}\n"
    "int main() {\n"
    "   int n = twice(5);  //@ @guide n={n} @tts [step-in] 進去算 n\n"
    "   int s = 0;  //@ @guide {n} @tts [next] 開始\n"
    "}  //@ @tts [continue] 結束\n"
)


def test_find_problems_flags_ref_to_variable_declared_on_the_same_line():
    check = lesson_gen.load_checker(_ROOT)
    problems = lesson_gen.find_problems(check, _DECL_BUG)
    assert [n for n, _ in problems] == [5]
    # 同一行改用 [next] 跨過呼叫：停下來時這一行已經執行完，{n} 是算好的值
    assert lesson_gen.find_problems(check, _DECL_BUG.replace("[step-in] 進去算 n", "[next] 算好 n")) == []


def test_drop_unset_refs_removes_only_the_offending_token_and_its_label():
    check = lesson_gen.load_checker(_ROOT)
    problems = lesson_gen.find_problems(check, _DECL_BUG)
    fixed_code, fixed = lesson_gen.drop_unset_refs(_DECL_BUG, problems)
    assert fixed == [(5, "n")]
    assert "n={n}" not in fixed_code.split("\n")[4]
    assert "{n}" in fixed_code.split("\n")[5]  # 下一行的 {n} 是合法的，不能動
    assert lesson_gen.find_problems(check, fixed_code) == []


def test_find_problems_without_checker_is_empty():
    assert lesson_gen.find_problems(None, _DECL_BUG) == []
    assert lesson_gen.load_checker("/no/such/root") is None


def test_repair_message_quotes_the_checker_output():
    msg = lesson_gen.repair_message([(3, "不能這樣"), (0, "整份有問題")])
    assert "第 3 行：不能這樣" in msg and "- 整份有問題" in msg


def test_restore_dropped_comments_puts_header_comments_and_blank_lines_back():
    src = "// 說明\n\n#include <iostream>\nint main() {\n}\n"
    out = "#include <iostream>\nint main() {  //@ @tts [next] 好\n}  //@ @tts [continue] 完"
    fixed, restored = lesson_gen.restore_dropped_comments(src, out)
    assert restored == 2 and fixed.split("\n")[:3] == ["// 說明", "", "#include <iostream>"]
    assert lesson_gen.code_unchanged(src, fixed) is None


def test_restore_dropped_comments_never_restores_real_code():
    src = "int a = 1;\nint b = 2;\n"
    fixed, restored = lesson_gen.restore_dropped_comments(src, "int a = 1;\n")
    assert restored == 0 and lesson_gen.code_unchanged(src, fixed) is not None


_HEADER_SRC = "// 教案：說明一\n// 說明二\n#include <iostream>\n\nint main() {\n    return 0;\n}\n"
# 實測（遞迴題）：模型把 #include 搬到開頭的說明註解前面，行數沒變，第 1 行就對不上而被拒絕。
_INCLUDE_MOVED_UP = (
    "#include <iostream>\n// 教案：說明一\n// 說明二\n\n"
    "int main() {  //@ @tts [next] 開始\n    return 0;  //@ @tts [continue] 結束\n}"
)


def test_realign_puts_the_header_comments_back_above_a_moved_include():
    fixed, n = lesson_gen.realign_comment_lines(_HEADER_SRC, _INCLUDE_MOVED_UP)
    assert fixed.split("\n") == [
        "// 教案：說明一", "// 說明二", "#include <iostream>", "",
        "int main() {  //@ @tts [next] 開始", "    return 0;  //@ @tts [continue] 結束", "}",
    ]
    assert n == 2 and lesson_gen.code_unchanged(_HEADER_SRC, fixed) is None


def test_realign_restores_a_rewritten_comment_line():
    out = (_HEADER_SRC.replace("// 說明二", "// 說明二（模型改寫）")
           .replace("return 0;", "return 0;  //@ @tts [continue] 結束"))
    fixed, n = lesson_gen.realign_comment_lines(_HEADER_SRC, out)
    assert n == 1 and "\n// 說明二\n" in fixed and "return 0;  //@ @tts [continue] 結束" in fixed
    assert lesson_gen.code_unchanged(_HEADER_SRC, fixed) is None


def test_realign_leaves_changed_code_for_code_unchanged_to_reject():
    # 實測 string 題：模型把 left++; 與 right--; 併成一行。這是改了程式碼，不是註解，原樣交回。
    src = "int a = 1;\nint b = 2;\n"
    out = "int a = 1; int b = 2;"
    assert lesson_gen.realign_comment_lines(src, out) == (out, 0)


def test_realign_does_not_touch_an_output_that_already_passes():
    # 已經通過 code_unchanged 的輸出一字不改，連註解行上的 //@ 也留著。
    src = "// 說明\nint main() {\n}\n"
    out = "// 說明  //@ @guide 標題\nint main() {  //@ @tts [continue] 完\n}"
    assert lesson_gen.realign_comment_lines(src, out) == (out, 0)


_MAIN_ONLY = (
    "int main() {\n"
    "   int sum = 0;  //@ @guide [初始化#blue] 宣告 sum @tts [next] 開始\n"
    "   sum += 1;  //@ @guide 目前 {sum} @tts [next] 加一 @layout open:locals\n"
    "   sum += 2;  //@ @guide 把 sum 加二 @layout open:locals @tts [next] 再加\n"
    "}  //@ @tts [continue] 結束\n"
)


def test_drop_prose_guides_keeps_variable_guides_and_other_fields():
    fixed, n = lesson_gen.drop_prose_guides(_MAIN_ONLY)
    lines = fixed.split("\n")
    assert n == 2
    assert "@guide" not in lines[1] and "@tts [next] 開始" in lines[1]
    assert "@guide 目前 {sum}" in lines[2] and "open:locals" in lines[2]
    assert "@guide" not in lines[3] and "@layout open:locals" in lines[3] and "@tts [next] 再加" in lines[3]


def test_drop_prose_guides_leaves_programs_with_functions_alone():
    code = "int f(int n) {\n   return n;  //@ @guide [回傳#green] 回傳 n @tts [next] 好\n}\nint main() {\n}  //@ @tts [continue] 完\n"
    assert lesson_gen.defines_other_functions(code)
    assert lesson_gen.drop_prose_guides(code) == (code, 0)
    assert not lesson_gen.defines_other_functions(_MAIN_ONLY)


_CONTINUE_SKIP = (
    "int main() {\n"
    "   int n;  //@ @tts [continue] @layout open:container\n"
    "   cin >> n;\n"
    "   int t[3];\n"
    "   t[0] = n;  //@ @tts [next] 開表\n"
    "}  //@ @tts [continue] 結束\n"
)
_RECURSION = (
    "int fib(int n) {\n"
    "   int result;\n"
    "   if (n <= 1) {  //@ @tts [next] 底 | @3 [fast @4] 快轉\n"
    "      return n;  //@ @tts [next] 回\n"
    "   }\n"
    "   result = fib(n - 1);  //@ @tts [step-in] 左\n"
    "   return result;  //@ @tts [next] 回\n"
    "}\n"
    "int main() {\n"
    "   int x = fib(3);  //@ @tts [step-in] 呼叫 | @2 [continue] 完\n"
    "}  //@ @tts [continue] 結束\n"
)


def test_derive_breakpoints_continue_landing_line():
    assert lesson_gen.derive_breakpoints(_CONTINUE_SKIP) == [(5, "[continue] 之後的落腳行")]


def test_derive_breakpoints_recursion_entry_and_fast_target():
    found = dict(lesson_gen.derive_breakpoints(_RECURSION))
    assert found[3] == "遞迴函式 fib 的入口"  # setdefault：入口原因優先，fast 同一行不重複
    assert list(found) == [3]


def test_derive_breakpoints_none_needed():
    code = "int main() {\n   int a = 1;  //@ @tts [next] 好\n}  //@ @tts [continue] 完\n"
    assert lesson_gen.derive_breakpoints(code) == []


def test_strip_annotations_removes_old_lesson_comments_but_keeps_plain_ones_and_line_count():
    src = "int a;  //@ @tts [next] 舊\n// 說明\nint b;\n"
    out = lesson_gen.strip_annotations(src)
    assert out == "int a;\n// 說明\nint b;\n" and out.count("\n") == src.count("\n")
