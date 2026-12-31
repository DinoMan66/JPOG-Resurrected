#!/usr/bin/env python3
"""
precheck.py - does every .cpp of a round compile? Run it BEFORE the round is sent. Free, no AI. JPOG.

    python3 -I Tools/precheck.py Src/SimJP/AUnit.cpp Src/PGUICore/PGUIMenuBar.cpp     these files
    python3 -I Tools/precheck.py Src/SimJP/*.cpp                             all files of a DLL, after a header change
    python3 -I Tools/precheck.py --new                                       .cpp files newer than Results/DONE.txt
    python3 -I Tools/precheck.py <files> --calls                             also compare what each function does, see below

Clang compiles the files here (nothing goes to the VM) and reports errors that the real compiler would also stop at: an undeclared
name, a missing member, no access. An unknown Windows or C library name is a gap in this tool: add it to the stub headers below.

--calls compares every unmatched function with the original: CALLS (one side calls a function that the other does not), SLOTS (another
vtable slot), OFFSETS (other members, functions of up to 40 instructions). It is off by default since 2026-12-26: only 6 of its 16 warnings
in rounds 983-988 were real. Use it on a function that missed and whose reason is unclear. It is never evidence for a match.
Needs clang++ and capstone (cloud sessions).
"""
import os as _os, sys as _sys
_HERE = _os.path.dirname(_os.path.abspath(__file__))
_sys.path[:] = [_p for _p in _sys.path if _os.path.abspath(_p or ".") != _HERE]
import inspect, dis  # noqa: E401,F401  (before Tools\\dis.py can hide it)
import argparse, collections, concurrent.futures, csv, glob, importlib.util, os, re, shutil, struct, subprocess, sys, tempfile
try:
    import capstone
    from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_REG_EBP, X86_REG_ESP, X86_REG_FS
except ImportError:
    sys.exit("precheck.py needs capstone: pip install capstone --break-system-packages")

ROOT = os.path.dirname(_HERE)
FLAGS = ["-c", "-target", "i686-pc-windows-msvc", "-std=c++98", "-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=12",
         "-w", "-ferror-limit=0", "-Xclang", "-fdefault-calling-conv=stdcall", "-O2", "-finline-hint-functions", "-fno-builtin", "-mno-sse", "-mno-mmx", "-march=pentium",
         "-fno-unroll-loops", "-fno-vectorize", "-fno-slp-vectorize", "-fno-optimize-sibling-calls", "-fno-exceptions", "-fno-threadsafe-statics",
         "-fno-strict-aliasing", "-fno-delete-null-pointer-checks", "-ffunction-sections", "-Wno-everything", "-femit-all-decls", "-Xclang", "-fno-wchar",
         "-D__declspec(x)="]                             # exports do not change what a function does; clang refuses some valid uses
FATAL = re.compile(r"error: .*(use of undeclared|no member named|unknown type|no type named|no matching (?:member )?function|no matching constructor|"
                   r"file not found|incomplete type|is (?:a )?(?:private|protected)|redefinition|does not match any declaration|too (?:few|many) arguments|"
                   r"cannot initialize|expected|assigning to|undeclared identifier|not a member)")


def load(name):
    spec = importlib.util.spec_from_file_location("tool_" + name, os.path.join(_HERE, name + ".py"))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


