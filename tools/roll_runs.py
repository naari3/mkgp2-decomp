#!/usr/bin/env python3
"""Find (and optionally roll up) hand-unrolled array stores.

    python3 -I tools/roll_runs.py FILE...            # list runs
    python3 -I tools/roll_runs.py --write FILE...    # rewrite them as loops

A run is four or more consecutive lines `A[n]B = V;` with the same A, B and V
and n counting up by one, e.g. `grp[0] = 0; ... grp[5] = 0;` or
`text[6]->font = 0; ... text[11]->font = 0;`. --write turns each run into
`for (int k = FIRST; k < END; k++) A[k]B = V;` (`--min N` changes the run
length, `--var NAME` the index name). Files ending in .c are only listed:
MWCC's C does not take a declaration in the `for` (lane 1, 12-27), so there
the index has to be declared at the top of the function by hand.

MWCC -O4 unrolls such a loop back into the same stores, so the object
usually stays byte-identical; still compile each file and compare (the
fixed loop can change register use when V is an expression), apply
tools/at_label_remap.py (the loop renumbers `@N` keys) and build clean.
Lane 2, 12-27: 21 runs in 12 files of 0x800D0000..0x801D0000 and the card
units rolled with the same main.dol; one (Sci2CardRW.cpp) changed code.
"""
import re, sys

PAT = re.compile(r'^(\s+)([\w.>\-]+)\[(\d+)\]([\w.>\-]*) = ([^;]+);$')


def roll(lines, var, minlen):
    out, runs, i = [], [], 0
    while i < len(lines):
        m = PAT.match(lines[i])
        if m:
            j = i + 1
            while j < len(lines):
                m2 = PAT.match(lines[j])
                if not (m2 and m2.group(1) == m.group(1) and m2.group(2) == m.group(2)
                        and m2.group(4) == m.group(4) and m2.group(5) == m.group(5)
                        and int(m2.group(3)) == int(m.group(3)) + (j - i)):
                    break
                j += 1
            if j - i >= minlen and not re.search(r'\b%s\b' % var, m.group(5)):
                a = int(m.group(3)); b = a + (j - i)
                out.append('%sfor (int %s = %d; %s < %d; %s++) %s[%s]%s = %s;' % (
                    m.group(1), var, a, var, b, var, m.group(2), var, m.group(4), m.group(5)))
                runs.append((i + 1, j - i, lines[i].strip()))
                i = j
                continue
        out.append(lines[i]); i += 1
    return out, runs


def main():
    args = sys.argv[1:]
    write = '--write' in args
    var, minlen = 'k', 4
    if '--var' in args:
        var = args[args.index('--var') + 1]
    if '--min' in args:
        minlen = int(args[args.index('--min') + 1])
    files = [a for k, a in enumerate(args) if not a.startswith('--')
             and (k == 0 or args[k - 1] not in ('--var', '--min'))]
    total = 0
    for f in files:
        lines = open(f, encoding='utf-8', errors='surrogateescape').read().split('\n')
        out, runs = roll(lines, var, minlen)
        for ln, n, text in runs:
            print('%s:%d: %d stores: %s' % (f, ln, n, text))
        total += len(runs)
        if write and runs and f.endswith('.c'):
            print('%s: C file, not written: `for (int k = ...)` is C99, which MWCC '
                  'refuses in C; declare the index at the top of the function by hand' % f)
            continue
        if write and runs:
            open(f, 'w', encoding='utf-8', errors='surrogateescape').write('\n'.join(out))
    print('%d runs' % total)


if __name__ == '__main__':
    main()
