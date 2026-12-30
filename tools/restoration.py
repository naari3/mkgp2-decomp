#!/usr/bin/env python3
"""How far the sources are from the form the game was written in.

The matched percentage says the bytes are right. It does not say whether a class
is a class again, whether a struct has one definition, whether data has a type
or whether a function has a name. This counts those, from tracked files only
(no build; about 5 s), for the "Source restoration" page of the Pages site
(tools/gen_restoration_page.py) and for its history.

    python3 tools/restoration.py                 # table
    python3 tools/restoration.py --json          # everything, with the per-class list
    python3 tools/restoration.py --summary       # the flat numbers one history row holds
    python3 tools/restoration.py left            # what is left, by kind, file and address range
    python3 tools/restoration.py left --area game_hi   # the files of one range, most without a reason first

    # history (CI, progress-data branch): one JSON line per commit
    python3 tools/restoration.py append   --history F --sha SHA --ts ISO
    python3 tools/restoration.py backfill --history F [--ref origin/main] [--limit N]

`backfill` adds one row per past day (the last first-parent commit of the day)
that the file does not have yet, by checking those commits out into a temporary
worktree and measuring them with today's tools. Details: docs/notes/restoration.md.
"""
import argparse, collections, json, os, re, shutil, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)

SRC_EXT = ('.c', '.cpp', '.cp', '.h', '.hpp', '.inc')
ADDR_NAME = re.compile(r'_8[0-9A-Fa-f]{7}(_|\b)')
# `*(T *)((char *)p + 0x10)` written out, and the per-file macros that hide it
OFFSET_MACRO = re.compile(r'^[ \t]*#[ \t]*define[ \t]+(\w+)\(([\w, ]*)\)[ \t]+(\(?\*?[ \t]*\([^()]*\*[ \t]*\)[ \t]*\(.*\+.*)$', re.M)
OFFSET_CAST = re.compile(r'\*\s*\(\s*[\w ]+\*+\s*\)\s*\(\s*\(\s*(?:unsigned |signed )?(?:char|u8|s8)\s*\*\s*\)')
# members nobody has named yet: unk_10, unk10, field_0x10, field10
# argument and local names a decompiler made up: param_1, var_r31, temp_f1, local_18, uVar2
GEN_NAME = re.compile(r'\b(?:param_\d+|var_[rf]\d+|temp_[rf]\d+|local_[0-9a-fA-F]+|[uif]Var\d+|pVar\d+|unaff_\w+|in_r\d+)\b')
UNK_MEMBER = re.compile(r'\b(?:unk|field)_?(?:0x)?[0-9A-Fa-f]+\b\s*(?:\[[^\]\n]*\])*\s*(?::\s*\d+\s*)?;')
# Comments that mark a fakematch (docs/matching_rules.md section 3).
COMMENT = re.compile(r'/\*.*?\*/|//[^\n]*(?:\n[ \t]*//[^\n]*)*', re.S)
FAKEMATCH = re.compile(r'fakematch', re.I)
NOT_FAKEMATCH = re.compile(r'\bnot? (?:a )?fakematch', re.I)
# Per-function compiler settings that exist to steer code generation.
CODEGEN_PRAGMA = re.compile(r'^[ \t]*#[ \t]*pragma[ \t]+(opt_\w+|scheduling|peephole|optimization_level|optimize_for_size|'
                            r'ppc_unroll_\w+)\b(?![ \t]+reset)', re.M)
# What a marked fakematch does, by the words of its comment; first hit wins.
FAKEMATCH_KINDS = [
    ('Uncalled function that only places strings or literals', r'uncalled|never called|diagnostic|pool owner|pool-order|pooled'),
    ('Function or data order (reorder tool, specialization, deferred codegen)',
     r'text_order|data_order|reorder|specializ|instantiat|deferred|defer_codegen|\(ordering\)|\(layout\)|text order|placement'),
    ('Permuter output', r'permuter'),
    ('Compiler setting (pragma, scheduling, inlining)', r'pragma|opt_\w+|scheduling|schedule|peephole|compiler setting|inline limit|inlining'),
    ('Register allocation', r'regalloc|register'),
]
# Tables that move code or data after the compiler ran (tools/reorder_*.py).
# text and data order are fakematches; the extab table repairs the order of
# hand-written exception tables and is counted apart.
# text and data: empty since 12-27, the tools are gone; the history keeps their counts
ORDER_TABLES = {'text': 'tools/text_order.json', 'data': 'tools/data_order.json', 'extab': 'tools/extab_order.json'}
SCHEMA = 3      # raise when a number is added: `backfill` then measures each past day again
TYPEDEF = re.compile(r'^(?:typedef\s+)?(struct|union|class)\s+([A-Za-z_]\w*)\s*(?::[^{;]*)?\{', re.M)


def _modules(root, dol):
    """port_readiness / rtti_classes / nonmatching_check pointed at `root`."""
    import port_readiness as P
    P.ROOT = root
    mods = {'P': P}
    try:
        import rtti_classes as R
        R.ROOT = root
        R.TSV = os.path.join(root, 'docs', 'notes', 'rtti_classes.tsv')
        if dol:
            R.find_dol = lambda: dol
        mods['R'] = R
    except Exception:
        pass
    try:
        import nonmatching_check as N
        N.ROOT = root
        mods['N'] = N
    except Exception:
        pass
    return mods


