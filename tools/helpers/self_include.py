#!/usr/bin/env python3
"""Make a unit include its own header and resolve the conflicts.

    python3 -I tools/helpers/self_include.py src/game/Unit.c[pp]

Adds `#include "game/Unit.h"` above the unit's first include and compiles
the unit. Each header declaration the compiler rejects ("redeclared",
"illegal function overloading") is first replaced by the definition's own
signature; that is kept only if the whole build still compiles and
main.dol keeps its SHA-1. Otherwise the declaration is the callers' view,
which their code needs, and it is hidden from the owner only:

    #ifndef UNIT_OWNER /* the callers' view; Unit.c defines it as `...` */
    <the declaration>
    #endif

with `#define UNIT_OWNER` above the include in the unit. A unit whose every
header declaration would be hidden is left alone, and so is one whose
compile error is not a declaration conflict. Needs a built tree (ninja).
"""
import os, re, shutil, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SHA_FILE = os.path.join(ROOT, 'config/GNLJ82/build.sha1')


def run(cmd):
    return subprocess.run(cmd, shell=True, capture_output=True, text=True, cwd=ROOT)


def target_sha():
    return open(SHA_FILE).read().split()[0]


def full_ok():
    r = run('ninja -k 0')
    if 'FAILED: build/GNLJ82/src' in r.stdout:
        return False
    sha = run('sha1sum build/GNLJ82/main.dol').stdout.split()[0]
    return sha == target_sha()


def compile_unit(obj):
    r = run('ninja ' + obj)
    return r.returncode == 0, r.stdout


def conflict_name(log, src):
    m = re.search(r"identifier '(\w+)", log)
    if m:
        return m.group(1)
    m = re.search(r'^#\s+(\d+):', log, re.M)
    if not m or 'illegal function overloading' not in log:
        return None
    ln = int(m.group(1))
    lines = open(os.path.join(ROOT, src)).read().split('\n')[max(0, ln - 6):ln]
    names = [n for n in re.findall(r'\b(\w+)\s*\(', '\n'.join(lines))
             if n not in ('if', 'for', 'while', 'return', 'sizeof', 'switch')]
    return names[-1] if names else None


def main():
    src = sys.argv[1]
    base = os.path.splitext(os.path.basename(src))[0]
    hdr = 'include/game/%s.h' % base
    mac = re.sub(r'[^A-Z0-9]', '_', base.upper()) + '_OWNER'
    obj = 'build/GNLJ82/' + os.path.splitext(src)[0] + '.o'
    S, H = os.path.join(ROOT, src), os.path.join(ROOT, hdr)
    orig_s, orig_h = open(S).read(), open(H).read()

    def restore():
        open(S, 'w').write(orig_s)
        open(H, 'w').write(orig_h)

    lines = orig_s.split('\n')
    first = next((i for i, l in enumerate(lines) if l.startswith('#include')), 0)
    lines.insert(first, '#include "game/%s.h"' % base)
    open(S, 'w').write('\n'.join(lines))

    hidden = []
    for _ in range(80):
        ok, log = compile_unit(obj)
        if ok:
            break
        name = conflict_name(log, src)
        h = open(H).read()
        new = re.sub(r'^([^\n/#]*\b' + str(name) + r'\b\s*\([^;]*\);)', r'/*XX \1 XX*/', h, count=1, flags=re.M)
        if not name or new == h:
            print('not a declaration conflict, left alone:', src)
            restore()
            return 1
        open(H, 'w').write(new)
        hidden.append(name)

    body = open(S).read()
    aligned = guarded = 0
    for decl in re.findall(r'^/\*XX (.*) XX\*/$', open(H).read(), re.M):
        name = re.search(r'(\w+)\s*\(', decl).group(1)
        m = re.search(r'^(?:extern "C" )?([A-Za-z_][^;{}()]*?\b' + name +
                      r'\s*\((?:[^()]|\([^()]*\))*\))\s*\n?\s*\{', body, re.M)
        sig = ' '.join(m.group(1).split()) + ';' if m else None
        h = open(H).read()
        if sig:
            open(H, 'w').write(h.replace('/*XX %s XX*/' % decl, sig, 1))
            if full_ok():
                aligned += 1
                print('  header takes the definition:', sig)
                continue
            open(H, 'w').write(h)
        h = open(H).read()
        note = 'as `%s`' % sig[:-1] if sig else 'differently'
        open(H, 'w').write(h.replace('/*XX %s XX*/' % decl, '#ifndef %s /* the callers\' view; %s defines it %s */\n%s\n#endif'
                                     % (mac, os.path.basename(src), note, decl), 1))
        guarded += 1
        print('  hidden in the owner:', name)

    nfun = len(re.findall(r'^[^#/\n][^;\n]*\w\s*\([^;]*\)\s*;', orig_h, re.M))
    if guarded and not aligned and guarded >= nfun:
        print('every declaration is a caller view, left alone:', src)
        restore()
        full_ok()
        return 2
    if guarded:
        inc = '#include "game/%s.h"' % base
        open(S, 'w').write(open(S).read().replace(inc, '#define %s\n%s' % (mac, inc), 1))
    if not full_ok():
        print('build or SHA-1 changed, put back:', src)
        restore()
        full_ok()
        return 1
    print('done', src, 'aligned', aligned, 'hidden', guarded)
    return 0


if __name__ == '__main__':
    sys.exit(main())
