// @ts-check
// vgdb in-browser engine — public API (S1).
//
//   const engine = await loadEngine();                       // downloads + verifies assets once
//   const r = await engine.runProgram(source, stdin, opts);  // instrument, compile, run, decode
//   // or: await runProgram(source, stdin, opts) using a lazily created default engine
//
// Architecture (plan §1.5(c)): the page thread (this module) fetches the compiler assets with
// `fetch(url, {integrity})` using assets/manifest.json, compiles clang/lld into WebAssembly.Module
// objects and hands them to the pipeline worker; the compiled student program comes back as a
// Module and runs in a fresh execution worker. Both workers are static same-origin files (never
// blob:), so each can get its own CSP. Watchdogs here terminate a stuck worker:
//   * compile budget (AST+compile+link, default and max 9.5 s): terminate + respawn the pipeline worker,
//     return {errors:[{kind:"compile-timeout"}]} within 10 s;
//   * execution wall clock (default 5 s, max 30 s): terminate the execution worker.
// `engine.warmUp()` compiles small programs in the background before the first Run (see WARM_PRELUDES).

import { sha256Hex } from "./sha256.js";
import { runtimeExit } from "./trace.js";

export const VERSION = "s1-0.1.0";

/** Defaults and hard bounds. Callers may lower budgets; raising is clamped to the max values. */
export const LIMITS = Object.freeze({
  // 9.5 s since the runtime checks (runtime-error plan P1): they add ~11% to AST+compile+link, and the first compile of a
  // fresh engine is ~3 s slower than later ones (lab-david, 2026-11-23); warmUp() takes that first compile off the Run
  compileTimeoutMs: 9500, maxCompileTimeoutMs: 9500,
  pchTimeoutMs: 30000,
  warmTimeoutMs: 60000, // a warm-up compile is our own small program: a generous budget, never a restart that loses the warm state
  execTimeoutMs: 5000, maxExecTimeoutMs: 30000,
  decodeTimeoutMs: 10000,
  maxSourceBytes: 256 * 1024,
  maxStdinBytes: 1 << 20,
  stdoutBytes: 1 << 20, stderrBytes: 256 << 10, traceBytes: 24 << 20,
  maxMemoryBytes: 536870912, stackBytes: 8388608, maxSteps: 200000,
  maxDepth: 2000, // nested calls, main included (vg.h VG_MAX_DEPTH)
});

const REQUIRED_ASSETS = ["clang.wasm", "lld.wasm", "sysroot.tar", "headers.tar"];

/**
 * Validate an assets manifest (shape only; the hashes are enforced by the fetch/read).
 * @param {any} m
 */
export function validateManifest(m) {
  if (!m || typeof m !== "object" || !m.files || typeof m.files !== "object") throw new Error("manifest: missing files");
  for (const name of REQUIRED_ASSETS) {
    const f = m.files[name];
    if (!f || !/^[0-9a-f]{64}$/.test(f.sha256) || !/^sha256-[A-Za-z0-9+/]{43}=$/.test(f.integrity) || !Number.isSafeInteger(f.size)) {
      throw new Error("manifest: bad entry for " + name);
    }
  }
  return m;
}

/**
 * Verified asset bytes in IndexedDB. Measured in Chrome (S2): the HTTP cache did not keep the 42.5 MB
 * clang.wasm (larger entries are not stored) so it was re-downloaded on every visit; Cache Storage
 * needs a secure context (production is plain http today) but IndexedDB does not.
 * Key = name + sha256 from the manifest, so a new manifest can never be served old bytes.
 */
