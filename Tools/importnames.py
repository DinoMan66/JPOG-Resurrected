#!/usr/bin/env python3
"""
importnames.py - put the real names of SimJP.exe's DLL functions into Ghidra's output. Free tool, no AI.

    py Tools\\importnames.py               rewrite decompiled\\SimJP.exe.c (run again after every new Ghidra export)
    py Tools\\importnames.py --check       only count what would change
    py Tools\\importnames.py --look 0x739d48 Activate     look up slots by address or part of a name
    python3 -I Tools/importnames.py --build-table          remake Notes\\simjp_imports.csv (needs llvm-undname)

SimJP.exe calls the Toshi DLLs through its original import table (0x739008-0x73a19c). Ghidra reads a different table,
so it shows those calls as (*DAT_00739d48)(1). The names are in the exe itself; this tool writes them in:

    (*DAT_00739d48)(1)      ->  (*Toshi::TTask::Activate)(1)
    (*DAT_00739e10)(p,q)    ->  (*Toshi::TVector3::Add/*(class Toshi::TVector3 const &)*/)(p,q)     overloaded name

Only these tokens change: no line is added or removed, so line numbers cited in notes stay right. The first run keeps the
untouched export as SimJP.exe.c.raw. Notes\\simjp_imports.csv has every slot with its decorated name.

(*DAT_00d8cec0) stays as it is: those calls go through one shared SafeDisc stub and the call itself does not say
which function was meant (symcheck reports them as unverified).
A name here is evidence for WHICH function is called. The arguments are still Ghidra's guess: for a member function
it usually leaves out `this`.
"""
import argparse, csv, os, re, shutil, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
CFILE = os.path.join(ROOT, "decompiled", "SimJP.exe.c")
TABLE = os.path.join(ROOT, "Notes", "simjp_imports.csv")
LO, HI = 0x739000, 0x73B000
TOKEN = re.compile(r"\bDAT_(0073[0-9a-f]{4})\b")


def split_signature(sig):
    """undecorated signature -> (qualified name, '(parameters)[ const]' or '' for data)"""
    s = re.sub(r"^(public|protected|private): ", "", sig)
    s = s.replace("`vftable'", "vftable").replace("`vector deleting dtor'", "vector_deleting_dtor") \
         .replace("`scalar deleting dtor'", "scalar_deleting_dtor")
    m = re.search(r"\b__(?:thiscall|cdecl|stdcall|fastcall) (?!\*)", s)
    if m:
        rest = s[m.end():]
        k = re.search(r"operator\(\)", rest)
        p = rest.index("(", k.end() if k else 0)
        return rest[:p].strip(), rest[p:].strip()
    depth, cut = 0, 0                                # data: the name follows the last space outside <...>
    for i, c in enumerate(s):
        depth += (c == "<") - (c == ">")
        if c == " " and depth == 0:
            cut = i + 1
    return s[cut:].strip(), ""


def build_table():
    sys.path.insert(0, HERE)
    import symcheck
    pe = symcheck.PEInfo(os.path.join(ROOT, "Original", "SimJP.exe"))
    slots = sorted((va, x[1]) for va, x in pe.shadow_imports().items() if LO <= va < HI)
    names = [n for _, n in slots if n.startswith("?")]
    out = subprocess.run(["llvm-undname"] + names, capture_output=True, text=True).stdout
    sig = dict(b.strip().split("\n", 1) for b in out.strip().split("\n\n") if "\n" in b.strip())
    with open(TABLE, "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["address", "name", "parameters", "decorated", "signature"])
        for va, n in slots:
            s = sig.get(n, "").strip()
            name, params = split_signature(s) if s else (n.lstrip("_").split("@")[0], "")
            w.writerow([f"{va:#x}", name, params, n, s])
    print(f"{len(slots)} slots -> Notes\\simjp_imports.csv")


def load_table():
    try:
        with open(TABLE, newline="", encoding="utf-8") as f:
            return list(csv.DictReader(f))
    except OSError:
        sys.exit("Notes\\simjp_imports.csv is missing")


def replacements(rows):
    seen = {}
    for r in rows:
        seen.setdefault(r["name"], set()).add(r["decorated"])
    return {int(r["address"], 16): r["name"] + (f"/*{r['parameters']}*/" if len(seen[r["name"]]) > 1 and r["parameters"] else "")
            for r in rows}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--look", nargs="+", metavar="ADDRESS_OR_NAME")
    ap.add_argument("--build-table", action="store_true")
    a = ap.parse_args()
    if a.build_table:
        build_table(); return
    rows = load_table()
    if a.look:
        for q in a.look:
            hits = [r for r in rows if r["address"] == q.lower() or
                    (not q.lower().startswith("0x") and q.lower() in (r["name"] + " " + r["decorated"]).lower())]
            for r in hits[:20]:
                print(f"{r['address']}  {r['signature'] or r['name']}\n            {r['decorated']}")
            if len(hits) > 20: print(f"... {len(hits) - 20} more for {q}")
            if not hits: print(f"{q}: not an import slot of SimJP.exe")
        return
    names = replacements(rows)
    with open(CFILE, "rb") as f:
        raw = f.read()
    n, unknown = 0, set()

    def sub(m):
        nonlocal n
        va = int(m.group(1), 16)
        if va in names:
            n += 1; return names[va]
        unknown.add(m.group(1)); return m.group(0)
    text = TOKEN.sub(sub, raw.decode("latin1"))
    if a.check or not n:
        print(f"{n} references to name" + ("" if n else ": the file is up to date")); return
    new = text.encode("latin1")
    if new.count(b"\n") != raw.count(b"\n"):
        sys.exit("line count changed - nothing written")
    shutil.copy2(CFILE, CFILE + ".raw")
    with open(CFILE + ".tmp", "wb") as f:
        f.write(new)
    os.replace(CFILE + ".tmp", CFILE)
    print(f"{n} references named in decompiled\\SimJP.exe.c (the untouched export: SimJP.exe.c.raw)")


if __name__ == "__main__":
    main()
