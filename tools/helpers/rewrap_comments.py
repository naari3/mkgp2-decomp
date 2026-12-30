#!/usr/bin/env python3
"""Re-wrap the comment paragraphs touched since a commit.

Usage: python3 -I tools/helpers/rewrap_comments.py [--base REV] FILES

After a comment was edited by script its lines end anywhere. Each paragraph of a
block comment that has a changed line is filled again to 79 columns. Paragraphs
with indented lines, lists or tables are left alone, and so are comments behind
code. Only comments change.
"""
import re
import subprocess
import sys
import textwrap


def changed_lines(path, base):
    diff = subprocess.run(['git', 'diff', '-U0', base, '--', path], capture_output=True).stdout.decode('latin-1')
    out = set()
    for m in re.finditer(r'^@@ -\S+ \+(\d+)(?:,(\d+))? @@', diff, re.M):
        first, n = int(m[1]), int(m[2] or 1)
        out |= set(range(first, first + n)) if n else {first, first + 1}
    return out


def fill(block, first, touched):
    lines = block.split('\n')
    m = re.match(r'( *)/\*(.*)', lines[0])
    pad = m[1]
    body = [m[2]] + lines[1:]
    if not body[-1].rstrip().endswith('*/'):
        return block
    body[-1] = body[-1].rstrip()[:-2].rstrip()
    lone_end = body[-1].strip() in ('', '*') and len(body) > 1
    if any(not re.match(r' *\*( |$)', l) for l in body[1:-1] + ([] if lone_end else body[1:][-1:])):
        return block
    lone_start = not body[0].strip()
    texts = [body[0].strip()] + [re.sub(r'^ *\* ?', '', l).rstrip() for l in body[1:]]
    if lone_end:
        texts.pop()
    paras, cur = [], []
    for i, t in enumerate(texts):
        if i == 0 and lone_start:
            continue
        if not t:
            if cur:
                paras.append(cur)
            paras.append([(i, '')])
            cur = []
        else:
            cur.append((i, t))
    if cur:
        paras.append(cur)
    out = []
    for p in paras:
        ts = [t for _, t in p]
        plain = not any(re.match(r'[\s\-*#+|=]|\d+[.)] |0x', t) or re.search(r'\S {2,}\S', t.replace('.  ', '. ')) for t in ts)
        hit = any(first + i in touched or first + i + 1 in touched for i, _ in p)
        if ts != [''] and plain and hit:
            ts = textwrap.wrap(' '.join(ts), 79 - len(pad) - 3, break_long_words=False, break_on_hyphens=False)
        out += ts
    if lone_start:
        res = [pad + '/*'] + [(pad + ' * ' + t).rstrip() for t in out]
    else:
        res = [pad + '/* ' + out[0]] + [(pad + ' * ' + t).rstrip() for t in out[1:]]
    if lone_end:
        res.append(pad + ' */')
    elif len(res[-1]) + 3 <= 80:
        res[-1] += ' */'
    else:
        res.append(pad + ' */')
    return '\n'.join(res)


def main():
    args = sys.argv[1:]
    base = 'HEAD'
    if '--base' in args:
        i = args.index('--base')
        base = args[i + 1]
        del args[i:i + 2]
    for path in args:
        s = open(path, encoding='latin-1').read()
        touched = changed_lines(path, base)
        if not touched:
            continue

        def one(m):
            first = s[:m.start()].count('\n') + 1
            last = first + m[0].count('\n')
            if not touched & set(range(first, last + 1)):
                return m[0]
            return fill(m[0], first, touched)
        t = re.sub(r'^ */\*(?:(?!\*/).)*\*/(?= *$)', one, s, flags=re.S | re.M)
        if t != s:
            open(path, 'w', encoding='latin-1').write(t)
            print(path)


if __name__ == '__main__':
    main()
