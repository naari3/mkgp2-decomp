#!/usr/bin/env python3
"""Which functions of the game read a given set of float constants?

    python3 -I tools/const_users.py 320,100,1000,640,480,90,16 [MIN]

For a pool-order stand-in: the constants that a unit's .sdata2 holds without a
user are often those of an inline member of a shared header whose copy in this
unit the linker dropped (docs/thread_tips.md, "Constants nobody seems to use").
Lists every function of build/GNLJ82/src that reads at least MIN (default: all)
of the values, best first. Values count as float or double; the build has to be
up to date.
"""
import glob
import os
import struct
import sys

ROOT = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                    "build", "GNLJ82", "src")
R_PPC_EMB_SDA21 = 109


def functions(path):
    """{function: values it reads through r2/r13} of one object."""
    data = open(path, "rb").read()
    if data[:4] != b"\x7fELF":
        return {}
    shoff, = struct.unpack(">I", data[32:36])
    count, = struct.unpack(">H", data[48:50])
    sections = [struct.unpack(">10I", data[shoff + 40 * i:shoff + 40 * i + 40])
                for i in range(count)]
    symtab = next((s for s in sections if s[1] == 2), None)
    if symtab is None:
        return {}
    symbols = [struct.unpack(">IIIBBH", data[symtab[4] + 16 * i:symtab[4] + 16 * i + 16])
               for i in range(symtab[5] // 16)]
    strings = sections[symtab[6]][4]

    def name(off):
        return data[strings + off:data.index(b"\0", strings + off)].decode("latin1")

    funcs = [(s[5], s[1], s[1] + s[2], name(s[0])) for s in symbols if s[3] & 15 == 2]
    reads = {}
    for rela in sections:
        if rela[1] != 4 or not sections[rela[7]][2] & 4:
            continue
        for i in range(rela[5] // 12):
            at = rela[4] + 12 * i
            off, info, addend = struct.unpack(">IIi", data[at:at + 12])
            sym = symbols[info >> 8]
            if info & 255 != R_PPC_EMB_SDA21 or not 0 < sym[5] < count \
                    or sections[sym[5]][1] != 1:
                continue
            pos = sections[sym[5]][4] + sym[1] + addend
            values = [struct.unpack(">f", data[pos:pos + 4])[0]]
            if pos + 8 <= len(data):
                values.append(struct.unpack(">d", data[pos:pos + 8])[0])
            for sect, lo, hi, func in funcs:
                if sect == rela[7] and lo <= off < hi:
                    reads.setdefault(func, set()).update(values)
                    break
    return reads


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    want = [struct.unpack(">f", struct.pack(">f", float(x)))[0] for x in sys.argv[1].split(",")]
    least = int(sys.argv[2]) if len(sys.argv) > 2 else len(want)
    rows = []
    for path in glob.glob(ROOT + "/**/*.o", recursive=True):
        for func, values in functions(path).items():
            hit = [w for w in want if w in values or any(abs(v - w) < 1e-7 * abs(w) for v in values)]
            if len(hit) >= least:
                rows.append((-len(hit), os.path.relpath(path, ROOT), func, hit))
    for n, path, func, hit in sorted(rows):
        print(-n, path, func[:80], " ".join("%g" % h for h in hit))


if __name__ == "__main__":
    main()
