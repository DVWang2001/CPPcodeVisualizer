"""Check two claims for thesis 4.3 against the saved outputs (local, no network):
1. variant G1 failures: would the live route's restore_dropped_comments have fixed them?
2. prose-only @guide lines (no "{") in programs with other functions: are they call-graph labels [name#color]?
"""
import glob
import json
import os
import re
import sys

REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", ".."))
sys.path.insert(0, REPO)
from gdbgui.server import lesson_gen  # noqa: E402  (pure functions, no Flask)

R = os.path.join(REPO, "experiments", "lesson-gen-eval", "results-2026-12-07")
TASKS = {
    "for": "for迴圈_因數抽血/factor_sum.json",
    "while": "while迴圈_考拉斯猜想/collatz.json",
    "recursion": "遞迴_費氏數列_記憶化TopDown/fib_memo.json",
    "vector": "vector經典_排序/bubble_sort.json",
    "dp": "DP課2_雙層迴圈填表/dp2_grid.json",
    "string": "string經典_迴文判斷/palindrome.json",
}
ANNOT = re.compile(r"\s*//@.*$")


def source(task):
    b = json.load(open(os.path.join(REPO, "examples", "lessons", TASKS[task]), encoding="utf-8"))
    return "\n".join(ANNOT.sub("", ln) for ln in b["source_code"].split("\n"))


fixed = unfixed = 0
for v in ("baseline", "nothink", "np", "nr", "npr"):
    for f in sorted(glob.glob(os.path.join(R, "out-variants", v, "*.json"))):
        r = json.load(open(f, encoding="utf-8"))
        g1 = r.get("score", {}).get("gates_failed", {}).get("G1")
        if not g1:
            continue
        cpp = f[:-5] + ".cpp"
        code = open(cpp, encoding="utf-8").read() if os.path.exists(cpp) else ""
        src = source(r["task"])
        if not code.strip():
            print(v, os.path.basename(f), "empty output (no code)")
            unfixed += 1
            continue
        code2, restored = lesson_gen.restore_dropped_comments(src, code)
        ok = lesson_gen.code_unchanged(src, code2) is None
        fixed += ok
        unfixed += not ok
        print(v, os.path.basename(f), "restored", restored, "->", "passes G1 check" if ok else "still changed: " + lesson_gen.code_unchanged(src, code2)[:80])
print("G1 failures fixable by restore:", fixed, "not fixable:", unfixed)

LABEL = re.compile(r"\[[^\]]*#\w+\]")
FIELD_RE = re.compile(r"(@(?:guide|tts|layout)\b)")
for d in ("out-super3", "out-before-rule12"):
    tot = lab = 0
    for f in sorted(glob.glob(os.path.join(R, d, "*_[0-9].cpp"))):
        task = os.path.basename(f).rsplit("_", 1)[0]
        code = open(f, encoding="utf-8").read()
        other = lesson_gen.defines_other_functions(code)
        for line in code.split("\n"):
            if "//@" not in line:
                continue
            parts = FIELD_RE.split(line.split("//@", 1)[1])
            for kw, val in zip(parts[1::2], parts[2::2]):
                if kw == "@guide" and "{" not in val and other:
                    tot += 1
                    lab += bool(LABEL.search(val))
                    if not LABEL.search(val):
                        print("  non-label prose in", d, os.path.basename(f), repr(val.strip()[:60]))
    print(d, "prose guides in programs with other functions:", tot, "of which labels:", lab)
