#!/usr/bin/env python3
"""Post-process a CW-built .o so manual extab/extabindex emissions land where
dtk expects them.

Two steps via llvm-objcopy:

1. Section rename:
     .extab_user      -> extab
     .extabindex_user -> extabindex
   mwcceppc reserves the bare names extab/extabindex and rejects
   __declspec(section "extab"). Emitting into ".extab_user" sidesteps the
   compiler check; renaming here merges the user entries into mwldeppc's
   default extab/extabindex output sections.

2. Symbol redefine (per-TU mapping):
   dtk dol split regenerates symbols.txt on every build and writes the
   anonymous local extab/extabindex symbols it observes in the target as
   `@etb_<addr>` / `@eti_<addr>` (scope:local hidden). dtk's dol diff then
   asserts these symbols exist at those addresses. C source can't declare
   identifiers starting with `@`, so we rename our user-side named symbols
   into the @-prefixed names llvm-objcopy expects.

   Mappings are read from a sibling json file `tools/extab_user_renames.json`
   (one entry per TU). Format:
     {
       "src/game/BootDispatcher.cpp": {
         "extab_dtor_8002F910":          "@etb_80005858",
         ...
         "extabindex_fn_8002F640":       "@eti_8001F490",
         ...
       }
     }
   The TU is identified by `.file` (-MMD or the first STT_FILE symbol);
   we fall back to scanning all rename keys against the object's local
   symbols if `.file` is missing.

   The compiler's own entries (@N) need no mapping: they are named from the
   split target object, paired by function (target_exception_names).

Idempotent: if no .extab_user/.extabindex_user sections are present and no
mapped symbols match, this is a no-op.
"""
from __future__ import annotations

import json
import shutil
import struct
import subprocess
import sys
from pathlib import Path

LLVM_OBJCOPY_CANDIDATES = [
    "llvm-objcopy",
    r"C:\Program Files\LLVM\bin\llvm-objcopy.exe",
]

RENAMES_JSON = Path(__file__).resolve().parent / "extab_user_renames.json"


def find_llvm_objcopy() -> str:
    for c in LLVM_OBJCOPY_CANDIDATES:
        if shutil.which(c) or Path(c).is_file():
            return c
    sys.exit(
        "llvm-objcopy not found. Install LLVM (provides llvm-objcopy.exe) or "
        "add a candidate path to tools/postprocess_extab_user.py."
    )


def load_tu_renames(obj: Path) -> dict[str, str]:
    """Collect rename pairs for the TU that produced `obj`.

    Keys in tools.extab_user_renames.json are `src/...` source paths
    (.c/.cpp). The object path is build/<ver>/src/.../<name>.o, so the TU
    key is derived by stripping everything up to and including "src" and
    trying both source extensions.

    The special `_shared` key holds renames that apply to every TU
    (e.g. `__nw__FUl` -> Alloc, the operator-new mapping used by all
    C++ TUs). It is always merged in.

    Passing only shared + this TU's pairs (instead of a flat map of
    every TU) keeps the llvm-objcopy argv below the Windows
    CreateProcess limit (WinError 206) now that the rename table has
    ~900 entries.
    """
    if not RENAMES_JSON.is_file():
        return {}
    data = json.loads(RENAMES_JSON.read_text(encoding="utf-8"))
    renames: dict[str, str] = {}
    shared = data.get("_shared")
    if isinstance(shared, dict):
        renames.update(shared)
    parts = obj.parts
    if "src" not in parts:
        return renames
    rel = Path(*parts[parts.index("src") + 1 :]).with_suffix("")
    for ext in (".c", ".cpp"):
        key = "src/" + rel.as_posix() + ext
        mapping = data.get(key)
        if isinstance(mapping, dict):
            renames.update(mapping)
    return renames