function createAssetStore(dbName = "vgdb-assets-v1") {
  /** @type {Promise<IDBDatabase> | null} */
  let dbp = null;
  const open = () => dbp || (dbp = new Promise((res, rej) => {
    const r = indexedDB.open(dbName, 1);
    r.onupgradeneeded = () => r.result.createObjectStore("bytes");
    r.onsuccess = () => res(r.result);
    r.onerror = () => rej(r.error);
  }));
  return {
    /** @param {string} key @returns {Promise<ArrayBuffer | null>} */
    async get(key) {
      try {
        const db = await open();
        return await new Promise((res) => { const q = db.transaction("bytes").objectStore("bytes").get(key); q.onsuccess = () => res(q.result instanceof ArrayBuffer ? q.result : null); q.onerror = () => res(null); });
      } catch { return null; }
    },
    /** @param {string} key @param {ArrayBuffer} bytes */
    async put(key, bytes) {
      try {
        const db = await open();
        await new Promise((res, rej) => { const t = db.transaction("bytes", "readwrite"); t.objectStore("bytes").put(bytes, key); t.oncomplete = () => res(undefined); t.onerror = () => rej(t.error); t.onabort = () => rej(t.error); });
      } catch { /* quota or private mode: run without the cache */ }
    },
    /** @param {string} key */
    async delete(key) { try { const db = await open(); db.transaction("bytes", "readwrite").objectStore("bytes").delete(key); } catch { /* ignore */ } },
  };
}

/**
 * Browser environment: assets via fetch+SRI (bytes cached in IndexedDB), module workers from static URLs,
 * IndexedDB PCH cache.
 * @param {{ baseUrl?: string | URL, assetStore?: any }} [o]
 */
export function browserEnv(o = {}) {
  const base = new URL(String(o.baseUrl || new URL("./", import.meta.url)));
  const store = o.assetStore || (typeof indexedDB !== "undefined" ? createAssetStore() : null);
  return {
    pchStore: "indexeddb",
    async loadAssets() {
      try { if (typeof navigator !== "undefined" && navigator.storage && navigator.storage.persist) navigator.storage.persist(); } catch { /* best effort */ }
      const res = await fetch(new URL("assets/manifest.json", base), { cache: "no-cache", credentials: "same-origin" });
      if (!res.ok) throw new Error("manifest: HTTP " + res.status);
      const manifest = validateManifest(await res.json());
      /** @type {Record<string, "cache" | "network">} */
      const sources = {};
      /** @param {string} name @returns {Promise<ArrayBuffer>} */
      const bytesOf = async (name) => {
        const f = manifest.files[name];
        const key = name + "|" + f.sha256;
        const hit = store ? await store.get(key) : null;
        if (hit && hit.byteLength === f.size) {
          // Re-verify when SubtleCrypto exists (secure contexts). Without it (plain http) the JS fallback would
          // take seconds for 42 MB, so only the size is checked; WebAssembly.compile still validates the module.
          if (typeof crypto === "undefined" || !crypto.subtle || (await sha256Hex(hit)) === f.sha256) { sources[name] = "cache"; return hit; }
          if (store) await store.delete(key);
        }
        const r = await fetch(new URL("assets/" + name, base), { integrity: f.integrity, credentials: "same-origin" }); // rejects on SRI mismatch: fail closed
        if (!r.ok) throw new Error(name + ": HTTP " + r.status);
        const bytes = await r.arrayBuffer();
        if (store) await store.put(key, bytes);
        sources[name] = "network";
        return bytes;
      };
      /** @param {string} name */
      const wasm = async (name) => WebAssembly.compile(await bytesOf(name));
      const [clangModule, lldModule, sysroot, headers] = await Promise.all([wasm("clang.wasm"), wasm("lld.wasm"), bytesOf("sysroot.tar"), bytesOf("headers.tar")]);
      return { clangModule, lldModule, sysroot, headers, sources, hashes: { clang: manifest.files["clang.wasm"].sha256, sysroot: manifest.files["sysroot.tar"].sha256, headers: manifest.files["headers.tar"].sha256 } };
    },
    /** @param {"pipeline" | "exec"} kind */
    createWorker(kind) {
      return new Worker(new URL(kind === "pipeline" ? "pipeline.worker.js" : "exec.worker.js", base), { type: "module", name: "vgdb-" + kind });
    },
  };
}