class Coff:
    """functions of an object file: {decorated name: (code, {offset: symbol})}"""
    def __init__(self, path):
        with open(path, "rb") as f: d = f.read()
        _, nsec, _, symoff, nsym, opt, _ = struct.unpack_from("<HHIIIHH", d, 0)
        strs = symoff + 18 * nsym
        def name(raw):
            if raw[:4] == b"\0\0\0\0":
                o = strs + struct.unpack_from("<I", raw, 4)[0]
                return d[o:d.index(b"\0", o)].decode("latin1")
            return raw.rstrip(b"\0").decode("latin1")
        syms, i = {}, 0
        while i < nsym:
            raw, val, sec, typ, cls, aux = struct.unpack_from("<8sIhHBB", d, symoff + 18 * i)
            syms[i] = (name(raw), val, sec, typ, cls); i += 1 + aux
        self.functions = {}
        at = collections.defaultdict(list)
        for n, v, s, t, c in syms.values():
            if s > 0 and t == 0x20: at[s].append((v, n))
        for s in range(1, nsec + 1):
            if s not in at: continue
            _, _, _, size, raw, rel, _, nrel, _, ch = struct.unpack_from("<8sIIIIIIHHI", d, 20 + opt + 40 * (s - 1))
            first = 0
            if ch & 0x01000000: nrel = struct.unpack_from("<I", d, rel)[0]; first = 1
            rels = {}
            for k in range(first, nrel):
                va, si, ty = struct.unpack_from("<IIH", d, rel + 10 * k)
                rels[va] = syms.get(si, ("?",))[0]
            here = sorted(at[s])
            for j, (v, n) in enumerate(here):
                end = here[j + 1][0] if j + 1 < len(here) else size
                self.functions[n] = (d[raw + v:raw + end], {o - v: x for o, x in rels.items() if v <= o < end})


class Facts:
    def __init__(self):
        self.calls, self.slots, self.offsets, self.globals, self.unknown, self.n = set(), set(), set(), set(), set(), 0
        self.local = set()                                # ours: every function called, by symbol

    def add(self, o):
        """what a called or inlined helper does counts as done by the caller"""
        for k in ("calls", "slots", "offsets", "globals", "unknown"): getattr(self, k).update(getattr(o, k))


