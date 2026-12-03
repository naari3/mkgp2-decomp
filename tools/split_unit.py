#!/usr/bin/env python3
"""Cut C units again at translation-unit boundaries (see float_pool_bounds.py).

  python3 -I tools/split_unit.py game/A.c [game/B.c ...] --at 0x800C27D4=game/New1.c --at ...

The given units must be adjacent and in address order.  Their text is
treated as one stream; the first part keeps the name of the first unit
and each --at ADDR=NAME starts a new part at the function at ADDR.

 - Function definitions go to the part their address falls in.
 - Initialised objects go to the part of the first function that names
   them (objects nobody names stay with the object before them).
 - Everything else (includes, typedefs, prototypes, externs, static
   inline helpers) is copied to every part and then pruned to what the
   part names.
 - splits.txt and configure.py get one entry per part; extab ranges are
   read from the extabindex of the original, data ranges from the
   addresses of the objects in symbols.txt.

Build and compare afterwards; nothing is checked here.  C only.
"""
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
SPLITS = 'config/GNLJ82/splits.txt'
SYMS = 'config/GNLJ82/symbols.txt'
IDENT = re.compile(r'[A-Za-z_][A-Za-z0-9_]*')


def dol_reader():
    d = open('orig/GNLJ82/sys/main.dol', 'rb').read()
    offs = struct.unpack('>18I', d[0:0x48])
    addrs = struct.unpack('>18I', d[0x48:0x90])
    sizes = struct.unpack('>18I', d[0x90:0xD8])

    def rd(a, n):
        for o, ad, s in zip(offs, addrs, sizes):
            if ad <= a < ad + s:
                return d[o + a - ad:o + a - ad + n]
    return rd


def strip_comments(s):
    s = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), s, flags=re.S)
    s = re.sub(r'"(?:\\.|[^"\\\n])*"', lambda m: '"' + ' ' * (len(m.group(0)) - 2) + '"', s)
    s = re.sub(r"'(?:\\.|[^'\\\n])'", "' '", s)
    return s


def chunks(text):
    """Top-level items.  A comment directly above an item belongs to it; a
    comment followed by a blank line and a whole #if..#endif are items."""
    lines = text.split('\n')
    clean = strip_comments(text).split('\n')
    assert len(lines) == len(clean)
    out, cur, depth, paren, cond = [], [], 0, 0, 0

    def flush():
        if any(x.strip() for x in cur):
            out.append('\n'.join(cur).strip('\n'))
        del cur[:]
    for raw, c in zip(lines, clean):
        t = c.strip()
        if not raw.strip():
            # blank line: ends a pending comment-only item
            if cur and depth == 0 and paren == 0 and cond == 0 and not any(strip_comments(x).strip() for x in [strip_comments('\n'.join(cur))]):
                flush()
            elif cur:
                cur.append(raw)
            continue
        cur.append(raw)
        if t.startswith('#'):
            if re.match(r'#\s*if', t):
                cond += 1
            elif re.match(r'#\s*endif', t):
                cond -= 1
            if cond == 0 and depth == 0 and not t.endswith('\\') and (re.match(r'#\s*endif', t) or len([x for x in strip_comments('\n'.join(cur)).split('\n') if x.strip()]) == 1):
                flush()
            continue
        if cur and len(cur) >= 2 and clean_prev_continues(cur[-2]):
            if not t.endswith('\\'):
                if cond == 0 and depth == 0:
                    flush()
            continue
        depth += c.count('{') - c.count('}')
        paren += c.count('(') - c.count(')')
        if cond == 0 and depth == 0 and paren == 0 and t and (t.endswith(';') or t.endswith('}')):
            flush()
    flush()
    return out


def clean_prev_continues(line):
    return line.rstrip().endswith('\\') and line.lstrip().startswith('#') or line.rstrip().endswith('\\')


