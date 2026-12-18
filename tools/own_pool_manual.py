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
for the unit, and a clean build.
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
    got = bytearray(got)
    for off, _info, _add in e.relocs('.sdata2'):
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
