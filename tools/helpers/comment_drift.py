#!/usr/bin/env python3
"""Find comments left above the wrong function, mostly after a file's
function order was reversed (-inline deferred) or functions were merged,
moved or turned into members.

    python3 -I tools/helpers/comment_drift.py [--check NAME,...] [FILE ...]

Without files it reads every src/game .c/.cpp/.inc. Run it from the
repository root. Checks (all by default):

  name     a comment whose first word names another function defined in
           the same file ("Foo: ..." above Bar).
  addr     a comment above a function quoting the address of a different
           function ("@ 0x...", "(0x...)"), by config/GNLJ82/symbols.txt.
  banner   a "/* ==== Name (0x...) ====" heading whose function is not
           defined in the 60 lines below it, or with no function at that
           address.
  side     "Foo above" / "Foo below" / "Foo, defined below" where Foo is
           defined only on the other side.
  self     a comment of a member function (above it or in its body) that
           says `self` while the body uses `this`.

Every hit is a lead, not a verdict: read the lines before changing them.
Several hits are deliberate (a comment that explains how one function
relates to the next, a free function that calls itself `self`).
"""
import collections
import glob
import re
import sys

DEF_RE = re.compile(r'^(?:extern "C" |static |inline |extern "C\+\+" )*'
                    r'[\w\s\*&<>:,]*?\b((?:\w+::)?~?\w+)\s*\([^;]*$')
SKIP_WORDS = {'The', 'A', 'An', 'This', 'Each', 'Only', 'One', 'Two', 'Kart',
              'Item', 'Note', 'Returns', 'Called', 'Same'}


def is_def_line(l):
    return (l and not l[0].isspace() and '(' in l
            and not l.startswith(('/', '#', '}', 'typedef', 'return'))
            and not l.rstrip().endswith(';'))


def definitions(L):
    defs = collections.defaultdict(list)
    for i, l in enumerate(L):
        if is_def_line(l):
            m = DEF_RE.match(l)
            if m:
                n = m.group(1)
                defs[n.split('::')[-1]].append(i)
                if '::' in n:
                    defs[n].append(i)
    return defs


def comment_above(L, i):
    """(first line index, text) of the comment block ending right above i."""
    j = i - 1
    if j < 0 or not L[j].rstrip().endswith('*/'):
        return None, ''
    k = j
    while k > 0 and '/*' not in L[k]:
        k -= 1
    return k, ' '.join(L[k:j + 1])


def load_symbols():
    byname = collections.defaultdict(set)
    byaddr = {}
    for l in open('config/GNLJ82/symbols.txt'):
        m = re.match(r'(\S+) = \.text:0x([0-9A-F]+);.*size:0x([0-9A-F]+)', l)
        if not m:
            continue
        a = int(m.group(2), 16)
        sym = m.group(1)
        byaddr[a] = (sym, int(m.group(3), 16))
        if sym.startswith('__ct__'):
            base = re.sub(r'^__ct__\d+', '', sym).split('F')[0]
        elif sym.startswith('__dt__'):
            base = '~' + re.sub(r'^__dt__\d+', '', sym).split('F')[0]
        elif sym.startswith('__'):
            base = sym
        else:
            base = sym.split('__')[0]
        byname[base].add(a)
    return byname, byaddr


def check_name(f, L, defs, out):
    for name, idxs in defs.items():
        if '::' in name:
            continue
        for i in idxs:
            k, text = comment_above(L, i)
            if k is None:
                continue
            first = L[k].split('/*', 1)[1].strip()
            m = re.match(r'^(?:\w+::)?(~?[A-Za-z_]\w+)(?:\s*\(|:|\s+@| \(0x)', first)
            if not m:
                continue
            subj = m.group(1)
            if subj != name and subj not in SKIP_WORDS and subj in defs:
                out.append(f"{f}:{k + 1}: name: comment names {subj}, above {name}")


