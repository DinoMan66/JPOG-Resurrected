"""srcsum.py [folder ...]: one line per file under Src\\ (or the given folders): sha1, size, path.
A session compares the list with its own copy of the source and stages only the files that differ. Reads only."""
import hashlib, os, sys


def main():
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    for folder in sys.argv[1:] or ["Src"]:
        top = os.path.abspath(os.path.join(root, folder))
        if not (top + os.sep).startswith(root + os.sep):
            sys.exit("the folder must be inside the project")
        for base, _, names in sorted(os.walk(top)):
            for name in sorted(names):
                path = os.path.join(base, name)
                with open(path, "rb") as f:
                    data = f.read()
                print(hashlib.sha1(data).hexdigest(), len(data), os.path.relpath(path, root).replace(os.sep, "/"))


if __name__ == "__main__":
    main()
