"""Numbers for thesis section 4.3 from the 2026-12-07/08 nemotron runs (and the 2026-10-26 deepseek runs as a method check).

usage: python sec43_numbers.py
"""
import glob
import json
import os
import re
import statistics as st

E = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))  # experiments/lesson-gen-eval
FIELD_RE = re.compile(r"(@(?:guide|tts|layout)\b)")
TASKS = ["for", "while", "recursion", "vector", "dp", "string"]


def guide_counts(code):
    g = p = 0
    for line in code.split("\n"):
        if "//@" not in line:
            continue
        parts = FIELD_RE.split(line.split("//@", 1)[1])
        for kw, val in zip(parts[1::2], parts[2::2]):
            if kw == "@guide":
                g += 1
                p += "{" not in val
    return g, p


def route_set(d, name):
    recs = []
    for f in sorted(glob.glob(os.path.join(d, "*_[0-9].json"))):
        recs.append(json.load(open(f, encoding="utf-8")))
    assert len(recs) == 18, (d, len(recs))
    S = [r["score"]["S_percent"] if "score" in r and r["score"]["gates_passed"] else 0 for r in recs]
    gp = sum(1 for r in recs if "score" in r and r["score"]["gates_passed"])
    returned = sum(1 for r in recs if "score" in r)
    norep = sum(1 for r in recs if "score" in r and not r.get("saw_repair"))
    rep = sum(1 for r in recs if "score" in r and r.get("saw_repair"))
    warn = sum(1 for r in recs if "score" in r and r.get("warnings"))
    secs = [r["seconds"] for r in recs]
    g = p = 0
    for r in recs:
        cpp = os.path.join(d, f'{r["task"]}_{r["rep"]}.cpp')
        if os.path.exists(cpp):
            a, b = guide_counts(open(cpp, encoding="utf-8").read())
            g += a
            p += b
    per = {t: [r["score"]["S_percent"] if "score" in r else None for r in recs if r["task"] == t] for t in TASKS}
    errs = [(r["task"], r["rep"], r.get("error", "")[:60]) for r in recs if "score" not in r]
    gfail = [(r["task"], r["rep"], list(r["score"]["gates_failed"])) for r in recs if "score" in r and not r["score"]["gates_passed"]]
    print(f"== {name}: G {gp}/18 (returned {returned}); S mean {st.mean(S):.1f} sample-sd {st.stdev(S):.1f} pop-sd {st.pstdev(S):.1f}; "
          f"no-repair {norep} / repair {rep} / warnings {warn}; guide {g} prose {p}; seconds mean {st.mean(secs):.0f}")
    print("   per task:", {t: v for t, v in per.items()}, "errors:", errs, "gate fails:", gfail)
    return recs


route_set(os.path.join(E, "results-2026-10-26", "route-eval-final"), "deepseek 2026-10-26 route-eval-final (method check: 88.7 / 10.0, 5/13/4, 169/43, 261 s)")
route_set(os.path.join(E, "results-2026-10-26-guide-prose", "route-eval"), "deepseek guide-prose fix (method check: 88.6 / 10.5, 3/15/3, 146/16, 185 s)")
route_set(os.path.join(E, "results-2026-12-07", "out-super3"), "nemotron current pipeline (super3)")
route_set(os.path.join(E, "results-2026-12-07", "out-before-rule12"), "nemotron without rule 12 and drop_prose_guides")

print("== variants (nemotron, 6 lessons x 2)")
V = os.path.join(E, "results-2026-12-07", "out-variants")
for v in ["baseline", "nothink", "np", "nr", "npr"]:
    recs = [json.load(open(f, encoding="utf-8")) for f in sorted(glob.glob(os.path.join(V, v, "*.json")))]
    assert len(recs) == 12, (v, len(recs))
    ok = [r for r in recs if "score" in r]
    gp = sum(1 for r in ok if r["score"]["gates_passed"])
    S = [r["score"]["S_percent"] if "score" in r and r["score"]["gates_passed"] else 0 for r in recs]
    first = sum(1 for r in ok if "first_pass" not in r and r["score"]["gates_passed"])
    reason = [r.get("stats", {}).get("reasoning_chars", 0) for r in recs]
    finish = [r.get("stats", {}).get("finish") for r in recs]
    fails = {}
    for r in ok:
        for k in r["score"]["gates_failed"]:
            fails[k] = fails.get(k, 0) + 1
    secs = [r.get("seconds", 0) or 0 for r in recs]
    empty = sum(1 for r in recs if r.get("stats", {}).get("content_chars", 1) == 0)
    print(f"{v:9s} G {gp}/12  S {st.mean(S):.1f}  first-pass {first}/12  errors {len(recs) - len(ok)}  gate-fail counts {fails}  "
          f"reasoning>0 {sum(1 for x in reason if x)}/12 (max {max(reason)})  finish {sorted(set(map(str, finish)))}  empty-content {empty}  sec mean {st.mean(secs):.0f}")
