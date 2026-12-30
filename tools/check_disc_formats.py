#!/usr/bin/env python3
"""Check the data files on the game's disc against the formats in docs/formats/.

    python3 -I tools/check_disc_formats.py ISO [--verbose]

Reads straight from the disc image (nothing is written). Every check prints
one line: the kind, how many files passed, and the files that did not. The
formats, and the code that reads them, are described in docs/formats/*.md.
Disc layout: tools/disc_files.py.
"""
import os, re, struct, sys, zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from disc_files import read_fst  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def u32(d, o): return struct.unpack_from(">I", d, o)[0]


def s32(d, o): return struct.unpack_from(">i", d, o)[0]


# --- course collision (CollisionFile.cpp, TerrainGrid.h) ---
def check_collision(d):
    w, h = s32(d, 0), s32(d, 4)
    cells = u32(d, 0x28)
    if cells + (w * h + 1) * 16 != len(d):
        return "cell table at 0x%X does not end the file" % cells
    for i in range(w * h):
        t, nt, wa, nw = struct.unpack_from(">IiIi", d, cells + 16 * i)
        if t == 0:
            return "cell %d has triangle offset 0" % i
        if nt and not (0x2C <= t and t + 0x70 * nt <= cells):
            return "cell %d: triangles outside the data" % i
        if nw and not (0x2C <= wa and wa + 0x20 * nw <= cells):
            return "cell %d: walls outside the data" % i
        for k in range(nt):
            nx, ny, nz, dist = struct.unpack_from(">4f", d, t + 0x70 * k + 0x60)
            if abs(nx * nx + ny * ny + nz * nz - 1.0) > 0.01:
                return "cell %d: triangle %d plane normal not unit" % (i, k)
            attr = u32(d, t + 0x70 * k + 0x5C) & 0x7FFFFFFF
            if attr & ~0xF01FFF:  # 0x1000 has no name (TerrainFlags.h)
                return "cell %d: triangle %d surface 0x%X" % (i, k, attr)
    if u32(d, cells + 16 * w * h) != 0:
        return "no zero cell after the grid"
    return None


# --- path lines (clLineManager.cpp, PathCursor.h) ---
def read_lines(d):
    offs = []
    while u32(d, 4 * len(offs)):
        offs.append(u32(d, 4 * len(offs)))
    lines = []
    for o in offs:
        n = 0
        while s32(d, o + 16 * n) >= 0:
            n += 1
        lines.append((o, n, s32(d, o + 16 * n)))
    return lines


def check_lines(d):
    lines = read_lines(d)
    if not lines:
        return "no lines"
    for o, n, end in lines:
        flags = {s32(d, o + 16 * i) for i in range(n)}
        if flags != {1}:
            return "point flags %s" % sorted(flags)
    return None


# --- auto drive path (CalcSoundDirection.cpp) ---
def check_auto(d):
    n = 0
    while s32(d, 16 * n) == 0:
        n += 1
    if s32(d, 16 * n) != n or len(d) != 16 * (n + 1):
        return "end entry %d after %d points, size %d" % (s32(d, 16 * n), n, len(d))
    return None


# --- HSD archive (.dat) ---
def check_dat(d):
    fs, ds, nr, npub, next_ = struct.unpack_from(">5I", d)
    if fs != len(d):
        return "file_size %d" % fs
    if 0x20 + ds + 4 * nr + 8 * (npub + next_) > fs:
        return "blocks past the end"
    return None


# --- texture palette (.tpl, texPalette.cpp) ---
def check_tpl(d):
    if u32(d, 0) == 0x0020AF30:
        return "uncompressed"
    size = struct.unpack_from("<I", d, 0)[0]
    u = zlib.decompressobj().decompress(d[8:])
    if len(u) != size:
        return "inflated %d, header says %d" % (len(u), size)
    if u32(u, 0) != 0x0020AF30:
        return "inflated data is not a palette"
    return None


# --- sprite animation (.bin, SpriteAnimData.h) ---
def check_sprite(d):
    length, frames, params = struct.unpack_from(">fII", d, 0x14)

    def walk(o, depth):
        if depth > 16:
            raise ValueError("too deep")
        while True:
            if o + 0x54 > len(d):
                raise ValueError("node past the end")
            child = u32(d, o + 8)
            if child:
                walk(child, depth + 1)
            if d[o] & 1:
                return
            o += 0x54
    try:
        walk(frames, 0)
        i = 0
        while struct.unpack_from(">h", d, params + 2 * i)[0] != -1:
            i += 1
    except (ValueError, struct.error) as e:
        return str(e)
    return None


