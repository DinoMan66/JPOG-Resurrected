#!/usr/bin/env python3
"""
mismatch.py - mismatch sessions: group the open mismatches by the SHAPE of their difference, show aligned diffs,
and let the local model pre-read them.

    python -I Tools/mismatch.py groups                 Notes/MISMATCH_GROUPS.md + Notes/mismatch_groups.csv
    python -I Tools/mismatch.py groups --folder SimJP  only one folder (DLL)
    python -I Tools/mismatch.py diff AFoodDispComp::GetCurrentFoodCost   aligned diff, ours | original
    python -I Tools/mismatch.py digest --group 3 --top 12      queue local-model digests for group 3
    python -I Tools/mismatch.py digest --top 12                ...for the first members of the largest groups
    python -I Tools/mismatch.py collect                Tools/localai/out/MISMATCH_DIGESTS.md from the answers

Inputs: Notes/verified_functions.csv (written by the anti-cheat: address and source of every MISMATCH),
Notes/attempts.csv (verdict.py: status, category, attempts), Results/<Folder>.<File>.txt + .rel (the build),
Original/SimJP.exe and Original/DLLS/<Folder>_inst.dll, decompiled/*.c (only for function sizes).

GROUPS. Two functions are in the same group when their FIRST difference has the same category (triage_lib's
classifier, as in attempts.csv) and the same instruction shapes on both sides (registers -> R, numbers -> N).
Functions in one group almost always differ for the same source-level reason: fix the smallest member (the
group's representative), then apply the same change to the others and score them in one build. A group whose
representative has had its budget (2 real attempts) is a wall: write it up for Opus, don't try siblings.

DIGESTS. The local model gets the aligned diff, our source of the function and the project's matching leads, and
answers: where the first difference is, which lead fits (citing the note), and one concrete source change to try.
The answer is a LEAD, never evidence: only the compiler and verdict.py decide. Digests are queued as
Tools/queue/ask_mm_<id>.json for watch_ai.py; answers land in Tools/localai/out/mm_<id>.md.
"""
import argparse, collections, csv, difflib, glob, hashlib, json, os, re, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
_saved = sys.path[:]                           # Tools/dis.py would shadow the standard 'dis' that capstone needs:
sys.path = [p for p in sys.path if os.path.abspath(p or ".") != HERE]     # load the real one (and capstone) first
for _m in ("inspect", "dis", "capstone"):
    try: __import__(_m)
    except Exception: pass
sys.path = _saved
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import compare as C                            # noqa: E402  (protected; read-only use)
import triage_lib as T                         # noqa: E402

NOTES = os.path.join(ROOT, "Notes")
QUEUE = os.path.join(HERE, "queue")
OUT = os.path.join(HERE, "localai", "out")
MMDIR = os.path.join(OUT, "mm")
MARK = re.compile(r"^// ==== ([0-9a-fA-F]{8})  (.+?)  \(size (\d+) bytes\)")
ADDR = re.compile(r"0x[0-9a-f]{5,8}\b")


# ------------------------------------------------------------------ inputs
def binary_for(folder):
    if folder.lower() == "simjp":
        p = os.path.join(ROOT, "Original", "SimJP.exe")
    else:
        p = os.path.join(ROOT, "Original", "DLLS", folder + "_inst.dll")
    return p if os.path.exists(p) else None


_bins = {}
def load_binary(folder):
    if folder not in _bins:
        p = binary_for(folder)
        if not p:
            _bins[folder] = None
        else:
            d, r2o, exports, code = C.load_dll(p)
            pe = struct.unpack_from("<I", d, 0x3c)[0]
            _bins[folder] = (d, r2o, struct.unpack_from("<I", d, pe + 0x34)[0])
    return _bins[folder]


_sizes = {}
def ghidra_size(folder, va):
    if folder not in _sizes:
        s = {}
        for p in glob.glob(os.path.join(ROOT, "decompiled", "*.c")):
            b = os.path.basename(p).replace("_inst", "").split(".")[0]
            if b.lower() == folder.lower():
                with open(p, encoding="latin1") as f:
                    for ln in f:
                        if ln.startswith("// ===="):
                            m = MARK.match(ln)
                            if m: s[int(m.group(1), 16)] = int(m.group(3))
        _sizes[folder] = s
    return _sizes[folder].get(va)


