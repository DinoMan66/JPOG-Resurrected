#!/usr/bin/env python3
"""
layoutcheck.py - are the class layouts in Src\\include right? Run it BEFORE sending a round. Free tool, no AI. JPOG.

    python3 -I Tools/layoutcheck.py                    every header (about 15 seconds)
    python3 -I Tools/layoutcheck.py ACamera.h AUnit.h  these headers and every header that includes them
    python3 -I Tools/layoutcheck.py --class ACamera    print our layout of one class, with the size the game uses
    python3 -I Tools/layoutcheck.py --all              also list the classes that are still too small
    python3 -I Tools/layoutcheck.py --build-table      remake Notes\\class_sizes.csv from the original binaries (capstone)

It asks clang for the real layout (same C++ ABI as the original compiler; nothing is built) and reports:
  SIZE      our class is BIGGER than the object the game allocates. Certain: a member, base or pad is wrong.
  OFFSET    a member is not at the offset its own comment states (/* 0x24 */ float m_x;  or  float m_x; // +0x24).
            One wrong size moves everything after it, so only the first wrong member of a class is printed.
  TWO SIZES the same class has different sizes in different headers (a stub next to the real one).
  too small our class is smaller than the game's: members are missing. Only a problem for `new`, for members of that type
            and for derived classes that have members of their own; those are marked BASE and listed, the rest are counted.
The game's sizes come from its CreateObject functions (`push size; call tmalloc`), so they exist only for those classes.
A clean report does not prove a layout right: a class without a known size or offset comments cannot be checked.
Exit code 1 when there is a SIZE or OFFSET line. Needs clang (cloud sessions have it: apt-get install clang if missing).
"""
import os as _os, sys as _sys
_sys.path[:] = [_p for _p in _sys.path if _os.path.abspath(_p or ".") != _os.path.dirname(_os.path.abspath(__file__))]
import argparse, collections, concurrent.futures, csv, glob, os, re, shutil, struct, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
INC = os.path.join(ROOT, "Src", "include")
TABLE = os.path.join(ROOT, "Notes", "class_sizes.csv")
CLANG = ["-fsyntax-only", "-target", "i686-pc-windows-msvc", "-std=c++98", "-fms-extensions", "-fms-compatibility",
         "-fms-compatibility-version=12", "-w", "-ferror-limit=0", "-Xclang", "-fno-access-control", "-Xclang"]
# member-function pointers of classes that are only declared: 8 bytes in the original compiler, 16 in clang unless told
PRE = "class __multiple_inheritance AVisibleUnit; namespace Toshi { class __multiple_inheritance TGUIDeserialisable; }\n"
# stand-in for <windows.h>, <objbase.h>, <process.h>, which clang does not have here: only names and sizes matter
WINDOWS = """#pragma once
typedef struct HWND__* HWND; typedef struct HINSTANCE__* HINSTANCE; typedef HINSTANCE HMODULE; typedef struct HDC__* HDC;
typedef struct HACCEL__* HACCEL; typedef struct HICON__* HICON; typedef HICON HCURSOR; typedef struct HMENU__* HMENU;
typedef void* HANDLE; typedef void* LPVOID; typedef struct IUnknown* LPUNKNOWN; typedef unsigned long* LPDWORD; typedef unsigned long DWORD; typedef unsigned short WORD; typedef unsigned char BYTE;
typedef int BOOL; typedef unsigned int UINT; typedef int INT; typedef long LONG; typedef unsigned long ULONG; typedef float FLOAT;
typedef long HRESULT; typedef long LRESULT; typedef unsigned int WPARAM; typedef long LPARAM; typedef char CHAR; typedef wchar_t WCHAR;
typedef char* LPSTR; typedef const char* LPCSTR; typedef const wchar_t* LPCWSTR; typedef __int64 LONGLONG;
typedef union { struct { DWORD LowPart; LONG HighPart; } u; LONGLONG QuadPart; } LARGE_INTEGER;
typedef struct { LONG left, top, right, bottom; } RECT; typedef struct { LONG x, y; } POINT;
typedef struct { DWORD Data1; WORD Data2, Data3; BYTE Data4[8]; } GUID; typedef GUID IID; typedef GUID* LPGUID; typedef const GUID* LPCGUID; typedef GUID CLSID; typedef const GUID& REFIID; typedef const GUID& REFGUID;
typedef struct { void* a; LONG b, c; HANDLE d, e; DWORD f; } CRITICAL_SECTION;
typedef LRESULT (__stdcall* WNDPROC)(HWND, UINT, WPARAM, LPARAM);
#define WINAPI __stdcall
#define CALLBACK __stdcall
#define PASCAL __stdcall
#define FAR
#define MAX_PATH 260
struct IUnknown { virtual HRESULT __stdcall QueryInterface(REFIID, void**) = 0; virtual ULONG __stdcall AddRef() = 0; virtual ULONG __stdcall Release() = 0; };
"""