class Game:
    """one original binary"""
    def __init__(self, dll, path, SC, md, shadow):
        self.pe, self.md, self.shadow = SC.PEInfo(path), md, shadow
        pats = []
        mp = os.path.join(ROOT, "Notes", dll + ".map")
        if os.path.exists(mp):
            for ln in open(mp, errors="replace"):
                ln = ln.split("#", 1)[0].strip()
                if "=" in ln:
                    k, v = ln.rsplit("=", 1); v = int(v.strip(), 0)
                    pats.append((k.strip(), v if v >= self.pe.base else v + self.pe.base))
        self.res, self.import_name = SC.Resolver(self.pe, pats), SC.import_name
        self.imported = {self.norm(n) for n in list(shadow.values()) + [x[1] for x in self.pe.imports.values()]}
        self.names = collections.defaultdict(list)
        for n, v in self.pe.exports.items(): self.names[v].append(n)

    def key(self, va):
        """a target in the original -> what to compare: an import name or an address"""
        for _ in range(3):                               # through `jmp [import]` thunks and jump thunks
            b = self.pe.read(va, 6)
            if b[:2] == b"\xff\x25": return self.slot(struct.unpack("<I", b[2:])[0]) or va
            if b[:1] == b"\xe9" and va not in self.names: va = (va + 5 + struct.unpack("<i", b[1:5])[0]) & 0xFFFFFFFF
            else: break
        return va

    def slot(self, va):
        n = self.shadow.get(va) or (self.pe.imports.get(va) or (0, 0))[1]
        return self.norm(n) if n else None

    @staticmethod
    def norm(n): return n if n.startswith("?") else n.lstrip("_").split("@")[0]

    def show(self, k):
        if isinstance(k, str): return k
        n = self.names.get(k)
        return min(n, key=len) if n else f"{k - self.pe.base:#x}"

    def mem(self, i, f):
        for o in i.operands:
            if o.type == X86_OP_MEM and o.mem.segment != X86_REG_FS:
                m = o.mem
                if m.base and m.base not in (X86_REG_ESP, X86_REG_EBP) and not self.pe.in_image(m.disp & 0xFFFFFFFF): f.offsets.add(m.disp)

    def reachable(self, va, size):
        """the instructions of the function: the size in the tracker reaches to the next exported name, so unexported
        neighbours would be read as part of it"""
        code = self.pe.read(va, size); at = {}; todo = [va]
        while todo:
            a = todo.pop()
            for i in self.md.disasm(code[a - va:], a):
                if i.address in at: break
                at[i.address] = i
                jump = i.group(capstone.CS_GRP_JUMP)
                if jump and i.operands:
                    o = i.operands[0]
                    if o.type == X86_OP_IMM:
                        if va <= o.imm < va + size: todo.append(o.imm)
                    elif i.id in JMPS and o.type == X86_OP_MEM and self.pe.in_image(o.mem.disp & 0xFFFFFFFF):   # switch table
                        for k in range(256):
                            t = self.pe.u32((o.mem.disp & 0xFFFFFFFF) + 4 * k)
                            if t is None or not va <= t < va + size: break
                            todo.append(t)
                if i.id in JMPS or i.group(capstone.CS_GRP_RET): break
        return [at[a] for a in sorted(at)]

    def original(self, va, size):
        f = Facts(); pe = self.pe
        for i in self.reachable(va, size):
            f.n += 1
            ops = i.operands
            if i.id in CALLS or (i.id in JMPS and ops and ops[0].type == X86_OP_IMM and not va <= ops[0].imm < va + size):
                o = ops[0]
                if o.type == X86_OP_IMM: f.calls.add(self.key(o.imm))
                elif o.type == X86_OP_MEM and not o.mem.base:
                    s = o.mem.disp & 0xFFFFFFFF; k = self.slot(s)
                    if k: f.calls.add(k)
                    elif pe.section_of(s).startswith((".cms", "PSGSFD")): f.unknown.add("stub")
                elif o.type == X86_OP_MEM: f.slots.add(o.mem.disp)
                else: f.unknown.add("register call")
                if o.type == X86_OP_IMM or not o.mem.base: continue
                continue
            for o in ops:
                v = (o.imm if o.type == X86_OP_IMM else o.mem.disp if o.type == X86_OP_MEM else 0) & 0xFFFFFFFF
                if pe.in_image(v) and v >= pe.base + 0x1000 and i.id not in JMPS and not i.group(capstone.CS_GRP_JUMP):
                    k = self.slot(v); f.globals.add(k if k else v)
            self.mem(i, f)
        return f

    def ours(self, code, rels):
        f = Facts()
        def want(sym):
            if sym.startswith("__imp_"): return self.norm(self.import_name(sym))
            a = self.res.addresses(sym)
            if a: return self.key(min(a))
            n = self.norm(sym)
            return n if n in self.imported else None
        for i in self.md.disasm(code, 0):
            f.n += 1
            sym = next((rels[o] for o in range(i.address, i.address + i.size) if o in rels), None)
            ops = i.operands
            if i.id in JMPS and ops and ops[0].type == X86_OP_MEM and (ops[0].mem.index or ops[0].mem.base): continue      # switch table
            if i.id in CALLS or (i.id in JMPS and sym):
                if sym and not (ops and ops[0].type == X86_OP_MEM and ops[0].mem.base):
                    k = want(sym); f.local.add((sym, k))
                    if k is None: f.unknown.add(sym)
                    else: f.calls.add(k)
                elif ops[0].type == X86_OP_MEM and ops[0].mem.base: f.slots.add(ops[0].mem.disp)
                elif not (ops[0].type == X86_OP_IMM): f.unknown.add("register call")
                continue
            if sym:
                k = want(sym)
                if k is None:
                    if not sym.startswith(("??_C@", "__real@", ".rdata", ".data", ".bss", "L")): f.unknown.add(sym)
                else: f.globals.add(k)
            self.mem(i, f)
        return f


CALLS, JMPS = {capstone.x86.X86_INS_CALL}, {capstone.x86.X86_INS_JMP}


def compile_one(cpp, tmp, LC):
    obj = os.path.join(tmp, re.sub(r"\W", "_", os.path.relpath(cpp, ROOT)) + ".obj"); fwd = os.path.join(tmp, "fwd.h")
    p = subprocess.run(["clang++"] + FLAGS + ["-include", fwd, "-I" + os.path.join(ROOT, "Src", "include"), "-I" + os.path.join(tmp, "win"),
                        "-idirafter", os.path.join(tmp, "std"), "-o", obj, cpp], capture_output=True, text=True, errors="replace")
    return cpp, (obj if p.returncode == 0 else None), [e for e in p.stderr.splitlines() if "error:" in e]


MEMORY = re.compile(r"\?t(free|malloc)@@|TPooledCString@|TPCString@|\?\?[23]@YA|TCString@")


