#!/usr/bin/env python3
"""Find statement runs that are written out more than once, in one file or
across files: the blocks an inline helper may stand for.

    python3 -I tools/helpers/repeated_lines.py <min lines> <count> [file regex]

Object and work-area variable names, numbers and ITEM_ and SE_ names are
treated as equal, comments are skipped. Prints, largest saving first,

    lines saved, run length, copies, file:line ..., first line of the run

A hit is only a place to look at: put a helper there and keep it when the
object is identical. See docs/thread_tips.md, "Which repeated blocks take a
helper".
"""
import collections
import glob
import re
import sys

LENGTH = int(sys.argv[1])
COUNT = int(sys.argv[2])
PATTERN = sys.argv[3] if len(sys.argv) > 3 else "."
SAME = [
    (r"\b(self|item)\b", "S"),
    (r"\b(sub|w|work|context|state(?=->))\b", "W"),
    (r"\b(o|p|e|spawn|obj|it)\b(?=->)", "O"),
    (r"-?\b\d[\w.]*", "N"),
    (r"DEG_TO_RAD\(N\)", "N"),
    (r" != 0\b| != NULL| != N\b", ""),
    (r"\bITEM_[A-Z_0-9]+|\bSE_\w+", "ID"),
]


def same(line):
    for old, new in SAME:
        line = re.sub(old, new, line)
    return line


def statements(path):
    lines, comment = [], False
    for number, line in enumerate(open(path, encoding="utf-8", errors="replace"), 1):
        line = line.strip()
        if comment or line.startswith("/*"):
            comment = "*/" not in line
            continue
        if line and not line.startswith(("//", "#")):
            lines.append((number, same(re.sub(r"\s*/\*.*?\*/", "", line))))
    return lines


def is_code(window):
    if sum(len(x) > 8 and "{" not in x[:2] for x in window) < LENGTH * 0.6:
        return False
    return not any(re.match(r"case|extern|[{0-9N].*,", x) for x in window)


text = {}
places = collections.defaultdict(list)
for path in sorted(glob.glob("src/game/**/*.cpp", recursive=True)):
    if "Table" in path or not re.search(PATTERN, path):
        continue
    text[path] = statements(path)
    for k in range(len(text[path]) - LENGTH + 1):
        window = [x[1] for x in text[path][k:k + LENGTH]]
        if is_code(window):
            places["\n".join(window)].append((path, k))

seen, found = set(), []
for copies in places.values():
    if len(copies) < 2:
        continue
    path, k = copies[0]
    continued = (path, k - 1) in seen
    seen.update(copies)
    if continued:
        continue
    n = LENGTH
    while (all(k + n < len(text[p]) for p, k in copies)
           and len({text[p][k + n][1] for p, k in copies}) == 1):
        n += 1
    found.append((n * (len(copies) - 1), n, copies))
found.sort(reverse=True, key=lambda x: x[0])
for saved, n, copies in found[:COUNT]:
    where = " ".join("%s:%d" % (p[9:-4], text[p][k][0]) for p, k in copies[:5])
    print(saved, n, len(copies), where, "|", text[copies[0][0]][copies[0][1]][1][:50])
