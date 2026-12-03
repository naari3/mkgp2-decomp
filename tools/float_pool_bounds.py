#!/usr/bin/env python3
"""Find translation-unit boundaries from the float literal pool.

CW keeps one copy of each float/double literal per translation unit and
emits them into .sdata2 in order of first use.  So when a function loads
a value from a pool address although the same value already sits at a lower
address used since the last boundary, that function starts a new TU.

  python3 -I tools/float_pool_bounds.py              # every boundary found
  python3 -I tools/float_pool_bounds.py LO HI        # only inside a range
  python3 -I tools/float_pool_bounds.py --check      # units of splits.txt
                                                     # that span a boundary
  python3 -I tools/float_pool_bounds.py --groups     # units that read the same
                                                     # pool entry: one TU

A boundary is reported as the range of addresses it can lie in: from the
end of the last function that read the old pool to the function that
proves the new one.  Functions in between read no literal.

Limits: a named `const float` that is defined at file level is not a
literal and may repeat a value (false boundary); a TU without float
literals is invisible (missing boundary).  Treat the output as evidence,
then confirm with the order of .rodata/.data and the extab.
"""
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DOL = os.path.join(ROOT, 'orig/GNLJ82/sys/main.dol')
SYMS = os.path.join(ROOT, 'config/GNLJ82/symbols.txt')
SPLITS = os.path.join(ROOT, 'config/GNLJ82/splits.txt')


def load():
    d = open(DOL, 'rb').read()
    offs = struct.unpack('>18I', d[0:0x48])
    addrs = struct.unpack('>18I', d[0x48:0x90])
    sizes = struct.unpack('>18I', d[0x90:0xD8])

    def rd(a, n):
        for o, ad, s in zip(offs, addrs, sizes):
            if ad <= a < ad + s:
                return d[o + a - ad:o + a - ad + n]
        return None
    fns = []
    base = None
    for line in open(SYMS):
        m = re.match(r'(\S+) = \.?(\w+):0x([0-9A-F]+);', line)
        if not m:
            continue
        if m.group(1) == '_SDA2_BASE_':
            base = int(m.group(3), 16)
        sz = re.search(r'size:0x([0-9A-F]+)', line)
        if m.group(2) == 'text' and 'type:function' in line and sz:
            fns.append((int(m.group(3), 16), int(sz.group(1), 16), m.group(1)))
    if base is None:
        # .sdata2 start + 0x8000
        m = re.search(r'\.sdata2\s+start:0x([0-9A-F]+)', open(SPLITS).read())
        base = int(m.group(1), 16) + 0x8000
    fns.sort()
    return rd, fns, base


def refs_of(rd, base, a, size):
    out = []
    for i in range(a, a + size, 4):
        b = rd(i, 4)
        if b is None:
            break
        w = struct.unpack('>I', b)[0]
        op = w >> 26
        if op in (48, 50) and ((w >> 16) & 31) == 2:
            off = w & 0xFFFF
            if off & 0x8000:
                off -= 0x10000
            n = 4 if op == 48 else 8
            out.append((base + off, n))
    return out


def boundaries(rd, fns, base):
    """Yield (lo, hi, name, value address, earlier address)."""
    seen = {}
    last_end = None
    for a, size, name in fns:
        refs = refs_of(rd, base, a, size)
        if not refs:
            continue
        hit = None
        for addr, n in refs:
            v = (n, rd(addr, n))
            if v in seen and seen[v] < addr:
                hit = (addr, seen[v])
                break
        if hit:
            yield (last_end, a, name, hit[0], hit[1])
            seen = {}
        for addr, n in refs:
            v = (n, rd(addr, n))
            if v not in seen or addr < seen[v]:
                seen[v] = addr
        last_end = a + size


def units():
    out = []
    cur = None
    for line in open(SPLITS):
        m = re.match(r'(\S+):\s*$', line)
        if m:
            cur = m.group(1)
            continue
        m = re.match(r'\s+\.text\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)', line)
        if m and cur:
            out.append((int(m.group(1), 16), int(m.group(2), 16), cur))
    return sorted(out)


def groups(rd, fns, base, lo, hi):
    """Units that read the same literal belong to one TU, and so does
    everything between them.  Prints each such run of units."""
    us = units()
    starts = [u[0] for u in us]
    import bisect
    bs = [b[1] for b in boundaries(rd, fns, base)]
    first, last, fa, la = {}, {}, {}, {}
    for a, size, name in fns:
        k = bisect.bisect_right(starts, a) - 1
        if k < 0 or not (us[k][0] <= a < us[k][1]):
            continue
        for addr, n in refs_of(rd, base, a, size):
            first.setdefault(addr, k)
            fa.setdefault(addr, a)
            last[addr] = k
            la[addr] = a
    # an entry whose readers lie on both sides of a boundary is not a literal
    # (a named constant, or code that borrows another TU's pool): leave it out
    spans, odd = [], 0
    for addr in first:
        if last[addr] == first[addr]:
            continue
        if bisect.bisect_right(bs, la[addr]) != bisect.bisect_right(bs, fa[addr]):
            odd += 1
            continue
        spans.append((first[addr], last[addr]))
    spans.sort()
    merged = []
    for s0, s1 in spans:
        if merged and s0 <= merged[-1][1]:
            merged[-1][1] = max(merged[-1][1], s1)
        else:
            merged.append([s0, s1])
    n = total = 0
    for s0, s1 in merged:
        if not (lo <= us[s0][0] < hi):
            continue
        n += 1
        total += s1 - s0 + 1
        print('0x%08X..0x%08X  %d units' % (us[s0][0], us[s1][1], s1 - s0 + 1))
        for k in range(s0, s1 + 1):
            print('    0x%08X %s' % (us[k][0], us[k][2]))
    print('%d groups, %d units; %d entries read across a boundary left out' % (n, total, odd))


def main():
    rd, fns, base = load()
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    lo, hi = (int(args[0], 16), int(args[1], 16)) if len(args) == 2 else (0, 1 << 32)
    bs = [b for b in boundaries(rd, fns, base) if lo <= b[1] < hi]
    if '--groups' in sys.argv:
        groups(rd, fns, base, lo, hi)
        return
    if '--check' in sys.argv:
        us = units()
        n = 0
        for blo, bhi, name, addr, prev in bs:
            for ulo, uhi, unit in us:
                # the whole uncertainty range lies strictly inside one unit
                if ulo < blo and bhi < uhi:
                    n += 1
                    print('%s (0x%08X..0x%08X) spans a boundary in 0x%08X..0x%08X (%s reads 0x%08X, same value as 0x%08X)'
                          % (unit, ulo, uhi, blo, bhi, name, addr, prev))
        print('%d units span a boundary' % n)
        return
    for blo, bhi, name, addr, prev in bs:
        print('0x%08X..0x%08X  %-44s 0x%08X repeats 0x%08X' % (blo, bhi, name, addr, prev))
    print('%d boundaries' % len(bs))


if __name__ == '__main__':
    main()
