#!/usr/bin/env python3
"""Join adjacent units into the first one, mechanically.

    python3 -I tools/join_units.py game/A.c game/B.c game/C.cpp ...

The units must be adjacent in .text (splits.txt order) and built with the
same compiler. Each former unit becomes a block of the first file between
`#pragma push` and `#pragma pop`, with the settings of its own command line
that differ from the first unit's (`exceptions`, `use_lmw_stmw`,
`readonly_strings`; a C++ unit joined into a C file gets `#pragma cplusplus
on`, a C unit joined into a C++ file is wrapped in `extern "C" { }`). Any other difference in flags stops the
tool. splits.txt, configure.py and tools/extab_user_renames.json follow.

`--cpp game/Name.cpp` writes the joined file under that new name as C++: for
a C unit followed by the C++ unit of the same class. C units go inside
`extern "C" { }`; fix what C++ refuses (a `void *` assigned to a typed
pointer), keep plain `static` helpers plain (docs/thread_tips.md).

`--reverse` writes the blocks last unit first, for units built with
`-inline deferred` (generated in the reverse of the source order).

It does not build. Afterwards: fix what does not compile (two blocks that
define the same static function, typedef or macro), `bash tools/helpers/b.sh
12` twice, `cmp` the dol. The blocks are a starting point: the pragmas say
which settings the former units were matched with, not that the original
file had them.

Docs: docs/thread_tips.md, "Joining units mechanically".
"""
import json
import os
import re
import shutil
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import own_pool as op

ROOT = op.ROOT
SWITCH = {'-Cpp_exceptions on': ('exceptions', 'on'), '-Cpp_exceptions off': ('exceptions', 'off'),
          '-use_lmw_stmw on': ('use_lmw_stmw', 'on'), '-use_lmw_stmw off': ('use_lmw_stmw', 'off'),
          '-rostr': ('readonly_strings', 'on')}
DEFAULT = {'exceptions': 'off', 'use_lmw_stmw': 'off', 'readonly_strings': 'off'}


def die(msg):
    raise SystemExit('join_units: ' + msg)


def config_line(conf, unit):
    m = re.search(r'^[ \t]*(?:Msl)?Object\(Matching, "%s"(.*?)\),[ \t]*(?:#[^\n]*)?\n' % re.escape(unit), conf, re.M)
    if not m: die('no Matching object line for %s in configure.py' % unit)
    rest = m.group(1)
    fl = re.search(r'extra_cflags=\[([^\]]*)\]', rest)
    flags = re.findall(r'"([^"]*)"', fl.group(1)) if fl else []
    if fl and '*' in fl.group(1): die('%s: flag list with a spread, join by hand' % unit)
    pad = re.search(r'extab_padding=(b"[^"]*")', rest)
    ver = re.search(r'mw_version="([^"]*)"', rest)
    return m, flags, pad.group(1) if pad else None, ver.group(1) if ver else None


def split_block(sp, unit):
    m = re.search(r'^%s:\n((?:\t.*\n)+)' % re.escape(unit), sp, re.M)
    if not m: die('no splits.txt entry for ' + unit)
    secs = {}
    for name, a, b in re.findall(r'\t(\S+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)', m.group(1)):
        secs[name] = (int(a, 16), int(b, 16))
    return m, secs


