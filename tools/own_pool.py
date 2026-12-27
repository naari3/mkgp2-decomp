#!/usr/bin/env python3
"""Give a unit its own part of the .sdata2 float pool.

    python3 -I tools/own_pool.py --list                 # units that qualify
    python3 -I tools/own_pool.py game/Terrain.c ...     # convert these units
    python3 -I tools/own_pool.py --all [--skip REGEX] [--max N]
    python3 -I tools/own_pool.py game/clFlow.cpp --lo 0x806D9880   # pool opens below the first named literal
    OWN_POOL_EXTEND=1 python3 -I tools/own_pool.py game/clCGameDK.cpp  # the unit owns the pool's start already
    OWN_POOL_RUN=0x806DA570 python3 -I tools/own_pool.py game/clEzNamCam2.cpp  # one of several runs
                                                    # (or the run ends where its owned part starts)

A unit qualifies when the pool objects its target code reads (SDA21
relocations of build/GNLJ82/obj/<unit>.o) are read by no other unit and form
one contiguous run inside one src/game/autodata/sdata2_*.c file. For such a
unit this does, per unit:

1. writes the labels as literals in every file that names one of them
   (`extern const float lbl_806Dxxxx` -> `1.5f`, `extern const char
   lbl_806Dxxxx[]` -> `"jobj.h"`; a string needs `-rostr`, which is added to
   the unit's configure.py line when it is not there);
2. compiles the unit with its ninja command into build/own_pool/ and checks
   that .text is byte-identical to the target object, that every literal
   lands on the address the target reads, and that the unit's .sdata2 is
   exactly the run's bytes;
3. on success cuts the run out of the autodata file (shortened, or split in
   two; the tail becomes sdata2_<HI>.c) and adds `.sdata2 start end` to the
   unit in splits.txt. On failure the sources are restored (git checkout) and
   the reason is printed.

Then build as usual (tools/helpers/b.sh twice, clean build before landing).
Not handled, reported as the reason: labels the sources declare as something
else than a float, a double, a float array read with constant indices or an
ASCII string, a compiled pool shorter than the run
(padding in front of an 8-aligned neighbour), a pool entry no code reads, a
file shared with another unit whose object would change, a tail piece that holds an
8-aligned object but would not start 8-aligned. `@N` keys in
tools/extab_user_renames.json are carried over by (section, offset) of the
object they name (new literals renumber them); `extern:lbl_806Dxxxx` keys of
the run are dropped.

After a run: build, delete build/GNLJ82/src/<unit>.o of every converted unit
once more, build again (the first build may compile a unit before dtk has
rewritten its target object, and tools/postprocess_sdata2.py reads that).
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
        # under -sym on there is one .text (and .rela.text) per source file
        out = []
        for i, nm in enumerate(self.names):
            if nm != '.rela' + name: continue
            s = self.sh[i]
            out += [struct.unpack('>IIi', self.d[s[4] + k * 12:s[4] + k * 12 + 12]) for k in range(s[5] // 12)]
        return out


_ALL = {}


def all_addrs():
    """Every symbols.txt name with its address (any section)."""
    if not _ALL:
        for l in open(SYMS):
            m = re.match(r'(\S+) = [.\w]+:0x([0-9A-F]+);', l)
            if m: _ALL[m.group(1)] = int(m.group(2), 16)
    return _ALL


EXTEND = {}
EXTEND_HI = {}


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
    sizes = {n: (syms[i + 1][0] - a if i + 1 < len(syms) else 4) for i, (a, n) in enumerate(syms)}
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
    # OWN_POOL_EXTEND=1: a unit that already owns the start of its pool (a
    # string or a conversion constant) and whose one run follows it directly
    # takes the run too; its .sdata2 line is widened
    if os.environ.get('OWN_POOL_EXTEND'):
        for u, rs in byu.items():
            if u in own and len(rs) == 1 and own[u][1] == rs[0][1]:
                cands[u] = rs[0]; EXTEND[u] = own[u][0]
            # or the run ends where the owned part starts (clCpop)
            elif u in own and len(rs) == 1 and rs[0][2] == own[u][0]:
                cands[u] = rs[0]; EXTEND_HI[u] = own[u][1]
    # OWN_POOL_RUN=0x806DA570: a unit with more than one run (its object also
    # reads another unit's constants through a shared inline function) takes
    # the run that starts there; the others stay labels
    if os.environ.get('OWN_POOL_RUN'):
        at = int(os.environ['OWN_POOL_RUN'], 16)
        for u, rs in byu.items():
            if u in ('?', '*') or u in own: continue
            for r in rs:
                if r[1] == at: cands[u] = r
    return cands, name2addr, sizes


def sh(cmd, **kw):
    return subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, **kw)


def compile_unit(unit, rostr=False):
    """Trial compile. Returns (object, error, whether -rostr had to be added)."""
    base = re.sub(r'\.(c|cpp|cp)$', '', unit)
    r = sh(['ninja', '-t', 'commands', 'build/%s/src/%s.o' % (VER, base)])
    lines = [l for l in r.stdout.split('\n') if ' -c src/%s ' % unit in l]
    if not lines: return None, 'no compile command', False
    cmd = lines[-1].split(' && ')[0]
    out = os.path.join(TMP, base.replace('/', '__') + '.o')
    os.makedirs(TMP, exist_ok=True)
    if os.path.exists(out): os.remove(out)
    cmd = re.sub(r' -MMD', '', cmd)
    cmd, n = re.subn(r' -o \S+', ' -o ' + out, cmd)
    if n != 1: return None, 'compile command without -o', False
    add = rostr and ' -rostr' not in cmd
    if add: cmd = cmd.replace(' -c src/', ' -rostr -c src/', 1)
    r = subprocess.run(cmd, shell=True, cwd=ROOT, capture_output=True, text=True)
    if not os.path.exists(out):
        msg = [l for l in (r.stdout + r.stderr).split('\n') if 'rror' in l or l.startswith('#   ')]
        return None, 'compile error: ' + ' | '.join(m.strip() for m in msg[:3]), False
    return out, None, add


def check(unit, obj, lo, hi, name2addr, rd, renames):
    base = re.sub(r'\.(c|cpp|cp)$', '', unit)
    t = Elf(os.path.join(ROOT, 'build', VER, 'obj', base + '.o')); o = Elf(obj)
    pool = o.data('.sdata2'); pad8 = None
    if not pool: return 'no .sdata2 in the compiled object (literals are not in this unit?)'
    # a pointer the unit defines in its pool (`const char *const p = "OFF"`
    # or the address of a named object) is a relocation in the object
    pool = bytearray(pool)
    for off, info, add in o.relocs('.sdata2'):
        if info & 0xFF != 1: return 'relocation type %d in .sdata2' % (info & 0xFF)
        n, v, shndx = o.syms[info >> 8][:3]
        if shndx == o.index('.sdata2'): to = lo + v  # a literal of the pool itself
        else:
            to = all_addrs().get(n)
            if to is None: return 'pointer in .sdata2 to %s, which has no address in symbols.txt' % (n or 'a local')
        pool[off:off + 4] = struct.pack('>I', to + add)
    pool = bytes(pool)
    # MSL's sqrtf keeps its constants as weak function-local statics at the
    # front of .sdata2 (clFlowGpPlease.cpp through <list>); nothing reads
    # them and mwld drops them, so the pool starts after them
    sd = o.index('.sdata2'); wskip = 0
    for n, v, shndx, info, z in sorted(o.symsz, key=lambda x: x[1]):
        if shndx == sd and info >> 4 == 2 and v == wskip and '$localstatic' in n: wskip = v + z
    pool = pool[wskip:]
    # literals that only weak copies of header inlines read (ChoicePanelInline.h:
    # the kept copy is the ChoicePanel unit's): mwld drops the copy, and the
    # literal, read by nothing then, goes with it, closing the pool
    ren0 = {k: v.split(':')[-1] for k, v in renames.items() if isinstance(v, str)}
    tnames = set(n for n, v, shndx, info, z in t.symsz if (info & 0xF) == 2)
    weakf = set(n for n, v, shndx, info, z in o.symsz if (info & 0xF) == 2 and info >> 4 == 2)
    readers = collections.defaultdict(set)
    for ti, nm in enumerate(o.names):
        if nm != '.text': continue
        fns = [(v, z, n) for n, v, shndx, info, z in o.symsz if shndx == ti and (info & 0xF) == 2 and z]
        for r in o.sh:
            if r[1] == 4 and r[7] == ti:
                for k in range(r[5] // 12):
                    off, ri, add = struct.unpack('>IIi', o.d[r[4] + k * 12:r[4] + k * 12 + 12])
                    n, v, shndx, _ = o.syms[ri >> 8]
                    if shndx != sd: continue
                    f = [fn for fv, fz, fn in fns if fv <= off < fv + fz]
                    readers[v + add].add(f[0] if f else None)
    for sec in ('.sdata', '.data', '.rodata', '.sdata2'):
        if o.index(sec) < 0: continue
        for off, info, add in o.relocs(sec):
            if o.syms[info >> 8][2] == sd: readers[o.syms[info >> 8][1] + add].add(None)
    cuts = []
    for n, v, shndx, info, z in sorted(o.symsz, key=lambda x: x[1]):
        rs = readers.get(v)
        if shndx == sd and z and v >= wskip and rs and all(f is not None and f in weakf and ren0.get(f, f) not in tnames for f in rs):
            cuts.append((v - wskip, (z + 3) & ~3))
    shift = lambda v: v - sum(cz for cv, cz in cuts if cv < v - wskip)
    for cv, cz in reversed(cuts): pool = pool[:cv] + pool[cv + cz:]
    if len(pool) > hi - lo: return 'compiled pool is longer than the run (%#x > %#x)' % (len(pool), hi - lo)
    if pool != rd(lo, len(pool)): return 'pool bytes differ (order of literals)'
    if len(pool) < hi - lo:
        # a string's odd length is padded to 4 by the linker; 4 more bytes of
        # zeros are padding in front of an 8-aligned neighbour, which carve()
        # accepts only when the tail piece is certain to be 8-aligned
        rest = rd(lo + len(pool), hi - lo - len(pool))
        if rest.strip(b'\0') or hi - lo - len(pool) >= 8 or (hi - ((lo + len(pool) + 3) & ~3)) and hi % 8:
            return 'compiled pool is shorter than the run (%#x < %#x): unused entries' % (len(pool), hi - lo)
        if hi - ((lo + len(pool) + 3) & ~3): pad8 = 'PAD8'
    if lo % o.align('.sdata2'): return 'pool alignment %d but run starts at %#x' % (o.align('.sdata2'), lo)
    sd = o.index('.sdata2')
    # tools/postprocess_sdata2.py names the literals the text reads; one that
    # nothing reads (the code that used it was optimised away) stays an
    # anonymous local and mwld strips it, closing the pool by its size
    # and it places each named literal by itself: padding inside the pool (a
    # double after an odd number of floats) is closed (TaMode_FrameUpdate.cpp
    # and clSpriteViewer.cpp lost 4 bytes that way)
    cutv = set(cv + wskip for cv, cz in cuts)
    ext = sorted((shift(v), z) for n, v, shndx, info, z in o.symsz if shndx == sd and z and v >= wskip and v not in cutv)
    for (v, z), (v2, z2) in zip(ext, ext[1:]):
        if ((v + z + 3) & ~3) < v2 and not os.environ.get('OWN_POOL_PADOK'): return 'padding inside the pool at +%#x (mwld closes it unless the rename entry has "#preserve_comment": "1"; rerun with OWN_POOL_PADOK=1 and add that key)' % (v + z)
    # read by code, or by data: the RTTI type name (`"clFlow"`) can open the
    # pool and only the class's typeinfo in .sdata points at it (clFlow.cpp)
    used = set(info >> 8 for sec in ('.text', '.sdata', '.data', '.rodata', '.sdata2') if o.index(sec) >= 0
               for off, info, add in o.relocs(sec))
    for i, (n, v, shndx, info) in enumerate(o.syms):
        if shndx == sd and n and (info & 0xF) == 1 and i not in used and v >= wskip:
            return 'pool entry at +%#x is read by no code (mwld would strip it)' % v
    # text, function by function (the built object may hold weak copies the
    # link drops, and its functions carry the compiler's names)
    ren = {k: v.split(':')[-1] for k, v in renames.items() if isinstance(v, str)}

    def funcs(e):
        # under -sym on a compiled object has one .text per source file
        out = {}
        for ti, nm in enumerate(e.names):
            if nm != '.text': continue
            sh = e.sh[ti]; text = e.d[sh[4]:sh[4] + sh[5]]; rl = []
            for r in e.sh:
                if r[1] == 4 and r[7] == ti:
                    rl += [struct.unpack('>IIi', e.d[r[4] + k * 12:r[4] + k * 12 + 12]) for k in range(r[5] // 12)]
            rl.sort()
            for n, v, shndx, info, z in e.symsz:
                if shndx == ti and (info & 0xF) == 2 and z:
                    body = bytearray(text[v:v + z]); rs = {}
                    for off, ri, add in rl:
                        if v <= off < v + z:
                            w = (off - v) & ~3
                            body[w:w + 4] = b'\0\0\0\0'
                            rs[off - v] = (ri & 0xFF, e.syms[ri >> 8], add)
                    out[n] = (bytes(body), rs)
        return out
    tf = funcs(t); of = {ren.get(n, n): x for n, x in funcs(o).items()}
    for fn, (tb, trs) in tf.items():
        if fn not in of: return 'function %s not found in the compiled object' % fn
        ob, ors = of[fn]
        if ob != tb or sorted(ors) != sorted(trs) or any(ors[k][0] != trs[k][0] for k in ors):
            return 'text differs in ' + fn
        for off, (ty, (n, v, shndx, _), add) in ors.items():
            tn, tadd = trs[off][1][0], trs[off][2]
            if shndx == sd:
                if tn not in name2addr or name2addr[tn] + tadd != lo + shift(v + add) - wskip:
                    return 'literal at %s+%#x reads %#x, target %s' % (fn, off, lo + shift(v + add) - wskip, tn)
            elif tn in name2addr and lo <= name2addr[tn] < hi:
                return '%s+%#x still reads %s through a symbol' % (fn, off, tn)
    return pad8


def carve(lo, hi, af, arange, name2addr, pad8=False):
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
    # the run may start with objects the unit defines itself (moved out of the
    # autodata file by hand: a named table in front of the literals)
    own = sorted(name2addr[n] for n in DEFINED if n in name2addr and lo <= name2addr[n] < hi)
    if not taken or (taken[0] != lo and not (own and own[0] == lo and own[-1] < taken[0])):
        return 'run start %#x is not a definition in %s' % (lo, af)
    if after and after[0][0] != hi: return 'run end %#x is not a definition in %s' % (hi, af)
    # MWCC also gives .sdata2 alignment 8 for a char array of 8 bytes, so a
    # tail that does not start 8-aligned is only safe when nothing in it can
    # raise the section alignment
    if after and hi % 8 and any('aligned(8)' in p or re.search(r'\b(char|double|long long)\b', p) for ad, p in after):
        return 'tail of %s may be 8-aligned but would start at %#x' % (af, hi)
    if pad8 and not (after and re.search(r'aligned\(8\)|\bdouble\b', ''.join(p for ad, p in after))):
        # make the tail 8-aligned: its first object gets the attribute (MWCC
        # ignores it on pointer types)
        if not after and not hi % 8:
            # the next unit owns its pool: fine when its own .sdata2 is 8-aligned
            m = re.search(r'^(\S+):\n(?:\t.*\n)*?\t\.sdata2 +start:0x%08X ' % hi, open(SPLITS).read(), re.M)
            bo = m and os.path.join(ROOT, 'build/GNLJ82/src', os.path.splitext(m.group(1))[0] + '.o')
            if bo and os.path.exists(bo) and Elf(bo).align('.sdata2') == 8: pad8 = False
            else: return 'pool ends 4 bytes before %#x and the unit there is not 8-aligned' % hi
        elif not after or hi % 8: return 'pool ends 4 bytes before %#x and nothing there can be 8-aligned' % hi
        if not pad8: first, n = '', 1
        else: first, n = re.subn(r'^(const (?:unsigned |signed )?(?:char|short|int|long|float) \w+(?:\[[^\]\n]*\])*)( =)',
                           r'\1 __attribute__((aligned(8)))\2', after[0][1], count=1, flags=re.M)
        if n != 1: return 'pool ends 4 bytes before %#x and the first object of the tail cannot take aligned(8)' % hi
        if pad8: after[0] = (after[0][0], '/* 8-aligned in the original: the unit before ends 4 bytes earlier */\n' + first)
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
    body = m.group(1)
    if '\t.sdata2 ' in body:  # widened (OWN_POOL_EXTEND)
        nb = re.sub(r'\t\.sdata2 .*\n', line, body)
        sp = sp[:m.start(1)] + nb + sp[m.end(1):]
    else:
        sp = sp[:m.end()] + line + sp[m.end():]
    open(SPLITS, 'w').write(sp)


C_ESC = {0x0A: '\\n', 0x09: '\\t', 0x0D: '\\r', 0x22: '\\"', 0x5C: '\\\\'}


def c_string(raw):
    """C literal for the NUL-terminated bytes `raw` (bytes 0x80.. as octal escapes), or None."""
    if b'\0' not in raw: return None
    body = raw[:raw.index(b'\0')]
    if raw[len(body):].strip(b'\0'): return None
    out = ''
    for c in body:
        if c in C_ESC: out += C_ESC[c]
        elif 0x20 <= c < 0x7F: out += chr(c)
        elif c >= 0x80: out += '\\%03o' % c  # SJIS bytes: three-digit octal never runs on
        else: return None
    if '??' in out: return None  # trigraphs
    return '"%s"' % out


DEFINED = set()  # labels a unit defines itself (see rewrite)


def rewrite(files, names, sizes, name2addr, rd):
    """Write the labels as literals in `files`. Returns (error, needs_rostr).

    The type comes from the declaration in the sources (the autodata file's
    type is a guess): float/double scalars, float arrays read with a constant
    index, char arrays that hold one plain ASCII string."""
    sys.path.insert(0, os.path.join(ROOT, 'tools'))
    import pool_literals
    srcs = {f: open(os.path.join(ROOT, f)).read() for f in files}
    alltext = '\n'.join(srcs.values())
    scalar = {}; array = {}; rostr = False; bad = []; fview = {}; defined = set()

    def flit(raw, dbl):
        t = pool_literals.lit(raw, dbl)
        # an infinity in the pool is a constant too large for its type
        if 'inf' in t: t = ('-' if t.startswith('-') else '') + ('1.0e999' if dbl else '1.0e39f')
        return t
    # another unit aliases its own label to this one to share a header
    al = [n for n in names if re.search(r'#\s*define\s+%s\b' % n, alltext)]
    if al: return '#define of %s: another unit shares the header, remove the alias by hand' % al[0], False
    FL = r'(?:float|f32)'; DB = r'(?:double|f64)'; CH = r'(?:unsigned char|signed char|char|u8|s8)'
    for n in names:
        if not re.search(r'\b%s\b' % n, alltext): continue
        # defined in the unit by hand (a table the unit's pool holds in
        # front of its literals): nothing to rewrite
        if re.search(r'^[^;\n]*\bconst\b[^;\n]*\b%s\b\s*(\[[^\]]*\])?\s*=' % n, alltext, re.M):
            defined.add(n); DEFINED.add(n); continue
        m = re.search(r'\bextern\s+(?:"C"\s+)?(?:(?:const|volatile|static)\s+)*(%s|%s|%s)\s+(?:const\s+)?[^;(){}]*?\b%s\b\s*(\[[^\]]*\])?' % (FL, DB, CH, n), alltext)
        if not m:
            # a float declared as an integer and read through a float view:
            # `*(float *)&L` or a macro defined as that
            mi = re.search(r'\bextern\s+(?:"C"\s+)?(?:const\s+)?(?:unsigned int|int|u32|s32|unsigned long)\s+(?:const\s+)?[^;(){}\[\]]*?\b%s\b\s*[,;]' % n, alltext)
            if mi and sizes[n] == 4:
                t = flit(rd(name2addr[n], 4), False)
                fview[n] = '(%s)' % t if t.startswith('-') else t
                continue
            bad.append(n); continue
        ty, arr = m.group(1), m.group(2)
        a = name2addr[n]
        if re.fullmatch(CH, ty):
            t = c_string(rd(a, sizes[n])) if arr else None
            if not t: bad.append(n); continue
            scalar[n] = t; rostr = True
        else:
            dbl = bool(re.fullmatch(DB, ty)); w = 8 if dbl else 4

            def one(k):
                t = flit(rd(a + k * w, w), dbl)
                return '(%s)' % t if t.startswith('-') else t
            if arr: array[n] = [one(k) for k in range(sizes[n] // w)]
            else: scalar[n] = one(0)
    if bad: return 'declared as something else than float, double or an ASCII string: ' + ' '.join(bad[:4]), False
    known = set(scalar) | set(array) | set(fview)
    VIEW = r'\(\s*\*\s*\(\s*(?:const\s+)?float\s*\*\s*\)\s*&\s*\(?\s*(\w+)\s*\)?\s*\)'
    vmac = [m.group(1) for m in re.finditer(r'#\s*define\s+(\w+)\((\w+)\)\s+' + VIEW, alltext) if m.group(2) == m.group(3)]
    # the labels by name: lbl_XXXXXXXX, or a name some session gave a pool
    # constant (FLOAT_deg2rad)
    KN = r'\b(?:%s)\b' % '|'.join(sorted(map(re.escape, known), key=len, reverse=True)) if known else r'\blbl_[0-9A-F]{8}\b'
    for f, src in srcs.items():
        def decl(m):
            parts = m.group(2).split(',')
            lab = [re.search(KN, q) for q in parts]
            keep = [q for q, l in zip(parts, lab) if not (l and l.group(0) in known)]
            if len(keep) == len(parts): return m.group(0)
            if not keep: return ''
            if keep[0] is not parts[0]:  # the type is spelled in front of the first name
                keep[0] = parts[0][:lab[0].start()] + keep[0].lstrip()
            return m.group(1) + ','.join(keep) + ';' + m.group(3) + '\n'
        src = re.sub(r'^([ \t]*extern\s+)([^;(){}\n]*%s[^;(){}\n]*);([^\n]*)\n' % KN, decl, src, flags=re.M)
        if fview:
            L = '(%s)' % '|'.join(map(re.escape, fview))
            for mac in vmac:
                src = re.sub(r'\b%s\(\s*%s\s*\)' % (re.escape(mac), L), lambda m: fview[m.group(1)], src)
            src = re.sub(r'\(\s*\*\s*\(\s*(?:const\s+)?float\s*\*\s*\)\s*&\s*\(?\s*%s\s*\)?\s*\)' % L, lambda m: fview[m.group(1)], src)
            src = re.sub(r'\*\s*\(\s*(?:const\s+)?float\s*\*\s*\)\s*&\s*%s\b' % L, lambda m: fview[m.group(1)], src)
        for n, vals in array.items():
            src = re.sub(r'\b%s\s*\[\s*(\d+)\s*\]' % n, lambda m: vals[int(m.group(1))] if int(m.group(1)) < len(vals) else m.group(0), src)
        src = re.sub(KN, lambda m: scalar.get(m.group(0), m.group(0)), src)
        src = re.sub(r'\((?:const )?char \*\)\s*(?=")', '', src)
        src = re.sub(r'\n{3,}', '\n\n', src)
        open(os.path.join(ROOT, f), 'w').write(src)
    return None, rostr


def add_rostr(unit):
    p = os.path.join(ROOT, 'configure.py'); c = open(p).read()
    m = re.search(r'^(\s*Object\(\w+, "%s")([^\n]*)\n' % re.escape(unit), c, re.M)
    if not m: return 'no configure.py line for ' + unit
    rest = m.group(2)
    if 'extra_cflags=[' in rest: rest = rest.replace('extra_cflags=[', 'extra_cflags=["-rostr", ', 1)
    else: rest = ', extra_cflags=["-rostr"]' + rest
    open(p, 'w').write(c[:m.start()] + m.group(1) + rest + '\n' + c[m.end():])
    return None


def drop_extern_renames(unit, lo, hi):
    """Remove `"@N": "extern:lbl_806Dxxxx"` entries of the unit for labels in
    [lo, hi): they turn the unit's own literal into a reference to the shared
    pool. Text edit (the file's layout is kept); returns how many went."""
    p = os.path.join(ROOT, 'tools', 'extab_user_renames.json'); t = open(p).read()
    a = t.find('  "src/%s": {\n' % unit)
    if a < 0: return 0
    b = t.index('\n  }', a)
    lines = t[a:b].split('\n'); out = []; n = 0
    for l in lines:
        m = re.match(r'\s*"[^"]+": "extern:lbl_([0-9A-F]{8})",?$', l)
        if m and lo <= int(m.group(1), 16) < hi: n += 1
        else: out.append(l)
    if not n: return 0
    if len(out) > 1: out[-1] = out[-1].rstrip(',')
    t = t[:a] + '\n'.join(out) + t[b:]
    json.loads(t)
    open(p, 'w').write(t)
    return n


SKIP_SEC = re.compile(r'^(\.text|\.sdata2|\.rela.*|\.symtab|\.strtab|\.shstrtab|\.comment|\.debug.*|\.line|\.mwcats.*|\.PPC\.EMB.*|)$')


def remap_keys(unit, old, new, lo, hi, keys, strict=False):
    """How the unit's `@N` rename keys move when the literals appear.

    An anonymous object is identified by (section, offset); every section but
    .text and .sdata2 must be byte-identical between the two raw objects (this
    also catches `-rostr` moving other strings). Returns (error, {old key: new
    key or None to drop})."""
    eo, en = Elf(old), Elf(new)

    def ex(e):
        # extab and extabindex objects by the function they belong to (the
        # tables grow when a helper becomes a function of its own)
        out = {}; rl = {off: e.syms[ri >> 8][0] for off, ri, add in e.relocs('extabindex')}
        ei, xi = e.index('extabindex'), e.index('extab')
        at = {(sh, v): n for n, v, sh, info in e.syms if sh in (ei, xi) and n.startswith('@')}
        ofs = {n: v for n, v, sh, info in e.syms if sh == xi}
        for off in range(0, len(e.data('extabindex')), 12):
            fn, tb = rl.get(off), rl.get(off + 8)
            if fn is None: continue
            if (ei, off) in at: out[at[(ei, off)]] = ('extabindex', fn)
            if tb is not None and tb.startswith('@'): out[tb] = ('extab', fn)
        return out
    exo, exn = ex(eo), ex(en)
    exn_r = {v: k for k, v in exn.items()}
    tables = eo.data('extab') != en.data('extab') or eo.data('extabindex') != en.data('extabindex')
    for nm in sorted(set(eo.names) | set(en.names)):
        if SKIP_SEC.match(nm) and not (strict and nm in ('.text', '.sdata2')): continue
        if nm in ('extab', 'extabindex') and tables and not strict: continue
        if eo.data(nm) != en.data(nm) or sorted(r[0] for r in eo.relocs(nm)) != sorted(r[0] for r in en.relocs(nm)):
            return 'section %s changes with the literals' % nm, None
    anon = re.compile(r'^(@\d+|[\w]+\$\d+)$')  # also __arraydtor$N and static locals
    osym = {n: (eo.names[sh], v) for n, v, sh, info in eo.syms if anon.match(n) and 0 < sh < len(eo.names)}
    nsym = {}
    for n, v, sh, info in en.syms:
        if anon.match(n) and 0 < sh < len(en.names): nsym.setdefault((en.names[sh], v), n)
    nnames = set(nsym.values())
    out = {}
    for k, val in keys.items():
        if not anon.match(k): continue
        if k not in osym:
            if k in nnames: out[k] = None  # named nothing before, would name a new object now
            continue
        sec, v = osym[k]
        if tables and not strict and sec in ('extab', 'extabindex'):
            if k not in exo or exo[k] not in exn_r: return 'rename key %s (%s) has no function to follow' % (k, sec), None
            if exn_r[exo[k]] != k: out[k] = exn_r[exo[k]]
            continue
        if sec == '.sdata2' and not strict:
            m = re.match(r'extern:lbl_([0-9A-F]{8})$', val) if isinstance(val, str) else None
            if m and lo <= int(m.group(1), 16) < hi: out[k] = None; continue
            if m or (isinstance(val, str) and ':' not in val):
                # a string literal another unit's pool holds (a shared RTTI name),
                # or the unit's own one renamed for other units' type_info:
                # it stays a literal, follow it to its new number by its bytes
                od = eo.data('.sdata2'); nd = en.data('.sdata2')
                want = od[v:od.find(b'\0', v) + 1] if b'\0' in od[v:] else b''
                hits = [n for (s2, v2), n in nsym.items() if s2 == '.sdata2' and want and nd[v2:v2 + len(want)] == want]
                if want and len(hits) == 1:
                    if hits[0] != k: out[k] = hits[0]
                    continue
            return 'rename key %s names a pool object as %s' % (k, val), None
        if (sec, v) not in nsym: return 'rename key %s (%s+%#x) has no object after the rewrite' % (k, sec, v), None
        if nsym[(sec, v)] != k: out[k] = nsym[(sec, v)]
    return None, out


def write_keys(unit, mapping):
    """Apply remap_keys' result to tools/extab_user_renames.json as a text edit."""
    if not mapping: return
    p = os.path.join(ROOT, 'tools', 'extab_user_renames.json'); t = open(p).read()
    a = t.index('  "src/%s": {\n' % unit); b = t.index('\n  }', a)
    lines = t[a:b].split('\n'); out = [lines[0]]
    for l in lines[1:]:
        m = re.match(r'(\s*)"([^"]+)"(: .*?),?$', l)
        if m and m.group(2) in mapping:
            nk = mapping[m.group(2)]
            if nk is None: continue
            l = '%s"%s"%s,' % (m.group(1), nk, m.group(3))
        elif m: l = l.rstrip(',') + ','
        out.append(l)
    if len(out) > 1: out[-1] = out[-1].rstrip(',')
    t = t[:a] + '\n'.join(out) + t[b:]
    d = json.loads(t)
    if len(d['src/' + unit]) != len(out) - 1: raise SystemExit('duplicate rename keys for ' + unit)
    open(p, 'w').write(t)


_DEPS = None


def dependents(paths):
    """Units (other than the owner) whose last compile read one of `paths`."""
    global _DEPS
    if _DEPS is None:
        _DEPS = collections.defaultdict(set); cur = None
        pre = 'build/%s/src/' % VER
        for l in sh(['ninja', '-t', 'deps']).stdout.split('\n'):
            if l and not l.startswith(' '):
                t = l.split(':')[0]; cur = t[len(pre):-2] if t.startswith(pre) and t.endswith('.o') else None
            elif cur and l.strip():
                d = l.strip()
                if d.startswith(ROOT + '/'): d = d[len(ROOT) + 1:]
                _DEPS[d].add(cur)
    out = set()
    for q in paths: out |= _DEPS.get(q, set())
    return out


def unit_of(base):
    for ext in ('.c', '.cpp', '.cp'):
        if os.path.exists(os.path.join(ROOT, 'src', base + ext)): return base + ext
    return None


def convert(unit, run, name2addr, rd, renames, sizes):
    key, lo, hi, names, af, arange = run
    keys = renames.get('src/' + unit, {})
    args = ['git', 'grep', '-l', '-w'] + [x for n in names for x in ('-e', n)] + ['--', 'src', 'include', ':!src/game/autodata']
    files = [f for f in sh(args).stdout.split()]
    dirty = sh(['git', 'status', '--porcelain', '--'] + files).stdout.strip() if files else ''
    if dirty: return 'files already modified: ' + dirty.replace('\n', ' ')
    old, err, _ = compile_unit(unit)
    if err: return 'before the rewrite: ' + err
    os.replace(old, old + '.before'); old += '.before'
    # other units that read a file about to change (a shared header): their
    # code must not change at all, and their `@N` keys move too
    others = sorted(x for x in (unit_of(b) for b in dependents(files)) if x and x != unit)
    if len(others) > 16: return 'a file to rewrite is read by %d other units' % len(others)
    before = {}
    for u2 in others:
        o2, e2, _ = compile_unit(u2)
        if e2: return 'before the rewrite, %s: %s' % (u2, e2)
        os.replace(o2, o2 + '.before'); before[u2] = o2 + '.before'
    err, rostr = rewrite(files, names, sizes, name2addr, rd)
    if not err:
        rest = [n for n in names if n not in DEFINED]
        left = sh(['git', 'grep', '-l', '-w'] + [x for n in rest for x in ('-e', n)] + ['--', 'src', 'include', ':!src/game/autodata']).stdout.split() if rest else []
        if left: err = 'label still named after the rewrite in ' + ' '.join(left[:3])
    if not err:
        obj, err, rostr = compile_unit(unit, rostr)
    pad8 = False; mapping = None
    if not err:
        err, mapping = remap_keys(unit, old, obj, lo, hi, keys)
    if not err:
        ren2 = {mapping.get(k, k): v for k, v in keys.items() if mapping.get(k, k) is not None}
        err = check(unit, obj, EXTEND.get(unit, lo), EXTEND_HI.get(unit, hi), name2addr, rd, ren2)
        if err == 'PAD8': err, pad8 = None, True
    maps2 = {}
    for u2 in others:
        if err: break
        o2, e2, _ = compile_unit(u2)
        if e2: err = 'after the rewrite, %s: %s' % (u2, e2); break
        e2, maps2[u2] = remap_keys(u2, before[u2], o2, 0, 0, renames.get('src/' + u2, {}), strict=True)
        if e2: err = 'shared file changes %s: %s' % (u2, e2)
    if not err:
        err = carve(lo, hi, af, arange, name2addr, pad8)
        if not err:
            add_split(unit, EXTEND.get(unit, lo), EXTEND_HI.get(unit, hi))
            write_keys(unit, mapping)
            for u2, m2 in maps2.items(): write_keys(u2, m2)
            drop_extern_renames(unit, lo, hi)
            if rostr:
                e2 = add_rostr(unit)
                if e2: print('NOTE %s: %s (add "-rostr" by hand)' % (unit, e2))
            # tools/postprocess_sdata2.py must run again against the new target
            # object, and ninja does not know that: delete the built object, and
            # once more after the first build (ninja may compile before dtk has
            # written the new target object)
            built = os.path.join(ROOT, 'build', VER, 'src', re.sub(r'\.(c|cpp|cp)$', '', unit) + '.o')
            if os.path.exists(built): os.remove(built)
    if err and files and not os.environ.get('OWN_POOL_KEEP'):  # OWN_POOL_KEEP=1: leave the rewritten sources to look at
        sh(['git', 'checkout', '--'] + files)
    return err


def main():
    a = sys.argv[1:]
    cands, name2addr, sizes = load()
    if '--list' in a:
        for u, r in sorted(cands.items(), key=lambda x: x[1][1]):
            print('%-55s 0x%08X..0x%08X %3d' % (u, r[1], r[2], len(r[3])))
        return
    skip = re.compile(a[a.index('--skip') + 1]) if '--skip' in a else None
    mx = int(a[a.index('--max') + 1]) if '--max' in a else 10 ** 9
    units = [u for u in a if not u.startswith('-') and u in cands or (u.endswith(('.c', '.cpp')) and not u.startswith('-'))]
    if '--lo' in a:
        # the pool starts below the first literal the source names, e.g. at
        # the RTTI type name string: `--lo 0x806D9880` (one unit only)
        lo = int(a[a.index('--lo') + 1], 16)
        for u in units:
            if u in cands: r = list(cands[u]); r[1] = lo; cands[u] = tuple(r) if isinstance(cands[u], tuple) else r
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
        err = convert(u, cands2[u], name2addr, rd, renames, sizes)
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
