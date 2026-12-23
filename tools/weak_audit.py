#!/usr/bin/env python3
"""List the weak function copies whose code differs from the linked function.

A unit that sees an inline function (or a class with an implicit
destructor) emits its own weak copy; the linker keeps one definition and
drops the others, so a dropped copy never shows in main.dol and objdiff
does not look at it (the target object does not have the function). When
the dropped copy differs from the kept one, the unit's source describes a
function that is not the one the game runs: usually a private copy of a
class whose constructor, destructor or base class is not the real one,
sometimes a rename in tools/extab_user_renames.json that puts one
function's name on another.

    python3 -I tools/weak_audit.py            # after a build
    python3 -I tools/weak_audit.py game/Foo   # only units whose path contains this

Every weak function symbol of build/GNLJ82/src/**/*.o is compared with the
function of the same name in build/GNLJ82/main.elf: by size, and when the
sizes agree, word by word with the relocated fields masked. SDK and
runtime objects are skipped unless asked for.
"""
import glob
import struct
import sys

ROOT = 'build/GNLJ82'


def load(path):
    d = open(path, 'rb').read()
    shoff = struct.unpack('>I', d[0x20:0x24])[0]
    shentsize, shnum, _ = struct.unpack('>HHH', d[0x2E:0x34])
    secs = [struct.unpack('>10I', d[shoff + i * shentsize:shoff + i * shentsize + 40])
            for i in range(shnum)]
    st = [s for s in secs if s[1] == 2][0]
    strs = secs[st[6]]

    def name(o):
        e = d.index(b'\0', strs[4] + o)
        return d[strs[4] + o:e].decode('latin1')

    syms = []
    for i in range(st[5] // 16):
        n, v, sz, info, _, shndx = struct.unpack('>IIIBBH', d[st[4] + i * 16:st[4] + i * 16 + 16])
        syms.append((name(n), v, sz, info, shndx))
    rel = {}
    for s in secs:
        if s[1] == 4:
            for i in range(s[5] // 12):
                off, info, _ = struct.unpack('>IIi', d[s[4] + i * 12:s[4] + i * 12 + 12])
                rel.setdefault(s[7], {})[off & ~3] = info & 0xff
    return d, secs, syms, rel


def main():
    only = sys.argv[1] if len(sys.argv) > 1 else None
    d, secs, syms, _ = load(ROOT + '/main.elf')
    linked = {}
    for n, v, sz, info, shndx in syms:
        if (info & 0xf) == 2 and 0 < shndx < len(secs):
            s = secs[shndx]
            linked[n] = d[s[4] + v - s[3]:s[4] + v - s[3] + sz]
    found = 0
    for path in sorted(glob.glob(ROOT + '/src/**/*.o', recursive=True)):
        unit = path[len(ROOT) + 5:-2]
        if only:
            if only not in unit:
                continue
        elif not unit.startswith('game/'):
            continue
        od, osecs, osyms, orel = load(path)
        for n, v, sz, info, shndx in osyms:
            if (info & 0xf) != 2 or (info >> 4) != 2 or n not in linked:
                continue
            kept = linked[n]
            if len(kept) != sz:
                print('%-40s %-50s %d bytes, linked %d' % (unit, n, sz, len(kept)))
                found += 1
                continue
            own = od[osecs[shndx][4] + v:osecs[shndx][4] + v + sz]
            words = 0
            for i in range(0, sz, 4):
                a = struct.unpack('>I', own[i:i + 4])[0]
                b = struct.unpack('>I', kept[i:i + 4])[0]
                t = orel.get(shndx, {}).get(v + i)
                if t is not None:
                    # REL24: the displacement; SDA21: base register and
                    # offset; the others: the low half.
                    m = {10: 0xFC000003, 109: 0xFFE00000}.get(t, 0xFFFF0000)
                    a &= m
                    b &= m
                if a != b:
                    words += 1
            if words:
                print('%-40s %-50s %d bytes, %d words differ' % (unit, n, sz, words))
                found += 1
    print('%d weak copies differ from the linked function' % found)


if __name__ == '__main__':
    main()