_dumps, _rels = {}, {}
def ours_for(source, name):
    """our instructions and relocated offsets, from Results/<Folder>.<File>.txt (+ .rel)"""
    base = os.path.join(ROOT, "Results", os.path.basename(source.replace("\\", "/")))
    if base not in _dumps:
        _dumps[base] = C.parse_dumpbin(base) if os.path.exists(base) else {}
        _rels[base] = C.obj_relocs(os.path.splitext(base)[0] + ".obj")
    ins = _dumps[base].get(name)
    if not ins:
        return None, None
    return b"".join(i[0] for i in ins), _rels[base].get(name, set())


def mismatches(folder=None, statuses=("open", "limited", "")):
    att = {}
    try:
        for r in csv.DictReader(open(os.path.join(NOTES, "attempts.csv"), encoding="utf-8", errors="replace")):
            att[r["name"]] = r
    except OSError:
        pass
    out = []
    for r in csv.DictReader(open(os.path.join(NOTES, "verified_functions.csv"), encoding="utf-8", errors="replace")):
        if r["status"] != "MISMATCH" or r["note"].startswith("relocation target"):
            continue                                         # wrong targets are a different job (CLAUDE.md "Referent")
        src = r["source"].replace("\\", "/")
        fold = src.split("/")[0]
        if folder and fold.lower() != folder.lower():
            continue
        a = att.get(r["name"], {})
        if a.get("status", "") not in statuses:
            continue
        out.append(dict(name=r["name"], va=int(r["va"], 16), source=src, folder=fold,
                        status=a.get("status", ""), category=a.get("category", ""), attempts=a.get("attempts", "0")))
    return out


# ------------------------------------------------------------------ the diff
def text_of(ins, relocs, start):
    """normalised text; relocated operands and image addresses become ADDR so they never count as differences"""
    a, b, t = ins
    t = T.norm(t)
    if any(start + a <= r < start + a + len(b) or a <= r < a + len(b) for r in relocs):
        t = re.sub(r"0x[0-9a-f]+|\b0\b", "ADDR", t)
    return ADDR.sub("ADDR", t)


def function_pair(f):
    ours, relocs = ours_for(f["source"], f["name"])
    binf = load_binary(f["folder"])
    if ours is None or binf is None:
        return None
    d, r2o, base = binf
    off = r2o(f["va"] - base)
    if off is None:
        return None
    size = ghidra_size(f["folder"], f["va"]) or len(ours)
    theirs = d[off:off + max(size, 1)]
    oi = T.disasm(ours, 0)
    gi = T.disasm(theirs, 0)
    ot = [text_of(x, relocs, 0) for x in oi]
    gt = [ADDR.sub("ADDR", T.norm(x[2])) for x in gi]
    return oi, gi, ot, gt, len(ours), len(theirs)


def first_diff(ot, gt):
    k = next((i for i in range(min(len(ot), len(gt))) if ot[i] != gt[i]), min(len(ot), len(gt)))
    return k


def fingerprint(f):
    pair = function_pair(f)
    if not pair:
        return None
    oi, gi, ot, gt, no, ng = pair
    k = first_diff(ot, gt)
    cat, why = T.classify(oi[k:k + 8], gi[k:k + 8], k)
    # register choices are the point of regalloc/sched groups, so keep registers there (numbers still -> N)
    shape = (lambda s: re.sub(r"0x[0-9a-f]+|\b\d+\b", "N", T.norm(s))) if cat in ("regalloc", "sched", "shrink-wrap") \
        else T.skeleton
    so = shape(oi[k][2]) if k < len(oi) else "(end)"
    sg = shape(gi[k][2]) if k < len(gi) else "(end)"
    where = "prologue" if k <= 4 else ("epilogue" if k >= len(gi) - 4 else "body")
    size = "same size" if no == ng else ("ours longer" if no > ng else "ours shorter")
    key = f"{cat} | {where} | {so}  <>  {sg} | {size}"
    return dict(key=key, cat=cat, why=why, index=k, size=ng, ours_size=no)


