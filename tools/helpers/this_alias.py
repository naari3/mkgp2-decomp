#!/usr/bin/env python3
"""Replace `T *self = this;` by direct member access where the code allows it.

    python3 -I tools/helpers/this_alias.py [--write] SRC...

For every member function with such an alias, `self->x` becomes `x` (or
`this->x` when the function also uses a plain `x`, a parameter for example),
a bare `self` becomes `this`, and the declaration goes. Each function is
compiled on its own change and kept only when every function of the unit is
unchanged (numbered constants aside); the unit's main.dol check is still the
caller's job (rekey.py, then ninja). Prints what was kept and what was not.
"""
import glob
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

DECL = re.compile(r'^[ \t]+(?:const )?[\w:]+ \*(?:const )?(\w+) = this;[ \t]*\n', re.M)
SKIP = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', re.S)


def blank(text):
    return SKIP.sub(lambda m: re.sub(r'[^\n]', ' ', m[0]), text)


def scope_end(code, pos):
    """End of the block that holds pos (code has comments and strings blanked)."""
    depth = 0
    for i in range(pos, len(code)):
        if code[i] == '{':
            depth += 1
        elif code[i] == '}':
            depth -= 1
            if depth < 0:
                return i
    raise ValueError('no closing brace')


def scope_head(code, pos):
    """Start of the line that opens the block, with the parameters above it."""
    depth = 0
    for i in range(pos - 1, -1, -1):
        if code[i] == '}':
            depth += 1
        elif code[i] == '{':
            depth -= 1
            if depth < 0:
                return max(code.rfind(';', 0, i), code.rfind('}', 0, i), 0)
    return 0


def rewrite(text, m):
    code = blank(text)
    name, end = m[1], scope_end(code, m.end())
    head = scope_head(code, m.start())
    around = code[head:m.start()] + code[m.end():end]
    if re.search(r'(?<![\w.>])%s\s*=[^=]' % name, code[m.end():end]):
        return None                     # the alias is assigned again
    out, last = [], m.end()
    for u in re.finditer(r'(?<![\w.])(?<!->)%s\b(\s*->\s*(\w+))?' % name, code[m.end():end]):
        a, b = u.start() + m.end(), u.end() + m.end()
        out.append(text[last:a])
        if u[1]:
            field = u[2]
            plain = re.search(r'(?<![\w.])(?<!->)(?<!::)%s\b' % field, around)
            out.append('this->' + field if plain else field)
        else:
            out.append('this')
        last = b
    out.append(text[last:end])
    return text[:m.start()] + ''.join(out) + text[end:]


class Unit:
    def __init__(self, src):
        self.src = src
        unit = src[4:].rsplit('.', 1)[0]
        r = subprocess.run(['ninja', '-t', 'commands', 'build/GNLJ82/src/%s.o' % unit],
                           capture_output=True, text=True)
        self.cmd = r.stdout.strip().split('\n')[-1].split(' && ')[0]

    def build(self, text):
        with tempfile.TemporaryDirectory() as d:
            q = os.path.join(d, 'v.' + self.src.rsplit('.', 1)[1])
            with open(q, 'w', encoding='utf-8', errors='surrogateescape') as f:
                f.write(text)
            c = re.sub(r' -o build/GNLJ82/src/\S*', lambda _: ' -o ' + d, self.cmd)
            c = re.sub(r' -c src/\S+', lambda _: ' -i %s -c %s' % (os.path.dirname(self.src), q), c)
            subprocess.run(['bash', '-c', c.replace(' -MMD', '')], capture_output=True)
            o = glob.glob(d + '/*.o')
            if not o:
                return None
            t = subprocess.run(['build/binutils/powerpc-eabi-objdump', '-drs', '--no-show-raw-insn',
                                '-j', '.text', o[0]], capture_output=True, text=True).stdout
            return re.sub(r'@\d+', '@', '\n'.join(t.split('\n')[3:]))


def main():
    args = [a for a in sys.argv[1:] if a != '--write']
    write = '--write' in sys.argv
    kept = left = 0
    for src in args:
        with open(src, encoding='utf-8', errors='surrogateescape') as f:
            text = f.read()
        unit = Unit(src)
        base = unit.build(text)
        if base is None:
            print(src, 'does not compile alone')
            continue
        marks = list(DECL.finditer(text))
        with ThreadPoolExecutor(4) as ex:
            def one(m):
                new = rewrite(text, m)
                return new is not None and unit.build(new) == base
            good = list(ex.map(one, marks))
        new = text
        for m, ok in reversed(list(zip(marks, good))):
            line = text.count('\n', 0, m.start()) + 1
            if ok:
                m2 = DECL.match(new, m.start())
                new = rewrite(new, m2)
                kept += 1
            else:
                left += 1
                print('%s:%d %s stays' % (src, line, m[1]))
        if new != text and unit.build(new) != base:
            print(src, 'differs with all replacements together, nothing written')
        elif new != text and write:
            with open(src, 'w', encoding='utf-8', errors='surrogateescape') as f:
                f.write(new)
    print('replaced', kept, 'left', left)
    return 0


if __name__ == '__main__':
    sys.exit(main())
