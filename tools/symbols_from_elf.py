#!/usr/bin/env python3
"""Compare the function names of config/GNLJ82/symbols.txt with main.elf.

After a class or a parameter type is renamed, symbols.txt keeps the old
mangled name: the DOL is still the same, because names never reach it. This
looks up every .text symbol of symbols.txt at its address in the linked
main.elf and lists the ones the sources call something else.

    python3 tools/symbols_from_elf.py            # list
    python3 tools/symbols_from_elf.py --write    # rename them in symbols.txt

Only run it when main.dol matches (the addresses have to be the target's).
Skipped: names the compiler or the linker numbers (`$`), and the pairs in KEEP,
where symbols.txt has the better name. A unit's json rename whose value was
the old name has to follow (tools/extab_user_renames.json).
"""
import collections
import re
import subprocess
import sys

SYMBOLS = 'config/GNLJ82/symbols.txt'
ELF = 'build/GNLJ82/main.elf'
NM = 'build/binutils/powerpc-eabi-nm'
# library functions with a second name at the same address
KEEP = {'GXGetGPFifo', 'MWTerminateCriticalSection', '_savefpr_14', '_restfpr_14',
        'HSD_CObjGetViewingMtxPtrDirect', 'HSD_JObjSetupMatrix'}


def elf_names():
    names = collections.defaultdict(list)
    for line in subprocess.run([NM, ELF], capture_output=True, text=True, check=True).stdout.splitlines():
        part = line.split(' ', 2)
        if len(part) == 3 and part[1] in 'TtW':
            names[int(part[0], 16)].append(part[2])
    return names


def main():
    names = elf_names()
    text = open(SYMBOLS, encoding='utf-8', newline='').read()

    def fix(m):
        old, new = m[1], names.get(int(m[2], 16), [])
        if not new or old in new or old in KEEP or '$' in new[0] or '$' in old:
            return m[0]
        print(f'0x{m[2]} {old} -> {new[0]}')
        return f'{new[0]} = .text:0x{m[2]}'

    text = re.sub(r'(?m)^(\S+) = \.text:0x([0-9A-F]+)', fix, text)
    if '--write' in sys.argv:
        open(SYMBOLS, 'w', encoding='utf-8', newline='').write(text)


if __name__ == '__main__':
    main()
