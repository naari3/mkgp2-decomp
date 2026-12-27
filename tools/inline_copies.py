#!/usr/bin/env python3
"""List places where a file spells out the body of one of its own static
(or static inline) functions instead of calling it.

A copy found this way is a candidate: replacing it with the call often
gives the same code (Teresa_Burst, Mtx_TransposeToMtx44, Item.c's
character tables), but not always (TaruItem_Shatter and Dossun_Kick
change the caller's code). Build and check the SHA-1 for each.

The match is on the first five statement lines of the function body,
whitespace ignored; pairs of near-identical functions show up both ways.

Usage: python3 -I tools/inline_copies.py [FILE...]   (default: src/game)
"""
import re
import subprocess
import sys

FUNC = re.compile(r'^static (?:inline )?[\w\s*]+?\b(\w+)\(([^)]*)\)\s*\{\n(.*?)\n\}\n', re.M | re.S)
DECL = re.compile(r'^(?:const\s+)?(?:int|float|Vec|unsigned|char|signed|short|DrawEffect|\w+\s*\*)\b[^=(]*;$')


def main():
    files = sys.argv[1:] or [f for f in subprocess.check_output(
        ['git', 'ls-files', 'src/game'], text=True).split()
        if f.endswith(('.c', '.cpp'))]
    for f in files:
        text = open(f, errors='replace').read()
        lines = [l.strip() for l in text.split('\n')]
        for m in FUNC.finditer(text):
            body = [l.strip() for l in m.group(3).split('\n')
                    if l.strip() and ';' in l and not DECL.match(l.strip())]
            if len(body) < 5:
                continue
            key = body[:5]
            start = text.count('\n', 0, m.start())
            end = start + m.group(0).count('\n')
            for i in range(len(lines) - 5):
                if start <= i <= end:
                    continue
                if lines[i:i + 5] == key:
                    print(f'{f}:{i + 1}: spells out {m.group(1)} (line {start + 1})')
                    break


if __name__ == '__main__':
    main()