def sources(root):
    """path -> text of the tracked game sources and headers."""
    out = {}
    names = subprocess.run(['git', 'ls-files', '--', 'src/game', 'include/game'], cwd=root,
                           capture_output=True, text=True).stdout.split('\n')
    for f in names:
        if f.endswith(SRC_EXT):
            try:
                out[f] = open(os.path.join(root, f), encoding='utf-8', errors='replace').read()
            except OSError:
                pass
    return out


def class_numbers(mods, src, root):
    """One row per vtable of the original program (RTTI), and what the sources
    have for it today:
      real   the compiler emits the table from a class definition
      named  ... and that class has the name the RTTI record gives
      hand   the table is an initialised array (a data-only unit, or an array in
             a normal unit), so the class is not a class yet
    """
    R = mods['R']
    vts, records = R.collect()
    try:
        ren = json.load(open(os.path.join(root, 'tools', 'extab_user_renames.json'), encoding='utf-8'))
    except (OSError, ValueError):
        ren = {}
    keys_for = collections.defaultdict(set)          # symbol -> mangled __vt__ names used for it
    for m in ren.values():
        if not isinstance(m, dict):
            continue
        for k, v in m.items():
            if k.startswith('__vt__') and isinstance(v, str):
                keys_for[v.split(':')[-1]].add(k)
    syms = sorted({v['symbol'].split('+')[0] for v in vts
                   if v['data_unit'] and not v['data_unit'].startswith('game/autodata/')})
    arrays = set()
    if syms:
        rx = re.compile(r'\b(' + '|'.join(map(re.escape, syms)) + r'|__vt__\w+)\s*(?:\[[^\]\n]*\])?\s*(?:ATTRIBUTE_ALIGN\(\d+\)\s*)?=\s*\{')
        for f, t in src.items():
            if f.startswith('src/game/autodata/'):
                continue
            for m in rx.finditer(t):
                arrays.add(m.group(1))
    rows = []
    for v in vts:
        sym = v['symbol'].split('+')[0]
        unit = v['data_unit'] or ''
        keys = keys_for.get(sym, set())
        if not unit or unit.startswith('game/autodata/') or sym in arrays or (keys & arrays):
            state = 'hand'
        else:
            short = v['class'].split('<')[0].split('::')[-1]
            tag = '%d%s' % (len(short), short)
            ok = any(k.endswith(tag) for k in keys) if '<' not in v['class'] else any(short in k for k in keys)
            state = 'named' if ok or sym.startswith('__vt__') or short in sym else 'real'
        bases = [b[0] for b in v['bases']]
        rows.append({'class': v['class'], 'bases': bases, 'family': bases[0] if bases else v['class'],
                     'symbol': v['symbol'], 'unit': unit, 'slots': len(v['slots']), 'state': state})
    c = collections.Counter(r['state'] for r in rows)
    return {'tables': len(rows), 'real': c['real'] + c['named'], 'named': c['named'], 'hand': c['hand'],
            'class_names': len({r['class'] for r in rows}), 'rows': rows}


NAMESPACE = re.compile(r'^[ \t]*namespace[ \t]+(\w+)[ \t\n]*\{', re.M)


