#!/usr/bin/env python3
"""Move the functions of a CW .o's .text into a declared order (fakematch).

Why: in some original TUs the out-of-line copies of inline and template
functions sit after every normal function, grouped differently from the
order GC/2.6 generates them in. The target's own extab shows the original
compiler generated them in our order (e.g. game/clEnemyHitPosture.cpp: the
eleven SteerPtr destructors' extab entries follow SteeringMgr_Init's, while
their code follows the deque members'), so no source arrangement of ours
reproduces the text order; docs/notes/msl_cpp.md, "Open", has the analysis.
This tool only moves whole functions; the bytes of each function are the
compiler's.

The order is declared per TU in tools/text_order.json:

  {
    "src/game/clEnemyHitPosture.cpp": ["DriveBehavior_HandleWpType", ...]
  }

Names are function symbols after the tools/extab_user_renames.json renames.
Functions of the object that the list does not name (weak copies the linker
drops because an earlier TU defines them) keep their relative order after
the listed ones. The TU is identified by every listed name being a function
of the object; objects without a declaration are never touched.

What is rewritten: .text, the value of every symbol in .text, the offsets of
the .text relocations, the addends of relocations against the .text section
symbol (jump tables, extabindex), and the displacement of any PC-relative
branch from one function to another that has no relocation.
"""
from __future__ import annotations

import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from reorder_extab import Elf, u32  # noqa: E402

ORDER_JSON = Path(__file__).resolve().parent / "text_order.json"

STT_FUNC = 2
STT_SECTION = 3
SHT_RELA = 4


def reorder(path: Path, order: list[str]) -> bool:
    elf = Elf(path.read_bytes())
    texts = [s for s in elf.secs if s["name"] == ".text" and s["type"] == 1]
    if len(texts) != 1:
        return False
    text = texts[0]
    ti = text["i"]
    syms = elf.symbols()
    funcs = sorted(
        (s for s in syms if s["shndx"] == ti and (s["info"] & 0xF) == STT_FUNC and s["size"]),
        key=lambda s: s["value"],
    )
    names = {s["name"] for s in funcs}
    if not set(order) <= names:
        return False

    # Blocks: each function plus any padding up to the next one.
    blocks = []
    for k, s in enumerate(funcs):
        end = funcs[k + 1]["value"] if k + 1 < len(funcs) else text["size"]
        blocks.append({"name": s["name"], "start": s["value"], "end": end})
    if blocks[0]["start"] != 0:
        sys.exit(f"{path}: .text does not start with a function")

    rank = {n: k for k, n in enumerate(order)}
    rest = [b for b in blocks if b["name"] not in rank]
    new_blocks = sorted((b for b in blocks if b["name"] in rank), key=lambda b: rank[b["name"]]) + rest

    pos = 0
    for b in new_blocks:
        if (b["end"] - b["start"]) % 4:
            sys.exit(f"{path}: {b['name']} is not a multiple of 4 bytes")
        b["new"] = pos
        pos += b["end"] - b["start"]
    assert pos == text["size"]

    def block_of(off: int):
        for b in blocks:
            if b["start"] <= off < b["end"] or (off == b["end"] == text["size"] and b is blocks[-1]):
                return b
        sys.exit(f"{path}: .text offset {off:#x} is outside every function")

    def remap(off: int) -> int:
        b = block_of(off)
        return off - b["start"] + b["new"]

    old = text["data"]
    new = bytearray(len(old))
    for b in new_blocks:
        new[b["new"]:b["new"] + b["end"] - b["start"]] = old[b["start"]:b["end"]]

    # Relocations.
    text_relocs = set()
    for rs in elf.secs:
        if rs["type"] != SHT_RELA:
            continue
        data = bytearray(rs["data"])
        entries = []
        for i in range(0, len(data), 12):
            off, info, addend = struct.unpack_from(">IIi", data, i)
            sym = syms[info >> 8]
            if sym["shndx"] == ti and (sym["info"] & 0xF) == STT_SECTION:
                addend = remap(addend)
            if rs["info"] == ti:
                text_relocs.add(off)
                off = remap(off)
            entries.append((off, info, addend))
        if rs["info"] == ti:
            entries.sort(key=lambda e: e[0])
        rs["data"] = b"".join(struct.pack(">IIi", *e) for e in entries)

    # Unrelocated PC-relative branches that leave their function.
    for b in blocks:
        for off in range(b["start"], b["end"], 4):
            if off in text_relocs:
                continue
            ins = u32(old, off)
            op = ins >> 26
            if op == 18 and not ins & 2:          # b / bl
                disp = ins & 0x03FFFFFC
                if disp & 0x02000000:
                    disp -= 0x04000000
                mask = 0x03FFFFFC
            elif op == 16 and not ins & 2:        # bc
                disp = ins & 0xFFFC
                if disp & 0x8000:
                    disp -= 0x10000
                mask = 0xFFFC
            else:
                continue
            target = off + disp
            if b["start"] <= target < b["end"]:
                continue
            if not 0 <= target < text["size"]:
                sys.exit(f"{path}: branch at {off:#x} leaves .text without a relocation")
            nd = remap(target) - remap(off)
            noff = remap(off)
            struct.pack_into(">I", new, noff, (ins & ~mask & 0xFFFFFFFF) | (nd & mask))
    text["data"] = bytes(new)

    # Symbols in .text.
    st = elf.symtab()
    sdata = bytearray(st["data"])
    for s in syms:
        if s["shndx"] == ti and (s["info"] & 0xF) != STT_SECTION:
            struct.pack_into(">I", sdata, s["idx"] * 16 + 4, remap(s["value"]))
    st["data"] = bytes(sdata)

    path.write_bytes(elf.rewrite())
    return True


def main() -> int:
    if len(sys.argv) != 2:
        sys.exit("usage: reorder_text.py <object.o>")
    path = Path(sys.argv[1])
    if not ORDER_JSON.is_file():
        return 0
    for _src, order in json.loads(ORDER_JSON.read_text(encoding="utf-8")).items():
        if reorder(path, order):
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
