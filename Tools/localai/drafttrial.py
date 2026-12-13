#!/usr/bin/env python3
"""
drafttrial.py - TRIAL: can the local model write a first C++ draft that matches?  (free tool, uses no cloud usage)

It tests the model on functions that ALREADY match, so the right answer is known and no session is needed:
for each sampled function it hides our source of that function, gives the model what a session would have
(Ghidra's C, the function's signature, the class header, one matched neighbour from the same file as a style
model), puts the model's draft in a temporary copy of the .cpp, compiles it on the PC (hostbuild, the same
compiler) and compares the function with the original. Src\\ is never touched.

    py Tools\\localai\\drafttrial.py                 50 functions (resumes where it stopped)
    py Tools\\localai\\drafttrial.py --n 20 --max-size 200
    py Tools\\localai\\drafttrial.py --report        only rewrite the summary

Needs: llama-server running (start_local_ai.bat; the watcher may keep running), hostbuild.json set up (the
host build of each file is checked against the VM's first: a file the host does not reproduce is skipped, so a
failure is always the draft's), Notes\\verified_functions.csv from the anti-cheat.
Output: Notes\\DRAFT_TRIAL.md (summary), Notes\\draft_trial.csv (one row per function),
Tools\\localai\\out\\drafts\\<id>.cpp (each draft, to look at). Roughly 1-2 minutes per function.

How to read it: a draft that MATCHES as written saves the session writing it; one that is a few bytes off saves
most of it. If fewer than about 1 in 5 drafts match, drafting is not worth wiring into sessions.
"""
import argparse, csv, glob, hashlib, json, os, random, re, shutil, struct, sys, tempfile, time, urllib.request

HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.dirname(HERE)
ROOT = os.path.dirname(TOOLS)
_saved = sys.path[:]                                 # Tools\dis.py must not shadow the standard 'dis' (capstone)
sys.path = [p for p in sys.path if os.path.abspath(p or ".") not in (TOOLS, HERE)]
for _m in ("inspect", "dis", "capstone"):
    try: __import__(_m)
    except Exception: pass
sys.path = _saved + [TOOLS, HERE, os.path.join(TOOLS, "hostbuild")]
import compare as C                                  # noqa: E402  (read-only use)
import triage_lib as T                               # noqa: E402
import hostbuild as HB                               # noqa: E402
import preread as PR                                 # noqa: E402

NOTES = os.path.join(ROOT, "Notes")
CSV = os.path.join(NOTES, "draft_trial2.csv")
REPORT = os.path.join(NOTES, "DRAFT_TRIAL2.md")
DRAFTS = os.path.join(HERE, "out", "drafts")
COLS = ["id", "folder", "file", "name", "va", "size", "first_result", "result", "rounds", "diff_bytes", "seconds", "note"]

PROMPT = """You write C++ for a matching decompilation: the code must compile with Intel C++ 5.0.1 (-O2, Visual C++ 6
headers) to exactly the same machine code as the original game. Below are: the class header, one function from
the same source file that already matches (follow its style: how members, Toshi types and calls are written),
and Ghidra's decompilation of the TARGET function. Write the TARGET as C++.

Rules: start with exactly this signature line:
{signature}
Use the member names from the header instead of offsets (this+0x10 -> the member at that offset). Keep Ghidra's
order of operations and branches. No comments, no inline assembly, no casts to raw offsets unless the header has no
member there. Output ONLY the function definition in one ```cpp block.

=== CLASS HEADER ({header_name}) ===
{header}

=== A MATCHING FUNCTION FROM THE SAME FILE ===
{neighbour}

=== GHIDRA'S DECOMPILATION OF THE TARGET ({gname}) ===
{ghidra}
"""


# ------------------------------------------------------------------ model
def ask(url, prompt, max_tokens=1200):
    body = {"messages": [{"role": "user", "content": prompt}], "temperature": 0.1, "max_tokens": max_tokens,
            "stream": False, "chat_template_kwargs": {"enable_thinking": False}}
    req = urllib.request.Request(url.rstrip("/") + "/v1/chat/completions", data=json.dumps(body).encode(),
                                 headers={"Content-Type": "application/json"})
    with urllib.request.urlopen(req, timeout=1800) as r:
        ans = json.load(r)["choices"][0]["message"]["content"]
    ans = re.sub(r"<think>.*?</think>", "", ans, flags=re.S)
    m = re.search(r"```(?:cpp|c\+\+|c)?\s*\n(.*?)```", ans, re.S)
    return (m.group(1) if m else ans).strip()


