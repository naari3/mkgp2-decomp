#!/usr/bin/env python3
"""Type the map-animation data tables written as `const void *const` arrays.

    python3 -I tools/type_track_tables.py FILE...

The tables come in four shapes, all read by clMapAnimManager (MapAnim.cpp,
include/game/types/TrackKey.h):

  k<joint>_Tracks[9]   nine channel pointers to TrackKey runs -> TrackSet
  k<file>_Joints[2n]   joint name / TrackSet pairs, ended by {0, kNoTracks}
                       -> TrackBinding[n]
  k<file>_Extra[2n]    joint name / child-name list pairs, ended by {0, 0}
                       -> ChildBinding[n]
  name lists           joint names ended by 0 -> const char *const []

Only one-line definitions `extern const void *const NAME[N] = {...};` (and
their `extern const void *const NAME[];` declarations) are rewritten, and a
table is only typed when every element fits its shape; anything else is left
as it is and listed.  The bytes do not change: rebuild and compare the
SHA-1 afterwards.
"""
import re
import sys

DEF = re.compile(r'^(?P<lead>(?:extern "C" |extern |static )?)const void \*const (?P<name>\w+)\[(?P<n>\d*)\] = \{(?P<body>.*)\};\s*$')
DECL = re.compile(r'^(?P<lead>extern (?:"C" )?)const void \*const (?P<name>\w+)\[\];\s*$')
NULL = re.compile(r'^\((?:const )?void \*\)0(?:x0+)?$|^0$')
MULTI = re.compile(r'^((?:extern "C" |extern |static )?const void \*const \w+\[\d*\] = \{)\n((?:[^\n]*\n)*?)\};$', re.M)


def join_multiline(text):
    """`const void *const X[N] = {` with one element per line -> one line."""
    def one(m):
        items = [l.strip().rstrip(',') for l in m.group(2).split('\n') if l.strip()]
        return m.group(1) + ', '.join(items) + '};'
    return MULTI.sub(one, text)


def norm(x):
    x = x.strip()
    x = re.sub(r'^\((?:const )?void \*\)(?=&|")', '', x)
    if x.startswith('&'):
        x = x[1:]
    return x


def split_items(body):
    items, depth, cur, q = [], 0, '', False
    for ch in body:
        if q:
            cur += ch
            if ch == '"' and not cur.endswith('\\"'):
                q = False
            continue
        if ch == '"':
            q = True
        elif ch in '({':
            depth += 1
        elif ch in ')}':
            depth -= 1
        elif ch == ',' and depth == 0:
            items.append(cur.strip())
            cur = ''
            continue
        cur += ch
    if cur.strip():
        items.append(cur.strip())
    return items


def is_null(x):
    return bool(NULL.match(x))


def is_str(x):
    return x.startswith('"')


def classify(defs, keys, zero_sets):
    """name -> kind ('set', 'names', 'bind', 'child') or None."""
    kinds = {}
    for name, items in defs.items():
        if len(items) == 9 and all(is_null(x) or x in keys for x in items):
            kinds[name] = 'set'
        elif items and all(is_str(x) or is_null(x) for x in items) and is_null(items[-1]):
            kinds[name] = 'names'
    for name in zero_sets:
        kinds[name] = 'set'
    for name, items in defs.items():
        if name in kinds or len(items) % 2:
            continue
        pairs = list(zip(items[0::2], items[1::2]))
        heads, tails = pairs[:-1], pairs[-1]
        if not heads or not all(is_str(a) for a, _ in heads) or not is_null(tails[0]):
            continue
        targets = [b for _, b in heads]
        if all(kinds.get(b) == 'set' for b in targets) and kinds.get(tails[1]) == 'set':
            kinds[name] = 'bind'
        elif all(kinds.get(b) == 'names' for b in targets) and is_null(tails[1]):
            kinds[name] = 'child'
    return kinds


def classify_again(defs, kinds):
    for name, items in defs.items():
        if name in kinds or len(items) % 2 or len(items) < 4:
            continue
        pairs = list(zip(items[0::2], items[1::2]))
        heads, tail = pairs[:-1], pairs[-1]
        if not all(is_str(a) for a, _ in heads) or not is_null(tail[0]):
            continue
        if all(kinds.get(b) in ('set', 'blob') for _, b in heads) and kinds.get(tail[1]) == 'set':
            kinds[name] = 'bind'
        elif all(kinds.get(b) == 'names' for _, b in heads) and is_null(tail[1]):
            kinds[name] = 'child'
    return kinds


def z(x):
    return '0' if is_null(x) else x


