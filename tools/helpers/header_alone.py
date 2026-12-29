#!/usr/bin/env python3
"""Which headers of include/game do not compile on their own?

    python3 -I tools/helpers/header_alone.py [REGEX]

Compiles a file that holds only `#include "game/X.h"` for each header whose
path matches REGEX, with the compiler and flags of a game C++ unit, eight at
a time, and prints the headers that need something included first with the
compiler's first complaint. The tree is not touched.
"""
import glob
import os
import re
import shlex
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

UNIT = "src/game/clCGameWC.cpp"


def command():
    out = subprocess.run(["ninja", "-t", "commands", "build/GNLJ82/" + UNIT[:-4] + ".o"],
                         capture_output=True, text=True).stdout
    line = [l for l in out.splitlines() if "mwcceppc" in l and UNIT in l][-1]
    words = shlex.split(line.split("&&")[0])
    keep = []
    skip = 0
    for w in words:
        if skip:
            skip -= 1
        elif w in ("-o", "-c", "-lang=c++") or w == UNIT:
            skip = 1 if w == "-o" else 0
        elif not w.startswith("-MMD") and not w.endswith("sjiswrap.exe"):
            keep.append(w)
    return keep


def main():
    want = re.compile(sys.argv[1] if len(sys.argv) > 1 else ".")
    heads = [h for h in sorted(glob.glob("include/game/**/*", recursive=True))
             if h.endswith((".h", ".hpp")) and want.search(h)]
    cmd = command()
    bad = []
    with tempfile.TemporaryDirectory() as tmp:
        def one(item):
            n, head = item
            src = os.path.join(tmp, "h%d.cpp" % n)
            with open(src, "w") as f:
                f.write('#include "%s"\n' % head[len("include/"):])
            r = subprocess.run(cmd + ["-c", src, "-o", src[:-4] + ".o"], capture_output=True, text=True)
            if r.returncode == 0:
                return None
            lines = [l.strip("# \r") for l in (r.stdout + r.stderr).splitlines()]
            err = [i for i, l in enumerate(lines) if l.startswith("Error:")]
            say = lines[err[0] + 1] if err and err[0] + 1 < len(lines) else " ".join(lines)[:120]
            return head, say
        with ThreadPoolExecutor(8) as pool:
            bad = [x for x in pool.map(one, enumerate(heads)) if x]
    for head, say in bad:
        print("%s: %s" % (head, say[:120]))
    print("%d of %d headers do not compile alone" % (len(bad), len(heads)))


if __name__ == "__main__":
    main()
