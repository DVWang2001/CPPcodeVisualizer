"""POST /api/generate_lesson 的流程：關閉思考、檢查、修正一輪、確定性修復。

上游模型用假的 `_requests.post` 取代，照腳本依序回傳每一次呼叫的內容。
"""

import json

import pytest

from gdbgui.server import http_routes, lesson_gen
from .conftest import register_user

SRC = "#include <iostream>\nint main() {\n   int n = 5;\n   int s = 0;\n}\n"
GOOD = (
    "#include <iostream>\n"
    "int main() {\n"
    "   int n = 5;  //@ @tts [next] 宣告 n\n"
    "   int s = 0;  //@ @guide {n} @tts [next] 開始\n"
    "}  //@ @tts [continue] 結束\n"
)
EDITED = GOOD.replace("n = 5", "n = 6")
# 檢查器擋的寫法：[step-in] 的呼叫行停在呼叫當下、這一行還沒執行，同一行引用它才宣告的 n 會讀到垃圾值。
# 其他行停下來時顯示的是這一行執行後的值，`int n = 5;` 的註解寫 {n} 是對的。
CALL_SRC = "int twice(int x) {\n   return 2 * x;\n}\nint main() {\n   int n = twice(5);\n   int s = 0;\n}\n"
CALL_GOOD = (
    "int twice(int x) {\n"
    "   return 2 * x;  //@ @tts [next] 回傳兩倍\n"
    "}\n"
    "int main() {\n"
    "   int n = twice(5);  //@ @tts [step-in] 進去算 n\n"
    "   int s = 0;  //@ @guide {n} @tts [next] 開始\n"
    "}  //@ @tts [continue] 結束\n"
)
G5 = CALL_GOOD.replace("@tts [step-in] 進去算 n", "@guide n={n} @tts [step-in] 進去算 n")  # 呼叫行引用剛宣告的 n
CALL_EDITED = CALL_GOOD.replace("twice(5)", "twice(6)")


class _FakeUpstream:
    status_code = 200
    text = ""

    def __init__(self, content):
        self._content = content

    def __enter__(self):
        return self

    def __exit__(self, *exc):
        return False

    def iter_lines(self):
        yield ("data: " + json.dumps({"choices": [{"delta": {"content": self._content}}]})).encode()
        yield b"data: [DONE]"


@pytest.fixture
def upstream(monkeypatch):
    """回傳 (設定回應的函式, 已收到的請求 payload 清單)。"""
    scripted, payloads = [], []

    def fake_post(url, headers=None, json=None, **kwargs):
        payloads.append(json)
        return _FakeUpstream(scripted.pop(0))

    monkeypatch.setattr(http_routes._requests, "post", fake_post)
    return scripted, payloads


def _generate(flask_app, source=SRC):
    user = register_user(flask_app)
    resp = user.http.post(
        "/api/generate_lesson",
        data=json.dumps({"source": source, "api_key": "k"}),
        content_type="application/json",
        headers={"x-csrftoken": user.csrf},
    )
    assert resp.status_code == 200
    return [json.loads(line) for line in resp.get_data(as_text=True).splitlines() if line.strip()]


def _last(events):
    return events[-1]


def test_good_first_pass_is_one_call_with_thinking_disabled(flask_app, upstream):
    scripted, payloads = upstream
    scripted.append(GOOD)
    done = _last(_generate(flask_app))
    assert done["done"] and done["code"] == GOOD.strip() and not done["repaired"] and done["warnings"] == []
    assert len(payloads) == 1
    assert payloads[0]["chat_template_kwargs"] == {"thinking": False}


def test_a_line_may_show_the_value_it_assigns_without_a_repair_round(flask_app, upstream):
    # 停下來時顯示這一行執行後的值：`int n = 5;` 的註解寫 n={n}，看到的就是 5，不必修
    scripted, payloads = upstream
    shows_n = GOOD.replace("@tts [next] 宣告 n", "@guide n={n} @tts [next] 宣告 n")
    scripted.append(shows_n)
    done = _last(_generate(flask_app))
    assert done["code"] == shows_n.strip() and not done["repaired"] and done["warnings"] == []
    assert len(payloads) == 1


def test_checker_failure_triggers_one_repair_round_with_the_checker_output(flask_app, upstream):
    scripted, payloads = upstream
    scripted += [G5, CALL_GOOD]
    events = _generate(flask_app, source=CALL_SRC)
    assert {"reset": True} in events
    done = _last(events)
    assert done["code"] == CALL_GOOD.strip() and done["repaired"] is True and done["warnings"] == []
    assert len(payloads) == 2
    followup = payloads[1]["messages"]
    assert followup[-2] == {"role": "assistant", "content": G5.strip()}
    assert "沒通過檢查器" in followup[-1]["content"] and "第 5 行" in followup[-1]["content"]


def test_unrepaired_declaration_reference_is_removed_deterministically(flask_app, upstream):
    scripted, _ = upstream
    scripted += [G5, G5]
    done = _last(_generate(flask_app, source=CALL_SRC))
    assert done["done"] and "n={n}" not in done["code"]
    assert any("已自動移除第 5 行" in w for w in done["warnings"])


