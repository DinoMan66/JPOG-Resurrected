#!/usr/bin/env python3
"""shapecmp.py - compare the test shapes of a Var file with the original (free tool, never a verdict).

A test-shape round answers "which spelling gives the original's code?" without using up one of the two attempts:
Src\\SimJP\\Var_<File>.cpp holds up to about 20 spellings of one function, each in its own namespace:

    #define private public
    #include "AFoo.h"
    namespace v1
    {
    struct Shape : AFoo { void Bar(int x); };
    void Shape::Bar(int x) { ... }
    }

After the build and unbundle.py:
    python3 -I Tools/shapecmp.py Results AFoo::Bar              one line per shape of a method called Bar
    python3 -I Tools/shapecmp.py Results AFoo::Bar --diff v2    the instructions that differ
    python3 -I Tools/shapecmp.py Results 0x1d5d20 --name 0Shape  by address (constructors: the decorated name's part)
    --regs: count register differences only (register names masked)
Addresses are masked, so a shape with "0 differ" is a candidate: write it into the real file, build and score that.
"""
import argparse
import csv
import difflib
import glob
import os
import re
import sys

import capstone
import pefile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REGISTER = re.compile(r"\b(e[abcd]x|e[sd]i|ebp|[abcd][xlh])\b")


def shapes(text):
    """decorated name -> code bytes, from a dumpbin listing"""
    found, current = {}, None
    for line in text.split("\n"):
        if line.startswith("?") and " (" in line and line.rstrip().endswith(":"):
            current = line.split(" (")[0]
            found[current] = ""
            continue
        if current is None or not line.strip():
            continue
        m = re.match(r"\s+[0-9A-F]{8}: ((?:[0-9A-F]{2} )+)", line) or re.match(r"\s+((?:[0-9A-F]{2} )*[0-9A-F]{2})\s*$", line)
        if m:
            found[current] += m[1] + " "
        else:
            current = None
    return {name: bytes.fromhex(code) for name, code in found.items()}


def disassemble(code, start):
    """(offset, masked text, text); masked: no addresses, no call targets, jumps relative to the function"""
    out = []
    for i in capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32).disasm(code, start):
        text = (i.mnemonic + " " + i.op_str).replace("dword ptr ", "")
        masked = text
        if i.mnemonic == "call" and i.op_str.startswith("0x"):
            masked = "call T"
        elif i.mnemonic[0] == "j" and i.op_str.startswith("0x"):
            masked = "%s %x" % (i.mnemonic, int(i.op_str, 16) - start)
        out.append((i.address - start, masked, text))
    return out


def absolute(text):
    return re.sub(r"\[(0x)?[0-9a-f]+\]|(?<=\+ )0x[0-9a-f]{6,}|0x[0-9a-f]{6,}$|(?<=, )0$", "#", text)


def same(a, b, masks):
    if a == b or absolute(a) == absolute(b):
        return True
    if "#" in absolute(a) and absolute(a).split("#")[0] == re.sub(r"(?<= )0$|\[0\]", "#", b).split("#")[0]:
        return True
    return masks and REGISTER.sub("R", absolute(a)) == REGISTER.sub("R", absolute(b))


def find_original(what):
    if what.startswith("0x"):
        return int(what, 16), what
    cls, method = what.rsplit("::", 1)
    for row in csv.DictReader(open(os.path.join(ROOT, "Notes", "function_tracker.csv"), encoding="utf8")):
        if row["dll"].startswith("SimJP") and row["decorated_name"].startswith("?%s@%s@@" % (method, cls)):
            return int(row["rva"], 16), method
    sys.exit("not in the tracker: " + what)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("results")
    ap.add_argument("function")
    ap.add_argument("--name", help="part of the shape's decorated name (default: ?<method>@)")
    ap.add_argument("--diff", metavar="vN", help="print the differing instructions of this shape")
    ap.add_argument("--regs", action="store_true", help="ignore register names")
    args = ap.parse_args()
    rva, method = find_original(args.function)
    part = args.name or "?%s@" % method
    pe = pefile.PE(os.path.join(ROOT, "Original", "SimJP.exe"), fast_load=True)
    image, base = pe.get_memory_mapped_image(), pe.OPTIONAL_HEADER.ImageBase
    for path in sorted(glob.glob(os.path.join(args.results, "SimJP.Var_*.txt"))):
        if path.endswith(".compile.txt"):
            continue
        for name, code in shapes(open(path, encoding="latin1").read()).items():
            number = re.search(r"@(v\d+)@@", name)
            if part not in name or not number or args.diff and number[1] != args.diff:
                continue
            original = disassemble(image[rva:rva + len(code)], base + rva)
            ours = disassemble(code, base + rva)
            wrong = sum(not same(a[1], b[1], args.regs) for a, b in zip(original, ours)) + abs(len(original) - len(ours))
            print("%-44s %-4s %d of %d instructions differ" % (os.path.basename(path)[6:-4], number[1], wrong, len(ours)))
            if not args.diff:
                continue
            a, b = [absolute(t[1]) for t in original], [absolute(t[1]) for t in ours]
            if args.regs:
                a, b = [REGISTER.sub("R", t) for t in a], [REGISTER.sub("R", t) for t in b]
            for tag, i, j, p, q in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
                if tag != "equal":
                    print("--- +%x" % original[min(i, len(original) - 1)][0])
                    print("  original: " + " | ".join(t[2] for t in original[i:j]))
                    print("  ours:     " + " | ".join(t[2] for t in ours[p:q]))


if __name__ == "__main__":
    main()
