# Source restoration numbers

Written 2026-11-12, checked against the tools 2026-12-23. The Pages site has two pages:

| Page | Says | Made by |
| --- | --- | --- |
| [index.html](https://naari3.github.io/mkgp2-decomp/) "Matching" | the compiled bytes are the original ones | `tools/gen_progress_page.py` from `report.json` |
| [restoration.html](https://naari3.github.io/mkgp2-decomp/restoration.html) "Source restoration" | how far the sources are from the form the game was written in | `tools/gen_restoration_page.py` from `tools/restoration.py` |

The matched percentage does not move when a hand-written vtable becomes a
class, a struct gets one definition or a function gets a name. The second
page is where that work shows.

```
python3 tools/restoration.py              # table, about 5 s, no build needed
python3 tools/restoration.py --json       # everything, with one row per vtable
python3 tools/restoration.py --summary    # the flat numbers of one history row
python3 tools/gen_restoration_page.py --out-dir site   # the page alone
```

## What is counted

Everything is read from tracked files (`src/game`, `include/game`,
`config/GNLJ82/symbols.txt` and `splits.txt`, `tools/extab_user_renames.json`)
plus the RTTI of the original program (`tools/rtti_classes.py`: main.dol, or
the committed `docs/notes/rtti_classes.tsv` when there is no dol).

| Number | History key | How |
| --- | --- | --- |
| Vtables emitted by the compiler | `vt_real` / `vt_total` | One row per vtable the RTTI names. **hand** when the table sits in a data-only unit (`src/game/autodata`), in no unit, or is an initialised array in a normal unit (`Foo_vtable[] = {`, `__vt__3Foo[] = {`). Otherwise the compiler emits it from a class definition: **real**. |
| ... with the original name | `vt_named` | A real table whose `__vt__` name in `extab_user_renames.json` (or whose symbol) carries the class name the RTTI record gives. The rest are real classes under an invented name. |
| Type names with one definition | `type_names`, `type_dup_names`, `type_extra_copies` | `struct` / `union` / `class` definitions at file scope; a name defined in more than one file is a duplicate. Same rule as `tools/port_readiness.py`. |
| Members without a name | `unk_members` | Member declarations called `unk_10`, `unk10`, `field_0x10`, in every tracked source and header (SDK, MSL and libc headers too: 22 of the 33 on 12-23). |
| Initialised data by owner | `data_in_tu`, `data_typed`, `data_unk`, `data_no_c`, `data_total` | Bytes of `.rodata/.data/.sdata/.sdata2` objects: in the unit that uses them, in a data-only unit with a type, in a data-only unit as `unk`, or in no unit. |
| Symbols with a name | `fn_named` / `fn_total`, `dsym_named` / `dsym_total` | symbols.txt names that are not `fn_`, `lbl_`, `..._80xxxxxx` and the like. |
| Members named by their offset | `offset_members`, `offset_members_check` | `tools/name_census.py`: members called `x10`, `flag18`, `word88`, `value20`, `b2B`, `_1C` and the like (the `unk_` / `field_` ones are `unk_members`). `_check` is the game ones with no comment that nothing reads them or that their meaning is not known; SDK and middleware ones are counted in the total only, except members a public decompilation names the same (`be1..be4` of vi). Since 2026-12-30. |
| Placeholder argument names | `placeholder_args`, `placeholder_args_check` | `tools/name_census.py`: arguments called `a`, `b`, `v`, `arg`, `p1`, `val` ... in function definitions and declarations. `_check` leaves out the SDK and middleware (their own names) and what a rule explains; the total leaves out library names a public decompilation gives the same (`tools/sdk_names_checked.txt`, written by `tools/sdk_names_compare.py`): colours (`r, g, b, a`), sizes and texture coordinates (`w, h`, `u, v`), `m` for a matrix, a callback's `void *`, the last argument of a setter, two equal things (`Distance(a, b)`, `p0, p1, p2`), a type's initial (`PathEntry *e`), a constructor's argument stored in its member. Since 2026-12-30. |
| Accesses by byte offset | `offset_accesses` | `*(T *)((char *)p + 0x10)` written out, and uses of the per-file macros that wrap it (`F(o)`, `P(o)`). Same patterns as mkgp2-pc `port/tools/pointer_width_census.py`. |
| Units named by address | `units_addr_named` / `units`, `units_data_only` | Source files whose name holds an address (`anon_80209FA4.cpp`); data-only units are counted apart. |
| Inline-asm functions | `asm_fns`, `asm_with_c`, `asm_thunks` | Functions that are inline asm in the default build and should become C (`tools/scan_asm_fns.py`: `.c`, `.cpp`, `.inc`, also `asm int Class::Method()`), how many have a C body under `NON_MATCHING`, and the two-instruction thunks counted apart. |
| Original asm | `asm_original`, `asm_blocks_original`, `asm_blocks` | Asm that is asm in the original sources too is **not** work that is left: every asm function and `asm { }` block in a unit under a path of `tools/original_asm.json` (`unit_prefixes`: dolphin, init, TRK, Runtime, MSL, musyx, sysdolphin, thp), plus single `functions`; `not_original` takes one back out. The pages show these apart ("original asm"). `asm_blocks` is the `asm { }` blocks everywhere else. |
| Marked fakematches | `fm_marks`, `fm_files` | Comments that contain the word `fakematch` (any case), one per comment, in all of `src/` and `include/` (libraries too). A run of `//` lines is one comment; "not a fakematch" is skipped. The rule that every fakematch carries such a comment is `docs/matching_rules.md` section 3, so an unmarked one is not counted: mark it. The page also sorts them by keyword (permuter, pragma, uncalled function, ...); that split is approximate. |
| Units reordered after compiling | `fm_reorder_units`, `fm_reorder_text_fns`, `fm_reorder_data_syms`, `extab_order_units` | Units listed in `tools/text_order.json` (`reorder_text.py`) and `tools/data_order.json` (`reorder_data.py`; all four removed 12-27, 077e71947, so the count is 0; counted again as soon as a file exists), with the number of functions / data symbols they name. `tools/extab_order.json` is counted apart and is not called a fakematch. |
| Code-generation pragmas | `codegen_pragmas` | `#pragma opt_*`, `scheduling`, `peephole`, `optimization_level`, `optimize_for_size`, `ppc_unroll_*` lines in `src/game` and `include/game`, without the `reset` lines. |
| Units still NonMatching | `nm_units` | `Object(NonMatching, ...)` in `configure.py`. |

The index page shows the "matched, but not yet the original source" numbers
(fakematches, reordered units, inline asm, hand-written vtables, NonMatching
units, pragmas) as a second row of cards under Overall, each with its change
over the last 7 days of history.

Two of these go the "wrong" way while code is still being turned into C:
byte-offset accesses and unnamed members appear when an asm function becomes
C. They only fall once that has stopped.

Pointer-to-integer casts are not here: counting them needs clang over every
file (mkgp2-pc `pointer_width_census.py`, about 10 minutes).

## Merging duplicate types

Most names still counted in `type_dup_names` are views that differ on purpose,
because the code only matches with them:

- a constructor declared with other parameter types (`clNormal3D(const char *, unsigned char)`
  against the real `FPCci`), or an opaque `char pad[N]` view next to the full layout;
- signedness or `volatile` on one member (`ScopedTimer::m_slot`, `SpriteHandle::posMode`);
- a destructor declared in one unit and implicit in another. A per-unit switch in the
  shared header covers this case: `SCOPEDTIMER_OUTOFLINE_DTOR`, `WARPZONE_INSERT_UNIT`.

Including a fuller header can change units that never touch the new members:
`ResCtrl.h` brings inline code with float literals, so giving `CSParts.h` the
full `clCSAnim` (with its `ResCtrl res`) moved `.sdata2` constants in 11 units and
was reverted. After a header change, touch every unit that includes it (the
build has no header dependencies) and snapshot all of them with
`tools/at_label_remap.py` before the edit.

## Merging float pool groups by hand

`tools/hand_merge.py` covers pieces with equal flags and no
`tools/extab_user_renames.json` entries. Lane 2's merges of 12-03/04
(RivalRun, clPCGrass + Float_Abs, clMrrDisp2 + clMrrItem,
ItemObjectManager) needed more:

- Under `-inline deferred` MWCC emits the functions in reverse source order,
  so the merged file starts with the piece at the highest address. A small
  function defined before its caller then gets inlined; keep it out of line
  with `#pragma push` / `dont_inline on` / `pop` (Float_Abs).
- A flag that only one piece needs goes in a push/pop around that piece
  (`use_lmw_stmw on`); a compiler version can sometimes be raised first and
  checked alone (clMrrDisp2 builds byte-identical under GC/2.6).
- When a C part and a C++ part both see a tag (clNormal3D), declare the C++
  header first under `#pragma cplusplus on` / `reset`, so the C headers find
  it already defined.
- Rename blocks: `tools/merge_renames.py` (base, compile, at) rebuilds the
  merged block; extab labels are matched per function, so weak inline copies
  the merged TU adds do not shift them.

Groups that stayed split, with the reason, are in docs/notes/open_work_history.md
(the logs moved out of docs/open_work.md on 12-23).

## History

CI keeps one JSON line per main commit in `history/GNLJ82_restoration.jsonl`
on the `progress-data` branch, next to the matching history (build.yml,
"Update progress history"):

```
python3 tools/restoration.py append   --history F --sha SHA --ts ISO
python3 tools/restoration.py backfill --history F --ref SHA --limit 40
```

`backfill` adds one row per past day that the file has no row for (the last
first-parent commit of the day, UTC). It checks those commits out into a
temporary worktree and measures them with today's tools, so the whole past is
counted by one rule; rows it made carry `"backfilled": true`. Every row
carries `"v"`, the `SCHEMA` number of `tools/restoration.py`; a day whose rows
are all older than today's `SCHEMA` is measured again. So when a number is
added, raise `SCHEMA` and the next runs fill it in for the past (40 days per
run). If a counting rule changes, delete the file on `progress-data` and the
next runs rebuild it day by day. The page charts the last row of each day and starts after the
last pause longer than 30 days.

## Adding a number

1. Count it in `tools/restoration.py` (`collect`), give it a key in `summary` and raise `SCHEMA`.
2. Add a `SERIES` row (chart) or a tile in `tools/gen_restoration_page.py`.
3. Add a row to the table above.