def aligned(ot, gt, oi, gi, context=3, limit=60):
    """compact aligned diff: long equal runs collapsed, '-' = ours only, '+' = original only"""
    sm = difflib.SequenceMatcher(None, ot, gt, autojunk=False)
    ops = sm.get_opcodes()
    lines = []
    for n_op, (tag, i1, i2, j1, j2) in enumerate(ops):
        if tag == "equal":
            keep_head = context if n_op > 0 else 0                 # after a difference
            keep_tail = context if n_op < len(ops) - 1 else 0      # before the next difference
            if i2 - i1 > keep_head + keep_tail + 1:
                lines += [f"   {oi[i][0]:4x}  {ot[i]}" for i in range(i1, i1 + keep_head)]
                lines.append(f"   ... {i2 - i1 - keep_head - keep_tail} identical instructions ...")
                lines += [f"   {oi[i][0]:4x}  {ot[i]}" for i in range(i2 - keep_tail, i2)]
            else:
                lines += [f"   {oi[i][0]:4x}  {ot[i]}" for i in range(i1, i2)]
            continue
        lines += [f" - {oi[i][0]:4x}  {ot[i]}" for i in range(i1, i2)]
        lines += [f" + {gi[j][0]:4x}  {gt[j]}" for j in range(j1, j2)]
        if len(lines) > limit:
            lines.append("   ... (diff cut)")
            break
    return lines


# ------------------------------------------------------------------ commands
def cmd_groups(a):
    fs = mismatches(a.folder, tuple(a.status.split(",")))
    groups = collections.OrderedDict()
    skipped = 0
    for i, f in enumerate(fs):
        fp = fingerprint(f)
        if not fp:
            skipped += 1; continue
        f.update(fp)
        groups.setdefault(fp["key"], []).append(f)
        if a.progress and i % 200 == 0:
            print(f"  {i}/{len(fs)}", file=sys.stderr)
    order = sorted(groups.values(), key=lambda g: (-len(g), min(x["size"] for x in g)))
    rows, L = [], ["# Mismatch groups", "",
                   "Written by Tools/mismatch.py groups. Functions in one group have the same first difference (category and",
                   "instruction shapes): usually ONE source-level cause. Fix the representative (smallest member, first in the",
                   "list), then apply the same change to the others and score them in one build. Record the result in the",
                   "group's line in Notes/MATCHING_NOTES.md when it works for the group.", "",
                   f"{sum(len(g) for g in order)} mismatching functions in {len(order)} groups"
                   f"{f' ({skipped} skipped: no build listing or binary)' if skipped else ''}.", ""]
    for gi, g in enumerate(order, 1):
        g.sort(key=lambda x: (x["size"], x["name"]))
        rep = g[0]
        L += [f"## Group {gi}: {len(g)} functions - {rep['cat']}", "",
              f"`{rep['key']}`  ", f"Classifier: {rep['why']}", "",
              "| # | Function | Size | Diff at | Attempts | Status | Source |", "|---|---|---|---|---|---|---|"]
        for n, f in enumerate(g[:a.show], 1):
            L.append(f"| {n} | `{T.pretty(f['name'])}` | {f['size']} | insn {f['index']} | {f['attempts']} | "
                     f"{f['status'] or '-'} | {f['source']} |")
        if len(g) > a.show:
            L.append(f"| | ... {len(g) - a.show} more in Notes/mismatch_groups.csv | | | | | |")
        L.append("")
        for f in g:
            rows.append(dict(group=gi, name=f["name"], va=f"{f['va']:#x}", folder=f["folder"], size=f["size"],
                             category=f["cat"], index=f["index"], attempts=f["attempts"], status=f["status"],
                             source=f["source"], key=f["key"]))
    open(os.path.join(NOTES, "MISMATCH_GROUPS.md"), "w", encoding="utf-8").write("\n".join(L) + "\n")
    with open(os.path.join(NOTES, "mismatch_groups.csv"), "w", newline="", encoding="utf-8") as fh:
        w = csv.DictWriter(fh, ["group", "name", "va", "folder", "size", "category", "index", "attempts", "status",
                                "source", "key"])
        w.writeheader(); w.writerows(rows)
    print(f"{sum(len(g) for g in order)} mismatches in {len(order)} groups -> Notes/MISMATCH_GROUPS.md")
    for gi, g in enumerate(order[:15], 1):
        print(f"  group {gi:3}: {len(g):4} x  {g[0]['key'][:110]}")


