#!/usr/bin/env python3
"""Find `#pragma` lines in a unit's source that do not change its object.

Unit merges wrapped every fragment in its own `#pragma exceptions on` /
`use_lmw_stmw on` / `cplusplus on` ... `reset` pairs.  Most of them repeat
what the unit's compiler flags already say.  This tool removes pragma lines
of the chosen kinds, compiles the unit with its real command line to a
scratch object, and keeps a removal only when the object is byte-identical
(all sections, relocations and symbols, as printed by objdump).

    python3 -I tools/prune_pragmas.py [--write] [--jobs N] [--kinds a,b] SRC...

Removal is greedy per kind: all lines at once, then halves, down to single
lines (at most --budget compiles per file).  Without --write it only
reports.  `force_active` is never touched (it acts at link time), and
headers are not handled (a pragma there reaches every includer).

`--ignore-extab` compares only the size of the exception tables, not their
contents.  The
linker rebuilds or drops some of them, so a pragma can change the object and
not main.dol (found by lane 1, 2026-12-03).  This mode only proposes: the
result is right when the full link still gives main.dol OK, and when it does
not, put the files back one half at a time.

Always finish with the full build: main.dol OK.
"""
import argparse
import hashlib
import os
import re
import shlex
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pragma_scopes  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OBJDUMP = os.path.join(ROOT, 'build/binutils/powerpc-eabi-objdump')
DEFAULT_KINDS = ('exceptions,use_lmw_stmw,cplusplus,explicit_zero_data,auto_inline,'
                 'dont_inline,readonly_strings,opt_propagation,opt_common_subs,'
                 'opt_strength_reduction,opt_lifetimes,opt_dead_assignments,'
                 'opt_loop_invariants,scheduling,fp_contract,peephole,push,pop')


IGNORE_EXTAB = False


def without_extab(dump):
    """The objdump text without the exception tables, their relocations and
    symbols, without the sections the linker does not load (.comment,
    .mwcats), and with compiler-numbered names (@123) made equal."""
    out = []
    skip = False
    for line in dump.split(b'\n'):
        if line.startswith((b'Contents of section ', b'RELOCATION RECORDS FOR [')):
            skip = any(n in line for n in (b'extab', b'.comment', b'.mwcats'))
        elif line.startswith((b'SYMBOL TABLE', b'Sections:')):
            skip = False
        m = re.match(rb'^\s+\d+ (extab\w*)\s+([0-9a-f]{8})', line)
        if m:
            # the tables keep their size: a unit that loses its records
            # does not link to the same main.dol
            out.append(b'size ' + m.group(1) + b' ' + m.group(2))
            continue
        if skip or b'extab' in line:
            continue
        out.append(re.sub(rb'@\d+', b'@', line))
    # symbol and section tables: order and count change with the tables
    sym = rb'^[0-9a-f]{8} [lgw ]'
    body = [l for l in out if not re.match(sym + rb'|^\s+\d+ \.|^\s+CONTENTS|^\s+ALLOC', l)]
    # the symbols still count (a function that stops being emitted or changes
    # scope breaks the link), in any order and without the compiler's own
    # numbered ones
    symbols = sorted(l for l in out if re.match(sym, l) and b'@' not in l and b' df ' not in l)
    return b'\n'.join(body + symbols)


def compile_cmd(src):
    obj = 'build/GNLJ82/' + re.sub(r'\.(c|cpp)$', '.o', src)
    out = subprocess.run(['ninja', '-t', 'commands', obj], capture_output=True, text=True, cwd=ROOT).stdout
    for line in out.split('\n'):
        if 'mwcceppc.exe' in line and ('-c ' + src) in line:
            return line.split(' && ')[0]
    return None


