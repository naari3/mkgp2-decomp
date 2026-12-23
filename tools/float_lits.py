#!/usr/bin/env python3
"""Write float literals with the fewest digits that give the same float.

  python3 tools/float_lits.py FILE [TABLE...]

`1.79999995f` and `0.200000003f` are what a disassembler prints for the
floats 1.8f and 0.2f; both spellings compile to the same 32-bit value. With
TABLE names only those initializers are touched, otherwise every `...f`
literal in the file. Only literals with an `f` suffix change (a double
literal can differ in its last bits).
"""
import re
import struct
import sys

LIT = re.compile(r'(?<![\w.])(\d+\.\d+(?:[eE][-+]?\d+)?)f\b')


def f32(x):
    return struct.unpack('<f', struct.pack('<f', x))[0]


def shortest(s):
    try:
        v = f32(float(s))
    except OverflowError:
        return s
    for digits in range(1, 10):
        c = '%.*g' % (digits, v)
        try:
            same = f32(float(c)) == v
        except OverflowError:
            same = False
        if same:
            if 'e' in c:
                return s
            if '.' not in c:
                c += '.0'
            return c if len(c) < len(s) else s
    return s


def sub(text):
    return LIT.sub(lambda m: shortest(m.group(1)) + 'f', text)


def main():
    path, tables = sys.argv[1], sys.argv[2:]
    t = open(path).read()
    if not tables:
        t2 = sub(t)
    else:
        t2 = t
        for tb in tables:
            m = re.search(r'\b%s\s*(\[[^\]]*\]\s*)+=\s*\{' % re.escape(tb), t2)
            if not m:
                sys.exit('table %s not found' % tb)
            i = m.end(); d = 1
            while d:
                d += {'{': 1, '}': -1}.get(t2[i], 0); i += 1
            t2 = t2[:m.end()] + sub(t2[m.end():i]) + t2[i:]
    open(path, 'w').write(t2)
    print('%s: %d literals shortened' % (path, sum(1 for a, b in zip(LIT.findall(t), LIT.findall(t2)) if a != b)))


if __name__ == '__main__':
    main()
