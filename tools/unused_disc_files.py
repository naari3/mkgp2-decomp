#!/usr/bin/env python3
"""List the disc's files whose names the program never mentions.

    python3 -I tools/unused_disc_files.py ISO [DOL] [--all]

DOL defaults to build/GNLJ82/main.dol (byte-identical to the disc's). A file
counts as named when its name, compared without case (the DVD lookup ignores
case), appears inside a string of the program. Prints a count per group and,
with --all, every name. Two kinds of reach this misses, both handled in
docs/unused_content.md: names the code builds at run time (none found for
disc files so far) and the debug model viewer (clMiyazaki), which offers every
.dat on the disc. boot.id is read by the boot ROM, not by the program.
"""
import collections, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from disc_files import read_fst  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    if not args:
        sys.exit(__doc__)
    dol = args[1] if len(args) > 1 else os.path.join(ROOT, "build/GNLJ82/main.dol")
    text = open(dol, "rb").read().lower()
    strings = "\n".join(m.group().decode("latin1") for m in re.finditer(rb"[\x20-\x7e]{4,}", text))
    with open(args[0], "rb") as f:
        files = read_fst(f)
    unused = [(n, s) for n, o, s in files if n.lower() not in strings and n != "boot.id"]
    groups = collections.defaultdict(list)
    for n, s in unused:
        stem = re.sub(r"\d+", "N", n.lower().split("_")[0].split(".")[0])
        groups[(stem, n.rsplit(".", 1)[-1].lower())].append((n, s))
    print("%d of %d files are not named by the program (%d bytes)"
          % (len(unused), len(files), sum(s for n, s in unused)))
    for (stem, ext), rows in sorted(groups.items(), key=lambda kv: -len(kv[1])):
        names = ", ".join(n for n, s in rows[:4]) + (" ..." if len(rows) > 4 else "")
        print("%4d  %-12s .%-8s %s" % (len(rows), stem, ext, names))
    if "--all" in sys.argv:
        for n, s in sorted(unused, key=lambda r: r[0].lower()):
            print("%9d %s" % (s, n))


if __name__ == "__main__":
    main()