def _namespaces(t):
    """(start, end, name) of the named namespace blocks of a file."""
    out = []
    for m in NAMESPACE.finditer(t):
        depth, i = 1, m.end()
        for x in re.finditer(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|[{}]', t[i:], re.S):
            if x[0] == '{':
                depth += 1
            elif x[0] == '}':
                depth -= 1
                if depth == 0:
                    out.append((m.start(), i + x.start(), m.group(1)))
                    break
    return out


def type_numbers(src):
    where = collections.defaultdict(set)
    ndefs = 0
    for f, t in src.items():
        if f.startswith(('include/game/types/', 'src/game/autodata/')):
            continue
        spaces = _namespaces(t) if 'namespace' in t else []
        for m in TYPEDEF.finditer(t):
            # a type of a namespace is another type than one of that name
            # outside it (nsEffectSpeed::clAction, nsEffectSteering::clAction)
            ns = '::'.join(n for s, e, n in spaces if s < m.start() < e)
            where[(ns + '::' if ns else '') + m.group(2)].add(f); ndefs += 1
    shared = sum(1 for f in src if f.startswith('include/game/types/') and f.endswith('.h'))
    dup = {n: len(fs) for n, fs in where.items() if len(fs) > 1}
    unk = sum(len(UNK_MEMBER.findall(t)) for t in src.values())
    return {'definitions': ndefs, 'names': len(where), 'dup_names': len(dup),
            'extra_copies': sum(v - 1 for v in dup.values()), 'shared_headers': shared, 'unk_members': unk,
            'top_dups': sorted(dup.items(), key=lambda kv: (-kv[1], kv[0]))[:60]}


def offset_numbers(src):
    per = {}
    macro = direct = 0
    for f, t in src.items():
        m = sum(max(0, len(re.findall(r'\b' + re.escape(x.group(1)) + r'\s*\(', t)) - 1) for x in OFFSET_MACRO.finditer(t))
        c = len(OFFSET_CAST.findall(t))
        if m or c:
            per[f] = m + c
        macro += m; direct += c
    return {'accesses': macro + direct, 'through_macros': macro, 'written_out': direct, 'files': len(per),
            'top_files': sorted(per.items(), key=lambda kv: (-kv[1], kv[0]))[:40]}


def unit_numbers(src):
    units = [f for f in src if f.startswith('src/game/') and f.endswith(('.c', '.cpp', '.cp'))]
    data_only = [f for f in units if f.startswith('src/game/autodata/')]
    code = [f for f in units if not f.startswith('src/game/autodata/')]
    addr = [f for f in code if ADDR_NAME.search(os.path.basename(f)) or re.match(r'(anon|auto|fn|unit)_', os.path.basename(f))]
    return {'units': len(code), 'addr_named': len(addr), 'data_only': len(data_only)}


def _entries(v):
    if isinstance(v, dict):
        return max([_entries(x) for x in v.values()] or [0])
    return len(v) if isinstance(v, list) else 0


def fakematch_numbers(root):
    """Marked fakematches: one per comment that says `fakematch`, in all of
    src/ and include/ (libraries too), plus the units whose functions or data
    a reorder tool moves after the compiler ran."""
    names = subprocess.run(['git', 'ls-files', '--', 'src', 'include'], cwd=root,
                           capture_output=True, text=True).stdout.split('\n')
    per = {}
    kinds = collections.Counter()
    for f in names:
        if not f.endswith(SRC_EXT):
            continue
        try:
            t = open(os.path.join(root, f), encoding='utf-8', errors='replace').read()
        except OSError:
            continue
        if not FAKEMATCH.search(t):
            continue
        n = 0
        for m in COMMENT.finditer(t):
            c = m.group(0)
            if not FAKEMATCH.search(c) or (NOT_FAKEMATCH.search(c) and len(FAKEMATCH.findall(c)) == 1):
                continue
            n += 1
            for label, rx in FAKEMATCH_KINDS:
                if re.search(rx, c, re.I):
                    kinds[label] += 1
                    break
            else:
                kinds['Source shape (casts, temporaries, statement order)'] += 1
        if n:
            per[f] = n
    order = {}
    for key, rel in ORDER_TABLES.items():
        try:
            d = json.load(open(os.path.join(root, rel), encoding='utf-8'))
        except (OSError, ValueError):
            d = {}
        d = {k: v for k, v in d.items() if not k.startswith(('#', '_'))} if isinstance(d, dict) else {}
        order[key] = {'units': len(d), 'entries': sum(_entries(v) for v in d.values()), 'unit_names': sorted(d)}
    return {'marks': sum(per.values()), 'files': len(per), 'kinds': kinds.most_common(), 'order': order,
            'top_files': sorted(per.items(), key=lambda kv: (-kv[1], kv[0]))[:60]}


def pragma_numbers(src):
    per = {}
    names = collections.Counter()
    for f, t in src.items():
        ms = CODEGEN_PRAGMA.findall(t)
        if ms:
            per[f] = len(ms)
            names.update(ms)
    return {'codegen_pragmas': sum(per.values()), 'files': len(per), 'by_name': names.most_common(),
            'top_files': sorted(per.items(), key=lambda kv: (-kv[1], kv[0]))[:40]}


def asm_block_numbers(root):
    """`asm { }` blocks inside C functions, apart from whole asm functions:
    in units whose asm is the original's too (tools/original_asm.json), and elsewhere."""
    from pathlib import Path
    import scan_asm_fns
    orig = scan_asm_fns.load_original(Path(root))
    names = subprocess.run(['git', 'ls-files', '--', 'src'], cwd=root, capture_output=True, text=True).stdout.split('\n')
    work = {}
    original = 0
    for f in names:
        if not f.endswith(SRC_EXT):
            continue
        try:
            t = open(os.path.join(root, f), encoding='utf-8', errors='replace').read()
        except OSError:
            continue
        if 'asm' not in t:
            continue
        n = len(re.findall(r'\basm\s*\{', scan_asm_fns._strip_comments(t)))
        if not n:
            continue
        if scan_asm_fns.is_original('', f[len('src/'):], orig):
            original += n
        else:
            work[f] = n
    return {'work': sum(work.values()), 'original': original, 'work_files': sorted(work.items())}


def nonmatching_numbers(root):
    """Units configure.py still links from the original object."""
    from pathlib import Path
    import scan_asm_fns
    nm = sorted(scan_asm_fns.scan_repo(Path(root))['nonmatching_units'])
    return {'units': len(nm), 'names': nm}


def unnamed_in_source(P, syms, root):
    """Unnamed data symbols that a tracked source still writes by that name.

    An unnamed one no source names is a literal or a pool entry the compiler
    makes (`@N` in the original too): it needs no name. The ones a source
    declares or uses as lbl_... are the names still to give."""
    files = subprocess.run(['git', 'ls-files', '--', 'src', 'include'], cwd=root,
                           capture_output=True, text=True).stdout.split('\n')
    words = set()
    for f in files:
        if f.endswith(SRC_EXT + ('.s',)):
            try:
                code = open(os.path.join(root, f), encoding='utf-8', errors='replace').read()
                if not f.endswith('.s'):
                    # a name a comment mentions is not a use (12-30)
                    code = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', code, flags=re.S)
                words.update(re.findall(r'[A-Za-z_@$][\w@$]*', code))
            except OSError:
                pass
    secs = P.DATA_SECS + ('.bss', '.sbss', '.sbss2')
    unnamed = [(n, sec) for n, sec, a, z, k in syms if k == 'object' and sec in secs
               and not n.startswith(('gap_', 'pad_')) and P.UNNAMED.search(n)]
    # Switch jump tables and the .sbss2 copies of aggregate initialisers are
    # compiler-made even where a source still spells them (12-24).
    # `@N` is the compiler's own name; the same word in a source is an asm
    # label (OSCache.c, runtime.c), not a use (12-30).
    made_anyway = lambda n, sec: n.startswith(('jumptable_', '@')) or sec == '.sbss2'
    left = [n for n, sec in unnamed if n in words and not made_anyway(n, sec)]
    # The rest are what the compiler made without a name in the original too
    # (counted apart since 2026-12-24): string literals, floating-point pool
    # constants, and other literal or pool entries. extab / extabindex are not
    # in these counts at all.
    tags = {}
    try:
        for line in open(os.path.join(root, 'config', 'GNLJ82', 'symbols.txt'), encoding='utf-8'):
            m = re.match(r'(\S+) = [^;]*;.*\bdata:(\w+)', line)
            if m:
                tags[m.group(1)] = m.group(2)
    except OSError:
        pass
    made = collections.Counter()
    for n, sec in unnamed:
        if n in words and not made_anyway(n, sec):
            continue
        t = tags.get(n)
        if t == 'string':
            made['strings'] += 1
        elif t in ('float', 'double') or sec == '.sdata2':
            made['consts'] += 1
        else:
            made['other'] += 1
    return {'unnamed_in_source': len(left), 'compiler_made': dict(made)}


def collect(root=ROOT, dol=None):
    mods = _modules(root, dol)
    P = mods['P']
    src = sources(root)
    out = {}

    def part(name, fn):
        try:
            out[name] = fn()
        except BaseException as e:      # an old tree may lack a file; the rest still counts
            out[name] = {'error': repr(e)}
    syms = []
    try:
        syms = P.symbols()
    except BaseException:
        pass
    part('classes', lambda: class_numbers(mods, src, root))
    part('types', lambda: type_numbers(src))
    part('data', lambda: P.data_numbers(syms, P.splits_ranges()))
    part('symbols', lambda: P.symbol_numbers(syms))
    part('symbols_left', lambda: unnamed_in_source(P, syms, root))
    part('offsets', lambda: offset_numbers(src))
    part('units', lambda: unit_numbers(src))
    part('asm', P.asm_numbers)
    part('asm_blocks', lambda: asm_block_numbers(root))
    part('fakematch', lambda: fakematch_numbers(root))
    part('pragmas', lambda: pragma_numbers(src))
    part('nonmatching', lambda: nonmatching_numbers(root))
    def _names():
        import name_census
        return name_census.numbers(root)
    part('names', _names)
    return out


def summary(d):
    """The flat numbers a history row holds. A part that failed leaves its keys out."""
    s = {}

    def ok(k):
        return k in d and 'error' not in d[k]
    if ok('classes'):
        c = d['classes']
        s.update(vt_total=c['tables'], vt_real=c['real'], vt_named=c['named'])
    if ok('types'):
        t = d['types']
        s.update(type_names=t['names'], type_dup_names=t['dup_names'], type_extra_copies=t['extra_copies'],
                 unk_members=t['unk_members'])
    if ok('data') and d['data'].get('total'):
        t = d['data']['total']
        tot = sum(t.values())
        if tot:
            s.update(data_total=tot, data_in_tu=t['in_tu'], data_typed=t['typed'], data_unk=t['unk'], data_no_c=t['no_c'])
    if ok('symbols'):
        y = d['symbols']
        if y['functions']['total']:
            s.update(fn_total=y['functions']['total'], fn_named=y['functions']['named'],
                     dsym_total=y['data']['total'], dsym_named=y['data']['named'])
    if ok('symbols_left'):
        s.update(dsym_unnamed_in_src=d['symbols_left']['unnamed_in_source'])
        made = d['symbols_left'].get('compiler_made') or {}
        s.update(dsym_made_strings=made.get('strings', 0), dsym_made_consts=made.get('consts', 0),
                 dsym_made_other=made.get('other', 0))
    if ok('offsets'):
        s.update(offset_accesses=d['offsets']['accesses'])
    if ok('units'):
        u = d['units']
        s.update(units=u['units'], units_addr_named=u['addr_named'], units_data_only=u['data_only'])
    if ok('asm'):
        s.update(asm_fns=d['asm']['asm_functions'], asm_with_c=d['asm']['with_c_body'])
        if 'original_functions' in d['asm']:
            s.update(asm_thunks=d['asm']['thunks'], asm_original=d['asm']['original_functions'])
    if ok('asm_blocks'):
        s.update(asm_blocks=d['asm_blocks']['work'], asm_blocks_original=d['asm_blocks']['original'])
    if ok('fakematch'):
        f = d['fakematch']
        o = f['order']
        s.update(fm_marks=f['marks'], fm_files=f['files'],
                 fm_reorder_units=o['text']['units'] + o['data']['units'],
                 fm_reorder_text_fns=o['text']['entries'], fm_reorder_data_syms=o['data']['entries'],
                 extab_order_units=o['extab']['units'])
    if ok('pragmas'):
        s.update(codegen_pragmas=d['pragmas']['codegen_pragmas'])
    if ok('names'):
        n = d['names']
        s.update(offset_members=n['offset_member']['count'],
                 offset_members_check=n['offset_member']['reasons'].get('check', 0),
                 placeholder_args=n['param_def']['count'] + n['param_decl']['count'],
                 placeholder_args_check=n['param_def']['reasons'].get('check', 0) + n['param_decl']['reasons'].get('check', 0))
    if ok('nonmatching'):
        s.update(nm_units=d['nonmatching']['units'])
    return s


def pct(a, b):
    return '%.1f%%' % (100.0 * a / b) if b else '-'


def table(s):
    g = s.get
    rows = [
        ('Vtables the compiler emits from a class', '%s / %s' % (g('vt_real'), g('vt_total')), pct(g('vt_real', 0), g('vt_total', 0))),
        ('  of those, the class has its original name', '%s' % g('vt_named'), pct(g('vt_named', 0), g('vt_total', 0))),
        ('Type names with one definition', '%s / %s' % (g('type_names', 0) - g('type_dup_names', 0), g('type_names')),
         pct(g('type_names', 0) - g('type_dup_names', 0), g('type_names', 0))),
        ('Members still called unk_/field_', '%s' % g('unk_members'), ''),
        ('Initialised data defined by the unit that uses it', '%s / %s bytes' % (g('data_in_tu'), g('data_total')), pct(g('data_in_tu', 0), g('data_total', 0))),
        ('Functions with a name', '%s / %s' % (g('fn_named'), g('fn_total')), pct(g('fn_named', 0), g('fn_total', 0))),
        ('Data symbols with a name (of those that need one)', '%s / %s' % (g('dsym_named'), g('dsym_named', 0) + g('dsym_unnamed_in_src', 0)),
         pct(g('dsym_named', 0), g('dsym_named', 0) + g('dsym_unnamed_in_src', 0))),
        ('  unnamed ones a source still uses by name', '%s' % g('dsym_unnamed_in_src'), ''),
        ('  left out: unnamed in the original too (strings / constants / other)', '%s / %s / %s'
         % (g('dsym_made_strings'), g('dsym_made_consts'), g('dsym_made_other')), ''),
        ('Accesses by byte offset', '%s' % g('offset_accesses'), ''),
        ('Source units still named by address', '%s / %s' % (g('units_addr_named'), g('units')), pct(g('units_addr_named', 0), g('units', 0))),
        ('Data-only units', '%s' % g('units_data_only'), ''),
        ('Inline-asm functions still to become C', '%s (%s with C), +%s thunks' % (g('asm_fns'), g('asm_with_c'), g('asm_thunks')), ''),
        ('  asm { } blocks still to become C', '%s' % g('asm_blocks'), ''),
        ('Asm that is asm in the original too (SDK, libraries)', '%s fns, %s blocks' % (g('asm_original'), g('asm_blocks_original')), 'done'),
        ('Marked fakematches (comments)', '%s in %s files' % (g('fm_marks'), g('fm_files')), ''),
        ('Units reordered after compiling (text / data)', '%s (%s fns, %s data)' % (g('fm_reorder_units'), g('fm_reorder_text_fns'), g('fm_reorder_data_syms')), ''),
        ('Units with a declared extab order', '%s' % g('extab_order_units'), ''),
        ('Code-generation pragmas (opt_*, scheduling, ...)', '%s' % g('codegen_pragmas'), ''),
        ('Units still NonMatching', '%s' % g('nm_units'), ''),
    ]
    w = max(len(r[0]) for r in rows)
    return '\n'.join('%-*s  %22s  %s' % (w, *r) for r in rows)


# ---------------------------------------------------------------- history

def load_history(path):
    rows = []
    if os.path.isfile(path):
        for line in open(path, encoding='utf-8'):
            line = line.strip()
            if line:
                try:
                    rows.append(json.loads(line))
                except ValueError:
                    pass
    return rows


def write_history(path, rows):
    seen = {}
    for r in rows:
        seen[r['sha']] = r
    rows = sorted(seen.values(), key=lambda r: (_utc(r['ts']), r['sha']))
    os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
    with open(path, 'w', encoding='utf-8') as f:
        for r in rows:
            f.write(json.dumps(r, sort_keys=True, separators=(',', ':')) + '\n')


def _utc(ts):
    from datetime import datetime, timezone
    return datetime.fromisoformat(ts.replace('Z', '+00:00')).astimezone(timezone.utc)


def find_dol(root=ROOT):
    for p in ('orig/GNLJ82/sys/main.dol', 'build/GNLJ82/main.dol'):
        if os.path.exists(os.path.join(root, p)):
            return os.path.join(root, p)
    return None


def cmd_append(a):
    rows = load_history(a.history)
    if any(r['sha'] == a.sha for r in rows):
        print('restoration history: %s already there' % a.sha[:9]); return 0
    row = {'sha': a.sha, 'ts': a.ts, 'v': SCHEMA}
    row.update(summary(collect()))
    rows.append(row)
    write_history(a.history, rows)
    print('restoration history: appended %s (%d rows)' % (a.sha[:9], len(rows)))
    return 0


def cmd_backfill(a):
    rows = load_history(a.history)
    # a day is done when one of its rows was measured with today's set of numbers
    have_days = {_utc(r['ts']).date() for r in rows if r.get('v', 1) >= SCHEMA}
    log = subprocess.run(['git', 'log', '--first-parent', '--format=%H %cI', a.ref], cwd=ROOT,
                         capture_output=True, text=True, check=True).stdout.split('\n')
    last_of_day = {}
    for line in log:                       # newest first: the first commit seen for a day is its last
        if not line.strip():
            continue
        sha, ts = line.split(' ', 1)
        last_of_day.setdefault(_utc(ts).date(), (sha, ts))
    todo = [v for d, v in sorted(last_of_day.items(), reverse=True) if d not in have_days]
    if a.limit:
        todo = todo[:a.limit]
    if not todo:
        print('restoration history: no day missing'); return 0
    dol = find_dol()
    tmp = tempfile.mkdtemp(prefix='restoration_wt_')
    wt = os.path.join(tmp, 'wt')
    me = os.path.abspath(__file__)
    done = 0
    try:
        subprocess.run(['git', 'worktree', 'add', '--detach', '--force', wt, todo[0][0]], cwd=ROOT, check=True, capture_output=True)
        for sha, ts in todo:
            subprocess.run(['git', 'checkout', '--detach', '--force', '-q', sha], cwd=wt, check=True, capture_output=True)
            # a fresh interpreter per commit: the helper modules keep per-tree state
            r = subprocess.run([sys.executable, me, '--summary', '--root', wt] + (['--dol', dol] if dol else []),
                               capture_output=True, text=True)
            if r.returncode:
                print('restoration history: %s failed: %s' % (sha[:9], r.stderr.strip()[-300:]), file=sys.stderr)
                continue
            row = {'sha': sha, 'ts': ts, 'backfilled': True, 'v': SCHEMA}
            row.update(json.loads(r.stdout))
            rows.append(row); done += 1
    finally:
        subprocess.run(['git', 'worktree', 'remove', '--force', wt], cwd=ROOT, capture_output=True)
        subprocess.run(['git', 'worktree', 'prune'], cwd=ROOT, capture_output=True)
        shutil.rmtree(tmp, ignore_errors=True)
    write_history(a.history, rows)
    print('restoration history: backfilled %d of %d missing days' % (done, len(todo)))
    return 0


# ---------------------------------------------------------------- what is left, by kind

ADDR_IDENT = re.compile(r'\b(?:fn|lbl|FUN|DAT|func|sub)_8[0-9A-Fa-f]{7}\w*')
LEFT_PRAGMA = re.compile(r'^[ \t]*#[ \t]*pragma[ \t]+(opt_\w+|scheduling|peephole|optimization_level|optimize_for_size|'
                         r'ppc_unroll_\w+|dont_inline|always_inline|inline_depth|auto_inline|inline_max_size|'
                         r'defer_codegen|use_lmw_stmw)\b(?![ \t]+reset)(?![ \t]*\([ \t]*reset)', re.M)
# A file-scope declaration in a .c/.cpp: column 0, ends in `);` (prototype) or starts with `extern`.
FILE_SCOPE_DECL = re.compile(r'^(?!static\b|typedef\b|#|//|/\*| |\t|return\b|\}|DECL\b)'
                             r'((?:extern\s+(?!"C"\s*\{)[^;{}()]*;)|(?:[A-Za-z_][\w \t\*&:<>,]*?\b(~?\w+)\s*\([^;{}]*\)\s*;))'
                             r'[ \t]*(?://.*)?$', re.M)
LEFT_KINDS = [
    ('addr_fn', 'fn_ address names of functions (in code)'),
    ('addr_data', 'lbl_ address names of data that needs a name (in code)'),
    ('addr_made', 'lbl_ names of compiler-made data (strings, float pool, jump tables; no name in the original)'),
    ('unk_members', 'unk / field_ members'),
    ('gen_names', 'decompiler-made argument and local names (param_1, var_r31, ...)'),
    ('offsets', 'reads and writes by byte offset'),
    ('hand_protos', 'hand-written function prototypes in a source file'),
    ('hand_data', 'hand-written extern data declarations in a source file'),
    ('dup_types', 'type defined again in another file'),
    ('pragmas', 'code-generation and inlining pragmas'),
    ('order', 'order tables (text / data / extab entries)'),
    ('marks', 'fakematch marks (comments)'),
]
AREAS = [('game_lo', 'src/game below 0x80140000'), ('game_mid', 'src/game 0x80140000-0x801D0000'),
         ('game_hi', 'src/game 0x801D0000 and up'), ('game_shared', 'include/game and game files without .text'),
         ('libs', 'outside src/game (sysdolphin, triforce, SDK, ...)')]


def _unit_text_starts(root):
    starts = {}
    unit = None
    try:
        lines = open(os.path.join(root, 'config', 'GNLJ82', 'splits.txt'), encoding='utf-8').read().split('\n')
    except OSError:
        return starts
    for line in lines:
        if line and not line[0].isspace() and line.endswith(':'):
            unit = line[:-1]
            continue
        m = re.match(r'^\s+\.text\s+start:0x([0-9A-Fa-f]+)', line)
        if m and unit and unit not in starts:
            starts[unit] = int(m.group(1), 16)
    return starts


def _area(f, starts, stems):
    if not f.startswith(('src/game/', 'include/game/')):
        return 'libs'
    rel = f[len('src/'):] if f.startswith('src/') else None
    addr = starts.get(rel) if rel else None
    if addr is None:
        # a header or .inc belongs to the unit of the same name when there is one
        addr = stems.get(os.path.splitext(os.path.basename(f))[0])
    if addr is None:
        return 'game_shared'
    if addr < 0x80140000:
        return 'game_lo'
    if addr < 0x801D0000:
        return 'game_mid'
    return 'game_hi'


def _has_reason(lines, i, before=3, block=False):
    """A comment on the line itself or in the few lines above it; with
    block, above the run of declarations the line belongs to."""
    if block:
        own = lines[i] if i < len(lines) else ''
        if '//' in own or '/*' in own:
            return True     # a comment on the declaration's own line
        while i > 0 and (lines[i - 1].rstrip().endswith(';') and not lines[i - 1].startswith((' ', '\t'))
                         or lines[i - 1].strip() == 'extern "C" {'):
            i -= 1      # the run goes on through an extern "C" { line
    for j in range(max(0, i - before), min(len(lines), i + 1)):
        t = lines[j]
        if '//' in t or '/*' in t or t.lstrip().startswith('*'):
            return True
    return False


def left_numbers(root=ROOT):
    """Everything still short of the original source form, over all tracked
    sources (libraries too), by kind: count, files with the most, how many
    hits have a comment that gives the reason (on the line or just above),
    and the split by address range (the lanes' ranges)."""
    names = subprocess.run(['git', 'ls-files', '--', 'src', 'include'], cwd=root,
                           capture_output=True, text=True).stdout.split('\n')
    src = {}
    for f in names:
        if f.endswith(SRC_EXT) and '/autodata/' not in f and not f.startswith('include/MSL'):
            try:
                src[f] = open(os.path.join(root, f), encoding='utf-8', errors='replace').read()
            except OSError:
                pass
    starts = _unit_text_starts(root)
    stems = {}
    for u, a in starts.items():
        stems.setdefault(os.path.splitext(os.path.basename(u))[0], a)
    hits = {k: collections.defaultdict(lambda: [0, 0]) for k, _ in LEFT_KINDS}   # kind -> file -> [n, with reason]

    def add(kind, f, n=1, why=0):
        h = hits[kind][f]
        h[0] += n; h[1] += why

    tags = {}
    try:
        for line in open(os.path.join(root, 'config', 'GNLJ82', 'symbols.txt'), encoding='utf-8'):
            m = re.match(r'(\S+) = (\.?\w+):[^;]*;(.*)', line)
            if m:
                tags[m.group(1)] = (m.group(2), m.group(3))
    except OSError:
        pass

    def made(name):
        sec, attrs = tags.get(name, ('', ''))
        return (name.startswith('jumptable_') or sec in ('.sdata2', '.sbss2', 'extab', 'extabindex')
                or re.search(r'data:(string|float|double|wstring)', attrs) is not None)
    blank = lambda m: re.sub(r'[^\n]', ' ', m.group(0))
    typedefs = collections.defaultdict(list)
    for f, t in src.items():
        code = COMMENT.sub(blank, t)
        lines = t.split('\n')
        starts_at = [0]
        for ln in lines:
            starts_at.append(starts_at[-1] + len(ln) + 1)
        import bisect
        lineof = lambda pos: bisect.bisect_right(starts_at, pos) - 1
        for m in ADDR_IDENT.finditer(code):
            w = m.group(0)
            if w.startswith(('fn_', 'FUN_', 'func_', 'sub_')):
                add('addr_fn', f, 1, _has_reason(lines, lineof(m.start()), 1))
            elif made(re.match(r'\w+?_8[0-9A-Fa-f]{7}', w).group(0)):
                add('addr_made', f, 1, 1)
            else:
                add('addr_data', f, 1, _has_reason(lines, lineof(m.start()), 1))
        for m in UNK_MEMBER.finditer(t):
            add('unk_members', f, 1, _has_reason(lines, lineof(m.start()), 1))
        for m in GEN_NAME.finditer(code):
            add('gen_names', f, 1, _has_reason(lines, lineof(m.start()), 1))
        for m in OFFSET_CAST.finditer(t):
            add('offsets', f, 1, _has_reason(lines, lineof(m.start()), 2))
        for m in OFFSET_MACRO.finditer(t):
            uses = len(re.findall(r'\b' + re.escape(m.group(1)) + r'\s*\(', t)) - 1
            if uses > 0:
                add('offsets', f, uses, uses if _has_reason(lines, lineof(m.start()), 2) else 0)
        for m in LEFT_PRAGMA.finditer(t):
            add('pragmas', f, 1, _has_reason(lines, lineof(m.start()), 3))
        if f.endswith(('.c', '.cpp', '.cp')):
            for m in FILE_SCOPE_DECL.finditer(code):
                fn = m.group(2)
                if fn and re.search(r'\b' + re.escape(fn) + r'\s*\([^;{}]*\)\s*(?:const\s*)?\{', t):
                    continue        # a forward declaration of this file's own function
                if not fn:
                    if '=' in m.group(1):
                        continue    # a definition
                    v = re.search(r'(\w+)\s*(?:\[[^\]]*\]\s*)*;', m.group(1))
                    if v and (re.search(r'^[^;\n]*\b' + re.escape(v.group(1)) + r'\s*(?:\[[^\]]*\]\s*)*=', t, re.M)
                              or re.search(r'^(?!extern\b)[A-Za-z_][\w \t\*]*\b' + re.escape(v.group(1))
                                           + r'\s*(?:\[[^\]]*\]\s*)*;', t, re.M)):
                        continue    # data this file defines further down (with or without an initialiser)
                add('hand_protos' if fn else 'hand_data', f, 1, _has_reason(lines, lineof(m.start()), 2, block=True))
        if not f.startswith(('include/game/types/',)):
            for m in TYPEDEF.finditer(t):
                typedefs[m.group(2)].append((f, _has_reason(lines, lineof(m.start()), 3)))
        n = 0
        for m in COMMENT.finditer(t):
            c = m.group(0)
            if FAKEMATCH.search(c) and not (NOT_FAKEMATCH.search(c) and len(FAKEMATCH.findall(c)) == 1):
                n += 1
        if n:
            add('marks', f, n, n)
    for name, defs in typedefs.items():
        files = sorted(set(d[0] for d in defs))
        if len(files) < 2:
            continue
        for f in files[1:] if files[0].startswith('include/') else files:
            if f.startswith('include/') and f == files[0]:
                continue
            add('dup_types', f, 1, int(any(w for g, w in defs if g == f)))
    try:
        open_work = open(os.path.join(root, 'docs', 'open_work.md'), encoding='utf-8').read()
    except OSError:
        open_work = ''
    for key, rel in ORDER_TABLES.items():
        try:
            d = json.load(open(os.path.join(root, rel), encoding='utf-8'))
        except (OSError, ValueError):
            continue
        for k, v in d.items():
            if k.startswith(('#', '_')):
                continue
            # the reason for an order table entry is written in docs/open_work.md
            why = os.path.basename(k) in open_work
            add('order', k, _entries(v) or 1, (_entries(v) or 1) if why else 0)
    out = {}
    for kind, label in LEFT_KINDS:
        per = hits[kind]
        areas = collections.Counter()
        areas_nowhy = collections.Counter()
        for f, (n, w) in per.items():
            a = _area(f, starts, stems)
            areas[a] += n; areas_nowhy[a] += n - w
        out[kind] = {'label': label, 'count': sum(v[0] for v in per.values()),
                     'with_reason': sum(v[1] for v in per.values()), 'files': len(per),
                     'areas': dict(areas), 'areas_without_reason': dict(areas_nowhy),
                     'top_files': sorted(((f, v[0], v[1]) for f, v in per.items()), key=lambda x: (-x[1], x[0]))[:15],
                     'all_files': {f: [v[0], v[1], _area(f, starts, stems)] for f, v in per.items()}}
    return out


def left_table(d, top=5):
    rows = ['| Kind | Count | With a reason | Without | Files | Below 0x80140000 | 0x80140000-0x801D0000 | 0x801D0000 and up | Shared game headers | Outside src/game | Most in |',
            '| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | --- |']
    for kind, label in LEFT_KINDS:
        k = d[kind]
        ar = k['areas']
        rows.append('| %s | %d | %d | %d | %d | %s | %s | %s | %s | %s | %s |' % (
            label, k['count'], k['with_reason'], k['count'] - k['with_reason'], k['files'],
            *[str(ar.get(a, 0)) for a, _ in AREAS],
            ', '.join('%s %d' % (os.path.basename(f), n) for f, n, w in k['top_files'][:top])))
    return '\n'.join(rows)


def cmd_left(a):
    d = left_numbers(os.path.abspath(a.root))
    if a.json:
        print(json.dumps(d, indent=1))
    elif a.area:
        for kind, label in LEFT_KINDS:
            fs = sorted(((f, v) for f, v in d[kind]['all_files'].items() if v[2] == a.area),
                        key=lambda x: (-(x[1][0] - x[1][1]), x[0]))
            if not fs:
                continue
            print('## %s (%d)' % (label, sum(v[0] for f, v in fs)))
            for f, (n, w, _) in fs:
                print('  %-60s %4d  (%d without a reason)' % (f, n, n - w))
    else:
        print(left_table(d))
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--json', action='store_true'); ap.add_argument('--summary', action='store_true')
    ap.add_argument('--root', default=ROOT, help='tree to measure (default: this checkout)')
    ap.add_argument('--dol', default=None, help='main.dol to read the RTTI from (default: orig/ of the tree)')
    sub = ap.add_subparsers(dest='cmd')
    p = sub.add_parser('append'); p.add_argument('--history', required=True)
    p.add_argument('--sha', required=True); p.add_argument('--ts', required=True)
    p = sub.add_parser('backfill'); p.add_argument('--history', required=True)
    p.add_argument('--ref', default='HEAD'); p.add_argument('--limit', type=int, default=0)
    p = sub.add_parser('left', help='what is left, by kind, file and address range')
    p.add_argument('--area', choices=[x for x, _ in AREAS], help='list the files of one range')
    a = ap.parse_args()
    if a.cmd == 'left':
        return cmd_left(a)
    if a.cmd == 'append':
        return cmd_append(a)
    if a.cmd == 'backfill':
        return cmd_backfill(a)
    d = collect(os.path.abspath(a.root), a.dol or find_dol(os.path.abspath(a.root)) or find_dol())
    if a.json:
        print(json.dumps(d, indent=1))
    elif a.summary:
        print(json.dumps(summary(d)))
    else:
        print(table(summary(d)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