def emit(lead, name, n, items, kind, blobs=()):
    if kind == 'set':
        return '%sconst TrackSet %s = {{%s}};' % (lead, name, ', '.join(z(x) for x in items))
    if kind == 'group':
        quads = [items[i:i + 4] for i in range(0, len(items), 4)]
        body = ', '.join('{%s}' % ', '.join(z(x) for x in q) for q in quads)
        return '%sconst TrackGroup %s[%d] = {%s};' % (lead, name, len(quads), body)
    if kind == 'names':
        return '%sconst char *const %s[%s] = {%s};' % (lead, name, n, ', '.join(z(x) for x in items))
    pairs = list(zip(items[0::2], items[1::2]))
    if kind == 'bind':
        body = ', '.join(('{%s, (const TrackSet *)%s}' if b in blobs else '{%s, &%s}') % (z(a), b) for a, b in pairs)
        return '%sconst TrackBinding %s[%d] = {%s};' % (lead, name, len(pairs), body)
    body = ', '.join('{%s, %s}' % (z(a), z(b)) for a, b in pairs)
    return '%sconst ChildBinding %s[%d] = {%s};' % (lead, name, len(pairs), body)


DECL_FMT = {
    'set': '%sconst TrackSet %s;',
    'names': '%sconst char *const %s[];',
    'bind': '%sconst TrackBinding %s[];',
    'child': '%sconst ChildBinding %s[];',
    'group': '%sconst TrackGroup %s[];',
}


def process(path):
    lines = join_multiline(open(path).read()).split('\n')
    defs = {}
    for l in lines:
        m = DEF.match(l)
        if m:
            defs[m.group('name')] = [norm(x) for x in split_items(m.group('body'))]
    text = '\n'.join(lines)
    keys = set(re.findall(r'const TrackKey (\w+)\[', text))
    zero_sets = set(re.findall(r'const unsigned int (\w+)\[9\] = \{ ?(?:0x0+, ){8}0x0+ ?\};', text))
    blobs = set()
    kinds = classify(defs, keys, zero_sets)
    # tables an earlier run already typed
    for k, pat in (('set', r'const TrackSet (\w+)\b'), ('names', r'const char \*const (\w+)\['),
                   ('bind', r'const TrackBinding (\w+)\['), ('child', r'const ChildBinding (\w+)\[')):
        for name in re.findall(pat, text):
            kinds.setdefault(name, k)
    # a TrackSet with unreferenced words after it (kept as one object): bound
    # through a cast
    for name, items in defs.items():
        if name not in kinds and len(items) > 9 and all(is_null(x) or x in keys for x in items[:9]):
            kinds[name] = 'blob'
    kinds = classify_again(defs, kinds)
    for name, items in defs.items():
        if name in kinds or len(items) % 4 or len(items) < 8:
            continue
        quads = [items[i:i + 4] for i in range(0, len(items), 4)]
        ok = all(is_null(q[0]) if i == len(quads) - 1 else is_str(q[0]) for i, q in enumerate(quads))
        ok = ok and all(all(is_null(x) for x in q[1:]) for q in quads[-1:])
        for q in quads[:-1]:
            ok = ok and (is_null(q[1]) or kinds.get(q[1]) == 'bind') and (is_null(q[2]) or kinds.get(q[2]) == 'child') \
                and (is_null(q[3]) or kinds.get(q[3]) == 'names')
        if ok:
            kinds[name] = 'group'
    for name in [n for n, k in kinds.items() if k == 'blob']:
        del kinds[name]
        blobs.add(name)
    out, left = [], []
    for l in lines:
        m = DEF.match(l)
        if m:
            k = kinds.get(m.group('name'))
            if k:
                l = emit(m.group('lead'), m.group('name'), m.group('n'), defs[m.group('name')], k, blobs)
            else:
                left.append(m.group('name'))
                # a table left untyped still points at the TrackSets: take their address
                items = ['&' + x if kinds.get(x) == 'set' else x for x in defs[m.group('name')]]
                l = '%sconst void *const %s[%s] = {%s};' % (m.group('lead'), m.group('name'), m.group('n'), ', '.join(items))
        else:
            m = DECL.match(l)
            if m and kinds.get(m.group('name')):
                l = DECL_FMT[kinds[m.group('name')]] % (m.group('lead'), m.group('name'))
            for zname in zero_sets:
                l = re.sub(r'^((?:extern (?:"C" )?)?)const unsigned int %s\[9\] = \{ ?(?:0x0+, ){8}0x0+ ?\};$' % zname,
                           r'\1const TrackSet %s = {{0, 0, 0, 0, 0, 0, 0, 0, 0}};' % zname, l)
                l = re.sub(r'^(extern (?:"C" )?)const unsigned int %s\[\];$' % zname, r'\1const TrackSet %s;' % zname, l)
                l = l.replace('(const TrackSet *)%s' % zname, '&%s' % zname)
        out.append(l)
    open(path, 'w').write('\n'.join(out))
    counts = {}
    for k in kinds.values():
        counts[k] = counts.get(k, 0) + 1
    print('%s: %s; left: %s' % (path, counts, ' '.join(left) or 'none'))


if __name__ == '__main__':
    for p in sys.argv[1:]:
        process(p)
