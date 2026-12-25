#!/usr/bin/env python3
"""
mismatch.py - mismatch sessions: find out WHAT differs in the functions that do not match, group them by it, show
aligned diffs, and let the local model pre-read them.

    python -I Tools/mismatch.py groups                 Notes/MISMATCH_GROUPS.md + Notes/mismatch_groups.csv
    python -I Tools/mismatch.py groups --folder SimJP  only one folder (DLL)
    python -I Tools/mismatch.py diff AFoodDispComp::GetCurrentFoodCost   aligned diff, ours | original
    python -I Tools/mismatch.py recheck                Notes/SECOND_LOOK.md: functions filed as compiler-limited whose
                                                       calls or structure still differ from the original
    python -I Tools/mismatch.py digest --group 3 --top 12      queue local-model digests for group 3
    python -I Tools/mismatch.py digest --top 12                ...for the first members of the largest groups
    python -I Tools/mismatch.py collect                Tools/localai/out/MISMATCH_DIGESTS.md from the answers

Inputs: Notes/verified_functions.csv (written by the anti-cheat: address and source of every MISMATCH),
Notes/attempts.csv (verdict.py: status, category, attempts), Results/<Folder>.<File>.txt + .rel (the build),
Original/SimJP.exe and Original/DLLS/<Folder>_inst.dll, decompiled/*.c (only for function sizes).

DIAGNOSIS. The first differing instruction misleads: one missing call changes every register after it, and the function
then looks like a register problem (CLAUDE.md, lesson 7). So these questions are asked in order; the first yes decides:
    calls       does one side call a function or import that the other does not? Usually an inline boundary: the callee
                (its body, or whether it is inline) is wrong, not this function
    (then all registers get one name, and the first difference that is left is classified as in triage_lib)
    branch, stack, inline, outlined, shrink-wrap, fp, source      the structure differs: a source difference
    sched       the whole function has the same instructions in another order
    regalloc    nothing but registers differs: usually another spelling of the same logic (lesson 14), sometimes the compiler
    encoding    the same instructions, encoded in another way
"Structure" = how many instructions differ when all registers have one name; 0 = only registers. This is an analysis
aid: verdict.py keeps its own categories, and nothing here changes a status, a budget or a count.
"-Op?" marks SimJP functions whose original shows signs of the deferred -Op option (Notes/DEFERRED_DECISIONS.md).

GROUPS. Two functions are in one group when they have the same diagnosis and the same shapes at that difference (for
`calls`: the same function is missing or added). They usually share one cause: fix the smallest member (the group's
representative), then apply the same change to the others and score them in one build. A group whose representative
has had its budget (2 real attempts) is a wall: write it up for Opus, don't try siblings.

DIGESTS. The local model gets the aligned diff, our source of the function and the project's matching leads, and
answers: where the first difference is, which lead fits (citing the note), and one concrete source change to try.
The answer is a LEAD, never evidence: only the compiler and verdict.py decide. Digests are queued as
Tools/queue/ask_mm_<id>.json for watch_ai.py; answers land in Tools/localai/out/mm_<id>.md.
"""
import argparse, bisect, collections, csv, difflib, glob, hashlib, json, os, re, struct, sys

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
import symcheck as SC                          # noqa: E402  (protected; read-only use)

NOTES = os.path.join(ROOT, "Notes")
QUEUE = os.path.join(HERE, "queue")
OUT = os.path.join(HERE, "localai", "out")
MMDIR = os.path.join(OUT, "mm")
MARK = re.compile(r"^// ==== ([0-9a-fA-F]{8})  (.+?)  \(size (\d+) bytes\)")


# ------------------------------------------------------------------ inputs
def binary_for(folder):
    if folder.lower() == "simjp":
        p = os.path.join(ROOT, "Original", "SimJP.exe")
    else:
        p = os.path.join(ROOT, "Original", "DLLS", folder + "_inst.dll")
        if not os.path.exists(p):                # some DLLs sit in a subfolder (Original\DLLS\D3D\...)
            hits = glob.glob(os.path.join(ROOT, "Original", "DLLS", "**", folder + "_inst.dll"), recursive=True)
            p = hits[0] if hits else p
    return p if os.path.exists(p) else None


