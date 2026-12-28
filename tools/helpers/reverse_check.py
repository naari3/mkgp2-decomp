#!/usr/bin/env python3
"""Try `-inline deferred` with the functions reversed on whole units.

    python3 tools/helpers/reverse_check.py UNIT... [--write]

UNIT is the path below src/ (game/car.cpp).  Each unit is compiled as it is
and reversed (tools/helpers/reverse_source.py) with `-inline deferred`; the
code, the symbols and every data section must be the same.  Names that lose
their C linkage and functions called ahead of their definition are found from
the compiler's answer and passed on.  --write replaces the source of every
unit that passes; its configure.py line still needs the flag.
"""
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import natdiff
import reverse_source

NOISE = ('.comment', '.debug', '.line', '.mwcats.text', 'extab', 'extabindex', '.text')


def dump(option, obj):
    return subprocess.run([str(natdiff.OBJDUMP), option, str(obj)], capture_output=True, text=True).stdout


def plain(lines):
    return [re.sub(r'(@|\$)\d+', '@N', x) for x in lines]


def shape(obj):
    """What must stay: code in order, symbols, data."""
    code = [(re.sub(r'\$\d+', '$N', k), plain(v)) for k, v in natdiff.functions(str(obj)).items()]
    symbols = sorted(re.sub(r'\$\d+', '$N', line) for line in dump('-t', obj).split('\n')
                     if re.search(r'\t', line) and '@' not in line and '*ABS*' not in line
                     and not re.search(r' d[f ]? ', line[8:18]) and not re.search(r'extab|\.debug|\.line', line))
    data = {}
    for part in dump('-s', obj).split('Contents of section ')[1:]:
        name, body = part.split(':\n', 1)
        if name not in NOISE:
            data[name] = data.get(name, '') + body
    return code, symbols, data


def build(command, source, folder, name):
    path = Path(folder) / name
    path.write_text(source, encoding='utf-8')
    done = subprocess.run(command.replace('@SRC@', str(path)).replace('@OUT@', str(folder)), shell=True,
                          capture_output=True, text=True, errors='replace', cwd=natdiff.ROOT)
    obj = path.with_suffix('.o')
    return (obj if obj.exists() else None), done.stdout + done.stderr


def check(unit):
    source = (natdiff.ROOT / 'src' / unit).read_text(encoding='utf-8')
    command = natdiff.compile_command(unit, '@SRC@', '@OUT@')
    command = command.replace(' -c ', ' -i src/%s -c ' % Path(unit).parent, 1)
    name = Path(unit).name
    folder = tempfile.mkdtemp()
    try:
        before, message = build(command, source, folder, name)
        if not before:
            return unit, 'ERR as it is: ' + message[-200:], None
        code, symbols, data = shape(before)
        # A static function's name is local to the file; its linkage is nobody's business.
        local = {k for k, _ in code if re.search(r'(?m)^static [^;(]*\b%s\(' % re.escape(k), source)}
        def level(k):
            return next((n for n in local if k.startswith(n + '__F')), k)
        before.unlink()
        linkage, protos = set(), set()
        try:
            _, functions = reverse_source.reverse(source)
        except (SystemExit, Exception) as problem:
            return unit, 'PARSE ' + repr(problem)[:100], None
        if len(functions) < 2:
            return unit, 'SINGLE', None
        free = {x.name for x in functions if '::' not in x.name}
        for _ in range(40):
            text, _ = reverse_source.reverse(source, linkage, protos)
            after, message = build(command.replace(' -c ', ' -inline deferred -c ', 1), text, folder, name)
            flat = re.sub(r'\s*\n#\s*', ' ', message)
            if not after:
                want = set(re.findall(r"undefined identifier '(\w+)'", flat)) & free - protos
                again = set(re.findall(r"function '(\w+)\([^']*' has no prototype", flat)) & free - protos
                if not want | again:
                    return unit, 'ERR ' + ' '.join(flat.split())[-260:], None
                protos |= want | again
                continue
            code2, symbols2, data2 = shape(after)
            code2 = [(level(k), v) for k, v in code2]
            symbols2 = sorted(re.sub(r'\S+$', lambda m: level(m[0]), x) for x in symbols2)
            after.unlink()
            have = {k for k, _ in code2}
            lost = {k for k, _ in code if k in free and k not in have} - linkage
            if lost:
                linkage |= lost
                continue
            break
        else:
            return unit, 'ERR no end', None
        bad = [k for k, v in code if dict(code2).get(k) != v]
        why = []
        if bad:
            why.append('code ' + ','.join(bad[:4]))
        if [k for k, _ in code] != [k for k, _ in code2]:
            why.append('order')
        if symbols != symbols2:
            why.append('symbols ' + ' '.join(sorted(set(x.split()[-1] for x in set(symbols) ^ set(symbols2)))[:4]))
        why += ['data ' + k for k in sorted(set(data) | set(data2)) if data.get(k) != data2.get(k)]
        return unit, 'DIFF ' + '; '.join(why) if why else 'OK', text
    finally:
        shutil.rmtree(folder, ignore_errors=True)


def main():
    units = [a for a in sys.argv[1:] if not a.startswith('--')]
    if not units:
        raise SystemExit(__doc__)
    with ThreadPoolExecutor(4) as pool:
        for unit, verdict, text in pool.map(check, units):
            print(unit, verdict)
            if verdict == 'OK' and '--write' in sys.argv:
                (natdiff.ROOT / 'src' / unit).write_text(text, encoding='utf-8')


if __name__ == '__main__':
    main()
