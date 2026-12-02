#!/usr/bin/env python3
"""List fn_XXXXXXXX symbols that tools/extab_user_renames.json already ties to
exactly one real C++ Class::Method, as `fn_X=Class_Method` lines.

usage: python3 -I tools/name_from_extab.py [LO-HI ...]   (hex address ranges)

Constructors become Class_ctor, destructors Class_dtor. Skipped: templates,
placeholder method names (m0C, M2, Method1, v8, f4), view/part classes
(`*View`, `*_pN`); when several classes claim one symbol, the one with a
vtable (`__vt__` in symbols.txt) wins. Also skipped: names already in symbols.txt and names that would repeat.
Review the list, then apply it with a word-boundary rename over src, include,
config/GNLJ82/symbols.txt and the json (old name also as the `old__` prefix of
mangled keys); a unit file named after an old symbol has to move with it.
"""
import json, re, sys

def demangle(key):
    key = re.sub(r'^@\d+@', '', key)
    m = re.match(r'^(__ct|__dt|[A-Za-z]\w*?)__(?:Q2\d+\w+?)?(\d+)(.*)$', key)
    if not m:
        return None
    meth, n, rest = m[1], int(m[2]), m[3]
    cls = rest[:n]
    if len(cls) != n or not rest[n:].startswith('F') or '<' in cls:
        return None
    return cls, {'__ct': 'ctor', '__dt': 'dtor'}.get(meth, meth)

def main():
    ranges = [tuple(int(x, 16) for x in a.split('-')) for a in sys.argv[1:]] or [(0, 1 << 32)]
    data = json.load(open('tools/extab_user_renames.json'))
    found = {}
    def walk(d):
        for k, v in d.items():
            if isinstance(v, dict):
                walk(v)
            elif isinstance(v, str) and re.fullmatch(r'fn_80[0-9A-F]{6}', v) \
                    and not k.startswith(('fn_', '__sinit')):
                found.setdefault(v, set()).add(k)
    walk(data)
    existing = {l.split()[0] for l in open('config/GNLJ82/symbols.txt') if l.strip()}
    vtables = set(re.findall(r'^__vt__\d+(\w+) =', open('config/GNLJ82/symbols.txt').read(), re.M))
    out = []
    for sym, keys in sorted(found.items()):
        addr = int(sym[3:], 16)
        if not any(lo <= addr < hi for lo, hi in ranges):
            continue
        names = {d for d in map(demangle, keys) if d
                 and not re.fullmatch(r'm[0-9A-F]+|M\d+|Method\d+|v[0-9A-F]+|f\d+', d[1])
                 and not re.search(r'_p\d+$|View|view', d[0])}
        if len(names) > 1:
            # several views of one object: keep the class that has a vtable
            names = {d for d in names if d[0] in vtables}
        if len(names) != 1:
            continue
        cls, meth = names.pop()
        name = f'{cls}_{meth}'
        if name not in existing:
            out.append((sym, name))
    counts = {}
    for _, n in out:
        counts[n] = counts.get(n, 0) + 1
    for sym, n in out:
        if counts[n] == 1:
            print(f'{sym}={n}')

if __name__ == '__main__':
    main()
