#!/usr/bin/env python3
"""Give a unit its part of the .sdata2 pool after its literals were restored by hand.

    python3 -I tools/own_pool_manual.py game/DrawNamCamImage.c 0x806D2F80 0x806D2FB0

tools/own_pool.py rewrites the labels itself and gives up when the literal
form is not the mechanical one (a constant that has to be a local, a static
const aggregate, an order of literals that needs another expression). Write
the source by hand, then run this: it compiles the unit, checks that its
.sdata2 is exactly the target bytes LO..HI, cuts that run out of the autodata
file, adds the unit's `.sdata2` line to splits.txt and drops the unit's
`extern:lbl_` rename keys in the run. Then: `ninja build/GNLJ82/config.json`
(shows a split that ends inside a symbol), tools/extab_renumber.py --write
for the unit, and a clean build. OWN_POOL_DROP_WEAK=1 leaves the unit's
weak .sdata2 objects out of the comparison (the linker drops the copies
after the first unit's); OWN_POOL_KEEP_WEAK=name,... keeps the named
ones this unit defines first.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import own_pool as op  # noqa: E402


def main():
    unit, lo, hi = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 16)
    obj, err, _ = op.compile_unit(unit)
    if err: sys.exit('compile: ' + err)
    e = op.Elf(obj)
    got = e.data('.sdata2') if e.index('.sdata2') >= 0 else b''
    want = op.dol_reader()(lo, hi - lo)
    # a pointer in the pool (a constant initializer holding function
    # addresses) is zero in the object and filled by its relocation
    weak = []
    if os.environ.get('OWN_POOL_DROP_WEAK'):
        # weak objects (an inlined MSL function's local statics, such as
        # std::sqrtf's _half and _three) are kept once by the linker, in
        # the first unit that has them, and dropped from every later one
        import subprocess
        out = subprocess.run(['build/binutils/powerpc-eabi-objdump', '-t', obj],
                             capture_output=True, text=True).stdout
        # OWN_POOL_KEEP_WEAK=name1,name2 keeps the weak objects whose name
        # contains one of the words: this unit is their first definition, so
        # the target keeps them here (a std::deque's default_bufsize_s)
        keep = [k for k in os.environ.get('OWN_POOL_KEEP_WEAK', '').split(',') if k]
        for line in out.split('\n'):
            f = line.split()
            if len(f) >= 6 and f[1] == 'w' and f[2] == 'O' and f[3] == '.sdata2' \
                    and not any(k in f[-1] for k in keep):
                weak.append((int(f[0], 16), int(f[4], 16)))
        for off, size in sorted(weak, reverse=True):
            got = got[:off] + got[off + size:]
    # the relocated words are compared at the place they have once the weak
    # objects in front of them are gone
    got = bytearray(got)
    for off, _info, _add in e.relocs('.sdata2'):
        if any(w <= off < w + z for w, z in weak): continue
        off -= sum(z for w, z in weak if w < off)
        if off + 4 <= len(got) and off + 4 <= len(want):
            got[off:off + 4] = want[off:off + 4]
    got = bytes(got)
    pad = len(want) - len(got)
    if not (0 <= pad < 8) or got != want[:len(got)] or any(want[len(got):]):
        sys.exit('.sdata2 of the unit is not the target run:\n got  %s\n want %s' % (got.hex(), want.hex()))
    sp = open(op.SPLITS).read()
    af = arange = None
    for u, body in op.UNIT_RE.findall(sp):
        m = op.re.search(r'\.sdata2\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)', body)
        if m and '/autodata/sdata2_' in u and int(m.group(1), 16) <= lo and hi <= int(m.group(2), 16):
            af, arange = u, (int(m.group(1), 16), int(m.group(2), 16))
    if not af: sys.exit('no autodata file holds %#x..%#x' % (lo, hi))
    _, name2addr, _ = op.load()
    err = op.carve(lo, hi, af, arange, name2addr)
    if err: sys.exit(err)
    op.add_split(unit, lo, hi)
    n = op.drop_extern_renames(unit, lo, hi)
    print('OK   %s %#x..%#x (cut from %s, %d extern keys dropped)' % (unit, lo, hi, af, n))


if __name__ == '__main__':
    main()
