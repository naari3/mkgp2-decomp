#!/usr/bin/env python3
"""Find the bodies of inline functions from include/game written out in the
sources, and put the call there where the object stays identical.

    python3 -I tools/helpers/inline_calls.py [--apply] [--own] <file regex> [function regex]

Looks for inline functions of 2 to 14 lines that return nothing half way;
their members may be reached through any one object, their parameters may be
any expression. For each place it prints

    file:line lines-that-differ call        (NC: does not compile)

With --own it looks for the file's own functions instead, inline or not (the
compiler also inlines plain functions, e.g. KartDriver::GetBoostFxSizeFactor),
and for functions that are one return statement, in headers too.

With --apply the places with 0 are written to the file; read the diff, since a
call can match and still say the wrong thing, then rebuild. tools/helpers/
find_written_out.py is the wider search (any function, no trial).
"""
import collections
import glob
import multiprocessing
import os
import re
import sys
import tempfile
import difflib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import simplify

STRIP = re.compile(r'/\*[\s\S]*?\*/|//[^\n]*')
DEF = re.compile(r'^(?:template <class \w+>\s*)?(?:static )?inline (?:\w+ ){1,2}\*?(?:(\w+)::)?(\w+)'
                 r'\(([^)]*)\)(?: const)?\s*\{\n([\s\S]*?)\n\}', re.M)
OWN = re.compile(r'^(?:static )?(?:inline )?(?:const )?(?:\w+ ){1,2}[*&]?(?:(\w+)::)?(\w+)'
                 r'\(([^)]*)\)(?: const)?\s*\{\n([\s\S]*?)\n\}', re.M)
TOKEN = re.compile(r'[A-Za-z_]\w*|\d[\w.]*|->|::|[^\s\w]')
WORDS = set('float int unsigned char void short long bool if else for while return switch case break'.split())


def params(text):
    names = []
    for part in text.split(','):
        m = re.search(r'(\w+)$', part.split('=')[0].strip())
        if m and m[1] != 'void':
            names.append(m[1])
    return names


def headers():
    members = collections.defaultdict(set)
    texts = []
    for path in glob.glob('include/game/**/*.h', recursive=True):
        text = STRIP.sub('', open(path, errors='replace').read())
        texts.append(text)
        for m in re.finditer(r'^(?:struct|class|union) (\w+)[^;{]*\{([\s\S]*?)^\}', text, re.M):
            members[m[1]] |= set(re.findall(r'\b(\w+)(?:\[\w+\])*\s*(?:\(|;)', m[2])) - WORDS
    found = []
    for text in texts:
        for cls, name, par, body in DEF.findall(text):
            lines = [x.strip() for x in body.split('\n') if x.strip()]
            if 2 <= len(lines) <= 14 and not any(x.startswith('return') for x in lines):
                found.append((cls, name, params(par), ' '.join(lines), False))
    return members, found, texts


def own(text, members):
    """(class, name, parameters, body, bare) of the functions defined in text;
    bare: the members are named without an object, as inside the class."""
    found = []
    for cls, name, par, body in OWN.findall(text):
        lines = [x.strip() for x in body.split('\n') if x.strip()]
        body = ' '.join(lines)
        if re.match(r'return [^;]{20,};$', body):
            body = body[7:-1]
        elif not 1 <= len(lines) <= 20 or 'return' in body or len(body) < 40:
            continue
        found.append((cls, name, params(par), body, False))
        if cls and set(TOKEN.findall(body)) & members[cls]:
            found.append((cls, name, params(par), body, True))
    return found


def pattern(cls, par, body, members, bare=False):
    out, seen, tokens = [], set(), TOKEN.findall(body)
    self_ref = lambda: '(?P=S)' if 'S' in seen else r'(?P<S>\w+)'
    for i, t in enumerate(tokens):
        prev = tokens[i - 1] if i else ''
        if t in par and prev not in ('.', '->'):
            out.append('(?P=P_%s)' % t if t in seen else r'(?P<P_%s>(?!\s)[^;{}]+?)' % t)
            seen.add(t)
        elif cls and t == 'this':
            out.append(self_ref())
            seen.add('S')
        elif bare and t in members.get(cls, ()) and prev not in ('.', '->', '::'):
            out.append(r'(?<!->)(?<![.])' + re.escape(t))
        elif cls and t in members[cls] and prev not in ('.', '->', '::'):
            out.append(self_ref() + r'\s*->\s*' + re.escape(t))
            seen.add('S')
        else:
            out.append(re.escape(t))
    return r'(?<![\w>.])' + r'\s*'.join(out)


def norm(text):
    text = re.sub(r'\n+\S+\.o:\s+file format.*', '', text)
    text = re.sub(r'^\s*[0-9a-f]+:', '', text, flags=re.M)
    return re.sub(r'\b[0-9a-f]+ <.*?>|<.*?>', '', text).split('\n')


def one(job):
    path, found, members, write, use_own, only = job
    text = start = open(path).read()
    hits, report = set(), []
    if use_own:
        found = [f for f in found + own(STRIP.sub('', text), members) if re.search(only, f[1])]
    for cls, name, par, body, bare in found:
        if max(re.findall(r'\w+', body), key=len) not in text:
            continue
        for m in re.finditer(pattern(cls, par, body, members, bare), text):
            head = text.rfind('\n}\n', 0, m.start())
            if len(m[0]) < 25 or re.search(r'\b%s\([^;{}]*\)(?: const)?\s*\{' % name, text[head:m.start()]):
                continue
            g = m.groupdict()
            owner = g['S'] + '->' if cls and g.get('S') else ''
            hits.add((m.start(), m.end(), '%s%s(%s)%s' % (owner, name, ', '.join(g.get('P_' + p) or '0' for p in par),
                                                    ';' if body.endswith((';', '}')) else '')))
    if not hits:
        return report
    command = simplify.command(path)

    def build(source):
        with tempfile.TemporaryDirectory() as tmp:
            made = simplify.build(command, path, source, tmp)
        return None if made is None else norm(made)
    base = build(text)
    for a, b, call in sorted(hits, reverse=True):
        trial = text[:a] + call + text[b:]
        made = build(trial)
        count = 'NC' if made is None else sum(x[0] in '+-' for x in difflib.unified_diff(base, made, n=0, lineterm=''))
        report.append('%s:%d %s %s' % (path, start[:a].count('\n') + 1, count, ' '.join(call.split())))
        if count == 0:
            text = trial
    if write and text != start:
        open(path, 'w').write(text)
    return report


def main():
    args = [a for a in sys.argv[1:] if a not in ('--apply', '--own')]
    if not args:
        sys.exit(__doc__)
    use_own, only = '--own' in sys.argv, args[1] if len(args) > 1 else ''
    members, found, texts = headers()
    if use_own:
        found = [f for text in texts for f in own(text, members) if ' ' in f[3] and not f[3].endswith((';', '}'))]
    if len(args) > 1:
        found = [f for f in found if re.search(args[1], f[1])]
    jobs = [(p, found, members, '--apply' in sys.argv, use_own, only) for p in sorted(glob.glob('src/game/**/*.cpp', recursive=True))
            if re.search(args[0], p)]
    with multiprocessing.Pool() as pool:
        for report in pool.imap_unordered(one, jobs):
            for line in report:
                print(line, flush=True)


if __name__ == '__main__':
    main()