def main():
    rev = '--reverse' in sys.argv
    args = [a for a in sys.argv[1:] if a != '--reverse']
    cpp = None   # --cpp game/Name.cpp: the joined file, C units inside extern "C"
    if '--cpp' in args:
        k = args.index('--cpp'); cpp = args[k + 1]; del args[k:k + 2]
        if not cpp.endswith('.cpp') or os.path.exists(os.path.join(ROOT, 'src', cpp)): die('--cpp wants a new .cpp path')
    units = args
    if len(units) < 2: die(__doc__)
    conf = open(os.path.join(ROOT, 'configure.py')).read()
    sp = open(op.SPLITS).read()
    info = []
    for u in units:
        m, flags, pad, ver = config_line(conf, u)
        sm, secs = split_block(sp, u)
        info.append(dict(unit=u, flags=flags, pad=pad, ver=ver, secs=secs, cpp=u.endswith('.cpp')))
    first = info[0]
    if any(i['ver'] != first['ver'] for i in info): die('different mw_version')
    # settings per unit
    for i in info:
        st = dict(DEFAULT); other = []
        for f in i['flags']:
            if f in SWITCH: st[SWITCH[f][0]] = SWITCH[f][1]
            else: other.append(f)
        # a unit with an extab range and no exceptions flag got its entries some
        # other way (hand-written tables); in the joined file the compiler makes them
        if 'extab' in i['secs']: st['exceptions'] = 'on'
        i['st'] = st; i['other'] = sorted(other)
    if any(i['other'] != first['other'] for i in info):
        die('flags differ beyond the pragma switches: ' + '; '.join('%s %s' % (i['unit'], i['other']) for i in info))
    # sections must be contiguous
    merged = {}
    order = []
    for i in info:
        for name, (a, b) in i['secs'].items():
            if name not in merged: merged[name] = [a, b]; order.append(name)
            elif merged[name][1] == a: merged[name][1] = b
            else: die('%s of %s starts at %#x, the units before end at %#x' % (name, i['unit'], a, merged[name][1]))
    # old objects, for the rename keys
    ren_text = open(os.path.join(ROOT, 'tools', 'extab_user_renames.json')).read()
    renames = json.loads(ren_text)
    old = {}
    for i in info:
        if renames.get('src/' + i['unit']):
            obj, err, _ = op.compile_unit(i['unit'])
            if err: die('%s does not compile before the join: %s' % (i['unit'], err))
            old[i['unit']] = obj + '.join'; shutil.copy(obj, old[i['unit']])
    # the joined source
    parts = []
    for i in info:
        body = open(os.path.join(ROOT, 'src', i['unit'])).read().rstrip('\n') + '\n'
        # only what differs from the command line the joined file keeps (the first unit's)
        prag = ['#pragma %s %s' % (k, i['st'][k]) for k in ('exceptions', 'use_lmw_stmw', 'readonly_strings') if i['st'][k] != first['st'][k]]
        if i['cpp'] and not first['cpp'] and not cpp: prag.append('#pragma cplusplus on')
        head = ['/* ---- %s ---- */' % os.path.basename(i['unit'])]
        if prag: head += ['#pragma push'] + prag
        # a C unit in a C++ file: its functions keep their unmangled names
        if (first['cpp'] or cpp) and not i['cpp']: body = 'extern "C" {\n' + body + '}\n'
        parts.append('\n'.join(head) + '\n' + body + ('#pragma pop\n' if prag else ''))
    if rev: parts.reverse()   # -inline deferred: the file is generated last function first
    old_first = first['unit']
    if cpp:
        os.remove(os.path.join(ROOT, 'src', old_first))
        conf = conf.replace('"%s"' % old_first, '"%s"' % cpp)
        sp = re.sub(r'^%s:\n' % re.escape(old_first), cpp + ':\n', sp, flags=re.M)
        first['was'] = old_first; first['unit'] = cpp
    open(os.path.join(ROOT, 'src', first['unit']), 'w').write('\n'.join(parts))
    for i in info[1:]: os.remove(os.path.join(ROOT, 'src', i['unit']))
    # configure.py: the first line stays, with the last unit's extab padding
    for i in info[1:]:
        m, _, _, _ = config_line(conf, i['unit']); conf = conf[:m.start()] + conf[m.end():]
    m, _, _, _ = config_line(conf, first['unit'])
    line = m.group(0)
    lastpad = [i['pad'] for i in info if 'extab' in i['secs']]
    lastpad = lastpad[-1] if lastpad else None
    # A unit without extab_padding is built by the plain rule, which applies
    # no renames: keep the rule when any of the joined units had it.
    if lastpad is None and any(i['pad'] is not None for i in info): lastpad = 'b""'
    line = re.sub(r',\s*extab_padding=b"[^"]*"', '', line)
    if lastpad is not None: line = line.replace('"%s"' % first['unit'], '"%s", extab_padding=%s' % (first['unit'], lastpad), 1)
    conf = conf[:m.start()] + line + conf[m.end():]
    # name lists keyed by unit stem (DATA_ALIGN4_TUS ...): a joined unit's
    # entry moves to the first unit
    stem = lambda u: os.path.splitext(u)[0]
    for i in info[1:]:
        old, new = '    "%s",\n' % stem(i['unit']), '    "%s",\n' % stem(first['unit'])
        if old in conf:
            conf = conf.replace(old, '' if new in conf else new)
            print('configure.py: list entry "%s" now names "%s"' % (stem(i['unit']), stem(first['unit'])))
    open(os.path.join(ROOT, 'configure.py'), 'w').write(conf)
    # splits.txt
    for i in info[1:]:
        sm, _ = split_block(sp, i['unit']); sp = sp[:sm.start()] + sp[sm.end():]
    sm, _ = split_block(sp, first['unit'])
    block = '%s:\n' % first['unit'] + ''.join('\t%-11s start:0x%08X end:0x%08X\n' % (n, merged[n][0], merged[n][1]) for n in order)
    sp = sp[:sm.start()] + block + sp[sm.end():]
    sp = re.sub(r'\n{3,}', '\n\n', sp)
    open(op.SPLITS, 'w').write(sp)
    # rename keys: follow each named object into the joined object
    keys = {}
    if old:
        new, err, _ = op.compile_unit(first['unit'])
        if err:
            print('NOTE the joined file does not compile yet (%s).\ntools/extab_user_renames.json is left as it was: '
                  'move the keys of %s to "src/%s" by hand after fixing it (the @N numbers change)' % (err[:300], ', '.join(old), first['unit']))
            print('joined %d units into src/%s' % (len(info), first['unit']))
            return
        else:
            en = op.Elf(new)
            nat = {}
            for n, v, sh, info_ in en.syms:
                if n and 0 < sh < len(en.names): nat.setdefault((en.names[sh], v), n)
            exn = {}
            rl = {off: en.syms[ri >> 8][0] for off, ri, add in en.relocs('extabindex')}
            ei = en.index('extabindex')
            for off in range(0, len(en.data('extabindex')), 12):
                fn, tb = rl.get(off), rl.get(off + 8)
                if fn is None: continue
                exn[('extabindex', fn)] = nat.get(('extabindex', off))
                if tb: exn[('extab', fn)] = tb
            for i in info:
                u = i.get('was', i['unit'])
                if u not in old: continue
                eo = op.Elf(old[u])
                orl = {off: eo.syms[ri >> 8][0] for off, ri, add in eo.relocs('extabindex')}
                osym = {n: (eo.names[sh], v) for n, v, sh, info_ in eo.syms if n and 0 < sh < len(eo.names)}
                oex = {}
                for off in range(0, len(eo.data('extabindex')), 12):
                    fn, tb = orl.get(off), orl.get(off + 8)
                    if fn is None: continue
                    for n, (sec, v) in osym.items():
                        if sec == 'extabindex' and v == off and n.startswith('@'): oex[n] = ('extabindex', fn)
                    if tb: oex[tb] = ('extab', fn)
                for k, val in renames['src/' + u].items():
                    if not re.match(r'^(@\d+|\w+\$\d+)$', k): keys[k] = val; continue
                    if k in oex:
                        nk = exn.get(oex[k])
                    elif k in osym:
                        sec, v = osym[k]
                        base = i['secs'].get(sec, (0, 0))[0] - merged.get(sec, (0, 0))[0] if sec in i['secs'] else None
                        nk = nat.get((sec, v + base)) if base is not None else None
                    else: nk = None
                    if nk is None: print('NOTE rename key %s of %s (%s) has no object in the joined unit: dropped' % (k, u, val)); continue
                    if nk in keys and keys[nk] != val: print('NOTE rename key clash on %s: %s kept, %s dropped' % (nk, keys[nk], val)); continue
                    keys[nk] = val
    # text edit of the json (never json.dump: the file's layout is kept)
    t = ren_text
    for name in [old_first] + [i['unit'] for i in info[1:]]:
        a = t.find('  "src/%s": {\n' % name)
        if a < 0: continue
        b = t.index('\n  }', a) + len('\n  }')
        if t[b:b + 1] == ',': b += 1
        if t[b:b + 1] == '\n': b += 1
        t = t[:a] + t[b:]
    if keys:
        body = ',\n'.join('    %s: %s' % (json.dumps(k), json.dumps(v)) for k, v in keys.items())
        end = t.rstrip().rstrip('}').rstrip()
        t = end + ',\n  "src/%s": {\n%s\n  }\n}\n' % (first['unit'], body)
    t = re.sub(r',(\s*\n\})\s*$', r'\1\n', t)
    json.loads(t)
    open(os.path.join(ROOT, 'tools', 'extab_user_renames.json'), 'w').write(t)
    print('joined %d units into src/%s' % (len(info), first['unit']))
    for n in order: print('  %-11s %#x..%#x' % (n, merged[n][0], merged[n][1]))


if __name__ == '__main__':
    main()
