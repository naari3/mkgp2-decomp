#!/usr/bin/env python3
"""Compile thousands of ways to write one function in a single file.

For a function that stands alone (nothing before it in the file depends on
it), one compiler run can hold several thousand copies: about 2000 to 5000
forms a second for a ten line function, against ten a second for
formclimb.py. Used from a small script:

    exec(open('tools/helpers/formbatch.py').read())
    b = Batch('src/game/X.cpp', 'Function_Symbol', before=TEXT)
    best = b.run(['int @FN@(int a) { ... }', ...])   # [(lines, form), ...]

`before` is what the copies need in front of them (default: the unit's own
source up to the first line that names the function). @FN@ is replaced by a
C name; the copies are declared extern "C" in a C++ unit, so write a member
function as a free one with a `self` parameter. The target is the function
in the tree's build object, so start from a tree that matches. Relocation
names are not compared."""
import difflib, glob, os, re, subprocess

ROOT = subprocess.run(['git', 'rev-parse', '--show-toplevel'], capture_output=True, text=True).stdout.strip()


class Batch:
    def __init__(self, src, fn, before=None, tmp='/tmp/formbatch', name=None):
        self.unit, self.ext = src[4:].rsplit('.', 1)
        self.dir = '%s/%s_%s' % (tmp, self.unit.replace('/', '_'), fn)
        os.makedirs(self.dir, exist_ok=True)
        self.cmd = subprocess.run(['ninja', '-t', 'commands', 'build/GNLJ82/src/%s.o' % self.unit], cwd=ROOT,
                                  capture_output=True, text=True).stdout.strip().split('\n')[-1].split(' && ')[0]
        if before is None:
            text = open('%s/%s' % (ROOT, src), errors='surrogateescape').read()
            before = text[:re.search(r'^[^\n/*]*\b%s\b[^;]*?\{' % re.escape(name or fn), text, re.M).start()]
        self.before = before
        self.target = self.functions('%s/build/GNLJ82/src/%s.o' % (ROOT, self.unit), re.escape(fn)).get(fn)
        if not self.target:
            raise SystemExit('%s is not in the build object' % fn)

    @staticmethod
    def functions(obj, names):
        t = subprocess.run([ROOT + '/build/binutils/powerpc-eabi-objdump', '-d', '-j', '.text', '--no-show-raw-insn', obj],
                           capture_output=True, text=True).stdout
        out, cur = {}, None
        for l in t.split('\n'):
            m = re.match(r'[0-9a-f]+ <(.*)>:', l)
            if m:
                cur = None
                if m[1] not in out and re.fullmatch(names, m[1]):  # a second .text repeats the offsets
                    cur = out[m[1]] = []
                start = None
                continue
            m = re.match(r'\s*([0-9a-f]+):\s+(\S+)\s*(.*)', l)
            if m and cur is not None:
                start = int(m[1], 16) if start is None else start
                arg = re.sub(r'\b([0-9a-f]+) <[^>]*>', lambda x: 'L%x' % (int(x[1], 16) - start) if m[2] != 'bl' else 'L', m[3])
                cur.append(('%s %s' % (m[2], arg)).strip())
        return out

    def compile(self, forms):
        for o in glob.glob(self.dir + '/*.o'):
            os.remove(o)
        ext_c = 'extern "C" ' if self.ext == 'cpp' else ''
        q = '%s/v.%s' % (self.dir, self.ext)
        open(q, 'w', errors='surrogateescape').write(
            self.before + '\n' + '\n'.join(ext_c + f.replace('@FN@', 'fm_%d' % i) for i, f in enumerate(forms)) + '\n')
        c = re.sub(r' -o build/GNLJ82/src/\S*', ' -o ' + self.dir, self.cmd)
        c = re.sub(r' -c src/\S+', ' -i src/' + os.path.dirname(self.unit) + ' -c ' + q, c).replace(' -MMD', '')
        p = subprocess.run(['bash', '-c', c], capture_output=True, text=True, cwd=ROOT)
        o = glob.glob(self.dir + '/*.o')
        if not o:
            raise RuntimeError((p.stdout + p.stderr)[:1200])
        return self.functions(o[0], r'fm_\d+')

    def diff(self, code):
        return [x for x in difflib.unified_diff(self.target, code, lineterm='', n=0)
                if x[0] in '+-' and x[:3] not in ('+++', '---')]

    def run(self, forms):
        got = self.compile(forms)
        seen, out = {}, []
        for i, f in enumerate(forms):
            code = got.get('fm_%d' % i)
            if code is not None:
                k = tuple(code)
                if k not in seen:
                    seen[k] = 0 if code == self.target else len(self.diff(code)) or 1
                out.append((seen[k], f))
        return sorted(out, key=lambda x: (x[0], len(x[1])))
