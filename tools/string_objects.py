#!/usr/bin/env python3
"""Survey: string data that sources still declare as a named object.

    python3 -I tools/string_objects.py            # summary by unit range
    python3 -I tools/string_objects.py --files    # one line per file
    python3 -I tools/string_objects.py --list F   # the names in one file

A string the original wrote as a literal ("...") has no name in the target;
where a source still defines it as `const char lbl_X[] = "..."` (or a byte
array), or declares it `extern` and uses it by name, the literal is lost.
Strings are the symbols.txt objects with a string data kind (string, sjis,
wstring and their tables). Counted per source file under src/ that names one:

  defined   the file defines the object (`NAME[...] = ...`)
  extern    the file only declares it and uses it by name

src/game/autodata/ (data-only units) is counted apart: those hold the
strings no code unit owns yet. tools/str2lit.py turns a unit's objects back
into literals; main.dol must stay identical (pool order, see
docs/thread_tips.md "Lane 1 string literals").
"""
import argparse
import collections
import os
import re
import subprocess

STRING_DATA = {"string", "wstring", "string_table", "wstring_table", "sjis", "sjis_table"}
IDENT = re.compile(r"\b[A-Za-z_]\w*\b")
COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)


def strings():
    out = {}
    for line in open("config/GNLJ82/symbols.txt"):
        m = re.match(r"(\S+) = (\.\w+):0x([0-9A-Fa-f]+); // (.*)", line)
        if not m:
            continue
        d = re.search(r"data:(\w+)", m.group(4))
        if d and d.group(1) in STRING_DATA and "type:object" in m.group(4):
            out[m.group(1)] = int(m.group(3), 16)
    return out


def text_starts():
    start, cur = {}, None
    for line in open("config/GNLJ82/splits.txt"):
        m = re.match(r"^(\S.*):\s*$", line)
        if m:
            cur = m.group(1)
            continue
        m = re.match(r"\s+\.text\s+start:0x([0-9A-Fa-f]+)", line)
        if m and cur and cur not in start:
            start[cur] = int(m.group(1), 16)
    return start


def survey():
    syms = strings()
    starts = text_starts()
    files = subprocess.run(["git", "ls-files", "--", "src"], capture_output=True, text=True).stdout.split()
    rows = []
    for f in files:
        if not f.endswith((".c", ".cpp", ".cp", ".inc", ".h")):
            continue
        t = COMMENT.sub(" ", open(f, encoding="utf-8", errors="replace").read())
        names = {w for w in IDENT.findall(t) if w in syms}
        if not names:
            continue
        defined = {n for n in names if re.search(r"\b%s\s*\[[^\]]*\]\s*(?:__attribute__\(\([^)]*\)\)\s*)?=" % re.escape(n), t)}
        rows.append((f, starts.get(f[4:]), sorted(defined), sorted(names - defined)))
    return rows


RANGES = [(0, 0x80140000, "below 0x80140000"), (0x80140000, 0x801D0000, "0x80140000-0x801D0000 (lane 3)"),
          (0x801D0000, 1 << 32, "0x801D0000 and up")]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--files", action="store_true")
    ap.add_argument("--list")
    a = ap.parse_args()
    rows = survey()
    if a.list:
        for f, _, d, e in rows:
            if f == a.list:
                print("defined:", " ".join(d))
                print("extern: ", " ".join(e))
        return
    if a.files:
        for f, s, d, e in sorted(rows, key=lambda r: (r[1] or 0, r[0])):
            print("%-10s %4d %4d  %s" % ("%08X" % s if s else "-", len(d), len(e), f))
        return
    tot = collections.Counter()
    for f, s, d, e in rows:
        if f.startswith("src/game/autodata/"):
            key = "src/game/autodata (data-only units)"
        elif s is None:
            key = "headers / .inc / no .text"
        else:
            key = next(lbl for lo, hi, lbl in RANGES if lo <= s < hi)
        tot[key, "files"] += 1
        tot[key, "defined"] += len(d)
        tot[key, "extern"] += len(e)
    keys = sorted({k for k, _ in tot})
    print("%-40s %6s %8s %8s" % ("", "files", "defined", "extern"))
    for k in keys:
        print("%-40s %6d %8d %8d" % (k, tot[k, "files"], tot[k, "defined"], tot[k, "extern"]))
    print("%-40s %6d %8d %8d" % ("total", sum(tot[k, "files"] for k in keys),
                                  sum(tot[k, "defined"] for k in keys), sum(tot[k, "extern"] for k in keys)))


if __name__ == "__main__":
    main()