class Sides:
    """both sides of every function with the helpers followed: the two compilers inline differently"""
    def __init__(self, g, functions):
        self.g, self.f, self.mine, self.theirs = g, functions, {}, {}

    def ours(self, sym):
        if sym not in self.mine: self.mine[sym] = self.g.ours(*self.f[sym]) if sym in self.f else None
        return self.mine[sym]

    def original(self, va, size=4096):
        if va not in self.theirs: self.theirs[va] = self.g.original(va, size)
        return self.theirs[va]

    def full_original(self, f, depth=3, agreed=frozenset()):
        """with the helpers the game has no names for, except those that ours calls as well (f5f10c0, a line in the map)"""
        out = Facts(); out.add(f); out.n = f.n
        for k in list(f.calls):
            if isinstance(k, int) and k not in self.g.names and k not in agreed:
                out.calls.discard(k); out.followed = True
                if k & 15: out.unknown.add("stub"); continue      # the scrambled import jumps; functions are aligned
                if depth: out.add(self.full_original(self.original(k), depth - 1))
                out.calls = {c for c in out.calls if c != k}
        return out

    def full_ours(self, f, theirs, depth=3):
        """with the functions that ours calls and the original does not (inlined there, or without a name)"""
        out = Facts(); out.add(f); out.n = f.n
        for sym, k in f.local:
            if k is not None and k in theirs.calls: continue
            h = self.ours(sym)
            if h is None: continue
            out.calls.discard(k); out.unknown.discard(sym)
            if depth: out.add(self.full_ours(h, theirs, depth - 1))
        return out


def differences(side, name, va, size):
    """[(kind, text)] for one function"""
    g = side.g; mine = side.ours(name)
    agreed = {k for sym, k in mine.local if isinstance(k, int) and k not in g.names} & side.original(va, size).calls
    o = side.full_original(side.original(va, size), agreed=agreed); u = side.full_ours(mine, o)
    named = lambda ks: {k for k in ks if isinstance(k, str) or k in g.names}
    known = lambda k: not MEMORY.search(g.show(k) if isinstance(k, int) else k)
    out = []
    a, b = {k for k in named(o.calls - u.calls) if known(k)}, {k for k in named(u.calls - o.calls) if known(k)}
    for k in list(a):                                    # clang inlined it: only a constructor is worth a report
        if any(n in side.f and not n.startswith("??0") for n in g.names.get(k, [])): a.discard(k)
    if u.unknown - {"register call"}: a &= side.original(va, size).calls     # ours calls a helper it cannot look into: only direct calls count
    if u.unknown - {"register call"} or "stub" in o.unknown: b = set()
    if a or b:
        out.append(("CALLS", " ".join((["only the original:"] + [g.show(k) for k in sorted(a, key=str)] if a else []) + (["only ours:"] + [g.show(k) for k in sorted(b, key=str)] if b else []))))
    # one side alone is no evidence: the other compiler turned the virtual call into a direct one
    if o.slots - u.slots and u.slots - o.slots and "register call" not in o.unknown | u.unknown:
        out.append(("SLOTS", f"original {fmt(o.slots - u.slots)}, ours {fmt(u.slots - o.slots)}"))
    if o.n <= OFFSET_LIMIT and not getattr(o, "followed", False):      # a helper counts from its own object                              # in longer functions the compilers address members too differently
        a, b = o.offsets - u.offsets, u.offsets - o.offsets
        near = lambda x, other: any(x & ~3 == y & ~3 for y in other)       # a flag tested as a byte or as a dword
        a, b = {x for x in a if x > 0 and not near(x, u.offsets)}, {x for x in b if x > 0 and not near(x, o.offsets)}
        if a and b: out.append(("OFFSETS", f"original {fmt(a)}, ours {fmt(b)}"))
    return out


OFFSET_LIMIT = 40


def fmt(s): return " ".join(f"{v:#x}" for v in sorted(s)) or "-"