def find(name_part):
    w = name_part.lower()
    fs = mismatches(statuses=("open", "limited", "", "needs-human"))
    hit = [f for f in fs if T.pretty(f["name"]).lower() == w or f["name"].lower() == w]
    return hit or [f for f in fs if w in T.pretty(f["name"]).lower() or w in f["name"].lower()]


def diff_text(f):
    pair = function_pair(f)
    if not pair:
        return None
    oi, gi, ot, gt, no, ng = pair
    head = [f"{T.pretty(f['name'])}  ({f['name']})", f"{f['folder']} {f['va']:#x}, ours {no} bytes, original {ng} bytes, "
            f"source {f['source']}", "'-' = only in ours, '+' = only in the original; ADDR = an address the linker fills in", ""]
    return "\n".join(head + aligned(ot, gt, oi, gi))


def cmd_diff(a):
    hits = find(a.name)
    if not hits:
        sys.exit(f"{a.name}: not among the mismatches in Notes/verified_functions.csv")
    for f in hits[:3]:
        print(diff_text(f) or f"{f['name']}: no build listing or binary"); print()


LEADS_Q = ("You are helping someone make a C++ function compile (Intel C++ 5.0.1, /O2) to exactly the same machine code "
           "as the original. The first file is the aligned diff of the function ('-' lines are only in OUR build, '+' "
           "lines only in the ORIGINAL), then our current source of it, then the project's notes on what source "
           "changes fix which differences. Answer in this form: 1) FIRST DIFFERENCE: the instruction pair and what it "
           "means (register choice, order, a missing/extra instruction, a stack slot, a branch...). 2) LEAD: the note "
           "that fits best, quoted by its heading, or 'none fits'. 3) TRY: ONE concrete change to our source, written "
           "as the changed line(s) of C++. 4) CONFIDENCE: low/medium/high. Do not invent notes; do not rewrite the "
           "whole function.")


def leads_file():
    """a compact copy of MATCHING_NOTES.md + FROM_ZOO.md: every heading with its first lines (fits the model's window)"""
    os.makedirs(MMDIR, exist_ok=True)
    out = os.path.join(MMDIR, "LEADS.txt")
    L = []
    for name in ("MATCHING_NOTES.md", "FROM_ZOO.md"):
        p = os.path.join(NOTES, name)
        if not os.path.exists(p):
            continue
        lines = open(p, encoding="utf-8", errors="replace").read().splitlines()
        i = 0
        while i < len(lines):
            ln = lines[i]
            if ln.startswith("#"):
                L.append(f"[{name}] {ln.strip()}")         # headings: no body (their items follow)
            elif re.match(r"^\s*(\d+\.|-)\s+\*\*", ln):      # a lead: "1. **...**" or "- **...**"
                L.append(f"[{name}]   {ln.strip()[:220]}")
                body = [x.strip() for x in lines[i + 1:i + 3] if x.strip().startswith(("", )) and x.startswith("   ")]
                L += ["      " + x[:200] for x in body[:2]]
            i += 1
    text = "\n".join(L)[:9000]
    open(out, "w", encoding="utf-8").write(text + "\n")
    return out


def source_spec(f):
    """our source of the function: the .cpp line range of its definition (best effort)"""
    folder, file = f["source"].split("/")[-1].split(".")[0:2]
    p = os.path.join(ROOT, "Src", folder, file + ".cpp")
    if not os.path.exists(p):
        return None
    pretty = T.pretty(f["name"])
    short = pretty.split("::")[-1].split("(")[0]
    cls = pretty.split("::")[-2] if "::" in pretty else ""
    lines = open(p, encoding="latin1").read().splitlines()
    pat = re.compile((re.escape(cls) + r"\s*::\s*" if cls else r"\b") + re.escape(short) + r"\s*\(")
    for n, ln in enumerate(lines, 1):
        if pat.search(ln) and not ln.rstrip().endswith(";"):
            depth, end, started = 0, n, False
            for m in range(n - 1, min(len(lines), n + 300)):
                depth += lines[m].count("{") - lines[m].count("}")
                started = started or "{" in lines[m]
                if started and depth <= 0:
                    end = m + 1; break
            return f"Src/{folder}/{file}.cpp:{max(1, n - 2)}-{end}"
    return None


