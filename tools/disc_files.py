#!/usr/bin/env python3
"""List or extract files from the game's disc image (GameCube disc layout).

    python3 -I tools/disc_files.py ISO list [GLOB]
    python3 -I tools/disc_files.py ISO extract OUTDIR [GLOB]

The disc header holds the file system table (FST) offset at 0x424 and its
size at 0x428. Each FST entry is 12 bytes: a flag byte (1 = directory), a
24-bit offset into the name table, then the file's disc offset and length
(for a directory: the parent index and the index after its last entry).
The root entry's third word is the entry count; the name table follows the
entries. Extracted files are game data: keep them out of the repository
(put OUTDIR outside it, e.g. under /tmp).
"""
import fnmatch, os, struct, sys


def read_fst(f):
    f.seek(0x424)
    fst_off, fst_size = struct.unpack(">II", f.read(8))
    f.seek(fst_off)
    fst = f.read(fst_size)
    count = struct.unpack_from(">I", fst, 8)[0]
    names = fst[count * 12:]

    def name(i):
        off = struct.unpack_from(">I", fst, i * 12)[0] & 0xFFFFFF
        end = names.index(b"\0", off)
        return names[off:end].decode("shift_jis", "replace")

    files = []

    def walk(start, end, prefix):
        i = start
        while i < end:
            flags, a, b = struct.unpack_from(">III", fst, i * 12)
            n = prefix + name(i)
            if flags >> 24:
                walk(i + 1, b, n + "/")
                i = b
            else:
                files.append((n, a, b))
                i += 1

    walk(1, count, "")
    return files


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    iso, cmd = sys.argv[1], sys.argv[2]
    with open(iso, "rb") as f:
        files = read_fst(f)
        if cmd == "list":
            pat = sys.argv[3] if len(sys.argv) > 3 else "*"
            for n, off, size in files:
                if fnmatch.fnmatch(n, pat):
                    print("%08X %9d %s" % (off, size, n))
        elif cmd == "extract":
            out = sys.argv[3]
            pat = sys.argv[4] if len(sys.argv) > 4 else "*"
            for n, off, size in files:
                if not fnmatch.fnmatch(n, pat):
                    continue
                path = os.path.join(out, n)
                os.makedirs(os.path.dirname(path), exist_ok=True)
                f.seek(off)
                with open(path, "wb") as o:
                    o.write(f.read(size))
        else:
            sys.exit(__doc__)


if __name__ == "__main__":
    main()
