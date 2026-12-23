#!/usr/bin/env python3
"""Write the GX enum names for literal arguments of GX calls.

  python3 -I tools/gx_enum_apply.py [--write] FILE...

The parameter types come from the prototypes in include/dolphin/gx/*.h and
the names from include/dolphin/gx/GXEnum.h. An argument that is a number,
or a number cast to the parameter's enum type (`(GXAttr)9`), becomes the
first name with that value (`GX_VA_POS`). Arguments of other types (u32,
GXBool, floats, expressions) are left alone, and so is a value the enum has
no name for. Prints the number of changes per file; without --write
nothing is written. The file must already see the enums (dolphin/gx.h or
GXEnum.h): the tool does not add includes.

The names only replace numbers, so the code does not change; still build
and check the sha.
"""
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GXDIR = os.path.join(ROOT, 'include', 'dolphin', 'gx')


def enums():
    text = open(os.path.join(GXDIR, 'GXEnum.h')).read()
    text = re.sub(r'/\*.*?\*/', '', text, flags=re.S)
    text = re.sub(r'//[^\n]*', '', text)
    out = {}
    for m in re.finditer(r'typedef\s+enum\s+\w*\s*\{(.*?)\}\s*(\w+)\s*;', text, re.S):
        body, name = m.group(1), m.group(2)
        val = -1
        names = {}
        for item in body.split(','):
            item = item.strip()
            if not item:
                continue
            if '=' in item:
                k, v = [x.strip() for x in item.split('=', 1)]
                try:
                    val = int(eval(v, {}, {n: x for x, n in names.items()} | {}))
                except Exception:
                    # a value written with an earlier name
                    found = [x for x, n in names.items() if n == v]
                    if not found:
                        break
                    val = found[0]
            else:
                k = item
                val += 1
            names.setdefault(val, k)
        out[name] = names
    return out


def prototypes(known):
    out = {}
    for h in glob.glob(os.path.join(GXDIR, '*.h')):
        text = open(h).read()
        for m in re.finditer(r'\b(?:void|u\d+|s\d+|f32|GXBool|\w+)\s+\**\s*(GX\w+)\s*\(([^;{)]*)\)\s*;', text):
            params = []
            for p in m.group(2).split(','):
                toks = re.findall(r'\w+', p)
                params.append(toks[0] if toks and toks[0] in known else None)
            out[m.group(1)] = params
    # matrix ids the prototypes declare as u32
    for fn, idx, enum in (('GXSetTexCoordGen2', 3, 'GXTexMtx'), ('GXSetTexCoordGen2', 5, 'GXPTTexMtx'),
                          ('GXLoadPosMtxImm', 1, 'GXPosNrmMtx'), ('GXLoadNrmMtxImm', 1, 'GXPosNrmMtx'),
                          ('GXSetCurrentMtx', 0, 'GXPosNrmMtx')):
        if fn in out and enum in known and idx < len(out[fn]):
            out[fn][idx] = enum
    return out


# GXSetVtxAttrFmt's count and type names depend on the attribute.
VTX_CNT = {'pos': ['GX_POS_XY', 'GX_POS_XYZ'], 'nrm': ['GX_NRM_XYZ', 'GX_NRM_NBT', 'GX_NRM_NBT3'],
           'clr': ['GX_CLR_RGB', 'GX_CLR_RGBA'], 'tex': ['GX_TEX_S', 'GX_TEX_ST']}
VTX_TYPE = {'clr': ['GX_RGB565', 'GX_RGB8', 'GX_RGBX8', 'GX_RGBA4', 'GX_RGBA6', 'GX_RGBA8'],
            None: ['GX_U8', 'GX_S8', 'GX_U16', 'GX_S16', 'GX_F32']}


def vtx_kind(attr):
    return {9: 'pos', 10: 'nrm', 11: 'clr', 12: 'clr'}.get(attr, 'tex' if 13 <= attr <= 20 else None)


def split_args(s):
    args, depth, cur = [], 0, ''
    for ch in s:
        if ch == ',' and depth == 0:
            args.append(cur)
            cur = ''
            continue
        if ch in '([':
            depth += 1
        elif ch in ')]':
            depth -= 1
        cur += ch
    args.append(cur)
    return args


def main():
    write = '--write' in sys.argv
    files = [a for a in sys.argv[1:] if a != '--write']
    known = enums()
    protos = prototypes(known)
    call = re.compile(r'\b(GX\w+)\(')
    for path in files:
        text = open(path, errors='surrogateescape').read()
        out, pos, n = [], 0, 0
        for m in call.finditer(text):
            fn = m.group(1)
            if fn not in protos or m.start() < pos:
                continue
            # find the matching parenthesis
            i, depth = m.end(), 1
            while i < len(text) and depth:
                depth += {'(': 1, ')': -1}.get(text[i], 0)
                i += 1
            inner = text[m.end():i - 1]
            if '\n' in inner and inner.count('(') > 8:
                continue
            args = split_args(inner)
            types = protos[fn]
            if len(args) != len(types):
                continue
            new = []
            kind = None
            if fn == 'GXSetVtxAttrFmt':
                am = re.fullmatch(r'\s*(?:\(\s*GXAttr\s*\))?\s*(0x[0-9A-Fa-f]+|\d+|GX_VA_\w+)\s*', args[1])
                if not am:
                    continue
                v = am.group(1)
                attr = int(v, 0) if v[0].isdigit() else {n: k for k, n in known['GXAttr'].items()}.get(v, -1)
                kind = vtx_kind(attr)
                if kind is None:
                    continue
            for idx, (a, t) in enumerate(zip(args, types)):
                lead = a[:len(a) - len(a.lstrip())]
                core = a.strip()
                mm = re.fullmatch(r'(?:\(\s*(\w+)\s*\))?\s*(0x[0-9A-Fa-f]+|\d+)', core)
                if t and mm and (mm.group(1) in (None, t)):
                    val = int(mm.group(2), 0)
                    if fn == 'GXSetVtxAttrFmt' and idx == 2:
                        names = VTX_CNT[kind]
                        name = names[val] if val < len(names) else None
                    elif fn == 'GXSetVtxAttrFmt' and idx == 3:
                        names = VTX_TYPE['clr' if kind == 'clr' else None]
                        name = names[val] if val < len(names) else None
                    else:
                        name = known[t].get(val)
                    if name:
                        new.append(lead + name)
                        n += 1
                        continue
                new.append(a)
            out.append(text[pos:m.end()])
            out.append(','.join(new))
            pos = i - 1
        out.append(text[pos:])
        result = ''.join(out)
        print(n, path)
        if write and n:
            open(path, 'w', errors='surrogateescape').write(result)


if __name__ == '__main__':
    main()
