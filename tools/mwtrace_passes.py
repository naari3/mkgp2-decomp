#!/usr/bin/env python3
"""Show in which simplify pass each GPR/FPR node was pushed, from a mwtrace file.

    python3 tools/mwtrace.py UNIT FN -o trace.txt
    python3 -I tools/mwtrace_passes.py trace.txt [--class f] [VREG ...]

The colouring order of MWCC (Coloring.c simplifygraph/colorgraph) is the
reverse of the push order. A pass walks the virtual registers upwards and
pushes every node whose degree is below the number of free machine registers
(29 GPRs); the others wait for the next pass. So the nodes of the LAST pass
are coloured first, highest number first, and get r31, r30, ... Degree counts
the 12 volatile machine registers and also neighbours that were coalesced away
(they are never pushed), which is why a value that lives for the whole
function can end up in the last pass (docs/regalloc_patterns.md section 116).

Output: one line per pass, `vreg(name):colour/neighbours`. With VREG arguments
it also lists, for each, the neighbours that are coalesced nodes.
"""
import re
import sys


def main():
    args = sys.argv[1:]
    cls = "r"
    if "--class" in args:
        i = args.index("--class")
        cls = args[i + 1]
        del args[i:i + 2]
    lines = open(args[0]).read().splitlines()
    seq = []
    for l in lines:
        if l.startswith("COLOR %s " % cls):
            p = l.split()
            name = re.search(r"name=(\S+)", l).group(1)
            nb = l.split("nb=")[1].split(",")
            seq.append((int(p[2]), p[4], name, len(nb)))
    seq.reverse()
    passes, cur, prev = [], [], -1
    for v, c, n, d in seq:
        if v < prev:
            passes.append(cur)
            cur = []
        tag = "(%s)" % n if n != "-" and not n.startswith("@") else ""
        cur.append("%d%s:%s/%d" % (v, tag, c, d))
        prev = v
    passes.append(cur)
    for i, p in enumerate(passes):
        print("PASS %d (%d nodes): %s" % (i + 1, len(p), " ".join(p)))
    ig = {}
    for l in lines:
        if l.startswith("IGNODE %s " % cls):
            p = l.split()
            fl = int(re.search(r"flags=(\d+)", l).group(1))
            nb = [int(x) for x in l.split("nb=")[1].split(",") if x]
            ig[int(p[2])] = (fl, nb, re.search(r"name=(\S+)", l).group(1))
    for v in map(int, args[1:]):
        fl, nb, n = ig[v]
        co = [x for x in nb if x in ig and ig[x][0] & 4]
        print("%d %s: %d neighbours, %d machine, coalesced: %s" % (v, n, len(nb), len([x for x in nb if x < 32]), co))


if __name__ == "__main__":
    main()