def ident(f):
    return "mm_" + hashlib.sha1(f["name"].encode()).hexdigest()[:10]


def cmd_digest(a):
    try:
        rows = list(csv.DictReader(open(os.path.join(NOTES, "mismatch_groups.csv"), encoding="utf-8")))
    except OSError:
        sys.exit("run  mismatch.py groups  first")
    if a.group:
        rows = [r for r in rows if r["group"] == str(a.group)]
    else:                                     # the representative (first members) of the largest groups first
        by = collections.OrderedDict()
        for r in rows:
            by.setdefault(r["group"], []).append(r)
        rows = [m for g in by.values() for m in g[:a.per_group]]
    os.makedirs(QUEUE, exist_ok=True); os.makedirs(MMDIR, exist_ok=True)
    leads = os.path.relpath(leads_file(), ROOT).replace("\\", "/")
    fs = {f["name"]: f for f in mismatches(statuses=("open", "limited", "", "needs-human"))}
    queued = 0
    for r in rows:
        if queued >= a.top:
            break
        f = fs.get(r["name"])
        if not f:
            continue
        idn = ident(f)
        if os.path.exists(os.path.join(OUT, idn + ".md")) and not a.again:
            continue
        txt = diff_text(f)
        if not txt:
            continue
        dpath = os.path.join(MMDIR, idn + ".diff.txt")
        open(dpath, "w", encoding="utf-8").write(f"GROUP {r['group']}: {r['key']}\n\n" + txt + "\n")
        files = [os.path.relpath(dpath, ROOT).replace("\\", "/")]
        src = source_spec(f)
        if src:
            files.append(src)
        files.append(leads)
        job = {"id": idn, "question": f"FUNCTION: {T.pretty(f['name'])}. " + LEADS_Q, "files": files, "max_words": 220}
        json.dump(job, open(os.path.join(QUEUE, f"ask_{idn}.json"), "w", encoding="utf-8"), indent=1)
        queued += 1
    print(f"queued {queued} digest(s) in Tools/queue (answers: Tools/localai/out/mm_*.md; then  mismatch.py collect)")


def cmd_collect(a):
    try:
        rows = list(csv.DictReader(open(os.path.join(NOTES, "mismatch_groups.csv"), encoding="utf-8")))
    except OSError:
        sys.exit("run  mismatch.py groups  first")
    L = ["# Mismatch digests (local model)", "",
         "LEADS, not evidence: the compiler and verdict.py decide. Read the digest before opening the diff; when its",
         "TRY was right or wrong, note it in the group's line of Notes/MATCHING_NOTES.md.", ""]
    n = 0
    cur = None
    for r in rows:
        p = os.path.join(OUT, "mm_" + hashlib.sha1(r["name"].encode()).hexdigest()[:10] + ".md")
        if not os.path.exists(p):
            continue
        if r["group"] != cur:
            cur = r["group"]; L += [f"## Group {cur}", f"`{r['key']}`", ""]
        body = open(p, encoding="utf-8", errors="replace").read().strip()
        L += [f"### {T.pretty(r['name'])}  ({r['folder']} {r['va']}, {r['size']} bytes)", "", body, ""]
        n += 1
    out = os.path.join(OUT, "MISMATCH_DIGESTS.md")
    open(out, "w", encoding="utf-8").write("\n".join(L) + "\n")
    print(f"{n} digest(s) -> {os.path.relpath(out, ROOT)}")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    g = sub.add_parser("groups"); g.add_argument("--folder"); g.add_argument("--status", default="open,limited,")
    g.add_argument("--show", type=int, default=12); g.add_argument("--progress", action="store_true")
    d = sub.add_parser("diff"); d.add_argument("name")
    q = sub.add_parser("digest"); q.add_argument("--group", type=int); q.add_argument("--top", type=int, default=12)
    q.add_argument("--per-group", type=int, default=1); q.add_argument("--again", action="store_true")
    sub.add_parser("collect")
    a = ap.parse_args()
    {"groups": cmd_groups, "diff": cmd_diff, "digest": cmd_digest, "collect": cmd_collect}[a.cmd](a)


if __name__ == "__main__":
    main()
