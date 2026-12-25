"""圖模式教案（Dijkstra 最短路徑）的守門測試。

守的是改教案時最容易默默弄壞、編輯器裡又看不出來的事：
  1. bundle 的 source_code 和 .cpp 不同步。
  2. 程式算出來的答案變了；🎲 隨機測資產生的圖程式讀不進來或算錯。
  3. 開圖模式的 @layout token、紅邊與外框的高亮 token 被刪掉——圖就不畫或不亮，沒有任何錯誤訊息。
  4. 某個停駐點漏掉自動播放指令（AUTHORING_GUIDE §1.3）。
"""

import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).parents[1] / "scripts"))
import check_lesson
from gdbgui.server.live_quiz import validate_quiz_bundle

LESSON = Path(__file__).parents[1] / "examples" / "lessons" / "圖論_Dijkstra最短路徑"
CPP = LESSON / "dijkstra.cpp"
BUNDLE = LESSON / "dijkstra.json"


# 課本那張圖：9 條邊，答案 0 7 9 20 20 11。bundle 的預設測資就是它。
DEFAULT_INPUT = "9\n0 1 7\n0 2 9\n0 5 14\n1 2 10\n1 3 15\n2 3 11\n2 5 2\n3 4 6\n4 5 9\n"


def source():
    return CPP.read_text(encoding="utf-8")


def line_fields(number):
    """第 number 行（從 1 起算）的 //@ 欄位。"""
    return check_lesson.fields(source().split("\n")[number - 1])


def test_bundle_matches_its_source():
    """repo 的 bundle 跟正式站教案庫第 15 號（作者 rosa）的內容一致：
    舊式 1.0 bundle、中斷點在開頭第 8 行與出題行第 46 行、帶課堂填表題。"""
    bundle = json.loads(BUNDLE.read_text(encoding="utf-8"))

    assert set(bundle) == {"version", "fullname_to_render", "project_name", "source_code",
                           "breakpoints", "program_input", "quiz"}
    assert bundle["version"] == "1.0"
    assert bundle["project_name"] == "圖論_Dijkstra最短路徑"
    assert bundle["program_input"] == DEFAULT_INPUT
    assert bundle["source_code"] == source()
    assert sorted(int(b["line"]) for b in bundle["breakpoints"]) == [8, 46]


def test_bundle_carries_the_table_quiz_on_the_right_line():
    """填表題在第 46 行出題、抓的是 table 容器；改教案讓行號位移，題目就出不來。"""
    bundle = json.loads(BUNDLE.read_text(encoding="utf-8"))
    quiz = validate_quiz_bundle(bundle)

    assert [q["kind"] for q in quiz["questions"]] == ["table"]
    question = quiz["questions"][0]
    assert question["table_spec"] == {"var_hint": "table", "max_cells": 40}
    trigger = question["trigger"]
    assert trigger["line"] == 46
    line = source().split("\n")[trigger["line"] - 1]
    assert trigger["anchor"]["line_text"] in line
    # 出題行的 guide 必須抓得到 {table}，填表題才拿得到表（見 AUTHORING_GUIDE 與 LiveQuizPanel）
    assert "{table}" in line_fields(46)["guide"]
    # 測資會被 🎲 換掉：題目要指向畫面上的測資、講清楚平手規則，解說不能寫死某一組測資的結論
    assert "測資" in question["prompt"] and "編號小" in question["prompt"]
    assert "鄰接矩陣 w" not in question["prompt"]
    assert "第 3 輪" not in question.get("explanation", "")


def test_source_computes_the_hand_checked_answer():
    with tempfile.TemporaryDirectory() as workdir:
        binary = Path(workdir) / "dijkstra"
        compiled = subprocess.run(
            ["g++", "-std=c++17", "-O0", "-g", str(CPP), "-o", str(binary)],
            capture_output=True,
            text=True,
        )
        assert compiled.returncode == 0, compiled.stderr
        result = subprocess.run([str(binary)], input=DEFAULT_INPUT.encode(), capture_output=True, check=True)

    assert result.stdout.decode("utf-8").replace("\r\n", "\n") == "0 到各點的最短距離：0 7 9 20 20 11 \n"