def classify(chunk, fn_addr, obj_addr):
    c = strip_comments(chunk).strip()
    if not c:
        names = [n for n in IDENT.findall(chunk) if n in fn_addr]
        return ('note', names[0]) if names else ('shared', None)
    if c.startswith('#'):
        return ('shared', None)
    head = c.split('{')[0]
    if c.endswith('}') and '(' in head and not re.match(r'(typedef|static\s+inline|inline|struct|union|enum)\b', c):
        m = re.search(r'([A-Za-z_][A-Za-z0-9_]*)\s*\(', head)
        if m and m.group(1) in fn_addr:
            return ('fn', m.group(1))
    if not re.match(r'(typedef|extern|struct|union|enum)\b', c) and not ('(' in head and c.endswith('}')):
        eq = c.split('=')[0]
        if '(' not in eq.replace('__attribute__((', '').replace('aligned(', ''):
            names = IDENT.findall(re.sub(r'__attribute__\s*\(\(.*?\)\)', '', re.sub(r'\[[^\]]*\]', '', eq)))
            if names and names[-1] in obj_addr:
                return ('obj', names[-1])
    return ('shared', None)


def declared_names(chunk):
    """Names a shared chunk introduces (None = always keep)."""
    c = strip_comments(chunk).strip()
    if not c or c.startswith('#include'):
        return None
    if c.startswith('#'):
        d = re.findall(r'#\s*define\s+([A-Za-z_][A-Za-z0-9_]*)', c)
        if re.match(r'#\s*pragma', c):
            return None
        f = [] if d and not re.match(r'#\s*if', c) else [m for m in re.findall(r'([A-Za-z_][A-Za-z0-9_]*)\s*\(', c) if m not in ('defined', 'aligned', '__attribute__', 'if', 'while', 'for', 'switch', 'return', 'sizeof')]
        return d + f
    if re.match(r'(static\s+)?inline\b|static\s+inline\b', c) and c.endswith('}'):
        m = re.search(r'([A-Za-z_][A-Za-z0-9_]*)\s*\(', c.split('{')[0])
        return [m.group(1)] if m else None
    if c.startswith('typedef'):
        tail = c[c.rfind('}') + 1:] if '}' in c else c
        fp = re.search(r'\(\s*\*\s*([A-Za-z_][A-Za-z0-9_]*)\s*\)', tail)
        if fp:
            return [fp.group(1)]
        ids = IDENT.findall(re.sub(r'\[[^\]]*\]', '', tail))
        tag = re.match(r'typedef\s+(?:struct|union|enum)\s+([A-Za-z_][A-Za-z0-9_]*)', c)
        return ([ids[-1]] if ids else []) + ([tag.group(1)] if tag else []) or None
    if re.match(r'(struct|union|enum)\b', c) and c.endswith(';') and '{' in c:
        m = re.match(r'(?:struct|union|enum)\s+([A-Za-z_][A-Za-z0-9_]*)', c)
        return [m.group(1)] if m else None
    if '{' in c:
        return None
    if '(' in c:
        fp = re.search(r'\(\s*\*\s*([A-Za-z_][A-Za-z0-9_]*)\s*\)\s*\(', c)
        if fp:
            return [fp.group(1)]
        m = re.search(r'([A-Za-z_][A-Za-z0-9_]*)\s*\(', c)
        return [m.group(1)] if m else None
    return None  # plain declarations are handled name by name


def prune_decl_list(chunk, used):
    """`extern T a, b[4], c;` -> keep the names that are used. '' if none."""
    c = strip_comments(chunk).strip()
    if c.startswith('#') or '(' in c or '{' in c or not c.endswith(';') or c.startswith('typedef'):
        return chunk
    if re.match(r'(struct|union|enum)\s+[A-Za-z_][A-Za-z0-9_]*\s*;', c):
        return chunk
    body = chunk[:chunk.rstrip().rfind(';')]
    parts = body.split(',')
    first = parts[0]
    m = re.search(r'(\**\s*[A-Za-z_][A-Za-z0-9_]*\s*(?:\[[^\]]*\]\s*)*)$', first)
    if not m:
        return chunk
    prefix, decls = first[:m.start()], [m.group(1)] + parts[1:]
    keep = [d for d in decls if IDENT.findall(re.sub(r'\[[^\]]*\]', '', d))[-1:] and IDENT.findall(re.sub(r'\[[^\]]*\]', '', d))[-1] in used]
    if len(keep) == len(decls):
        return chunk
    if not keep:
        return ''
    return prefix.rstrip() + ' ' + ', '.join(d.strip() for d in keep) + ';'


