#!/usr/bin/env python3
"""
fix_count.py - one-time repair of the totals in YOUR anticheat.py (JPOG was undercounted).

    py fix_count.py C:\\AntiCheat\\anticheat.py --check     only say whether the repair fits (changes nothing)
    py fix_count.py C:\\AntiCheat\\anticheat.py             back up the file, then repair it

Why: the summary keeps one row per original address, so that two names for the same code count once. All Toshi DLLs
load at 0x10000000, so functions of DIFFERENT DLLs often have the same address, and those were counted once too.
What changes: rows are kept per (file, address). Only the totals change; how a function is verified does not.
Zoo Tycoon has a single exe, so its totals stay the same.
"""
import os, shutil, sys, time

OLD = '''        k = r["va"]
        if k not in by_va or order.index(r["tier"])'''
NEW = '''        # every Toshi DLL loads at 0x10000000: the same address in two DLLs is two different functions
        k = (r["source"].split("/")[0] if project != "zoo" else "", r["va"])
        if k not in by_va or order.index(r["tier"])'''


def main():
    args = [a for a in sys.argv[1:] if a != "--check"]
    if len(args) != 1 or not os.path.isfile(args[0]):
        sys.exit(__doc__)
    path = args[0]
    with open(path, "rb") as f:
        raw = f.read()
    crlf = b"\r\n" in raw
    text = raw.decode("utf-8").replace("\r\n", "\n")
    if NEW in text:
        print("already repaired - nothing to do"); return
    if text.count(OLD) != 1:
        sys.exit(f"the repair does not fit this version of anticheat.py (found {text.count(OLD)} times) - nothing was changed")
    text = text.replace(OLD, NEW)
    compile(text, "anticheat.py", "exec")
    if "--check" in sys.argv:
        print("the repair fits - run again without --check to apply it"); return
    backup = path + time.strftime(".before_count_%Y%m%d_%H%M%S")
    shutil.copy2(path, backup)
    with open(path, "wb") as f:
        f.write((text.replace("\n", "\r\n") if crlf else text).encode("utf-8"))
    print("repaired. Backup:", os.path.basename(backup))


if __name__ == "__main__":
    main()
