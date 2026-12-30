#!/usr/bin/env python3
"""Give functions declared in `extern "C" { }` blocks their C++ linkage back.

    python3 -I tools/helpers/unwrap_c_linkage.py include/game/clFlow.h ...

For every header (or .cpp) named, the `extern "C"` blocks and prefixes go,
together with those around the definitions and other declarations of the same
functions in src/ and include/. Functions that a C unit or the SDK defines or
calls keep C linkage: the script puts `extern "C"` before their declarations.
Then the tree is compiled, the mangled names are read from the objects,
symbols.txt gets them, and the link is checked against the original main.dol.
What does not fit is reported and the files are left as they are, to be
finished by hand or dropped with git checkout.
"""
import glob
import hashlib
import os
import re
import subprocess
import sys

DOL = 'build/GNLJ82/main.dol'
SHA = open('config/GNLJ82/build.sha1').read().split()[0]
SYMS = 'config/GNLJ82/symbols.txt'
NM = 'build/binutils/powerpc-eabi-nm'
TOKEN = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|[{}]', re.S)
BLOCK = re.compile(r'^extern "C" \{[^\n]*\n', re.M)
FUNC = re.compile(r'^(?:extern )?(?:const )?(?:(?:inline|unsigned|signed|struct|enum|class|union) )*'
                  r'[A-Za-z_][\w:]*[ \*&]+(?:const )?\*?(\w+)\((?!\*)', re.M)
INC = re.compile(r'#include "([^"]+)"')
SDKINC = re.compile(r'#include [<"](?!game/)')


def read(p):
    return open(p, encoding='latin-1', newline='').read()


def write(p, t):
    open(p, 'w', encoding='latin-1', newline='').write(t)


def block_end(t, pos):
    """Offset of the `}` that closes a block whose body starts at pos."""
    depth = 1
    for x in TOKEN.finditer(t, pos):
        if x[0] == '{':
            depth += 1
        elif x[0] == '}':
            depth -= 1
            if depth == 0:
                return x.start()
    return None


def blocks(t):
    """(start, body start, body end, end) of the extern "C" blocks."""
    out = []
    for m in BLOCK.finditer(t):
        e = block_end(t, m.end())
        if e is None:
            continue
        c = re.compile(r'\}[ \t]*(?:/\*[^\n]*?\*/|//[^\n]*)?[ \t]*\n?').match(t, e)
        out.append((m.start(), m.end(), e, c.end()))
    return out


def first_name(t, pos):
    m = FUNC.match(t[pos:pos + 400])
    return m[1] if m else None


def unwrap(t, keep, only=None, reach=()):
    """Drop the blocks; with `only`, those that hold one of these names, and
    take the includes of the headers in `reach` out of the others. SDK
    includes keep a block of their own. Every include stays where it is."""
    old = t
    k = 0
    while True:
        b = blocks(t)
        if k >= len(b):
            break
        s, bs, be, e = b[k]
        body = t[bs:be]
        guarded = t[:s].rstrip().endswith('__cplusplus')
        if guarded or only is not None and not set(FUNC.findall(body)) & only:
            out = [l for l in body.split('\n') if INC.match(l) and INC.match(l)[1] in reach]
            if out and not guarded:
                # close the block before each of them and open it again after it
                body = t[s:bs] + '\n'.join('}\n%s\nextern "C" {' % l if l in out else l for l in body.split('\n')) + t[be:e]
                body = re.sub(r'^extern "C" \{[^\n]*\n\s*\}[^\n]*\n', '', body, flags=re.M)
                t = t[:s] + body + t[e:]
                k += len(BLOCK.findall(body))
            else:
                k += 1
            continue
        body = FUNC.sub(lambda m: 'extern "C" ' + re.sub(r'^extern ', '', m[0]) if m[1] in keep else m[0], body)
        if any(SDKINC.match(l) for l in body.split('\n')):
            if not any(l.strip() and not SDKINC.match(l) for l in body.split('\n')):
                k += 1
                continue
            # wrap each run of them where it stands
            body = re.sub(r'(?:^#include [<"](?!game/)[^\n]*\n)+', lambda m: 'extern "C" {\n' + m[0] + '}\n', body, flags=re.M)
            k += len(BLOCK.findall(body))
        t = t[:s] + body + t[e:]
    t = re.sub(r'^extern "C" (?!\{)(?=[^\n]*\()',
               lambda m: '' if first_name(t, m.end()) not in keep and (only is None or first_name(t, m.end()) in only) else m[0], t, flags=re.M)
    return re.sub(r'\n{3,}', '\n\n', t) if t != old else old


