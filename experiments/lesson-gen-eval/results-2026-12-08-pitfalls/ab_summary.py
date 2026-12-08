"""Summarize route-eval output dirs: G passes, rejections, S mean (fails = 0), repair/warnings, per task.
usage: python ab_summary.py DIR [DIR ...]   (run on lab-david or locally)
"""
import glob
import json
import os
import statistics as st
import sys

for d in sys.argv[1:]:
    recs = [json.load(open(f, encoding="utf-8")) for f in sorted(glob.glob(os.path.join(d, "*_[0-9].json")))]
    gp = [r for r in recs if (r.get("score") or {}).get("gates_passed")]
    S = [r["score"]["S_percent"] if r in gp else 0 for r in recs]
    rej = [(r["task"], r["rep"], (r.get("error") or "")[:40].replace("\n", " ")) for r in recs if "score" not in r]
    gfail = [(r["task"], r["rep"], list(r["score"]["gates_failed"])) for r in recs if "score" in r and not r["score"]["gates_passed"]]
    rep = sum(1 for r in recs if r.get("saw_repair"))
    warn = sum(1 for r in recs if r.get("warnings"))
    per = {}
    for r in recs:
        per.setdefault(r["task"], []).append(r["score"]["S_percent"] if r in gp else 0)
    print(f"{os.path.basename(d.rstrip('/'))}: n={len(recs)} G {len(gp)}/{len(recs)} S {st.mean(S):.1f} (sd {st.stdev(S):.1f}) "
          f"repair {rep} warn {warn} sec {st.mean([r.get('seconds') or 0 for r in recs]):.0f}")
    print("   rejected:", rej, "| gate fails:", gfail)
    print("   per task:", per)