/** @param {unknown} v @param {number} dflt @param {number} max */
const clampMs = (v, dflt, max) => (typeof v === "number" && Number.isFinite(v) && v > 0 ? Math.min(v, max) : dflt);

/**
 * Validate runProgram inputs at the trust boundary.
 * @param {unknown} source @param {unknown} stdin @param {any} opts
 */
export function normalizeRequest(source, stdin, opts) {
  if (typeof source !== "string") throw new TypeError("source must be a string");
  if (stdin !== undefined && stdin !== null && typeof stdin !== "string") throw new TypeError("stdin must be a string");
  const enc = new TextEncoder();
  const src = enc.encode(source), inp = enc.encode(stdin || "");
  if (src.length > LIMITS.maxSourceBytes) throw new RangeError(`source larger than ${LIMITS.maxSourceBytes} bytes`);
  if (inp.length > LIMITS.maxStdinBytes) throw new RangeError(`stdin larger than ${LIMITS.maxStdinBytes} bytes`);
  const o = opts && typeof opts === "object" ? opts : {};
  const allowed = new Set(["std", "instrument", "pch", "opt", "compileTimeoutMs", "execTimeoutMs", "returnWasm", "checks"]);
  for (const k of Object.keys(o)) if (!allowed.has(k)) throw new TypeError("unknown option " + k);
  const std = o.std === undefined ? "c++17" : o.std;
  if (!["c++17", "c++20", "c++23"].includes(std)) throw new RangeError("std must be c++17, c++20 or c++23");
  const opt = o.opt === undefined ? "O1" : o.opt;
  if (!["O0", "O1", "O2"].includes(opt)) throw new RangeError("opt must be O0, O1 or O2");
  return {
    source, stdin: inp,
    opts: { std, opt, instrument: o.instrument !== false, pch: o.pch !== false, returnWasm: o.returnWasm === true, checks: o.checks !== false },
    compileTimeoutMs: clampMs(o.compileTimeoutMs, LIMITS.compileTimeoutMs, LIMITS.maxCompileTimeoutMs),
    execTimeoutMs: clampMs(o.execTimeoutMs, LIMITS.execTimeoutMs, LIMITS.maxExecTimeoutMs),
  };
}

const STUDENT_STAGES = new Set(["ast", "compile", "link", "syntax"]);

/**
 * #include lists warmed by default: the two most common lesson preludes (iostream + vector in 26 and iostream alone in
 * 22 of the 99 lesson bundles in examples/, 2026-11-23). The PCH cache is keyed on the ordered include list, so a
 * warm-up only saves the PCH build of a program with exactly the same #include lines.
 */
export const WARM_PRELUDES = Object.freeze([Object.freeze(["iostream", "vector"]), Object.freeze(["iostream"])]);

