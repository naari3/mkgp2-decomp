#!/usr/bin/env python3
"""List lines whose indentation does not follow the braces around them.

Usage: python3 -I tools/helpers/odd_indent.py [--write] FILES

A statement belongs 4 columns inside its brace; case labels stay at the switch's
column. With --write a whole block that is off by the same amount is moved.
Continuation lines keep their distance to the line they continue.
Whitespace only: the binary cannot change, but build anyway.
"""
import re
import sys


def blank(s):
    """Same length, with comments, strings and character constants blanked."""
    rx = r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\''
    return re.sub(rx, lambda m: re.sub(r'[^\n]', '_' if m[0][0] in '"\'' else ' ', m[0]), s, flags=re.S)


def run(path, write):
    raw = open(path, encoding='latin-1').read()
    lines, code = raw.split('\n'), blank(raw).split('\n')
    out, stack, start, shift, paren = list(lines), [], True, 0, 0
    found = 0
    for i, c in enumerate(code):
        t = c.strip()
        if c.startswith('#') or (i and code[i - 1].endswith('\\')):
            continue
        ind = len(lines[i]) - len(lines[i].lstrip())
        if not t:
            if lines[i].strip() and shift and lines[i].startswith(' ' * max(-shift, 0)):
                out[i] = ' ' * (ind + shift) + lines[i].lstrip()
            continue
        if start and stack and all(k == 'code' for k, _ in stack):
            base = stack[-1][1]
            label = re.match(r'(case\b.*|default\s*):', t)
            want = base if t[0] == '}' or label else base + 4
            plain = not re.match(r'\w+:(?!:)', t) or label
            if plain and ind != want:
                found += 1
                if not write:
                    print('%s:%d: %d, expected %d: %s' % (path, i + 1, ind, want, lines[i].strip()[:60]))
            shift = want - ind if plain else 0
        elif start:
            shift = 0
        if lines[i].strip():
            out[i] = ' ' * max(ind + shift, 0) + lines[i].lstrip()
        here = max(ind + shift, 0)
        head = start
        for ch in t:
            if ch == '(':
                paren += 1
            elif ch == ')':
                paren -= 1
            elif ch == '{':
                table = re.search(r'=\s*\{|\benum\b|\bstruct\b|\bclass\b|\bnamespace\b|\bunion\b|^\{.*,$', t)
                extern = re.match(r'(extern|namespace)\b', t)
                if not extern:
                    # an if or a loop under an if without braces is a statement of its own
                    own = head or re.match(r'\{|(if|for|while|switch|do)\b', t)
                    col = here if own else owner
                    stack.append(('data' if table or paren else 'code', col))
                else:
                    stack.append(('open', here))
            elif ch == '}' and stack:
                stack.pop()
        if head:
            owner = here
        if stack and stack[-1][0] == 'open':
            stack = []
        # a colon ends a label, not the head of a constructor with an initializer list
        start = paren == 0 and bool(re.search(r'[;{}]$|^(case\b.*|\w+\s*):$', t))
        # the body of an if or a loop without braces sits deeper: leave it alone
        if not start and re.match(r'(if|for|while|else|do)\b', t):
            start = False
    if write and out != lines:
        open(path, 'w', encoding='latin-1').write('\n'.join(out))
    return found


def main():
    args = sys.argv[1:]
    write = '--write' in args
    total = sum(run(p, write) for p in args if p != '--write')
    print('%d lines' % total)


if __name__ == '__main__':
    main()