def nm(objs):
    out = {}
    for i in range(0, len(objs), 200):
        r = subprocess.run([NM, '-A', *objs[i:i + 200]], capture_output=True, text=True).stdout
        for l in r.splitlines():
            m = re.match(r'(.+?):\s*[0-9a-f]* (\w) (\S+)$', l)
            if m:
                out.setdefault(m[1], []).append((m[2], m[3]))
    return out


def main():
    files = sys.argv[1:]
    pats = ('src/**/*.cpp', 'src/**/*.inc', 'src/**/*.h', 'include/game/**/*.h',
            'include/game/**/*.hpp', 'include/game/**/*.inc')
    text = {f: read(f) for g in pats for f in glob.glob(g, recursive=True)}
    names = set()
    for f in files:
        t = text[f]
        for s, bs, be, e in blocks(t):
            names |= set(FUNC.findall(t[bs:be]))
        names |= {first_name(t, m.end()) for m in re.finditer(r'^extern "C" (?!\{)', t, re.M)} - {None}
    # the headers that include one of the files
    reach = {f.replace('include/', '', 1) for f in files}
    size = 0
    while size != len(reach):
        size = len(reach)
        reach |= {f.replace('include/', '', 1) for f, x in text.items() if set(INC.findall(x)) & reach}
    # a block that holds one of the functions goes as a whole
    size = 0
    while size != len(names):
        size = len(names)
        for x in text.values():
            if 'extern "C" {' in x:
                for s, bs, be, e in blocks(x):
                    here = set(FUNC.findall(x[bs:be]))
                    if here & names:
                        names |= here
    objs = glob.glob('build/GNLJ82/src/**/*.o', recursive=True)
    c = [o for o in objs if not os.path.exists(o.replace('build/GNLJ82/', '')[:-2] + '.cpp')]
    keep = names & {n for l in nm(c).values() for _, n in l}
    names -= keep
    print(len(names), 'functions; stay C:', ' '.join(sorted(keep)) or 'none')
    changed = []
    for f, t in text.items():
        if 'extern "C"' not in t:
            continue
        if f in files:
            n = unwrap(t, keep)
        else:
            n = unwrap(t, keep, names, reach)
        if n != t:
            write(f, n)
            changed.append(f)
    print(len(changed), 'files changed')
    r = subprocess.run(['ninja', '-k', '0'], capture_output=True, text=True).stdout
    bad = re.findall(r'^FAILED: (\S+\.o)', r, re.M)
    if bad:
        print('do not compile:', *bad[:20])
        return 1
    new, used = {}, {}
    for o, l in nm(objs).items():
        for k, n in l:
            m = re.match(r'(\w+?)__F', n)
            if m and m[1] in names:
                (used if k == 'U' else new).setdefault(m[1], set()).add(n)
    s = read(SYMS)
    done, odd = {}, []
    for n in sorted(names):
        if len(new.get(n, ())) != 1:
            if re.search(r'^%s = ' % n, s, re.M):
                odd.append((n, 'defined as', sorted(new.get(n, ()))))
            continue
        g = next(iter(new[n]))
        if used.get(n, set()) - {g}:
            odd.append((n, 'called as', sorted(used[n] - {g}), 'defined as', g))
        s, k = re.subn(r'^%s = ' % n, g + ' = ', s, flags=re.M)
        if k == 1:
            done[n] = g
    write(SYMS, s)
    print(len(done), 'symbols renamed')
    for x in odd[:30]:
        print('check:', *x)
    for j in glob.glob('tools/*.json') + glob.glob('config/GNLJ82/*'):
        if j == SYMS or 'ghidra' in j or not os.path.isfile(j):
            continue
        t = read(j)
        hit = [n for n in done if re.search(r'(?<![\w.])%s(?!\w)' % n, t)]
        if hit:
            print('also named in', j + ':', *hit[:12])
    r = subprocess.run(['ninja', DOL], capture_output=True, text=True).stdout
    ok = 'FAILED' not in r and os.path.exists(DOL) and hashlib.sha1(open(DOL, 'rb').read()).hexdigest() == SHA
    if not ok:
        print('\n'.join(l for l in r.splitlines() if 'ndefined' in l or 'rror' in l or 'FAILED' in l)[:1500])
    print('main.dol matches' if ok else 'main.dol DIFFERS')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
