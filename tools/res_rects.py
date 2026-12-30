#!/usr/bin/env python3
"""Look up where a 2D resource id sits in its texture atlas.

    python3 -I tools/res_rects.py 0x8A2 0x89B          # ids
    python3 -I tools/res_rects.py --tpl sprite_sel_kihon.tpl
    python3 -I tools/res_rects.py --crop /tmp/res 0x8A2 0x89B

Each line gives the id, the .tpl file, the texture index in it and the
rectangle (x, y, w, h) from kResourceTableMain in src/game/ResourceTable.cpp,
plus the GameIds.h name if one exists.

--crop OUTDIR copies the .tpl files from the ISO (build/tools/dtk vfs),
decodes them and writes OUTDIR/<id>.png per id (needs Pillow). OUTDIR must be
outside the repository: extracted game images never go in the repo. The ISO
path comes from --iso or $MKGP2_ISO.
"""
import argparse
import os
import re
import struct
import subprocess
import sys
import zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def load_table():
    s = open(os.path.join(ROOT, 'src/game/ResourceTable.cpp')).read()
    paths = re.findall(r'^\s*"([^"]*)",', s[:s.index('};')], flags=re.M)
    ents = {}
    pat = r'\{ (-?\d+), 0, ([^,]+), ([^,]+), ([^,]+), ([^,]+), (-?\d+), (-?\d+), (-?\d+),'
    for m in re.finditer(pat, s):
        rect = tuple(int(float(m.group(k).rstrip('f'))) for k in range(2, 6))
        pi = int(m.group(7))
        ents[int(m.group(1))] = (paths[pi] if 0 <= pi < len(paths) else None, int(m.group(6)), rect)
    return ents


def load_names():
    s = open(os.path.join(ROOT, 'include/game/GameIds.h')).read()
    names = {}
    for m in re.finditer(r'\b(RES_\w+) = 0x([0-9A-Fa-f]+)(?:,\s*/\* \.\. (\d+) = )?', s):
        base = int(m.group(2), 16)
        names.setdefault(base, m.group(1))
        for k in range(1, int(m.group(3) or 0) + 1):
            names.setdefault(base + k, '%s + %d' % (m.group(1), k))
    return names


# --- TPL decoding (game .tpl: 8-byte size header + zlib, then a TEXPalette) ---

def u16(b, o):
    return struct.unpack_from('>H', b, o)[0]


def u32(b, o):
    return struct.unpack_from('>I', b, o)[0]


def rgb5a3(v):
    if v & 0x8000:
        r, g, bb = (v >> 10) & 31, (v >> 5) & 31, v & 31
        return (r << 3 | r >> 2, g << 3 | g >> 2, bb << 3 | bb >> 2, 255)
    a, r, g, bb = (v >> 12) & 7, (v >> 8) & 15, (v >> 4) & 15, v & 15
    return (r * 17, g * 17, bb * 17, a << 5 | a << 2 | a >> 1)


def rgb565(v):
    r, g, bb = (v >> 11) & 31, (v >> 5) & 63, v & 31
    return (r << 3 | r >> 2, g << 2 | g >> 4, bb << 3 | bb >> 2, 255)


BLOCK = {0: (8, 8, 4), 1: (8, 4, 8), 2: (8, 4, 8), 3: (4, 4, 16), 4: (4, 4, 16),
         5: (4, 4, 16), 6: (4, 4, 32), 8: (8, 8, 4), 9: (8, 4, 8), 10: (4, 4, 16),
         14: (8, 8, 4)}


