#!/usr/bin/env python3
"""Re-indent C/C++ code blocks by brace depth without moving any line.

Only leading whitespace changes, so line numbers (and therefore __LINE__,
asserts and the built object) stay the same.  Labels and access specifiers, lines inside block
comments, preprocessor lines, brace initializers (`= { ... }`); after `#else`/`#elif` brace depth
restarts from the `#if`, and the first branch's depth carries on and lines
continuing a backslash are left as they are.  Four spaces per level;
`extern "C" {` and namespace blocks add no level; `case`/`default` labels sit at the level of their `switch`; a line that
continues an unfinished statement, or is the body of a brace-less
if/for/while/else, gets one extra level.

  python3 tools/reindent.py FILE...          rewrite in place
  python3 tools/reindent.py --check FILE...  print how many lines change

By default only lines that start in column 0 inside a code block are
touched, so hand-aligned continuation lines elsewhere stay; --all
re-indents every line.
"""
import re
import sys

IND = '    '
ALL = False  # --all: also re-indent lines that already have indentation


def scan(line, state):
    """Walk one line; return (code-only text, state) where state carries
    block-comment status across lines."""
    out = []
    i, n = 0, len(line)
    in_comment = state
    while i < n:
        if in_comment:
            j = line.find('*/', i)
            if j < 0:
                return ''.join(out), True
            i = j + 2
            in_comment = False
            out.append(' ')
            continue
        c = line[i]
        if line.startswith('/*', i):
            in_comment = True
            i += 2
            continue
        if line.startswith('//', i):
            break
        if c in '"\'':
            q = c
            j = i + 1
            while j < n and line[j] != q:
                j += 2 if line[j] == '\\' else 1
            out.append(q + q)
            i = j + 1
            continue
        out.append(c)
        i += 1
    return ''.join(out), in_comment


def reindent(text):
    lines = text.split('\n')
    out = []
    stack = []          # per open brace: 'code', 'switch', 'init', 'type'
    paren = 0
    in_comment = False
    cont = False        # previous code line left a statement open
    braceless = 0       # pending single-statement bodies
    prev_backslash = False
    pending_switch = False
    prev_code = ''
    pp = []             # per #if: [stack, paren, state after first branch]
    for line in lines:
        raw = line
        stripped = line.strip()
        started_in_comment = in_comment
        code, in_comment = scan(line, in_comment)
        c = code.strip()
        keep = (started_in_comment or prev_backslash or stripped.startswith('#')
                or not stripped or any(k == 'init' for k in stack)
                or re.match(r'\w+\s*:\s*;?\s*$', stripped) and not re.match(r'default\b', stripped))
        prev_backslash = raw.endswith('\\')
        depth = sum(1 for k in stack if k not in ('init', 'link'))
        if (paren > 0 or cont) and raw[:1].isspace():
            keep = True  # hand-aligned continuation
        if not keep and stack and depth > 0 and (ALL or not raw[:1].isspace()):
            lvl = depth
            if c.startswith('}'):
                lvl -= 1
            elif stack and stack[-1] == 'switch' and re.match(r'(case\b|default\s*:)', c):
                lvl -= 1
            elif paren > 0 or cont:
                lvl += 1
            elif braceless and not c.startswith('{'):
                lvl += braceless
            if lvl > 0 and re.match(r'(?:extern|static|typedef|template)\b', stripped) and \
                    not raw[:1].isspace():
                raise ValueError('brace depth lost at: ' + stripped[:60])
            out.append(IND * max(lvl, 0) + stripped if lvl > 0 else stripped)
        else:
            out.append(raw)
        if stripped.startswith('#') and not started_in_comment:
            d = stripped[1:].strip()
            if re.match(r'if', d):
                pp.append([list(stack), paren, None])
            elif re.match(r'el', d) and pp:
                if pp[-1][2] is None:
                    pp[-1][2] = (list(stack), paren)
                stack, paren = list(pp[-1][0]), pp[-1][1]
            elif re.match(r'endif', d) and pp:
                top = pp.pop()
                if top[2] is not None:
                    stack, paren = top[2]
            continue
        if keep and started_in_comment and not c:
            continue
        # update state from the code on this line
        if not c:
            continue
        for ch_i, ch in enumerate(c):
            if ch == '(':
                paren += 1
            elif ch == ')':
                paren = max(0, paren - 1)
            elif ch == '{':
                before = c[:ch_i].rstrip()
                if stack and stack[-1] == 'init':
                    stack.append('init')
                elif before.endswith('=') or (before.endswith(',') and stack and stack[-1] == 'init'):
                    stack.append('init')
                elif not before and out and re.search(r'=\s*$', prev_code):
                    stack.append('init')
                elif re.search(r'(?:\bextern\s*""|\bnamespace(?:\s+\w+)?)\s*$', before) or \
                        (not before and re.search(r'(?:\bextern\s*""|\bnamespace(?:\s+\w+)?)\s*$', prev_code)):
                    stack.append('link')
                elif re.search(r'\bswitch\s*\(.*\)\s*$', before) or (not before and pending_switch):
                    stack.append('switch')
                else:
                    stack.append('code')
            elif ch == '}':
                if stack:
                    stack.pop()
        if braceless and not c.startswith('{'):
            if c.endswith(';') or c.endswith('}'):
                braceless = 0
        if paren == 0:
            if re.match(r'(?:\}\s*)?(?:(?:else\s+)?if|for|while)\b.*\)$', c) and not c.endswith(';'):
                braceless += 1
            elif re.match(r'(?:\}\s*)?else$|do$', c):
                braceless += 1
            elif c.endswith('{'):
                braceless = 0
        pending_switch = bool(re.search(r'\bswitch\s*\(.*\)\s*$', c))
        cont = paren == 0 and bool(re.search(r'(?:[=+\-*/%&|^<>?]|&&|\|\|)$', c))
        prev_code = c
    return '\n'.join(out)



def main():
    args = sys.argv[1:]
    global ALL
    check = '--check' in args
    ALL = '--all' in args
    args = [a for a in args if a not in ('--check', '--all')]
    for f in args:
        s = open(f, encoding='utf-8', errors='surrogateescape').read()
        try:
            t = reindent(s)
        except ValueError as e:
            print('skip', f, e)
            continue
        a, b = s.split('\n'), t.split('\n')
        assert len(a) == len(b)
        changed = sum(1 for x, y in zip(a, b) if x != y)
        assert all(x.strip() == y.strip() for x, y in zip(a, b))
        if check:
            print(changed, f)
        elif changed:
            open(f, 'w', encoding='utf-8', errors='surrogateescape').write(t)
            print(changed, f)


if __name__ == '__main__':
    main()