def test_lesson_turns_on_graph_mode_for_variables_that_exist():
    layouts = [f["layout"] for f in map(check_lesson.fields, source().split("\n")) if f and "layout" in f]
    tokens = [t for layout in layouts for t in layout.split() if t.startswith("graph:")]
    assert tokens == ["graph:w,dist,done,99"]

    matrix, dist, done, inf = tokens[0][len("graph:"):].split(",")
    code = "\n".join(line.split("//", 1)[0] for line in source().split("\n"))
    assert re.search(rf"std::vector<std::vector<int>>\s+{matrix}\b", code)
    assert re.search(rf"std::vector<int>\s+{dist}\b", code)
    assert re.search(rf"std::vector<int>\s+{done}\b", code)
    # token 裡的 INF 要跟程式用的同一個數字，否則 ∞ 會顯示成 99
    assert re.search(rf"\bINF\s*=\s*{inf}\s*;", code)


def test_graph_containers_are_not_vector_bool():
    """面板讀不到 vector<bool>：節點不會變藍，還會拖住同一行的其他高亮（紅邊不出現）。"""
    code = "\n".join(line.split("//", 1)[0] for line in source().split("\n"))
    token = re.search(r"@layout[^@\n]*\bgraph:(\S+)", source())
    assert token
    names = token.group(1).split(",")[:3]
    assert len(names) == 3
    for name in names:
        assert not re.search(rf"vector\s*<\s*bool\s*>\s*&?\s*{re.escape(name)}\b", code), name


def test_highlight_tokens_stay_on_the_lines_that_need_them():
    lines = source().split("\n")
    assert "dist[v] = dist[u] + w[u][v];" in lines[37]
    assert "{w[u][v]:" in line_fields(38)["guide"]
    assert "done[u] = 1;" in lines[33]
    assert "{dist[u]:" in line_fields(34)["guide"]


@pytest.mark.parametrize("number", [30, 34, 36, 38, 41])
def test_every_loop_stop_fetches_the_three_containers(number):
    guide = line_fields(number)["guide"]
    for name in ("w", "dist", "done"):
        assert "{" + name + "}" in guide


@pytest.mark.parametrize("number, tokens", [
    (30, ["{step}"]),
    (34, ["{u}", "{dist[u]}"]),
    (36, ["{u}"]),
    (38, ["{v}", "{dist[v]}"]),
    (41, ["{step}", "{dist}"]),
    (46, ["{table}"]),
])
def test_original_guide_tokens_are_kept(number, tokens):
    guide = line_fields(number)["guide"]
    for token in tokens:
        assert token in guide


def test_lesson_passes_the_static_checker():
    problems, _ = check_lesson.check(source(), breakpoints={8, 46})
    assert problems == [], "; ".join(f"dijkstra.cpp:{n}  {m}" for n, m in problems)


def test_class_type_declarations_have_tts():
    """`std::vector<...> table;` 沒有初值，check_lesson 當它不是停駐點，但它會呼叫建構子，
    引擎實測會停在這一行（2026-12-25 預覽站：自動播放停在第 27 行不動）。"""
    for number, line in enumerate(source().split("\n"), start=1):
        code = line.split("//", 1)[0]
        if re.match(r"^\s+std::\w+(<.*>)?\s+\w+;\s*$", code):
            assert check_lesson.fields(line) and check_lesson.fields(line).get("tts"), f"第 {number} 行沒有 @tts"


def test_quiz_anchor_still_resolves_to_line_46():
    """旁白加在出題行的前後行，題目靠前後行的文字定位（quizTrigger.ts 先去掉 //@ 再比）。
    這裡用同樣的規則確認全檔只有第 46 行對得上。"""
    bundle = json.loads(BUNDLE.read_text(encoding="utf-8"))
    anchor = bundle["quiz"]["questions"][0]["trigger"]["anchor"]

    def norm(line):
        i = line.find("//@")
        return re.sub(r"\s+", " ", (line if i < 0 else line[:i]).strip())

    lines = [norm(line) for line in source().split("\n")]
    hits = [i + 1 for i in range(len(lines))
            if lines[i]
            and lines[i] == norm(anchor["line_text"])
            and (lines[i - 1] if i > 0 else "") == norm(anchor["before_text"])
            and (lines[i + 1] if i + 1 < len(lines) else "") == norm(anchor["after_text"])]
    assert hits == [46]


def test_only_the_first_visit_of_repeated_loop_lines_speaks():
    """迴圈裡每輪都會停的行，只有第一次念，之後用 @2 [next] 靜音往下走，否則自動播放要念幾十次。"""
    for number in (29, 31, 32, 37):
        segments = [s.strip() for s in line_fields(number)["tts"].split("|")]
        assert len(segments) == 2, number
        assert segments[1] == "@2 [next]", number