# ------------------------------------------------------------------ source helpers
def definitions(lines):
    """[(first line, last line, signature text)] of every function definition in a .cpp (1-based, inclusive).
    Handles signatures over several lines and constructor initialiser lists."""
    out, i, n = [], 0, len(lines)
    while i < n:
        ln = lines[i]
        if not re.match(r"^[A-Za-z_~].*\(", ln) or ln.lstrip().startswith(("#", "if", "for", "while", "return")):
            i += 1; continue
        sig, j, depth = [], i, 0
        while j < n:                                        # the signature, until its parentheses close
            sig.append(lines[j]); depth += lines[j].count("(") - lines[j].count(")")
            if depth <= 0: break
            j += 1
        k = j + 1
        if ";" in lines[j].split(")")[-1]:
            i = j + 1; continue
        while k < n and not lines[k].strip().startswith("{"):  # initialiser list / const / blank lines
            s2 = lines[k].strip()
            if s2.endswith(";") and not s2.startswith((":", ",")) or (s2 and not re.match(r"^(:|,|const\b|[A-Za-z_]\w*\s*\()", s2)):
                break
            k += 1
        if k >= n or not lines[k].strip().startswith("{"):
            i = j + 1; continue
        depth, m = 0, k
        while m < n:
            depth += lines[m].count("{") - lines[m].count("}")
            if depth <= 0: break
            m += 1
        out.append((i + 1, m + 1, " ".join(x.strip() for x in sig)))
        i = m + 1
    return out


OPS = {"0": None, "1": None, "2": "operator new", "3": "operator delete", "4": "operator=", "8": "operator==",
       "9": "operator!=", "A": "operator[]", "D": "operator*", "G": "operator-", "H": "operator+", "K": "operator/",
       "M": "operator<", "N": "operator<=", "O": "operator>", "P": "operator>=", "R": "operator()",
       "X": "operator*=", "Y": "operator+=", "Z": "operator-=", "_0": "operator/="}


def _type(s, i):
    """skip one decorated type starting at s[i] -> index after it (None when it is too unusual to parse)"""
    if i >= len(s): return None
    c = s[i]
    if c in "CDEFGHIJKMNOX": return i + 1
    if c == "_": return i + 2
    if c.isdigit(): return i + 1                        # back-reference to an earlier parameter type
    if c in "PQRSAB":
        if i + 1 < len(s) and s[i + 1] == "6": return None    # function pointer
        return _type(s, i + 2)
    if c in "VUTW":
        i += 2 if c == "W" else 1                       # W4<name>: an enum
        while i < len(s):                               # name fragments "Name@" or back-references "0".."9"
            if s[i] == "@": return i + 1
            if s[i:i + 2] == "?$": return None          # template
            if s[i].isdigit(): i += 1; continue
            j = s.find("@", i)
            if j < 0: return None
            i = j + 1
        return None
    if c == "?": return _type(s, i + 2)                 # ?A / ?B: by-value class with cv
    return None


