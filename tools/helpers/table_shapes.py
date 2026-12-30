#!/usr/bin/env python3
"""List every data table of src/game with its shape and how it is read.

For each array defined at file scope (or static in a function) in src/game:
type, dimensions, and the distinct index expressions of its uses across
src/game and include/game. Flags:
  FLAT   one dimension, but an index multiplies or adds (`a * 2 + b`)
  SHORT  fewer index levels in use than dimensions (a row passed on)
  UNUSED no use by name
  CAST   its name is used behind a cast
  ID     bare numbers index it

    python3 -I tools/helpers/table_shapes.py [--flag FLAT] [--file PART] [NAME...]

Text only: a flag is a question, not a fault. Read the uses before changing
a declaration (docs/thread_tips.md, "Tables whose shape is wrong")."""
import argparse, glob, os, re, sys

DEF = re.compile(r'^[ \t]*((?:(?:extern|static|const|volatile|unsigned|signed|struct|"C"|enum)\s+)*[A-Za-z_][\w:]*(?:\s+(?:int|char|short|long|const))*(?:\s*\*+\s*(?:const\s+)?|\s+))'
                 r'([A-Za-z_]\w*)((?:\s*\[[^\]\n]*\])+)\s*(=|;)', re.M)


def strip(t):
    """blank comments and strings, keeping the length and lines"""
    def blank(m):
        s = m.group(0)
        if s[0] == '"':
            return '"' + ''.join('_' for _ in s[1:-1]) + '"'
        return re.sub(r'[^\n]', ' ', s)
    return re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"', blank, t, flags=re.S)


def indexes(t, pos):
    out = []
    while True:
        while pos < len(t) and t[pos] in ' \t\n':
            pos += 1
        if pos >= len(t) or t[pos] != '[':
            return out
        d, q = 0, pos
        while q < len(t):
            d += t[q] == '['
            d -= t[q] == ']'
            q += 1
            if not d:
                break
        out.append(re.sub(r'\s+', ' ', t[pos + 1:q - 1]).strip())
        pos = q


def load():
    fs = sorted(glob.glob('src/game/**/*.c*', recursive=True) + glob.glob('src/game/**/*.inc', recursive=True)
                + glob.glob('include/game/**/*.h', recursive=True))
    return {f: strip(open(f, encoding='utf-8', errors='replace').read()) for f in fs}


def tables(files):
    out = []
    for f, t in files.items():
        if f.startswith('include/') and '=' not in t:
            continue
        for m in DEF.finditer(t):
            if m.group(1).split()[0] in ('return', 'delete', 'goto', 'case', 'else', 'new', 'typedef'):
                continue
            if m.group(4) == ';' and ('extern' in m.group(1) or f.startswith('include/')):
                continue
            depth = t.count('{', 0, m.start()) - t.count('}', 0, m.start())
            local = depth > t[:m.start()].count('extern "_" {')
            if local and 'static' not in m.group(1):
                continue
            out.append((f, t.count('\n', 0, m.start()) + 1, ' '.join(m.group(1).split()), m.group(2),
                        indexes(t, m.start(3)), m.start(2), 'static' in m.group(1) or local))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('names', nargs='*')
    ap.add_argument('--flag')
    ap.add_argument('--file', default='')
    a = ap.parse_args()
    files = load()
    words = {}
    for f, t in files.items():
        for m in re.finditer(r'\b[A-Za-z_]\w+', t):
            words.setdefault(m.group(0), []).append((f, m.start(), m.end()))
    for f, line, ty, name, dims, at, private in tables(files):
        if a.file not in f or (a.names and name not in a.names):
            continue
        uses, flags = {}, set()
        for g, s, e in words.get(name, []):
            if private and g != f and f.endswith('.cpp') and not g.endswith('.inc'):
                continue
            t = files[g]
            if g == f and s == at:
                continue
            ls = t.rfind('\n', 0, s) + 1
            head = t[ls:s]
            if re.match(r'\s*extern\b', head):
                continue
            idx = indexes(t, e)
            key = ''.join('[%s]' % i for i in idx) or '(name)'
            if re.search(r'\([\w ]+\*\s*(const)?\)\s*&?$', head):
                key = 'CAST ' + key
                flags.add('CAST')
            uses[key] = uses.get(key, 0) + 1
            if len(dims) == 1 and idx and re.search(r'\*|[\w)\]] *[+|] *\w*[A-Za-z_]|<<|/|%', idx[0]):
                flags.add('FLAT')
            if idx and len(idx) < len(dims):
                flags.add('SHORT')
            if any(re.fullmatch(r'\d+', i) for i in idx):
                flags.add('ID')
        if not uses:
            flags.add('UNUSED')
        if a.flag and a.flag not in flags:
            continue
        shown = ' '.join('%s%s' % (k, '' if n == 1 else 'x%d' % n) for k, n in sorted(uses.items())[:12])
        print('%s:%d %s %s%s {%s} %s' % (f, line, ty, name, ''.join('[%s]' % d for d in dims), ','.join(sorted(flags)), shown))


if __name__ == '__main__':
    main()