_sizes, _names = {}, {}
def ghidra_size(folder, va):
    if folder not in _sizes:
        s, names = {}, {}
        for p in glob.glob(os.path.join(ROOT, "decompiled", "*.c")):
            b = os.path.basename(p).replace("_inst", "").split(".")[0]
            if b.lower() == folder.lower():
                with open(p, encoding="latin1") as f:
                    for ln in f:
                        if ln.startswith("// ===="):
                            m = MARK.match(ln)
                            if m:
                                s[int(m.group(1), 16)] = int(m.group(3))
                                names[int(m.group(1), 16)] = m.group(2)
        _sizes[folder], _names[folder] = s, names
    return _sizes[folder].get(va)


_dumps, _rels = {}, {}
def relocs_of(base):
    rel = os.path.splitext(base)[0] + ".rel"
    return SC.jpog_relocs(rel) if os.path.exists(rel) else {}


def ours_for(source, name):
    """our instructions and relocations [(offset, type, addend, symbol)], from Results/<Folder>.<File>.txt (+ .rel)"""
    base = os.path.join(ROOT, "Results", os.path.basename(source.replace("\\", "/")))
    if base not in _dumps:
        _dumps[base] = C.parse_dumpbin(base) if os.path.exists(base) else {}
        _rels[base] = relocs_of(base)
    ins = _dumps[base].get(name)
    if not ins:                                  # moved to another file of the same folder (e.g. a <File>Calls.cpp split)
        folder = os.path.basename(base).split(".")[0]
        for other in sorted(glob.glob(os.path.join(ROOT, "Results", folder + ".*.txt"))):
            if other.endswith(".compile.txt") or other == base:
                continue
            if other not in _dumps:
                _dumps[other] = C.parse_dumpbin(other)
                _rels[other] = relocs_of(other)
            if name in _dumps[other]:
                base, ins = other, _dumps[other][name]
                break
    if not ins:
        return None, None
    return b"".join(i[0] for i in ins), _rels[base].get(name, [])


def mismatches(folder=None, statuses=("open", "limited", "")):
    att = {}
    try:
        for r in csv.DictReader(open(os.path.join(NOTES, "attempts.csv"), encoding="utf-8", errors="replace")):
            att[(r["module"].rsplit(".", 1)[0].lower(), r["name"])] = r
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
        a = att.get((fold.lower(), r["name"]), {})
        if a.get("status", "") not in statuses:
            continue
        out.append(dict(name=r["name"], va=int(r["va"], 16), source=src, folder=fold,
                        status=a.get("status", ""), category=a.get("category", ""), attempts=a.get("attempts", "0")))
    return out


# ------------------------------------------------------------------ the original's side
FILLER = re.compile(r"^(int3|nop.*|xchg ax,ax|lea (e\w\w),(dword )?\[(\2|\2\*1|\2\+eiz\*1)(\+0x0)?\]|mov (e\w\w),\6)$")


def is_filler(ins):
    """padding that aligns loops and functions: it does nothing, so it is never the difference"""
    return FILLER.match(T.norm(ins[2]).replace(", ", ",")) is not None


def trimmed(ins):
    n = len(ins)
    while n and is_filler(ins[n - 1]):
        n -= 1
    return ins[:n]


class Original:
    """one original binary: addresses of names, names of addresses, imports, and where a function ends"""
    def __init__(self, folder):
        self.folder = folder
        self.pe = SC.PEInfo(binary_for(folder))
        pats, path = [], os.path.join(NOTES, folder + ".map")
        if os.path.exists(path):
            for ln in open(path, errors="replace"):
                ln = ln.split("#", 1)[0].strip()
                if "=" in ln:
                    k, v = ln.rsplit("=", 1)
                    v = int(v.strip(), 0)
                    pats.append((k.strip(), v if v >= self.pe.base else v + self.pe.base))
        self.res = SC.Resolver(self.pe, pats)
        ghidra_size(folder, 0)
        self.known = {}
        for k, v in pats + list(self.pe.exports.items()):
            self.known.setdefault(v, T.pretty(k))
        self.starts = sorted(set(_sizes[folder]) | set(self.pe.exports.values()))
        self.imports = {va: n for va, (_, n) in list(self.pe.shadow_imports().items()) + list(self.pe.imports.items())}
        self.fill = struct.pack("<I", self.pe.base + 0x1000)       # an address, for fields only the linker fills in

    def is_address(self, v):
        return self.pe.base + 0x1000 <= v < self.pe.base + self.pe.size

    def name(self, va):
        return self.known.get(va) or _names[self.folder].get(va) or f"{va:#x}"

    def import_at(self, v):
        """the import whose slot v is; '' for a SafeDisc stub, whose import nobody knows; None: no import"""
        if v in self.imports:
            return self.imports[v]
        return "" if self.pe.section_of(v).startswith((".cms", "PSGSFD")) else None

    def code(self, va):
        """the instructions of the function at va. Ghidra's size leaves out filler inside a function, so the end is found
        by following the branches, never past the next known function"""
        i = bisect.bisect_right(self.starts, va)
        limit = min((self.starts[i] if i < len(self.starts) else va + 0x8000) - va, 0x8000)
        ins = T.disasm(self.pe.read(va, limit), va)
        at = {a: n for n, (a, _, _) in enumerate(ins)}
        end, todo, seen = va + min(ghidra_size(self.folder, va) or 0, limit), [va], set()
        while todo:
            n = at.get(todo.pop())
            while n is not None and n < len(ins) and n not in seen:
                seen.add(n)
                a, b, t = ins[n]
                end = max(end, a + len(b))
                to, m = target_of(t), T.mnem(t)
                if to is not None and m != "call" and to in at:
                    todo.append(to)
                if m.startswith("ret") or m == "jmp":
                    break
                n += 1
        return trimmed([x for x in ins if x[0] < end])


