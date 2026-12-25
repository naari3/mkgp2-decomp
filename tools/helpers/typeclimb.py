#!/usr/bin/env python3
"""Try int against long for every type a function touches, headers included.

`int` and `s32` (long) have the same size but are different types to copy
propagation and to CSE, so one wrong member type in a header can keep a
plain form from matching. This reads the project headers the unit reaches,
finds the declarations of every name the function text uses (members,
globals, functions, parameters) and flips their integer types: one name at
a time, all at once, then random sets, then from the best set on. The unit is
compiled with changed copies of the headers; the tree is not touched.

    exec(open('tools/helpers/typeclimb.py').read())
    typeclimb('src/game/X.cpp', natural_text, 'Function_Symbol', first, last)

`first` and `last` are text positions around the function and its helpers.
Prints the names that help. A flip is a question about the real type of the
member: settle it in the header, then check every unit that includes it."""
import os, random, re
exec(open('tools/helpers/formclimb.py').read())

_FLIP = {'int': 'long', 'signed int': 'long', 's32': 'int', 'long': 'int', 'BOOL': 'long', 'u32': 'unsigned int',
         'unsigned int': 'unsigned long', 'unsigned long': 'unsigned int', 'unsigned': 'unsigned long'}
_TY = r'(?<![\w<])(unsigned int|unsigned long|signed int|unsigned|int|s32|long|u32|BOOL)(?= (?!int\b|long\b|char\b|short\b))'


def headers(text, here, seen):
    """every project header the text reaches, {path under include/: text}"""
    for name in re.findall(r'^[ \t]*#[ \t]*include[ \t]*[<"]([^">]+)[">]', text, flags=re.M):
        for q in (os.path.normpath(os.path.join(here, name)), 'include/' + name):
            if os.path.isfile(q) and q.startswith('include/'):
                if q not in seen:
                    seen[q] = open(q, encoding='utf-8', errors='surrogateescape').read()
                    headers(seen[q], os.path.dirname(q), seen)
                break
    return seen


def typeclimb(src, text, fn, first, last, secs=50, workers=1, tmp='/tmp/typeclimb', seed=1):
    window = text[first:last]
    names = set(re.findall(r'[A-Za-z_]\w*', re.sub(r'/\*.*?\*/|//[^\n]*|"[^"\n]*"', '', window, flags=re.S)))
    files = headers(text, os.path.dirname(src), {})
    files[''] = text
    group = {}
    for path, t in files.items():
        for m in re.finditer(_TY + r' *[*&]* *(\w+)(?= *[;\[(,=):])', t):
            if m[2] in names and (path or first <= m.start() < last or m[2] not in group):
                group.setdefault(m[2], []).append((path, m.start(1), m.end(1), m[1]))
    keys = sorted(group)

    def make(on):
        """(unit text, {header: text}) with these names flipped"""
        out = {}
        for path, a, b, t in sorted((x for k in on for x in group[k]), key=lambda x: (x[0], -x[1])):
            u = out.get(path, files[path])
            out[path] = u[:a] + _FLIP[t] + u[b:]
        return out.pop('', text), out
    score, _ = scorer(src, fn, workers, tmp)
    end, rnd = time.time() + secs, random.Random(seed)
    res = {}

    def run(sets):
        sets = [s for s in dict.fromkeys(sets) if s not in res]
        with ThreadPoolExecutor(workers) as ex:
            for s, r in zip(sets, ex.map(lambda s: score(*make(s)) if time.time() < end else None, sets)):
                if r is not None:
                    res[s] = r
    run([frozenset()])
    base = res.get(frozenset())
    run([frozenset([k]) for k in keys])
    single = len(res)
    run([frozenset(keys)])
    while time.time() < end and min(res.values()):
        best = min(res.values())
        top = [s for s in res if res[s] == best]
        new = [frozenset(rnd.choice(top) ^ {k for k in keys if rnd.random() < 1.5 / max(len(keys), 1)}) for _ in range(8)]
        new += [frozenset(k for k in keys if rnd.random() < .4) for _ in range(4)]
        before = len(res)
        run(new)
        if len(res) == before and len(keys) < 6:
            break
    best = min(res.values())
    win = min((s for s in res if res[s] == best), key=len)
    print('%s: %d names, %d singles, %d sets built, natural %s, best %s %s' % (
        fn, len(keys), single - 1, len(res), base, best,
        ['%s (%s)' % (k, '/'.join(sorted({t for _, _, _, t in group[k]}))) for k in sorted(win)] if best < base else ''), flush=True)
    return best, win, make(win)
