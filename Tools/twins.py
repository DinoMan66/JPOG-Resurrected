#!/usr/bin/env python3
"""
twins.py - unwritten functions whose machine code repeats: write one, copy the rest. Free tool, no AI. JPOG.

    py Tools\\twins.py                  rewrite Notes\\TWINS.md (about 20 seconds; needs capstone)
    py Tools\\twins.py --top 30         also print the 30 biggest entries of each list

Notes\\TWINS.md has two lists, over all 19 game files at once:
  A  the same code as a function that is ALREADY verified: open that source file and copy its form
  B  families of unwritten functions with the same code: write one, build it, then copy it to the others
"same" = identical instructions, only addresses differ. "shape" = the same instructions and operand kinds, but other
registers, member offsets or constants: read those from each function's own code.
The code being the same says nothing about names or meaning. Each function keeps its own class, members and strings, and is
built and verified like any other. For very short code the twin can be a coincidence.
Left out: functions already tried (Notes\\attempts.csv: open, limited, needs-human).
"""
import os as _os, sys as _sys
# Tools\dis.py would hide Python's own 'dis' module, which capstone needs: load the real one first
_sys.path[:] = [_p for _p in _sys.path if _os.path.abspath(_p or ".") != _os.path.dirname(_os.path.abspath(__file__))]
import inspect, dis  # noqa: E401,F401
import argparse, collections, csv, glob, os, struct, sys
try:
    import capstone
    from capstone.x86 import X86_OP_IMM, X86_OP_REG
except ImportError:
    sys.exit("twins.py needs capstone:  py -m pip install capstone")

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MIN_INS = 4


def rows(name):
    with open(os.path.join(ROOT, "Notes", name), newline="", encoding="utf-8", errors="replace") as f:
        return list(csv.DictReader(f))


class Image:
    def __init__(self, path):
        with open(path, "rb") as f:
            self.d = d = f.read()
        pe = struct.unpack_from("<I", d, 0x3C)[0]
        n, opt = struct.unpack_from("<H", d, pe + 6)[0], struct.unpack_from("<H", d, pe + 20)[0]
        self.base = struct.unpack_from("<I", d, pe + 52)[0]
        self.secs = [struct.unpack_from("<IIII", d, pe + 24 + opt + 40 * i + 8) for i in range(n)]
        self.end = self.base + max(va + max(vs, rs) for vs, va, rs, _ in self.secs)

    def code(self, rva, size):
        for vs, va, rs, ro in self.secs:
            if va <= rva < va + rs:
                return self.d[ro + rva - va:ro + min(rva - va + size, rs)].rstrip(b"\x90\xcc")
        return b""