def build(cmd, src, text, tmpdir):
    """Compile `text` as a sibling of src; return a hash of the object or None."""
    d, base = os.path.split(src)
    tmpsrc = os.path.join(d, '__prune_' + base)
    with open(os.path.join(ROOT, tmpsrc), 'w', encoding='utf-8', errors='surrogateescape', newline='') as f:
        f.write(text)
    try:
        c = cmd.replace('-c ' + src, '-c ' + tmpsrc)
        c = re.sub(r' -o \S+', ' -o ' + shlex.quote(tmpdir), c).replace(' -MMD', '')
        try:
            r = subprocess.run('exec timeout 120 ' + c, shell=True, capture_output=True, text=True, cwd=ROOT)
        except Exception:
            return None
        obj = os.path.join(tmpdir, '__prune_' + re.sub(r'\.(c|cpp)$', '.o', base))
        if r.returncode != 0 or not os.path.exists(obj):
            return None
        dump = subprocess.run([OBJDUMP, '-s', '-r', '-t', '-h', obj], capture_output=True).stdout
        os.remove(obj)
        dump = b'\n'.join(l for l in dump.split(b'\n') if b'file format' not in l)
        if IGNORE_EXTAB:
            dump = without_extab(dump)
        return hashlib.md5(dump).hexdigest()
    finally:
        os.remove(os.path.join(ROOT, tmpsrc))


def prune(src, kinds, budget):
    cmd = compile_cmd(src)
    if cmd is None:
        return src, None, 'no compile command'
    with open(os.path.join(ROOT, src), encoding='utf-8', errors='surrogateescape', newline='') as f:
        lines = f.read().split('\n')
    with tempfile.TemporaryDirectory() as tmpdir:
        base = build(cmd, src, '\n'.join(lines), tmpdir)
        if base is None:
            return src, None, 'does not compile'
        removed = set()
        used = [0]

        def ok(candidate):
            if used[0] >= budget:
                return False
            used[0] += 1
            gone = removed | set(candidate)
            return build(cmd, src, '\n'.join(l for i, l in enumerate(lines) if i not in gone), tmpdir) == base

        def attempt(idx):
            if not idx:
                return
            if ok(idx):
                removed.update(idx)
            elif len(idx) > 1:
                half = len(idx) // 2
                attempt(idx[:half])
                attempt(idx[half:])

        for kind in kinds:
            pat = re.compile(r'^\s*#\s*pragma\s+%s\b' % re.escape(kind))
            attempt([i for i, l in enumerate(lines) if pat.match(l) and i not in removed])
        new = '\n'.join(l for i, l in enumerate(lines) if i not in removed)
        if removed and build(cmd, src, new, tmpdir) != base:
            return src, None, 'final check failed'
        if removed:
            # Do not leave a per-function setting open because only its
            # closing line was removable (tools/pragma_scopes.py).
            closed, n = pragma_scopes.repair(new)
            if n > pragma_scopes.repair('\n'.join(lines))[1] and build(cmd, src, closed, tmpdir) == base:
                new = closed
    return src, (new if removed else None), '%d removed, %d compiles' % (len(removed), used[0])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--write', action='store_true')
    ap.add_argument('--jobs', type=int, default=4)
    ap.add_argument('--budget', type=int, default=40)
    ap.add_argument('--kinds', default=DEFAULT_KINDS)
    ap.add_argument('--ignore-extab', action='store_true',
                    help='compare everything but the exception tables; verify with a full link')
    ap.add_argument('src', nargs='+')
    a = ap.parse_args()
    global IGNORE_EXTAB
    IGNORE_EXTAB = a.ignore_extab
    kinds = a.kinds.split(',')
    with ThreadPoolExecutor(a.jobs) as ex:
        for src, new, msg in ex.map(lambda s: prune(s, kinds, a.budget), a.src):
            print(src, msg, flush=True)
            if new is not None and a.write:
                with open(os.path.join(ROOT, src), 'w', encoding='utf-8', errors='surrogateescape', newline='') as f:
                    f.write(new)


if __name__ == '__main__':
    main()