_originals = {}
def original(folder):
    if folder not in _originals:
        _originals[folder] = Original(folder) if binary_for(folder) else None
    return _originals[folder]


# ------------------------------------------------------------------ the diff
BRANCH = re.compile(r"^(call|jmp|j[a-z]+|loop\w*) (0x[0-9a-f]+)$")
WIDE = re.compile(r"\b(e[abcd]x|e[sd]i|ebp)\b")
SHORT = re.compile(r"\b([abcd]x|[sd]i|bp)\b")
BYTE = re.compile(r"\b([abcd][lh])\b")
TWICE = re.compile(r"^(add|adc|sub|sbb|and|or|xor|cmp|test|imul) (e?\w\w),\2$")          # these read both operands
SCALED = re.compile(r"\[(e\w\w)\+\1(?=[*+\]])")

# index: first difference that matters; structure: instructions that differ with the registers renamed; missing / extra:
# callees only the original / only ours has; op: signs of -Op in the original
Diff = collections.namedtuple("Diff", "oi gi ot gt cat why index structure missing extra ours_size size op")


def target_of(text):
    m = BRANCH.match(T.norm(text))
    return int(m.group(2), 16) if m else None


def one_register(key):
    """every register of one width under one name (esp stays: it is not the allocator's choice). One register used twice
    (xor eax,eax; test al,al; [eax+eax*2]) is logic, so that stays visible"""
    key = SCALED.sub(r"[\1+SAME", TWICE.sub(r"\1 \2,SAME", key))
    return BYTE.sub("R8", SHORT.sub("R16", WIDE.sub("R", key)))


def keys(ins, start, end, is_address, relocated=()):
    """texts that compare equal when only an address, or how far a jump inside the function goes, differs"""
    out = []
    for a, b, t in ins:
        t = re.sub(r",\s+", ",", re.sub(r"\[[^\]]*\]", lambda m: m.group(0).replace(" ", ""), T.norm(t)))
        to = target_of(t)
        if to is not None:
            inside = start <= to < end and T.mnem(t) != "call" and not any(a - start <= r < a - start + len(b) for r in relocated)
            out.append(T.mnem(t) + (" LABEL" if inside else " ADDR"))
        else:
            out.append(re.sub(r"0x[0-9a-f]{5,8}", lambda m: "ADDR" if is_address(int(m.group(0), 16)) else m.group(0), t))
    return out


