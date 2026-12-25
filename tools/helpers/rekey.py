#!/usr/bin/env python3
"""rekey.py SRC...: carry a unit's `@N` keys in tools/extab_user_renames.json
over an edit that renumbers them.

fix_at_keys.py works from the target object and gives up on a unit when one
key's target is not in it. This compiles the unit as it is in HEAD and as it
is in the tree (each with its own headers), pairs the numbered symbols by section and offset (the two
objects have the same bytes), and renames the keys of HEAD's json block.
Only for edits that keep every section identical."""
import glob, json, os, re, struct, subprocess, sys, tempfile

R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
J = 'tools/extab_user_renames.json'


def symbols(path):
    d = open(path, 'rb').read()
    sh, = struct.unpack('>I', d[32:36])
    n, sx = struct.unpack('>HH', d[48:52])
    S = [struct.unpack('>10I', d[sh + 40 * i:sh + 40 * i + 40]) for i in range(n)]
    name = lambda o, b: d[b + o:d.index(b'\0', b + o)].decode('latin1')
    out = {}
    for x in S:
        if x[1] != 2:
            continue
        st = S[x[6]][4]
        for k in range(x[5] // 16):
            a, v, z, _, _, sec = struct.unpack('>IIIBBH', d[x[4] + 16 * k:x[4] + 16 * k + 16])
            s = name(a, st)
            if 0 < sec < n and re.match(r'@\d+$', s):
                out[(sec, v, z)] = s
    return out


def head_headers():
    """HEAD's tracked headers in a directory of their own, when the tree changes any."""
    if not subprocess.run(['git', 'diff', '--name-only', 'HEAD', '--', 'include'], cwd=R,
                          capture_output=True, text=True).stdout.strip():
        return None
    d = tempfile.mkdtemp()
    subprocess.run('git archive HEAD include | tar -x -C "%s"' % d, shell=True, cwd=R, check=True)
    return d + '/include'


def build(unit, text, ext, headers=None):
    cmd = subprocess.run(['ninja', '-t', 'commands', 'build/GNLJ82/src/%s.o' % unit], cwd=R,
                         capture_output=True, text=True).stdout.strip().split('\n')[-1].split(' && ')[0]
    d = tempfile.mkdtemp()
    q = d + '/v.' + ext
    open(q, 'wb').write(text)
    cmd = re.sub(r' -o build/GNLJ82/src/\S*', ' -o ' + d, cmd)
    cmd = re.sub(r' -c src/\S+', ' -c ' + q, cmd).replace(' -MMD', '')
    if headers:
        cmd = cmd.replace(' -i include ', ' -i %s -i include ' % headers, 1)
    r = subprocess.run(['bash', '-c', cmd], cwd=R, capture_output=True, text=True)
    o = glob.glob(d + '/*.o')
    if not o:
        sys.exit(unit + ': does not compile\n' + (r.stdout + r.stderr)[:400])
    return symbols(o[0])


def block(text, src):
    a = text.index('"%s": {' % src)
    return a, text.index('}', a)


headers = head_headers()
for src in sys.argv[1:]:
    unit, ext = src[4:].rsplit('.', 1)
    head = subprocess.run(['git', 'show', 'HEAD:' + src], cwd=R, capture_output=True).stdout
    old, new = build(unit, head, ext, headers), build(unit, open(os.path.join(R, src), 'rb').read(), ext)
    if set(old) != set(new):
        sys.exit(src + ': the numbered symbols are not at the same places')
    m = {old[k]: new[k] for k in old}
    hj = subprocess.run(['git', 'show', 'HEAD:' + J], cwd=R, capture_output=True, text=True).stdout
    a, b = block(hj, src)
    blk = re.sub(r'"(@\d+)":', lambda x: '"%s":' % m.get(x[1], x[1]), hj[a:b])
    t = open(os.path.join(R, J)).read()
    a, b = block(t, src)
    t = t[:a] + blk + t[b:]
    json.loads(t)
    open(os.path.join(R, J), 'w').write(t)
    print('%s: %d of %d numbered symbols renumbered' % (src, sum(k != v for k, v in m.items()), len(m)))
