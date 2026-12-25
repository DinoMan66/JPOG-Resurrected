#!/usr/bin/env python3
"""
fix_selftest.py - one-time repair of the JPOG checker self-test in YOUR anticheat.py.

    py fix_selftest.py C:\\AntiCheat\\anticheat.py --check     only say whether the repair fits (changes nothing)
    py fix_selftest.py C:\\AntiCheat\\anticheat.py             back up the file, then repair it

Why: verification has two steps: (1) compare the bytes, ignoring the addresses the linker fills in, and (2) check
where each of those addresses points. The self-test's "wrong address" case ran step 1 only. Two different
functions whose code is identical except for an address (AResearchEffect and AAwardEffect constructors: only the
vtable differs) therefore looked "accepted", although the real verification rejects them in step 2.

What changes: the self-test now runs both steps. Nothing about how functions are verified or counted changes.
A pair is still reported as a FAILURE when both steps accept it with every reference checked. When the code is
identical and a reference's address is not known yet, nobody can tell the two apart: that is a warning.
"""
import os, shutil, sys, time

EDITS = [
('''cases.append((dll, name, ins, d, r2o(rva), orel.get(name), rel is not None))''',
 '''cases.append((dll, name, ins, d, r2o(rva), orel.get(name), rel is not None,
                                                   SC, res, spe.base + rva, rel.get(name, [])))'''),
('''    accepted, tests = [], 0
    for i, (dll, name, ins, d, off, orel, exact) in enumerate(picks):''',
 '''    accepted, tests, unclear = [], 0, []
    for i, (dll, name, ins, d, off, orel, exact, SC, res, va, refs) in enumerate(picks):'''),
('''        if C.compare(name, ins, d, other[4], orel, exact)[0].startswith("MATCH"):
            accepted.append(f"{dll} {name} compared at the address of {other[1]}")
    report_selftest(tests, accepted, out)''',
 '''        if C.compare(name, ins, d, other[4], orel, exact)[0].startswith("MATCH"):
            # same instructions: only where the references point can tell them apart (step 2 of the verification)
            _, bad, unverified = SC.jpog_check_function(res, other[9], refs)
            if bad:
                continue                                # rejected, as the real verification does
            if unverified:
                tests -= 1
                unclear.append(f"{dll} {name} and {other[1]}")
            else:
                accepted.append(f"{dll} {name} compared at the address of {other[1]}")
    for u in unclear[:5]:
        out.W("self-test: identical code, told apart only by an address that is not known yet: " + u)
    report_selftest(tests, accepted, out)'''),
]


def main():
    args = [a for a in sys.argv[1:] if a != "--check"]
    if len(args) != 1 or not os.path.isfile(args[0]):
        sys.exit(__doc__)
    path = args[0]
    with open(path, "rb") as f:
        raw = f.read()
    crlf = b"\r\n" in raw
    text = raw.decode("utf-8").replace("\r\n", "\n")
    if "SC.jpog_check_function(res, other[9], refs)" in text:
        print("already repaired - nothing to do"); return
    for n, (old, new) in enumerate(EDITS, 1):
        c = text.count(old)
        if c != 1:
            sys.exit(f"edit {n} does not fit this version of anticheat.py (found {c} times) - nothing was changed")
        text = text.replace(old, new)
    compile(text, path, "exec")
    if "--check" in sys.argv:
        print("the repair fits - run again without --check to apply it"); return
    backup = path + time.strftime(".before_selftest_fix_%Y%m%d_%H%M%S")
    shutil.copy2(path, backup)
    with open(path, "wb") as f:
        f.write((text.replace("\n", "\r\n") if crlf else text).encode("utf-8"))
    print(f"repaired. The old version is kept as {backup}")


if __name__ == "__main__":
    main()
