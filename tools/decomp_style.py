#!/usr/bin/env python3
"""Count decompiler-style leftovers in src/game and include/game.

Categories:
  names    parameters and locals with placeholder names: param_N, argN,
           aN, iVarN/uVarN/..., temp_rN, var_fN, local_N, spXX, and rN/fN/vN
           declared inside a function or its parameter list.  Struct fields
           are not counted.
  goto     goto statements.
  offsets  raw byte-offset accesses: a cast of `(char *)p + N` or
           `(u8 *)p + N` back to another pointer type.
  unused   locals MWCC reports as unused (`-w unusedvar`); only with
           --unused, which compiles every src/game unit once (no objects
           are written to build/).

Code under `#ifndef __MWERKS__` / `#if !defined(__MWERKS__)` and `#else` of `#ifdef __MWERKS__` (PC-port
host code) and asm blocks are skipped.

  python3 tools/decomp_style.py [--unused] [--top N] [--json OUT]
"""
import argparse
import collections
import json
import os
import re
import shlex
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

PLACEHOLDER = re.compile(
    r'^(?:param_\d+|arg\d+|a\d|[a-z]{1,2}Var\d+|temp_[rf]\d+(?:_\d+)?|'
    r'var_[rf]\d+(?:_\d+)?|local_[0-9a-fA-F]+|a[uc]Stack_\w+|sp[0-9A-F]{2,3}|'
    r'[rfv]\d{1,3})$')
TYPEWORDS = set('''void char short int long float double signed unsigned bool
u8 u16 u32 u64 s8 s16 s32 s64 f32 f64 BOOL Vec Mtx const volatile struct
register'''.split())
OFFSET = re.compile(
    r'\(\s*(?:const\s+)?(?:char|unsigned\s+char|signed\s+char|u8|s8)\s*\*\s*\)'
    r'\s*\(?\s*[\w.>\-\[\]]+\s*\)?\s*\+\s*(?:0x[0-9a-fA-F]+|\d+)')
GOTO = re.compile(r'\bgoto\s+\w+\s*;')


