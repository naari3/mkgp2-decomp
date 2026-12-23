#!/usr/bin/env python3
"""Find runs of near-identical code lines repeated in src/game: candidates
for an inline function or a loop that was written out by hand.

  python3 tools/dup_blocks.py [--min-lines N] [--top N] [--names] [FILES]

Lines are compared after removing whitespace and comments; with --names,
identifiers that are not function calls, and numbers, are also blanked, so
the same code on other variables matches. Trivial lines (braces, break,
else) do not count toward N. Overlapping windows of one repeat are merged
and each group is listed with its occurrences, longest first by
(occurrences x lines)."""
import argparse
import collections
import re
import subprocess

TRIVIAL = re.compile(r'^(?:[{}]|\};?|break;|else|else\{|\}else\{|\}else|return;|default:)$')
KEYW = set('if else for while do switch case return break continue goto sizeof int float char short long unsigned signed void struct const static'.split())


def norm(line, names):
    s = re.sub(r'//.*', '', line)
    s = re.sub(r'\s+', '', s)
    if names:
        s = re.sub(r'\b(0x[0-9a-fA-F]+|\d+\.?\d*f?)\b', 'N', s)
        s = re.sub(r'\b([A-Za-z_]\w*)\b(?!\s*\()',
                   lambda m: m.group(1) if m.group(1) in KEYW else 'v', s)
    return s


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--min-lines', type=int, default=6)
    ap.add_argument('--top', type=int, default=40)
    ap.add_argument('--names', action='store_true')
    ap.add_argument('files', nargs='*')
    a = ap.parse_args()
    files = a.files or [f for f in subprocess.run(['git', 'ls-files', 'src/game'],
                        capture_output=True, text=True).stdout.split()
                        if f.endswith(('.c', '.cpp')) and '/autodata/' not in f]
    seqs = {}
    for f in files:
        text = open(f, encoding='utf-8', errors='replace').read()
        text = re.sub(r'/\*.*?\*/', lambda m: '\n' * m.group(0).count('\n'), text, flags=re.S)
        rows = []
        for i, l in enumerate(text.split('\n')):
            n = norm(l, a.names)
            raw = re.sub(r'\s+', '', l)
            data = raw.endswith((',', '};')) and ';' not in raw[:-1] or raw.startswith('(void*)')
            if n and not data and not n.startswith('#') and not TRIVIAL.match(n) and not n.startswith(('"', '{', 'extern')):
                rows.append((i + 1, n))
        seqs[f] = rows
    N = a.min_lines
    where = collections.defaultdict(list)
    for f, rows in seqs.items():
        for k in range(len(rows) - N + 1):
            key = tuple(r[1] for r in rows[k:k + N])
            if sum(len(x) for x in key) < 20 * N // 2:
                continue
            where[key].append((f, k))
    # extend: group windows whose occurrence sets shift together
    seen = set()
    groups = []
    for key, occ in where.items():
        if len(occ) < 2 or key in seen:
            continue
        # grow forward while the next window has the same count of occurrences at k+1
        length = N
        cur = occ
        while True:
            nxt = []
            for f, k in cur:
                rows = seqs[f]
                if k + length < len(rows):
                    nxt.append((f, k, rows[k + length][1]))
            vals = collections.Counter(v for _, _, v in nxt)
            if len(nxt) == len(cur) and len(vals) == 1:
                length += 1
            else:
                break
        for f, k in cur:
            for j in range(k, k + length - N + 1):
                seen.add(tuple(r[1] for r in seqs[f][j:j + N]))
        groups.append((len(cur), length, cur))
    groups.sort(key=lambda g: -g[0] * g[1])
    print('groups', len(groups))
    for cnt, length, occ in groups[:a.top]:
        files_ = collections.Counter(f for f, _ in occ)
        first = occ[0]
        line = seqs[first[0]][first[1]][0]
        print('%3d x %3d lines  %s:%d  in %s' % (cnt, length, first[0], line,
              ', '.join('%s(%d)' % (f.replace('src/game/', ''), c) for f, c in files_.most_common(4))))


if __name__ == '__main__':
    main()
