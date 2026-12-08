"""Replay every saved rejected output through restore_dropped_comments + realign_comment_lines (run inside the
test image at /app, with the changed lesson_gen.py mounted). A run counts as fixed when either pass (the first
output or the repair round) passes code_unchanged afterwards; the route then no longer rejects it."""
import glob
import json
import os

from gdbgui.server import lesson_gen as g

TASKS = {"for": "for迴圈_因數抽血/factor_sum.json", "while": "while迴圈_考拉斯猜想/collatz.json",
         "recursion": "遞迴_費氏數列_記憶化TopDown/fib_memo.json", "vector": "vector經典_排序/bubble_sort.json",
         "dp": "DP課2_雙層迴圈填表/dp2_grid.json", "string": "string經典_迴文判斷/palindrome.json"}


def passes(path):
    out, cur = [], []
    for line in open(path, encoding="utf-8"):
        e = json.loads(line)
        if "reset" in e:
            out.append("".join(cur))
            cur = []
        elif "delta" in e:
            cur.append(e["delta"])
    out.append("".join(cur))
    return [g.strip_code_fences(x) for x in out]


total = fixed = 0
for ev in sorted(glob.glob("experiments/lesson-gen-eval/results-2026-1*/**/*.events.ndjson", recursive=True)):
    err = next((json.loads(l)["error"] for l in open(ev, encoding="utf-8") if '"error"' in l), None)
    if not err or "已拒絕" not in err:
        continue
    task = os.path.basename(ev).split("_")[0]
    src = g.strip_annotations(json.load(open(os.path.join("examples/lessons", TASKS[task]), encoding="utf-8"))["source_code"])
    total += 1
    verdicts = []
    for k, out in enumerate(passes(ev), 1):
        if not out.strip():
            verdicts.append(f"pass{k} empty")
            continue
        c, r = g.restore_dropped_comments(src, out)
        c, n = g.realign_comment_lines(src, c)
        bad = g.code_unchanged(src, c)
        verdicts.append(f"pass{k} restore {r} realign {n} -> " + ("OK" if bad is None else bad.splitlines()[0]))
    ok = any(v.endswith("OK") for v in verdicts)
    fixed += ok
    print("FIXED" if ok else "still", ev.split("lesson-gen-eval/")[1], "|", err.splitlines()[0], "|", " ; ".join(verdicts))
print(f"rejected runs replayed: {total}; no longer rejected: {fixed}")
