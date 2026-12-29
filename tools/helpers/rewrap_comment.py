#!/usr/bin/env python3
"""Rewrap block comments whose first line was shortened.

    python3 -I tools/helpers/rewrap_comment.py [--width 78] FILE:LINE ...

Each FILE:LINE names the first line of a `/* ...` comment at the start of
a line. Its text is joined and refilled to the width, with ` * ` on the
following lines, when every line of it is plain prose (no line indented
past ` * `, no blank ` *` line, no list). Other comments are left alone.
"""
import argparse
import textwrap


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--width', type=int, default=78)
    ap.add_argument('where', nargs='+')
    a = ap.parse_args()
    by = {}
    for w in a.where:
        f, n = w.rsplit(':', 1)
        by.setdefault(f, []).append(int(n))
    for f, ns in by.items():
        lines = open(f).read().split('\n')
        for n in sorted(ns, reverse=True):
            i = n - 1
            if not lines[i].startswith('/* '):
                continue
            j = i
            while '*/' not in lines[j]:
                j += 1
            block = lines[i:j + 1]
            ok = all(l.startswith(' * ') and not l.startswith(' *  ') for l in block[1:-1] + ([block[-1]] if j > i else []) if l.strip() != '*/')
            if not ok:
                continue
            text = ' '.join('' if l.strip() == '*/' else l.strip().lstrip('/').lstrip('*').strip() for l in block)
            text = text.replace('*/', '').strip()
            out = textwrap.wrap(text, a.width - 3, break_long_words=False, break_on_hyphens=False)
            new = ['/* ' + out[0]] + [' * ' + x for x in out[1:]]
            if len(new[-1]) + 3 > a.width:
                head, _, last = new[-1].rpartition(' ')
                new[-1:] = [head, ' * ' + last]
            new[-1] += ' */'
            lines[i:j + 1] = new
        open(f, 'w').write('\n'.join(lines))


if __name__ == '__main__':
    main()
