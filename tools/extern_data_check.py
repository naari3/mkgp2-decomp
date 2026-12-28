#!/usr/bin/env python3
"""Compare extern data declarations with the one definition of each object.

    python3 -I tools/extern_data_check.py            # report every mismatch
    python3 -I tools/extern_data_check.py --names A,B  # only these objects
    python3 -I tools/extern_data_check.py --elf        # symbols.txt sizes vs
                                                       # the built main.elf

Definitions are file-scope objects in src/ (.c/.cpp, not `static`, not
`extern` without an initializer). Declarations are `extern` lines in src/ and
include/ (`extern T a, b[4];`, also `extern "C" T a;` and lines inside an
`extern "C" {` block). For each declared name with exactly one definition it
reports:

  dims   the array bounds differ (an empty `[]` in the declaration is fine);
  type   the element type differs (after dropping struct/class, spelling the
         usual typedefs u8, s32, ... out and folding whitespace);
  const  one side is const and the other is not;
  size   the definition's size, where it can be worked out (scalar or pointer
         elements, numeric bounds), is larger than the size symbols.txt
         gives, or smaller by more than the alignment to 8 bytes (symbols.txt
         often gives the distance to the next symbol).

--elf compares symbols.txt with the objects of build/GNLJ82/main.elf
(`nm -S`; build first) instead: `bigger` where the built object is larger
than symbols.txt says (fix symbols.txt), `lumped` where symbols.txt is larger
than the object by more than the alignment to 8 bytes (the rest is unnamed
data of the unit, often statics: name them in symbols.txt if you know them).

A hit is a lead. Some declarations are views on purpose (a struct seen as
bytes, a pointer seen as an int): those keep a comment that says why, and the
tool still lists them. Fix the declaration to the definition when the
build stays byte-identical, and say why in a comment when it does not.
Bounds written as macros or enum names are compared as text unless both
evaluate to numbers.
"""
import argparse
import os
import re
import sys

SRC_EXT = ('.c', '.cpp', '.cp')
HDR_EXT = ('.h', '.hpp', '.inc')

TYPEDEFS = {
    'u8': 'unsigned char', 's8': 'signed char', 'u16': 'unsigned short',
    's16': 'short', 'u32': 'unsigned long', 's32': 'long', 'f32': 'float',
    'f64': 'double', 'BOOL': 'int', 'uint': 'unsigned int', 'OSHeapHandle': 'int',
    'vu32': 'unsigned long', 'vu16': 'unsigned short', 'vu8': 'unsigned char',
    'signed int': 'int', 'signed short': 'short', 'signed long': 'long',
    'unsigned': 'unsigned int', 'short int': 'short', 'long int': 'long',
    'unsigned short int': 'unsigned short', 'unsigned long int': 'unsigned long',
}
SIZES = {
    'char': 1, 'signed char': 1, 'unsigned char': 1, 'bool': 1,
    'short': 2, 'unsigned short': 2, 'int': 4, 'unsigned int': 4,
    'long': 4, 'unsigned long': 4, 'float': 4, 'double': 8,
    'long long': 8, 'unsigned long long': 8,
}
QUALS = ('volatile', 'register')


def strip_comments(text):
    """Remove comments and string/char literal contents, keep line breaks."""
    out = []
    i, n = 0, len(text)
    while i < n:
        c = text[i]
        if text.startswith('/*', i):
            j = text.find('*/', i + 2)
            j = n if j < 0 else j + 2
            out.append(re.sub(r'[^\n]', ' ', text[i:j]))
            i = j
        elif text.startswith('//', i):
            j = text.find('\n', i)
            j = n if j < 0 else j
            out.append(' ' * (j - i))
            i = j
        elif c in '"\'':
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == '\\' else 1
            lit = text[i + 1:j]
            out.append(c + (lit if lit in ('C', 'C++') else re.sub(r'[^\n]', ' ', lit)) + c)
            i = j + 1
        else:
            out.append(c)
            i += 1
    return ''.join(out)


def top_level_statements(text):
    """Yield (offset, statement) for statements at file scope.

    Braces of `extern "C" {` and `namespace x {` do not count as nesting;
    anything else (functions, struct bodies, initializers) does."""
    depth = 0
    stack = []
    start = 0
    i, n = 0, len(text)
    line = 1
    stmt_line = 1
    while i < n:
        c = text[i]
        if c == '\n':
            line += 1
        if c == '{':
            head = text[start:i]
            if depth == 0 and re.search(r'(extern\s+"C(\+\+)?"|namespace(\s+\w+)?)\s*$', head):
                stack.append('open')
                start = i + 1
                stmt_line = line
            else:
                stack.append('block')
                depth += 1
        elif c == '}':
            kind = stack.pop() if stack else 'open'
            if kind == 'block':
                depth -= 1
                if depth == 0:
                    # a function body ends a statement; an initializer or a
                    # struct body ends at the following ';'
                    rest = text[i + 1:i + 40].lstrip()
                    if not rest.startswith((';', ',')) and not re.match(r'\w', rest):
                        start = i + 1
                        stmt_line = line
            else:
                start = i + 1
                stmt_line = line
        elif c == ';' and depth == 0:
            yield start, text[start:i]
            start = i + 1
            stmt_line = line
        i += 1