/** The system #include list of `source` as pipeline.worker.js's pchIncludes reads it; null when an include is not <...>. @param {string} source */
function includeList(source) {
  /** @type {string[]} */
  const out = [];
  for (const l of source.split("\n").map((x) => x.replace(/\r$/, ""))) {
    const m = /^\s*#\s*include\s*<([\w./+-]+)>\s*(\/\/.*)?$/.exec(l);
    if (m) { if (!out.includes(m[1])) out.push(m[1]); }
    else if (/^\s*#\s*include\b/.test(l)) return null;
  }
  return out;
}

/** A small program with exactly these #include lines; it uses vector / cout only when they are included. @param {string[]} includes */
function warmProgram(includes) {
  const has = (/** @type {string} */ h) => includes.includes(h) || includes.includes("bits/stdc++.h");
  const l = includes.map((i) => `#include <${i}>`);
  l.push("using namespace std;", "int warmSquares(int n) {", "  int s = 0;", "  for (int i = 1; i <= n; i++) {", "    s += i * i;", "  }", "  return s;", "}", "int main() {");
  if (has("vector")) l.push("  vector<int> a = {5, 3, 8, 1, 4};", "  int n = (int)a.size();");
  else l.push("  int a[5] = {5, 3, 8, 1, 4};", "  int n = 5;");
  l.push("  int best = a[0];", "  for (int i = 1; i < n; i++) {", "    if (a[i] > best) {", "      best = a[i];", "    }", "  }");
  if (has("iostream")) l.push("  cout << best << \" \" << warmSquares(best) << endl;");
  l.push("  return warmSquares(best) > 0 ? 0 : 1;", "}", "");
  return l.join("\n");
}

/**
 * The programs warmUp compiles: first one with the #include lines of `source` (the program in the editor, so its PCH
 * is ready for its first Run), then one per prelude with a different include list; at most 4.
 * @param {string} [source] @param {ReadonlyArray<ReadonlyArray<string>>} [preludes]
 * @returns {Array<{ includes: string[], source: string }>}
 */
export function warmSources(source, preludes = WARM_PRELUDES) {
  /** @type {string[][]} */
  const lists = [];
  const mine = typeof source === "string" && source.length <= LIMITS.maxSourceBytes ? includeList(source) : null;
  if (mine && mine.length) lists.push(mine);
  for (const p of preludes || []) {
    if (!Array.isArray(p) || !p.length || !p.every((h) => typeof h === "string" && /^[\w./+-]+$/.test(h))) continue;
    if (!lists.some((x) => x.join("\n") === p.join("\n"))) lists.push([...p]);
  }
  return lists.slice(0, 4).map((includes) => ({ includes, source: warmProgram(includes) }));
}

/**
 * Structured clone (postMessage) turns null-prototype objects into ordinary ones. Every map keyed
 * by program-controlled names (variables, functions) is rebuilt with a null prototype on this side
 * so that names such as "__proto__", "constructor" or "hasOwnProperty" are only ever own data.
 * @param {any} o @returns {Record<string, any>}
 */
const nullProto = (o) => {
  const out = Object.create(null);
  if (o && typeof o === "object") for (const k of Object.keys(o)) out[k] = o[k];
  return out;
};

class Engine {
  /** @param {any} env @param {any} assets @param {any} options */
  constructor(env, assets, options) {
    this.env = env;
    this.assets = assets;
    this.options = options;
    this.seq = 0;
    /** @type {Promise<any>} */
    this.queue = Promise.resolve();
    this.respawns = 0;
    /** @type {any} */
    this.pipe = null;
    /** @type {Promise<void> | null} */
    this.ready = null;
    /** Runs requested but not started yet: a warm-up stops before its next program while one waits. */
    this.pendingRuns = 0;
  }

  spawnPipeline() {
    const w = this.env.createWorker("pipeline");
    this.pipe = w;
    /** @type {Map<number, (m: any) => void>} */
    this.pending = new Map();
    this.ready = new Promise((resolve, reject) => {
      w.onmessage = (/** @type {MessageEvent} */ ev) => {
        const m = ev.data;
        if (m.type === "ready") { resolve(); return; }
        const cb = this.pending && this.pending.get(m.id);
        if (cb) cb(m);
      };
      w.onerror = (/** @type {any} */ e) => {
        reject(e);
        for (const cb of (this.pending || new Map()).values()) cb({ type: "crashed", error: String(e && e.message || e) });
      };
    });
    const a = this.assets;
    w.postMessage({ type: "init", clangModule: a.clangModule, lldModule: a.lldModule, sysroot: a.sysroot, headers: a.headers, hashes: a.hashes, pchStore: this.env.pchStore, pchLimits: this.options.pchLimits });
    return this.ready;
  }

  respawn() {
    try { this.pipe && this.pipe.terminate(); } catch { /* already gone */ }
    this.respawns++;
    return this.spawnPipeline().catch(() => {});
  }

  /**
   * Send one request to the pipeline worker with a stage-aware watchdog.
   * @param {any} msg @param {{ studentBudgetMs: number, pchBudgetMs: number }} budget
   */
  async request(msg, budget) {
    await this.ready;
    const id = ++this.seq;
    const w = this.pipe;
    return new Promise((resolve) => {
      /** @type {any} */
      let timer = null;
      let studentStart = /** @type {number | null} */ (null);
      let stage = "start";
      const done = (/** @type {any} */ m) => { clearTimeout(timer); this.pending && this.pending.delete(id); resolve(m); };
      const onTimeout = () => {
        this.respawn();
        done({ type: "timeout", stage });
      };
      const arm = (/** @type {number} */ ms) => { clearTimeout(timer); timer = setTimeout(onTimeout, Math.max(0, ms)); };
      arm(msg.type === "compile" ? budget.pchBudgetMs : budget.studentBudgetMs);
      /** @type {Map<number, (m: any) => void>} */ (this.pending).set(id, (m) => {
        if (m.type === "stage") {
          stage = m.stage;
          if (STUDENT_STAGES.has(m.stage)) {
            if (studentStart === null) studentStart = performance.now();
            arm(budget.studentBudgetMs - (performance.now() - studentStart));
          } else if (m.stage === "pch") arm(budget.pchBudgetMs);
          return;
        }
        if (m.type === "crashed") { this.respawn(); }
        done(m);
      });
      const { transfer = [], ...body } = msg;
      w.postMessage({ ...body, id }, transfer);
    });
  }

  /** Run a module in a fresh execution worker with a wall-clock watchdog. */
  exec(/** @type {WebAssembly.Module} */ module, /** @type {Uint8Array} */ stdin, /** @type {number} */ timeoutMs) {
    return new Promise((resolve) => {
      const t0 = performance.now();
      const w = this.env.createWorker("exec");
      /** @type {any} */
      let timer = null;
      const finish = (/** @type {any} */ r) => { clearTimeout(timer); try { w.terminate(); } catch { /* gone */ } resolve({ ...r, wallMs: performance.now() - t0 }); };
      timer = setTimeout(() => finish({ exit: { reason: "timeout", code: null, message: `killed after ${timeoutMs} ms (wall clock)` }, stdout: new Uint8Array(0), stderr: new Uint8Array(0), trace: new Uint8Array(0), limitHit: {} }), timeoutMs);
      w.onmessage = (/** @type {MessageEvent} */ ev) => finish(ev.data);
      w.onerror = (/** @type {any} */ e) => finish({ exit: { reason: "internal-error", code: null, message: String(e && e.message || e) }, stdout: new Uint8Array(0), stderr: new Uint8Array(0), trace: new Uint8Array(0), limitHit: {} });
      w.postMessage({ module, stdin, limits: { stdoutBytes: LIMITS.stdoutBytes, stderrBytes: LIMITS.stderrBytes, traceBytes: LIMITS.traceBytes } });
    });
  }

  /**
   * @param {string} source @param {string} [stdin] @param {Record<string, any>} [opts]
   */
  runProgram(source, stdin = "", opts = {}) {
    this.pendingRuns++;
    const run = this.queue.then(() => { this.pendingRuns--; return this._run(source, stdin, opts); });
    this.queue = run.catch(() => {});
    return run;
  }

  /**
   * Warm the compiler before the first Run (best effort, no output). For each program of warmSources(o.source,
   * o.preludes): build or load the PCH of its #include list (in the browser the PCH cache is IndexedDB, shared by every
   * page of the site) and instrument + compile + link it, so V8 has optimised clang's and lld's hot code by the time a
   * student's program arrives. Queued like runProgram: a Run requested meanwhile waits for the program being warmed
   * (it would build the same PCH itself) and the remaining programs are skipped. Each warm compile has the generous
   * LIMITS.warmTimeoutMs budget, so a slow first compile never restarts the worker and throws the warm state away.
   * @param {{ source?: string, preludes?: ReadonlyArray<ReadonlyArray<string>> }} [o]
   * @returns {Promise<Array<{ includes: string[], ok: boolean, pchFrom: string | null, ms: number }>>}
   */
  warmUp(o = {}) {
    const run = this.queue.then(() => this._warm(o || {}));
    this.queue = run.catch(() => {});
    return run;
  }

  /** @param {{ source?: string, preludes?: ReadonlyArray<ReadonlyArray<string>> }} o */
  async _warm(o) {
    /** @type {Array<{ includes: string[], ok: boolean, pchFrom: string | null, ms: number }>} */
    const out = [];
    for (const w of warmSources(o.source, o.preludes)) {
      if (this.pendingRuns > 0 || !this.pipe) break;
      const t0 = performance.now();
      const c = await this.request(
        { type: "compile", source: w.source, opts: { std: "c++17", opt: "O1", instrument: true, pch: true, returnWasm: false, checks: true } },
        { studentBudgetMs: LIMITS.warmTimeoutMs, pchBudgetMs: LIMITS.pchTimeoutMs },
      );
      out.push({ includes: w.includes, ok: c.type === "compiled" && c.ok === true, pchFrom: c.pchFrom || null, ms: Math.round(performance.now() - t0) });
    }
    return out;
  }

  /** @param {string} source @param {string} stdin @param {Record<string, any>} opts */
  async _run(source, stdin, opts) {
    const t0 = performance.now();
    const req = normalizeRequest(source, stdin, opts);
    const limits = { ...LIMITS, compileTimeoutMs: req.compileTimeoutMs, execTimeoutMs: req.execTimeoutMs };
    /** @type {any} */
    const result = {
      ok: false, engine: "wasm", version: VERSION, instrumented: req.opts.instrument,
      steps: [], rawSteps: 0, decls: {}, globals: {}, functions: {}, uninitDecls: [],
      stdout: "", stderr: "", exit: null, limits, errors: [], compileLog: "", timings: {}, pchFrom: null,
      runtimeErrors: [],
    };
    const c = await this.request({ type: "compile", source: req.source, opts: req.opts }, { studentBudgetMs: req.compileTimeoutMs, pchBudgetMs: LIMITS.pchTimeoutMs });
    result.timings.compile = performance.now() - t0;
    if (c.type === "timeout") {
      result.errors.push({ kind: "compile-timeout", stage: c.stage, message: `compilation exceeded its time budget (${req.compileTimeoutMs} ms) in stage ${c.stage}; the compiler worker was restarted` });
      return result;
    }
    if (c.type !== "compiled") { result.errors.push({ kind: "internal-error", message: c.error || "pipeline worker failed" }); return result; }
    result.timings.pipeline = c.timings;
    result.pchFrom = c.pchFrom || null;
    result.compileLog = c.log || "";
    if (!c.ok) { result.errors.push(...c.errors); return result; }
    if (c.wasm) result.wasm = c.wasm;
    if (c.meta) {
      result.decls = nullProto(c.meta.decls);
      for (const fn of Object.keys(result.decls)) result.decls[fn] = nullProto(result.decls[fn]);
      result.globals = nullProto(c.meta.globals);
      result.functions = nullProto(c.meta.functions);
      result.uninitDecls = c.meta.uninitDecls;
      result.classes = nullProto(c.meta.classes);
      for (const cn of Object.keys(result.classes)) result.classes[cn] = nullProto(result.classes[cn]);
      // D5: non-fatal — a bare `long`/`size_t`/`sizeof(pointer)` behaves differently on this engine's
      // wasm32 target (4 bytes) than the reference x86_64 GDB environment (8 bytes); never blocks ok.
      for (const w of c.meta.widthWarnings || []) result.errors.push({ kind: "width-warning", construct: w.construct, line: w.line });
    }

    const t1 = performance.now();
    const x = await this.exec(c.module, req.stdin, req.execTimeoutMs);
    result.timings.exec = performance.now() - t1;
    const td = new TextDecoder();
    result.stdout = td.decode(x.stdout);
    result.stderr = td.decode(x.stderr);
    result.exit = x.exit;
    if (x.limitHit && x.limitHit.trace) result.exit = { reason: "trace-limit", code: null, message: "trace channel exceeded its byte cap" };
    if (x.nosys && Object.keys(x.nosys).length) result.nosys = x.nosys;
    if (x.exit && x.exit.reason === "forbidden-import") { result.errors.push({ kind: "forbidden-import", message: x.exit.message, imports: x.forbidden }); return result; }
    if (x.exit && x.exit.reason === "internal-error") { result.errors.push({ kind: "internal-error", message: x.exit.message }); return result; }

    if (c.meta && x.trace && x.trace.length) {
      const t2 = performance.now();
      const d = await this.request({ type: "decode", trace: x.trace, meta: c.meta, stamps: x.stamps || null, transfer: [x.trace.buffer] }, { studentBudgetMs: LIMITS.decodeTimeoutMs, pchBudgetMs: LIMITS.decodeTimeoutMs });
      result.timings.decode = performance.now() - t2;
      if (d.type !== "decoded") {
        result.errors.push({ kind: "internal-error", message: "trace decoding failed: " + (d.error || d.type) });
      } else {
        result.steps = d.steps.map((/** @type {any} */ s) => ({ ...s, vars: nullProto(s.vars) }));
        result.rawSteps = d.rawSteps;
        // S1: byte offsets into result.stdout / result.stderr (UTF-8 bytes, not characters), parallel
        // to result.steps. {out: null, err: null} when the host stamps could not be aligned with the trace.
        result.stepOffsets = d.stepOffsets;
        result.errors.push(...d.errors);
        if (d.limit === "depth") result.exit = { reason: "stack-overflow", code: null, limit: "depth", message: `stopped at ${LIMITS.maxDepth} nested calls (recursion too deep)` };
        else if (d.limit) result.exit = { reason: "step-limit", code: result.exit && result.exit.code, message: d.limit === "steps" ? `stopped after ${LIMITS.maxSteps} recorded steps` : "trace size limit (20 MB) reached" };
        // runtime errors (include/vgerr.h): a fatal one ended the program with exit code 134 right after its record;
        // that exit becomes the trap LocalGdb shows as a signal stop, pointing at the error (exit.runtimeError)
        result.runtimeErrors = d.runtimeErrors || [];
        const rx = runtimeExit(result.runtimeErrors);
        if (rx && result.exit && result.exit.reason === "exit" && result.exit.code === 134) result.exit = rx;
        if (d.truncated) result.errors.push({ kind: "trace-truncated", message: "the last trace record was incomplete" });
      }
    }
    result.ok = !result.errors.some((/** @type {any} */ e) => e.kind !== "trace-truncated" && e.kind !== "width-warning");
    result.timings.total = performance.now() - t0;
    return result;
  }

  dispose() {
    try { this.pipe && this.pipe.terminate(); } catch { /* gone */ }
    this.pipe = null;
  }
}

/**
 * Load (download + verify) the compiler and start the pipeline worker.
 * @param {{ env?: any, baseUrl?: string | URL, pchLimits?: { maxEntries?: number, maxBytes?: number } }} [options]
 */
export async function loadEngine(options = {}) {
  const env = options.env || browserEnv({ baseUrl: options.baseUrl });
  const assets = await env.loadAssets();
  const engine = new Engine(env, assets, options);
  await engine.spawnPipeline();
  return engine;
}

/** @type {Promise<Engine> | null} */
let defaultEngine = null;
/**
 * Convenience wrapper around a lazily created default (browser) engine.
 * @param {string} source @param {string} [stdin] @param {Record<string, any>} [opts]
 */
export async function runProgram(source, stdin = "", opts = {}) {
  if (!defaultEngine) defaultEngine = loadEngine();
  return (await defaultEngine).runProgram(source, stdin, opts);
}