# ------------------------------------------------------------------ the game's sizes
def build_table():
    import inspect, dis  # noqa: F401  (before capstone: Tools\dis.py must not shadow it)
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    paths = {}
    for p in glob.glob(os.path.join(ROOT, "Original", "**", "*"), recursive=True):
        b = os.path.basename(p)
        if b.lower().endswith((".dll", ".exe")): paths[b.rsplit(".", 1)[0].replace("_inst", "")] = p
    out, odd, images = [], [], {}
    with open(os.path.join(ROOT, "Notes", "function_tracker.csv"), newline="", encoding="utf-8", errors="replace") as f:
        rows = [r for r in csv.DictReader(f) if r["decorated_name"].startswith("?CreateObject@")]
    for r in rows:
        dll, m = r["dll"].rsplit(".", 1)[0], re.match(r"\?CreateObject@(.+?)@@CGPAVTObject@", r["decorated_name"])
        if not m or dll not in paths: continue
        if dll not in images:
            with open(paths[dll], "rb") as f: d = f.read()
            pe = struct.unpack_from("<I", d, 0x3C)[0]
            n, opt = struct.unpack_from("<H", d, pe + 6)[0], struct.unpack_from("<H", d, pe + 20)[0]
            images[dll] = d, [struct.unpack_from("<IIII", d, pe + 24 + opt + 40 * i + 8) for i in range(n)]
        d, secs = images[dll]
        rva = int(r["rva"], 16)
        o = next(rva - va + ro for vs, va, rs, ro in secs if va <= rva < va + rs)
        pushed, size = [], None
        for _, _, mn, op in md.disasm_lite(d[o:o + 64], rva):
            if mn == "push": pushed.append(op)
            elif mn == "call": size = pushed[-1] if pushed else None; break
            elif mn.startswith("ret"): break             # abstract class: CreateObject only returns 0
        name = "::".join(reversed(m.group(1).split("@")))
        if size and re.fullmatch(r"0x[0-9a-f]+|\d+", size): out.append((name, int(size, 0), dll, f"{rva:#x}"))
        else: odd.append(name)
    with open(TABLE, "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f); w.writerow(["class", "size", "binary", "createobject_rva"])
        w.writerows((c, f"{s:#x}", b, a) for c, s, b, a in sorted(out))
    print(f"{len(out)} class sizes -> Notes\\class_sizes.csv" + (f"; {len(odd)} abstract classes have none" if odd else ""))


# ------------------------------------------------------------------ our layouts (clang)
def dump(header, tmp):
    src = os.path.join(tmp, header.replace("/", "_") + ".cpp")
    def run(mode, extra=""):
        with open(src, "w") as f: f.write(PRE + f'#include "{header}"\n' + extra)
        return subprocess.run([shutil.which("clang++") or "clang++"] + CLANG + [mode, "-I" + INC, "-I" + os.path.join(tmp, "win"), "-idirafter", os.path.join(tmp, "std"), src],
                              capture_output=True, text=True, errors="replace")
    p = run("-fdump-record-layouts-complete")
    if "failed with exit code" in p.stderr or p.returncode not in (0, 1):                       # clang 18 crashes on a few templates: ask class by class instead
        names, seen, todo = [], set(), [header]
        while todo:
            h = todo.pop()
            if h in seen or not os.path.exists(os.path.join(INC, h)): continue
            seen.add(h)
            with open(os.path.join(INC, h), encoding="utf-8", errors="replace") as f: t = f.read()
            todo += re.findall(r'#\s*include\s*"([^"]+)"', t)
            names += re.findall(r"^\s*(?:class|struct)\s+(?:[A-Z][A-Z0-9_]*_(?:API|CLASS)\s+|__declspec\(\w+\)\s+)?(\w+)\s*(?::[^;]*)?$", t, re.M)
        p = run("-fdump-record-layouts", "using namespace Toshi;\n" +
                "".join(f"char size_{i}[sizeof({n})];\n" for i, n in enumerate(sorted(set(names)))))
    errs = [ln for ln in p.stderr.splitlines() if not ln.startswith(src) and
            re.search(r"error: .*(file not found|unknown type|incomplete type|undeclared|no type named|frontend command failed)", ln)]
    recs = {}
    for block in p.stdout.split("*** Dumping AST Record Layout")[1:]:
        lines = block.strip("\n").splitlines()
        m = re.match(r"\s*0 \| (?:class|struct|union) (.+?)(?: \(empty\))?$", lines[0]) if lines else None
        s = re.search(r"sizeof=(\d+)", block)
        if not m or not s or "<" in m.group(1): continue
        members, bases = [], []
        for ln in lines[1:]:
            k = re.match(r"\s*(\d+)(?::[\d-]+)? \|   (\S.*)$", ln)        # exactly one level deep
            if not k: continue
            b = re.match(r"(?:class|struct) (.+?) \((?:primary )?(?:virtual )?base\)", k.group(2))
            if b: bases.append(b.group(1))
            elif not k.group(2).startswith("("): members.append((k.group(2).split()[-1], int(k.group(1))))
        recs[m.group(1)] = (int(s.group(1)), tuple(members), tuple(bases))
    return header, recs, errs


# ------------------------------------------------------------------ offset comments in the headers
MEMBER = re.compile(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?::\s*\d+\s*)?;")
def comments(path):
    """[(class name without scope, member, stated offset, line, is a byte pad, is in a nested class)]"""
    out, stack, depth, pending = [], [], 0, None
    with open(path, encoding="utf-8", errors="replace") as f: lines = f.read().splitlines()
    for no, ln in enumerate(lines, 1):
        code = re.sub(r"/\*.*?\*/|//.*", " ", ln)
        m = re.search(r"\b(?:class|struct|union)\s+(?:__declspec\(\w+\)\s+|[A-Z][A-Z0-9_]*(?:_API|_CLASS)\s+)?([A-Za-z_]\w*)\s*(?::[^:;]|\{|$)", code)
        if m and not re.search(r"\benum\b", code): pending = m.group(1)
        lead = re.match(r"\s*/\*\s*\+?0x([0-9A-Fa-f]+)\s*\*/", ln)
        trail = re.search(r";\s*//\s*\+0x([0-9A-Fa-f]+)", ln)
        k = MEMBER.search(code)
        if stack and (lead or trail) and k and "(" not in code and "," not in re.sub(r"<.*>", "", code) and "static" not in code and depth == stack[-1][1]:
            pad = bool(re.search(r"\bunsigned char\s+\w+\s*\[", code))
            out.append((stack[-1][0], k.group(1), int((lead or trail).group(1), 16), no, pad, len(stack) > 1))
        for c in code:
            if c == "{":
                depth += 1
                if pending: stack.append((pending, depth)); pending = None
            elif c == "}":
                if stack and stack[-1][1] == depth: stack.pop()
                depth -= 1
            elif c == ";": pending = None
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("headers", nargs="*")
    ap.add_argument("--class", dest="cls")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--build-table", action="store_true")
    a = ap.parse_args()
    if a.build_table: return build_table()
    if not shutil.which("clang++"): sys.exit("layoutcheck.py needs clang++ (cloud sessions: apt-get install clang)")
    if not os.path.exists(TABLE): sys.exit("Notes\\class_sizes.csv is missing: run --build-table once")
    with open(TABLE, newline="", encoding="utf-8") as f:
        real = {r["class"]: int(r["size"], 0) for r in csv.DictReader(f)}
    every = sorted(os.path.basename(p) for p in glob.glob(os.path.join(INC, "*.h")))
    text = {h: open(os.path.join(INC, h), encoding="utf-8", errors="replace").read() for h in every}
    headers = every
    if a.headers or a.cls:
        want = {os.path.basename(h) for h in a.headers}
        if a.cls:
            want |= {h for h in every if re.search(r"\b(?:class|struct)\s[^;{]*\b%s\b[^;()]*\{" % re.escape(a.cls.split("::")[-1]), text[h])}
        if want - set(every): sys.exit("not in Src\\include: " + ", ".join(sorted(want - set(every))))
        if not a.cls:                                    # plus everything that includes them, directly or not
            inc = {h: set(re.findall(r'#\s*include\s*"([^"]+)"', t)) for h, t in text.items()}
            while True:
                more = {h for h in every if h not in want and inc[h] & want}
                if not more: break
                want |= more
        headers = sorted(want)
    tmp = tempfile.mkdtemp(prefix="layout_")
    try:
        os.mkdir(os.path.join(tmp, "win"))
        for n in ("windows.h", "objbase.h", "process.h"):
            with open(os.path.join(tmp, "win", n), "w") as f: f.write(WINDOWS)
        os.mkdir(os.path.join(tmp, "std"))               # used only where clang finds no C headers of its own
        for n in ("math.h", "string.h", "stdio.h", "stdlib.h", "wchar.h", "time.h", "ctype.h", "float.h"):
            with open(os.path.join(tmp, "std", n), "w") as f:
                if n == "math.h":
                    f.write("".join(f'extern "C" double __cdecl {x}(double);\n' for x in "sin cos tan asin acos atan sqrt exp log floor ceil fabs".split()) +
                            'extern "C" double __cdecl fmod(double, double); extern "C" double __cdecl pow(double, double);\n')
        with concurrent.futures.ThreadPoolExecutor(os.cpu_count() or 2) as ex:
            results = list(ex.map(lambda h: dump(h, tmp), headers))
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    layouts = collections.defaultdict(dict)              # class -> {layout: [headers]}
    for h, recs, _ in results:
        for c, rec in recs.items(): layouts[c].setdefault(rec, []).append(h)
    if a.cls:
        for c in sorted(layouts):
            if c == a.cls or c.endswith("::" + a.cls):
                for (size, members, bases), hs in layouts[c].items():
                    print(f"{c}: ours {size:#x}, game {real[c]:#x}" if c in real else f"{c}: ours {size:#x}, game's size not known",
                          f"  bases: {', '.join(bases) or '-'}  ({hs[0]})")
                    for n, o in members: print(f"  {o:#06x}  {n}")
        return
    bad = 0
    derived = collections.defaultdict(set)               # base -> classes with members of their own
    for c, v in layouts.items():
        for size, members, bases in v:
            if members:
                for b in bases: derived[b].add(c)
    small, sized = [], 0
    for c in sorted(layouts):
        sizes = {size: hs for (size, _, _), hs in layouts[c].items()}
        if c in real:
            sized += 1
            for size, hs in sorted(sizes.items()):
                if size > real[c]:
                    bad += 1; print(f"SIZE    {c}: ours {size:#x}, the game allocates {real[c]:#x} ({size - real[c]} bytes too big)  [{hs[0]}]")
            if max(sizes) < real[c]: small.append((c, max(sizes), real[c], sorted(derived.get(c, ()))))
        sizes = {s: h for s, h in sizes.items() if s > 1}    # size 1: an empty stand-in, on purpose
        if len(sizes) > 1:
            print(f"TWO SIZES {c}: " + ", ".join(f"{s:#x} [{hs[0]}{' +%d' % (len(hs) - 1) if len(hs) > 1 else ''}]" for s, hs in sorted(sizes.items())))
    checked = 0
    for h in headers:
        recs, first = next(r for x, r, _ in results if x == h), {}
        stated = comments(os.path.join(INC, h))
        shift = collections.defaultdict(set)             # a nested struct may give offsets counted from the outer class
        for cls, member, off, _, _, nested in stated:
            for c, rec in recs.items():
                if nested and c.endswith("::" + cls) and member in dict(rec[1]): shift[cls].add(off - dict(rec[1])[member])
        for cls, member, off, no, pad, nested in stated:
            if nested and len(shift[cls]) == 1 and min(shift[cls]) > 0: continue
            cand = [r for c, r in recs.items() if c == cls or c.endswith("::" + cls)]
            got = [dict(r[1]).get(member) for r in cand if member in dict(r[1])]
            if not got: continue
            checked += 1
            if pad and any(0 < off - g < 4 for g in got): continue      # a byte pad needs no alignment; the next member tells
            if off not in got and cls not in first:
                first[cls] = 1; bad += 1
                print(f"OFFSET  {cls}::{member}: comment {off:#x}, really {got[0]:#x} ({got[0] - off:+d})  [{h}:{no}]")
    for c, s, r, d in small:
        if d: print(f"BASE    {c}: ours {s:#x}, game {r:#x} (too small, and these derive from it with members of their own: {', '.join(d[:5])}{' ...' if len(d) > 5 else ''})")
        elif a.all: print(f"small   {c}: ours {s:#x}, game {r:#x}")
    failed = [(h, e) for h, _, e in results if e]
    for h, e in failed[:10]: print(f"note    {h}: clang reports {len(e)} error(s), its classes may be missing here: {e[0].split('error:')[-1].strip()[:110]}")
    print(f"{len(headers)} headers, {len(layouts)} classes: {sized} with a known size, {checked} offset comments checked; "
          f"{bad} wrong, {len(small)} too small{'' if a.all else ' (--all lists them)'}, {len(failed)} headers with clang errors")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
