#!/usr/bin/env python3
"""Turn free functions whose first parameter is an object into members.

    python3 -I tools/helpers/to_member.py [--write] OLD=Class::New [...]
    python3 -I tools/helpers/to_member.py [--write] --file pairs.tsv  # OLD<TAB>Class::New

For each function:
  - the definition `R OLD(Class *p, ...)` becomes `R Class::New(...)` and
    its body says `this` for p (then `this->x` becomes `x` where the body
    has no other `x`);
  - one-line prototypes of OLD in src/ and include/ are removed, and
    `R New(...);` is added to the class (before its closing `};` in the
    header that defines it, under a "Members from free functions" line);
  - every call `OLD(a, ...)` becomes `a->New(...)` (`&x` gives `x.New`,
    `this` gives `New(` inside the class's own members).
Prints what it would change; --write writes it. Afterwards build, put the
mangled names into config/GNLJ82/symbols.txt (tools/rename_fn.py
OLD=New__5ClassF...), and check main.dol: a member call can weigh
differently in the inliner (docs/thread_tips.md).
"""
import argparse
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def split_args(s, start):
    """s[start] is just after '('; return (list of args, index after ')')."""
    depth = 0
    args = []
    cur = start
    i = start
    while i < len(s):
        c = s[i]
        if c in '([{':
            depth += 1
        elif c in ')]}':
            if depth == 0:
                args.append(s[cur:i])
                return args, i + 1
            depth -= 1
        elif c == ',' and depth == 0:
            args.append(s[cur:i])
            cur = i + 1
        elif c == '"':
            i += 1
            while s[i] != '"':
                if s[i] == '\\':
                    i += 1
                i += 1
        i += 1
    raise ValueError('unbalanced')


SIMPLE = re.compile(r'^[A-Za-z_]\w*(?:(?:->|\.)[A-Za-z_]\w*|\[[^\[\]]*\])*$')


def receiver(a):
    a = a.strip()
    if a == 'this':
        return ''
    if a.startswith('&') and SIMPLE.match(a[1:].strip()):
        return a[1:].strip() + '.'
    if SIMPLE.match(a):
        return a + '->'
    return '(' + a + ')->'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--write', action='store_true')
    ap.add_argument('--file')
    ap.add_argument('pairs', nargs='*')
    a = ap.parse_args()
    pairs = [p.split('=', 1) for p in a.pairs]
    if a.file:
        for line in open(a.file):
            line = line.split('#')[0].split()
            if len(line) >= 2:
                pairs.append(line[:2])
    jobs = []
    for old, target in pairs:
        cls, new = target.split('::')
        jobs.append((old, cls, new))
    names = '|'.join(re.escape(o) for o, _, _ in jobs)
    files = subprocess.check_output(['git', 'grep', '-lwE', names, '--', 'src', 'include'],
                                    cwd=ROOT, text=True).split()
    texts = {f: open(os.path.join(ROOT, f), encoding='utf-8', errors='surrogateescape').read()
             for f in files}
    decls = {}
    for old, cls, new in jobs:
        # 1. definition
        defre = re.compile(r'^(?:extern "C" )?((?:static |inline )*)([\w \*&:]+?)\s*\b%s\(\s*(?:struct |class )?%s\s*\*\s*(\w+)\s*,?\s*' % (re.escape(old), re.escape(cls)), re.M)
        found = 0
        for f, s in texts.items():
            for m in defre.finditer(s):
                k = m.start() + m.group(0).index(old + '(') + len(old)
                _, end = split_args(s, k + 1)
                tail = s[end:end + 40].lstrip()
                if tail.startswith(';'):
                    continue
                param = m.group(3)
                rest = s[m.end():end - 1]
                ret = m.group(2).strip()
                spec = m.group(1)
                header = '%s%s %s::%s(%s)' % ('inline ' if 'inline' in spec else '', ret, cls, new, ' '.join(rest.split()))
                decl = '%s %s(%s);' % (ret, new, ' '.join(rest.split()))
                decls[(cls, new)] = re.sub(r'\* (?=\w)', '*', decl, count=1) if ret.endswith('*') else decl
                bstart = s.index('{', end)
                depth = 0
                i = bstart
                while True:
                    if s[i] == '{':
                        depth += 1
                    elif s[i] == '}':
                        depth -= 1
                        if depth == 0:
                            break
                    i += 1
                body = s[bstart:i + 1]
                body = re.sub(r'(?<![\w.>])%s\b' % re.escape(param), 'this', body)
                code = rest + ' ' + re.sub(r'this->\w+', '', body)  # parameters shadow fields too
                for x in set(re.findall(r'this->(\w+)', body)):
                    if not re.search(r'(?<![\w>.])%s\b' % x, code):
                        body = re.sub(r'this->%s\b' % x, x, body)
                s = s[:m.start()] + header + s[end:bstart] + body + s[i + 1:]
                texts[f] = s
                found += 1
                break
        if found != 1:
            sys.exit('%s: %d definitions' % (old, found))
        # 2. prototypes
        proto = re.compile(r'^(?:extern (?:"C" )?)?(?:static )?[A-Za-z_][\w \*&]*[ \*&]%s\([^;{}]*\);[^\n]*\n' % re.escape(old), re.M)
        for f in texts:
            texts[f] = proto.sub('', texts[f])
    # 3. calls
    for f, s in texts.items():
        for old, cls, new in jobs:
            pat = re.compile(r'(?<![\w.>:])%s\(' % re.escape(old))
            out = []
            pos = 0
            for m in pat.finditer(s):
                if m.start() < pos:
                    continue
                args, end = split_args(s, m.end())
                if not args or not args[0].strip():
                    continue
                recv = receiver(args[0])
                rest = ','.join(args[1:]).lstrip()
                out.append(s[pos:m.start()] + recv + new + '(' + rest + ')')
                pos = end
            out.append(s[pos:])
            s = ''.join(out)
        texts[f] = s
    # 4. class declarations
    for (cls, new), d in decls.items():
        hdr = None
        for f in subprocess.check_output(['git', 'grep', '-lE', r'^(struct|class) %s\b[^;]*$' % cls, '--', 'include', 'src'],
                                         cwd=ROOT, text=True).split():
            hdr = f
            break
        if hdr not in texts:
            texts[hdr] = open(os.path.join(ROOT, hdr)).read()
        s = texts[hdr]
        m = re.search(r'^(?:struct|class) %s\b[^;]*?\{' % cls, s, re.M)
        depth = 0
        i = m.end() - 1
        while True:
            if s[i] == '{':
                depth += 1
            elif s[i] == '}':
                depth -= 1
                if depth == 0:
                    break
            i += 1
        mark = '    /* Members from free functions (tools/helpers/to_member.py). */\n'
        if mark not in s[m.start():i]:
            s = s[:i] + mark + s[i:]
            i += len(mark)
        s = s[:i] + '    ' + d + '\n' + s[i:]
        texts[hdr] = s
    for f, s in texts.items():
        old = open(os.path.join(ROOT, f), encoding='utf-8', errors='surrogateescape').read()
        if s != old:
            print(f)
            if a.write:
                open(os.path.join(ROOT, f), 'w', encoding='utf-8', errors='surrogateescape').write(s)


if __name__ == '__main__':
    main()