def callees(o, relocs, gi, start, end):
    """-> (only the original calls, only ours calls). Calls through a vtable are not here: the slot is in the instruction.
    A callee of ours without a known address may be any one the original has and ours lacks, so equal numbers are no
    difference; a SafeDisc stub may be any import of ours"""
    ours, our_imports, unknown = set(), set(), set()
    for _, typ, _, sym in relocs:
        if sym.startswith("__imp_"):
            our_imports.add(sym)
        elif typ == SC.TYPE_REL32:
            to = o.res.address(sym)
            ours.add(to) if to is not None else unknown.add(sym)
    theirs, their_imports, stubs = set(), set(), 0

    def thunk(va):
        raw = o.pe.read(va, 6)
        return o.import_at(struct.unpack("<I", raw[2:])[0]) if raw[:2] == b"\xff\x25" else None
    for a, b, t in gi:
        to = target_of(t)
        if to is not None:
            if T.mnem(t) == "call" or (T.mnem(t) == "jmp" and not start <= to < end):
                n = thunk(to)
                if n is None: theirs.add(to)
                elif n: their_imports.add(n)
                else: stubs += 1
            continue
        for h in re.findall(r"0x[0-9a-f]{5,8}", t):
            n = o.import_at(int(h, 16))
            if n: their_imports.add(n)
            elif n == "": stubs += 1
    for to in list(ours):
        n = thunk(to)
        if n:
            ours.discard(to); our_imports.add("__imp_" + n)
    fits = lambda sym, n: n == SC.import_name(sym) or n.split("@")[0].lstrip("_") == SC.import_name(sym)
    lost = {n for n in their_imports if not any(fits(s, n) for s in our_imports | {"__imp_" + u for u in unknown})}
    more = {s for s in our_imports if not any(fits(s, n) for n in their_imports)}
    if stubs:
        more = set()
    unknown = {u for u in unknown if not any(fits("__imp_" + u, n) for n in their_imports)}
    missing, extra = theirs - ours, ours - theirs
    if len(unknown) == len(missing) and not extra:
        missing, unknown = set(), set()
    return (sorted(o.name(x) for x in missing) + sorted(T.pretty(n) for n in lost),
            sorted(o.name(x) for x in extra) + sorted(T.pretty(SC.import_name(s)) for s in more)
            + sorted(T.pretty(u) + " (no known address)" for u in unknown))


def op_signs(texts):
    """how often a function shows what -Op does in SimJP.exe (MATCHING_NOTES): a float stored and read back for no reason,
    fistp dword, fchs; fadd"""
    n = 0
    for i, x in enumerate(texts):
        m = re.match(r"^fstp (dword \[esp[^\]]*\])$", x)
        if m:
            for y in texts[i + 1:i + 5]:
                if re.match(r"^(call|j|ret)", y): break
                if y == "fld " + m.group(1): n += 1; break
        n += x.startswith("fistp dword") or (x == "fchs" and i + 1 < len(texts) and texts[i + 1].startswith("fadd"))
    return n


def jumps(ins, texts):
    """{instruction: the instruction it jumps to} for the jumps inside a function"""
    at = [a for a, _, _ in ins]
    return {i: bisect.bisect_left(at, target_of(ins[i][2])) for i, t in enumerate(texts) if t.endswith(" LABEL")}


def saves(key):
    return key.startswith("push ") and key[5:] in T.CALLEE_SAVED


def first_diff(a, b):
    return next((i for i in range(min(len(a), len(b))) if a[i] != b[i]), min(len(a), len(b)))


