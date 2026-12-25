#!/usr/bin/env python3
"""Local function declarations that a header the unit includes already makes.

    python3 -I tools/dup_decls.py                 # survey: units, lines
    python3 -I tools/dup_decls.py --files         # per unit
    python3 -I tools/dup_decls.py --apply FILE    # delete them from FILE
        [--only A,B]  only these names;  [--list]  print the names only
        [--not-owned-by FILE]  keep names defined in the units FILE lists

A unit (src/game, .c/.cpp) often repeats `void Foo(int);` or
`extern "C" void Foo(int);` although a header it includes declares Foo.
The headers are the ones ninja recorded for the unit's object
(`ninja -t deps`, so build first). Only whole-line prototypes at file scope
(or directly inside an `extern "C" {` block) are counted and removed; a
declaration with other text on its line is left alone. Removing one changes
nothing in main.dol unless the two declarations differ (linkage, argument
types): build and check the SHA after `--apply`, and put the unit back when
it fails.
"""
import argparse
import os
import re
import subprocess

COM = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
PROTO = re.compile(r"^(?:extern\s+(?:\"C\"\s+)?)?(?:static\s+)?(?!return\b|else\b|case\b|goto\b)"
                   r"[A-Za-z_][\w\s\*&:<>,]*?[\s\*&]([A-Za-z_]\w*)\s*\(([^;{}()]*(?:\([^()]*\)[^;{}()]*)*)\)\s*;\s*$")
SKIP = {"if", "while", "for", "return", "sizeof", "switch"}


def header_names(path, cache={}):
    if path not in cache:
        try:
            t = COM.sub(" ", open(path, encoding="utf-8", errors="replace").read())
        except OSError:
            t = ""
        names = set()
        for line in t.split("\n"):
            for m in re.finditer(r"([A-Za-z_]\w*)\s*\([^;{}]*\)\s*(?:const\s*)?[;{]", line):
                # a declaration has a type in front of the name; a call
                # (`f(x);`, `return f(x);`, `a = f(x);`) in an inline body does not
                pre = line[:m.start()].rstrip()
                if not pre or not re.search(r"[\w*&]$", pre) or re.search(r"\b(return|else|do|case)$", pre):
                    continue
                names.add(m.group(1))
        cache[path] = names
    return cache[path]


def deps(src):
    obj = "build/GNLJ82/" + os.path.splitext(src)[0] + ".o"
    out = subprocess.run(["ninja", "-t", "deps", obj], capture_output=True, text=True).stdout
    hs = []
    for line in out.split("\n")[1:]:
        p = line.strip()
        if p and p.endswith((".h", ".hpp")) and "/include/game/" in p or p.startswith("include/game/"):
            hs.append(p)
    return hs


def candidates(src):
    known = set()
    for h in deps(src):
        known |= header_names(h)
    lines = open(src, encoding="utf-8", errors="replace").read().split("\n")
    out = []
    depth, extc, in_com = 0, [], False
    for i, raw in enumerate(lines):
        line = raw
        if in_com:
            if "*/" not in line:
                continue
            line = line.split("*/", 1)[1]
            in_com = False
        code = COM.sub(" ", line)
        if "/*" in code:
            code, in_com = code.split("/*", 1)[0], True
        at_file = depth == 0 or (depth == len(extc) and all(extc))
        m = PROTO.match(code.strip()) if at_file else None
        if m and m.group(1) not in SKIP and m.group(1) in known and code.strip().endswith(";"):
            out.append((i, m.group(1)))
        opens = code.count("{")
        closes = code.count("}")
        for _ in range(opens):
            extc.append(bool(re.search(r'extern\s+"C"\s*\{', code)) and depth == len(extc) and all(extc))
            depth += 1
        for _ in range(closes):
            if depth:
                depth -= 1
                extc.pop()
    return out


def units():
    fs = subprocess.run(["git", "ls-files", "--", "src/game"], capture_output=True, text=True).stdout.split()
    return [f for f in fs if f.endswith((".c", ".cpp"))]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--files", action="store_true")
    ap.add_argument("--apply")
    ap.add_argument("--only", help="comma-separated names: remove only these")
    ap.add_argument("--not-owned-by", metavar="FILE",
                    help="with --apply: keep names whose definition is in a unit listed in FILE (one src path per line)")
    ap.add_argument("--list", action="store_true", help="with --apply FILE: print the names, change nothing")
    a = ap.parse_args()
    if a.apply:
        c = candidates(a.apply)
        if a.only:
            keep = set(a.only.split(","))
            c = [(i, n) for i, n in c if n in keep]
        if a.not_owned_by:
            import sys
            sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
            import owner_header
            skip = set(open(a.not_owned_by).read().split())
            own = owner_header.owners()
            c = [(i, n) for i, n in c if own.get(n) not in skip]
        if a.list:
            print(" ".join(n for _, n in c))
            return
        lines = open(a.apply, encoding="utf-8").read().split("\n")
        drop = {i for i, _ in c}
        open(a.apply, "w", encoding="utf-8").write("\n".join(l for i, l in enumerate(lines) if i not in drop))
        print("%s: %d declarations removed" % (a.apply, len(drop)))
        return
    total = n = 0
    rows = []
    for f in units():
        c = candidates(f)
        if c:
            rows.append((len(c), f))
            total += len(c)
            n += 1
    if a.files:
        for k, f in sorted(rows, reverse=True):
            print("%5d %s" % (k, f))
    print("%d local declarations repeat a header the unit includes, in %d units" % (total, n))


if __name__ == "__main__":
    main()
