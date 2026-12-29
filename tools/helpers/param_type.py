#!/usr/bin/env python3
"""Try other types for a function's parameter and drop the casts it forced.

    python3 -I tools/helpers/param_type.py <function> <parameter index> <type> [<type> ...]

A parameter that its own body masks (`(unsigned char)restart`, `won & 0xff`),
or that callers cast, was mostly declared with too wide a type. For each type
the declarations and the definition are rewritten, the casts of the parameter
in the body and of the argument at the calls are dropped, and the tree is
built; the first type that gives the original main.dol stays, otherwise the
files are put back. The mangled name follows the type: when it matches, rename
the function in config/GNLJ82/symbols.txt (tools/helpers/missing_names.sh lists
what is missing) and note it in docs/notes/function_renames.md.
"""
import hashlib
import re
import subprocess
import sys

DOL = 'build/GNLJ82/main.dol'
SHA = open('config/GNLJ82/build.sha1').read().split()[0]
TYPE = r'(unsigned int|unsigned char|signed char|unsigned short|int|bool|short)\b'
CAST = r'\((?:unsigned char|signed char|unsigned short|short|bool|u8|s8|u16|s16)\)'

name, index = sys.argv[1], int(sys.argv[2])
files = subprocess.run(['grep', '-rlw', '--include=*.cpp', '--include=*.h', '--include=*.inc', name, 'src', 'include'],
                       capture_output=True, text=True).stdout.split()
old = {p: open(p, encoding='latin-1', newline='').read() for p in files}


def arguments(text, start):
    """[(begin, end)] of the arguments of the bracket opened before start, and
    the offset behind the closing one."""
    out, depth, begin, i = [], 1, start, start
    while depth and i < len(text):
        c = text[i]
        if c in '([{':
            depth += 1
        elif c in ')]}':
            depth -= 1
        elif c == ',' and depth == 1:
            out.append((begin, i))
            begin = i + 1
        i += 1
    out.append((begin, i - 1))
    return out, i


def rewrite(text, ty):
    edits = []
    changed = 0
    for m in re.finditer(r'(?<![\w])' + name + r'\(', text):
        args, end = arguments(text, m.end())
        if index >= len(args):
            continue
        a, b = args[index]
        arg = text[a:b]
        d = re.match(r'(\s*)' + TYPE + r'(?=\s*(\w+)?\s*(=.*)?$)', arg)
        if d:
            edits.append((a, a + d.end(), d[1] + ty))
            changed += 1
            v = re.match(r'\s*(\w+)', arg[d.end():])
            if v and re.match(r'\s*(const\s*)?[{:]', text[end:]) and '\n}' in text[end:]:
                stop = text.index('\n}', end)
                body = text[end:stop]
                for c in re.finditer(CAST + r'(?=' + v[1] + r'\b(?!\s*[\[.(-]))', body):
                    edits.append((end + c.start(), end + c.end(), ''))
                for c in re.finditer(r'\(' + v[1] + r' & 0x(?:ff|FF)\)', body):
                    edits.append((end + c.start(), end + c.end(), v[1]))
                for c in re.finditer(r'(?<!\()\b' + v[1] + r' & 0x(?:ff|FF)\b', body):
                    edits.append((end + c.start(), end + c.end(), v[1]))
        else:
            c = re.match(r'\s*(' + CAST + r')', arg)
            if c:
                edits.append((a + c.start(1), a + c.end(1), ''))
                rest = arg[c.end(1):]
                if rest.startswith('(') and arguments(rest, 1)[1] == len(rest):
                    edits.append((a + c.end(1), a + c.end(1) + 1, ''))
                    edits.append((b - 1, b, ''))
    for a, b, new in sorted(edits, reverse=True):
        text = text[:a] + new + text[b:]
    return text, changed


def put(texts):
    for p, t in texts.items():
        if open(p, encoding='latin-1', newline='').read() != t:
            open(p, 'w', encoding='latin-1', newline='').write(t)


for ty in sys.argv[3:]:
    new = {p: rewrite(t, ty) for p, t in old.items()}
    put({p: t for p, (t, _) in new.items()})
    built = subprocess.run(['ninja', DOL], capture_output=True).returncode == 0
    same = built and hashlib.sha1(open(DOL, 'rb').read()).hexdigest() == SHA
    print(name, index, ty, '(%d declarations)' % sum(n for _, n in new.values()),
          'matches' if same else 'differs' if built else 'does not build', flush=True)
    if same:
        break
else:
    put(old)