def strip(text):
    """Blank comments, strings, asm blocks and non-MWCC blocks, keeping
    line numbers."""
    def blank(m):
        return re.sub(r'[^\n]', ' ', m.group(0))
    text = re.sub(r'/\*.*?\*/|//[^\n]*', blank, text, flags=re.S)
    text = re.sub(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', blank, text)
    out, stack = [], []  # per #if: True when that branch is skipped, or None
    for line in text.split('\n'):
        s = line.strip()
        if re.match(r'#\s*if', s):
            if re.match(r'#\s*(ifndef\s+__MWERKS__|if\s+!\s*defined\s*\(?\s*__MWERKS__)', s):
                stack.append(True)
            elif re.match(r'#\s*(ifdef\s+__MWERKS__|if\s+defined\s*\(?\s*__MWERKS__)', s):
                stack.append(False)
            else:
                stack.append(None)
        elif re.match(r'#\s*else', s) and stack and stack[-1] is not None:
            stack[-1] = not stack[-1]
        elif re.match(r'#\s*endif', s) and stack:
            stack.pop()
            out.append('')
            continue
        out.append('' if any(stack) else line)
    text = '\n'.join(out)
    text = re.sub(r'\basm\s*(?:\w+\s*)*\{[^{}]*\}', blank, text)
    return text


def scopes(text):
    """For each character, whether it is in a function body or a parameter
    list (True) or at file/struct scope (False)."""
    inside = bytearray(len(text))
    stack = []  # True for code braces
    paren = 0
    i = 0
    n = len(text)
    while i < n:
        c = text[i]
        if c == '{':
            j = i - 1
            while j >= 0 and text[j] in ' \t\n':
                j -= 1
            prev = text[max(0, j - 40):j + 1]
            code = bool(stack and stack[-1]) or text[j] == ')' or \
                re.search(r'\b(?:const|else|do|try)$', prev) is not None
            if re.search(r'\b(?:struct|union|class|enum)\b[^;{}()]*$',
                         text[max(0, j - 200):j + 1]) and not (stack and stack[-1]):
                code = False
            if j >= 0 and text[j] in '=,':
                code = bool(stack and stack[-1])
            stack.append(code)
        elif c == '}':
            if stack:
                stack.pop()
        elif c == '(':
            paren += 1
        elif c == ')':
            paren = max(0, paren - 1)
        inside[i] = 1 if (stack and stack[-1]) or paren else 0
        i += 1
    return inside


DECL = re.compile(r'(?:\b(\w+)\s*(?:\*+\s*|&\s*)?|\*\s*|,\s*)\b([A-Za-z_]\w*)\s*(?=[,;=)\[])')


def placeholder_names(text):
    inside = scopes(text)
    found = []
    for m in re.finditer(r'\b([A-Za-z_]\w*)\b', text):
        name = m.group(1)
        if not PLACEHOLDER.match(name) or not inside[m.start()]:
            continue
        before = text[max(0, m.start() - 60):m.start()]
        after = text[m.end():m.end() + 2]
        if not re.match(r'\s*[,;=)\[]', after):
            continue
        if re.search(r'(?:\.|->|::)\s*$', before):
            continue
        b = before.rstrip()
        if b.endswith('*') or b.endswith('&'):
            b = b.rstrip('*& \t')
        w = re.search(r'(\w+)\s*$', b)
        if not w or w.group(1) in ('return', 'case', 'goto', 'sizeof'):
            continue
        if w.group(1) not in TYPEWORDS and not re.match(r'[A-Z_a-z]\w*$', w.group(1)):
            continue
        if re.search(r'[=+\-/%<>!?:|^~]\s*$', before) and not b.endswith(('*', '&')):
            continue
        line = text.count('\n', 0, m.start()) + 1
        found.append((line, name))
    # One entry per declaration: drop later uses of the same name on lines
    # where it is not preceded by a type word.
    seen = set()
    out = []
    for line, name in found:
        if (line, name) in seen:
            continue
        seen.add((line, name))
        out.append((line, name))
    return out


def files():
    r = subprocess.run(['git', 'ls-files', 'src/game', 'include/game'],
                       cwd=ROOT, capture_output=True, text=True, check=True)
    return [f for f in r.stdout.split()
            if f.endswith(('.c', '.cpp', '.h', '.hpp', '.inc'))]


def unused_vars():
    r = subprocess.run(['ninja', '-t', 'commands', 'build/GNLJ82/main.dol'],
                       cwd=ROOT, capture_output=True, text=True, check=True)
    cmds = [l.split(' && ')[0] for l in r.stdout.splitlines()
            if 'mwcceppc' in l and ' -c src/game/' in l]
    tmp = tempfile.mkdtemp(prefix='decomp_style_')
    out = collections.defaultdict(list)

    def run(cmd):
        cmd = re.sub(r' -MMD', '', cmd)
        cmd = re.sub(r'-o build/GNLJ82/\S+', '-o ' + tmp, cmd)
        p = subprocess.run(cmd + ' -w unusedvar', shell=True, cwd=ROOT,
                           capture_output=True, text=True, errors='replace')
        return p.stdout + p.stderr

    with ThreadPoolExecutor(os.cpu_count() or 4) as ex:
        for log in ex.map(run, cmds):
            cur = None
            for line in log.splitlines():
                m = re.match(r'#\s+File:\s+(\S+)', line)
                if m:
                    cur = m.group(1).replace('\\', '/')
                m = re.search(r"variable / argument '(\w+)' is not used", line)
                if m and cur:
                    out[cur].append(m.group(1))
    return {f: sorted(set(v)) for f, v in out.items()}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--unused', action='store_true')
    ap.add_argument('--top', type=int, default=30)
    ap.add_argument('--json')
    ap.add_argument('--list', help='print the names found in one file')
    a = ap.parse_args()
    per = collections.defaultdict(collections.Counter)
    detail = collections.defaultdict(list)
    for f in files():
        text = strip(open(os.path.join(ROOT, f), encoding='utf-8',
                          errors='replace').read())
        names = placeholder_names(text)
        if names:
            per[f]['names'] += len(names)
            detail[f] += names
        g = len(GOTO.findall(text))
        if g:
            per[f]['goto'] += g
        o = len(OFFSET.findall(text))
        if o:
            per[f]['offsets'] += o
    if a.list:
        for line, name in detail.get(a.list, []):
            print(line, name)
        return
    if a.unused:
        for f, v in unused_vars().items():
            per[f]['unused'] += len(v)
    tot = collections.Counter()
    for c in per.values():
        tot.update(c)
    for k in ('names', 'goto', 'offsets', 'unused'):
        if k in tot:
            print('%-8s %5d in %d files' % (k, tot[k],
                  sum(1 for c in per.values() if c[k])))
    print()
    rows = sorted(per.items(), key=lambda kv: -sum(kv[1].values()))
    for f, c in rows[:a.top]:
        print('%5d %-55s %s' % (sum(c.values()), f,
              ' '.join('%s=%d' % kv for kv in sorted(c.items()))))
    if a.json:
        json.dump({f: dict(c) for f, c in per.items()}, open(a.json, 'w'),
                  indent=1, sort_keys=True)


if __name__ == '__main__':
    main()