def diagnose(f):
    """-> Diff, None when there is no build listing or binary, or "matches" when the bytes are equal by now"""
    if "diff" in f:
        return f["diff"]
    f["diff"] = None
    ours, relocs = ours_for(f["source"], f["name"])
    o = original(f["folder"])
    if ours is None or o is None:
        return None
    raw, masked = bytearray(ours), set()
    for off, typ, _, _ in relocs:
        if typ in (SC.TYPE_REL32, SC.TYPE_DIR32) and off + 4 <= len(raw):
            masked.update(range(off, off + 4))
            if typ == SC.TYPE_DIR32:
                raw[off:off + 4] = o.fill                          # so the text shows an address where the linker puts one
    oi, gi = trimmed(T.disasm(bytes(raw), 0)), o.code(f["va"])
    if not gi:
        return None
    va, no, ng = f["va"], sum(len(b) for _, b, _ in oi), sum(len(b) for _, b, _ in gi)
    theirs = b"".join(b for _, b, _ in gi)
    if no == ng and all(x == y for i, (x, y) in enumerate(zip(bytes(raw), theirs)) if i not in masked):
        f["diff"] = "matches"
        return "matches"
    oi, gi = [x for x in oi if not is_filler(x)], [x for x in gi if not is_filler(x)]
    ot = keys(oi, 0, no, o.is_address, {off for off, typ, _, _ in relocs if typ == SC.TYPE_REL32})
    gt = keys(gi, va, va + ng, o.is_address)
    so, sg = [one_register(x) for x in ot], [one_register(x) for x in gt]
    same = sum(m.size for m in difflib.SequenceMatcher(None, so, sg, autojunk=False).get_matching_blocks())
    structure = max(len(so), len(sg)) - same
    missing, extra = callees(o, relocs, gi, va, va + ng)
    k, plain = first_diff(so, sg), first_diff(ot, gt)
    ours_to, orig_to = (jumps(oi, ot), jumps(gi, gt)) if not structure else ({}, {})
    moved = next((i for i in sorted(ours_to) if ours_to[i] != orig_to.get(i)), None)
    if missing or extra:
        cat = "calls"
        why = "; ".join(x for x in (f"the original calls {', '.join(missing)}, ours does not" if missing else "",
                                    f"ours calls {', '.join(extra)}, the original does not" if extra else "") if x)
    elif structure:
        cat, why = T.classify([(0, b"", x) for x in ot[k:k + 8]], [(0, b"", x) for x in gt[k:k + 8]], k)
        if cat == "shrink-wrap" and saves(ot[k]) == saves(gt[k]):       # classify also says this for a plain push eax
            cat, why = "source", "different code - needs a source change"
        if sorted(so) == sorted(sg):
            cat, why = "sched", "the whole function has the same instructions in another order"
        elif cat in ("sched", "regalloc", "encoding"):
            cat, why = "source", f"alike here, but {structure} instructions differ over the whole function"
    elif moved is not None:
        k, cat, why = moved, "branch", "the same instructions, but this jump goes to another place"
    elif plain < min(len(ot), len(gt)):
        k, cat, why = plain, "regalloc", "nothing but registers differs: try other spellings of the same logic (lesson 14)"
    else:
        cat, why = "encoding", "the same instructions in another encoding or with other padding"
        k = next((i for i, (x, y) in enumerate(zip(oi, gi)) if x[1] != y[1] and not
                  any(q in masked for q in range(x[0], x[0] + len(x[1])))), 0)
    f["diff"] = Diff(oi, gi, ot, gt, cat, why, k, structure, missing, extra, no, ng,
                     f["folder"].lower() == "simjp" and op_signs(gt) > op_signs(ot))
    return f["diff"]


def group_key(d):
    if d.cat == "calls":
        return "calls | " + " | ".join(x for x in ("only the original: " + ", ".join(d.missing) if d.missing else "",
                                                   "only ours: " + ", ".join(d.extra) if d.extra else "") if x)
    shape = (lambda s: re.sub(r"0x[0-9a-f]+|\b\d+\b", "N", s)) if d.cat in ("regalloc", "shrink-wrap") else T.skeleton
    a = shape(d.ot[d.index]) if d.index < len(d.ot) else "(end)"
    b = shape(d.gt[d.index]) if d.index < len(d.gt) else "(end)"
    where = "prologue" if d.index <= 4 else ("epilogue" if d.index >= len(d.gt) - 4 else "body")
    size = "same size" if d.ours_size == d.size else ("ours longer" if d.ours_size > d.size else "ours shorter")
    return f"{d.cat} | {where} | {a}  <>  {b} | {size}"


def fingerprint(f):
    d = diagnose(f)
    if not isinstance(d, Diff):
        return None
    return dict(key=group_key(d), cat=d.cat, why=d.why, index=d.index, size=d.size, ours_size=d.ours_size,
                structure=d.structure, op=d.op)


