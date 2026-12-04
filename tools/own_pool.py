#!/usr/bin/env python3
"""Give a unit its own part of the .sdata2 float pool.

    python3 -I tools/own_pool.py --list                 # units that qualify
    python3 -I tools/own_pool.py game/Terrain.c ...     # convert these units
    python3 -I tools/own_pool.py --all [--skip REGEX] [--max N]

A unit qualifies when the pool objects its target code reads (SDA21
relocations of build/GNLJ82/obj/<unit>.o) are read by no other unit and form
one contiguous run inside one src/game/autodata/sdata2_*.c file. For such a
unit this does, per unit:

1. tools/pool_literals.py on every file that names one of the labels
   (`extern const float lbl_806Dxxxx` -> the literal);
2. compiles the unit with its ninja command into build/own_pool/ and checks
   that .text is byte-identical to the target object, that every literal
   lands on the address the target reads, and that the unit's .sdata2 is
   exactly the run's bytes;
3. on success cuts the run out of the autodata file (shortened, or split in
   two; the tail becomes sdata2_<HI>.c) and adds `.sdata2 start end` to the
   unit in splits.txt. On failure the sources are restored (git checkout) and
   the reason is printed.

Then build as usual (tools/helpers/b.sh twice, clean build before landing).
Not handled, reported as the reason: labels that are not float/double
scalars (strings need -rostr, arrays), a compiled pool shorter than the run
(padding in front of an 8-aligned neighbour), padding inside the pool, a
tail piece that holds an
8-aligned object but would not start 8-aligned. `@N` keys in
tools/extab_user_renames.json are carried over with tools/at_label_remap.py
(new literals renumber them).
"""
import collections
import json
import os
import re
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
VER = 'GNLJ82'
SPLITS = os.path.join(ROOT, 'config', VER, 'splits.txt')
SYMS = os.path.join(ROOT, 'config', VER, 'symbols.txt')
DOL = os.path.join(ROOT, 'orig', VER, 'sys', 'main.dol')
OBJDUMP = os.path.join(ROOT, 'build/binutils/powerpc-eabi-objdump')
TMP = os.path.join(ROOT, 'build', 'own_pool')
UNIT_RE = re.compile(r'^(\S+):\n((?:\t.*\n)+)', re.M)
DEF = re.compile(r'^(?!extern\b|#|/\*|\s|\}|typedef\b)[^\n=;(]*?\b(lbl_[0-9A-F]{8}|\w+)(?:\[[^\]\n]*\])*'
                 r'(?: __attribute__\(\(aligned\(8\)\)\))?\s*(=|;)', re.M)


def dol_reader():
    d = open(DOL, 'rb').read()
    offs = struct.unpack('>18I', d[0:0x48]); addrs = struct.unpack('>18I', d[0x48:0x90]); sizes = struct.unpack('>18I', d[0x90:0xD8])

    def rd(a, n):
        for o, ad, s in zip(offs, addrs, sizes):
            if ad <= a < ad + s:
                return d[o + a - ad:o + a - ad + n]
        raise KeyError(hex(a))
    return rd


