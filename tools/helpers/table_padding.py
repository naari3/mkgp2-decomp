#!/usr/bin/env python3
"""Find tables whose last entries are only the padding behind them.

A `short` or `char` table that ends in zeros may be shorter than its
declaration: the assembler of the split pads the next object to 4 bytes, and
the padding was read as entries. For each such table of src/game this drops
1 to 3 trailing zeros, compiles, and reports the lengths that give the same
sections. The tree is not touched.

    python3 -I tools/helpers/table_padding.py [FILE PART]

`X[14] -> 13` with a table by character (13) or cup (9) is an answer; a
buffer or a table with a real zero entry is not. After changing one, correct
its size in config/GNLJ82/symbols.txt."""
import concurrent.futures as cf
import os, re, subprocess, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import form_variants as fv
import table_shapes as ts

OBJDUMP = 'build/binutils/powerpc-eabi-objdump'


def sections(o):
    """bytes and relocations of every section, without names the compiler numbers"""
    d = subprocess.run([OBJDUMP, '-s', '-r', '-j', '.text', '-j', '.data', '-j', '.rodata', '-j', '.sdata', '-j', '.sdata2',
                        '-j', '.ctors', '-j', '.bss', '-j', '.sbss', o], capture_output=True, text=True).stdout
    return re.sub(r'@[\w$]*\d+|\$\d+', '@', d.split('\n', 3)[-1])


def build(cmd, path, text, n):
    d = '%s/table_padding/%s' % (tempfile.gettempdir(), n)
    os.makedirs(d, exist_ok=True)
    f = d + '/' + os.path.basename(path)
    open(f, 'w', encoding='utf-8').write(text)
    o = f[:-4] + '.o'
    if os.path.exists(o):
        os.remove(o)
    inc = ' -i %s ' % os.path.dirname(path)
    r = subprocess.run(cmd + inc + '-c %s -o %s' % (f, o), shell=True, capture_output=True, text=True)
    return sections(o) if os.path.exists(o) else 'ERROR ' + (r.stdout + r.stderr)[-300:]


def same(path, variants):
    """{key: text} -> {key: True / False / compiler message}"""
    cmd = fv.cmdof(path)
    tag = path.replace('/', '_')
    base = build(cmd, path, open(path, encoding='utf-8').read(), tag)
    assert not base.startswith('ERROR'), base
    with cf.ThreadPoolExecutor(4) as ex:
        out = list(ex.map(lambda kv: build(cmd, path, kv[1][1], '%s_%d' % (tag, kv[0] % 4000)), enumerate(variants.items())))
    return {k: (o if o.startswith('ERROR') else o == base) for k, o in zip(variants, out)}


def main():
    part = sys.argv[1] if len(sys.argv) > 1 else ''
    files = ts.load()
    jobs = {}
    for f, line, ty, name, dims, at, private in ts.tables(files):
        if part not in f or not f.endswith('.cpp') or not re.search(r'\b(char|short)\b', ty) or '*' in ty:
            continue
        t = open(f, encoding='utf-8').read()
        m = re.compile(re.escape(name) + r'\s*\[([^\]]*)\]\s*=\s*\{([^{}]*)\}').search(t)
        if len(dims) != 1 or not m:
            continue
        body = m.group(2).rstrip().rstrip(',')
        for cut in (1, 2, 3):
            c = re.search(r'(?:,\s*0(?:x0+)?\s*){%d}$' % cut, body)
            if not c:
                break
            jobs.setdefault(f, {})['%s[%s] -%d' % (name, dims[0], cut)] = \
                t[:m.start(1)] + t[m.end(1):m.start(2)] + body[:c.start()] + '\n' + t[m.end(2):]
    for f, v in jobs.items():
        for k, r in same(f, v).items():
            if r is True or part:
                print(f, k, r)


if __name__ == '__main__':
    main()