def setup(tmp, LC):
    os.mkdir(os.path.join(tmp, "win")); os.mkdir(os.path.join(tmp, "std"))
    with open(os.path.join(tmp, "win", "windows.h"), "w") as f: f.write(LC.WINDOWS + WINAPI)
    for n in ("objbase.h", "process.h", "mmsystem.h"):
        with open(os.path.join(tmp, "win", n), "w") as f: f.write('#include <windows.h>\n')
    for n in ("math.h", "string.h", "stdio.h", "stdlib.h", "wchar.h", "time.h", "ctype.h", "float.h", "memory.h", "stdarg.h", "new.h", "new"):
        with open(os.path.join(tmp, "std", n), "w") as f: f.write(STD.get(n, ""))
    with open(os.path.join(tmp, "fwd.h"), "w") as f: f.write("typedef unsigned short wchar_t;\n")


_C = 'extern "C" '
STD = {"math.h": "".join(_C + f"double __cdecl {x}(double);\n" for x in "sin cos tan asin acos atan sqrt exp log log10 floor ceil fabs sinh cosh tanh".split()) +
                 "".join(_C + f"double __cdecl {x}(double, double);\n" for x in ("fmod", "pow", "atan2")) +
                 "inline float sinf(float a){return (float)sin(a);} inline float cosf(float a){return (float)cos(a);} inline float sqrtf(float a){return (float)sqrt(a);}\n",
       "string.h": "typedef unsigned int size_t;\n" + _C + "void* __cdecl memcpy(void*, const void*, size_t); " + _C + "void* __cdecl memset(void*, int, size_t); " + _C +
                   "int __cdecl memcmp(const void*, const void*, size_t); " + _C + "size_t __cdecl strlen(const char*); " + _C + "char* __cdecl strcpy(char*, const char*); " + _C +
                   "char* __cdecl strcat(char*, const char*); " + _C + "int __cdecl strcmp(const char*, const char*); " + _C + "char* __cdecl strncpy(char*, const char*, size_t); " + _C +
                   "int __cdecl strncmp(const char*, const char*, size_t); " + _C + "int __cdecl _stricmp(const char*, const char*); " + _C + "char* __cdecl strchr(const char*, int); " + _C + "char* __cdecl strrchr(const char*, int); " + _C + "char* __cdecl strstr(const char*, const char*); " + _C + "int __cdecl _strnicmp(const char*, const char*, size_t);\n",
       "stdio.h": "typedef struct _iobuf FILE; typedef unsigned int size_t;\n" + _C + "int __cdecl sprintf(char*, const char*, ...); " + _C + "int __cdecl _snprintf(char*, size_t, const char*, ...); " + _C + "int __cdecl sscanf(const char*, const char*, ...); " + _C + "int __cdecl printf(const char*, ...);\n" + _C + "FILE* __cdecl fopen(const char*, const char*); " + _C + "size_t __cdecl fread(void*, size_t, size_t, FILE*); " + _C + "int __cdecl fclose(FILE*);\n",
       "stdlib.h": "typedef unsigned int size_t;\n" + _C + "int __cdecl atoi(const char*); " + _C + "double __cdecl atof(const char*); " + _C + "int __cdecl rand(); " + _C + "void __cdecl srand(unsigned); " + _C + "void* __cdecl malloc(size_t); " + _C + "void __cdecl free(void*); " + _C + "int __cdecl abs(int);\n"}