def signature_of(name):
    """decorated name -> (class, regex for the method name, number of parameters, const) or None"""
    m = re.match(r"^\?\?(_?[0-9A-Z])([A-Za-z_]\w*)@((?:[A-Za-z_]\w*@)*)@(.*)$", name)
    if m:
        code, cls, scopes, rest = m.groups()
        if code == "0": meth = re.escape(cls)
        elif code == "1": meth = "~" + re.escape(cls)
        elif OPS.get(code): meth = r"operator\s*" + re.escape(OPS[code][8:])
        else: return None
    else:
        m = re.match(r"^\?([A-Za-z_]\w*)@([A-Za-z_]\w*)@((?:[A-Za-z_]\w*@)*)@(.*)$", name)
        if not m: return None
        meth, cls, scopes, rest = re.escape(m.group(1)), m.group(2), m.group(3), m.group(4)
    if not rest: return None
    acc, i = rest[0], 1
    const = False
    if acc in "ABEFIJMNQRUV":                           # non-static member: a cv letter follows
        const = rest[1:2] == "B"; i = 2
    elif acc not in "CDKLST": return None
    i += 1                                              # calling convention
    if rest[i:i + 1] == "@": i += 1                     # ctor / dtor: no return type
    else:
        i = _type(rest, i)
        if i is None: return None
    if rest[i:i + 1] == "X": return cls, meth, 0, const
    n = 0
    while i is not None and i < len(rest) and rest[i] not in "@Z":
        i = _type(rest, i); n += 1
    return (cls, meth, n, const) if i is not None else None


def params_of(sig):
    inner = sig[sig.index("(") + 1:sig.rindex(")")] if ")" in sig else ""
    depth, parts, cur = 0, [], ""
    for ch in inner:
        depth += ch in "(<"; depth -= ch in ")>"
        if ch == "," and depth == 0: parts.append(cur); cur = ""
        else: cur += ch
    parts.append(cur)
    parts = [p.strip() for p in parts if p.strip() and p.strip() != "void"]
    return len(parts), bool(re.search(r"\)\s*const\b", sig))


def find_def(defs, name):
    """the one definition of this decorated name, or None (not found, macro-generated, or still ambiguous)"""
    sig = signature_of(name)
    if not sig:                                         # unusual types (templates...): by name alone, if unique
        m = re.match(r"^\?([A-Za-z_]\w*)@([A-Za-z_]\w*)@", name)
        if not m:
            return None
        sig = (m.group(2), re.escape(m.group(1)), None, None)
    cls, meth, n, const = sig
    pat = re.compile(r"\b" + re.escape(cls) + r"\s*::\s*" + meth + r"\s*\(")
    hits = [d for d in defs if pat.search(d[2])]
    if len(hits) > 1 and n is not None:
        hits = [d for d in hits if params_of(d[2]) == (n, const)]
    return hits[0] if len(hits) == 1 else None


def header_for(name, limit=9000):
    cls = T.pretty(name).split("::")[-2] if "::" in T.pretty(name) else ""
    for p in [os.path.join(ROOT, "Src", "include", cls + ".h")] + glob.glob(os.path.join(ROOT, "Src", "*", cls + ".h")):
        if cls and os.path.exists(p):
            return os.path.basename(p), open(p, encoding="latin1").read()[:limit]
    return "(none found)", "(no header found: use the names Ghidra shows)"


# ------------------------------------------------------------------ build + compare
def diff_text(ours, relocs, theirs, want_size, limit=40):
    """aligned instruction diff for the model: '-' only in the draft, '+' only in the original"""
    import difflib
    mask = set()
    for r in (relocs or ()):
        mask.update(range(r, r + 4))
    a = bytes(0 if i in mask else x for i, x in enumerate(ours))
    b = bytes(theirs[:want_size or len(theirs)])
    b = bytes(0 if i in mask and i < len(a) else x for i, x in enumerate(b))
    norm = lambda s: re.sub(r"0x[0-9a-f]{5,8}\b", "ADDR", T.norm(s))
    oa = [norm(x[2]) for x in T.disasm(a, 0)]
    ob = [norm(x[2]) for x in T.disasm(b, 0)]
    out = []
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, oa, ob, autojunk=False).get_opcodes():
        if tag == "equal":
            out += ["   " + x for x in oa[i1:i2]] if i2 - i1 <= 4 else ["   " + oa[i1], f"   ... {i2 - i1 - 2} same ...", "   " + oa[i2 - 1]]
        else:
            out += [" - " + x for x in oa[i1:i2]] + [" + " + x for x in ob[j1:j2]]
    return "\n".join(out[:limit])

