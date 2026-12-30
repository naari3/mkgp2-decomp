#!/usr/bin/env python3
"""Rename locals or parameters, each only inside its own scope.

    rename_local.py < list      lines of: FILE LINE OLD NEW

LINE is the line that declares OLD. The scope runs to the end of the block
that holds the declaration, or, for a parameter, to the end of the function.
Members (`x.OLD`, `x->OLD`), strings and comments stay as they are. A line is
refused when NEW is already used in the scope or OLD is declared a second time
in it. All line numbers are those of the file before the run.
"""
import collections
import re
import sys

SKIP = re.compile(r'/\*[\s\S]*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])+\'')


def blank(s):
    return SKIP.sub(lambda m: re.sub(r'[^\n]', ' ', m[0]), s)


def scope(code, start):
    """The offsets the name declared at `start` lives in."""
    depth = 0
    head = max(code.rfind(c, 0, start) for c in ';{}') + 1
    pre = code[head:start]
    in_for = re.search(r'\bfor\s*\($', pre[:pre.rfind('(') + 1])
    in_paren = pre.count('(') > pre.count(')')
    for i in range(start, len(code)):
        c = code[i]
        if c == '{':
            depth += 1
        elif c == '}':
            depth -= 1
            if depth < 0 or in_paren and depth == 0:
                return start, i
        elif in_paren and depth == 0 and c == ';' and not in_for:
            return start, i
    return start, len(code)


def rename(src, jobs):
    code, cuts, bad = blank(src), [], []
    starts = [0] + [m.end() for m in re.finditer('\n', src)]
    for line, old, new in jobs:
        a = starts[line - 1]
        word = re.compile(r'(?<![\w.])(?<!->)%s\b' % re.escape(old))
        m = word.search(code, a, starts[line] if line < len(starts) else len(code))
        if not m:
            bad.append((line, old, 'not on this line'))
            continue
        lo, hi = scope(code, m.start())
        body = code[lo:hi]
        if re.search(r'(?<![\w.])(?<!->)%s\b' % re.escape(new), body):
            bad.append((line, old, new + ' is already used'))
            continue
        if re.search(r'\b(?!return|else|delete|case|goto|new)[A-Za-z_]\w*[ ]+[*&]*%s\s*(=[^=]|;|,|\[)' % re.escape(old), body[len(old):]):
            bad.append((line, old, 'declared again in the scope'))
            continue
        cuts += [(lo + k.start(), lo + k.end(), new) for k in word.finditer(body)]
        if body[:len(old)] == old and not any(c[0] == lo for c in cuts):
            cuts.append((lo, lo + len(old), new))
    for a, b, new in sorted(set(cuts), reverse=True):
        src = src[:a] + new + src[b:]
    return src, bad


def main():
    jobs = collections.defaultdict(list)
    for l in sys.stdin:
        f = l.split()
        if len(f) == 4:
            jobs[f[0]].append((int(f[1]), f[2], f[3]))
    for path, j in jobs.items():
        with open(path, encoding='latin-1', newline='') as f:
            old = f.read()
        new, bad = rename(old, j)
        with open(path, 'w', encoding='latin-1', newline='') as f:
            f.write(new)
        for b in bad:
            print('%s:%d %s: %s' % ((path,) + b))


if __name__ == '__main__':
    main()