WINAPI = "struct HACCEL__; typedef HACCEL__* HACCEL; struct ACCEL { BYTE fVirt; WORD key; WORD cmd; };\n" + "".join(f'extern "C" {ret} __stdcall {name}({args});\n' for ret, name, args in (
    ("void*", "GlobalAlloc", "UINT flags, DWORD bytes"), ("void*", "GlobalFree", "void* memory"),
    ("HANDLE", "CreateSemaphoreA", "void*, LONG, LONG, LPCSTR"), ("BOOL", "CloseHandle", "HANDLE"), ("DWORD", "WaitForSingleObject", "HANDLE, DWORD"),
    ("BOOL", "ReleaseSemaphore", "HANDLE, LONG, LONG*"), ("HANDLE", "CreateMutexA", "void*, BOOL, LPCSTR"), ("BOOL", "ReleaseMutex", "HANDLE"),
    ("void", "Sleep", "DWORD"), ("DWORD", "GetTickCount", ""), ("DWORD", "GetLastError", ""), ("DWORD", "GetCurrentThreadId", ""),
    ("BOOL", "QueryPerformanceCounter", "LARGE_INTEGER*"), ("BOOL", "QueryPerformanceFrequency", "LARGE_INTEGER*"),
    ("void", "EnterCriticalSection", "CRITICAL_SECTION*"), ("void", "LeaveCriticalSection", "CRITICAL_SECTION*"),
    ("void", "InitializeCriticalSection", "CRITICAL_SECTION*"), ("void", "DeleteCriticalSection", "CRITICAL_SECTION*"),
    ("BOOL", "DestroyWindow", "HWND"), ("BOOL", "ShowWindow", "HWND, int"), ("BOOL", "UpdateWindow", "HWND"), ("int", "ShowCursor", "BOOL"),
    ("BOOL", "GetClientRect", "HWND, RECT*"), ("BOOL", "GetWindowRect", "HWND, RECT*"), ("HWND", "FindWindowA", "LPCSTR, LPCSTR"),
    ("void", "OutputDebugStringA", "LPCSTR"), ("int", "MessageBoxA", "HWND, LPCSTR, LPCSTR, UINT"), ("HMODULE", "GetModuleHandleA", "LPCSTR"),
    ("DWORD", "timeGetTime", ""), ("void*", "GetProcAddress", "HMODULE, LPCSTR"), ("BOOL", "SetConsoleTitleA", "LPCSTR"), ("DWORD", "GetConsoleTitleA", "char*, DWORD"),
    ("BOOL", "FreeLibrary", "HMODULE"), ("HMODULE", "LoadLibraryA", "LPCSTR"),
    ("BOOL", "SetWindowPos", "HWND, HWND, int, int, int, int, UINT"), ("BOOL", "UnregisterClassA", "LPCSTR, HINSTANCE"),
    ("DWORD", "GetPrivateProfileStringA", "LPCSTR, LPCSTR, LPCSTR, char*, DWORD, LPCSTR"),
    ("BOOL", "EnableWindow", "HWND, BOOL"), ("BOOL", "DestroyAcceleratorTable", "HACCEL"), ("HACCEL", "CreateAcceleratorTableA", "ACCEL*, int")))


WINAPI += "".join(f"#ifndef {n}\n#define {n} {v}\n#endif\n" for n, v in (
    ("INFINITE", "0xFFFFFFFF"), ("S_OK", "0L"), ("WAIT_OBJECT_0", "0"), ("MB_OK", "0"), ("SW_HIDE", "0"), ("SW_SHOW", "5"), ("TRUE", "1"), ("FALSE", "0"), ("FVIRTKEY", "1"), ("FALT", "0x10"), ("VK_ESCAPE", "0x1B"), ("VK_RETURN", "0x0D"),
    ("CreateAcceleratorTable", "CreateAcceleratorTableA"), ("SW_SHOWNORMAL", "1"),
    ("INVALID_HANDLE_VALUE", "((HANDLE)-1)"), ("GENERIC_READ", "0x80000000L"), ("GENERIC_WRITE", "0x40000000L"), ("OPEN_EXISTING", "3"),
    ("CREATE_ALWAYS", "2"), ("FILE_BEGIN", "0"), ("FILE_CURRENT", "1"), ("FILE_END", "2"), ("FILE_ATTRIBUTE_DIRECTORY", "16"), ("GPTR", "0x40"),
    ("LOCALE_SYSTEM_DEFAULT", "0x800"), ("LOCALE_NOUSEROVERRIDE", "0x80000000")))
