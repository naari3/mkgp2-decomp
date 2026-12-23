#!/usr/bin/env python3
"""Find structs defined inside a source file that are partial copies of a type in include/game.

Every src/game unit is preprocessed with its own flags and read with tools/cstruct.py. A
struct whose definition is in the .c/.cpp itself is a *local* struct; a struct defined in
an include/game header is a *shared* one (its layout is taken from whichever unit parses
it). A local struct is reported as a view of a shared type when most of its named members
(padding names left out) sit at an offset and size where the shared type has a member too.

  python3 -I tools/partial_views.py                 # table, best match per local struct
  python3 -I tools/partial_views.py --md            # the same as a Markdown list
  python3 -I tools/partial_views.py --min 0.8 --jobs 8

A hit is a lead, not a proof: two unrelated records can share a few offsets. Check the
users before folding a view (docs/thread_tips.md, "Folding per-file item and effect views").
"""
import argparse, os, re, sys
from multiprocessing import Pool

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cstruct  # noqa: E402

ROOT = cstruct.ROOT
KIND = {'schar': 'char', 'uchar': 'char', 'uint': 'int', 'ushort': 'short', 'ullong': 'llong'}
PAD = re.compile(r'^(_?pad|unk|opaque|gap|reserved|filler|field_?[0-9a-fA-F]+$|x[0-9a-fA-F]{1,3}$|_)', re.I)
DEF = re.compile(r'\b(?:struct|class)\s+(\w+)\s*(?::[^{;()]*)?\{')


def header_index():
    idx = {}
    for dp, dn, fn in os.walk(os.path.join(ROOT, 'include', 'game')):
        for f in fn:
            if not f.endswith('.h'): continue
            p = os.path.join(dp, f)
            for m in DEF.finditer(open(p, errors='replace').read()):
                idx.setdefault(m.group(1), os.path.relpath(p, ROOT))
    return idx


def collapse(leaves):
    """One entry per array member (offset of its first element, whole size)."""
    out = []
    for o, z, k, path in leaves:
        base = re.sub(r'\[\d+\]$', '', path)
        if out and base != path and out[-1][3] == base and out[-1][0] + out[-1][1] == o and out[-1][2] == k:
            out[-1] = (out[-1][0], out[-1][1] + z, k, base)
        else:
            out.append((o, z, k, base if base != path and path.endswith('[0]') else path))
    return out


def last(path):
    parts = [x for x in re.split(r'[.\[\]]', path) if x and not x.isdigit()]
    return parts[-1].lower() if parts else ''


def named(leaves):
    out = []
    for o, z, k, path in collapse(leaves):
        parts = [x for x in re.split(r'[.\[\]]', path) if x and not x.isdigit()]
        if not parts or any(PAD.match(x) for x in parts): continue
        out.append((o, z, k, path))
    return out


def scan(src):
    try:
        text = cstruct.preprocess(src)
        if not text: return src, {}, {}
        p = cstruct.Parser(text)
    except Exception:
        return src, {}, {}
    raw = open(os.path.join(ROOT, src), errors='replace').read()
    local_names = {m.group(1) for m in DEF.finditer(raw)}
    types = {}
    for name, t in list(p.tags.items()) + list(p.typedefs.items()):
        if t is None or getattr(t, 'kind', '') != 'struct' or getattr(t, 'union', False): continue
        if getattr(t, 'incomplete', False): continue
        try:
            size, _ = t.size_align()
            lv = cstruct.leaves(t)
        except Exception:
            continue
        types[name] = (size, lv)
    local = {n: v for n, v in types.items() if n in local_names}
    shared = {n: v for n, v in types.items() if n not in local_names}
    return src, local, shared


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--min', type=float, default=0.8, help='share of named members that must line up')
    ap.add_argument('--least', type=int, default=4, help='fewest lined-up members')
    ap.add_argument('--jobs', type=int, default=8)
    ap.add_argument('--md', action='store_true')
    a = ap.parse_args()
    hdr = header_index()
    srcs = []
    for dp, dn, fn in os.walk(os.path.join(ROOT, 'src', 'game')):
        for f in sorted(fn):
            if f.endswith(('.c', '.cpp')) and 'autodata' not in dp: srcs.append(os.path.relpath(os.path.join(dp, f), ROOT))
    srcs.sort()
    with Pool(a.jobs) as pool:
        res = pool.map(scan, srcs)
    catalog = {}
    for src, local, shared in res:
        for n, v in shared.items():
            if n in hdr and n not in catalog and v[0] >= 0x10: catalog[n] = v
    cat = {n: (s, {(o, z): (k, p) for o, z, k, p in named(lv)}) for n, (s, lv) in catalog.items()}
    hits = []
    for src, local, shared in res:
        for n, (size, lv) in local.items():
            if n in hdr or n.endswith('_Pool') or n.startswith(('lbl_', 'data_')): continue
            mine = named(lv)
            if len(mine) < a.least or size < 0x14: continue
            best = None
            for tn, (ts, tl) in cat.items():
                if ts < size: continue
                if len(tl) < 6: continue
                same = sum(1 for o, z, k, p in mine if (o, z) in tl and KIND.get(tl[(o, z)][0], tl[(o, z)][0]) == KIND.get(k, k))
                if same < a.least or same < a.min * len(mine): continue
                hit = [(o, z, k, p) for o, z, k, p in mine if (o, z) in tl]
                names = sum(1 for o, z, k, p in hit if len(last(p)) > 2 and last(p) == last(tl[(o, z)][1]))
                kinds = len({KIND.get(k, k) for o, z, k, p in hit})
                if names < 1 and kinds < 3: continue
                key = (same + names, -(ts - size))
                if best is None or key > best[0]: best = (key, tn, ts, same)
            if best:
                hits.append((best[1], src, n, best[3], len(mine), size, best[2]))
    hits.sort(key=lambda h: (h[0], h[1], h[2]))
    by_type = {}
    for h in hits: by_type.setdefault(h[0], []).append(h)
    order = sorted(by_type, key=lambda t: (-len(by_type[t]), t))
    if a.md:
        print('%d local structs in %d files look like partial copies of %d shared types.\n'
              % (len(hits), len({h[1] for h in hits}), len(by_type)))
        for t in order:
            print('- `%s` (%s): %s' % (t, hdr[t], ', '.join('%s in %s' % (h[2], h[1].replace('src/game/', '')) for h in by_type[t])))
        return
    for t in order:
        for h in by_type[t]:
            print('%-24s %-48s %-28s %3d/%-3d 0x%X/0x%X' % (t, h[1], h[2], h[3], h[4], h[5], h[6]))
    print('# %d local structs, %d files, %d shared types' % (len(hits), len({h[1] for h in hits}), len(by_type)), file=sys.stderr)


if __name__ == '__main__':
    main()
