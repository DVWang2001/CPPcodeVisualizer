#!/usr/bin/env python3
"""Probe NVIDIA chat models with the server key (read from the live .env, never printed).

Usage: python3 nv_probe.py MODEL [MODEL ...]
Prints one JSON line per model: HTTP status, seconds, finish_reason, content head,
reasoning length, usage. The request carries the same chat_template_kwargs the
/api/generate_lesson route sends to the NVIDIA endpoint (thinking off).
"""
import concurrent.futures as cf
import json
import os
import sys
import time
import urllib.error
import urllib.request

ENV = os.path.expanduser("~/CPPcodeVisualizer/.env")
key = None
with open(ENV, encoding="utf-8") as f:
    for ln in f:
        ln = ln.strip()
        if ln.startswith("LESSON_AI_API_KEY="):
            key = ln.split("=", 1)[1].strip().strip('"').strip("'")
if not key:
    print("no LESSON_AI_API_KEY in .env")
    sys.exit(2)

BASE = "https://integrate.api.nvidia.com/v1"
PROMPT = "請用繁體中文回答：台灣最高的山叫什麼名字？只回答山名。"


def probe(model):
    body = {
        "model": model,
        "messages": [{"role": "user", "content": PROMPT}],
        "max_tokens": 300,
        "temperature": 0.3,
        "stream": False,
        "chat_template_kwargs": {"thinking": False},
    }
    req = urllib.request.Request(
        BASE + "/chat/completions",
        data=json.dumps(body).encode("utf-8"),
        headers={"Authorization": "Bearer " + key, "Content-Type": "application/json"},
    )
    t0 = time.time()
    try:
        with urllib.request.urlopen(req, timeout=400) as r:
            d = json.loads(r.read().decode("utf-8"))
            ch = (d.get("choices") or [{}])[0]
            msg = ch.get("message") or {}
            reasoning = msg.get("reasoning_content") or msg.get("reasoning") or ""
            return {
                "model": model, "http": r.status, "sec": round(time.time() - t0, 1),
                "finish": ch.get("finish_reason"), "content": (msg.get("content") or "")[:80],
                "reasoning_chars": len(reasoning), "usage": d.get("usage"),
            }
    except urllib.error.HTTPError as e:
        return {"model": model, "http": e.code, "sec": round(time.time() - t0, 1),
                "body": e.read().decode("utf-8", errors="replace")[:300]}
    except Exception as e:  # network / timeout
        return {"model": model, "error": repr(e)[:300], "sec": round(time.time() - t0, 1)}


with cf.ThreadPoolExecutor(3) as ex:
    for res in ex.map(probe, sys.argv[1:]):
        print(json.dumps(res, ensure_ascii=False), flush=True)