WINAPI += """#ifndef SUCCEEDED
#define SUCCEEDED(r) ((HRESULT)(r) >= 0)
#define FAILED(r) ((HRESULT)(r) < 0)
#endif
#define WS_POPUP 0x80000000L
#define WS_VISIBLE 0x10000000L
#define IDI_APPLICATION ((LPCSTR)32512)
struct WNDCLASSA { UINT style; void* lpfnWndProc; int cbClsExtra; int cbWndExtra; HINSTANCE hInstance; void* hIcon; void* hCursor; void* hbrBackground; LPCSTR lpszMenuName; LPCSTR lpszClassName; };
struct WIN32_FIND_DATAA { DWORD attributes[11]; char cFileName[260]; char cAlternateFileName[14]; };
extern "C" HICON __stdcall LoadIconA(HINSTANCE, LPCSTR);
#ifndef PM_REMOVE
#define PM_REMOVE 1
struct MSG { HWND hwnd; UINT message; UINT wParam; LONG lParam; DWORD time; LONG x; LONG y; };
#endif
extern "C" int __stdcall PeekMessageA(MSG*, HWND, UINT, UINT, UINT);
extern "C" int __stdcall TranslateAcceleratorA(HWND, HACCEL, MSG*);
extern "C" int __stdcall TranslateMessage(const MSG*);
extern "C" LONG __stdcall DispatchMessageA(const MSG*);
extern "C" int __stdcall WritePrivateProfileStringA(LPCSTR, LPCSTR, LPCSTR, LPCSTR);
extern "C" int __stdcall FindClose(HANDLE);
extern "C" HANDLE __stdcall FindFirstFileA(LPCSTR, WIN32_FIND_DATAA*);
extern "C" int __stdcall FindNextFileA(HANDLE, WIN32_FIND_DATAA*);
extern "C" WORD __stdcall RegisterClassA(const WNDCLASSA*);
extern "C" HWND __stdcall CreateWindowExA(DWORD, LPCSTR, LPCSTR, DWORD, int, int, int, int, HWND, void*, HINSTANCE, void*);
"""
_W = 'extern "C" '
STD["wchar.h"] = STD["string.h"] + "".join(_W + d + ";\n" for d in (
    "size_t __cdecl wcslen(const wchar_t*)", "int __cdecl wcscmp(const wchar_t*, const wchar_t*)", "int __cdecl wcsncmp(const wchar_t*, const wchar_t*, size_t)",
    "wchar_t* __cdecl wcsncpy(wchar_t*, const wchar_t*, size_t)", "wchar_t* __cdecl wcscpy(wchar_t*, const wchar_t*)", "wchar_t* __cdecl wcscat(wchar_t*, const wchar_t*)",
    "wchar_t* __cdecl wcschr(const wchar_t*, wchar_t)", "wchar_t* __cdecl wcsstr(const wchar_t*, const wchar_t*)", "int __cdecl _wcsicmp(const wchar_t*, const wchar_t*)",
    "int __cdecl _wcsnicmp(const wchar_t*, const wchar_t*, size_t)", "wchar_t* __cdecl _wcslwr(wchar_t*)", "wchar_t* __cdecl _wcsupr(wchar_t*)"))
STD["stdarg.h"] = "typedef char* va_list;\n#define va_start(a, b) (a = (va_list)&b + sizeof(b))\n#define va_arg(a, t) (*(t*)((a += sizeof(t)) - sizeof(t)))\n#define va_end(a) (a = 0)\n"
STD["stdio.h"] += STD["stdarg.h"].replace("typedef char* va_list;", "typedef char* va_list;") + "".join(_W + d + ";\n" for d in (
    "int __cdecl _vsnprintf(char*, size_t, const char*, va_list)", "int __cdecl vsprintf(char*, const char*, va_list)", "int __cdecl vprintf(const char*, va_list)",
    "int __cdecl _vsnwprintf(wchar_t*, size_t, const wchar_t*, va_list)", "int __cdecl _snwprintf(wchar_t*, size_t, const wchar_t*, ...)"))
STD["string.h"] += _W + "char* __cdecl _strlwr(char*); " + _W + "char* __cdecl _strupr(char*);\n"
STD["ctype.h"] = "".join(_W + f"int __cdecl {x}(int);\n" for x in "isalpha isalnum isdigit isspace isupper islower ispunct tolower toupper".split()) + "#define __isascii(c) ((unsigned)(c) < 0x80)\n"
STD["float.h"] = _W + "int __cdecl _isnan(double); " + _W + "int __cdecl _finite(double);\n#define FLT_MAX 3.402823466e+38F\n#define FLT_EPSILON 1.192092896e-07F\n"
STD["math.h"] += "inline float fabsf(float a){return (float)fabs(a);}\n"
STD["new.h"] = STD["new"] = "inline void* __cdecl operator new(unsigned int, void* p) { return p; }\n"
STD = {k: "#pragma once\n" + v for k, v in STD.items()}


