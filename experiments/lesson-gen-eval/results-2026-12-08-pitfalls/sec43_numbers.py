"""Numbers for thesis section 4.3 after the common-mistakes list went live (2026-12-08).

All runs in this folder used nvidia/nemotron-3.5-super-vl-120b-a12b. Counting rules are those of
../results-2026-12-07/sec43_numbers.py (which reproduces the 2026-10-26 numbers of the thesis):
a run that did not pass the gates counts 0 in the S mean; standard deviation is the sample one;
a "prose" @guide is one with no "{" in it.

usage: python sec43_numbers.py
"""
import glob
import json
import os
import re
import statistics as st

HERE = os.path.dirname(os.path.abspath(__file__))
FIELD_RE = re.compile(r"(@(?:guide|tts|layout)\b)")
TASKS = ["for", "while", "recursion", "vector", "dp", "string"]
MAIN_ONLY = ("for", "while", "dp")  # lessons whose program has no function besides main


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


LABEL = re.compile(r"\[[^\]]*#\w+\]")


def guide_kinds(code):
    """@guide 分四類：有 {…}、空白、只有呼叫圖標籤 [名稱#顏色]、純敘述（有文字、沒有 {…}、不是標籤）。
    舊的「純敘述」計法（沒有 {…} 就算）把空白與標籤也算進去；論文 2026-12-08 起用 narration。"""
    k = {"with_var": 0, "empty": 0, "label": 0, "narration": 0, "labels_anywhere": 0}
    for line in code.split("\n"):
        if "//@" not in line:
            continue
        parts = FIELD_RE.split(line.split("//@", 1)[1])
        for kw, val in zip(parts[1::2], parts[2::2]):
            if kw != "@guide":
                continue
            v = val.strip()
            k["labels_anywhere"] += bool(LABEL.search(v))
            if "{" in v:
                k["with_var"] += 1
            elif not v:
                k["empty"] += 1
            elif LABEL.search(v):
                k["label"] += 1
            else:
                k["narration"] += 1
    return k


def route_set(name, label):
    d = os.path.join(HERE, name)
    recs = [json.load(open(f, encoding="utf-8")) for f in sorted(glob.glob(os.path.join(d, "*_[0-9].json")))]
    ok = [r for r in recs if (r.get("score") or {}).get("gates_passed")]
    S = [r["score"]["S_percent"] if r in ok else 0 for r in recs]
    norep = sum(1 for r in recs if not r.get("saw_repair"))
    rep = sum(1 for r in recs if r.get("saw_repair"))
    warn = sum(1 for r in recs if r.get("warnings"))
    g = p = gm = pm = files = 0
    kinds = {}
    main_only_labels = 0
    for r in recs:
        cpp = os.path.join(d, f'{r["task"]}_{r["rep"]}.cpp')
        if os.path.exists(cpp):
            files += 1
            code = open(cpp, encoding="utf-8").read()
            a, b = guide_counts(code)
            g, p = g + a, p + b
            for key, n in guide_kinds(code).items():
                kinds[key] = kinds.get(key, 0) + n
            if r["task"] in MAIN_ONLY:
                gm, pm = gm + a, pm + b
                main_only_labels += guide_kinds(code)["labels_anywhere"]
    rejected = [(r["task"], r["rep"], (r.get("error") or "")[:30]) for r in recs if "score" not in r]
    gate_fail = [(r["task"], r["rep"], sorted(r["score"]["gates_failed"])) for r in recs if "score" in r and r not in ok]
    per = {t: [r["score"]["S_percent"] if r in ok else 0 for r in recs if r["task"] == t] for t in TASKS}
    print(f"== {label} [{name}]: n={len(recs)} G {len(ok)}/{len(recs)}; S mean {st.mean(S):.1f} sample-sd {st.stdev(S):.1f}; "
          f"no-repair {norep} / repair {rep} / warnings {warn}; guide {g} prose {p} (in {files} programs; "
          f"main-only lessons: guide {gm} prose {pm}); seconds mean {st.mean([r.get('seconds') or 0 for r in recs]):.0f}")
    print("   per task:", per)
    print("   guide kinds:", {k: v for k, v in kinds.items() if k != "labels_anywhere"},
          "| call-graph labels in main-only lessons:", main_only_labels)
    print("   rejected:", rejected, "| gate fails:", gate_fail)


def variants(name):
    d = os.path.join(HERE, name)
    print(f"== variants [{name}] (6 lessons x 2 each)")
    for v in ["baseline", "nothink", "np", "nr", "npr"]:
        recs = [json.load(open(f, encoding="utf-8")) for f in sorted(glob.glob(os.path.join(d, v, "*.json")))]
        ok = [r for r in recs if "score" in r and r["score"]["gates_passed"]]
        S = [r["score"]["S_percent"] if r in ok else 0 for r in recs]
        first = sum(1 for r in ok if "first_pass" not in r)
        errors = [(r["task"], r["rep"], r.get("error", "")[:40]) for r in recs if "score" not in r]
        fails = {}
        for r in recs:
            for k in (r.get("score") or {}).get("gates_failed", {}):
                fails[k] = fails.get(k, 0) + 1
        g1_lines = sum(1 for r in recs if "行數" in ((r.get("score") or {}).get("gates_failed", {}).get("G1") or ""))
        st_ = [r.get("stats", {}) for r in recs]
        no_code = sum(1 for s in st_ if s.get("content_chars", 1) == 0)
        reasoning = sum(1 for s in st_ if s.get("reasoning_chars", 0) > 0)
        print(f"   {v:9s} n={len(recs)} G {len(ok)}/{len(recs)}  S {st.mean(S):.1f}  first-pass {first}  gate fails {fails} "
              f"(G1 line-count {g1_lines})  no code {no_code}  reasoning>0 {reasoning}  errors {errors}  "
              f"sec {st.mean([r.get('seconds') or 0 for r in recs]):.0f}")


if __name__ == "__main__":
    for name, label in [("out-ab-without", "A/B without the list (live image 8a39d588649b)"),
                        ("out-ab-with", "A/B with the list (live image + changed lesson_gen.py)"),
                        ("out-live", "live, list deployed (image c9422060d661)"),
                        ("out-control", "control: live minus prompt rule 12 and drop_prose_guides")]:
        if os.path.isdir(os.path.join(HERE, name)):
            route_set(name, label)
    if os.path.isdir(os.path.join(HERE, "out-variants")):
        variants("out-variants")