def test_edited_source_that_stays_edited_after_repair_is_rejected(flask_app, upstream):
    scripted, _ = upstream
    scripted += [EDITED, EDITED]
    last = _last(_generate(flask_app))
    assert "error" in last and "修改了第 3 行" in last["error"]


def test_failed_repair_falls_back_to_the_first_pass(flask_app, upstream):
    scripted, _ = upstream
    scripted += [G5, CALL_EDITED]  # 修正回合反而改了程式 → 退回第一份，再做確定性修復
    done = _last(_generate(flask_app, source=CALL_SRC))
    assert done["done"] and done["repaired"] is False and "twice(5)" in done["code"]


def test_custom_base_url_does_not_get_the_nvidia_only_parameter(flask_app, upstream):
    scripted, payloads = upstream
    scripted.append(GOOD)
    user = register_user(flask_app)
    user.http.post(
        "/api/generate_lesson",
        data=json.dumps({"source": SRC, "api_key": "k", "base_url": "https://api.mistral.ai/v1"}),
        content_type="application/json",
        headers={"x-csrftoken": user.csrf},
    )
    assert "chat_template_kwargs" not in payloads[0]
    assert lesson_gen.DEFAULT_BASE_URL != "https://api.mistral.ai/v1"


def test_dropped_header_comment_is_restored_without_a_repair_round(flask_app, upstream):
    scripted, payloads = upstream
    scripted.append(GOOD)  # 模型輸出沒有開頭的說明註解
    done = _last(_generate(flask_app, source="// 說明\n" + SRC))
    assert done["done"] and done["code"].startswith("// 說明\n") and not done["repaired"]
    assert any("已放回原位" in w for w in done["warnings"]) and len(payloads) == 1


def test_include_moved_above_the_header_comment_is_put_back_without_a_repair_round(flask_app, upstream):
    # 實測（遞迴題）：模型把 #include 搬到說明註解前面。程式碼行的內容與順序都沒變，伺服器以原始碼為準排回。
    scripted, payloads = upstream
    scripted.append("#include <iostream>\n// 說明\n" + GOOD.split("\n", 1)[1])
    done = _last(_generate(flask_app, source="// 說明\n" + SRC))
    assert done.get("done"), done
    assert done["code"] == ("// 說明\n" + GOOD).strip() and not done["repaired"] and len(payloads) == 1
    assert any("已改回原樣" in w for w in done["warnings"])


def test_rate_limit_gets_a_readable_message(flask_app, monkeypatch):
    class _Limited(_FakeUpstream):
        status_code = 429

    monkeypatch.setattr(http_routes._requests, "post", lambda *a, **k: _Limited(""))
    last = _last(_generate(flask_app))
    assert "429" in last["error"] and "再試" in last["error"]


def test_prose_only_guide_is_stripped_for_main_only_programs(flask_app, upstream):
    scripted, _ = upstream
    scripted.append(GOOD.replace("@tts [next] 宣告 n", "@guide [初始化#blue] 宣告 n @tts [next] 宣告 n"))
    done = _last(_generate(flask_app))
    assert done["done"] and "初始化" not in done["code"] and "@guide {n}" in done["code"]
    assert done["prose_guides_dropped"] == 1 and any("純敘述" in w for w in done["warnings"])


def test_done_event_carries_the_breakpoints_autoplay_needs(flask_app, upstream):
    scripted, _ = upstream
    scripted.append(GOOD.replace("@tts [next] 宣告 n", "@tts [continue] 宣告 n"))
    done = _last(_generate(flask_app))
    assert done["breakpoints"] == [{"line": 4, "why": "[continue] 之後的落腳行"}]


def test_existing_annotations_are_hidden_from_the_model_and_do_not_leak_into_the_result(flask_app, upstream):
    scripted, payloads = upstream
    scripted.append(GOOD)
    old = SRC.replace("int n = 5;", "int n = 5;  //@ @guide 舊的 {n} @tts [next] 舊旁白")
    done = _last(_generate(flask_app, source=old))
    sent = payloads[0]["messages"][-1]["content"]
    assert "舊旁白" not in sent and "舊的" not in sent and "int n = 5;" in sent
    assert done["done"] and "舊旁白" not in done["code"]


# --- base_url 主機白名單（SSRF 防護）---

def test_validate_base_url_allows_default_host():
    assert lesson_gen.validate_base_url("https://integrate.api.nvidia.com/v1") == "https://integrate.api.nvidia.com/v1"


def test_validate_base_url_rejects_cloud_metadata_host():
    assert lesson_gen.validate_base_url("https://169.254.169.254/latest") is None


def test_validate_base_url_rejects_loopback_with_port():
    assert lesson_gen.validate_base_url("https://127.0.0.1:8080") is None


def test_validate_base_url_rejects_unlisted_host():
    assert lesson_gen.validate_base_url("https://attacker.example.com") is None


def test_validate_base_url_empty_returns_default():
    assert lesson_gen.validate_base_url("") == lesson_gen.DEFAULT_BASE_URL


def test_validate_base_url_rejects_http_scheme():
    assert lesson_gen.validate_base_url("http://integrate.api.nvidia.com") is None


def test_validate_base_url_rejects_uppercase_scheme():
    assert lesson_gen.validate_base_url("HTTPS://integrate.api.nvidia.com") is None