def analyse(files):
    """yields (file, errors, [(name, status, differences)])"""
    SC, LC = load("symcheck"), load("layoutcheck")
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); md.detail = True
    shadow = {}
    with open(os.path.join(ROOT, "Notes", "simjp_imports.csv"), newline="", encoding="utf-8") as f:
        for r in csv.DictReader(f): shadow[int(r["address"], 16)] = r["decorated"]
    track = collections.defaultdict(dict)
    with open(os.path.join(ROOT, "Notes", "function_tracker.csv"), newline="", encoding="utf-8", errors="replace") as f:
        for r in csv.DictReader(f): track[r["dll"].rsplit(".", 1)[0]][r["decorated_name"]] = r
    paths = {}
    for p in glob.glob(os.path.join(ROOT, "Original", "**", "*"), recursive=True):
        if p.lower().endswith((".dll", ".exe")): paths[os.path.basename(p).rsplit(".", 1)[0].replace("_inst", "")] = p
    games = {}
    tmp = tempfile.mkdtemp(prefix="precheck_")
    try:
        setup(tmp, LC)
        with concurrent.futures.ThreadPoolExecutor(os.cpu_count() or 2) as ex:
            for cpp, obj, errs in ex.map(lambda c: compile_one(c, tmp, LC), files):
                dll = os.path.basename(os.path.dirname(os.path.abspath(cpp))); rows = []
                if obj and dll in paths:
                    if dll not in games: games[dll] = Game(dll, paths[dll], SC, md, shadow if dll == "SimJP" else {})
                    g = games[dll]
                    functions = Coff(obj).functions; side = Sides(g, functions)
                    for name in functions:
                        t = track[dll].get(name)
                        if not t: continue
                        rows.append((name, t["status"], differences(side, name, g.pe.base + int(t["rva"], 16), int(t["max_size_bytes"] or 0))))
                    os.remove(obj)
                yield cpp, errs, rows
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--calls", action="store_true", help="also compare calls, slots and offsets (often wrong: 6 of 16 warnings were real)")
    ap.add_argument("files", nargs="*"); ap.add_argument("--new", action="store_true"); ap.add_argument("--all", action="store_true")
    a = ap.parse_args()
    if not shutil.which("clang++"): sys.exit("precheck.py needs clang++ (there is one in Claude's cloud workspace).")
    files = [os.path.abspath(f) for f in a.files if f.lower().endswith(".cpp")]
    if a.new:
        done = os.path.join(ROOT, "Results", "DONE.txt")
        since = os.path.getmtime(done) if os.path.exists(done) else 0
        files += [f for f in glob.glob(os.path.join(ROOT, "Src", "*", "*.cpp")) if os.path.getmtime(f) > since]
    files = sorted({f for f in files if os.path.exists(f)})
    if not files: sys.exit("no .cpp files: name them, or use --new")
    checked = flagged = broken = 0
    for cpp, errs, rows in analyse(files):
        out = [("COMPILE", e.split("Src" + os.sep)[-1][:230]) for e in errs[:6]]
        broken += bool(errs)
        for name, status, diffs in rows:
            if not (a.calls or a.all) or status in ("matched", "limited") and not a.all: continue
            checked += 1; flagged += bool(diffs)
            if diffs: out.append((name, "")); out += [("  " + k, t[:420]) for k, t in diffs]
        if out:
            print(os.path.relpath(cpp, ROOT).replace(os.sep, "/"))
            for k, t in out: print(f"  {k:9} {t}".rstrip())
    if not (a.calls or a.all):
        print(f"{len(files)} file(s) compiled, {broken} with errors" + (" (an unknown Windows or C library name is a gap in this tool, not in the source)" if broken else ""))
        return
    print(f"{len(files)} file(s), {checked} unmatched function(s) checked: {flagged} to read again, {checked - flagged} without a warning, {broken} file(s) with errors"
          + (" (an unknown Windows or C library name is a gap in this tool, not in the source)" if broken else ""))
    if broken: print("NOTE: the functions of a file with errors were not checked.")


if __name__ == "__main__":
    main()
