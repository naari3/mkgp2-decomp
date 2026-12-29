#!/usr/bin/env python3
"""Find pointer casts in src/game that change nothing, and drop them.

    python3 tools/helpers/cast_sweep.py [--apply] [--arith] [src/game/X.cpp ...]

Every pointer or reference cast is removed on its own and the unit compiled
in a temporary directory; when the object file stays byte-identical the cast
is listed (about 2 minutes for all units).  --apply drops the listed ones.
Afterwards build main.dol and run tools/host_check.py: some casts are only
needed by the host compiler (function pointer to void *), and code that is
dead in this build (`if (sizeof(void *) != 4)`) can lose a cast it needs
without any trace in the object, so read the diff.

With --arith the casts to char, short, int and long are tried instead. Keep
those that say something (a value cut to a byte on purpose, a float cut to a
whole number, the unsigned compare that stands for a range check).
"""
import os
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')
os.chdir(ROOT)
TMP = tempfile.mkdtemp(prefix='cast_sweep')

CAST = re.compile(r'\((?:const |struct |unsigned |signed |volatile )*[A-Za-z_][A-Za-z0-9_:]*(?: const)?'
                  r' ?(?:\*+|&)(?: ?const)? ?\) ?(?=[A-Za-z_&(*"])')
ARITH = re.compile(r'\((?:(?:un)?signed )?(?:char|short|int|long)\) ?(?=[A-Za-z_(-])')
if '--arith' in sys.argv:
    CAST = ARITH
OPERAND = re.compile(r'[A-Za-z_]\w*(?:(?:->|\.)\w+|\[[^\[\]]*\]|\(\))*')
HIDDEN = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"', re.S)


def compile_commands():
    """{source: compiler command} for the game's C++ units."""
    out = {}
    lines = subprocess.run(['ninja', '-t', 'commands'], capture_output=True, text=True).stdout
    for line in lines.splitlines():
        m = re.search(r'-c (src/game/\S+\.cpp)', line)
        if m:
            out[m.group(1)] = line.split(' && ')[0]
    return out


COMMANDS = compile_commands()


def compile_text(unit, text, tag):
    """The object file's bytes for `text` in place of the unit, or None."""
    outdir = os.path.join(TMP, tag)
    os.makedirs(outdir, exist_ok=True)
    src = os.path.join(outdir, os.path.basename(unit))
    with open(src, 'w', encoding='latin-1', newline='') as f:
        f.write(text)
    cmd = COMMANDS[unit].replace('-c ' + unit, '-c ' + src).replace(' -MMD', '')
    cmd = re.sub(r'-o build/GNLJ82/src/\S+', '-o ' + outdir, cmd)
    cmd = cmd.replace(' -i include ', ' -i ' + os.path.dirname(unit) + ' -i include ', 1)
    subprocess.run(cmd, shell=True, capture_output=True)
    obj = src[:-4] + '.o'
    data = open(obj, 'rb').read() if os.path.exists(obj) else None
    shutil.rmtree(outdir, ignore_errors=True)
    return data


def blank(m):
    """A comment or string replaced by text of the same length."""
    text = m.group(0)
    if text[0] == '/':
        return ''.join(c if c == '\n' else ' ' for c in text)
    return '"' + '_' * (len(text) - 2) + '"'


def casts(source):
    """(start, end, paren) of each cast; paren is the `)` of `((T *)x)`."""
    text = HIDDEN.sub(blank, source)
    out = []
    for m in CAST.finditer(text):
        start, end = m.span()
        before = text[:start].rstrip()
        if text[text.rfind('\n', 0, start) + 1:start].lstrip().startswith('#'):
            continue
        if re.search(r'\w$', before) and not re.search(r'\b(return|delete|case|else)$', before):
            continue  # a parameter list
        paren = None
        if text[start - 1:start] == '(':
            operand = OPERAND.match(text, end)
            is_call = re.search(r'[\w>)]$', text[:start - 1].rstrip())
            if operand and text[operand.end():operand.end() + 1] == ')' and not is_call:
                paren = operand.end()
        out.append((start, end, paren))
    return out


def cut(source, cast):
    start, end, paren = cast
    if paren is None:
        return source[:start] + source[end:]
    return source[:start - 1] + source[end:paren] + source[paren + 1:]


def main():
    args = sys.argv[1:]
    apply = '--apply' in args
    args = [a for a in args if a not in ('--apply', '--arith')]
    jobs = []
    for u in sorted(args or COMMANDS):
        s = open(u, encoding='latin-1', newline='').read()
        found = casts(s)
        if found:
            jobs += [(u, s, None)] + [(u, s, x) for x in found]

    def run(job):
        i, (u, s, x) = job
        return u, s, x, compile_text(u, s if x is None else cut(s, x), str(i))

    base, drop = {}, {}
    with ThreadPoolExecutor(os.cpu_count()) as pool:
        for u, s, x, obj in pool.map(run, enumerate(jobs)):
            if x is None:
                base[u] = obj
            elif obj is not None and obj == base[u]:
                drop.setdefault(u, (s, []))[1].append(x)
                line = s.rfind('\n', 0, x[0]) + 1
                print('%s:%d: %s' % (u, s.count('\n', 0, x[0]) + 1, s[line:s.find('\n', x[0])].strip()[:120]))
    if apply:
        for u, (s, found) in drop.items():
            for x in sorted(found, reverse=True, key=lambda x: x[0]):
                t = cut(s, x)
                if compile_text(u, t, 'apply') == base[u]:
                    s = t
            open(u, 'w', encoding='latin-1', newline='').write(s)
    print('%d casts tried, %d change nothing' % (len(jobs) - len(base), sum(len(v[1]) for v in drop.values())))
    shutil.rmtree(TMP, ignore_errors=True)


if __name__ == '__main__':
    main()