def check_addr(f, L, syms, out):
    byname, byaddr = syms
    for i, l in enumerate(L):
        if not is_def_line(l):
            continue
        m = DEF_RE.match(l)
        if not m:
            continue
        name = m.group(1)
        parts = name.split('::')
        if parts[-1].startswith('~'):
            key = '~' + parts[0]
        else:
            key = parts[-1]
        own = byname.get(key, set())
        if not own:
            continue
        k, text = comment_above(L, i)
        if k is None:
            continue
        addrs = [int(x, 16) for x in
                 re.findall(r'(?:@ ?|\()0x(8[0-9A-Fa-f]{7})\b(?!\.\.)', text)]
        if not addrs:
            continue
        a = addrs[0]
        if a in own or any(o <= a < o + byaddr[o][1] for o in own):
            continue
        other = byaddr.get(a, ('?', 0))[0]
        out.append(f"{f}:{k + 1}: addr: comment quotes 0x{a:08X} ({other}), above {name}")


def check_banner(f, L, syms, out):
    byaddr = syms[1]
    for i, l in enumerate(L):
        m = re.search(r'/\* =+ (.*?)\(?(0x[0-9a-fA-F]{8})\)? ?=+', l)
        if not m or '..' in l:
            continue
        a = int(m.group(2), 16)
        if a not in byaddr:
            out.append(f"{f}:{i + 1}: banner: no function at {m.group(2)}")
            continue
        sym = byaddr[a][0]
        if sym.startswith('__dt__'):
            continue
        base = sym.split('__')[0] if not sym.startswith('__') else sym
        if base not in '\n'.join(L[i + 1:i + 60]):
            out.append(f"{f}:{i + 1}: banner: {sym} is not defined below it")


def check_side(f, L, defs, out):
    pat = re.compile(r'\b((?:\w+::)?~?\w+)(?:\(\))?\s*(?:\([^)]*\))?,?\s*'
                     r'(?:is |are )?(?:defined |emitted )?(above|below)\b')
    for i, l in enumerate(L):
        for m in pat.finditer(l):
            n = m.group(1)
            if n not in defs:
                continue
            ds = defs[n]
            if m.group(2) == 'above' and all(d > i for d in ds):
                out.append(f"{f}:{i + 1}: side: says {n} is above; defined at line {ds[0] + 1}")
            if m.group(2) == 'below' and all(d < i for d in ds):
                out.append(f"{f}:{i + 1}: side: says {n} is below; defined at line {ds[0] + 1}")


def check_self(f, L, out):
    for i, l in enumerate(L):
        m = re.match(r'^[\w\s\*&]*?\b(\w+)::(~?\w+)\s*\([^;]*$', l)
        if not m or 'self' in l:
            continue
        j = i - 1
        above = []
        while j >= 0 and (L[j].strip().startswith(('*', '/*')) or L[j].strip().endswith('*/')):
            above.append(L[j])
            j -= 1
        k = i + 1
        body = []
        while k < len(L) and L[k] != '}':
            body.append(L[k])
            k += 1
        b = '\n'.join(body)
        code = re.sub(r'/\*.*?\*/|//.*', '', b, flags=re.S)
        said = re.search(r'\bself\b', ' '.join(above)) or re.search(r'/\*[^*]*\bself\b|//.*\bself\b', b)
        if said and not re.search(r'\bself\b', code):
            out.append(f"{f}:{i + 1}: self: comment of {m.group(1)}::{m.group(2)} says self")


def main():
    args = sys.argv[1:]
    checks = {'name', 'addr', 'banner', 'side', 'self'}
    if args[:1] == ['--check']:
        checks = set(args[1].split(','))
        args = args[2:]
    files = args or sorted(glob.glob('src/game/**/*.c*', recursive=True)
                           + glob.glob('src/game/**/*.inc', recursive=True))
    syms = load_symbols() if checks & {'addr', 'banner'} else None
    out = []
    for f in files:
        L = open(f, errors='replace').read().split('\n')
        defs = definitions(L)
        if 'name' in checks:
            check_name(f, L, defs, out)
        if 'addr' in checks:
            check_addr(f, L, syms, out)
        if 'banner' in checks:
            check_banner(f, L, syms, out)
        if 'side' in checks:
            check_side(f, L, defs, out)
        if 'self' in checks:
            check_self(f, L, out)
    print('\n'.join(out))


if __name__ == '__main__':
    main()
