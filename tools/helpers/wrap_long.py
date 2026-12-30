#!/usr/bin/env python3
"""Break code lines that are too long.

Usage: python3 -I tools/helpers/wrap_long.py [--write] FILES

Only lines over 120 columns are touched, and they are filled to 100. An `if (...) x;`
on one line becomes two lines first. A break goes after a comma or after an
operator at the outermost level that has one; the next line starts under the
opening parenthesis. Rows of a data table stay (lines that start with a brace,
lines of plain values, and everything between `= {` and `};`).
Whitespace only.
"""
import re
import sys

LIMIT, FILL = 120, 100


RANK = {'||': 0, '&&': 1, '?': 2, ':': 2, '+': 3, '-': 3, '*': 4}


def spots(line):
    """((depth, rank), column of the next line's text, column of the open bracket)."""
    out, stack, i = [], [], 0
    while i < len(line):
        c = line[i]
        if c in '"\'':
            j = i + 1
            while line[j] != c:
                j += 2 if line[j] == '\\' else 1
            i = j
        elif c in '([{':
            stack.append(i)
        elif c in ')]}':
            if stack:
                stack.pop()
        elif c == ',' and line[i + 1:i + 2] == ' ':
            out.append(((len(stack), -1), i + 2, stack[-1] if stack else -1))
        else:
            m = re.match(r' (\|\||&&|[+*?:-]) ', line[i:i + 4])
            if m:
                at = i + 1 if m[1] in '?:' else i + m.end()
                out.append(((len(stack), RANK[m[1]]), at, stack[-1] if stack else -1))
        i += 1
    return out


def wrap(line, more=None):
    ind = len(line) - len(line.lstrip())
    m = re.match(r'( *)(if|for|while) \(', line)
    if m:
        depth = 0
        for i in range(m.end() - 1, len(line)):
            depth += (line[i] == '(') - (line[i] == ')')
            if depth == 0:
                break
        rest = line[i + 1:].strip()
        if rest and rest != '{':
            return wrap(line[:i + 1]) + wrap(' ' * (ind + 4) + rest)
    if len(line) <= FILL + 5:
        return [line]
    s = [x for x in spots(line) if ind + 10 < x[1] <= FILL + 1]
    if not s:
        return [line]
    low = min(x[0] for x in s)
    _, at, col = max(x for x in s if x[0] == low)
    pad = col + 1 if 0 <= col < 60 and line[col] == '(' else more if more is not None else ind + 4
    if at <= pad:
        return [line]
    return [line[:at].rstrip()] + wrap(' ' * pad + line[at:].lstrip(), pad)


def main():
    args = [a for a in sys.argv[1:] if a != '--write']
    total = 0
    for p in args:
        lines = open(p, encoding='latin-1').read().split('\n')
        out, comment, table = [], False, False
        for l in lines:
            if re.match(r'\s*\};?', l):
                table = False
            elif re.search(r'=\s*\{\s*$', l):
                table = True
            skip = table or re.fullmatch(r'\s*([-+\w.]+,\s*)+[-+\w.]*', l) or comment or '/*' in l or '//' in l or l.lstrip()[:1] in ('{', '#', '"') or l.endswith('\\')
            comment = (comment or '/*' in l) and l.rfind('*/') <= l.rfind('/*') if '/*' in l or '*/' in l else comment
            new = wrap(l) if len(l) > LIMIT and not skip else [l]
            total += len(new) > 1
            out += new
        if '--write' in sys.argv and out != lines:
            open(p, 'w', encoding='latin-1').write('\n'.join(out))
    print('%d lines' % total)


if __name__ == '__main__':
    main()