def norm_type(t):
    t = re.sub(r'\b(struct|class|union|enum)\b', ' ', t)
    t = ' '.join(w for w in t.split() if w not in QUALS)
    t = re.sub(r'\s*\*\s*', '*', t)
    words = t.split('*', 1)
    base = words[0].strip()
    base = TYPEDEFS.get(base, base)
    return base + ('*' + words[1] if len(words) > 1 else '')


DECL_ITEM = re.compile(r'^([\s*&]*)(\w+)\s*((?:\[[^\]]*\]\s*)*)$')


def parse_decl(body):
    """'const T a, *b[4]' -> [(name, const, type, dims)]; None if not data."""
    body = body.strip()
    if '(' in body or ')' in body or not body:
        return None
    body = re.sub(r'__attribute__\s*\(\(.*?\)\)', '', body)
    parts = [p.strip() for p in body.split(',')]
    m = re.match(r'^(.*?)([\s*&]*)(\w+)(\s*(?:\[[^\]]*\]\s*)*)$', parts[0])
    if not m or not m.group(1).strip():
        return None
    base = m.group(1).strip()
    if re.search(r'\b(typedef|static|inline|friend|using|operator|template|return)\b', base):
        return None
    is_const = bool(re.search(r'\bconst\b', base))
    base = re.sub(r'\bconst\b', ' ', base)
    if not base.strip() or re.search(r'[^\w\s:<>*&]', base):
        return None
    items = [(m.group(2), m.group(3), m.group(4))]
    for p in parts[1:]:
        q = DECL_ITEM.match(p)
        if not q:
            return None
        items.append(q.groups())
    out = []
    for stars, name, arr in items:
        dims = re.findall(r'\[([^\]]*)\]', arr)
        typ = norm_type(base + ' ' + stars.replace('&', ''))
        out.append((name, is_const, typ, [d.strip() for d in dims]))
    return out


def eval_dim(d, macros):
    d2 = re.sub(r'\b[A-Za-z_]\w*\b', lambda m: str(macros.get(m.group(0), m.group(0))), d)
    d2 = re.sub(r'\b(0x[0-9A-Fa-f]+|\d+)[uUlL]+\b', r'\1', d2)
    if re.fullmatch(r'[\d\sxXa-fA-F+\-*/()<>]+', d2):
        try:
            return int(eval(d2, {'__builtins__': {}}))
        except Exception:
            return None
    return None


def count_initializer(init):
    """Number of top-level elements in a brace initializer, or None."""
    init = init.strip()
    if init.startswith('"'):
        return None
    if not init.startswith('{'):
        return None
    depth = 0
    count = 0
    seen = False
    for c in init:
        if c == '{':
            depth += 1
            if depth == 2:
                seen = True
        elif c == '}':
            depth -= 1
            if depth == 0:
                break
        elif c == ',' and depth == 1:
            count += 1
            seen = False
            continue
        if depth >= 1 and not c.isspace() and c not in '{':
            seen = True
    body = init[1:init.rfind('}')].strip()
    if not body:
        return 0
    return count + (0 if body.rstrip().endswith(',') else 1)


def load_symbols(path):
    sizes = {}
    for line in open(path):
        m = re.match(r'(\S+) = \S+; // .*?\bsize:(0x[0-9A-Fa-f]+|\d+)', line)
        if m and 'type:function' not in line:
            sizes.setdefault(m.group(1), int(m.group(2), 0))
    return sizes


def walk(root, exts):
    for dp, dn, fn in os.walk(root):
        dn.sort()
        for f in sorted(fn):
            if f.endswith(exts):
                yield os.path.join(dp, f)