_bins = {}
def original(folder):
    if folder not in _bins:
        p = os.path.join(ROOT, "Original", "SimJP.exe") if folder.lower() == "simjp" else \
            os.path.join(ROOT, "Original", "DLLS", folder + "_inst.dll")
        d, r2o, exports, code = C.load_dll(p)
        pe = struct.unpack_from("<I", d, 0x3c)[0]
        _bins[folder] = (d, r2o, struct.unpack_from("<I", d, pe + 0x34)[0])
    return _bins[folder]


def build_and_compare(cfg, env, folder, cpp_text, stem, name, va, want_size=None):
    """compile a copy of Src/<folder>/<stem>.cpp with cpp_text -> (result, differing bytes, note)"""
    src_dir = os.path.join(ROOT, "Src", folder)
    tmp = tempfile.mkdtemp(prefix="drafttrial_")
    try:
        cpp = os.path.join(tmp, stem + ".cpp")
        open(cpp, "w", encoding="latin1", errors="replace").write(cpp_text)
        if os.path.exists(os.path.join(src_dir, stem + ".cpp.flags")):
            shutil.copy2(os.path.join(src_dir, stem + ".cpp.flags"), cpp + ".flags")
        outdir = os.path.join(tmp, "out"); os.makedirs(outdir)
        nm, ok, log = HB.compile_one(cfg, env, src_dir, cpp, f"{folder}.{stem}", os.path.join(ROOT, "Src", "include"), outdir)
        if not ok:
            errs = [l.strip() for l in log.splitlines() if "error" in l.lower()][:6] or ["compile failed"]
            return "COMPILE-ERROR", "", "\n".join(e[:300] for e in errs)
        base = os.path.join(outdir, f"{folder}.{stem}")
        instrs = C.parse_dumpbin(base + ".txt").get(name)
        if not instrs:
            return "NOT-EMITTED", "", "the function is not in the object (name or signature changed?)"
        relocs = C.obj_relocs(base + ".obj").get(name)
        d, r2o, ib = original(folder)
        off = r2o(va - ib)
        st, ours, theirs, first = C.compare(name, instrs, d, off, relocs, True)
        if st.startswith("MATCH") and (want_size is None or len(ours) == want_size):
            return "MATCH", "0", ""
        diff_lines = diff_text(ours, relocs, d[off:off + max(want_size or 0, len(ours)) + 8], want_size)
        a = bytes(x for x in ours); b = d[off:off + max(len(ours), 1)]
        import difflib
        sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
        nd = max(len(a), len(b)) - sum(m.size for m in sm.get_matching_blocks())
        note = f"first difference at +{first:#x}" if first is not None else f"size differs ({len(ours)} vs {want_size} bytes)"
        return "MISMATCH", str(nd), note + "\n" + diff_lines
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


# ------------------------------------------------------------------ the trial
def sample(n, min_size, max_size, seed):
    rows = [r for r in csv.DictReader(open(os.path.join(NOTES, "verified_functions.csv"), encoding="utf-8", errors="replace"))
            if r["status"] == "MATCH" and r["tier"] == "readable" and not r["name"].startswith(("??_E", "??_G", "??_7", "??_R"))]
    random.Random(seed).shuffle(rows)
    per_file, out = {}, []
    sizes = {}
    for r in rows:
        src = r["source"].replace("\\", "/")
        folder = src.split("/")[0]
        stem = os.path.basename(src).split(".")[1] if src.count(".") >= 2 else None
        if not stem or per_file.get(src, 0) >= 3:
            continue
        lst = os.path.join(ROOT, "Results", os.path.basename(src))
        if lst not in sizes:
            sizes[lst] = C.parse_dumpbin(lst) if os.path.exists(lst) else {}
        ins = sizes[lst].get(r["name"])
        size = sum(len(i[0]) for i in ins) if ins else 0
        if not (min_size <= size <= max_size):
            continue
        per_file[src] = per_file.get(src, 0) + 1
        out.append(dict(folder=folder, file=stem, name=r["name"], va=int(r["va"], 16), size=size, listing=lst))
        if len(out) >= n:
            break
    return out


def done_rows():
    try:
        return {r["id"]: r for r in csv.DictReader(open(CSV, encoding="utf-8"))}
    except OSError:
        return {}