def declared_list(chunk):
    """Names of a plain declaration list, or None if it is not one."""
    c = strip_comments(chunk).strip()
    if c.startswith('#') or '(' in c or '{' in c or not c.endswith(';') or c.startswith('typedef'):
        return None
    if re.match(r'(struct|union|enum)\s+[A-Za-z_][A-Za-z0-9_]*\s*;', c):
        return None
    return True


def unit_block(splits, unit):
    m = re.search(r'^%s:\n((?:\t.*\n)*)' % re.escape(unit), splits, re.M)
    secs = {}
    for name, lo, hi in re.findall(r'\t(\S+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)', m.group(1)):
        secs[name] = (int(lo, 16), int(hi, 16))
    return m, secs


def main():
    args = sys.argv[1:]
    units, cuts = [], []
    i = 0
    while i < len(args):
        if args[i] == '--at':
            a, n = args[i + 1].split('=')
            cuts.append((int(a, 16), n)); i += 2
        else:
            units.append(args[i]); i += 1
    cuts.sort()
    names = [units[0]] + [n for _, n in cuts]
    starts = [0] + [a for a, _ in cuts]

    fn_addr, obj_addr = {}, {}
    for line in open(SYMS):
        m = re.match(r'(\S+) = \.?(\w+):0x([0-9A-F]+);', line)
        if not m:
            continue
        (fn_addr if (m.group(2) == 'text') else obj_addr)[m.group(1)] = (m.group(2), int(m.group(3), 16))

    def part_of(addr):
        return max(k for k in range(len(starts)) if starts[k] <= addr)

    stream, src = [], []
    for ui, u in enumerate(units):
        cs = chunks(open('src/' + u).read())
        stream += cs
        src += [ui] * len(cs)
    kinds = [classify(c, fn_addr, obj_addr) for c in stream]
    # functions
    owner = [None] * len(stream)
    for k, (kind, name) in enumerate(kinds):
        if kind in ('fn', 'note'):
            owner[k] = part_of(fn_addr[name][1])
    # objects: first function that names them
    fn_text = [(owner[k], set(IDENT.findall(strip_comments(stream[k])))) for k in range(len(stream)) if kinds[k][0] == 'fn']
    obj_ids = {k: set(IDENT.findall(strip_comments(stream[k]))) for k in range(len(stream)) if kinds[k][0] == 'obj'}
    for k, (kind, name) in enumerate(kinds):
        if kind == 'obj':
            hit = [p for p, ids in fn_text if name in ids]
            owner[k] = min(hit) if hit else None
    # objects only other objects name (strings in a table) follow those
    for _ in range(4):
        for k, (kind, name) in enumerate(kinds):
            if kind == 'obj' and owner[k] is None:
                hit = [owner[j] for j, ids in obj_ids.items() if j != k and name in ids and owner[j] is not None]
                if hit:
                    owner[k] = min(hit)
    last = 0
    for k, (kind, name) in enumerate(kinds):
        if kind == 'obj':
            if owner[k] is None:
                owner[k] = last
            last = owner[k]
    parts = []
    for p in range(len(names)):
        seen, body = set(), []
        # shared items come only from the units this part has code from
        mine = set(src[k] for k in range(len(stream)) if owner[k] == p and kinds[k][0] == 'fn')
        for k, c in enumerate(stream):
            if owner[k] is None and src[k] not in mine:
                continue
            if owner[k] is None:
                if c in seen:
                    continue
                seen.add(c)
                body.append(c)
            elif owner[k] == p:
                body.append(c)
        # keep the shared items the part names, growing to a fixed point
        kind_of = [classify(c, fn_addr, obj_addr)[0] for c in body]
        used = set()
        keep = [k != 'shared' for k in kind_of]
        for k, c in enumerate(body):
            if keep[k]:
                used.update(IDENT.findall(strip_comments(c)))
        final = list(body)
        while True:
            changed = False
            for k, c in enumerate(body):
                if keep[k]:
                    continue
                if not strip_comments(c).strip():
                    continue  # loose comment: decided below
                dn = declared_names(c)
                if dn is None:
                    n = prune_decl_list(c, used)
                    if n == c and declared_list(c) is None:
                        take = True     # includes and anything not understood
                    else:
                        take = bool(n)
                        final[k] = n
                else:
                    take = any(x in used for x in dn)
                if take:
                    keep[k] = True
                    changed = True
                    used.update(IDENT.findall(strip_comments(final[k])))
            if not changed:
                break
        # a decl list may need more of its names after later additions
        for k, c in enumerate(body):
            if keep[k] and kind_of[k] == 'shared' and declared_names(c) is None and declared_list(c) is not None:
                final[k] = prune_decl_list(c, used)
        body = [final[k] for k in range(len(body)) if keep[k] and final[k]]
        parts.append(body)

    # sections
    splits = open(SPLITS).read()
    rd = dol_reader()
    blocks = [unit_block(splits, u) for u in units]
    sec_names = []
    for _, secs in blocks:
        for s in secs:
            if s not in sec_names:
                sec_names.append(s)
    span = {s: (min(b[1][s][0] for b in blocks if s in b[1]), max(b[1][s][1] for b in blocks if s in b[1])) for s in sec_names}
    cut = {s: [span[s][0]] + [None] * len(cuts) + [span[s][1]] for s in sec_names}
    # text
    for k, (a, _) in enumerate(cuts):
        cut['.text'][k + 1] = a
    # extab: entries of extabindex are (function, size, extab) in function order
    if 'extabindex' in span:
        lo, hi = span['extabindex']
        ents = [struct.unpack('>III', rd(a, 12)) + (a,) for a in range(lo, hi, 12)]
        for k, (a, _) in enumerate(cuts):
            nxt = [e for e in ents if e[0] >= a]
            cut['extabindex'][k + 1] = nxt[0][3] if nxt else hi
            cut['extab'][k + 1] = nxt[0][2] if nxt else span['extab'][1]
    # data sections: lowest object of each later part
    for s in sec_names:
        if s in ('.text', 'extab', 'extabindex'):
            continue
        lows = [None] * len(names)
        for k, (kind, name) in enumerate(kinds):
            if kind == 'obj' and '.' + obj_addr[name][0] == s or kind == 'obj' and obj_addr[name][0] == s.lstrip('.'):
                p = owner[k]
                a = obj_addr[name][1]
                lows[p] = a if lows[p] is None else min(lows[p], a)
        nxt = span[s][1]
        for p in range(len(names) - 1, 0, -1):
            if lows[p] is not None:
                nxt = lows[p]
            cut[s][p] = nxt
    new_blocks = []
    for p, n in enumerate(names):
        lines = [n + ':']
        for s in sec_names:
            lo, hi = cut[s][p], cut[s][p + 1]
            if lo is not None and hi is not None and lo < hi:
                lines.append('\t%-11s start:0x%08X end:0x%08X' % (s, lo, hi))
        new_blocks.append('\n'.join(lines) + '\n')
        print(new_blocks[-1])
    for m, _ in blocks[1:]:
        splits = splits.replace(m.group(0) + '\n', '').replace(m.group(0), '')
    first = blocks[0][0].group(0)
    splits = splits.replace(first, '\n'.join(new_blocks))
    open(SPLITS, 'w').write(splits)

    cfg = open('configure.py').read()
    m0 = re.search(r'^( *)Object\((\w+), "%s"(.*)\),.*\n' % re.escape(units[0]), cfg, re.M)
    for u in units[1:]:
        cfg = re.sub(r'^ *Object\(\w+, "%s".*\n' % re.escape(u), '', cfg, flags=re.M)
    cfg = cfg.replace(m0.group(0), ''.join('%sObject(%s, "%s"%s),\n' % (m0.group(1), m0.group(2), n, m0.group(3)) for n in names))
    open('configure.py', 'w').write(cfg)

    for u in units:
        os.remove('src/' + u)
    for n, body in zip(names, parts):
        incs = [b for b in body if b.startswith('#include')]
        rest = [b for b in body if not b.startswith('#include')]
        open('src/' + n, 'w').write('\n'.join(incs) + '\n\n' + '\n\n'.join(rest) + '\n')
        print(n, len(rest), 'items')


if __name__ == '__main__':
    main()
