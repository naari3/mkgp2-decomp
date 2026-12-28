#!/usr/bin/env python3
"""Strip the `_pN` part suffixes tools/merge_tus.py leaves in a merged TU.

merge_tus.py suffixes every identifier of each part so that the parts'
headers cannot clash. Most of those names can lose the suffix again: locals,
members, and externs that every part declares the same way. This tool finds
them by compiling: a change is kept only when every function of the object
disassembles the same (relocation names compared after the unit's extab_user_renames.json
mapping, i.e. as they are linked)
and the data sections and defined symbols are unchanged.

Passes, each kept only when the object stays the same:
  1. strip names in batches (bisecting a failing batch down to the name);
  2. one definition for `typedef struct X_pN {...} X_pN;` blocks whose bodies
     agree, then pass 1 again;
  3. one prototype for an extern the parts declare differently: one of the
     parts' declarations, or the same with the differing pointer parameters
     as `void *` / `const void *`;
  4. repeated identical `extern` / one-line `typedef` lines kept once.

    python3 -I tools/strip_part_suffixes.py src/game/Item.cpp [--passes 1234] [--prune-renames]

Writes the file in place, prints what it did and the names that keep their
suffix. Then rebuild (`rm -f build/GNLJ82/main.dol && ninja`), check the
SHA-1, and drop the extab_user_renames.json entries whose `_pN` key no longer
is a symbol: `--prune-renames` does that from a raw compile (textual edit,
the file is never json.dump'ed).
C units only (merge_tus.py merges C units). One compile takes a few seconds;
a 3000-line TU with ~650 names finishes in under a minute.
"""
import argparse, collections, os, re, shlex, subprocess, sys, tempfile

OD = 'build/binutils/powerpc-eabi-objdump'
NM = 'build/binutils/powerpc-eabi-nm'


def unit_flags(src):
    nin = open('build.ninja').read()
    stem = re.sub(r'\.(c|cpp)$', '', os.path.relpath(src, 'src'))
    i = nin.index('build build/GNLJ82/src/' + stem + '.o:')
    blk = nin[i:nin.index('basefile', i)].replace('$\n', '')
    return re.search(r'cflags = (.*)', blk).group(1), re.search(r'mw_version = (\S+)', blk).group(1)


def unit_renames(src):
    """The unit's block of tools/extab_user_renames.json (read only)."""
    import json
    d = json.load(open('tools/extab_user_renames.json'))
    return {k: v for k, v in d.get(os.path.relpath(src), {}).items() if isinstance(v, str)}


class Compiler:
    def __init__(self, src):
        self.cf, self.ver = unit_flags(src)
        self.renames = unit_renames(src)
        self.ext = os.path.splitext(src)[1]
        self.dir = tempfile.mkdtemp(prefix='strip_part_')

    def obj(self, text):
        p = os.path.join(self.dir, 'w' + self.ext); o = os.path.join(self.dir, 'w.o')
        open(p, 'w').write(text)
        if os.path.exists(o):
            os.remove(o)
        r = subprocess.run('build/tools/wibo build/tools/sjiswrap.exe build/compilers/%s/mwcceppc.exe %s -c %s -o %s'
                           % (self.ver, self.cf, shlex.quote(p), shlex.quote(o)), shell=True, capture_output=True, text=True)
        if not os.path.exists(o) or 'rror' in r.stdout + r.stderr:
            return None
        return o

    def key(self, text):
        o = self.obj(text)
        if o is None:
            return None
        ren = self.renames
        # symbol names as they end up after tools/postprocess_extab_user.py
        norm = lambda t: re.sub(r'@\d+', '@', re.sub(r'[A-Za-z_$][\w$@.]*', lambda m: ren.get(m.group(0), m.group(0)), t))
        d = subprocess.run([OD, '-dr', '--no-show-raw-insn', o], capture_output=True, text=True).stdout
        d = '\n'.join(l.split(':', 1)[1] if re.match(r'\s+[0-9a-f]+:', l) else l for l in d.splitlines()[3:])
        s = subprocess.run([OD, '-s', '-j', '.data', '-j', '.sdata2', '-j', '.rodata', '-j', 'extab',
                            '-j', '.sdata', '-j', '.bss', o], capture_output=True, text=True).stdout
        sy = subprocess.run([NM, '-n', o], capture_output=True, text=True).stdout
        sy = sorted(norm(l.split(' ', 1)[1]) for l in sy.splitlines() if ' ' in l and ' U ' not in l)
        return norm(d), '\n'.join(s.splitlines()[3:]), sy


def bases_of(text):
    b = collections.defaultdict(set)
    for name, n in re.findall(r'\b([A-Za-z_]\w*?)_p(\d+)\b', text):
        b[name].add(n)
    return b


def strip_pass(cc, ref, text, batch=60):
    b = bases_of(text)
    order = sorted(b, key=lambda x: (len(b[x]), x))
    done, failed = [], []

    def apply(t, names):
        rx = re.compile(r'\b(' + '|'.join(map(re.escape, names)) + r')_p\d+\b')
        return rx.sub(r'\1', t)

    def go(names, t):
        t2 = apply(t, names)
        if cc.key(t2) == ref:
            done.extend(names); return t2
        if len(names) == 1:
            failed.append(names[0]); return t
        h = len(names) // 2
        return go(names[h:], go(names[:h], t))
    for k in range(0, len(order), batch):
        text = go(order[k:k + batch], text)
    print('strip: %d names lose the suffix, %d keep it' % (len(done), len(failed)))
    return text