def make_undefined(obj: Path, names: list[str]) -> None:
    """Turn the named defined symbols into undefined globals. A data section
    left with no defined symbols is emptied (size 0), and one whose remaining
    objects all end before the undefined ones is cut back to them, so the
    object no longer contributes those bytes to the link."""
    d = bytearray(obj.read_bytes())
    shoff = struct.unpack_from(">I", d, 0x20)[0]
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", d, 0x2E)
    secs = [list(struct.unpack_from(">10I", d, shoff + i * shentsize)) for i in range(shnum)]
    symtab = next(s for s in secs if s[1] == 2)
    strtab = secs[symtab[6]]

    def sname(off: int) -> str:
        base = strtab[4]
        return d[base + off:d.index(b"\0", base + off)].decode()

    touched = {}
    for i in range(symtab[5] // 16):
        off = symtab[4] + i * 16
        st_name, st_value, _, st_info, st_other, shndx = struct.unpack_from(">IIIBBH", d, off)
        if st_name and sname(st_name) in names and shndx != 0:
            touched[shndx] = min(touched.get(shndx, st_value), st_value)
            struct.pack_into(">IIIBBH", d, off, st_name, 0, 0, (1 << 4) | 0, st_other, 0)
    for idx, first in touched.items():
        end = 0
        for i in range(symtab[5] // 16):
            _, value, size, st_info, _, shndx = struct.unpack_from(">IIIBBH", d, symtab[4] + i * 16)
            if shndx == idx and (st_info & 0xF) != 3:  # ignore the STT_SECTION symbol
                end = max(end, value + size)
        # A section left with no defined symbols is emptied; one whose other
        # objects all end before the first undefined one is cut back to
        # there, so the extern objects' bytes at its tail leave the link.
        if end <= first:
            struct.pack_into(">I", d, shoff + idx * shentsize + 0x14, end)
    obj.write_bytes(d)


def mw_symbol_attributes(elf, renames):
    """Read CodeWarrior linker attributes, keyed independently of ELF symbol order."""
    from collections import defaultdict

    comment = next(section for section in elf.secs if section["name"] == ".comment")
    records = defaultdict(set)
    for symbol in elf.symbols():
        key = mw_symbol_key(elf, symbol, renames)
        offset = 0x2C + symbol["idx"] * 8
        records[key].add(comment["data"][offset:offset + 8])
    return records


def mw_symbol_key(elf, symbol, renames):
    section = symbol["shndx"]
    if 0 < section < len(elf.secs):
        section = elf.secs[section]["name"]
        section = {".extab_user": "extab", ".extabindex_user": "extabindex"}.get(section, section)
    name = renames.get(symbol["name"], symbol["name"])
    if name.startswith(("extern:", "active:", "global:")):
        name = name.split(":", 1)[1]
    return name, section, symbol["value"], symbol["size"], symbol["info"] & 15


def restore_mw_symbol_attributes(obj, records):
    from reorder_extab import Elf

    data = bytearray(obj.read_bytes())
    elf = Elf(data)
    comment = next(section for section in elf.secs if section["name"] == ".comment")
    for symbol in elf.symbols():
        values = records.get(mw_symbol_key(elf, symbol, {}))
        if not values or len(values) != 1:
            continue
        value = next(iter(values))
        offset = comment["off"] + 0x2C + symbol["idx"] * 8
        if len(value) == 8 and offset + 8 <= comment["off"] + comment["size"]:
            data[offset:offset + 8] = value
    obj.write_bytes(data)


def exception_table_names(elf, renames=None) -> dict[str, list[tuple[str, str]]]:
    """Function name -> its (extabindex symbol, extab symbol) pairs."""
    from reorder_extab import parse_relas

    renames = renames or {}
    syms = elf.symbols()
    at: dict[tuple[int, int], str] = {}
    for s in syms:
        if s["name"] and (s["info"] & 15) in (0, 1, 2):
            at.setdefault((s["shndx"], s["value"]), s["name"])

    def target(reloc) -> str:
        s = syms[reloc["info"] >> 8]
        if s["name"] and (s["info"] & 15) != 3 and reloc["addend"] == 0:
            return s["name"]
        return at.get((s["shndx"], s["value"] + reloc["addend"]), "")

    out: dict[str, list[tuple[str, str]]] = {}
    for rs in elf.secs:
        if rs["type"] != 4 or elf.secs[rs["info"]]["name"] not in ("extabindex", ".extabindex_user"):
            continue
        rows: dict[int, dict[int, str]] = {}
        for r in parse_relas(rs):
            rows.setdefault(r["off"] // 12, {})[r["off"] % 12] = target(r)
        for row, cells in sorted(rows.items()):
            fn = cells.get(0, "")
            name = renames.get(fn, fn)
            if name:
                out.setdefault(name, []).append((at.get((rs["info"], row * 12), ""), cells.get(8, "")))
    return out


def target_exception_names(obj: Path, elf, renames) -> dict[str, str]:
    """The compiler's @N exception table symbols -> the target's names.

    dtk calls them @etb_<address> and @eti_<address> in the split object
    (build/<version>/obj/...); the two sides are paired by function name.
    Only objdiff's data comparison reads these names, the link does not.
    """
    from reorder_extab import Elf

    parts = list(obj.parts)
    if "src" not in parts:
        return {}
    parts[parts.index("src")] = "obj"
    split = Path(*parts)
    if not split.is_file():
        return {}
    theirs = exception_table_names(Elf(split.read_bytes()))
    names: dict[str, str] = {}
    for fn, pairs in exception_table_names(elf, renames).items():
        for mine, wanted in zip(pairs, theirs.get(fn, ())):
            for a, b in zip(mine, wanted):
                if a.startswith("@") and b.startswith(("@etb_", "@eti_")) and b not in names.values():
                    names.setdefault(a, b)
    return names


def force_active(obj: Path, names: list[str]) -> None:
    """Set MWCC's force_active flag (0x08 at +5 of the 8-byte per-symbol
    record in .comment, see docs/comment_section.md) on the named symbols, so
    mwld keeps an object nothing references (e.g. the string literals of a
    never-called static function, which is itself dead-stripped)."""
    d = bytearray(obj.read_bytes())
    shoff, = struct.unpack_from(">I", d, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", d, 0x2E)
    secs = [struct.unpack_from(">IIIIIIIIII", d, shoff + i * shentsize) for i in range(shnum)]
    shstr = secs[shstrndx][4]
    def secname(sec):
        o = shstr + sec[0]
        return bytes(d[o:d.index(b"\0", o)]).decode()
    comment = next((x for x in secs if secname(x) == ".comment"), None)
    symtab = next((x for x in secs if x[1] == 2), None)
    if comment is None or symtab is None:
        sys.exit(f"{obj}: active: rename needs .symtab and .comment")
    strtab = secs[symtab[6]][4]
    left = set(names)
    for i in range(symtab[5] // 16):
        st_name, = struct.unpack_from(">I", d, symtab[4] + i * 16)
        o = strtab + st_name
        name = bytes(d[o:d.index(b"\0", o)]).decode()
        if name in left:
            left.discard(name)
            d[comment[4] + 0x2C + i * 8 + 5] |= 0x08
    if left:
        sys.exit(f"{obj}: active: symbols not found: {sorted(left)}")
    obj.write_bytes(d)


def main() -> int:
    if len(sys.argv) != 2:
        sys.exit("usage: postprocess_extab_user.py <object.o>")
    obj = Path(sys.argv[1])
    if not obj.is_file():
        sys.exit(f"file not found: {obj}")

    objcopy = find_llvm_objcopy()
    cmd: list[str] = [
        objcopy,
        "--rename-section=.extab_user=extab",
        "--rename-section=.extabindex_user=extabindex",
    ]
    renames = load_tu_renames(obj)
    externs: list[str] = []
    actives: list[str] = []
    # objcopy can reorder the symbol table, and .comment holds the linker's
    # per-symbol attributes (alignment, weak, force_active) by symbol index:
    # read them by name here, write them back below.
    from reorder_extab import Elf
    elf = Elf(obj.read_bytes())
    plain = {src: dst.split(":", 1)[1] if dst.startswith(("extern:", "active:", "global:")) else dst
             for src, dst in renames.items()}
    renames = {**target_exception_names(obj, elf, plain), **renames}
    records = None
    if any(section["name"] == ".comment" for section in elf.secs):
        records = mw_symbol_attributes(elf, renames)
    for src, dst in renames.items():
        # "active:<name>" renames a TU-local object and sets its force_active
        # flag: the target keeps it although nothing references it.
        if dst.startswith("active:"):
            dst = dst[len("active:"):]
            actives.append(dst)
        # "extern:<name>" renames a TU-local object (e.g. an RTTI type-name
        # string) and turns it into an undefined reference: the target keeps
        # that object in another TU's section.
        # The object is undefined under its own name before the rename, so
        # an explicit definition of <name> in the same TU stays defined.
        if dst.startswith("extern:"):
            dst = dst[len("extern:"):]
            externs.append(src)
            cmd.append(f"--redefine-sym={src}={dst}")
            continue
        # "global:<name>" also gives the renamed symbol global binding, for
        # a TU-local object (e.g. a pooled string literal) that another
        # split TU references by name.
        if dst.startswith("global:"):
            dst = dst[len("global:"):]
            cmd.append(f"--globalize-symbol={src}")
        cmd.append(f"--redefine-sym={src}={dst}")
    cmd.append(str(obj))
    # Windows CreateProcess caps the command line at 32767 chars (WinError
    # 206). Merged TUs (e.g. game/voice/RaceVoice.c, ~1300 renames) exceed
    # it, so pass the options through an llvm response file there.
    rsp = None
    if sys.platform == "win32" and sum(len(a) + 3 for a in cmd) > 30000:
        rsp = obj.with_name(obj.name + ".objcopy.rsp")
        rsp.write_text("\n".join(cmd[1:]) + "\n", encoding="utf-8")
        cmd = [cmd[0], f"@{rsp}"]
    if externs:
        make_undefined(obj, externs)
    try:
        subprocess.check_call(cmd)
    finally:
        if rsp is not None:
            rsp.unlink(missing_ok=True)
    if records is not None:
        restore_mw_symbol_attributes(obj, records)
    if actives:
        force_active(obj, actives)
    # Fakematch: functions moved into a declared .text order (tools/text_order.json,
    # tools/reorder_text.py). Runs before reorder_extab so the extab entries are
    # keyed by the final function names.
    subprocess.check_call([
        sys.executable,
        str(Path(__file__).resolve().parent / "reorder_text.py"),
        str(obj),
    ])
    # Fakematch: data objects moved into a declared order (tools/data_order.json,
    # tools/reorder_data.py).
    subprocess.check_call([
        sys.executable,
        str(Path(__file__).resolve().parent / "reorder_data.py"),
        str(obj),
    ])
    # Mixed auto/manual extab TUs: consolidate entries into fn-address order
    # (no-op for single-pair or already-sorted objects). See
    # tools/reorder_extab.py and docs/archive/large_tu_cpp_conversion.md Phase 1.
    subprocess.check_call([
        sys.executable,
        str(Path(__file__).resolve().parent / "reorder_extab.py"),
        str(obj),
    ])
    return 0


if __name__ == "__main__":
    sys.exit(main())