def aligned(d, context=3, limit=70):
    """compact aligned diff: '-' ours only, '+' original only, '~' only the registers differ; long equal runs collapsed"""
    so, sg = [one_register(x) for x in d.ot], [one_register(x) for x in d.gt]
    ops = difflib.SequenceMatcher(None, so, sg, autojunk=False).get_opcodes()
    start = d.gi[0][0]

    def line(mark, ins, key, base):
        to = target_of(ins[2]) if key.endswith(" LABEL") else None
        return f" {mark} {ins[0] - base:4x}  " + (key if to is None else f"{key.split()[0]} +{to - base:x}")
    lines = []
    for n, (tag, i1, i2, j1, j2) in enumerate(ops):
        if tag == "equal":
            rows = []
            for i, j in zip(range(i1, i2), range(j1, j2)):
                eq = d.ot[i] == d.gt[j]
                row = line(" " if eq else "~", d.oi[i], d.ot[i], 0)
                rows.append((eq, row if eq else f"{row:<46} | {d.gt[j]}"))
            head, tail = context if n else 0, context if n < len(ops) - 1 else 0
            if d.structure and len(rows) > head + tail + 1:
                cut = rows[head:len(rows) - tail]
                other = sum(not eq for eq, _ in cut)
                note = f"   ... {len(cut)} equal instructions" + (f", {other} of them with other registers" if other else "")
                rows = rows[:head] + [(True, note)] + rows[len(rows) - tail:]
            lines += [x for _, x in rows]
        else:
            lines += [line("-", d.oi[i], d.ot[i], 0) for i in range(i1, i2)]
            lines += [line("+", d.gi[j], d.gt[j], start) for j in range(j1, j2)]
        if len(lines) > limit:
            return lines[:limit] + ["   ... (diff cut)"]
    if d.why.endswith("another place"):
        x, y = d.oi[d.index], d.gi[d.index]
        lines.append(f"   the jump at +{x[0]:x} goes to +{target_of(x[2]):x}, in the original to +{target_of(y[2]) - start:x}")
    if d.cat == "encoding":
        x, y = d.oi[d.index], d.gi[d.index]
        lines.append(f"   the bytes differ at +{x[0]:x}: {x[1].hex(' ')} / {y[1].hex(' ')}")
    return lines


# ------------------------------------------------------------------ commands
def cmd_groups(a):
    if not os.path.exists(os.path.join(ROOT, "Results", "DONE.txt")):
        sys.exit("Results\\DONE.txt is missing: a build is running (it wipes Results during a full rebuild). Run this after it finishes.")
    fs = mismatches(a.folder, tuple(a.status.split(",")))
    groups = collections.OrderedDict()
    skipped = done = 0
    for i, f in enumerate(fs):
        fp = fingerprint(f)
        if not fp:
            done += f["diff"] == "matches"; skipped += f["diff"] is None; continue
        f.update(fp)
        groups.setdefault(fp["key"], []).append(f)
        if a.progress and i % 200 == 0:
            print(f"  {i}/{len(fs)}", file=sys.stderr)
    order = sorted(groups.values(), key=lambda g: (-len(g), min(x["size"] for x in g)))
    rows, L = [], ["# Mismatch groups", "",
                   "Written by Tools/mismatch.py groups. Functions in one group have the same diagnosis (explained at the top of the",
                   "tool): usually ONE source-level cause. Structure = instructions that differ when all registers have one",
                   "name; 0 = only registers. -Op? = signs of the deferred option. Fix the representative (smallest, first in the",
                   "list), then apply the same change to the others and score them in one build. Record the result in the",
                   "group's line in Notes/MATCHING_NOTES.md when it works for the group.", "",
                   f"{sum(len(g) for g in order)} mismatching functions in {len(order)} groups"
                   f"{f' ({skipped} skipped: no build listing or binary)' if skipped else ''}"
                   f"{f'; {done} more match in the last build' if done else ''}.", ""]
    for gi, g in enumerate(order, 1):
        g.sort(key=lambda x: (x["size"], x["name"]))
        rep = g[0]
        L += [f"## Group {gi}: {len(g)} functions - {rep['cat']}", "",
              f"`{rep['key']}`  ", rep['why'], "",
              "| # | Function | Size | Structure | Attempts | Status | Source |", "|---|---|---|---|---|---|---|"]
        for n, f in enumerate(g[:a.show], 1):
            L.append(f"| {n} | `{T.pretty(f['name'])}` | {f['size']} | {f['structure']}{' -Op?' if f['op'] else ''} | {f['attempts']} | "
                     f"{f['status'] or '-'} | {f['source']} |")
        if len(g) > a.show:
            L.append(f"| | ... {len(g) - a.show} more in Notes/mismatch_groups.csv | | | | | |")
        L.append("")
        for f in g:
            rows.append(dict(group=gi, name=f["name"], va=f"{f['va']:#x}", folder=f["folder"], size=f["size"],
                             category=f["cat"], index=f["index"], structure=f["structure"], op="yes" if f["op"] else "", attempts=f["attempts"], status=f["status"],
                             source=f["source"], key=f["key"]))
    open(os.path.join(NOTES, "MISMATCH_GROUPS.md"), "w", encoding="utf-8").write("\n".join(L) + "\n")
    with open(os.path.join(NOTES, "mismatch_groups.csv"), "w", newline="", encoding="utf-8") as fh:
        w = csv.DictWriter(fh, ["group", "name", "va", "folder", "size", "category", "index", "structure", "op",
                                "attempts", "status", "source", "key"])
        w.writeheader(); w.writerows(rows)
    print(f"{sum(len(g) for g in order)} mismatches in {len(order)} groups -> Notes/MISMATCH_GROUPS.md"
          + (f"; {done} more match in the last build" if done else ""))
    kinds = collections.Counter(f["cat"] for g in order for f in g)
    print("  " + ", ".join(f"{k} {n}" for k, n in kinds.most_common()))
    for gi, g in enumerate(order[:15], 1):
        print(f"  group {gi:3}: {len(g):4} x  {g[0]['key'][:110]}")