class Elf:
    """Just enough of a big-endian ELF32 relocatable object."""

    def __init__(self, path):
        d = self.d = open(path, 'rb').read()
        shoff, = struct.unpack('>I', d[0x20:0x24]); shentsize, shnum, shstrndx = struct.unpack('>HHH', d[0x2E:0x34])
        self.sh = [struct.unpack('>10I', d[shoff + i * shentsize:shoff + i * shentsize + 40]) for i in range(shnum)]
        stro = self.sh[shstrndx][4]
        self.names = [self._s(stro + s[0]) for s in self.sh]
        self.syms = []; self.symsz = []
        for i, s in enumerate(self.sh):
            if s[1] == 2:  # SHT_SYMTAB
                so = self.sh[s[6]][4]
                for k in range(s[5] // 16):
                    n, v, z, info, other, shndx = struct.unpack('>IIIBBH', d[s[4] + k * 16:s[4] + k * 16 + 16])
                    self.syms.append((self._s(so + n), v, shndx, info))
                    self.symsz.append((self._s(so + n), v, shndx, info, z))

    def _s(self, o):
        return self.d[o:self.d.index(b'\0', o)].decode('latin1')

    def index(self, name):
        return self.names.index(name) if name in self.names else -1

    def data(self, name):
        i = self.index(name)
        if i < 0: return b''
        s = self.sh[i]
        return self.d[s[4]:s[4] + s[5]] if s[1] != 8 else b'\0' * s[5]

    def align(self, name):
        i = self.index(name)
        return self.sh[i][8] if i >= 0 else 1

    def relocs(self, name):
        i = self.index('.rela' + name)
        if i < 0: return []
        s = self.sh[i]
        return [struct.unpack('>IIi', self.d[s[4] + k * 12:s[4] + k * 12 + 12]) for k in range(s[5] // 12)]


def load():
    sp = open(SPLITS).read()
    units = UNIT_RE.findall(sp)
    auto = []; own = {}
    for u, body in units:
        m = re.search(r'\.sdata2\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)', body)
        if m:
            r = (int(m.group(1), 16), int(m.group(2), 16))
            if '/autodata/sdata2_' in u: auto.append((r, u))
            else: own[u] = r
    syms = []
    for l in open(SYMS):
        m = re.match(r'(\S+) = \.sdata2:0x([0-9A-F]+);', l)
        if m: syms.append((int(m.group(2), 16), m.group(1)))
    syms.sort()
    name2addr = {n: a for a, n in syms}
    use = collections.defaultdict(set)
    for u, body in units:
        if '/autodata/' in u: continue
        o = os.path.join(ROOT, 'build', VER, 'obj', re.sub(r'\.(c|cpp|cp|s|S)$', '', u) + '.o')
        if not os.path.exists(o): continue
        e = Elf(o)
        for off, info, add in e.relocs('.text'):
            n = e.syms[info >> 8][0]
            if n in name2addr: use[n].add(u)
    runs = []
    for (lo, hi), af in auto:
        ss = [s for s in syms if lo <= s[0] < hi]
        cur = None
        for i, (a, n) in enumerate(ss):
            us = sorted(use.get(n, ()))
            key = us[0] if len(us) == 1 else ('?' if not us else '*')
            end = ss[i + 1][0] if i + 1 < len(ss) else hi
            if cur and cur[0] == key: cur[2] = end; cur[3].append(n)
            else:
                cur = [key, a, end, [n], af, (lo, hi)]; runs.append(cur)
    byu = collections.defaultdict(list)
    for r in runs: byu[r[0]].append(r)
    cands = {u: rs[0] for u, rs in byu.items() if u not in ('?', '*') and len(rs) == 1 and u not in own}
    return cands, name2addr


def sh(cmd, **kw):
    return subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, **kw)


def compile_unit(unit):
    base = re.sub(r'\.(c|cpp|cp)$', '', unit)
    r = sh(['ninja', '-t', 'commands', 'build/%s/src/%s.o' % (VER, base)])
    lines = [l for l in r.stdout.split('\n') if ' -c src/%s ' % unit in l]
    if not lines: return None, 'no compile command'
    cmd = lines[-1].split(' && ')[0]
    out = os.path.join(TMP, base.replace('/', '__') + '.o')
    os.makedirs(TMP, exist_ok=True)
    if os.path.exists(out): os.remove(out)
    cmd = re.sub(r' -MMD', '', cmd)
    cmd, n = re.subn(r' -o \S+', ' -o ' + out, cmd)
    if n != 1: return None, 'compile command without -o'
    r = subprocess.run(cmd, shell=True, cwd=ROOT, capture_output=True, text=True)
    if not os.path.exists(out):
        msg = [l for l in (r.stdout + r.stderr).split('\n') if 'rror' in l or l.startswith('#   ')]
        return None, 'compile error: ' + ' | '.join(m.strip() for m in msg[:3])
    return out, None


def check(unit, obj, lo, hi, name2addr, rd):
    base = re.sub(r'\.(c|cpp|cp)$', '', unit)
    t = Elf(os.path.join(ROOT, 'build', VER, 'obj', base + '.o')); o = Elf(obj)
    if o.data('.text') != t.data('.text'): return 'text differs'
    pool = o.data('.sdata2')
    if not pool: return 'no .sdata2 in the compiled object (literals are not in this unit?)'
    if len(pool) > hi - lo: return 'compiled pool is longer than the run (%#x > %#x)' % (len(pool), hi - lo)
    if pool != rd(lo, len(pool)): return 'pool bytes differ (order of literals)'
    if len(pool) < hi - lo: return 'compiled pool is shorter than the run (%#x < %#x): padding or unused entries' % (len(pool), hi - lo)
    if lo % o.align('.sdata2'): return 'pool alignment %d but run starts at %#x' % (o.align('.sdata2'), lo)
    sd = o.index('.sdata2')
    # tools/postprocess_sdata2.py gives the literals the target's global names
    # and mwld then places each one by itself: padding inside the pool (a
    # double after an odd number of floats) is lost in the link
    ext = sorted((v, z) for n, v, shndx, info, z in o.symsz if shndx == sd and z)
    for (v, z), (v2, z2) in zip(ext, ext[1:]):
        if v + z < v2: return 'padding inside the pool at +%#x (mwld would close it)' % (v + z)
    tr = {off: (t.syms[info >> 8][0], add) for off, info, add in t.relocs('.text')}
    for off, info, add in o.relocs('.text'):
        n, v, shndx, _ = o.syms[info >> 8]
        if off not in tr: return 'relocation at %#x not in target' % off
        tn, tadd = tr[off]
        if shndx == sd:
            if tn not in name2addr or name2addr[tn] + tadd != lo + v + add:
                return 'literal at text+%#x reads %#x, target %s' % (off, lo + v + add, tn)
        elif tn in name2addr and lo <= name2addr[tn] < hi:
            return 'text+%#x still reads %s through a symbol' % (off, tn)
    return None


def carve(lo, hi, af, arange, name2addr):
    """Cut [lo, hi) out of autodata file `af` (unit path), update splits.txt."""
    ulo, uhi = arange
    path = os.path.join(ROOT, 'src', af)
    text = open(path).read()
    starts = []
    for m in DEF.finditer(text):
        if m.group(1) in name2addr and ulo <= name2addr[m.group(1)] < uhi:
            s = m.start()
            while True:
                prev = text.rfind('\n', 0, s - 1) + 1
                line = text[prev:s]
                if s > 0 and (line.startswith('/*') or line.startswith('//')): s = prev
                else: break
            starts.append((s, name2addr[m.group(1)]))
    starts.sort()
    if not starts: return 'no definitions recognised in ' + af
    if [a for s, a in starts] != sorted(a for s, a in starts): return 'definitions out of address order in ' + af
    head = text[:starts[0][0]]
    pieces = [(ad, text[s:(starts[i + 1][0] if i + 1 < len(starts) else len(text))]) for i, (s, ad) in enumerate(starts)]
    before = ''.join(p for ad, p in pieces if ad < lo)
    taken = [ad for ad, p in pieces if lo <= ad < hi]
    after = [(ad, p) for ad, p in pieces if ad >= hi]
    if not taken or taken[0] != lo: return 'run start %#x is not a definition in %s' % (lo, af)
    if after and after[0][0] != hi: return 'run end %#x is not a definition in %s' % (hi, af)
    # MWCC also gives .sdata2 alignment 8 for a char array of 8 bytes, so a
    # tail that does not start 8-aligned is only safe when nothing in it can
    # raise the section alignment
    if after and hi % 8 and any('aligned(8)' in p or re.search(r'\b(char|double|long long)\b', p) for ad, p in after):
        return 'tail of %s may be 8-aligned but would start at %#x' % (af, hi)
    sp = open(SPLITS).read()
    block = '%s:\n\t%-11s start:0x%08X end:0x%08X\n' % (af, '.sdata2', ulo, uhi)
    if block not in sp: return 'splits.txt entry of %s not in the expected form' % af
    newblocks = []

    def write(p_lo, p_hi, content, name):
        hdr, n = re.subn(r'0x[0-9A-F]{8}\.\.0x[0-9A-F]{8}', '0x%08X..0x%08X' % (p_lo, p_hi), head, count=1)
        open(os.path.join(ROOT, 'src', name), 'w').write(hdr + content.rstrip('\n') + '\n')
        newblocks.append('%s:\n\t%-11s start:0x%08X end:0x%08X\n' % (name, '.sdata2', p_lo, p_hi))
    os.remove(path)
    if before.strip(): write(ulo, lo, before, af)
    if after: write(hi, uhi, ''.join(p for ad, p in after), 'game/autodata/sdata2_%08X.c' % hi)
    sp = sp.replace(block, '\n'.join(newblocks).rstrip('\n') + '\n' if newblocks else '')
    sp = re.sub(r'\n{3,}', '\n\n', sp)
    open(SPLITS, 'w').write(sp)
    return None


def add_split(unit, lo, hi):
    sp = open(SPLITS).read()
    m = re.search(r'^%s:\n((?:\t.*\n)+)' % re.escape(unit), sp, re.M)
    line = '\t%-11s start:0x%08X end:0x%08X\n' % ('.sdata2', lo, hi)
    sp = sp[:m.end()] + line + sp[m.end():]
    open(SPLITS, 'w').write(sp)


def convert(unit, run, name2addr, rd, renames):
    key, lo, hi, names, af, arange = run
    at = any(k.startswith('@') for k in renames.get('src/' + unit, {}))
    args = ['git', 'grep', '-l', '-w'] + [x for n in names for x in ('-e', n)] + ['--', 'src', 'include', ':!src/game/autodata']
    files = [f for f in sh(args).stdout.split()]
    dirty = sh(['git', 'status', '--porcelain', '--'] + files).stdout.strip() if files else ''
    if dirty: return 'files already modified: ' + dirty.replace('\n', ' ')
    if at:
        # new literals renumber the unit's `@N` objects: carry the keys over
        r = sh([sys.executable, 'tools/at_label_remap.py', 'snapshot', 'src/' + unit])
        if r.returncode: return 'at_label_remap snapshot: ' + (r.stdout + r.stderr).strip()[-200:]
    for f in files:
        sh([sys.executable, '-I', 'tools/pool_literals.py', f, '%#x' % lo, '%#x' % hi])
    err = None
    left = sh(args).stdout.split()
    if left:
        r = sh(['git', 'grep', '-h', '-o', '-w'] + [x for n in names for x in ('-e', n)] + ['--'] + left)
        err = 'not float/double scalars: ' + ' '.join(sorted(set(r.stdout.split()))[:4])
    if not err:
        obj, err = compile_unit(unit)
    if not err:
        err = check(unit, obj, lo, hi, name2addr, rd)
    if not err and at:
        r = sh([sys.executable, 'tools/at_label_remap.py', 'apply', 'src/' + unit])
        if r.returncode: err = 'at_label_remap: ' + (r.stdout + r.stderr).strip()[-200:]
        else:
            r = sh([sys.executable, 'tools/at_label_remap.py', 'apply', '--write', 'src/' + unit])
            if r.returncode: err = 'at_label_remap --write: ' + (r.stdout + r.stderr).strip()[-200:]
    if not err:
        err = carve(lo, hi, af, arange, name2addr)
        if not err:
            add_split(unit, lo, hi)
            # tools/postprocess_sdata2.py must run again against the new target
            # object, and ninja does not know that
            built = os.path.join(ROOT, 'build', VER, 'src', re.sub(r'\.(c|cpp|cp)$', '', unit) + '.o')
            if os.path.exists(built): os.remove(built)
    if err and files:
        sh(['git', 'checkout', '--'] + files)
    return err


def main():
    a = sys.argv[1:]
    cands, name2addr = load()
    if '--list' in a:
        for u, r in sorted(cands.items(), key=lambda x: x[1][1]):
            print('%-55s 0x%08X..0x%08X %3d' % (u, r[1], r[2], len(r[3])))
        return
    skip = re.compile(a[a.index('--skip') + 1]) if '--skip' in a else None
    mx = int(a[a.index('--max') + 1]) if '--max' in a else 10 ** 9
    units = [u for u in a if not u.startswith('-') and u in cands or (u.endswith(('.c', '.cpp')) and not u.startswith('-'))]
    if '--all' in a:
        units = [u for u, r in sorted(cands.items(), key=lambda x: x[1][1]) if not (skip and skip.search(u))]
    rd = dol_reader()
    renames = json.loads(open(os.path.join(ROOT, 'tools', 'extab_user_renames.json')).read())
    done = 0
    for u in units:
        if done >= mx: break
        if u not in cands:
            print('SKIP %s: does not qualify (pool shared, split or already owned)' % u); continue
        # the autodata file may have been cut by an earlier unit of this run
        cands2, _ = (cands, None) if not done else load_ranges(cands)
        err = convert(u, cands2[u], name2addr, rd, renames)
        if err: print('FAIL %s: %s' % (u, err))
        else:
            done += 1
            print('OK   %s 0x%08X..0x%08X' % (u, cands[u][1], cands[u][2]))
        sys.stdout.flush()


def load_ranges(cands):
    """Refresh the autodata file and range of every run after splits.txt changed."""
    sp = open(SPLITS).read()
    auto = []
    for u, body in UNIT_RE.findall(sp):
        m = re.search(r'\.sdata2\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)', body)
        if m and '/autodata/sdata2_' in u: auto.append((int(m.group(1), 16), int(m.group(2), 16), u))
    out = {}
    for u, r in cands.items():
        hit = [(l, h, f) for l, h, f in auto if l <= r[1] and r[2] <= h]
        if hit: out[u] = [r[0], r[1], r[2], r[3], hit[0][2], (hit[0][0], hit[0][1])]
    return out, None


if __name__ == '__main__':
    main()