def decode_texture(b, fmt, w, h, o, pal):
    from PIL import Image
    img = Image.new('RGBA', (w, h))
    px = img.load()
    bw, bh, bpp = BLOCK[fmt]

    def put(x, y, c):
        if x < w and y < h:
            px[x, y] = c
    for by in range(0, h, bh):
        for bx in range(0, w, bw):
            if fmt == 6:  # RGBA8: AR plane then GB plane
                ar, gb = b[o:o + 32], b[o + 32:o + 64]
                o += 64
                for i in range(16):
                    put(bx + i % 4, by + i // 4, (ar[i * 2 + 1], gb[i * 2], gb[i * 2 + 1], ar[i * 2]))
                continue
            if fmt == 14:  # CMPR: 2x2 DXT1 sub-blocks
                for sub in range(4):
                    c0, c1 = u16(b, o), u16(b, o + 2)
                    p0, p1 = rgb565(c0), rgb565(c1)
                    if c0 > c1:
                        p2 = tuple((2 * p0[k] + p1[k]) // 3 for k in range(3)) + (255,)
                        p3 = tuple((p0[k] + 2 * p1[k]) // 3 for k in range(3)) + (255,)
                    else:
                        p2 = tuple((p0[k] + p1[k]) // 2 for k in range(3)) + (255,)
                        p3 = (0, 0, 0, 0)
                    cols = (p0, p1, p2, p3)
                    sx, sy = bx + (sub % 2) * 4, by + (sub // 2) * 4
                    for r in range(4):
                        bits = b[o + 4 + r]
                        for c in range(4):
                            put(sx + c, sy + r, cols[(bits >> (6 - 2 * c)) & 3])
                    o += 8
                continue
            n = bw * bh
            for i in range(n):
                if bpp == 4:
                    v = b[o + i // 2]
                    v = v >> 4 if i % 2 == 0 else v & 15
                elif bpp == 8:
                    v = b[o + i]
                else:
                    v = u16(b, o + i * 2)
                if fmt == 0:
                    c = (v * 17,) * 3 + (255,)
                elif fmt == 1:
                    c = (v, v, v, 255)
                elif fmt == 2:
                    c = ((v & 15) * 17,) * 3 + ((v >> 4) * 17,)
                elif fmt == 3:
                    c = (v & 255,) * 3 + (v >> 8,)
                elif fmt == 4:
                    c = rgb565(v)
                elif fmt == 5:
                    c = rgb5a3(v)
                else:
                    c = pal[v] if v < len(pal) else (255, 0, 255, 255)
                put(bx + i % bw, by + i // bw, c)
            o += n * bpp // 8
    return img


def decode_tpl(path):
    b = open(path, 'rb').read()
    if b[8:9] == b'\x78':
        b = zlib.decompress(b[8:])
    assert u32(b, 0) == 0x0020AF30, 'not a TPL: ' + path
    out = []
    arr = u32(b, 8)
    for i in range(u32(b, 4)):
        tex, clut = u32(b, arr + i * 8), u32(b, arr + i * 8 + 4)
        pal = []
        if clut:
            n, cf, d = u16(b, clut), u32(b, clut + 4), u32(b, clut + 8)
            for k in range(n):
                v = u16(b, d + k * 2)
                pal.append((v & 255,) * 3 + (v >> 8,) if cf == 0 else rgb565(v) if cf == 1 else rgb5a3(v))
        out.append(decode_texture(b, u32(b, tex + 4), u16(b, tex + 2), u16(b, tex), u32(b, tex + 8), pal))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('ids', nargs='*', help='resource ids (0x... or decimal)')
    ap.add_argument('--tpl', help='list every id that uses this .tpl file')
    ap.add_argument('--crop', metavar='OUTDIR', help='write OUTDIR/<id>.png (outside the repo)')
    ap.add_argument('--iso', default=os.environ.get('MKGP2_ISO'))
    a = ap.parse_args()
    ents, names = load_table(), load_names()
    ids = [int(x, 0) for x in a.ids]
    if a.tpl:
        ids += sorted(i for i, e in ents.items() if e[0] == a.tpl)
    for i in ids:
        if i not in ents:
            print('0x%X\t(not in the table)' % i)
            continue
        path, slot, (x, y, w, h) = ents[i]
        print('0x%X\t%s\t%d\t%d,%d %dx%d\t%s' % (i, path, slot, x, y, w, h, names.get(i, '')))
    if not a.crop:
        return
    out = os.path.abspath(a.crop)
    if out == ROOT or out.startswith(ROOT + os.sep):
        sys.exit('--crop: OUTDIR must be outside the repository')
    if not a.iso:
        sys.exit('--crop needs --iso or $MKGP2_ISO')
    tpl_dir = os.path.join(out, 'tpl')
    os.makedirs(tpl_dir, exist_ok=True)
    decoded = {}
    for i in ids:
        if i not in ents:
            continue
        path, slot, (x, y, w, h) = ents[i]
        if path is None:  # no file: filled at run time (the NamCam photos)
            continue
        if path not in decoded:
            local = os.path.join(tpl_dir, path)
            if not os.path.exists(local):
                subprocess.run([os.path.join(ROOT, 'build/tools/dtk'), 'vfs', 'cp',
                                a.iso + ':files/' + path, tpl_dir + '/'], check=True)
            decoded[path] = decode_tpl(local)
        decoded[path][slot].crop((x, y, x + w, y + h)).save(os.path.join(out, '0x%X.png' % i))


if __name__ == '__main__':
    main()
