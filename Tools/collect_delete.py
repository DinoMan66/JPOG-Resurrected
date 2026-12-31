"""collect_delete.py - moves the files that a session no longer needs into the folder `_delete`.
Free tool (Tools\\TOOLS.md). Start it with a double click on Tools\\collect_delete.bat.

    py Tools\\collect_delete.py            move every file named in `_delete\\LIST.txt`
    py Tools\\collect_delete.py --dry      only show what would be moved

LIST.txt holds one path per line, counted from the project folder; lines that start with # are comments. A file keeps
its folders inside `_delete` (`Src\\SimJP\\X.cpp` goes to `_delete\\Src\\SimJP\\X.cpp`), so it can be put back by hand.
Nothing is deleted for good here: the user empties the folder. The original game files, the build results, the public
repository and the protected tools are never moved.
"""
import os
import shutil
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = "_delete"
LIST = os.path.join(ROOT, BIN, "LIST.txt")
KEEP_FOLDERS = {"original", "results", "results_host", "public repository", "decompiled", "ghidra_project", BIN}
KEEP_FILES = {
    "claude.md", "readme.md", "license", "credits.md",
    "tools/compare.py", "tools/symcheck.py", "tools/verdict.py", "tools/triage_lib.py", "tools/scoreall.py",
    "tools/unbundle.py", "tools/varcmp.py", "tools/bundle.c", "tools/build_core.bat", "tools/build.bat",
    "tools/watch.bat", "tools/collect_delete.py", "tools/collect_delete.bat",
}


def check(line):
    """The path of a line from the project folder, or an error when the file must stay where it is."""
    parts = [p for p in line.replace("\\", "/").split("/") if p not in ("", ".")]
    if not parts or ".." in parts or ":" in line or line[0] in "/\\":
        raise ValueError("not a path inside the project")
    name = "/".join(parts).lower()
    if parts[0].lower() in KEEP_FOLDERS or name in KEEP_FILES:
        raise ValueError("protected, stays where it is")
    source = os.path.join(ROOT, *parts)
    real_root = os.path.normcase(os.path.realpath(ROOT)) + os.sep
    if not os.path.normcase(os.path.realpath(source)).startswith(real_root):
        raise ValueError("not a path inside the project")
    if os.path.isdir(source):
        raise ValueError("a folder; name the files in it")
    return source, os.path.join(ROOT, BIN, *parts)


def free_name(path):
    """`path`, or `path` with a number when an older file of that name is still in the folder."""
    base, ext = os.path.splitext(path)
    number = 2
    while os.path.exists(path):
        path = f"{base} ({number}){ext}"
        number += 1
    return path


def main():
    dry = "--dry" in sys.argv[1:]
    if not os.path.exists(LIST):
        print(f"There is no {BIN}\\LIST.txt: nothing to collect.")
        return 0
    with open(LIST, encoding="utf-8-sig") as f:
        lines = f.read().splitlines()
    kept = []
    moved = 0
    for line in lines:
        text = line.strip()
        if not text or text.startswith("#"):
            kept.append(line)
            continue
        try:
            source, target = check(text)
            if not os.path.exists(source):
                print(f"  already gone   {text}")
                continue
            if not dry:
                os.makedirs(os.path.dirname(target), exist_ok=True)
                shutil.move(source, free_name(target))
            print(f"  {'would move' if dry else 'moved'}   {text}")
            moved += 1
        except (ValueError, OSError) as error:
            print(f"  NOT MOVED      {text}: {error}")
            kept.append(line)
    if not dry:
        with open(LIST, "w", encoding="utf-8", newline="\r\n") as f:
            f.write("\n".join(kept) + "\n")
    print(f"{moved} file(s) {'to move' if dry else 'moved into ' + BIN}.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