def find(name_part):
    w = name_part.lower()
    fs = mismatches(statuses=("open", "limited", "", "needs-human"))
    hit = [f for f in fs if T.pretty(f["name"]).lower() == w or f["name"].lower() == w]
    return hit or [f for f in fs if w in T.pretty(f["name"]).lower() or w in f["name"].lower()]


def diff_text(f):
    d = diagnose(f)
    if d == "matches":
        return f"{T.pretty(f['name'])}: the bytes match in the last build (score it with scoreall.py)"
    if not d:
        return None
    head = [f"{T.pretty(f['name'])}  ({f['name']})", f"{f['folder']} {f['va']:#x}, ours {d.ours_size} bytes, original {d.size} bytes, "
            f"source {f['source']}", f"diagnosis: {d.cat} - {d.why}",
            f"structure: {d.structure} instructions differ with the registers renamed"
            + ("; the original shows signs of -Op (deferred)" if d.op else ""),
            "'-' only in ours, '+' only in the original, '~' only the registers differ (ours | original); ADDR = an address "
            "the linker fills in", ""]
    return "\n".join(head + aligned(d))


def deferred():
    """(folder, address) and Class::method names the user has put on hold (DEFERRED_DECISIONS.md, NOT_MATCHING.md)"""
    def text(name):
        p = os.path.join(NOTES, name)
        return open(p, encoding="utf-8", errors="replace").read() if os.path.exists(p) else ""
    rvas = {int(h, 16) for ln in text("DEFERRED_DECISIONS.md").splitlines() if re.match(r"\| A\d", ln)
            for h in re.findall(r"\b0x[0-9a-f]{4,6}\b", ln)}
    m = re.search(r"^### Depends on -Op.*?(?=^#|\Z)", text("NOT_MATCHING.md"), re.S | re.M)
    return rvas, set(re.findall(r"\b\w+::~?\w+", m.group(0))) if m else set()


MOVES = re.compile(r"^(mov\w*|lea|push|pop|xchg|jmp|cdq|f(ld|st|stp|xch)|(add|sub) (R|R16|R8|esp),(0x[0-9a-f]+|\d+)|add R,(R|SAME)|(inc|dec) (R|R16|R8)"
                   r"|xor (R|R16|R8),SAME)(?=$| )")


def same_logic(d):
    """True when only copies, saves and block order differ: that can follow from a register choice. False when a check, a
    calculation or a constant in one is there on one side only, or the condition of a jump is another"""
    def work(texts):
        w = collections.Counter()
        for t in map(one_register, texts):
            if not MOVES.match(t):
                w[t.split()[0] + "".join(re.findall(r",(0x[0-9a-f]+|\d+)$", t))] += 1
        return w
    return work(d.ot) == work(d.gt)