def typedef_pass(cc, ref, text):
    blk = re.compile(r'^typedef (struct|union) (\w+?)_p(\d+) \{\n(.*?)\n\} \2_p\3;\n', re.S | re.M)
    groups = collections.defaultdict(list)
    for m in blk.finditer(text):
        groups[m.group(2)].append((m.group(0), re.sub(r'(\w)_p\d+\b', r'\1', m.group(4))))
    n = 0
    for name, lst in groups.items():
        if len({b for _, b in lst}) != 1:
            continue
        t = text
        for whole, _ in lst[1:]:
            t = t.replace(whole, '', 1)
        t = re.sub(r'\b%s_p\d+\b' % re.escape(name), name, t)
        if cc.key(t) == ref:
            text = t; n += 1
    print('typedef: %d struct types defined once' % n)
    return text


def proto_pass(cc, ref, text):
    names = sorted(set(re.findall(r'^extern [^;(]*?\b(\w+?)_p\d+\s*\(', text, re.M)))
    won = []
    for f in names:
        decl = re.compile(r'^extern [^;(]*?\b%s_p\d+\s*\([^;]*\);[ \t]*$' % re.escape(f), re.M)
        cands = []
        for d in decl.findall(text):
            c = re.sub(r'\b%s_p\d+\b' % re.escape(f), f, d)
            if c not in cands:
                cands.append(c)
        parsed = []
        for c in cands:
            m = re.match(r'extern (.*?)\b%s\s*\((.*)\);' % re.escape(f), c, re.S)
            if m:
                parsed.append((m.group(1).strip(), [x.strip() for x in m.group(2).split(',')]))
        ty = lambda x: re.sub(r'\s*\b\w+\s*$', '', x).replace(' ', '') if (len(x.split()) > 1 and re.search(r'\w\s*$', x)) else x.replace(' ', '')
        for ret, ps in list(parsed):
            out = []
            for k, x in enumerate(ps):
                if all(len(q) == len(ps) and ty(q[k]) == ty(x) for _, q in parsed):
                    out.append(x)
                elif '*' in x or '[' in x:
                    out.append(('const ' if 'const' in x else '') + 'void *')
                else:
                    out.append(x)
            g = 'extern %s%s(%s);' % ('void *' if '*' in ret else ret + ' ', f, ', '.join(out))
            if g not in cands:
                cands.append(g)
        for c in cands:
            t = decl.sub(lambda m: c, text)
            t = re.sub(r'\b%s_p\d+\b' % re.escape(f), f, t)
            if cc.key(t) == ref:
                text = t; won.append(c); break
    for c in won:
        print('proto:', c.replace('\n', ' '))
    print('proto: %d of %d callees get one declaration' % (len(won), len(names)))
    return text


def dup_pass(cc, ref, text):
    seen, out, d = set(), [], 0
    for l in text.split('\n'):
        if l.endswith(';') and (l.startswith('extern ') or (l.startswith('typedef ') and '{' not in l)):
            if l in seen:
                d += 1; continue
            seen.add(l)
        out.append(l)
    t = '\n'.join(out)
    if cc.key(t) == ref:
        print('dup: %d repeated declaration lines dropped' % d); return t
    print('dup: dropping repeated lines changes the object, skipped'); return text


def prune_renames(cc, src, text):
    o = cc.obj(text)
    syms = set(l.split()[-1] for l in subprocess.run([NM, o], capture_output=True, text=True).stdout.splitlines() if l.strip())
    p = 'tools/extab_user_renames.json'
    L = open(p).read().split('\n')
    head = '  "%s": {' % src
    if head not in L:
        print('renames: no block for', src); return
    a = L.index(head); out = L[:a + 1]; i = a + 1; drop = 0
    while not L[i].startswith('  }'):
        m = re.match(r'\s*"([^"]+)":', L[i])
        if m and re.search(r'_p\d+$', m.group(1)) and m.group(1) not in syms:
            drop += 1
        else:
            out.append(L[i])
        i += 1
    if out[-1].endswith(','):
        out[-1] = out[-1][:-1]
    open(p, 'w').write('\n'.join(out + L[i:]))
    print('renames: %d stale _pN entries dropped' % drop)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('src')
    ap.add_argument('--passes', default='1234')
    ap.add_argument('--prune-renames', action='store_true')
    ap.add_argument('--unit-src', help='take the compile flags of this unit (default: SRC itself)')
    a = ap.parse_args()
    cc = Compiler(a.unit_src or a.src)
    text = open(a.src).read()
    ref = cc.key(text)
    if ref is None:
        sys.exit('the unit does not compile as it is')
    if '1' in a.passes:
        text = strip_pass(cc, ref, text)
    if '2' in a.passes:
        text = strip_pass(cc, ref, typedef_pass(cc, ref, text))
    if '3' in a.passes:
        text = strip_pass(cc, ref, proto_pass(cc, ref, text))
    if '4' in a.passes:
        text = dup_pass(cc, ref, text)
    open(a.src, 'w').write(text)
    left = bases_of(text)
    print('left with a suffix (%d): %s' % (len(left), ' '.join(sorted(left))))
    if a.prune_renames:
        prune_renames(cc, a.src, text)


if __name__ == '__main__':
    main()