def fingerprints(img, md, rva, size):
    """(exact, shape, instructions, bytes)"""
    code = img.code(rva, size)
    addr = lambda v: img.base + 0x1000 <= v < img.end
    exact, shape = [], []
    for i in md.disasm(code, rva):
        e, s = [], []
        for o in i.operands:
            if o.type == X86_OP_REG:
                e.append(i.reg_name(o.reg)); s.append("r")
            elif o.type == X86_OP_IMM:
                if i.group(capstone.CS_GRP_CALL): e.append("fn"); s.append("fn")
                elif i.group(capstone.CS_GRP_JUMP): e.append(str(o.imm - rva)); s.append("j")
                elif addr(o.imm): e.append("A"); s.append("A")
                else: e.append(hex(o.imm)); s.append("i")
            else:
                m, a = o.mem, addr(o.mem.disp)
                e.append(f"[{m.segment},{m.base},{m.index}*{m.scale}+{'A' if a else m.disp}]"); s.append("A" if a else "m")
        exact.append(i.mnemonic + " " + ",".join(e)); shape.append(i.mnemonic + " " + ",".join(s))
    return "|".join(exact), "|".join(shape), len(exact), len(code)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--top", type=int, default=0)
    a = ap.parse_args()
    paths = {}
    for p in sorted(glob.glob(os.path.join(ROOT, "Original", "**", "*"), recursive=True)):
        b = os.path.basename(p)
        if b.lower().endswith((".dll", ".exe")): paths[b.rsplit(".", 1)[0].replace("_inst", "")] = p
    verified = {}
    for r in rows("verified_functions.csv"):
        if r["status"] == "MATCH": verified[(r["source"].split("/")[0], r["name"])] = r["source"].split("/")[-1][:-4]
    tried = {(r["module"].rsplit(".", 1)[0], r["name"]) for r in rows("attempts.csv") if r["status"] != "matched"}
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); md.detail = True
    images, funcs, missing = {}, [], collections.Counter()
    for r in rows("function_tracker.csv"):
        dll, name = r["dll"].rsplit(".", 1)[0], r["decorated_name"]
        src = verified.get((dll, name))
        if not src and (r["status"] != "todo" or (dll, name) in tried): continue
        if dll not in paths:
            missing[dll] += 1; continue
        if dll not in images: images[dll] = Image(paths[dll])
        rva = int(r["rva"], 16)
        e, s, n, size = fingerprints(images[dll], md, rva, int(r["max_size_bytes"] or 0))
        if n >= MIN_INS: funcs.append(dict(dll=dll, name=name, rva=rva, src=src, exact=e, shape=s, size=size))
    done, listA, listB = set(), [], []
    for kind in ("exact", "shape"):
        groups = collections.defaultdict(list)
        for f in funcs: groups[f[kind]].append(f)
        for g in groups.values():
            todo = [f for f in g if not f["src"] and id(f) not in done]
            models = [f for f in g if f["src"]]
            if todo and models:
                cls = lambda f: f["name"].split("@")[1:2]
                near = lambda m: (cls(m) == cls(todo[0]), m["name"].split("@")[0] == todo[0]["name"].split("@")[0], m["dll"] == todo[0]["dll"])
                listA.append(("same" if kind == "exact" else "shape", todo, max(models, key=near)))
                done.update(id(f) for f in todo)
    for kind in ("exact", "shape"):
        groups = collections.defaultdict(list)
        for f in funcs:
            if not f["src"] and id(f) not in done: groups[f[kind]].append(f)
        for g in groups.values():
            if len(g) > 1:
                listB.append(("same" if kind == "exact" else "shape", g)); done.update(id(f) for f in g)
    listA.sort(key=lambda x: -sum(f["size"] for f in x[1]))
    listB.sort(key=lambda x: -sum(f["size"] for f in x[1][1:]))
    nA, nB = sum(len(t) for _, t, _ in listA), sum(len(g) for _, g in listB)
    fn = lambda f: f"{f['dll']} {f['rva']:#x} `{f['name']}`"
    A = [f"- {k} {t[0]['size']} B: like `{m['name']}` ({m['src']}): " + "; ".join(map(fn, t)) for k, t, m in listA]
    B = [f"- {k} {g[0]['size']} B x{len(g)}: " + "; ".join(map(fn, g)) for k, g in listB]
    head = [f"# Twins: repeated code among unwritten functions", "",
            "Generated by Tools\\twins.py; do not edit. How to read it: the top of that file. Biggest payoff first.", ""]
    text = "\n".join(head + [f"## A. Same code as a verified function ({nA} functions)", ""] + A +
                     ["", f"## B. Families: write one, copy the rest ({nB} functions in {len(listB)} families)", ""] + B) + "\n"
    with open(os.path.join(ROOT, "Notes", "TWINS.md"), "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    print(f"A: {nA} functions with a verified twin; B: {nB} in {len(listB)} families ({nB - len(listB)} are copies) -> Notes\\TWINS.md")
    for m, n in missing.items(): print(f"note: {m} not found in Original\\ ({n} functions skipped)")
    if a.top: print("\n".join(["A"] + A[:a.top] + ["B"] + B[:a.top]))


if __name__ == "__main__":
    main()