def test_every_written_tts_segment_starts_with_an_autoplay_command():
    """已經寫了 @tts 的行，每一段都要能自動往下播。"""
    seen = 0
    for number, line in enumerate(source().split("\n"), start=1):
        found = check_lesson.fields(line)
        if not found or not found.get("tts"):
            continue
        for segment in found["tts"].split("|"):
            seen += 1
            bare = re.sub(r"^\s*@\d+\s*", "", segment.strip())
            assert check_lesson.AUTOPLAY.match(bare), f"第 {number} 行：{bare}"
    assert seen == 30


def test_first_round_is_explained_then_jumps_to_the_quiz():
    """跟走方格、UVA116 的填表課一樣：第一輪講解完，第 41 行第一次停下就 [continue]，
    直接跑到出題行第 46 行的中斷點出題；後面五輪讓學生自己填，不先播給他們看。"""
    first = line_fields(41)["tts"].split("|")
    assert len(first) == 1 and first[0].strip().startswith("[continue]")
    bundle = json.loads(BUNDLE.read_text(encoding="utf-8"))
    assert "46" in [b["line"] for b in bundle["breakpoints"]]
    # 被跳過的第 44、45 行沒有註解：[continue] 之後到下一個中斷點之間不能有要求停駐的行
    for number in (44, 45):
        assert "//@" not in source().split("\n")[number - 1]


def test_quiz_line_hides_the_answer():
    """出題時容器面板（整張表、圖上的距離就是答案）要關掉、開課堂題目面板，同走方格第 36 行。"""
    layout = line_fields(46)["layout"]
    assert "open:live_quiz" in layout
    assert "close:container" in layout


def random_script():
    """檔尾的 // @random 指令，依序 (名稱或 print, 內容)。"""
    out = []
    for line in source().split("\n"):
        m = re.match(r"^\s*//\s*@random\s+(.*?)\s*$", line)
        if m:
            out.append(m.group(1).split())
    return out


def run_random_script(rng):
    """只實作這一課用到的兩種指令（名稱 = N | lo..hi、print），跟 randomTestData.ts 同語意。"""
    env, out = {}, ""
    for t in random_script():
        if len(t) == 3 and t[1] == "=":
            lo, _, hi = t[2].partition("..")
            env[t[0]] = rng.randint(int(lo), int(hi)) if hi else int(lo)
        else:
            assert t[0] == "print", t
            out += " ".join(str(env[x]) if x in env else str(int(x)) for x in t[1:]) + "\n"
    return out


def reference_dijkstra(text):
    numbers = list(map(int, text.split()))
    m, rest = numbers[0], numbers[1:]
    w = [[0] * 6 for _ in range(6)]
    for k in range(m):
        a, b, c = rest[3 * k: 3 * k + 3]
        w[a][b] = w[b][a] = c
    dist, done = [99] * 6, [False] * 6
    dist[0] = 0
    for _ in range(6):
        u = min((v for v in range(6) if not done[v]), key=lambda v: (dist[v], v))
        done[u] = True
        for v in range(6):
            if w[u][v] and not done[v] and dist[u] + w[u][v] < dist[v]:
                dist[v] = dist[u] + w[u][v]
    return dist


def test_random_script_keeps_the_textbook_graph_shape():
    """🎲 只換邊長、不換形狀：圖的排版與講解（六個點、從 0 出發、圖連通）都不用跟著變。"""
    import random
    edges = lambda text: [tuple(map(int, l.split()[:2])) for l in text.strip().split("\n")[1:]]
    generated = run_random_script(random.Random(1))
    assert edges(generated) == edges(DEFAULT_INPUT)
    assert generated.split("\n")[0] == "9"


def test_random_inputs_are_computed_correctly_and_stay_below_inf():
    """隨機邊長跑 20 組：程式的答案要跟參考實作一樣，而且沒有任何距離撞到代表「沒走到」的 99。"""
    import random
    rng = random.Random(20261225)
    with tempfile.TemporaryDirectory() as workdir:
        binary = Path(workdir) / "dijkstra"
        compiled = subprocess.run(["g++", "-std=c++17", "-O0", str(CPP), "-o", str(binary)],
                                  capture_output=True, text=True)
        assert compiled.returncode == 0, compiled.stderr
        for _ in range(20):
            text = run_random_script(rng)
            result = subprocess.run([str(binary)], input=text.encode(), capture_output=True, check=True)
            got = list(map(int, result.stdout.decode("utf-8").split("：")[1].split()))
            assert got == reference_dijkstra(text), text
            assert max(got) < 99, text
