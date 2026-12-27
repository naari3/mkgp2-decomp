#!/usr/bin/env python3
"""List runs of four or more lines that differ only in one array index
counting up (x[0] = ...; x[1] = ...; ...), i.e. loops written out by hand.

Folding a run into a loop kept main.dol for about a dozen of them on 12-27
(KartDriver::Init's joints, MathLib's blends, the name copies, ...) and
changed the code for others (PlayerData's unlockFlags, FlowCardCheck's
text positions, clFlowFigure's sprite frees); those get a fakematch
mark. Runs already under a fakematch comment are still listed. Initialiser
rows (`{ ... },`) are skipped.

Usage: python3 -I tools/unrolled_loops.py [FILE...]   (default: src/game)
"""
import re
import subprocess
import sys


def runs(lines):
    i = 0
    while i < len(lines):
        idx = set(int(x) for x in re.findall(r'\[(\d+)\]', lines[i]))
        best = 0
        for k in idx:
            base = re.sub(r'\[%d\]' % k, '[#]', lines[i])
            if base == lines[i]:
                continue
            n = 1
            while i + n < len(lines) and re.sub(r'\[%d\]' % (k + n), '[#]', lines[i + n]) == base:
                n += 1
            best = max(best, n)
        if best >= 4 and not lines[i].strip().startswith('{'):
            yield i, best
            i += best
        else:
            i += 1


def main():
    files = sys.argv[1:] or [f for f in subprocess.check_output(
        ['git', 'ls-files', 'src/game'], text=True).split()
        if f.endswith(('.c', '.cpp', '.h', '.inc'))]
    for f in files:
        lines = open(f, errors='replace').read().split('\n')
        for i, n in runs(lines):
            print(f'{f}:{i + 1}: x{n}: {lines[i].strip()[:90]}')


if __name__ == '__main__':
    main()
