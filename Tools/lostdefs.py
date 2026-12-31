"""lostdefs.py: functions that are called matched but that the last build does not contain.

scoreall.py compares only the functions that a build has, so a function whose source was removed or overwritten keeps its
status "matched" in Notes/function_tracker.csv. This tool lists those rows.

Usage: python3 -I Tools/lostdefs.py <Results folder or ALL.txt> [--todo]
  --todo   also set the listed rows of Notes/function_tracker.csv to "todo"
"""
import csv
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TRACKER = os.path.join(ROOT, "Notes", "function_tracker.csv")


def listing_files(path):
    if os.path.isdir(path):
        for name in os.listdir(path):
            if name.endswith(".txt") and not name.endswith(".compile.txt"):
                yield os.path.join(path, name)
    else:
        yield path


def defined_names(path):
    """The decorated names at the start of a line: dumpbin writes one above the code of each function."""
    names = set()
    for listing in listing_files(path):
        with open(listing, encoding="latin-1") as lines:
            for line in lines:
                if line[:1] in "?_":
                    names.add(line.split(" ")[0].rstrip(":\r\n"))
    return names


def main():
    paths = [arg for arg in sys.argv[1:] if not arg.startswith("--")]
    if len(paths) != 1:
        sys.exit(__doc__)
    names = defined_names(paths[0])
    if len(names) < 10000:
        sys.exit("only %d functions in %s: not a whole build" % (len(names), paths[0]))
    with open(TRACKER, encoding="utf-8", newline="") as handle:
        text = handle.read()
    end = "\r\n" if "\r\n" in text else "\n"
    rows = text.split(end)
    lost = 0
    for index, line in enumerate(rows):
        if not line.endswith(",matched"):
            continue
        row = next(csv.reader([line]))
        if row[4] in names:
            continue
        lost += 1
        print(row[0], row[1], row[3], row[4])
        if "--todo" in sys.argv:
            rows[index] = line[: -len("matched")] + "todo"
    print("%d matched function(s) without a definition in the build" % lost)
    if lost and "--todo" in sys.argv:
        with open(TRACKER, "w", encoding="utf-8", newline="") as handle:
            handle.write(end.join(rows))


if __name__ == "__main__":
    main()