# --- streamed sound (.dsp, StreamInfo.h) ---
def check_dsp(d):
    samples, nibbles, rate = struct.unpack_from(">III", d, 0)
    if rate == 0:
        return "header is zero" if d == bytes(len(d)) else "rate 0"
    if abs(len(d) - (0x60 + (nibbles + 1) // 2)) > 32:
        return "%d nibbles do not fill %d bytes" % (nibbles, len(d))
    if nibbles != samples + 2 * ((samples + 13) // 14):
        return "%d samples do not match %d nibbles" % (samples, nibbles)
    return None


# --- ghost and attract demo inputs (clGameTimeAttack.cpp, DemoRace.h) ---
def ghost_tables():
    t = open(os.path.join(ROOT, "src/game/clGameTimeAttack.cpp")).read()
    out = {}
    for name in ("taNormalRecords", "taReverseRecords"):
        i = t.index(name + "[")
        j = t.index("};", i)
        rows = re.findall(r'\{ (CHARA_\w+), "([^"]+)", (\d+), ([\d.]+)f \}', t[i:j])
        out[name] = rows[:16]  # [cup 0..7][short, long]; the game reads no further
    return out


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    verbose = "--verbose" in sys.argv
    iso = open(sys.argv[1], "rb")
    files = read_fst(iso)

    def data(off, size):
        iso.seek(off)
        return iso.read(size)

    groups = [
        ("collision", re.compile(r"^(grd|(?!ta_)[a-z]{2}_[a-z]+)_(short|long|challenge)(_[abcr])?\.bin$"), check_collision),
        ("path lines", re.compile(r"^[a-z]{2}_[a-z]+_(short|long)(_b)?_line\.bin$"), check_lines),
        ("auto drive path", re.compile(r"_Auto(_R)?\.bin$"), check_auto),
        ("HSD archive", re.compile(r"\.dat$"), check_dat),
        ("texture palette", re.compile(r"\.tpl$"), check_tpl),
        ("sprite animation", re.compile(r"^(E_|JP_)?(ani|tab|at_anim|sp)_.*\.bin$"), check_sprite),
        ("stream", re.compile(r"\.dsp$"), check_dsp),
    ]
    for label, pat, fn in groups:
        ok, bad = 0, []
        for name, off, size in files:
            if not pat.search(name):
                continue
            err = fn(data(off, size))
            if err:
                bad.append("%s (%s)" % (name, err))
            else:
                ok += 1
        print("%-17s %4d ok, %d not: %s" % (label, ok, len(bad), "; ".join(bad)))

    sizes = {n: s for n, o, s in files}
    # Every file the course table names (the DVD lookup ignores case).
    src = open(os.path.join(ROOT, "src/game/clGame.cpp")).read()
    i = src.index("CourseData g_courseParamTable")
    named = set(re.findall(r'"([^" ]+\.(?:dat|bin))"', src[i:src.index("\n};", i)]))
    lower = {n.lower() for n in sizes}
    missing = sorted(n for n in named if n.lower() not in lower)
    print("%-17s %4d names, %d not on the disc: %s" % ("course table", len(named), len(missing), ", ".join(missing)))

    for table, rows in ghost_tables().items():
        bad = []
        for chara, name, frames, time in rows:
            if name not in sizes:
                bad.append(name + " missing")
            elif sizes[name] < 16 * int(frames):
                bad.append("%s holds %d frames, table %s" % (name, sizes[name] // 16, frames))
            elif verbose and sizes[name] != 16 * int(frames):
                bad.append("%s holds %d frames, table %s (reads fewer)" % (name, sizes[name] // 16, frames))
        print("%-17s %4d rows, %d not: %s" % (table, len(rows), len(bad), "; ".join(bad)))
    demo = [n for n in sizes if re.match(r"playlog\d", n)]
    print("attract inputs    " + ", ".join("%s %d frames" % (n, sizes[n] // 16) for n in sorted(demo)))


if __name__ == "__main__":
    main()
