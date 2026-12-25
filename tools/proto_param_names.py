#!/usr/bin/env python3
"""Give prototypes and one-line _ByValue wrappers the parameter names of
the function's definition.

  python3 -I tools/proto_param_names.py [--write] FILE...

Definitions are collected from src/game and include/game (every function
whose parameters all have names).  In each FILE, a prototype (a
declaration ending in ';') whose parameters include a placeholder name
(a..h, a0..a9, p0..p9, arg, argN, param, paramN) gets, position by
position, the definition's name for each placeholder parameter.  Other
names, types and the order stay as they are; a parameter is left alone
when the new name is already used in that prototype, and a prototype
whose parameter count differs from the definition's is skipped.

A one-line wrapper `static inline T NAME_ByValue(...) { ... }` (also
NAME_ByValue__Suffix) gets the names of NAME's definition the same way,
renamed in its body too.

Without --write the changes are only listed.  Only parameter names
change, so the MWCC build stays byte-identical; still build and run
tools/host_check.py afterwards.
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PLACEHOLDER = re.compile(r'[a-h]|p[0-9]|a[0-9]|arg[0-9]*|param[0-9]*')
FUNC = re.compile(r'^(?:extern\s+"C"\s+)?(?:extern\s+|static\s+inline\s+|inline\s+)?'
                  r'([A-Za-z_][\w\s\*]*?)\b([A-Za-z_]\w*)\s*\(([^()]*)\)\s*(;|\{|$)', re.M)
BYVALUE = re.compile(r'^(static inline [^(]*?\b(\w+)_ByValue(?:__\w+)?\s*\()([^()]*)(\)\s*\{.*\}\s*)$', re.M)
TYPE_WORDS = {'int', 'float', 'char', 'short', 'long', 'double', 'unsigned', 'signed', 'const', 'void'}


def param_names(text):
    """Names of the parameters in a parameter list ('...' and void left out);
    None for an unnamed parameter."""
    out = []
    for arg in text.split(','):
        arg = arg.strip()
        if not arg or arg in ('void', '...'):
            continue
        m = re.search(r'([A-Za-z_]\w*)\s*(\[[^]]*\])*$', arg)
        words = re.findall(r'[A-Za-z_]\w*', arg)
        if m and len(words) >= 2 and m.group(1) not in TYPE_WORDS:
            out.append(m.group(1))
        else:
            out.append(None)
    return out


def collect_definitions():
    defs = {}
    for top in ('src/game', 'include/game'):
        for dirpath, _, files in os.walk(os.path.join(ROOT, top)):
            for name in sorted(files):
                if not name.endswith(('.c', '.cpp', '.h', '.hpp')):
                    continue
                text = open(os.path.join(dirpath, name), errors='replace').read()
                for m in FUNC.finditer(text):
                    names = param_names(m.group(3))
                    if m.group(4) in ('{', '') and names and all(names) \
                            and not any(PLACEHOLDER.fullmatch(n) for n in names):
                        defs.setdefault(m.group(2), names)
    return defs


def rename_args(arg_texts, names, new_names, line_for_check=None):
    used = set(n for n in names if n)
    out = []
    for arg, old, new in zip(arg_texts, names, new_names):
        if old and PLACEHOLDER.fullmatch(old) and new not in used:
            arg = re.sub(r'\b%s\b(\s*(\[[^]]*\])*\s*)$' % re.escape(old), new + r'\1', arg)
            used.add(new)
        out.append(arg)
    return out


def fix_file(path, defs):
    text = open(path).read()
    changes = []

    def proto(m):
        if m.group(4) != ';':
            return m.group(0)
        name, names = m.group(2), param_names(m.group(3))
        new = defs.get(name)
        if not new or len(new) != len(names) or not any(n and PLACEHOLDER.fullmatch(n) for n in names):
            return m.group(0)
        args = m.group(3).split(',')
        named = [a for a in args if a.strip() not in ('', 'void', '...')]
        if len(named) != len(names):
            return m.group(0)
        renamed = iter(rename_args(named, names, new))
        args = [next(renamed) if a.strip() not in ('', 'void', '...') else a for a in args]
        whole = m.group(0)
        start = m.start(3) - m.start(0)
        result = whole[:start] + ','.join(args) + whole[start + len(m.group(3)):]
        if result != whole:
            changes.append((whole.strip(), result.strip()))
        return result

    def wrapper(m):
        base, names = m.group(2), param_names(m.group(3))
        new = defs.get(base)
        if not new or len(new) != len(names) or not any(n and PLACEHOLDER.fullmatch(n) for n in names):
            return m.group(0)
        line = m.group(0)
        used = set(n for n in names if n)
        for old, nw in zip(names, new):
            if old and PLACEHOLDER.fullmatch(old) and nw not in used \
                    and not re.search(r'\b%s\b' % re.escape(nw), line):
                line = re.sub(r'\b%s\b' % re.escape(old), nw, line)
                used.add(nw)
        if line != m.group(0):
            changes.append((m.group(0).strip(), line.strip()))
        return line

    new_text = BYVALUE.sub(wrapper, FUNC.sub(proto, text))
    return new_text, changes


def main():
    args = sys.argv[1:]
    write = '--write' in args
    files = [a for a in args if a != '--write']
    if not files:
        sys.exit(__doc__)
    defs = collect_definitions()
    total = 0
    for path in files:
        new_text, changes = fix_file(path, defs)
        for old, new in changes:
            print('%s:\n  - %s\n  + %s' % (path, old, new))
        total += len(changes)
        if write and changes:
            open(path, 'w').write(new_text)
    print('%d change(s)%s' % (total, '' if write else ' (dry run; --write to apply)'))


if __name__ == '__main__':
    main()