def report():
    rows = list(done_rows().values())
    real = [r for r in rows if r["result"] != "SKIPPED"]
    n = len(real)
    pct = lambda k: f"{100.0 * k / n:.0f}%" if n else "-"
    def tally(col):
        c = lambda k: sum(1 for r in real if r[col] == k)
        return c("MATCH"), c("MISMATCH"), c("COMPILE-ERROR"), c("NOT-EMITTED")
    f, l = tally("first_result"), tally("result")
    near = sum(1 for r in real if r["result"] == "MISMATCH" and r["diff_bytes"] and int(r["diff_bytes"]) <= 8)
    secs = [float(r["seconds"]) for r in real if r["seconds"]]
    rounds = [int(r["rounds"]) for r in real if r["result"] == "MATCH" and r["rounds"]]
    L = ["# Draft trial 2 (local model drafts, then corrects itself from compiler errors and diffs)", "",
         f"Written by Tools\\localai\\drafttrial.py on {time.strftime('%Y-%m-%d %H:%M')}. Functions that already match: the",
         "model saw Ghidra's C, the signature, the class header and one matched neighbour, never our source of the target.",
         "A match must also have the original's exact length.", "",
         "| Result | First draft | After corrections |", "|---|---|---|",
         f"| Matches | {f[0]} ({pct(f[0])}) | {l[0]} ({pct(l[0])}) |",
         f"| Compiles, differs | {f[1]} ({pct(f[1])}) | {l[1]} ({pct(l[1])}), of which 8 bytes or fewer: {near} |",
         f"| Does not compile | {f[2]} ({pct(f[2])}) | {l[2]} ({pct(l[2])}) |",
         f"| Function missing from the object | {f[3]} | {l[3]} |",
         f"| **Tested** | **{n}** | |", "",
         f"Skipped (no unique definition, host build does not reproduce the file, no Ghidra entry): "
         f"{sum(1 for r in rows if r['result'] == 'SKIPPED')}  ",
         (f"Average time per function (all rounds): {sum(secs) / len(secs):.0f} s; " if secs else "") +
         (f"rounds needed by the matches: {', '.join(str(rounds.count(k)) + ' in ' + str(k) for k in sorted(set(rounds)))}" if rounds else ""), "",
         "Verdict guide: 35% or more matching after corrections, including functions over 64 bytes = worth wiring into",
         "sessions (drafts run locally before the session writes); under 20% = not worth it.", "",
         "| Size (bytes) | Tested | First draft matched | Matched after corrections |", "|---|---|---|---|"]
    for lo, hi in ((0, 64), (65, 128), (129, 256), (257, 100000)):
        b = [r for r in real if lo <= int(r["size"]) <= hi]
        L.append(f"| {lo}-{hi if hi < 100000 else 'more'} | {len(b)} | {sum(1 for r in b if r['first_result'] == 'MATCH')} | "
                 f"{sum(1 for r in b if r['result'] == 'MATCH')} |")
    open(REPORT, "w", encoding="utf-8").write("\n".join(L) + "\n")
    print("\n".join(L[6:13]))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--n", type=int, default=60)
    ap.add_argument("--min-size", type=int, default=24); ap.add_argument("--max-size", type=int, default=300)
    ap.add_argument("--seed", type=int, default=12)
    ap.add_argument("--url", default="http://127.0.0.1:8080")
    ap.add_argument("--rounds", type=int, default=4, help="drafts per function: the first, then corrections from the compiler's errors or the diff")
    ap.add_argument("--report", action="store_true")
    a = ap.parse_args()
    if a.report:
        report(); return
    cfg = HB.load_config(); env = HB.environment(cfg)
    os.makedirs(DRAFTS, exist_ok=True)
    done = done_rows()
    new = not os.path.exists(CSV)
    out = open(CSV, "a", newline="", encoding="utf-8")
    w = csv.DictWriter(out, COLS)
    if new: w.writeheader()
    control = {}
    targets = sample(a.n, a.min_size, a.max_size, a.seed)
    print(f"{len(targets)} functions sampled; {len(done)} already done")
    for k, t in enumerate(targets, 1):
        ident = hashlib.sha1(t["name"].encode()).hexdigest()[:10]
        if ident in done:
            continue
        row = dict(id=ident, folder=t["folder"], file=t["file"], name=t["name"], va=f"{t['va']:#x}", size=t["size"],
                   first_result="SKIPPED", result="SKIPPED", rounds="", diff_bytes="", seconds="", note="")
        def skip(why):
            row["note"] = why; w.writerow(row); out.flush(); print(f"[{k}/{len(targets)}] skip {T.pretty(t['name'])}: {why}")
        cpp = os.path.join(ROOT, "Src", t["folder"], t["file"] + ".cpp")
        if not os.path.exists(cpp):
            skip("no source file"); continue
        text = open(cpp, encoding="latin1").read()
        lines = text.split("\n")
        defs = definitions(lines)
        d = find_def(defs, t["name"])
        if not d:
            skip("definition not found or overloaded"); continue
        key = (t["folder"], t["file"])
        if key not in control:                       # the host build must reproduce our real source first
            control[key] = build_and_compare(cfg, env, t["folder"], text, t["file"], t["name"], t["va"], t["size"])[0] == "MATCH"
        if not control[key]:
            skip("host build does not reproduce this file"); continue
        cfile = PR.c_file_for(t["folder"])
        g = PR.index(cfile).get(t["va"]) if cfile else None
        if not g:
            skip("no Ghidra entry"); continue
        with open(cfile, encoding="latin1") as fh:
            ghidra = "".join(ln for n, ln in enumerate(fh, 1) if g[0] <= n <= min(g[1], g[0] + 160))
        others = [x for x in defs if x != d and 3 <= x[1] - x[0] <= 40]
        nb = min(others, key=lambda x: abs(x[0] - d[0])) if others else None
        neighbour = "\n".join(lines[nb[0] - 1:nb[1]]) if nb else "(none)"
        hname, header = header_for(t["name"])
        prompt = PROMPT.format(signature=d[2].strip(), header_name=hname, header=header, neighbour=neighbour,
                               gname=g[2], ghidra=ghidra[:12000])
        t0 = time.time()
        convo, res, nd, note, first, rounds, ok = prompt, None, "", "", None, 0, True
        for rounds in range(1, a.rounds + 1):
            try:
                draft = ask(a.url, convo)
            except Exception as ex:
                print(f"model server not answering ({ex}) - start start_local_ai.bat, then run this again (it resumes)")
                ok = False; break
            with open(os.path.join(DRAFTS, ident + ".cpp"), "a", encoding="utf-8") as fh:
                fh.write(f"// {t['name']}  round {rounds}\n{draft}\n\n")
            trial = "\n".join(lines[:d[0] - 1] + draft.split("\n") + lines[d[1]:])
            res, nd, note = build_and_compare(cfg, env, t["folder"], trial, t["file"], t["name"], t["va"], t["size"])
            first = first or res
            if res == "MATCH":
                break
            feedback = ("It does not compile. The compiler said:\n" + note) if res == "COMPILE-ERROR" else \
                       ("The function is missing from the object: keep the exact signature line." if res == "NOT-EMITTED" else
                        "It compiles, but the machine code differs from the original. Aligned instructions ('-' only in "
                        "yours, '+' only in the original; ADDR = an address):\n" + note.split("\n", 1)[-1] +
                        "\nChange the C++ so it compiles to the original: order of operations, which value is computed "
                        "or tested first, types, conditions, temporaries.")
            convo = (prompt + "\n\n=== YOUR PREVIOUS DRAFT ===\n```cpp\n" + draft + "\n```\n\n" + feedback +
                     "\n\nWrite the corrected function. Output ONLY the function definition in one ```cpp block.")
        if not ok:
            break
        row.update(first_result=first, result=res, rounds=rounds, diff_bytes=nd, note=note.split("\n")[0][:160],
                   seconds=f"{time.time() - t0:.0f}")
        w.writerow(row); out.flush()
        print(f"[{k}/{len(targets)}] {res:13} after {rounds} round(s)  {t['size']:4} bytes  {T.pretty(t['name'])}  "
              f"{note.splitlines()[0] if note else ''}")
    out.close()
    report()


if __name__ == "__main__":
    main()