def elf_check(symbols, elf, nm):
    import subprocess
    out = subprocess.run([nm, '-S', elf], capture_output=True, text=True).stdout
    objs = {}
    for line in out.split('\n'):
        p = line.split()
        if len(p) == 4 and p[2] in 'bBdDrRgGsS':
            objs.setdefault(int(p[0], 16), []).append((p[3], int(p[1], 16)))
    count = 0
    for line in open(symbols):
        m = re.match(r'(\S+) = (\S+):(0x[0-9A-Fa-f]+); // type:object size:(0x[0-9A-Fa-f]+)', line)
        if not m or m.group(1).startswith('@'):
            continue
        addr, size = int(m.group(3), 16), int(m.group(4), 16)
        for name, real in objs.get(addr, []):
            if name != m.group(1) or real == 0:
                continue
            if real > size:
                kind = 'bigger'
            elif size >= ((real + 7) & ~7) + 8:
                kind = 'lumped'
            else:
                continue
            print(f'{kind:7}{name} {m.group(2)}:{addr:#x} main.elf {real:#x}, symbols.txt {size:#x}')
            count += 1
    print(f'{count} mismatch(es)', file=sys.stderr)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--names', help='comma-separated object names')
    ap.add_argument('--symbols', default='config/GNLJ82/symbols.txt')
    ap.add_argument('--elf', nargs='?', const='build/GNLJ82/main.elf')
    ap.add_argument('--nm', default='build/binutils/powerpc-eabi-nm')
    args = ap.parse_args()
    if args.elf:
        elf_check(args.symbols, args.elf, args.nm)
        return
    only = set(args.names.split(',')) if args.names else None

    macros = {}
    defs = {}
    decls = []
    files = list(walk('src', SRC_EXT + HDR_EXT)) + list(walk('include', SRC_EXT + HDR_EXT))
    for path in files:
        try:
            raw = open(path, errors='replace').read()
        except OSError:
            continue
        for m in re.finditer(r'^\s*#\s*define\s+(\w+)\s+(\(?\s*(?:0x[0-9A-Fa-f]+|\d+)\s*\)?)\s*$', raw, re.M):
            macros.setdefault(m.group(1), m.group(2).strip('() '))
        for m in re.finditer(r'\b([A-Z_][A-Z0-9_]+)\s*=\s*(0x[0-9A-Fa-f]+|\d+)\s*[,}]', raw):
            macros.setdefault(m.group(1), m.group(2))
        text = strip_comments(raw)
        text = re.sub(r'^[ \t]*#.*$', '', text, flags=re.M)
        is_src = path.endswith(SRC_EXT)
        lines = text.split('\n')
        for pos, stmt in top_level_statements(text):
            s = stmt.strip()
            if not s:
                continue
            lineno = text.count('\n', 0, pos + len(stmt) - len(stmt.lstrip())) + 1
            ext = False
            m = re.match(r'^extern\s+(?:"C(?:\+\+)?"\s+)?', s)
            if m:
                ext = True
                s = s[m.end():]
            init = None
            if '=' in s:
                lhs, init = s.split('=', 1)
                if '(' in lhs:
                    continue
                s = lhs
            parsed = parse_decl(s)
            if not parsed:
                continue
            if init is None and ext:
                for item in parsed:
                    decls.append((path, lineno, item))
            elif is_src and not re.match(r'^static\b', stmt.strip()):
                for item in parsed:
                    defs.setdefault(item[0], []).append((path, lineno, item, init if len(parsed) == 1 else None))

    sizes = load_symbols(args.symbols)
    issues = 0
    for name, ds in sorted(defs.items()):
        if only and name not in only:
            continue
        if len(ds) != 1:
            continue
        dpath, dline, (_, dconst, dtype, ddims), init = ds[0]
        # definition size
        n = 1
        known = dtype in SIZES or dtype.endswith('*')
        el = SIZES.get(dtype, 4 if dtype.endswith('*') else None)
        for i, d in enumerate(ddims):
            v = eval_dim(d, macros) if d else None
            if v is None and d == '' and i == 0 and init is not None:
                v = count_initializer(init)
            if v is None:
                known = False
                break
            n *= v
        # symbols.txt often gives the distance to the next symbol, so a size
        # up to the next multiple of 8 is alignment, not a mismatch
        if known and el and name in sizes and (
                n * el > sizes[name] or sizes[name] >= ((n * el + 7) & ~7) + 8):
            print(f'size   {name}: {dpath}:{dline} {dtype}{"".join("[%s]" % d for d in ddims)} = {n * el:#x}, symbols.txt {sizes[name]:#x}')
            issues += 1
    for dpath2, dline2, (name, cconst, ctype, cdims) in decls:
        if only and name not in only:
            continue
        ds = defs.get(name)
        if not ds or len(ds) != 1:
            continue
        dpath, dline, (_, dconst, dtype, ddims), _ = ds[0]
        where = f'{dpath2}:{dline2} vs {dpath}:{dline}'
        if len(cdims) != len(ddims):
            print(f'dims   {name}: {where}: [{"][".join(cdims)}] vs [{"][".join(ddims)}]')
            issues += 1
        else:
            for i, (a, b) in enumerate(zip(cdims, ddims)):
                if a == '' and i == 0:
                    continue
                va, vb = eval_dim(a, macros), eval_dim(b, macros)
                if b == '' and i == 0:
                    continue
                if (va is not None and vb is not None and va != vb) or (
                        (va is None or vb is None) and a.replace(' ', '') != b.replace(' ', '')):
                    print(f'dims   {name}: {where}: [{"][".join(cdims)}] vs [{"][".join(ddims)}]')
                    issues += 1
                    break
        if ctype != dtype:
            print(f'type   {name}: {where}: {ctype} vs {dtype}')
            issues += 1
        if cconst != dconst:
            print(f'const  {name}: {where}: {"const" if cconst else "non-const"} declaration, {"const" if dconst else "non-const"} definition')
            issues += 1
    print(f'{issues} mismatch(es)', file=sys.stderr)


if __name__ == '__main__':
    main()