def cmd_recheck(a):
    fs = mismatches(a.folder, ("limited",))
    rvas, names = deferred()
    hold, now, nobuild, regs, look = [], [], [], [], []
    for f in fs:
        d = diagnose(f)
        o = original(f["folder"])
        if d is None: nobuild.append(f)
        elif d == "matches": now.append(f)
        elif d.op or T.pretty(f["name"]) in names or (f["folder"] == "TKernelInterface" and f["va"] - o.pe.base in rvas):
            hold.append(f)
        elif d.cat in ("regalloc", "encoding", "sched"): regs.append(f)
        else: look.append(f)
    calls = collections.defaultdict(list)
    for f in look:
        if f["diff"].cat == "calls":
            calls[group_key(f["diff"])].append(f)
    near = lambda f: (f["diff"].structure, f["diff"].size)
    rest = sorted((f for f in look if f["diff"].cat != "calls" and not same_logic(f["diff"])), key=near)
    soft = sorted((f for f in look if f["diff"].cat != "calls" and same_logic(f["diff"])), key=near)
    row = lambda f: (f"| `{T.pretty(f['name'])}` | {f['folder']} {f['va'] - original(f['folder']).pe.base:#x} | {f['diff'].size} | "
                     f"{f['diff'].structure} | {f['diff'].cat} | {f['category']} | {f['source'].split('/')[-1]} |")
    head = ["| Function | Address | Size | Structure | Diagnosis | Filed as | Source |", "|---|---|---:|---:|---|---|---|"]
    n_calls = sum(map(len, calls.values()))
    L = ["# Compiler-limited functions that deserve a second look", "",
         "Written by Tools/mismatch.py recheck; do not edit, run it again after an anti-cheat run. Advice only: nothing is",
         "reopened by this list. Budgets and COMPILER_LIMITED.md stay as they are until the user decides (CLAUDE.md).", "",
         f"- {len(fs)} functions filed as compiler-limited were compared with the last build.",
         f"- **{n_calls}** call other functions than the original (section 1).",
         f"- **{len(rest)}** have a check, a calculation or a jump condition that the other side does not have (section 2).",
         "  In sections 1 and 2 the source is the first suspect, not the compiler.",
         f"- {len(soft)} differ in copies, register saves or block order (section 3): that can be the source or the compiler.",
         f"- {len(regs)} differ only in registers, order or encoding (section 4): the likeliest real compiler limits.",
         f"- {len(hold)} are on hold (-Op signs, or listed in DEFERRED_DECISIONS.md / NOT_MATCHING.md): not listed.",
         f"- {len(now)} match in the last build" + (": " + ", ".join(f"`{T.pretty(f['name'])}`" for f in now[:20]) if now else "")
         + f"; {len(nobuild)} have no listing in it.", "",
         "Structure = instructions that differ when all registers have one name.", "",
         f"## 1. Other calls ({n_calls} functions, {len(calls)} causes)", "",
         "Look at the callee first: is it inline in the original, or did ours inline it? One change can fix a whole cause."]
    for key, g in sorted(calls.items(), key=lambda x: (-len(x[1]), min(f["diff"].structure for f in x[1]))):
        L += ["", f"**{len(g)} x** {key[8:]}", ""] + head + [row(f) for f in sorted(g, key=lambda f: f["diff"].structure)]
    L += ["", f"## 2. Same calls, other logic ({len(rest)})", "", "Closest first.", ""] + head + [row(f) for f in rest]
    L += ["", f"## 3. Other copies, register saves or block order ({len(soft)})", "", "Closest first.", ""] + head + [row(f) for f in soft]
    L += ["", f"## 4. Only registers, order or encoding ({len(regs)})", "",
          ", ".join(f"`{T.pretty(f['name'])}`" for f in sorted(regs, key=lambda f: f["name"])) or "none"]
    open(os.path.join(NOTES, "SECOND_LOOK.md"), "w", encoding="utf-8").write("\n".join(L) + "\n")
    print(f"{len(fs)} compiler-limited functions: {n_calls} with other calls ({len(calls)} causes), {len(rest)} with other logic, "
          f"{len(soft)} with other copies / saves / block order, {len(regs)} only registers / order / encoding, {len(hold)} on hold, {len(now)} match now, "
          f"{len(nobuild)} not built -> Notes/SECOND_LOOK.md")
    for key, g in sorted(calls.items(), key=lambda x: -len(x[1]))[:12]:
        print(f"  {len(g):3} x  {key[8:][:120]}")


def cmd_diff(a):
    hits = find(a.name)
    if not hits:
        sys.exit(f"{a.name}: not among the mismatches in Notes/verified_functions.csv")
    for f in hits[:3]:
        print(diff_text(f) or f"{f['name']}: no build listing or binary"); print()


LEADS_Q = ("You are helping someone make a C++ function compile (Intel C++ 5.0.1, /O2) to exactly the same machine code "
           "as the original. The first file is a diagnosis and the aligned diff of the function ('-' lines are only in "
           "OUR build, '+' lines only in the ORIGINAL, '~' lines differ only in registers), then our current source of it, then the project's notes on what source "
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
    k = sub.add_parser("recheck"); k.add_argument("--folder")
    a = ap.parse_args()
    {"groups": cmd_groups, "diff": cmd_diff, "digest": cmd_digest, "collect": cmd_collect, "recheck": cmd_recheck}[a.cmd](a)


if __name__ == "__main__":
    main()
