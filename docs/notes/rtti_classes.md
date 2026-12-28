# The original classes, from RTTI

Written 2026-11-10 for "turn hand-written vtables into real classes"
(mkgp2-pc `docs/port/cxx_abi_decision.md`).

The game was built with `-RTTI on`, so main.dol still says what its
polymorphic classes are called and what they derive from. For every such
class MWCC leaves:

| object | layout | where |
| --- | --- | --- |
| record | `{ const char *name; void *baseList; }` (base list 0 without bases) | `.sdata` (8 bytes) |
| base list | `{ record, offset }` per ancestor, then `0` | `.data`, just before the vtable |
| vtable | `{ record, offset to top, slot 0, slot 1, ... }` | `.data` |

A class with two bases has its secondary tables right after the primary one
in the same object (`{ record, -offset, slots }`). Pure virtual slots are 0.
A class defined entirely in a header gets one table per unit that needs it
(for example `clJobRunner`, 8 copies).

`python3 tools/rtti_classes.py` reads all of it (from `orig/.../main.dol`, or
from the committed `docs/notes/rtti_classes.tsv` when there is no dol) and
prints one row per vtable: real class name, ancestors, the symbol the table
has today, the unit its data is in, the functions in its slots.
`--class clScreenEffect` shows one class with its slots; `--tsv` regenerates
the table.

Numbers on 2026-11-10: **416 vtables, 388 class names**, 353 of the tables
written by hand in `src/game/autodata`. Only 62 symbols carry the real class
name: `__vt__9clRnkDisp` is `clRnkDisp : clCDispInterface`,
`__vt__14clScreenEffect` is `clScreenEffect :
teSingleton<clScreenEffect>`. The sources use 445 invented class names for
these (`tools/extab_user_renames.json`, `__vt__` rows). The common ancestors
are `clYTaskInterface` (47 classes), `clSceneInterface` (35), `clJobRunner`
(30), `clMapEffectParts` (26), `clMnTaskInterface` (26).

`tools/port_readiness.py` reports "Vtables written out by hand as data" and
"Vtables whose symbol carries the real class name" from the same data.

## Turning one hand-written vtable into a real class: clScreenEffect

Done 2026-11-10 (`src/game/TransitionEffect.cpp`), main.dol unchanged. It took
about 35 minutes and 22 compiles, most of them spent finding the rules below;
with the rules known the next class of this shape should be much quicker.

What the RTTI table said: `__vt__14clScreenEffect` is the vtable of
`clScreenEffect : teSingleton<clScreenEffect>`, its only slot is the
destructor `TransitionEffect_Dtor`, which was a unit of its own in front of
`TransitionEffect.cpp`; the weak table of the template base sits after that
unit's jump tables, and the two class-name strings sit just before its
`"warp.dat"` literal.

Steps:

1. Merge the destructor's unit into the unit that follows it (splits.txt,
   configure.py, extab_user_renames.json).
2. Take the class data out of the data-only units with
   `python3 tools/autodata_carve.py SEC LO HI` (base list + vtable, the weak
   base vtable, the two RTTI records in `.sdata`, the name strings in
   `.rodata`) and add the ranges to the unit. String literals that follow
   the names up to the next 8-byte boundary have to come along, written as
   literals in the code.
3. Write the classes: `template <class T> struct teSingleton { teSingleton();
   virtual ~teSingleton(); }`, `class clScreenEffect : public
   teSingleton<clScreenEffect>` with its members as member objects, an inline
   constructor and `virtual ~clScreenEffect();` defined in the unit.
4. Flags: `-RTTI on -rostr -inline deferred,auto`.
5. Renames for `__dt__`, `__vt__`, `__RTTI__` and the `@N` data labels, then
   `python3 tools/extab_renumber.py <unit> --write`.

Rules found on the way (GC/1.3.2):

- **Data order tells the mode.** Without `-inline deferred` the compiler emits
  vtables, base lists and RTTI names at the very end of the unit, after all
  jump tables, in every compiler version. With it they come first. A base
  list and vtable in front of the unit's jump tables therefore means
  deferred code generation (the same sign as matching_rules section 6).
- **Deferred means reverse source order** for ordinary functions, and an
  inline function that is needed out of line (here: member destructors named
  in exception tables) is emitted right after the function that first needs
  it. Explicit instantiation, defining the destructors out of class, or an
  earlier unused user of them does not move them.
- In the target those ten destructors are the last functions of the unit, in
  destruction order. The only arrangement found that gives this is to make
  them ordinary functions at the top of the file (explicit specializations,
  marked fakematch) and let `-inline deferred,auto` inline them into
  `~clScreenEffect`. `auto` then also wants to inline a large function into
  its caller; `#pragma dont_inline on` around that callee stops it.
- `delete p` of a class with a destructor has its own null check;
  `if (p != 0) delete p` adds a second one (4 bytes).
- Under `-RTTI on` the unit owns the RTTI records of every class it emits,
  and the linker keeps one copy of a weak table per unit that needs it.

### Second class: clMenuInput (4 minutes, 2 compiles)

(12-28: the file is the end of CardCreate_Page.cpp and is joined to it; what
follows describes it while it stood alone.)
`src/game/clMenuInput.cpp` replaces four one-function units and the first
function of a fifth. Differences from clScreenEffect:

- **Not deferred.** The data order is weak base vtable, base list, vtable,
  and the functions are in source order with the weak base destructor last,
  which is what the compiler does without `-inline deferred`. So the mode is
  per unit; read it from the data order before starting.
- `OpenFullServiceMenu` had a hand-written exception table to imitate an
  allocation that is freed when the constructor throws. As
  `new ServiceMenu(-1)` the compiler writes that table itself.
- Where the unit ends: the weak destructor of `teSingleton<X>` is the last
  function of X's file (slot 0 of the `teSingleton<X>` vtable in
  `rtti_classes.py`), so the file runs from X's own destructor to there.
  For the ten singleton classes this gives 1 to 5 of today's units each.

### Third class: clLineManager (about 50 minutes, 30 compiles)

`src/game/clLineManager.cpp` replaces `CourseData_LoadPathTable.cpp` (the
constructor), `CourseData_Lookup.c` and two data-only units. Deferred mode
again (data order base list, vtable, weak base vtable). New rules:

- **Under deferred mode the file does not start at the class destructor.**
  The constructor sits before it in the binary, so it is later in the
  source; look at the function before the destructor too.
- **String literals are pooled in the order the functions are generated**,
  i.e. from the last function of the source backwards, and inside one
  function in the order of the generated code. Static `const char x[]`
  arrays come before the RTTI name strings, literals after them, so the
  place of the class-name strings in `.rodata` tells which of the two the
  original used.
- **A function the linker dropped can still be seen in the pool.** The
  target has "line %08x" and the member-count text before the two load
  messages, although the constructor uses them after. No arrangement of the
  inline loaders gives that (ten tried: helper first or last, member or
  static, in-class body, default arguments, locals, `-str` flags). A member
  function nobody calls, defined after the constructor, does: it is
  generated first, puts its literals first, and mwld strips its code and
  exception table. 12-24: that function is SetupLines itself, an ordinary
  (not `inline`) member defined last; `-inline auto` still inlines every
  call, and the guessed `PrintLines` is gone.
- **Exception table order is not function order.** The target has the weak
  base destructor's entry right after the constructor's (where the compiler
  generates an inline destructor the constructor needs) while its code is
  last. The explicit specialization gives the code order;
  `tools/extab_order.json` declares the table order.
- **The unit's `.data` must start where the original file's did.** The
  class data starts at 0x80419DA4, not 8-aligned, because the built-in path
  table (0x7C4C bytes) of the same file comes first. The table moved into
  the unit (`include/game/clLineManager_kp_castle_short_line.inc`).
- `-rostr` literals replaced the named format arrays and the separate
  "create line manager" unit.

### Fourth class: clDrawManager (about 15 minutes, 3 compiles)

`src/game/clDrawManager.cpp` replaces five units (`clDrawMan.cpp`, the
destructor, two array-element destructors, the node constructors) and
`include/game/clDrawMan_private.h`, which already had the class almost
written. Went straight through with the rules above:

- The data order (base list, vtable, weak base vtable) was again the
  deferred one; the same source without `-inline deferred` gives weak base
  vtable first, also when the destructor is the first function. **So far:
  base vtable first = not deferred, base list first = deferred.**
- Deferred, so the source is in reverse address order, the destructor last.
- The element destructors and constructors (`DrawNode`, `DrawBucket`) are
  plain out-of-line definitions; `delete[]` of a class with a destructor is
  the `__destroy_new_array` call the old C file spelled by hand.
- The weak `ScopedTimer` destructor lands in the middle of the object and
  the linker drops it, as before.
- **Solved 2026-12-02** (no order tables): teSingleton from
  `game/types/teSingleton.h` (inline virtual destructor, `ms_instance`
  renamed to g_drawManager) under `-sym on`, and clDrawManager's constructor
  as an ordinary out-of-line definition between GetOrCreate and the
  DrawBucket constructor. It is generated right before GetOrCreate, its
  cleanup names ~teSingleton (generated next, where the target has it), and
  it is inlined into GetOrCreate and dead-stripped. Its extab entry is
  dropped at link but takes the first two padding slots, so extab_padding
  repeats `C6 02` four times.
- Same in TransitionEffect.cpp ("clScreenEffect", solved 2026-12-02): the
  member holder templates in `game/TransitionEffectMembers.h`, the
  constructor out of line between Tick and the destructor; its cleanup
  flushes every member destructor and the base one in destruction order
  right after ~clScreenEffect. The Fade/Iris/Shake/Flash/Quad parts have an
  empty inline destructor (that is what gives `delete p` the null test the
  target has). The dead constructor shifted raw .text offsets, which made
  tools/postprocess_sdata2.py rename a literal by raw offset; it now matches
  relocs in a function the target has by function-relative position only.

### Fifth: clTPLLoad / clTPLexp (parked, then landed 2026-12-01)

First try (parked after 75 minutes): code, vtables, RTTI and strings matched
as one deferred unit, but mwld put the constructor's exception table entry 4
bytes late. Draft and every test: `docs/wip/real_classes/clTPLLoad.md`.

Landed 2026-12-01 as `src/game/clTPLLoad.cpp` (replaces fn_801F6860.cpp,
PaletteBufferCtor.cpp, dtor_801F6B44.cpp). What changed: the class data was
first carved into the unit's own ranges (.rodata 803BED98..803BEDB0, .data
804E54F0..804E5518, .sdata 806D0090..806D00A0) and every compiler symbol got
a plain rename (`@27/@28/@29`, `__vt__`, `__RTTI__`, ctor/dtors) instead of
the old `extern:`/`global:` round trips. With no globalization step the ctor's
extab symbol keeps its 4-byte .comment alignment, so the 4-byte shift is gone
(the r9_c5 mechanism below), and the unit no longer needs `EXTAB_ALIGN4_TUS`.
The second (unused) constructor of the draft was dropped.
Two rules from it that hold in general:

- MWCC puts the vtable pointer where the first virtual function is
  declared, so declare the virtual destructor before the data members of a
  class without bases (also what other ABIs expect).
- A member that the constructor stores before it stores the class's own
  vtable pointer belongs to the base class.

### Rules for every converted class

- **Check with clang before landing**; compiling off MWCC is the point.
  `clang -target i686-pc-linux-gnu -fsyntax-only -nostdinc -x c++
  -std=gnu++98` with the include paths and `-include mwcc_compat.h` of
  mkgp2-pc `port/tools/compile_census.py`. First catch: an explicit
  specialization has to be declared before the class that uses it
  (`template <> teSingleton<X>::~teSingleton();` ahead of `class X`), the
  definition can stay where the order needs it.
- **Base class tail padding** (from the port, mkgp2-pc
  `docs/port/cxx_classes.md`): the Itanium ABI puts the first members of a
  derived class into the tail padding of a non-POD base, MWCC does not. A
  base whose last member leaves padding (a `char` after an `int`, say) must
  spell the padding as a member (`unsigned char pad[3];`), as clScreenEffect
  does with `align[2]`, so both compilers lay the derived class out alike.

### Working notes for whoever converts the next ones

Order of work that avoided rework in the five tries:

1. `python3 tools/rtti_classes.py --class NAME` for the class and each base;
   list the units between the first and the last function of the file.
   Skip, for now, a class with a slot function in a NonMatching unit (the
   build links the original object there, so nothing is verified) and a
   file whose units need different compiler versions unless the odd piece
   compiles the same under the others' version (clPlaneHitManager: its
   GC/1.3.2 destructor did; clItemBoxManager: all five units, GC/2.7 and
   GC/1.3.2 ones included, match under GC/2.0). Try every unit under each
   version and one flag set before giving up.
2. Write the merged unit, remove the old ones from `configure.py` and
   `splits.txt`. Edit only the `Object(...)` line of your unit: a `sed`
   over flag strings twice changed other units' lines. Check with
   `git diff configure.py`.
3. `python3 tools/autodata_carve.py SEC LO HI` for the vtables, base lists,
   RTTI records and name strings, **before** adding those ranges to the new
   unit in `splits.txt`. When another commit has retyped the same data unit
   in between, redo the carve on the new version instead of merging by hand.
4. `tools/extab_user_renames.json`: one block per unit, edited as text
   (never `json.dump`: duplicate keys). Mangled names of the class
   (`__dt__13clDrawManagerFv`, `__vt__...`, `__RTTI__...`; the number is the
   length of the name, templates count whole, e.g.
   `28teSingleton<13clDrawManager>`) map to the symbols.txt names. Drop all
   `@N` keys of the old units, build the object, read the new `@N` of the
   strings and base list with `objdump -t`, add them, then
   `python3 tools/extab_renumber.py <src> --write`.
5. Compare the object's symbol order (`nm -n`) with the target before
   linking; a link takes minutes, a compile seconds. Text order, `.data`
   order, `.rodata` order and extab order are four separate things to get
   right, in that order of difficulty.
6. `rm -f build/GNLJ82/main.dol && ninja` must print `main.dol: OK` and the
   function count must not drop; `tools/nonmatching_check.py`; clang check;
   regenerate `docs/notes/rtti_classes.tsv` (`rtti_classes.py --tsv`); one
   line in matching_rules.md section 0 and one board note per landing.

Things that are easy to get wrong:

- `main.dol: OK` only checks units marked `Matching` in configure.py. For
  a `NonMatching` unit the original object is linked, whatever the source
  says. clScreenEffect landed that way; linked from source its exception
  table order was wrong. Flip the unit to `Matching` for the check, or
  leave the class alone until the unit matches.

- A weak table of a header-only base (`clMapEffectParts`, the interface
  classes) is emitted by every unit that needs it and the linker keeps one
  copy per unit in this binary, so the same class has several vtable rows
  in the tsv. Each belongs to the unit whose data it sits in; do not try to
  merge them into one.
- A function that is in the object but not in the target (weak
  `ScopedTimer` destructor, an uncalled member) is fine as long as mwld
  drops it; check the linked addresses, not the object size.
- The unit's first `.data` object must be where the original file's was.
  If the vtable is not 8-aligned, data of the same file precedes it and has
  to move into the unit too.
- Other units that name the vtable symbol (`extern void *X_vtable[]`,
  stores of the vptr by hand in constructors written as C) keep linking,
  because the symbol name is kept by the rename; converting those
  constructors is part of the same class and should go in the same unit.
- A 4-byte shift that starts in extab: usually an `extern:`/`global:`
  rename on a symbol in that unit turning the extab symbol's .comment
  alignment into 8 (r9_c5 below). Carve the data into the unit and use plain
  renames; that fixed clTPLLoad.

What this says about the other 345: each needs the unit that holds the
class's first non-inline virtual function to own the class data, which often
means merging units first, and the constructors and destructors written as
real ones. That is matching-grade work per class, helped by the table but
not mechanical.

## r1_c8_20261111
Source: Codex worker r1_c8_20261111 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

Added working-note paragraph on vtable symbol sizes including inter-unit alignment, lens successful size correction and camera following-unit alignment blocker.

## r2_c11_20261111
Source: Codex worker r2_c11_20261111 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

clMRAirShip converted in game/objview/clMRAirShip.cpp: four source units merged, deferred reverse definitions, canonical clMapEffectParts base, compiler RTTI and vtable 80495BBC, SHA-1 unchanged. A Vec3f snapshot uses copy initialization before declaring its delta local to preserve the original integer copy and stack layout; assigning the same POD later in C++ instead emitted scalar FP loads/stores. Assertion helpers use literals so strings pool after compiler RTTI names. No new general compiler rule was traced.

## r2_c17_20261111
Source: Codex worker r2_c17_20261111 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

clRBSatellite is a small deferred clMapEffectParts descendant: ctor, dtor, Update definitions in reverse target order emit all owned text/data/RTTI exactly. Its vtable symbol included four bytes of inter-unit alignment; correct size is 0x18. (n3, 2026-12-01: this note was written by a worker whose code never reached main; the conversion landed then as src/game/objview/clRBSatellite.cpp, replacing objview/fn_8018E37C.c, fn_8018E4B4.c and fn_8018E510.cpp, and the __ct__13clRBSatelliteFP8HSD_JObj entry of the ctor-bridge list in configure.py is gone. The assert text "!(jobj->flags & JOBJ_USE_QUATERNION)" has to be a literal of the unit: left in an autodata file of its own it moved to the next 8-byte boundary.)

## r3_c7_20261111
Source: Codex worker r3_c7_20261111 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

When expanding a converted TU backwards from an existing 4-aligned jump-table section to its 8-aligned class data, remove its obsolete DATA_ALIGN4_TUS opt-in. clMnCardT02 changed .data start 804EC044 -> 804EBFF0; retaining the override left the compiler vtable four bytes early despite 100% object comparisons. Restoring default MWLD alignment gave the exact DOL.

## r3_c20_20261111
Source: Codex worker r3_c20_20261111 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

clRsContinueTaskBT converted in game/BattleContinueScene.cpp using canonical clMnCardClasses.h bases, deferred reverse definitions and explicit VHolder<Panel> dtor specialization; compiler vtable 804EF054, base lists, RTTI and name pool exact, clang OK, main.dol SHA1 unchanged. No new compiler rule found.

## r3_c21_20261111
Source: Codex worker r3_c21_20261111 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

clStartNum/clStartGo: deferred reverse function definitions plus -inline deferred,noauto preserve the out-of-line clStartGo constructor (auto would inline it into the factory). Existing reorder_extab declarations match the complete function-name set exactly; preserve the legacy weak-base-destructor bridge when renaming the real base class, otherwise the reorder silently does not apply. Six owned sections and all 15 functions match; full DOL SHA-1 unchanged.

## r4_c2_20261111
Source: Codex worker r4_c2_20261111 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

clCSSceneCardBrowse converted in game/SceneList_80157EA8.cpp, merging game/Scene_8015B698.cpp. Deferred reverse definitions and direct member Update/Draw preserve 13 native functions; compiler vtable 8049003C, base list, RTTI/name pool exact. Uncalled marked diagnostic member preserves the final clCSPartsInerface pooled string, following clLineManager precedent. Canonical clSceneInterface explicitly spells its three tail-padding bytes. Clang OK; coordinator full DOL SHA-1 unchanged. No new general compiler rule traced.

## r4_c17_20261111
Source: Codex worker r4_c17_20261111 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

clResultType01 (HudResultFlow.cpp) is a deferred multiple-inheritance case. A public clSceneInterface ancestor and a private 8-byte polymorphic list-owner base reproduce its primary/secondary table layout without adding a list-owner RTTI record. Inherited clResultInterface ctor/dtor/Update/Draw can stay external under per-TU bridges. Reverse definitions emit all six functions, including the secondary destructor thunk, exactly; existing EH ordering remains valid. Remove the old DATA_ALIGN4_TUS opt-in when expanding the jump-table-only range backwards to 8-aligned class data. These are object/full-link observations, not a compiler-source trace.

## r6_c12_20261111
Source: Codex worker r6_c12_20261111 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

clTitleDisp2 converted in game/TitleNameHudUpdate.cpp: five code units merged, canonical clCDispInterface base unchanged, deferred/noauto reverse definitions and compiler RTTI/vtable 804F202C. Eight functions/2252 bytes and all six owned sections 100%; clang OK and full DOL SHA-1 unchanged. Removed obsolete DATA_ALIGN4_TUS entry when extending the jump-table range backward to 8-aligned class data. This follows existing clMnCardT02/clResultType01 rules; no new compiler rule.

## r6_c29_20261111
Source: Codex worker r6_c29_20261111 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

r6_c29 yes/no family observation: shared interleaved RTTI lists require family-level data ownership, but keeping the public service tail as a separate TU avoids deferred/auto factory inlining without new function pragmas. Compiler RTTI may need global: bridges when a retained external-view tail references legacy aliases. The original force_active autodata pool included eleven otherwise unreferenced real format/helper-name strings; an approved uncalled pool-order member emits them, and existing active: data renames preserve their retention. All six owned sections, 40 linked functions and DOL SHA-1 verified exact. These are object/full-link observations, not a compiler-source trace.

## r7_c4_20261111
Source: Codex worker r7_c4_20261111 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

clCallback/clShadow: preserve the standalone base destructor TU separately from the derived shadow TU, because the binary has two distinct clCallback RTTI/name copies. clShadow data starts with a base list, so its methods use deferred generation/reverse definitions while clCallback remains nondeferred. Vtable size 0x14 included four alignment bytes; actual clShadow table is 0x10. Both real-class TUs and all 7 functions match, clang OK, full DOL SHA1 unchanged. Observations follow existing rules, not a new compiler-source trace.

## r7_c9_20261111
Source: Codex worker r7_c9_20261111 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

nsEffectSpeed::clActionMueScale/clAction/clActionSpeedScale converted together in game/EffectSpeedAction_SpeedScale_Dtor.cpp (four code TUs merged). Deferred reverse definitions retain all 14 functions / 1968 B. Declaring MueScale::Reset first and SpeedScale::Process first chooses vtable keys whose generation reproduces MueScale/base/SpeedScale data order; RTTI names and sdata then match too. Last vtable symbol size corrected 0x18 -> 0x14, excluding 4-byte inter-unit alignment. All six owned sections, clang, 25 linked symbol addresses and full DOL SHA-1 verified. This is an object/full-link observation, not a compiler-source trace.

## r7_c11_20261111
Source: Codex worker r7_c11_20261111 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

clGameSingle converted in game/RaceScene_RenderPass (now `clGameSingle::Draw`).cpp, merging FrameUpdate/Dtor/Init. Deferred reverse definitions plus compiler RTTI/vtable and pooled literal strings preserve all four native methods and seven owned sections at 100%; clang OK and full DOL SHA-1 unchanged. Split the old compound string-pool symbol into actual literal boundaries to eliminate R_PPC_NONE pseudo-relocation mismatches (existing matching_rules section 5 rule). No new compiler rule discovered.

## r7_c13_20261111
Source: Codex worker r7_c13_20261111 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

clSeqEnding/clStageSelect/clTitle share one nondeferred TU: ordinary address-order definitions preserve all 12 functions, and the compiler emits class data SeqEnding/StageSelect/Title in reverse at the end. Base-list-first alone cannot distinguish deferred mode when the external canonical base emits no weak vtable in the TU. Deferred reverse definitions matched text but reversed all class data; all-inline deferred recovered data but moved methods after factories. Keep debug-label strings external here so compiler RTTI names alone occupy 80328D90..80328DB8. Existing #align4 .sdata2 directive handles short clTitle name at 806D4F34. Object/full-link observations, not a traced general compiler rule. Full DOL exact.

## r7_c18_20261111
Source: Codex worker r7_c18_20261111 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

clCGameDemoRB converted in game/ChallengeDemoUra.cpp with canonical clCGameDemo/clJobRunner, deferred,noauto reverse definitions and -rostr. Existing bridges remained valid. Four functions/2348 B and all six owned sections exact, clang OK, full DOL SHA-1 unchanged. No new compiler rule.

## r7_c20_20261111
Source: Codex worker r7_c20_20261111 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

clCSKartModel converted in game/KartPreview.c (now `game/KPPlayerKart.cpp`) without merging PreviewModel.c: inline base dtor plus external base Draw preserves the existing base table, while global: on the compiler-emitted base RTTI lets the untouched table reference it. Deferred reverse definitions and pooled ctor literals retain text/string order. All 12 methods and six sections 100%; DATA_ALIGN4_WEAK_TUS for 8048EACC start, clang OK, full DOL SHA-1 unchanged. Uses existing rules; no new compiler-source rule.

## r7_c24_20261111
Source: Codex worker r7_c24_20261111 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

Added the requested working-note paragraph tracing the raw/processed symbol-index and .comment misassociation caused by unnecessary global: bridges. Does not claim every previous parked gap has the same cause. This docs edit follows the explicit real-class-lane new-rule instruction.

## r7_c22_20261111
Source: Codex worker r7_c22_20261111 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

Added object/link observation on shared TA/Ghost RTTI-name pooling via approved uncalled diagnostic member; not a compiler-source trace.

## r7_c44_20261111
Source: Codex worker r7_c44_20261111 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

clEnemyFace/clEFace3D converted in EnemyFace_exact2.cpp + EnemyFace_nm4.cpp: four assigned EnemyFace units merged into exact2, deferred/noauto reverse definitions, canonical clCDispInterface unchanged. Existing extern: RTTI-name bridges retain names in the unassigned renderer pool; no need to absorb EnemyFace.cpp/exact5. Both vtables and owned RTTI/base-list compiler emitted; all ten functions/2960 B and five owned sections per TU 100%, clang OK, DOL SHA-1 exact. DATA_ALIGN4_TUS on nm4 preserves 804EE134. Existing-mechanism observation, no new compiler-source rule. (12-04: the two units are one file now, game/clEnemyFace.cpp; the destructor of clEFace3D comes first in the deferred source.)

## r7_c47_20261111
Source: Codex worker r7_c47_20261111 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

clMnCardRenew: if carving all ancestor names would leave an 8-aligned autodata tail at 803EF454, the existing extern: string rename mechanism can leave the ancestor names in autodata and carve only the derived name (803EF408..418). Tail 803EF418 is 8 aligned; compiler still emits all RTTI records/base lists and the derived vtable. DATA_ALIGN4_TUS only pins .data and does not fix a .rodata tail. All sections, ten functions and full DOL SHA-1 exact.

## r8_c9_20261112
Source: Codex worker r8_c9_20261112 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

clCGameDK can convert independently of CoinBase/DKCoin in the same code TU: keep nondeferred address-order definitions and the old Coin aliases, and own only .data 8048E318..34C / .sdata 806CF548..560. Approved uncalled PrintTypeNames pools the DK/JobRunner names at the original position; compiler RTTI reuses the literal strings. Exact pool symbol boundaries remove pseudo-relocation mismatches. All seven methods/EH/data and full source-linked DOL verified. Existing mechanisms, not a compiler-source rule.

## r8_c14_20261112
Source: Codex worker r8_c14_20261112 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

clCSSceneNextRace converted using existing mechanisms: own name pool at 80369684 needs #align4 .rodata in its bridge, while autodata tail 803696AC independently needs align4.txt. Own six sections and six functions 100%, exact linked addresses and full DOL SHA-1 verified. This is an object/link observation; no new compiler-source rule.

## r8_c11_20261112
Source: Codex worker r8_c11_20261112 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

r8_c11: clCSPartsPlatform converts in PodiumPose.c without merging the surrounding CSParts units. As already observed for r7_c13, base-list-first is not proof of deferred mode when the canonical base vtable is external: nondeferred ordinary source order preserves the existing eager PoseChar asm ctor. An approved marked uncalled diagnostic member pools RTTI names before ceremony/trpy/flower filenames. Split the existing 80360B81 padding+pointer-table symbol at 80360B84 and the resource filename pool at 80360C44/54/64; this removes synthetic R_PPC_NONE objdiff mismatches. Six sections, ten retained functions, clang and full source-linked SHA-1 exact. This is an application of existing rules and object/link evidence, not a new compiler-source trace.
Update 2026-12-22 (lane 3): the diagnostic member is gone. PodiumPose.c is built with `-inline deferred` and its functions stand in reverse text order; the RTTI names (made when the first member function is read) then come before the file names the constructor and Spawn pool, as in KartAlertPanel.cpp. Same object bytes, full DOL exact.

## r8_c16_20261112
Source: Codex worker r8_c16_20261112 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

r8_c16 observation: clKPCharaData_MKoopa and NokoPata can convert independently of their base table by leaving CoursePropCtor.cpp separate (RTTI off), merging append+MKoopa Update, and retaining NokoPata Update separately. Existing extern: bridges reuse the original base RTTI/name. DATA_ALIGN4_TUS dropped .comment and kept +32-byte duplicate pools; existing #align4 on .rodata,.data preserves symbol chunk information and gives an exact full DOL. This is an object/link observation, not a compiler-source rule.

## r8_c17_20261112
Source: Codex worker r8_c17_20261112 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

clMiyazaki uses the approved uncalled diagnostic member to emit its trailing labels. A TU already in DATA_ALIGN4_TUS must move to DATA_ALIGN4_WEAK_TUS when it needs MWLD dead stripping: the ordinary alignment hook removes .comment and therefore retains the otherwise unused diagnostic and EH. The keep-comment hook restored the original DOL. This follows the existing hooks, not a newly traced compiler rule.

## r8_c28_20261112
Source: Codex worker r8_c28_20261112 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

clRsCardT1 converts without merging the nondeferred setup and deferred transition TUs: declare Finish first so its existing definition in SceneRoleTransitions selects the vtable key owner, ahead of the continue-family data. Canonical shared class/header, existing extern ancestor bridges and DATA_ALIGN4_WEAK_TUS preserve 35 primary functions, owned sections, exact linked addresses and full DOL SHA-1. Existing-mechanism object/link observation, not a new compiler-source rule.

## r9_c4_20261112
Source: Codex worker r9_c4_20261112 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

RULE (GC/2.7, clAreaData family): vtable order follows the LIFO class-action queue, not class declaration or destructor-body order. CDecl_SetupClassLayout selects the first lexically declared non-inline, non-pure virtual as the key; CClass_MemberDef queues its class when that key is defined. Without a key, CClass_MakeStaticActionClass installs a lazy vtable callback, queued by CInline_ObjectAddrRef on the first generated address reference. CParser_NewClassAction prepends, and CParser_GlobalCleanup(TRUE) emits one class then drains inline exports before the next class. In a simple non-template class, CScope list insertion, CClass_BuildOVClassTree, vtable relocation-list construction and CInline_ObjectAddrRef reverse the lists in succession, so otherwise-unreferenced inline virtual copies follow their declaration order, independent of body-definition order. Probes: all keyed area classes emit Simple/Exact/base; making both Simple virtuals inline gives Exact/Simple/base; swapping only their definitions does not change Contains/dtor order, while declaring the inline dtor first gives dtor/Contains. The matching source keeps base Contains and Exact Contains as keys, makes Simple keyless with dtor declared before Contains, uses Vec3* throughout, and splits the already-matched clAttract tail at 80123F34 so its later key cannot precede the area actions. All 24 functions, EH and data remain 100%, and the source-linked DOL SHA-1 is unchanged.

## r9_c6_20261112
Source: Codex worker r9_c6_20261112 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

Nondeferred weak-copy exports are flushed by the normal CParser_ParseDeclaration default path even after ordinary function definitions. A single extern C or extern C++ declaration goes through CParser_ParseLinkageSpecification -> scandeclaratorlist and bypasses that cleanup; a brace linkage block does not. CInline_ObjectAddrRef pushes inline bodies onto a LIFO export list, drained after pending actions by CInline_GenerateDeferredFuncs. CInline_CheckDependencies can defer even a nondeferred enclosing constructor for implicit special-member generation. Explicit empty inline base construction, single-declaration C++ linkage on the two member definitions, ordinary final-factory cleanup, and a late inline list ctor reproduce the exact target order. See the directly appended working-note paragraph and pinned compiler-source citations.

## r9_c5_20261112
Source: Codex worker r9_c5_20261112 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

RULE (r9_c5, GC/1.3.2 verified; compiler-source model at pinned mweppc 919828d): vtable order is the class-action stack, not a universal base-first/deferred test. [CClass_MemberDef](https://github.com/doldecomp/mweppc/blob/919828d97d33d236da675824d43c5d57332afe74/src/compiler/frontend/CClass.c#L1940) queues a key-function class when its definition is parsed; [CParser_NewClassAction/GlobalCleanup](https://github.com/doldecomp/mweppc/blob/919828d97d33d236da675824d43c5d57332afe74/src/compiler/frontend/CParser.c#L3666) prepend/pop this stack, while inline-base vtables queue lazily through CInline_ObjectAddrRef callbacks. Ordinary deferred code uses a separate reverse-definition export list ([CInline_GenFunc/GenerateDeferredFuncs](https://github.com/doldecomp/mweppc/blob/919828d97d33d236da675824d43c5d57332afe74/src/compiler/frontend/CInline.c#L4375)). For DK/Coin, -inline deferred,noauto, ordinary methods in reverse target order, a non-inline DKCoin destructor and an inline CoinBase destructor give .data DK lists/vtable -> CoinBase weak vtable -> DKCoin list/vtable. The early weak destructor body is harmless because the existing strong native dtor_8012A5AC bridge remains separate and MWLD discards the copies. Names can be placed independently: the CRTTI dynamic_cast parser calls ConstructTypeInfoObject immediately, allocating the name before its recursive ancestor records/base lists. The approved marked uncalled CheckType member after icon positions seeds DK/JobRunner/clCGame names; explicit real log-string arrays then filenames follow; a second CheckType after filenames seeds CoinBase; DKCoin names/list arrive with its later class action. Reproduction: build/r9_c5_probe/order*.cpp separates declarations, key definitions and inline/deferred mode; Noko_probe.cpp has the right table order but wrong name pool; Noko_rtti_probe.cpp fixes pooling; Noko_members_probe.cpp removes the unnecessary local self and makes all seven native methods 100%. Final production owner is game/clCGameDK.cpp; all 14 touched-TU methods, owned EH/data and full source-linked DOL verified, SHA-1 ea30f3b1cd90b133ce9affa3ffe3bb26408e7e65. No new function pragma, table payload, or filler was used.

## r9_c5_20261112
Source: Codex worker r9_c5_20261112 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

r9_c5 metadata observation (existing r7_c24 mechanism, not a new compiler rule): the first full link had exact class/text addresses but extab grew 32 B. Raw ctor @730 had .comment symbol index 37/alignment 4; after extern: globalization/llvm-objcopy it was @etb_8000C484 at index 36 reading alignment 8 and linked at 8000C488 instead of 8000C484. Carving the genuine clCGame name .sdata2 806D7040..806D7048 into its owner and using a plain rename removes that needless global/undefined transition; processed ctor alignment returns to 4 and the final DOL is exact. Do not generalize this diagnosis to every old clTPLLoad park without its raw/processed-index evidence.

## r9_c5_20261112
Source: Codex worker r9_c5_20261112 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

r9_c5 RTTI inventory correction: 8048E3B4 is NOT a second clCGameCoinBase vtable. Its words are {806CF5B4,0,0}; the real clCGameKPCoin RTTI record at 806CF5BC is {80356FE0,8048E3B4}, so it is that derived class's base list. symbols.txt gives the latter record size 0xC (8-byte record plus four alignment bytes); tools/rtti_classes.py collect() only accepts z==8, misses clCGameKPCoin and consequently mislabels its base list as a zero-slot CoinBase table. Actual KPCoin vtable is 8048E3C0. No tool, symbol-size or unassigned KPCoin range was edited. This removes the packet's supposed second-CoinBase-table/asm dependency; the sole actual CoinBase table 8048E34C is now compiler emitted.

### clCSSceneEnding and the ending tasks (GC/2.6)

The ending scene owns the read-only pool at 0x803682B0..0x80368D80.
With deferred inline generation, reverse-address definitions put the 23
functions in link order. The class names for clCSSceneEnding and
clSceneInterface come first in the RTTI portion of the pool. The three
resource names in the staff-roll constructor and the factory's diagnostic
follow them. The final four names belong to the task classes, including
the nested clCSSceneEnding::clTaskInterface.

The compiler emits the four base lists and five vtables at
0x804909C8..0x80490A70 and six RTTI records at 0x806CF8D8..0x806CF908.
The next read-only data starts with the popup animation table, referenced
directly by resultscene_nm1. Defining this table before its users keeps it
in .rodata at 0x80368D80. A definition after its users puts it in .data.
The ending object's exception table at 0x8000F644 needs four-byte
alignment. The existing EXTAB_ALIGN4_TUS rule restores its linked address.

### clGameBattle and clGameWorld (GC/1.3.2, 2026-12-01, landed)

`src/game/clGameBattle.cpp` replaces `VSMode_FrameUpdate (now `clGameBattle::Update`).c` (a `_pN`
patchwork of four C/C++ parts) and `BtMode_BaseDtor.c`; it owns `.text`
0x8009E0D4..0x800A06D0, `.rodata` 80320960..80321178, `.data`
8040E728..8040E780 and the two records at `.sdata` 806CF150..806CF160
(carved out of `autodata/sdata_806CF008.c`, the tail is
`autodata/sdata_806CF160.c`, placed behind the unit in `splits.txt`).

| class | table | slots |
| --- | --- | --- |
| clGameWorld (keyless, pure Update/Draw) | 0x8040E76C (weak, the copy mwld keeps) | `__dt__11clGameWorldFv`, 0, 0 |
| clGameBattle : clGameWorld (key = dtor) | 0x8040E734 | `BtMode_Dtor`, `VSMode_FrameUpdate` (Update), `RaceScene_RenderFrame` (Draw) |

What the data said: the pool starts with "clGameBattle", "clGameWorld",
then the strings of Update, the dtor, VSMode_Init and the ctor in address
order; `.data` is the clGameBattle base list + table, VSMode_Init's jump
table, then the clGameWorld table; the weak base destructor is the last
function. That is the deferred shape with a keyless base (as clCoinDisp).
It went through with: `-Cpp_exceptions on -RTTI on -rostr -inline
deferred`, the four definitions in reverse address order, the 255-word
parameter table and the four zero `VsVec`s (80320D5C..80320D8C, formerly
the tail of the table) as explicit consts in front, and every string a
literal in place (the code used `pool + offset` from the table before).

- The constructor now is real C++. The old note said the C++ form loads
  the pool base at the wrong place; with literals in place it matches.
- Update needs `#define self ((char *)this)`: a local `char *self = this`
  moves `this` from r15 to r18. The destructor keeps a local `BtModeView`
  view and matches.
- Draw is still `RaceScene_RenderFrame` in its own unit (0x8009DD64, same
  original TU, lower address) and is renamed in; merging it is open.
- `RaceScene_RenderPass (now `clGameSingle::Draw`).cpp` and `TaMode_FrameUpdate.cpp` still declare a
  one-slot clGameWorld of their own; their weak copies are dropped.

### clCSSceneAttract and its pages (GC/2.6, 2026-12-01, landed)

`Scene_8014E0C4.cpp` (0x8014D540..0x80157940) is the attract scene and its
pages, all real classes now. The unit owns `.data` 8048F178..80490030 and
`.sdata` 806CF828..806CF8B8 (`data_8048FE08.c` and `sdata_806CF828.c`
removed); flags `-Cpp_exceptions on -RTTI on -inline deferred -rostr`.

| class | vtable | ctor | slots (dtor, Release, Update, Draw, IsDone) |
| --- | --- | --- | --- |
| clCSSceneAttract : clSceneInterface | 0x8048FD98 (keyed) | 0x8014D540 (mode, arg), 0x8014F3D8 () | F2DC, F5A8, E804, E618 (4 slots) |
| clCSSceneAttract::clTaskInterface | 0x8048FF80 (keyless) | inline | 77D4, 781C, 77D0, 77C4, 77C8 |
| clCSPartsTitle | 0x8048FE14 | inline | 2968, 2930, F164, 2A00, 29EC |
| clCSPartsRanking | 0x8048FE3C | inline | 2B64, 2B2C, 2C00, 3518, 3504 |
| clCSPartsNamco | 0x8048FE64 | inline | 35CC, 3594, 3668, 376C, 3758 |
| clCSPartsNintendo | 0x8048FE8C | inline | 3A74, 3A3C, 3AFC, 3C00, 3BEC |
| clCSPartsSales | 0x8048FED8 | 0x8014E118 | 3F08, 3ED0, 4304, 53AC, 5398 |
| clCSPartsKart : clItemBoxResponder | 0x8048FF20 | inline | 571C, 56A0 |
| clCSPartsExplain | 0x8048FF3C | 0x8014D88C | 5774, 573C, 58CC, 6FD4, 6FC0 |
| clCSPartsNamcam | 0x8048FF64 | inline | 7278, 7240, 7378, 76EC, 76D8 |
| clCSPartsNamcam2 | 0x8048FFC0 (keyed) | 0x8014FC40 | F6F4, F81C, F8FC, F854, F6E0 |
| clCSPartsRogo2 | 0x8048FFE8 (keyed) | 0x801500F4 | FE10, FEC4, 0004, FEFC, FE08 |
| clCSPartsSales2 | 0x80490010 (keyed) | 0x80151F08 | 092C, 0BE4, 1234, 0C1C, 0924 |

How it matches:

- **The pages are keyless.** Their virtuals are defined `inline` (only
  `clCSPartsTitle::Update`, 0x8014F164, is a normal member). In deferred mode
  a keyless class is queued when the generated code first references it and
  the queue runs last-in first-out after one class (clCSSceneAttract) and all
  normal functions; each class action emits the base list, vtable, RTTI name
  and then generates the class's inline members. That one rule gives the
  `.data` order, the `.sdata` type_info order, the pool order (the literals of
  clCSPartsRanking::Draw, "TIME ATTACK RANKING", sit after its name) and the
  text order of the page members. Within a class our members come out in
  vtable order and the target has Release, dtor, Update, IsDone, Draw;
  `tools/text_order.json` (removed 12-27: no unit needs reordering after compiling, 077e71947) lists the whole unit, which also moves
  clTaskInterface's members and 0x80157820/50/C8 back after the pages (the
  "four exports land early" problem of the earlier attempt).
- **Code under the class actions uses the end-of-file pragma state.** One
  thing broke: clCSPartsSales::Update's inlined `aPos = ...` became a call to
  a weak `PairPos::operator=`; copying the two floats by hand fixes it.
- **Members through a view.** A member reading the object through
  `#define self ((View *)this)` does not match here (it keeps `this+52` in a
  register); a local `View *self = (View *)this;` matches everywhere except
  clCSPartsSales/Explain/Sales2 Update and Draw (one `mr` scheduled after the
  first load), which needed their real members: their field lists are now the
  old view structs' (`CourseScene`, `CoursePanel`, `RaceScene`) and the
  bodies use `this->`.
- **IsDone returns `unsigned char`** (the target truncates with `rlwinm`;
  `bool` gives `srwi`).
- **Weak tables.** The unit also emits weak tables for clMenuInput (with
  teSingleton<clMenuInput>) and clACamera (with clCamera's RTTI), which mwld
  drops and zero-fills in place; only the local type_info of the bases and
  the base lists survive, as in the target. clMenuInput's come
  between clCSPartsSales and clCSPartsNintendo, which the plain
  `delete g_pInputState` of the constructors gives (2026-12-27; the
  `DropMenuInput(0)` helper used before is gone).
- **NamCamTexture's destructor is inline and empty**: the target's
  constructors name the out-of-line copy 0x80080330 in their unwind actions
  but the page destructors never call it.
- **Rodata.** The `.inc` objects from 0x80367518 on are the string pool:
  they are `#define`d literals now, and the RTTI names come from the
  compiler. clCSSceneAttract_DebugPrint's debug overlay uses its literals instead of the
  section base plus offsets.
- `tools/extab_order.json` gains the extab entries of the dropped weak
  functions at its end.

### clCSPartsGetTitle and clCSSceneGetTitle (GC/2.6, 2026-12-01)

`game/resultscene/resultscene_nm1.cpp` was a non-deferred file in address
order with invented class names (`ResultSub`, `ResultSceneA`) and both
tables in data-only units. What the data said, and what reproduced it:

- **Two keyed classes with a jump table between their tables mean deferred
  mode.** `.data` is Parts base lists and vtable, the jump table of
  `clCSPartsGetTitle::Update`, then the Scene base list and vtable. Class
  actions only run at the end of the file (`CParser_GlobalCleanup(TRUE)`,
  CParser.c): it pops ONE class, then generates every deferred function,
  then pops the next class. So the class whose key function is defined last
  in the source comes first, all code (and its jump tables) second, the
  other classes after. Without `-inline deferred` the functions are already
  generated when the actions run and the jump table comes first.
- The file therefore is `-inline deferred,noauto` with every definition in
  reverse address order. `noauto` because with `auto` three functions
  inline more than the target does. The old `#pragma defer_codegen on` at
  the end of the file was the visible trace of this.
- The two buffer destructors are inlined into `~ChoicePanel` and still
  emitted after it, so they are ordinary definitions in front of it with
  `#pragma auto_inline on` around the two of them only (marked in the
  source). Declared inline they would be emitted after the constructor,
  which needs them first.
- **RTTI name order shows whether a base table was emitted here.** Names
  are pooled derived class first, then its ancestors (Parts, YTask, CTask).
  For the scene the target has `clSceneInterface` before
  `clCSSceneGetTitle`: the base had its own (weak) table in this unit,
  emitted lazily when the factory's code first names it, which is before
  the derived class's action. `clSceneInterface` has no key function in the
  original (its three slots are pure, the one table in the binary has null
  slots). `#define CLSCENEINTERFACE_WEAK_TABLE` before including
  `game/types/clSceneInterface.h` declares it that way; the weak table lands
  between the jump table and the scene's base list in the object and mwld
  drops it in favour of the first copy (`__vt__16clSceneInterface`). Units converted
  earlier keep the keyed declaration and are unchanged.
- `Draw` and `Finish` of the task were C functions over a second view
  struct (`ResultScreen`); they are members now and the view is gone.
- Removing two anonymous `typedef struct` from a shared header shifts every
  `@N` of the other units that include it (here `resultscene.cpp`, by 2):
  shift its non-extab `@N` keys by hand, then `tools/extab_renumber.py`.
- `tools/extab_order.json` lists function names after renames. Renaming a
  class changes those names (`__dt__9ResultTopFv` became `__dt__16clYTaskInterfaceFv`) and
  the declared order then silently does not apply: check that
  `reorder_extab: applied declared order` is printed for the unit.

### clYokome (GC/2.6, 2026-12-01)

`game/anon_80209FA4.cpp` already had the class (as `JobRunnerMode`) but kept
the compiler's table away with a dummy first virtual `_key2()` and wrote the
table as an array with the RTTI pointer in it. With `clJobRunner.h` as the
base, `-RTTI on -rostr` and the array removed, the compiler emits exactly
the base list, table, two records and two names.

- The class data sat in the middle of three data-only units, so each was
  cut in two (`tools/autodata_carve.py`) and the second halves moved BEHIND
  the unit in `splits.txt`: a unit's sections must come in link order in
  every section, and the carve tool puts both halves in front.
- **The carve tool drops a whole object when the range ends inside it.**
  The name "clJobRunner" was the first member of a pool struct that also
  held the three format strings of `Draw`; they went with it and had to be
  written back into the second half (`rodata_803C2DA8`). Read what the tool
  prints.
- Not done: `Draw` still reads its format strings through the
  `lbl_803C2840` anchor (`JobRodata`). The anchor is the start of the
  original file's `.rodata` (a 255-float table used by code in front of
  this unit), so the real file is larger than this unit; literals in place
  will only work after that merge.

### clCoinDisp and the first clCDispInterface table (GC/2.6, 2026-12-01)

`game/anon_8021550C.cpp` (was `CountdownHud : CountBase`, each with a dummy
key virtual) now also holds `game/dtor_8021617C.c`. Read off the data:
`.data` is clCoinDisp base list and table, the jump table of `Update`, then
the clCDispInterface table; the base destructor is the last function.

- That is the deferred shape with a KEYLESS base: the keyed class is popped
  first, the deferred functions follow (jump table), and the base table is
  only queued when generated code first names it, so it comes last, and its
  out-of-line destructor (needed by the table) after all other code.
- clCDispInterface in the original has three pure slots after the
  destructor and everything inline. `#define CLCDISPINTERFACE_WEAK_TABLE`
  before `game/types/clCDispInterface.h` declares that. This unit is the
  first in link order that emits the weak table and the weak destructor,
  so mwld keeps its copies: `__vt__16clCDispInterface` and `__dt__16clCDispInterfaceFv` are the
  compiler's now, not a C file and an array.
- Went through on the first compile with: definitions reversed,
  `-inline deferred,noauto -RTTI on -rostr`, the position table as a
  `static const` array in front (parse-time data comes before the names).
- The member at +4 of clCDispInterface is called `id` in the shared header
  but every derived class uses it as a countdown set by slot 3
  (`Start(n)`: `id = n + 1`). Renaming it is open.

### clMrrDisp2 (GC/1.3.2, 2026-12-01)

`game/clMrrDisp2.cpp` (the rival faces over the course bar) replaces six
units: `fn_80242DEC.c` and `fn_80242E04.c` (slots 3 and 2, written as C over
a `SelectionSlots` view), `fn_80242E80.cpp` (slot 1), `clMrrDisp2_CalcCenter (now `clMrrDisp2::CalcCenter`).cpp`
(`calcCenter`, named by its own error string), `clMrrDisp2_UpdateFaces (now `clMrrDisp2::UpdateFaces`).cpp`, and
`clMrrDisp2_SetPath (now `clMrrDisp2::SetPath`).cpp`, which already emitted clMrrFace and clMrrCaution. The
three private headers (`RivalMarkerPrivate.h`, `SelectionSlotsPrivate.h`,
`ItemListHudPrivate.h`) were four views of the same object and are gone;
`ItemListHud : HudPart` with its dummy `_keyH` slot is the class now.

- Read off the data: `.rodata` is the face offset table (a defined array,
  parse-time data first), then the names clMrrDisp2, clCDispInterface, the
  calcCenter message, clMrrFace, clMrrCaution. Derived name before its base
  and the message between the two groups is the deferred shape: the unit
  already was `-inline deferred,noauto`, so the merged file only needed the
  new functions appended in reverse address order.
- Flags that differed between the merged units are per function now:
  `#pragma fp_contract off` around `clMrrDisp2_UpdateFaces` (now `clMrrDisp2::UpdateFaces`), `#pragma use_lmw_stmw off`
  from `clMrrDisp2_CalcCenter` (now `clMrrDisp2::CalcCenter`) to the end. Under deferred generation the pragma state
  of each definition is kept.
- The leaf `Start` has no exception table entry in the target and gets none
  from the compiler either; `extab_renumber.py` mapped the 12 entries.
- Linked on the first build, main.dol OK, 7601 functions as before.

### clDNFlash and a dynamically initialized const table (GC/2.6, 2026-12-01)

`game/clDNFlash.cpp` replaces `DNFlash.cpp`, `DNFlash_nm1.cpp`,
`DNFlash_tail.cpp`, `DNFlashInit.c` (the static initializer) and
`DNFlashBounds.c` (its two helpers), plus `autodata/data_804EE008.c`.

- Shape: `.rodata` has the tables, then the names clDNFlash,
  clMapEffectParts, then the four literals of the destructor and the
  constructor: deferred, reverse address order, `-inline deferred,noauto`.
- The class had a dummy `_key()` AND an `Enable(int)` it never overrides
  (slot 3 is `clMapEffectParts::Enable`, fn_8016A26C). Removing only
  `_key` made `Enable` the key function and still no table was emitted;
  both had to go. Units that use clMapEffectParts need
  `"Enable__16clMapEffectPartsFi": "fn_8016A26C"` in their renames.
- **A static initializer with weak helpers after it is a dynamically
  initialized table.** `__sinit_clDNFlash_cpp` (in `.ctors`) stored only x and z of
  two `Vec3f[4]` in `.data`, through `fn_80228F98` (min) and `fn_80228F80`
  (max) that sit after it. The original is
  `const Vec3f lo[4] = { { Min(a.x, b.x), 0.0f, Min(a.z, b.z) }, ... }`
  with a non-inline template `Min` / `Max`: MWCC keeps the constant parts
  in `.data` and stores only the dynamic ones in `__sinit_<file>_cpp`.
- The table must be `const`. Non-const, `Check` reorders a byte store
  (`inside = 0`) after the table loads because they may alias; that was the
  only byte difference of the first link.
- Template instances are emitted after the deferred functions in REVERSE
  order of first use: `Min<int>` (used by `Spawn`) before the initializer,
  `Max<float>` before `Min<float>` although the initializer calls `Min`
  first. No explicit specialization was needed.

### clDNBress (GC/2.6, 2026-12-01)

`game/clDNBress.cpp` replaces the nine `DNBress*.cpp` units,
`autodata/rodata_803C6ED0.c` and `autodata/sdata_806D0540.c`; same flags and
shape as clDNFlash (`-inline deferred,noauto`, reverse address order, no
`Enable` declaration in the derived class).

- **The TU's `.rodata` starts 37 KB earlier than its own tables.** The
  constructor loads the section base 0x803C6ED0 (`addis +1` and negative
  offsets) to reach its file names and strings, so everything from
  0x803C6ED0 is this TU: the dinosaur and start gate animation data
  (`src/game/clDNBress_anim.inc`, the former autodata text inside
  `extern "C" {}`), then `DNA_dino_e.dat` / `DNA_dino_er.dat` and their file
  list, the start gate list, the tables, the two names and the five literals.
  The objects the constructor reaches off the base are `static`; the ones
  other units or code name directly are `extern const` (MWCC keeps a const
  definition local even inside `extern "C" {}`).
- **A 0x30-byte "table" of member-function pointers was four PMF constants.**
  `lbl_804EDF98` held `{0, -1, fn}` four times. A real `FireFuncs[2]` table
  initialized with `&clDNBress::SpawnFire1` etc. is filled at run time (the
  constants come first, then a copy in the initializer); the original has no
  table: the constructor assigns `spawn = &clDNBress::SpawnFire1;` and MWCC
  emits the four constants in `.data`, off the same base as the vtable.
- **The static initializer is the TU's own (2026-12-02; `DNBressInit.c` is
  gone).** The squared radii, the turn rates and the breath box sizes are
  dynamic initializers (`float sq[2] = { r0 * r0, r1 * r1 };`, ...) and the
  compiler emits `__sinit_clDNBress_cpp` at the end of the TU. The first
  attempt came out 0x10C bytes against the original's 0x154, storing as it
  went where the original loads everything first (five values in f27..f31).
  Cause: the box sizes read two points past each point list
  (`end[2 + t] - start[2 + t]`, surely meant `end[t] - start[t]`), and MWCC
  does not move a load that lies outside its object's KNOWN bounds across a
  store. With the sizes unknown (a bare `extern const Vec3f list[];`) it
  hoists them all, which is what the original shows; a size of 12 floats
  does the same, but the lists are 0x18 apart, so they cannot both be that
  big. In one TU the definition completes the type whatever the declaration
  said (static member `[]`, `extern [] ` before or after, casts and pointer
  arithmetic were all tried), except for a block-scope `extern` inside an
  inline function: that is what the source uses now, marked as a fakematch
  (`BreathStart()` / `BreathEnd()`), because how the original hid the
  bounds is unknown. docs/regalloc_patterns.md section 138.

### clDNStartCamera (GC/2.6, 2026-12-01)

`game/clDNStartCamera.cpp` replaces `DNStartCamera.cpp`, `_nm1.cpp`,
`_m2.cpp` and `autodata/data_804EE0B8.c`; same shape and same two fixes as
clDNFlash (deferred,noauto in reverse address order; no `Enable`
declaration). The assert text of the inline `JObjSetRotationY` is a literal
in the header now, so it pools with `Update`.

- **A following unit in `DATA_ALIGN4(_WEAK)_TUS` can stop fitting.** The
  class data ends at 0x804EE0DC; the original object's `.data` is 8-aligned
  so the linker pads to 0x804EE0E0. `game/DNStartDino_tail` was in
  `DATA_ALIGN4_WEAK_TUS` only because the hand-written table used to include
  that padding word; with the compiler's table it has to leave the list
  (otherwise everything after it moves 4 bytes back).

### clFlowCardCheck and the card pages (GC/2.6, 2026-12-01)

`game/FlowCardCheck.cpp` now holds the whole unit: the former
`FlowCardCheck_nm1.cpp` (`Update`, `Draw`) and `FlowCardCheck_nm2.cpp`
(scene, the six `clFlowCC*` pages, their tables) plus
`autodata/data_804EE3A8.c`, built with nm2's flags (`-inline deferred,auto`).
The compiler now emits `clFlowCardCheck`'s table; `kCCNames` is a real
definition. `FlowCardCheck_hooks.cpp` stays a separate unit.

- **`extab_order.json` applies only when both lists name every function.**
  Prepend the merged functions to "extab" *and* "extabindex"; check the log
  for "reorder_extab: applied declared order".
- **`global:` renames can break `.comment` alignment.** llvm-objcopy's
  `--globalize-symbol` moves the symbol behind the locals, but the
  per-symbol `.comment` records (docs/comment_section.md) stay in the old
  order, so other symbols pick up wrong alignments. Here an extabindex entry
  got alignment 8 and mwld inserted 4 zero bytes in the middle of the
  table. nm2 needed `global:` because nm1 referenced its data; in one TU
  nothing does, so all 63 `global:` prefixes went. Check with the symbol
  alignments in a `-map` link map when a table gains a stray padding word.

### clMiyoshi (GC/1.3.2, 2026-12-01)

`game/clMiyoshiCardCreate.c` (now `game/clMiyoshiCardCreate.cpp`) (a C file with a C++ region) now declares
`class clMiyoshi : public clJobRunner`; built with `-RTTI on -rostr -inline
deferred`, definitions reversed, the hand-written names, base list and table
removed, and the unit takes `.sdata` 0x806CEEC0..0x806CEEF0 (Draw's four
string pairs and the two records) from the autodata file. The eleven
`Draw` format strings went back to literals: only then do the class names
land in front of them in `.rodata`, as in the target. Matched on the first
build.

### clFlowChara (2026-12-01)

`game/clFlowChara.cpp` is now one `class clFlowChara : public clFlowProcess`
with real members; the six views (`CharaView`, `CharaDrawView`, `DtorView`,
`CharaDisplay`, `ConfirmView`, `FrameSelection`) became member accesses (only
the destructor and `Draw` still use a view type, see below), and `InitSprite`
merged into `CharaSprite`. Built with `-RTTI on -rostr -inline deferred`,
definitions in reverse address order, the joint name a literal in
`CharaSelect_SetupCharacterDisplay` (now `clFlowChara::SetupCharacterDisplay`), `~ResCtrl() {}` inline (the class
destructor must not call it; the constructor's cleanup still names the weak
copy). The unit takes `.sdata` 0x806CFDC0..0x806CFDD0 (the two records).

- **Real members fixed `Update`.** Through a local view alias
  (`CharaView *self = (CharaView *)this;`) one `mr r31,r3` moved below the
  first load; with real members accessed through `this` it matches.
- **Destructor: macro cast plus a local alias.** `this` and the delete flag
  swapped registers with either form alone. What matches: the body through
  `#define self ((DtorView *)this)` and the second (icons) loop through a
  local `DtorView *v = self;`.
- `ui/FrameSelection_Methods.c` did not have to be merged after all.

### clFlowCup (2026-12-01)

`game/clFlowCup.c` (now `game/clFlowCup.cpp`) (built as C++) now declares `class clFlowCup : public
clFlowProcess` with one layout: the nine tiles at 0x20 are
`{state, timer, frame, sprite}` rows (as `CupTile_StateChange (now `clFlowCup::SetTileState`).cpp` already
had them), followed by the music sprite, its state and the selected track
at 0xB0..0xC0; the old Draw/Update view had them shifted as `CupSlot` at
0x2C, the constructor's `CupFlow` view as `int[9][4]`. The unit takes
`.rodata` 0x8039B228..0x8039B304 (the CupSide table and the names) and
`.sdata` 0x806CFDE0..0x806CFDF0.

- **Normal mode is not enough when the constructor reads the vtable off the
  `.data` pool base.** In the original, the constructor forms the table
  address as `addi r0,r30,0x104` from the pool base of the TU's tables. In
  normal mode the table is generated after the functions, so the
  constructor loads it with its own `lis/addi` (4 bytes longer). With
  `-inline deferred` and the definitions in reverse order (constructor,
  destructor, Update, Draw), plus the explicit tables defined before them,
  the table is known when the constructor is compiled, and it matched.
  Section order alone (tables, base list, table at the end) does not tell
  the two modes apart here: look at how the constructor stores the vtable.

### nsMenuUtil::clMenuNode and clSpriteNode (GC/2.6, 2026-12-01)

`game/clCSPartsTARanking.cpp` (clCSPartsTARanking) now declares the row
classes `nsMenuUtil::clMenuNode` (sprite, delay, five tweens) and
`clSpriteNode : clMenuNode` (resource id, layer, flip) and lets the compiler
emit every table: the RTTI of clMenuNode, clSpriteNode, std::exception,
std::logic_error and std::out_of_range, the two base lists, the three
vtables, and all class-name strings. The unit takes `.data` up to 0x8048EF78
and `.sdata` up to 0x806CF788; `autodata/data_8048EF14.c` and
`autodata/sdata_806CF760.c` are gone. The `PrintTypeNames` fakematch that
seeded the clCSPartsTARanking names is gone as well: the names now come
from the compiler in target order.

- **The data order said deferred, and it was.** With `-inline deferred,auto`
  and the definitions in reverse address order, `.data`, `.rodata` and
  `.sdata` come out in target order without help. clSpriteNode's destructor
  (0x80145D34) inlines clMenuNode's (0x80145DB0, defined later in the
  address order) only under deferred mode with `auto`: with `noauto` it
  calls it, and normal mode cannot see it.
- **Template members land after every ordinary function.** The row list and
  the cursor holder are written as class templates (`PtrVector<T>`, a
  stand-in for MSL `vector<T*>`, and `ScopedPtr<T>` for `auto_ptr<T>`).
  A non-inline template member defined outside the class is instantiated
  at the end of the TU, which is where the target has `~ScopedPtr`,
  `~PtrVector`, `at()` and `~out_of_range` (0x80145F04..0x80146160). An
  in-class (inline) member is instead emitted right after the first
  function that needs it out of line (here the first constructor).
- **But the target also inlines those destructors into ~clCSPartsTARanking,**
  and a template member instantiated at the end cannot be inlined into an
  earlier function. An explicit instantiation (`template struct
  ScopedPtr<Cursor>; template struct PtrVector<clMenuNode *>;`) right after
  the member definitions gives both, and is marked fakematch. The extab
  order of the target (the inline copies' entries right after their first
  user) suggests the original had them in-class; see docs/notes/msl_cpp.md,
  "Open".
- `std::logic_error::what` is declared non-inline so its vtable (and
  `std::exception`'s) stays in the MSL unit; the out_of_range vtable's
  second slot is bridged to `what__Q23std11logic_errorCFv`.

### clSea (GC/2.6, 2026-12-01)

`game/objview/clSea.cpp` replaces `objview/fn_8018FBF4.c`, `fn_8018FC24.c`,
`fn_8018FDA4.c`, `fn_8018FEAC.cpp`, `fn_80190064.c` and
`autodata/rodata_803785AC.c`: `class clSea : public clMapEffectParts` (the
sea surface of the Mario highway courses) with its `WaveTex` helper (a copy
of the sea joint's texture-coordinate list whose UVs are rewritten from two
sine waves each frame). The unit owns `.rodata` 0x80378528..0x803785F8,
`.data` 0x80495EF8..0x80495F20, `.sdata` 0x806CFC78..0x806CFCA0 and `.sdata2`
0x806D94C0..0x806D94F0 (carved out of the big sdata2 autodata; the short
class name "clSea" is the first `.sdata2` object).

- Deferred (`-inline deferred,noauto`), definitions in reverse address
  order, like clDNBress. The six model/joint names are `static const char *`
  variables in `.sdata`, so the strings lead `.rodata`.
- The destructor tests both pointers before deleting them (`if (wave != 0)
  delete wave;`): the target has the doubled null test of the inlined
  WaveTex destructor, and MWCC's `delete` of a class with a destructor does
  not test by itself.
- The UV loop keeps the old unit's declaration order (`src`, `dst`, `i`,
  `fu`, `fv` before the loop); declaring them in the loop swaps r29/r31.

### clMapEffect (2026-12-01)

`game/CourseEnvironment.cpp` now declares `class clMapEffect` (the base of
the map effects in `mapeffect/mapeffect.cpp`): two empty out-of-line
virtuals (`Draw` 0x800488EC, `Update` 0x800488F0, the key functions) and an
inline destructor (0x800488F4), at the end of the unit. Its vtable is the
last object of the unit's `.data` and its name the last of `.rodata`, so the
unit took over `autodata/rodata_802EB03C.c` and `autodata/data_803F60B4.c`
(now static tables in `src/game/CourseEnvironment.cpp`) and the RTTI record `.sdata` 0x806CEDF0..0x806CEDF8.

- Normal mode is enough (the class is at the end of the file). Flags added:
  `-RTTI on -rostr`. The table strings became `extern const char` (C++
  gives a namespace-scope `const` internal linkage) and the ZoneObject row
  pointers `const void *`.
- The destructor's extab entry is the unit's last (`@eti_800200CC`, which
  the old hand-written C destructor also had); the unit's `@N` map was
  rewritten (it had piled up three generations of duplicate keys).

### clKPChara (2026-12-01)

`game/mapeffect/clKPChara.cpp` replaces `Scene_8016E1C0.cpp`,
`mapeffect/CoursePropCtor.cpp`, `misc3d/fn_8016E7E4.c`, `misc3d/fn_8016E8E0.c`
and the autodata units `rodata_8036D728.c`, `rodata_8036D8F4.c`,
`sdata_806CFA50.c` (the clKPCharaData table of `data_804911F4.c` too; the
0x18 zero bytes after it stay in `autodata/data_80491200.c`).
`class clKPChara : public clMapEffectParts` (the Koopa Troopas, Para-Troopas
and Mecha-Koopas beside the Koopa course) keeps a list of `clKPCharaData`
nodes (`include/game/types/clKPCharaData.h`) with two derived kinds.

- Deferred (`-inline deferred,auto`; auto because the node append inlines
  its own recursion), definitions in reverse address order.
- The data order told how the node classes were written: target `.data` has
  the clKPChara, MKoopa and NokoPata tables and then the clKPCharaData one,
  and `.rodata` the names MKoopa, clKPCharaData, NokoPata. A keyed class's
  table is emitted when its key function is generated, and its bases' tables
  first. With non-inline `Update` functions the base table came first (or
  right after clKPChara's); with all three `Update` functions inline (weak)
  the tables come at the end in the original order. The base `Update` is
  still emitted early (0x8016E354) because `clKPChara::Update` calls it
  virtually; the derived ones land at the end of `.text`.
- The weak `~clMapEffectParts` copy (emitted for the constructor's cleanup)
  is renamed to `__dt__16clMapEffectPartsFv` and dropped by mwld, like in clSea.

### clShadowManager (GC/2.6, 2026-12-01)

`game/ShadowAreaMgr.cpp` now holds `class clShadowManager :
public teSingleton<clShadowManager>` (the course's convex shadow volumes)
and absorbed `ShadowAreaMgr_Dtor.c`, `dtor_800AA980.c`, `ShadowAreaEdge_Dtor.c`,
`ShadowAreaMgr_Ctor.c` and the autodata `rodata_80328570.c`,
`data_80411DF8.c` and the head of `sdata_806CF248.c` (now `sdata_806CF258.c`).

- GC/2.6 (the old unit already needed it), `-inline deferred,auto`,
  definitions in reverse address order; teSingleton as in clDrawManager.cpp
  (specialized destructor, documented fakematch).
- The two little destructors and the empty constructor need no source:
  `Vec3f` has an empty constructor and destructor, so the implicit ones of
  `ShadowAreaEdge` (0x800AA9E4, 0x800AB130) and the implicit destructor of
  `ShadowAreaEntry` (0x800AA980, `__destroy_arr` of the edges) are real
  functions, emitted after their first user.
- `ShadowAreaEntry() : valid(0) {}`: the target stores `valid` before
  constructing the edges, which only the member initializer gives (a store in
  the body comes after the members are built).
- Extab data order (teSingleton's destructor before BuildFromArchive) stays in
  `tools/extab_order.json`.

### clPlaneHitManager (2026-12-01)

`game/clPlaneHitManager.cpp` holds `class clPlaneHitManager : public
teSingleton<clPlaneHitManager>` (the special collision faces of a course,
one `SpecialFaceNative` per face in a vector of pointers, and the ray casts
against them) and replaced `SpecialFaceMesh_Dtor.cpp` (GC/1.3.2),
`SpecialFaceMesh_Ctor.cpp`, `SpecialFace_Init.cpp`,
`SpecialFace_BuildPlaneAndEdges (now `SpecialFaceNative::BuildPlaneAndEdges`).cpp`, `SpecialFaceMesh_Raycast.cpp` (GC/2.6)
and the autodata `rodata_80311BA8.c`, the head of `rodata_80311C30.c` and
pieces of `data_803FE078.c` and `sdata_806CEF88.c`. One GC/2.6 unit with
`-inline deferred,auto`; the old destructor compiles the same under 2.6.

- Deferred `auto` inlines in both directions, so `PtrVec_Reserve`,
  `PtrVec_InsertFill` and the constructor got inlined into their callers;
  `#pragma dont_inline on` around their definitions keeps them out of line.
- `fn_8007C5DC` is `Vec3c::Vec3c()` (the class was called SpecialFaceVec here until 12-23). As an inline member it
  comes out right after `SpecialFace_Init`, its first user; the target has it
  after `clPlaneHitManager_Create`, so it is an ordinary out-of-line definition there.
  The same holds for `~FaceRaySegment` (`__dt__14FaceRaySegmentFv`, was `dtor_8007C470`), which comes after
  `SpecialFace_RaycastSegment`, not after its user `SpecialFaceMesh_Raycast`,
  and for `~FacePtrVec` (`__dt__10FacePtrVecFv`, was `dtor_8007C5E0`, a hand-written C copy).
- The weak `FacePtrMid`, `FacePtrStorage` and `WarpString` destructors the
  compiler also emits are referenced only by their own exception index
  entries, and mwld drops them; `tools/extab_order.json` lists them last.
- The literals ("vector::insert length error", the thrown type string,
  "vector::reserve length error") replace the old extern string labels.
- **Solved 2026-12-02** (no order tables, `-sym on`): SpecialFaceNative's
  constructor (`SpecialFace_Init`) and `SpecialFace_BuildPlaneAndEdges` (now `SpecialFaceNative::BuildPlaneAndEdges`) are
  `inline` definitions in the .cpp, FacePtrVec with `~FacePtrVec() {}` in
  class and the Reserve/InsertFill helpers are in `game/FacePtrVec.h`, the
  base is `game/types/teSingleton.h`. The constructor (dont_inline, so it
  calls them) leaves Init, ~FacePtrVec and ~teSingleton pending; they are
  flushed in reverse order of reference (Init, which flushes
  BuildPlaneAndEdges, then ~FacePtrVec, then ~teSingleton), the target
  order. In .text ~FacePtrVec and the helpers share the header's section
  and ~teSingleton has its own, last.

### clDKOstrich (2026-12-01)

`game/mapeffect/clDKOstrich.cpp` holds `class clDKOstrich : public
clMapEffectParts` (the two ostriches of DK Jungle) and replaced
`mapeffect/Jungle16ADraw.cpp`, `Jungle16AUpdate.cpp`, `Jungle16ACtor.cpp`,
`Scene_8016AABC.cpp` and the autodata `data_80491048.c`, `sdata_806CFA00.c`
and a piece of `sdata2_806D7998.c`. Matched on the first build. Same recipe
as clWater: the shared 255-float table first, then the statics with their
literals, `-inline deferred,auto`, definitions in reverse address order; the
jobj.h inlines (`HSD_JObjSetTranslate`, `HSD_JObjSetRotationY` with their
asserts) are written with string literals, which land in `.sdata2` ("jobj.h",
"jobj") or `.rodata` by length. `mapfx16a_private.h` keeps only what
clDKRain (`Cave16ACtor.cpp`) still uses.

### Tried and left: clDKBirdB (2026-12-01; landed since, see "clDKBirdB / clMapEffectParts (lane 2, landed 2026-12-01)")

`game/CourseMarker.cpp` (0x80169E34..0x8016A2C0) is clDKBirdB (three birds
of the DK course) followed by the out-of-line members of clMapEffectParts
(`Enable` 0x8016A26C, the deleting destructor `__dt__16clMapEffectPartsFv`, `Update`,
`Draw`), so this TU owns the clMapEffectParts vtable `__vt__16clMapEffectParts`. Its data
is still in autodata (`rodata_8036C8B0.c`, `data_80490FE0.c`, `sdata_806CF9D8..`).
A real-class draft was `docs/wip/classes/clDKBirdB.cpp` (now the unit); every function
compiles to the right size, but the order does not come out:

- Target: `.rodata` "clMapEffectParts", " DeleteMapEffect...",
  " CreateMapEffect...", "clDKBirdB"; `.data` clMapEffectParts vtable, then
  clDKBirdB base list and vtable; `.text` ... ctor, `Enable`, base destructor,
  `Update`, `Draw`.
- `-inline deferred` (reverse order): names "clDKBirdB", "clMapEffectParts"
  before both messages, clMapEffectParts vtable last in `.data`, base
  destructor before `Enable`.
- Normal mode (address order): `.data` right, but both names after the
  messages and the base destructor still right after the constructor (its
  first user, through the DESTROYBASE action) instead of after `Enable`.
- Making `Enable` inline in the header moves it to the front; not it.

What is missing is how the original got the clMapEffectParts RTTI name out
before the destructor's string while the clDKBirdB name came last.

Follow-up experiments (toy classes, GC/1.0 to 3.0a5.2) found the rule for
which tables `-inline deferred` puts in front:

- **Exactly one class goes in front: the one whose key function (first
  virtual not defined in the class body) is defined last in the source.**
  Its name and vtable come before every function literal; all other classes
  follow at the end, in reverse order of their key functions. Declaration
  order of the classes does not matter; the same holds in every version
  from 1.0 to 2.7 (3.0a puts all names first).
- With the base's key function defined last the toy gives exactly the
  target's `.rodata` ("clMapEffectParts", the clDKBirdB strings,
  "clDKBirdB") and `.data` (clMapEffectParts vtable, clDKBirdB base list
  and vtable), but then `Enable` is generated first and sits at the start
  of `.text`. A brute force over 256 placements of the four
  clMapEffectParts members (in the class body, defined before or after the
  clDKBirdB members, with or without `inline`) gave either the right text
  order or the right name order, never both.

### clCSSceneTest and its five pages (2026-12-01, landed)

clCSSceneTest and its five pages clCSPartsTest, clCSPartsRankTest,
clCSPartsGetItemTest, clCSPartsTitleTest, clCSPartsSpriteTest (all
`clYTaskInterface, clCTaskInterface`) are one TU, 0x8016504C..0x80167310,
now twelve units (`misc3d/fn_8016504C.cpp` .. `Scene_801670FC.cpp`). The
proof: `Update__18clCSPartsTitleTestFv` (clCSPartsTitleTest::Update) addresses its strings from
0x80369D78, the shared 255-float table that starts `Scene_801661FC.cpp`'s
`.rodata`, i.e. the first static of the unit. The unit owns `.rodata`
0x80369D78..0x8036A390, `.data` 0x80490E10..0x80490FB8 and `.sdata`
0x806CF990..0x806CF9D8 (the last two pieces are in autodata).

What makes it hard: `.data` is scene base list + vtable, the two jump tables
of `Draw__13clCSSceneTestFv` and the constructor, three page tables, the two jump tables
of `Update__20clCSPartsGetItemTestFv`, then the last two page tables; `.rodata` likewise has each
class name just before the strings of that class's functions. Vtables and
names therefore come out one class at a time in code order, which neither
`-inline deferred` (all first) nor normal mode with `auto`/`noauto` (all at
the end, see clDKBirdB) gives in the experiments so far. In every page class
the one-line `Release` (`delete this`) comes right before the destructor.
Find the mode that interleaves first (clDKBirdB has the same question on a
small scale).

The key-function rule above explains why: deferred mode can put one class in
front, not one class per stretch of code. Toggling `#pragma defer_codegen`
between classes flushes the functions but not the tables (they still come
at the end). No version or flag tried (`-inline` all/smart/off/noauto,
`-O0`, `-sym on`, GC/1.0 to 3.0a5.2) emits tables in the middle of a unit,
so the interleaved layout here is still unexplained.

**Explained (same day), from the compiler source** (`cparser()` and
`CParser_GlobalCleanup` in doldecomp/mweppc `src/compiler/frontend/CParser.c`
at 919828d): class actions (vtable, RTTI, names) run only at the end of the
unit, in a loop of "one class action, then drain every pending inline or
deferred function". A class whose key function is defined is queued when the
definition is parsed; a class without a key function (every virtual defined
in the class body) is queued lazily the first time generated code takes the
address of its vtable, e.g. from an inline constructor. Its inline virtual
functions are queued when its vtable is emitted, so they are generated right
after it, with their jump tables and literals. A toy with a keyed scene class
(ordinary deferred members, constructor doing `new PageOne; new PageTwo`)
and two page classes whose members are all in the class body gives, in
deferred and normal mode alike: scene name, scene strings, then "PageTwoX"
and its functions' strings, then "PageOneX" and its strings; `.data` scene
list and vtable, page two list and vtable, page one list and vtable (the last
referenced page comes first). That is the test-mode layout: the page classes
are written entirely inside their class bodies.

**Landed** as `src/game/clCSSceneTest.cpp` (GC/1.3.2, `-Cpp_exceptions on
-use_lmw_stmw on -RTTI on -rostr -inline deferred,auto`), replacing the twelve
units and four autodata pieces; `Sound_8016730C.cpp` became
`Sound_80167310.cpp` (its first function, the empty `Draw__19clCSPartsSpriteTestFv`, is
clCSPartsSpriteTest::Draw). What it took:

- Scene members out of line in reverse address order; the five page classes
  entirely in their class bodies, members declared Finish, destructor,
  Update, Draw. `clSceneInterface`, `clYTaskInterface`, `clCTaskInterface`
  and `clCSPartsInerface` (the type of clCSPartsTest's model, so that its
  name lands after clCSPartsTest's) are keyless inline classes too.
- Their weak vtables and inline members come out as extra copies; they are
  renamed to the existing symbols (`__vt__16clSceneInterface`, `__vt__16clYTaskInterface`,
  `__vt__16clCTaskInterface`, `__vt__17clCSPartsInerface`, `__dt__16clSceneInterfaceFv`, `__dt__16clCTaskInterfaceFv`,
  `__dt__16clYTaskInterfaceFv`, `__dt__17clCSPartsInerfaceFv`, `Start__17clCSPartsInerfaceFv`..) and mwld drops them.
  That only works while the object keeps its `.comment` section: MWLD reads
  the weak flag from there, not from the ELF binding. The `DATA_ALIGN4_TUS`
  rule (`postprocess_data_alignment.py`) removes `.comment`, and then every
  renamed weak copy is "multiply-defined" against the strong one. Use
  `"#align4": ".data"` in extab_user_renames.json instead, which keeps it.
- The 7-word entry copied in clCSPartsGetItemTest's constructor is
  `{ {int,int}, int, {int,int}, int, float }`: the two pairs are copied as
  8-byte members (two loads, two stores).

### clCSPartsPedal, clCSPartsHandle, clCSPartsPageChange (2026-12-01)

`src/game/clCSPartsPedal.cpp` replaces `SpriteEffects.c` (C with hand-set
vptrs) and three autodata pieces. `Render__18clCSPartsChallengeFv` at the end of the old unit
is clCSPartsChallenge's Draw: the RTTI shows clCSPartsChallenge has its own
clCSPartsInerface record and name, so it is another unit (ResultFx.c,
GC/2.6); it sits in `clCSPartsChallenge_Draw.cpp` until that unit is done.

- `-inline deferred,noauto`, source in reverse address order. Table order
  Pedal, Inerface, Handle, PageChange = reverse key-definition order, so
  every class gets an out-of-line destructor as its key and the four keys
  are defined in that order from the bottom of the file up.
- In the target the base's six members and the Handle/PageChange
  destructors are the last code of the unit, but their exception-table
  entries are in the order the compiler generates inline functions (the
  base destructor's right after Pedal's Animate). It looks like inline
  functions were placed after the unit's other code. Written inline, our
  compiler puts Start/M2/Draw in front instead (all versions 1.2.5 to 2.7
  tried), so they are out-of-line definitions at the top of the file
  (fakematch, marked) and `tools/extab_order.json` restores the table
  order. clCSSceneTest.cpp keeps the class keyless, as it needs.
- `float t = (timer += 1.0f);` gives the load order of the original
  (`float t = timer + 1.0f; timer = t;` loads the constant first).

### clRipple (2026-12-01)

`game/objview/clRipple.cpp` holds `class clRipple : public clMapEffectParts`
(the ripples on the Mario highway water: two copies of a mesh blended into
each other) with its helper `MorphNode`, and replaced `objview/fn_8018F1B0.c`,
`fn_8018F1E0.c`, `fn_8018F4A4.c`, `fn_8018F614.cpp`, `fn_8018F8A8.c`,
`zprobe/fn_8018F7D4.c` and the autodata `data_80495ED0.c`, `sdata_806CFC58.c`
and the tail of `sdata2_806D7998.c`. Matched on the first build.

- The old C units read `sizes[2]` and `handles[2]` from `lbl_806D9488` (two
  -1s in `.sdata2`) and `lbl_806DCF58` (two zeros in `.sbss2`): those are the
  compiler's copies of the local initializers `int sizes[2] = { -1, -1 }` and
  `MorphHandle *handles[2] = { 0, 0 }`. The unit therefore owns
  `.sbss2` 0x806DCF58..0x806DCF60 too.
- The MorphNode constructor keeps its permuter fakematch (`n | n`) as it was.
- The zprobe functions before it (0x8018F088..0x8018F1B0) are left alone:
  nothing tells whether they end the previous unit or start this one.

### clWater (2026-12-01)

`game/objview/clWater.cpp` holds `class clWater : public clMapEffectParts`
(the water models of the DK courses) with its helpers `Group` (one model) and
`Item` (one joint), and replaced the nine units `objview/fn_801954F4.c` ..
`fn_80195F54.c` (`MapWaterEffect_Init.c` with its hand-written extab among
them) and the autodata `rodata_8037D61C.c`, `data_80495F48.c`,
`sdata_806CFCB0.c` and the head of `sdata2_806D94F0.c`.

- The earlier row here said the constructor's C++ form computes the rodata
  base after both vtable stores. In a real class with `-inline deferred,auto`
  it does not: the first attempt matched byte for byte.
- The unit's `.rodata` starts with the 255-float table that many units carry
  (`1.0f, 0.7f, 0.9f, 0, 0, 500, 66.67, ...`, an unused static of some shared
  header). The functions address the parameter tables from its address, so it
  has to stay the first static of the unit.
- The string literals in the static initializers come out right before the
  table that uses them, as in the original; no char arrays needed.
- `Group::~Group`, `Item::~Item`, both `Append`s and the `Group` constructor
  are inline in the class; deferred mode puts each after its first user.

### clRBBubble (2026-12-01)

`game/objview/clRBBubble.cpp` holds `class clRBBubble : public
clMapEffectParts` (the rising bubbles of the Rainbow course) and replaced
`objview/fn_8018D968.cpp`, `fn_8018DAD0.c`, `fn_8018E000.c`,
`fn_8018E108.cpp`, `misc3d/fn_8018DFC4.c` and the autodata
`rodata_80378018.c`, `sdata_806CFC18.c` and the tail of `data_80495E30.c`.

- `clMapEffectParts::Enable` takes `bool`, not `int`: `clRBBubble::Enable`
  tests only the low byte. The header and every `Enable__16clMapEffectPartsFi`
  rename are now `Fb`.
- `-inline deferred,auto`, definitions in reverse address order.
- `Update` copies a Vec3 constant with integer loads and stores: the local
  `Vec3` is a `#pragma cplusplus off` typedef (a C aggregate). A C++ struct
  copies it member by member with float loads, 4 bytes longer.
- The RainLens helpers at 0x8018D64C..0x8018D968 (`fn_8018D64C.c`,
  `fn_8018D6F0.c`, `fn_8018D7CC.c`, `RainScreen_Ctor.cpp`, "rain_l.dat") are not
  part of this unit: put in it, they move its `.rodata` by 4. They belong to
  the TU before (clDKRain, `fn_8018D068.cpp`), whose `.rodata` ends at
  0x80377F6C; the bubble unit starts 16-aligned at 0x80377F70.

### clCSPartsContPlayerBT (GC/2.6, 2026-12-01)

`anon_8021B568.cpp`, `_nm1.cpp` and `_exact2.cpp` (class `TeamIconRow`,
each part declaring a different first virtual so that no part emitted the
table) are one unit again, `game/clCSPartsContPlayerBT.cpp`, in address
order and the normal (not deferred) mode: the unit has no jump table, so
the class data only has to come last, which it does. Flags as before plus
`-RTTI on -rostr`; it compiled byte-identical on the first try.

- **The `.data` gap at 0x804EDD4C is the next unit's alignment, not a 7th
  slot.** The old autodata array was 9 words; the vtable is 8
  (`symbols.txt` size changed to 0x20, else dtk refuses a split ending
  inside it). 0x804EDD50 starts the time-attack result unit: its first
  object `g_accoladeKanaMarkTables` is the 12-word array that `fn_8021ED1C.cpp` (the
  `.ctors` entry of that unit) fills at start-up.
- The table `g_contPlayerIconKeyByState` (values of sprite key 0x157A per icon state) is
  defined in the unit; with `-rostr` it lands in front of the two names as
  in the original.

### clCSSceneAccoladeTA (GC/2.6, 2026-12-01)

`anon_8021BC44.cpp` + `anon_8021BC44_nm1.cpp` (class `TimeAttackResult` with
a dummy key), `fn_8021ED0C.c` and `fn_8021ED1C.cpp` are one unit again,
`game/clCSSceneAccoladeTA.cpp` (0x8021BC44..0x8021ED88, `.ctors`, `.sbss`
0x806D1A68..0x806D1A78), `-inline deferred,noauto`, reverse order.

- **Read the data first.** `.data` is the 12-word start-up array
  (0x804EDD50, the static initializer's target), clCSSceneGetTitle's base
  list, the scene's base list and table, then Update's jump table. GetTitle
  has no table here: its typeinfo comes from `dynamic_cast<clCSSceneGetTitle
  *>` in the constructor (it was `__dynamic_cast(..., lbl_806D04B0, ...)`), and
  a dynamic_cast typeinfo is made while parsing, so it is first even in
  deferred mode. The table before the jump table says deferred.
- **What is made when, in deferred mode (toy files, GC/2.6):** file-scope
  and function-local statics at their definition (parse); dynamic_cast
  typeinfos and their names at parse; the class's name, base list and
  table at the end-of-file class action; string literals when the function
  is generated (reverse source order). So the `.rodata` order "tables,
  GetTitle, clSceneInterface, AccoladeTA, debug strings" needs the strings
  as literals; hand `static const char[]` before or after the functions
  always lands in front of the names.
- Literals are addressed from the section base like the statics (the
  `lbl_803C5400` anchor), so an `extern` copy in another unit changes the
  code (two functions at 93-94 %); they must stay in the unit.
- The pool also has strings of functions the linker dropped: "NameCheck
  %s\n" and "name_entry.hpp" right after Update's "password" (a
  `name_entry.hpp` inline), and after the last literal the nsMenuUtil node
  names, the vector error texts and the std exception names (weak tables
  of FadeObj/FadeText = nsMenuUtil::clMenuNode/clStringNode and MSL vector,
  see "nsMenuUtil::clMenuNode and clSpriteNode"). Two never-called
  functions supply them (marked fakematch); the linker strips them and
  `tools/extab_order.json` lists them last. The natural fix is to use the
  real nsMenuUtil classes and vector here.
- `fn_8021ED0C` is FadeTrack's inline constructor, emitted out of line by
  this unit after the CoinContinue members; with its unit gone the weak copy
  is the one that is linked.
- The static initializer (was the `SceneChangeDefaults` struct in
  `fn_8021ED1C.cpp`) is four `unsigned int` scalars (they go to `.sbss`) and
  the array with non-constant initializers (it goes to `.data`), defined
  before the code; the code is byte-identical. The symbol is now
  `__sinit_clCSSceneAccoladeTA_cpp`.

### clCSSceneNextRace, clCSPartsYNWindowNR (2026-12-01)

`Scene_801622C8.cpp`, `Scene_80162D90.cpp` and `Scene_8016303C.cpp` (with
three autodata pieces) are one unit again, `game/clCSSceneNextRace.cpp`
(0x801622C8..0x801634C4), `-inline deferred -rostr`, default compiler.

- The credit window of the next-race screen is `clCSPartsYNWindowNR :
  clCSPartsYNWindow` (both had hand-written vtables, `CreditChild162` and
  friends). Its only out-of-line member is the destructor (the key
  function); `IsReady` (0x80162D90) and `DrawExtra` (0x8016303C), the
  overrides of the base's last two slots (types/clCSPartsYNWindow.h), are
  inline virtuals defined in the class. They are
  emitted at the class action at end of file, which is why they sat after
  every other function of the unit and looked like two more units.
- `Scene_8016303C` had been matched under GC/2.7 alone, but it matches under
  the unit's default compiler too, so one compiler is enough.
- `SetLabels` uses real string literals; the old `strings + 0x460` offsets
  into an autodata pool go away, and the 255-float table at the start of
  `.rodata` is a file-scope `static const` at the top.
- `.rodata` now starts at the 8-aligned 0x80369288, so the old block's
  `"#align4": ".rodata"` (right for its 0x80369684 start) had to go.
- The `clCSPartsYNWindow` base is only declared (`pad18` up to 0x84); its
  code lives in another unit.

### clFlowNamcam (2026-12-01)

`ui/FrameSelection_Methods.c`, `game/fn_801C5C34.cpp` and
`game/MileageFlow_Init.cpp` (with two autodata pieces) are one unit again,
`game/clFlowNamcam.cpp` (0x801C53A0..0x801C64DC), `class clFlowNamcam :
public clFlowProcess`, `-inline deferred -rostr -use_lmw_stmw on`, default
compiler.

- Address order is Confirm, Draw, Update, destructor, constructor, so the
  source is written in reverse (constructor first): deferred mode emits the
  functions last-to-first.
- Normal mode gives the same order but the constructor comes out 12 bytes
  long: the original reaches `mileageCharacter`, `mileageEntries` and the
  vtable through one `...data.0` pool base, and the compiler-made vtable only
  joins that pool when it exists before the constructor is generated, which
  is the case in deferred mode.
- The three old views of the object (`clFlowNamcamRec`, `Scene801C5C34`,
  `MileageFlow`) and of its parts (`Sprite`/`SpriteObj`/`FigureSprite`,
  `NamCamObj`/`CamCapture`/`MileageCamera`) are now one `Sprite` and one
  `NamCam` type; `delete` on a sprite is `~Sprite` (`Sprite_Destroy`).
- The RTTI names (.rodata 0x8039B1F8..0x8039B218) and typeinfos (.sdata
  0x806CFDD0..0x806CFDE0) belong to this unit; the shorts after the names
  stay in `autodata/rodata_8039B218.c`. The vtable is 0x14 bytes; the last
  word of the old 0x18 symbol is alignment padding.

### clSpriteViewer (2026-12-01)

`game/fn_801D3A70.cpp`, `fn_801D3B7C.cpp`, `fn_801D3FF0.c` and
`clSpriteViewer_Create.cpp` (with three autodata pieces) are one unit again,
`game/clSpriteViewer.cpp` (0x801D3A70..0x801D4118), `class clSpriteViewer :
public clJobRunner`, the same shape and flags as its neighbour
`fn_801D3480.cpp` (clFlashViewer): `-inline deferred -rostr`, factory first
in the source.

- The two sdata halfwords 0x806CFEA8/0x806CFEAA are one `short[2] = {0, -1}`:
  the sprite parameter list (one value, `-1` terminated) that Update and the
  constructor write. As two separate variables the second one, never
  referenced, was dead-stripped.
- Draw's `s + 0x1C` offsets from the class name were the literal pool; real
  string literals give the same code.

### clGameMain (2026-12-01)

Seven units are one again, `game/clGameMain.cpp` (0x800A07B4..0x800A0BE8,
normal mode, `-rostr`, default compiler): `GameModeBase_FrameUpdate2.cpp`,
`GameModeBase.cpp`, `GameMode_DispatchSceneInit.c`,
`CarObjects_FindByEventType.c`, `RaceScene_PlayerSlots.c`,
`CourseData_GetDefaultPathKey_Safe.c` and `CourseData.c`.

- `GMRace` of the dispatch unit was clGameMain itself; its constructor is
  inline in `GameMode_DispatchSceneInit`. `scene` is the BtMode / TaMode /
  RaceScene child.
- The unit owns the built-in light (`g_courseDataInstance`, `.data` at
  0x8040E780) and its shininess float, `g_raceResultCode`,
  `g_sceneTransitionTimer`, the slot tables in `.bss` and the RTTI.
- Where it starts: `Rand.c` / `RandSeedDebug_SetEnable.c` keep their own
  unit, because their `.sdata` byte (`g_randSeedDebugEnable`, 0x806CF160) is
  followed by 7 bytes of padding up to the 16.0f at 0x806CF168; in one unit
  the float would sit at 0x806CF164. Their strings end just before the class
  names in `.rodata` at an 8-aligned boundary, so `.rodata` does not decide it.
- Where its `.data` ends: `kRaceParamsTable` follows the vtable, and a
  normal-mode unit emits its vtable after all of its own data, so the table
  is not this unit's. It stays in `autodata/data_8040E7D0.c`; most likely it
  is the first object of `RaceScene_RenderPass (now `clGameSingle::Draw`).cpp`, which reads it.
- Leaf functions without a frame (`GetPlayerCarBySlot`,
  `RaceScene_ClearPlayerSlotPointers`, `GetCourseDataPtr`) get no extab entry
  even with `-Cpp_exceptions on`, which is why the old units of those had
  none.

### clFlowGpPlease (blocked, 2026-12-01; landed since, see the end)

The grand prix "next race" panel is one TU, 0x801CCAAC..0x801CDDC4
(`fn_801CCAAC.cpp` Poll, `fn_801CCD14.cpp` Draw, `fn_801CCDA4.cpp` Update,
`fn_801CCF2C.cpp` destructor, `GpPleaseInit.cpp` constructor,
`PanelCda40.cpp` row members), `.rodata` 0x8039B3F8..0x8039B46C (names
only), `.data` 0x8049B160..0x8049B1C0 (three base lists + vtables, no jump
tables), `.sdata` 0x806CFE30..0x806CFE58. All six units also match under
GC/2.6 (checked by switching their `mw_version`), so one compiler is fine.

- Classes: `clFlowGpPlease : clFlowProcess` (list `std::list<clMenuNode *>`,
  timer, active, next), `nsFlowGpPlease::clItemInfoNode :
  nsMenuUtil::clMenuNode` (owns a 0x160 text object whose member's
  destructor destroys a sprite: that is why the holder's destructor is 0xB0),
  `nsMenuUtil::clFilterNode : clMenuNode` (rgb + layer; Poll creates one as
  the closing fade). `GpLabelPanel` is `nsMenuUtil::clSpriteNode` (its table
  0x8048EF20 is RankPanel's) and `GpPanelBase` is clMenuNode itself.
- The five main functions come out byte-identical and in target order with
  `-inline deferred,noauto` and the source in reverse address order
  (constructor first). `.data`, `.sdata` and the first two names match.
- Blocked on the same thing as clCSSceneAttract: after the constructor the
  target has ItemInfo::Draw, the tween constructor (0x801CDA7C, passed to
  `__construct_array`), ~clFilterNode, clFilterNode::Draw, the holder's
  destructor, the list destructor and ~clItemInfoNode. Deferred mode emits
  the tween constructor right after Poll (its first user) and the others in
  the order holder, list, ItemInfo, Filter; neither the position of
  out-of-class `inline` definitions nor `noauto`/`auto` changes that.
  Normal mode with a `#pragma defer_codegen on/off` region for the five
  main functions keeps them in order but still drains the inline exports
  as list, tween, holder, ItemInfo, Filter, and puts the class names in the
  wrong order (ItemInfo, clMenuNode, Filter, then clFlowGpPlease).
- Also open: the target names clMenuNode before clItemInfoNode in `.rodata`;
  deferred mode gives the reverse (the derived name first, as for the
  clFlowGpPlease/clFlowProcess pair).
- Landed (middle lane, 2026-12-01): `src/game/clFlowGpPlease.cpp` is the
  deferred draft with two marked fakematches. `tools/text_order.json` (removed 12-27: no unit needs reordering after compiling, 077e71947) puts
  the seven inline functions after the constructor in the target's order,
  and three never-called `dynamic_cast<void *>` probes at the end of the
  file (clFlowGpPlease, clFlowProcess, clMenuNode) allocate the names in the
  target's order; with only the clMenuNode probe it came first. The draft's
  Draw and Update were not byte-identical after all: both loops have to be
  a static inline helper taking `(iterator it, iterator end)`, called as
  `DrawNodes(list.begin(), list.end())` and, for Update,
  `GpNodeList::iterator it = list.begin(); TickNodes(it, list.end());`.
  The constructor needs `#pragma use_lmw_stmw on`, clFilterNode::Draw packs
  the colour through an inline function with `unsigned char` parameters.
- text_order removed (2026-12-02): with `-sym on` the inline functions land
  naturally once the classes live in three headers whose sections are
  created in the target's order: `game/FlowGpPleaseNodes.h` (GpTween ctor,
  clFilterNode dtor and Draw; created when the GpTween ctor is generated
  for the constructor), `game/FlowGpPleasePayload.h` (~GpPayloadHolder),
  then `<list>` (the list dtor), then `game/FlowGpPleaseItemInfo.h`
  (~clItemInfoNode). clItemInfoNode::Draw is an `inline` defined in the
  .cpp so it stays in the main file's section, right after Init.
  The extab came out right with no declaration.
- **Name order solved, no probes (2026-12-27).** The unit builds
  nsMenuUtil::clSpriteNode rows, and that class's virtuals are all inline, so the unit writes a weak copy of
  its table. The linker drops the table, its base list, its record and its
  name without leaving a gap (nothing in this unit reads .data or .rodata
  through a section base), but the base's name "nsMenuUtil::clMenuNode",
  made with it, stays and stands in front of clItemInfoNode's. The dropped
  copy of clSpriteNode::Draw is also what puts 255 ahead of
  clFilterNode::Draw's 640 and 480, so the assumed `FilterAlpha` went too,
  and the rows come from the shared `game/types/nsMenuUtil.h`.

### clInputJAMMA (GC/1.3.2, 2026-12-01, lane 2)

`src/game/clInputJAMMA.cpp` holds `class clInputJAMMA : public
clInputInterface` (the player input read from the JVS board: axes, button
masks, analog calibration and the JVS poll), 0x80039154..0x80039A78. It
replaces ten units (`InputObj.c`, `InputObj_ReadRawInput (now `clInputJAMMA::Read`).c`,
`JvsInput_Calibration.c`, `InputObj_Ctor.c`, `InputObj_Ctor_Internal.c`,
`JvsInput_TickPoll.c`, `InputMgr_TeardownStub (now `clInputJAMMA::Finalize`).c`, `JvsInputReset.c`,
`JvsInputPoll.c`, `JvsInputClear.c`, all C) and takes `.data`
0x803F5720..0x803F5788 (`kRawGameMap_Raw0`, base list, vtable) and `.sdata`
0x806CED78..0x806CED88 (the two records) out of autodata. Matched on the
first link, 3 compiles.

- Deferred mode: the two class names lead the unit's `.rodata`, followed by
  the calibration format strings in the order the setters are generated.
  An initialized global (`kRawGameMap_Raw0`) still comes before the base
  list and vtable in `.data`.
- `-inline deferred` inlined `ClearBuffers` into `Initialize`; `#pragma
  dont_inline on` around the callee's definition stops it (around the
  caller it does nothing).
- `-use_lmw_stmw on` was a flag of `JvsInputPoll.c` only; as `#pragma
  use_lmw_stmw on` around `Poll` it leaves the other functions alone.
- One of the old units read the player button words through `volatile`,
  the others did not. Declaring them volatile for the whole unit gives the
  same code everywhere (no cast needed).
- The base class's slots had placeholder names (`GetValue0`, `GetState0`
  ...) without parameters, so the derived overrides did not override.
  Renamed in `clInputInterface.h` / `clInputInterface.cpp` (was JvsInputStubs.c) after what the
  derived class does there (`GetSteering`, `IsPressed(unsigned int)` ...),
  renames updated; same code.
- Left: the unit's `.bss` (`g_jvsOperatorBits`, `g_jvsPlayerButtons`) and
  `.sbss` (the six calibration ints) are still unsplit externs.

### clItemViewer, and the tool's missing classes (GC/2.6, 2026-12-01)

`src/game/ItemViewer.cpp` (one unit, already C++) now emits its base list,
vtable 804F211C, both RTTI records and the names. It owns .rodata
803F1208..803F13B8, .data 804F2110..804F2160 and .sdata 806D0A7C..806D0A90
(`data_804F2110.c` removed, `rodata_803F11A0.c` and `sdata_806D0A30.c` split).
About 30 minutes, 4 compiles.

- **`rtti_classes.py` missed classes whose record symbols.txt sized 0xC**
  (the 8-byte record plus the alignment word). Without the record, the base
  list was not known as one, so it was listed as a vtable of the BASE class
  with no slots ("clSceneInterface at 804F2110") and the real table after it
  was missing. The tool now accepts such 12-byte records; the table went
  from 416 to 421 rows and 20 slotless "base" rows became the real derived
  classes (clGameMain, clFloatCounter, clHidaka_test00, clCGameKPCoin,
  clCSPartsChallenge, clCSPartsConquer, clDKBirdB, clFlowRoulette,
  clSpriteViewer, clEzTop, clCSSceneGetRace, clDNBress, clDNStartDino,
  clFlowCCDate, clFlowItem, clRecDisp, clItemViewer, ...). A slotless row of
  an interface class right before another table is suspect: read the
  record first.
- clSceneInterface comes from `game/types/clSceneInterface.h` without
  `CLSCENEINTERFACE_WEAK_TABLE`: the names have the derived class first and
  no base table sits in the unit. The slot is called `Destroy` there, so
  `Release` became `Destroy`.
- Deferred (base list, vtable, then the jump table), so the functions are in
  reverse address order. The string pool has Update's debug prints BEFORE
  Draw's strings although Update comes after Draw in the text. Reverse order
  generates Draw first, so the prints were in a function generated before
  Draw and dropped by mwld: `PrintTrans()`, defined last in the file and
  inlined into Update by `-inline deferred,auto`. Its pool comes first and
  Update reuses the strings. Not marked fakematch (an ordinary member that
  the original plausibly had), but it is an inference from the pool order.
- The records start 4-aligned (806D0A7C): `"#align4": ".sdata"` in the
  unit's rename block.
- The 12 zero bytes at the start of the unit's .rodata are read by nothing;
  the code addresses every string from the section start, so the object
  stays as a defined zero array.

### clItemBoxManager + teSingleton (GC/2.0, 2026-12-01)

> 12-22: superseded. The unit now uses the real `std::list`, builds with the
> default compiler and plain `-inline deferred -sym on`, and the two spawn
> table functions are `game/ItemBoxSpawn.cpp` again. See docs/thread_tips.md,
> "std::list in clItemBoxManager". The notes below describe the hand-written
> list.

`src/game/clItemBoxManager.cpp` is the TU 0x8005F5CC..0x8005FFBC:
`SpawnTable.c`, `clItemBox_FactoryCreate (now `SpawnRow::CreateItemBox`).cpp`, `clItemBoxManager.cpp`,
`_ListDtors.cpp` and `_nm1.cpp`, merged with `tools/merge_tus.py`. It owns
`.data` 803F9CD8..803F9D00 (base list and both tables), `.rodata`
802EDFD8..802EE010 (the two names) and `.sdata` 806CEEA8..806CEEB8 (the
records); `data_803F9CD8.c`, `rodata_802EDFD8.c` went and `sdata_806CEEA0.c`
keeps only `clItemBox.cpp`'s channel index. About 1.5 hours.

- Compiler: the five units were default, GC/2.7 and GC/2.0. All five (and
  `clItemBox.cpp`) give the same bytes under GC/2.0 with one flag set
  (`-Cpp_exceptions on -use_lmw_stmw on -inline deferred,auto`; the
  two-function `_ListDtors.cpp` swapped for deferred order). Test this
  first whenever a merge is blocked by versions.
- `clItemBox.cpp` is a TU of its own: its `__sinit` sits at its end
  (0x8005F53C), right before `IsSpawnTableTerminator` (now `SpawnRow::IsEnd`).
- `teSingleton<clItemBoxManager>` has its ctor inline (stores `this` into
  `g_itemBoxManager`) and its dtor as an explicit specialization at the old
  position (`dtor_8005FF74`, last in `.text`). The manager dtor inlines it
  only when that definition is compiled with `#pragma auto_inline on`: the
  nm1 part has `auto_inline off` from there on, and a function defined under
  it is never inlined, also not into a later part.
- The manager dtor reads the real members; its loop CSEs with the inlined
  list dtors only when `begin()` is `head.next` (as in the old dtor unit),
  not `++end()`.
- The weak list / timer / node dtors the merge emits are renamed to their
  unsuffixed or existing names and dropped by mwld; the extab declaration
  names `dtor_8005F778` and `dtor_8005F7F0` twice (strong copy first).
- Not done: the parts keep their `_pN` types (`ListImpl`, `ScopedTimer`).

### clEnemyThinkBox (GC/1.3.2, 2026-12-01)

`src/game/ThinkBoxCreate.cpp` is the TU 0x801E93AC..0x801EC404: the 19 units
from `AI_CalcVSTargetSpeed (now `clEnemyThinkBoxVScli::CalcTargetSpeed`).c` to `fn_801EC3DC.c` (its static initializer),
merged with `tools/merge_tus.py` and then turned around by hand. It owns
`.data` 804E4B68..804E4BE0 (three base lists and four tables), `.rodata` up
to 803BD91C (the zero vector and the four names) and `.sdata`
806CFFB8..806CFFD8 (the four records); `data_804E4B68.c`,
`sdata_806CFFB8.c`, `rodata_803BD8A8.c` and `ThinkBoxCreatePrivate.h` went.
About 4 hours, most of it on the merge.

- `clEnemyThinkBoxInterface` has pure Update / UpdateKart /
  CalcTargetSpeed (0 in its table); `VScli` (versus, client cabinet), `VSsvr`
  (versus, host) and `GrandPrix` implement them. Their ctors are inline in
  `ThinkBox_Create`.
- Flags `-Cpp_exceptions on -RTTI on -rostr -inline deferred,noauto`, parts
  in reverse address order. merge_tus refuses differing flags: `-proc 750`
  (two units) and `-inline auto,deferred` (`fn_801EB708.c`) gave the same
  bytes as the default and were dropped first.
- A part's `#pragma opt_propagation off` without a reset leaks into every
  later part in deferred mode; add `reset` at the part end.
- A slot function becomes a member through a macro,
  `#define self_p1 ((KartAI_p1 *)this)`. A local
  `KartAI_p1 *self_p1 = (KartAI_p1 *)this;` changes register allocation.
- `VSsvr::Update` was C. `position = zero` in C copies the struct as three
  words; in C++ the copy goes through float registers. A cast to a struct
  of three ints gives the C copy back.
- The weak inline dtors of `AIFramePosition` and `AISystemBox` are renamed
  to the globals they duplicate (`Vec3c_Dtor`, `dtor_801EC388`) and mwld
  drops them. Their extab entries remain in the object, so
  `tools/reorder_extab.py` now accepts a name once per entry (the n-th
  mention takes the n-th entry); the declaration lists `dtor_801EC388`
  twice.
- Not done: members still read the object through their part's view type,
  and the parts keep their `_pN` types.

### clFlow + clFlowProcess (GC/1.3.2, 2026-12-01)

`src/game/clFlow.cpp` is the TU 0x801B7B04..0x801BA1A4: the 12 units from
`EndScreenFade.c` to `ui/FrameSelection.c`, with the 18-part patchwork of
`FlowTimer_UpdateDigits.c` in the middle. It owns `.data` 8049A248..8049A858 (course
tables, clFlow's base list and table, two jump tables, clFlowProcess's
table), `.rodata` 80399830..80399850, `.sdata` 806CFD60..806CFD80 and `.bss`.

- Flags `-RTTI on -rostr -inline deferred,noauto`; everything is in reverse
  address order, the patchwork parts included. The per-part pragmas
  (`cplusplus off`, `use_lmw_stmw`, `optimize_for_size`) keep working in
  deferred mode; `FlowCoinDisplay_Show` needs `use_lmw_stmw on` around it. The text
  order came out right on the first compile.
- `clFlowProcess` (`game/types/clFlowProcess.h` with `CLFLOWPROCESS_PURE`)
  has its out-of-line ctor (`InitializeFrameSelection` (now `clFlowProcess::clFlowProcess`)) and dtor
  (`__dt__13clFlowProcessFv`) here and pure Update/Draw (0 in its table).
  `clFlow_Create` is `new clFlow`.
- The name "clFlow" is 7 bytes and lands in `.sdata2`, which is the shared
  pool; `"@649": "extern:lbl_806D9880"` in the renames points it at the
  existing string.
- The second jump table sits at a 4-aligned address, so the unit is in
  `DATA_ALIGN4_TUS` (as `FlowTimer_UpdateDigits` was).
- Not done: the clFlow members still read the object through their part's
  view (`MenuOwnerView_p14 *self_p14 = (MenuOwnerView_p14 *)this`), and the
  parts keep their `_pN` types. Giving clFlow its real members (`finished`,
  the child scene) and one set of types is the next step.

### clCGameDemoKP (GC/1.3.2, 2026-12-01)

`src/game/clCGameDemoKP.cpp` (was `fn_80125948.c`, `ChallengeDemoBlock :
DemoBase` with a dummy slot). Recipe of clCGameDemoRB: `clCGameDemo` from
`game/types/clCGameDemo.h`, flags `-RTTI on -inline deferred,noauto -rostr`,
members in reverse address order. The unit owns `.data` 8048E238..8048E270 and
`.sdata` 806CF4B8..806CF4E0 (`data_8048E234.c` removed, the last two words of
`.sdata` are ChallengeDemoObj's and stay in `sdata_806CF4E0.c`).

The pool ends with `"clACamera"`, `"clCamera"` after the ctor's literals,
referenced by nothing. They are the names of a weak `clACamera` table: the
unit sees the scene class under its real name with an inline dtor
(`#define DemoScene clACamera`, `DEMO_SCENE_INLINE_DTOR` in
`game/DemoKartScene.h`), so it emits a weak table, dtor and RTTI for it. The
linker keeps the copy of `clCGameDemoWC/Dtor.cpp` and drops this one with its
records, and only the pooled names stay, as in the target. The same trick
should explain other unreferenced class names at the end of a pool.

### clCGameDemoYI (GC/2.6, 2026-12-01)

`src/game/clCGameDemoYI.cpp` (was `CoinDemoScene : DemoBase` with a dummy
key). Same recipe as clCGameDemoDN in the unit before it: base
`clCGameDemo` from `game/types/clCGameDemoMR.h`, flags
`-RTTI on -rostr -inline deferred,auto`, members in reverse address order.
The unit now also owns `.data` 804ECBB0..804ECBE8 and `.sdata`
806D03B8..806D03E0 (`data_804ECBB0.c`, `sdata_806D03B8.c` removed). The
three `char *` at the start of `.sdata` are file-scope variables pointing at
the model and joint names; written that way their literals come first in
the pool, then the class names, then the ctor's `"%s_%d_joint"`, as in the
target. First compile matched every section; 10 minutes.

### clDNStartDino (GC/2.6, 2026-12-01)

`src/game/clDNStartDino.cpp` replaces `DNStartDino.cpp`, `_hinoko`, `_nm1`
and `_tail` (the first three were copies of the same 1200-line preamble
with one function each) and owns `.data` 804EE0E0..804EE110 and the two
records in `.sdata` (806D05DC..806D05F0, `"#align4": ".sdata"`). About 40
minutes.

- `-inline deferred,auto`, members in reverse address order. With `noauto`
  `Hinoko::Spawn` came out 12 bytes short (its outer loop was not rotated
  the way the target has it); with `auto` every function has the target
  size and nothing extra is inlined.
- The strings after the names (`ef_hinokos.dat`, the joint names, the two
  DebugPrintf texts, the gate and fire model files) are literals now. Their
  target order is: Hinoko constructor's, Update's, the destructor's, the
  constructor's. With reverse order the Hinoko constructor's literals come
  in the constructor's place, after Update's. As with clItemViewer's
  `PrintTrans`, defining `Hinoko::Hinoko()` as an ordinary (not `inline`)
  function LAST in the file makes it generated first; `auto` inlines it
  into `clDNStartDino`'s constructor and mwld drops the copy (and its
  extab entry; `tools/extab_order.json` lists it so the declared order
  still applies).
- The dummy key `virtual void Enable(int on)` went; the inherited slot 3
  needs `"Enable__16clMapEffectPartsFb": "fn_8016A26C"` in the renames.

### clFlowItem (GC/2.6, 2026-12-01)

`src/game/clFlowItem.cpp` replaces `clFlowItem.c` and `ItemSelectState.cpp`
plus the autodata `sdata_806D0728.c` / `data_804EE520.c`: one TU,
0x802379F8..0x8023B1A8. Evidence that the two halves were one file: the RTTI
names "clFlowItem"/"clFlowProcess" (.rodata 0x803DC2C0) sit between the
ItemSelectState tables and its two message strings, and .sdata 0x806D0728
interleaves the sprite-group descriptors of both halves before the two RTTI
records. The base is clFlowProcess (the name string says so; the old view
called it clFlowBase).

- Flags `-RTTI on -rostr -inline deferred,auto`, GC/2.6. Without deferred the
  RTTI names come after every literal; with it the functions are defined in
  reverse address order. All 14 functions came out the right size at the first
  try, so nothing was inlined differently.
- One set of types for both halves: the clFlowItem views (ItemMsgWnd,
  InputRec, GridCell, its own ItemSelectState / ItemGridState) became the
  ItemSelectState ones (RefillSingleton gained `state`, ItemSelectInput gained
  `active`/`submode`, IconPack its `mode`). ItemSelectPresentation and
  GridInitState are ItemGridState, whose C init became the real ctor and whose
  inline dtor is the double-beq `delete itemGrid`.
- `delete itemSelection` through the out-of-line ~ItemSelectState gives the
  single beq of the old C Dtor; `~clFlowItem` needs no `if (this)` or flag
  test by hand.
- The two message strings are literals in the ItemSelectState ctor; the
  descriptors are plain file-scope `int`s in address order.
- `extab_padding=b"\xc7\x02" * 7` (6 from the old clFlowItem.c, 1 from
  ItemSelectState.cpp). The weak `~ResCtrl` copy and its extab are dropped by
  the linker.

### clFlowRoulette (GC/2.6, 2026-12-01)

`src/game/clFlowRoulette.cpp` replaces seven units: `clFlowItemSelect_CommitSlotAnim (now `clFlowRoulette::CommitSlotAnim`).c`,
`fn_801CB818.cpp`, `clFlowItemSelect_Draw.c`, `_Update.c`, `_Dtor.c`,
`_Init.c` and `dtor_801CCA30.cpp` (0x801CB620..0x801CCAAC), plus the front of
`autodata/data_8049AFD0.c` (weighted reel tables, base list, vtable),
`sdata_806CFE08.c` (descriptors, RTTI records) and `rodata_8039B3C8.c`
(table sizes, RTTI names). The rest of those autodata files moved behind the
unit (`data_8049B160.c`, `sdata_806CFE30.c`, `rodata_8039B3F8.c`; they belong
to clFlowGpPlease's TU).

- The five C units matched under GC/2.6 too, so one compiler fits.
- Flags `-use_lmw_stmw on -RTTI on -rostr -inline deferred,noauto`. With
  `deferred,auto` CommitSlotAnim is inlined three times into Decide
  (Decide__14clFlowRouletteFv). Without `-use_lmw_stmw on` four functions grow by 8.
- `dtor_801CCA30` is the weak `~FlowChildOwner` (an owning pointer member
  whose dtor deletes a FlowChild); deferred mode emits it right after the
  ctor, which needs it for the exception cleanup, so it lands last as in the
  target.
- One layout for five views: RandomState is the reel (`active`, `selected`,
  `last`, `counter`, table, unlocked ids), the labels are TexMgr (`color` at
  0x20), the sprite groups are a `SpriteAnimHandle` whose out-of-line dtor is
  SpriteAnimHandle_Destroy. Decide__14clFlowRouletteFv and CommitSlotAnim became the
  members `Decide()` and `CommitSlotAnim(int, int)`.
- Update keeps the old fakematch-style cursor walk
  (`(clFlowRoulette *)((char *)cursor + 4)`) over `random[0]` / `groups[0]`.

### clCGameRB (RivalRun.c, GC/2.6, 2026-12-01)

The rival-race mini-game. `RivalRun.c` keeps its C regions; the C++ islands
now hold `clCGame : clJobRunner` and `clCGameRB : clCGame` (Update = RivalRun_Update,
Draw = RivalRun_Draw, dtor = RivalRun_Destroy, ctor = RivalRun_Init). The unit
took `.data` 8048E480..4B8 (clCGame/clCGameRB base lists, vtable; the whole
`data_8048E480.c`), `.sdata` 806CF610..640 (RivalAIUpdate tuning floats, RTTI
records) and `.sdata2` 806D7378..380 (the "clCGame" name); the tails
`sdata_806CF640.c` and `sdata2_806D7380.c` moved behind the unit.

- Flags `-RTTI on -rostr` added; non-deferred, so the tables come at the end.
- An uncalled `clCGameRB::CheckType` (dynamic_cast, marked fakematch) where
  the explicit name strings were puts "clCGameRB" and "clJobRunner" ahead of
  the Lakitu file name; mwld strips it. The tuning floats have to be defined
  before it, or the RTTI records land ahead of them in `.sdata`.
- Draw/Update/dtor read the fields through `#define self ((RivalRunState *)this)`;
  a local `RivalRunState *self = this` swaps two instructions in Update.
- "clCGame" has to be owned (.sdata2 carve + plain rename). An `extern:` rename
  shifts the ctor's extab by 4 in the link (same as clCGameDK, r9_c5).

### clCGameKP + clCGameKPCoin (clCGameKP.cpp, GC/1.3.2, 2026-12-01)

The Koopa coin challenge and its coin shots. `clCGame : clJobRunner` (local
copy as in RivalRun/NokoNoko), `clCGameKP : clCGame` (Update =
CGameCoin_Update (now `clCGameKP::Update`), Draw = CGameCoin_Draw, dtor = CGameCoin_Destroy, ctor =
CGameCoin_Init; was `KPCoinMode : ModeBase` with dummy keys),
`clCGameKPCoin : clCGameCoinBase` (`game/types/clCGameCoinBase.h`, which got a
second constructor with the trail count, 7 here; dtor/Update/Draw =
CoinParticleManager_Destroy/CoinParticle_Update (now `clCGameKPCoin::Update`)/CoinParticle_Draw (now `clCGameKPCoin::Draw`)), and the
scene classes under their real names (`clCamera`, `clACamera` with an inline
dtor; were CoinScene3D/CoinAnimScene3D). The unit took all of `data_8048E380.c`,
`sdata_806CF570.c` (tuning floats + 5 RTTI records) and `.sdata2` 806D7128
("clCGame"; the rest of the pool, to 0x806D7268, is the unit's too since 12-24). Flags
`-RTTI on -rostr`, non-deferred (as before).

- Target order: `.data` KP base lists, KP vtable, KPCoin base list, KPCoin
  vtable; pool tail "clCGameCoinBase", "clCGameKPCoin", "clACamera",
  "clCamera". Found with a probe search (2160 small arrangements, deferred and
  not, KPCoin strong / all-inline, KP strong / all-inline): the rules seen in
  GC/1.3.2 are
  - non-deferred: strong tables are queued at their key function's
    definition and written at the end, the last queued first; weak tables
    (inline-only classes) are written when first needed during code
    generation, before all strong ones;
  - a strong table's base list and name are made when the table is written,
    so "clCGameKPCoin" comes after the weak clACamera names unless the
    KPCoin table is written first;
  - mwld drops weak tables at the END of a unit's `.data` completely (the
    tail of the object is longer than the split); lane 2 saw a dropped weak
    table in the middle zero-filled in place.
  The only arrangements that give both orders define clCGameKP's key function
  after clCGameKPCoin's. The class declares its dtor first (key = dtor) and
  `~clCGameKP` is defined after `~clCGameKPCoin`; `tools/text_order.json` (removed 12-27: no unit needs reordering after compiling, 077e71947)
  moves it back (marked fakematch, comment at the definition).
- "clCGameKP"/"clJobRunner" come from an uncalled `clCGameKP::CheckType`
  where the strings were, "clCGameCoinBase" from an uncalled
  `clCGameKP::CheckCoinType` (NokoNoko already defines
  `clCGameCoinBase::CheckType`). The tuning floats are defined before the
  first one so they stay ahead of the records in `.sdata`.
- Members read the fields through `#define self ((CGameCoin *)this)` /
  `((CoinParticleManager *)this)`. In Update `self->kartMtx` (offset 0x18) was
  then computed once into r25 for the whole function (8 bytes longer); a
  local `CGameCoin *self = this` moves the first load before `mr r28,r3`.
  What matches: the define, plus `CGameCoin *me = self;` declared last and
  used only for the kart matrix calls.
- extab_order.json lists the stripped CheckType functions and the dropped
  weak dtors (`dtor_8012A5AC`, `clACamera_Dtor_WC`) too.
- The fields are still read through the `CGameCoin` / `CoinParticleManager`
  views; giving clCGameKP one set of member types is the next step.

### clRecDisp (GC/2.6, 2026-12-01)

`src/game/clRecDisp.cpp` replaces six units: `FlowAdvance1C.c`,
`RaceDigitUpdate.cpp`, `RaceDigitLap.cpp`, `RaceDigitFactory.cpp`,
`RaceDigitHudDtor.cpp` and `RaceDigits.cpp` (0x80246460..0x80247B8C), plus the
tails of `autodata/data_804EE88C.c` (digit offset tables, base list, vtable),
`rodata_803EF668.c` (HUD positions, digit map, RTTI names) and
`sdata_806D0840.c` (the list's zero value, RTTI records). It is the race HUD's
lap-time panel; base `clCDispInterface` from `include/game/types/clCDispInterface.h`.
The list template code and the static initializer after it are one unit of
their own, `RaceDigitList.cpp` (joined 12-04); docs/open_work.md explains why
they belong in clRecDisp.cpp.

- `FlowAdvance1C.c` and `RaceDigitHudDtor.cpp` were GC/1.3.2; under GC/2.6
  (and 1.3.2) the merged TU gives the same code, so GC/2.6 stays.
- Flags `-use_lmw_stmw on -RTTI on -rostr -inline deferred,auto`; the dtor
  needs auto so `~DigitOwner` and the list dtors inline into it.
- The dtor body erases the list itself (`list.Erase(begin, end)`) before the
  member dtors run, so Erase is called twice. `~DigitListBase` has to take
  `End()->next`, not `first`, or the shared `&last` is not kept in a
  register and the dtor grows by 4.
- The ctor keeps its `#pragma optimization_level 3` (else two loads swap).
- Slots after the dtor: `Update`, `Draw` (`if (state == 6) return;`),
  `Start(int)`; SetLapTime__9clRecDispFif became `SetLapTime(int, float)`.
- extab_order.json needs the weak `~clCDispInterface` (__dt__16clCDispInterfaceFv) in its
  lists, or reorder_extab does not match the function set and leaves the
  compiler order.

### clEzTop, clEzTopForText, clEzTopInterface (lane 2, landed 2026-12-01)

The debug race-setup mode is one TU, `game/clEzTop.cpp`, 0x801F4EB0..0x801F6454
(it was `DebugOverlay_RaceConfig.cpp` = clEzTopForText::Draw,
`fn_801F52A8.cpp` = ::Update, `fn_801F5A64.cpp` = ::Destroy and
`MenuModeLane.cpp` = the rest), with `.rodata` 0x803BE6C0..0x803BED94 (ends
with the "clJobRunner" name), `.data` 0x804E53B0..0x804E54EC, `.sdata`
0x806D0050..0x806D008C and `.sdata2` 0x806DA6A0..A8, the name "clEzTop" (the
RTTI tool misses this class because its 8-byte name sits in `.sdata2`).
`MenuMode` was clEzTop : clJobRunner, `MenuModeBase` clEzTopInterface :
clSceneInterface (keyless, pure Destroy/Update/Draw), `MenuScene`
clEzTopForText. The `__dynamic_cast(..., __RTTI__16clEzTopInterface, clSceneInterface_RTTI_806D0054, 0)` in
clEzTop's constructor is `dynamic_cast<clEzTopInterface *>`.

- The data says deferred: the dynamic_cast typeinfos (and their names) at
  parse right after the 255-float table, the pools, then clEzTopForText's
  base list and table, Update's jump table, the keyless clEzTopInterface
  table (made while the code is generated), 0x18 bytes of zeros, clEzTop's
  base list and table last. The zeros ARE the weak clSceneInterface table:
  mwld keeps the copy at 0x803FE0C8 and leaves this one's space zero-filled
  (confirmed by the build; the same probably explains other "zero tables").
- GC/1.3.2, `-Cpp_exceptions on -use_lmw_stmw on -RTTI on -rostr -inline
  deferred` (`auto` is needed: the target inlines the non-inline, other-unit
  called clEzTopInterface constructor into clEzTop's). Tables are emitted
  last-referenced first; ~clEzTopForText stores clEzTopInterface's table and
  then clSceneInterface's, so when it is generated before the
  clEzTopInterface constructor the clSceneInterface table comes first. The
  constructor is therefore defined after ~clEzTopForText (generated before
  it), which gives the target `.data`.
- **Solved 2026-12-02** (no order tables): clEzTopForText's constructor is
  an out-of-line definition between Destroy and ~clEzTopForText. Generated
  right after Destroy, its cleanup names ~clEzTopInterface, which is
  generated next (the target extab: Destroy, ~clEzTopInterface,
  ~clEzTopForText) and takes clEzTopInterface's table before
  clSceneInterface's, so the clEzTopInterface constructor can now be defined
  before ~clEzTopForText (target .text). The constructor is inlined into
  clEzTop's (deferred allows a later definition) and dead-stripped by mwld.
  clEzTopInterface is in `game/clEzTopInterface.h` and `-sym on` puts
  ~clEzTopInterface's .text after the file's. A dead-stripped out-of-line
  copy that is generated first is a general way to get an inline generated
  early (see also NamCamFlow in docs/open_work.md).

### clDKBirdB / clMapEffectParts (lane 2, landed 2026-12-01)

`CourseMarker.cpp` (0x80169E34..0x8016A2C0, GC/1.3.2, normal mode,
`-RTTI on -rostr`) is one small TU: `clDKBirdB : clMapEffectParts` (the DK
course birds) and the keyless base `clMapEffectParts` (four inline
virtuals; every map effect unit makes a weak copy of its table, this unit's
is the one linked, and other units' derived tables point at its
`fn_8016A26C` / `Draw__16clMapEffectPartsFv`). It now owns its `.rodata` 8036C8B0..990,
`.data` 80490FE0..91020 and `.sdata` 806CF9D8..9F0 (three autodata files
gone).

In normal mode the data order is right (base table, base list, clDKBirdB
table) and every function has the target bytes. Two things are not, and
both are marked FAKEMATCHes:

- The base name "clMapEffectParts" comes after the two DebugPrintf texts;
  the target has it before them (the original compiler made the weak base
  table on demand while `~clDKBirdB` was compiled). An uncalled
  `static inline void *clMapEffectParts_Probe(clMapEffectParts *p)
  { return dynamic_cast<void *>(p); }` right before `~clDKBirdB` allocates
  the name at that parse point (same idea as the clCGameDK / clCGamePC
  probes; `dynamic_cast<clDKBirdB *>` would also allocate the derived name
  too early, `dynamic_cast<void *>` only the base's).
- The weak base functions come out ~, Update, Draw, Unk14; the target has
  Unk14 (0x8016A26C) first. `tools/text_order.json` (removed 12-27: no unit needs reordering after compiling, 077e71947) moves it
  (`tools/reorder_text.py` (removed 12-27: no unit needs reordering after compiling, 077e71947)); `tools/extab_order.json` already puts the base
  destructor's extab entry first.

**12-27: simpler.** The base is all inline in types/clMapEffectParts.h and the
file ends with a second, dropped map effect class (docs/thread_tips.md, "A base
table ahead of the unit's own"). What follows is the earlier form.

Solved 2026-12-02 without either FAKEMATCH or order tool: `-inline deferred`
with the definitions in reverse address order, `-sym on`, the class in
`game/clMapEffectParts.h` with only the destructor inline, Unk14 defined in
the .cpp before the clDKBirdB ctor (so it is the file's last function), and
Update (the key function) and Draw defined in `game/clMapEffectParts_impl.h`
included at the end. Under deferred generation the inline destructor of a
class whose key function is defined near the end is generated first (before
every function of the file); its .text goes to the class header's section
and Update/Draw to the impl header's, after the file's. That gives extab,
.text, .data and .rodata (the base name before the DebugPrintf texts) with
no probe. Rule of thumb: a weak inline virtual whose extab entry is first
and whose .text is in a header section after the file is a class whose key
function is defined at the end of a deferred TU.

What was ruled out before reorder_text existed (kept for the other units
with the same weak-inline-functions-last shape: clCSSceneAttract,
clFlowGpPlease, clEzTop; all three landed since): every GC compiler 1.0 .. 2.7, `-inline deferred`
in either source order (right relative order of the weak functions but
before the strong ones, and the derived table first in `.data`),
`dont_inline` / `auto_inline` / `defer_codegen`, base members defined out
of class as `inline`, and the base as a template.

### clHidaka_test00 in DbgMenu.cpp (2026-12-01, lane 2)

The first debug scene (`DbgScene01_SprMng2Test_*`) was `SpriteTestScene`
with an undefined `virtual void Key2()`, a trick that kept its vtable out of
`DbgMenu.o` so the hand-written table in autodata could stand in. Its RTTI
record names it `clHidaka_test00 : clHidaka_base`, like the thirteen other
`clHidaka_testNN` scenes of the file, so it is now written the same way:
`Update`, `Draw` and the destructor as members (they were three `extern "C"`
functions, one storing the vptrs by hand). The unit's `.data` grows to
0x8041CBA8 (base list + vtable land after `clHidaka_test01`'s, last, with no
change to the source order) and `.sdata` to 0x806CF3BC (the record).

- Removing the three `extern "C"` definitions shifted every `@N` of the
  unit by 4; the non-extab `@N` keys of the block were shifted by script,
  then `extab_renumber.py` redid the extab ones. The name string stays in
  autodata through `extern:lbl_8032D360`, like the other thirteen names.
- `autodata_carve.py` cut the 12-byte record object `__RTTI__15clHidaka_test00`
  (typed as three words) and the `ItemClassRow` typedef that sat between the
  carved objects and the next one. The typedef was put back by hand. The
  third word was not data but the 4 bytes of padding before the next unit's
  8-aligned `.sdata`: adding it back as an object grew `.sdata` by 0x20.
  The autodata unit now starts at 0x806CF3C0 and the record is 8 bytes in
  symbols.txt.

### clCSPartsChallenge in ResultFx.c (GC/2.6, 2026-12-01, lane 2)

The cup trophy of the result screen (`TrophyFx`, vtable
`__vt__18clCSPartsChallenge`) is `clCSPartsChallenge : clCSPartsInerface`.
`clCSPartsChallenge_Draw.cpp` (its `Draw`, 0x8013EC58) is merged into
`ResultFx.c`, which now runs 0x8013EC58..0x8014017C and owns `.data`
0x8048EBC0.. (base list, vtable, then the three jump tables), `.rodata` to
0x80360520 (the two names after the two id tables) and `.sdata`
0x806CF688..0x806CF6A4 (three sprite-group ids, then the two records).
Matched on the first link.

- The layout said deferred although the functions are in address order in
  the old file: class data in front of the jump tables, names after the
  initialized const tables, records after the initialized ints. Under
  `-inline deferred` GC/2.6 also generates in reverse source order, so the
  definitions were reversed (constructor first, `Draw` last).
- The base has its key in `clCSPartsPedal.cpp`, so here it is declared with
  only the inline constructor and destructor; no base vtable copy is
  emitted (none sits in this unit's data in the target).
- `clCSPartsChallenge_Draw.cpp` (default compiler) is byte-identical under
  GC/2.6. Its function goes to the front of the `#trophy` list in
  `tools/extab_order.json`.
- The three `.sdata` words in front of the records are ints the unit defines
  (126, 67, 335); `ResultFxScene.c` reads two of them. Their addresses are
  passed where the sprite-group call takes a name pointer.
- As with clHidaka_test00, the record after them had been typed as 12 bytes;
  the last 4 are the padding before `ResultFxScene.c`'s 8-aligned `.sdata`,
  so the autodata unit after it starts at 0x806CF6A8.
- `ResultFx` left `DATA_ALIGN4_WEAK_TUS`: its `.data` now starts 8-aligned.
- Next door: `ResultFxScene.c` is `clCSPartsConquer`, see below.

### clCSPartsConquer in ResultFxScene.c (GC/2.6, 2026-12-01, lane 2)

The cup-conquered part of the result screen (`ResultFx`, vtable
`__vt__16clCSPartsConquer`) is `clCSPartsConquer : clCSPartsInerface`. Normal
mode (no `-inline deferred`): the unit now owns `.data` 0x8048EC50..0x8048ECBC
(the trophy file table, then base list and vtable), `.rodata` to 0x8036076C
(the two names after the strings) and `.sdata` 0x806CF6A8..0x806CF6CC (five
sprite-group ids, then the two records). Flags `-RTTI on -rostr` added; the
source order was kept. Matched on the first link.

- `FxBase` is replaced by the same local `clCSPartsInerface` declaration as in
  `ResultFx.c` (inline constructor and destructor only, key elsewhere).
- The old virtual `Draw` (slot 4, 0x801409B0) is `Animate`; slot 5 stays the
  base `Draw` (0x8013EB4C). The dummy `m0C` that suppressed the vtable is gone.
- The hand vtable had been typed as 9 words and the second record as 12
  bytes; the last word of each is padding before `LogoAnim.c`. Sizes fixed in
  symbols.txt and the three autodata files are gone.

### clYTaskInterface / clCTaskInterface tables from LogoAnim.c (2026-12-01, lane 2)

`LogoAnim.c` (clCSPartsGoal : clCTaskInterface : clYTaskInterface) already
emitted the class records, base lists and names; the two base vtables
(`__vt__16clYTaskInterface`, `__vt__16clCTaskInterface`, autodata) and the two base destructors at
the end of its `.text` (`__dt__16clCTaskInterfaceFv`, `__dt__16clYTaskInterfaceFv`) were hand-written
views. They are the weak copies of the keyless task interfaces: both bases
have an inline destructor and three pure slots (the zero words in the
tables). The unit now declares them that way locally (not in the shared
`clResultTask.h`, whose users would all start emitting copies) and owns
`.data` to 0x8048ED28; mwld keeps these copies, the first in link order.

- Class actions run as a stack (`CParser_NewClassAction` pushes), so the
  class queued last is emitted first. clCSPartsGoal is queued when its key
  function is defined, the bases when generated code first takes their
  vtable address. With the destructor as key, Goal was queued before the
  bases and came out last. The target has Goal first, then Y, then C, so
  `Delete` is declared first in the class: it becomes the key function, is
  defined last, and Goal is queued after C and Y (from `~clCSPartsGoal`).
  Declaration order inside the class does not move the vtable slots, which
  follow the base.
- `tools/extab_order.json` lost the two old `__dt__7AnimMidFv` /
  `__dt__8AnimBaseFv` names (they are now the symbols.txt names).

### clCGamePC in BiribiriLand.c (GC/1.3.2, 2026-12-01, lane 2)

The Biribiri land mini-game (`BiribiriState` / `BiribiriLand : ModeBase`
with a dummy `_key3`, hand vtable `__vt__9clCGamePC`) is
`clCGamePC : clCGame : clJobRunner`. Render, Update and Destroy became
`Draw`, `Update` and the destructor; `BiribiriLand_Init` is the constructor.
`-RTTI on -rostr` added; the unit now owns `.data` 0x8048E430..0x8048E480
(the model archive table, clCGame's base list, clCGamePC's base list and
vtable), `.sdata` 0x806CF5F0..0x806CF60C (the glow offset, then the three
records) and `.sdata2` 0x806D7318..0x806D7320 ("clCGame", an 8-byte string,
goes to `.sdata2`). Every function kept its size on the first compile.

- clCGame is declared as in `clCGameDK.cpp` (key elsewhere,
  `__vt__7clCGame` renamed to `__vt__7clCGame`, `__dt__7clCGameFv` to
  `__dt__7clCGameFv`); the compiler-written deleting destructor reproduces the
  old hand-written Destroy exactly.
- Normal mode puts the names after every function literal, but the target
  has "clCGamePC", "clJobRunner" before "jyugemu_start.dat". As in
  clCGameDK, an uncalled inline `clCGamePC_CheckType` (`dynamic_cast`,
  marked fakematch) placed before that string's definition makes the
  compiler build the type records, names included, at that point.
- Render (a C function before) compiles to the same code as a C++ member.
- The record of clCGamePC was typed 12 bytes; the last 4 are padding before
  RivalRun's floats (size fixed in symbols.txt).

### clCounterInterface / clFloatCounter in the hit overlay (lane 2, landed 2026-12-01)

The hit message overlay (0x800ABF58..0x800AC884) is one TU,
`game/HitMessageOverlay.cpp`, merged from `HitMessageOverlay_Show.c`,
`_FrameUpdate.cpp`, `_Destroy.c`, `_Init.c` and `TweenInterp_VtableTrim.c`.
Its `.rodata` is the sound table, the frame-update scales, the line table
and the names "clCounterInterface" / "clFloatCounter" (0x80328B98..C03),
its `.data` the clCounterInterface vtable, the clFloatCounter base list and
vtable (0x80419DC8..DF0), its `.sdata` the flag, two ints and the two
records (0x806CF270..290). `TweenInterp_Dtor` (now `clFloatCounter::~clFloatCounter`) and `TweenInterp_VtableTrim`
are ~clFloatCounter and ~clCounterInterface (the FlowFaderF / FlowFader of
`game/FlowScene.h`); both are inline in the class, and many other units'
extab orders list `TweenInterp_Dtor` (now `clFloatCounter::~clFloatCounter`) as their own weak copy, which fits.

The target needs (a) the clCounterInterface table before clFloatCounter's,
(b) the text order Show, FrameUpdate, Destroy, Init, ~clFloatCounter,
~clCounterInterface and (c) ~clCounterInterface inlined into
~clFloatCounter. GC/2.6 gives only two of the three in any arrangement
(class actions are a stack; about 1400 compiles of key/inline/implicit
destructors, positions, orders, normal and deferred). The source takes
(a) and (c): inline destructors, the functions in reverse order (Init,
Destroy, FrameUpdate, Show) under `-inline deferred`, which generates
~clFloatCounter right after Destroy. Solved 2026-12-02 without the text
order entry: the two classes live in `game/types/clCounters.h` (was
`clFloatCounter.h`, merged 12-23 with `CLCOUNTERS_INLINE_DTORS`) and
`game/types/clCounterInterface.h` and the unit is built with `-sym on`, so
each destructor's .text goes to its header's section after the unit's own
(b holds with the generation order unchanged). The `(x == 1) + 1` results in Show are written
`(x == 1 ? 1 : 0) + 1`: a C++ `bool` is masked with `rlwinm ..,24,31`, the
target uses `srwi` (an int).

### clEnemyThink: 37 units merged into clEnemyThink.cpp (lane 2, landed 2026-12-01)

`game/clEnemyThink.cpp` replaces `fn_801E5A84.c` .. `AI_AdjustThunks.cpp`
(0x801E5A84..0x801E8CB8, 37 units, among them `KartController_Update.cpp`,
`AI_KartInit (now `clEnemyThink::clEnemyThink`).cpp`, `fn_801E81D8.cpp`, the five `dtor_801E8xxx.cpp` holders)
and `autodata/data_804E4A28.c`, `sdata_806CFF90.c`, `rodata_803BD7C8.c`.
`class clEnemyThink : public clItemBoxResponder, clHitReaction` (the kart AI
controller; clHitReaction is a private base, which is why the base list names
only clItemBoxResponder). The compiler emits the base list, the 0x44 vtable,
both RTTI records, the names, the five `this -= 12` thunks and the weak
`std::auto_ptr<T>` destructors.

- **Compiler: GC/2.6.** Every unit compiled as C++ under one flag set
  (`-use_lmw_stmw on -RTTI on -rostr -Cpp_exceptions on`) matches with 2.0
  through 2.7 except `fn_801E6B64`, and with 1.3.2 except
  `AI_GetLapDifference` / `AI_GetItemType` (now `clEnemyThink::GetItemType`) (1.3.2 never hoists the `lwz` above
  the LR save, whatever the form). `fn_801E6B64` matches under 2.x once its
  `pos` parameter is not `const`: 2.x lets loads through a `const float *`
  move above stores to the object, which the target does not do.
- **Deferred, written last-first.** Target `.data` is base list + vtable,
  then the jump table of `AI_UpdateItemEffects`, then clEnemyItemInterface's
  weak table; `.rodata` is the static tables, the two class names, then the
  string literals ("GRID ...", "clEnemyThink : entry error."), then the weak
  class's name. A probe reproduces exactly that with `-inline deferred` and
  the definitions in reverse address order, the key function
  (`Respond` = Respond__12clEnemyThinkFPfPfPf, declared before the destructor) last in the file:
  the keyed class's data come out at the key function's parse, before any
  generated code; normal mode puts them at the end instead.
- **The overriders of the clHitReaction methods are appended to the primary
  table** (MWCC's layout: primary part, secondary part, then the derived
  class's overriders of secondary methods). `KartController_Update`'s call at
  primary offset 0x38 is `self->Collide(...)` = fn_801E66B4; the old
  `KCDispatch` view with twelve dummy slots is gone.
- `#pragma inline_max_size` of the update code must stay in force to the end
  of the TU: under deferred, inlining is decided at generation time, after a
  `#pragma pop` would have restored the default (UpdateTerrainColors then
  stays out of line).
- (Text order solved 2026-12-02, no text_order entry.) With `-sym on` the
  weak `~clEnemyItemInterface` is the .text of
  game/types/clEnemyItemInterface.h and the std::auto_ptr destructors that of
  <memory>, so both land after the constructor. __sinit_clEnemyThink_cpp is the real
  `__sinit_clEnemyThink_cpp` of two globals initialized from the float
  constants (`float clEnemyThink_bss_806D1910 = lbl_806DA3C0;`, .sbss 806D1910..1918 now
  in this unit's split); being compiler-generated it and the `this -= 12`
  thunks go to the section of the last generated function (<memory>'s), after
  the std::auto_ptr destructors, as in the target.
- The accessors (fn_801E6B0C .. fn_801E6E4C), Respond, GrantItem,
  CancelItem, Collide, ApplyIncomingItem and AI_UpdateItemEffects use the
  class members (item timers 0x98..0xEC named after the old
  AIItemController view; AIDriver has warpZone 0x24C, itemBoxBlocked 0x2B8,
  bus 0x304). Same code (lane 2, 2026-12-02). Collide still reads the other
  kart through the AICollisionDriver view (the virtual's parameter type).

### clEnemyRun: 27 units merged into clEnemyRunInterface.cpp (lane 2, landed 2026-12-01)

`game/clEnemyRunInterface.cpp` replaces `fn_801EC404.cpp` .. `fn_801F0C80.c`
(0x801EC404..0x801F0CBC, 27 units: the PhysicsState accessors,
`PhysicsState_*Collision*.cpp`, `KartPhysics_*.cpp`, `AI_CalcRivalAvoidance.cpp`,
`EnemyRun_BaseInit (now `clEnemyRunInterface::clEnemyRunInterface`).cpp`, the Type1/Type2 units and the old hand-written
destructors) and `autodata/data_804E4BFC.c`, `sdata_806CFFE8.c`; the headers
`types/clEnemyRunInterface.h`, `PathOwner.h`, `PathUserHolder.h`,
`PathUser.h` went with them. Real classes: `clEnemyRunInterface` (the
0x198-byte enemy-run state, `VHolder<PathFollower>` at +4, virtual dtor,
virtual `CalcSteering`) and its two steering variants `clEnemyRunType1` /
`clEnemyRunType2`. The compiler emits both base lists, all three vtables and
RTTI records, the three names, and the weak `VHolder<PathFollower>` dtor.

- **GC/2.6, `-use_lmw_stmw on -RTTI on -rostr -Cpp_exceptions on -inline
  deferred`**; every unit matched under that one flag set as C++ except
  `dtor_801EECD8.c` (a parameter named `this`), which is now simply the weak
  `~RivalAvoidanceCandidate` of the rival-avoidance part.
- **Reverse source order**, as in clEnemyThink, including inside the old
  multi-function units (the 25 PhysicsState accessors and the two byte
  setters are written last-first too).
- **All three dtors are out of line**: the target has `~clEnemyRunInterface`
  (__dt__19clEnemyRunInterfaceFv) right before the ctor and `~clEnemyRunType1` (__dt__15clEnemyRunType1Fv)
  after the weak VHolder dtor, i.e. defined second in the file. Inline ones
  land after their first user instead.
- **The sinit is real.** The seven floats at 0x806D1930 are this TU's
  globals initialised from `.sdata2` constants; defining them here makes the
  compiler's `__sinit_clEnemyRunInterface_cpp` (= __sinit_clEnemyRunInterface_cpp) the last
  function, after the Type1 dtor, as in the target. The TU now owns `.sbss`
  0x806D1930..0x806D194C (the rival-avoidance function statics after it are
  still dtk's).
- Data then come out in target order on their own: `.data` Type2 base list +
  table, Type1 base list + table, Interface table; `.sdata` the Interface,
  Type2, Type1 records; `.rodata` the hand-defined pool block (0x803BD920..),
  the Type2 and Interface names, the four renewal-line format strings (now
  literals), then the Type1 name. No fakematch.
- The free functions keep their old views; each old unit sits in
  `namespace unit_<name>` so its helpers and views keep their names. The
  in-TU calls now go through one set of declarations with the real
  parameter types (clang check), and `constView::lbl_806DA42C` is the const
  read of the shared zero that GroundedMovement and fn_801ECB04 need
  (a non-const read reloads it per store).
- Still byte views: the accessors and the physics functions read the state
  through `char *` and private structs; turning them into members is the
  next step (port-neutral).

### clMnPopup: 12 units merged into clMnPopup.cpp (lane 2, landed 2026-12-01)

**Split again on 2026-12-27.** The range is parts of four files, and with
them the type-name order comes out by itself (the data_order.json entry and
its fakematch mark are gone):

| File | .text | .rodata |
|---|---|---|
| clMnLabel.cpp (its last two functions, free/load) | ..0x80202CC0 | ..0x803C038C |
| clMnPopupText.cpp (tables and their getters) | 0x80202CC0..0x80202F54 | 0x803C0390..0x803C24C8 |
| clMnPopup.cpp (window and service) | 0x80202F54..0x802041C4 | 0x803C24C8..0x803C2548 |
| clMnTaskInterface.cpp (clMnTaskManager, clMnTaskInterface) | 0x802041C4..0x80204474 | 0x803C2548..0x803C25A8 |

How it showed: docs/thread_tips.md, "A type name out of order can mean two
files". The notes below describe the merged unit.

`game/clMnPopup.cpp` replaces `anon_80202BCC*.cpp`, `anon_8020314C*.cpp`
and `anon_80203EA0*.cpp` except `anon_80203EA0_m2.cpp` (0x80202BCC..
0x802043EC). Real classes clMnPopup and clMnPopupCoin (on the real
clMnTaskInterface of `types/clMnTaskInterface.h`, not FlowScene.h's
FlowTask) and clMnTaskManager : clYTaskManager<clMnTaskInterface> (the
template of `types/clYTaskManager.h`; its functions and the weak
~clMnTaskManager copy __dt__15clMnTaskManagerFv live in the NamCam TU). The compiler emits the three tables, base lists, six RTTI records and
names; the hand-written FlowMsgPopup.h / MsgPopupCoin.h views are gone.

- **TU bounds.** .data 804EC370..804EC418 (bases, coin table, Update's jump
  table, popup table, manager bases + table), .sdata 806D0250..806D0288
  (g_popupState = the popup queue state, then the records clYTaskInterface,
  clMnTaskInterface, clMnPopup, clMnPopupCoin, the template, clMnTaskManager),
  .rodata 803C0390..803C257C (message tables, then the names and the two
  clMnPopupManager::free/load debug strings). The RTTI records repeat at
  806D0288 for `anon_80203EA0_m2.cpp` (~clMnTaskInterface and its ctor,
  0x802043EC..): that is a TU of its own.
- **-inline deferred** (GC/2.6, `-inline deferred,noauto`, MSL headers for
  std::list): the non-deferred build puts every table at the end of .data,
  the deferred one reproduces .data and .sdata exactly. The text is written
  highest address first.
- **Per-function pragmas under deferred**: `#pragma opt_propagation off`
  (push/pop around clMnPopupManager_Update) is honoured, `#pragma peephole off` is not
  (MsgPopup_GetCurrent: FAKEMATCH volatile read instead).
- clMnTaskManager::Draw keeps the real std::list view (`ListView`, the
  `it = erase(it)` copies); the other members still walk the hand-written
  DoublyLinkedList of FlowScene.h. One layout for both is the next step.
- FAKEMATCH (`tools/data_order.json` (removed 12-27: no unit needs reordering after compiling, 077e71947), .rodata): the target has the
  "clMnTaskManager" name before "clYTaskManager<clMnTaskInterface>"; every
  arrangement tried here (template dtor/ctor out of line, class defined
  late, no BCC/C34) creates the template's name first. `reorder_data.py`
  learned to keep the 16-byte name 8-aligned (4 zero bytes in front, the
  section grows by the same 4 bytes as in the target).
  Also tried 12-24 15:30Z (lane 2): `virtual ~clMnTaskManager() { KillAll(); }`
  inline in the header (NamCamFlow's copy is the one linked): clMnPopup's
  .rodata still ends with the template's name, then clMnTaskManager's,
  4-aligned with no gap.

### clFlowCard: Draw merged into clFlowCard.cpp, whole data in the TU (lane 2, landed 2026-12-01)

`src/game/clFlowCard.cpp` (was `clFlowCard_Update (now `clFlowCard::Update`).cpp`, GC/2.6 deferred + MSL
`vector`, now `-RTTI on -rostr`) holds `clFlowCard : clFlowProcess` and
`nsMenuUtil::clStringNode` (was `TextNode`; `FadeObj`/`ResNode` are
`nsMenuUtil::clMenuNode`/`clSpriteNode`, typedefs kept). `clFlowCard_Draw.cpp`
(Draw, GC/1.3.2) is merged as `clFlowCard::Draw`, last in the file (lowest
address); `PrintJob` got its third virtual `Draw`. The TU now owns extab
800131A4.., `.rodata` 80399870..8039A5A0, `.data` 8049A890..8049AA00 and
`.sdata` 806CFD90..806CFDB0; the autodata files `rodata_80399870.c`,
`data_8049A890.c`, `data_8049A9DC.c`, `sdata_806CFD90.c` and the old
`extern:` renames for the jump tables, vtables and pool strings are gone.

- The explicit pool data (keyboard tables, Shift-JIS strings) is defined in
  the TU in address order; it comes out first, as in the target. The two
  string-pointer tables and `KeyTable g_kanaMarkTables[4] = { 0 }` (an
  initialized aggregate stays in `.data`; the sinit fills it) are defined
  too. The CardBuy debug strings are literals again: the compiler addresses
  them from the section base (`clFlowCard_rodata_80399870 + 0xACC`) by itself.
- The MSL exception classes' local base lists, records and weak tables are
  dropped at link (the weak tables are renamed to the kept copies); only
  their names stay in `.rodata`, as in the target. So the lane 3 worry about
  exception locals is settled: nothing to do.
- `reserve`/`assign` of `__vector_imp<KeyGroup>` must not be emitted (their
  length-error strings are not in the target). GC/2.6 rejects explicit
  instantiation of single members ("illegal explicit template
  instantiation"); an unused `template <> inline` specialization of the two
  members before the class instantiation keeps them out (marked fakematch).
- String pool order. Literals inside functions are allocated when their
  function is generated, in address order; class names of tables when the
  table is generated (clFlowCard first, clStringNode last); dynamic_cast
  probes and namespace-scope initializers at parse time, before all of
  those. The target has NameCheck/name_entry.hpp right after the class
  names, so two unused `static const char *const` initializers allocate them
  at parse time (this keeps the base-relative offsets of the CardBuy
  strings right), and `tools/data_order.json` (removed 12-27: no unit needs reordering after compiling, 077e71947) moves clFlowCard/clFlowProcess
  in front of them and clStringNode/clMenuNode/clSpriteNode behind the
  CardBuy strings. `"nsMenuUtil::clSpriteNode"` (the original emitted that
  weak table here; only the name survived) comes from a never-called static
  function's literal (the linker drops the function). All three marked
  FAKEMATCH in the source.
- Jump tables: target order CoinWait_Update, CardEntry_Update, CardBuy_Update,
  CardRead_Update; deferred mode gives address order. `tools/data_order.json` (removed 12-27: no unit needs reordering after compiling, 077e71947).
- `tools/reorder_data.py` (removed 12-27: no unit needs reordering after compiling, 077e71947) learned `"_align4": [names]`: the 8-alignment
  guess (8-aligned start + 8-multiple block) was wrong for strings and jump
  tables that merely started on 8 here.
- Not clang-checkable as before (the TU includes `<memory>`/MSL vector).

### clNameDisp + clNoDisp: 7 units merged into clNameDisp.cpp (lane 2, landed 2026-12-02)

(2026-12-27: the "ten-slot clCounterInterface" below was wrong. 0x804EE898 is
clFloatCounter's base list followed by two dropped weak tables; see
docs/thread_tips.md, "clNameDisp: dropped weak tables between kept locals".)

- One TU 0x80245834..0x80246460 (was HudSelectionStep.c,
  HudSelectionUpdate.cpp, FlowAdvance10.c, HudFlow20Update.cpp,
  HudFlow20Factory.cpp, HudFlow20Dtor.cpp, AdvanceCardCtor.cpp and the
  autodata data_804EE88C.c / sdata_806D0840.c / rodata_803EF668.c). It owns
  extab 8001D458..D5C0, .rodata 803EF668..7C0 (SJIS character names, the two
  position tables, the four class names), .data 804EE7C8..8F0, .sdata
  806D0840..860. Both classes derive from `clCDispInterface`
  (`include/game/types/clCDispInterface.h`), each with an out-of-line
  dtor/Update/Draw/Start, a ctor and an `extern "C"` factory.
- GC/2.6 `-Cpp_exceptions on -use_lmw_stmw on -RTTI on -rostr -inline
  deferred,auto`, source written highest address first (as clRecDisp). The
  order matters for more than the text: the clNameDisp ctor addresses its
  table and both label tables through ONE section base (`...data.0`, r31,
  table at +0x74). With the source in address order the table is written
  after the ctor is generated, the ctor names it by symbol, loses the CSE
  and comes out 4 bytes short with one saved register less.
- The 0x3C block at 804EE88C: 12 zero bytes are this unit's weak
  clCDispInterface table, which mwld drops and zero-fills IN PLACE (it is in
  the middle of the section; confirmed by the build, as with clEzTop). The
  0x30 table at 804EE898 {record 806D0850 "clCounterInterface", 0, ten zero
  slots} comes from an ASSUMED dead-stripped user (matching_rules §0):
  `class clCounterInterface` with an inline ctor and ten pure virtuals, a
  `clCounter` keyed elsewhere (so no table of its own here), and
  `static void *ProbeCounter() { return new clCounter; }` placed last in
  the source (generated right after clNameDisp's functions). That gives the
  table, record and name in exactly the target places with no reorder. The
  table is renamed `clCounterInterface_vtable_804EE898` (unique, so the link keeps it next to
  HitMessageOverlay's 3-word `__vt__18clCounterInterface`); the dead
  function's only other reference, `__vt__9clCounter`, is renamed onto
  `__vt__8clNoDisp` so the link resolves before the function is stripped.
  Other positions of the probe put the table BEFORE the clCDispInterface
  one. Which real function used the counter is unknown.
- The clNoDisp Update permuter fakematch (`(unsigned)index & 0x7FFFFFFF`)
  is kept as it was.
- The clNameDisp dtor frees the text with `if (text)
  MemoryManager_TimedFree(text)`; `delete text` calls TextManager's dtor.
- Removed the view headers HudSelectionPrivate.h, HudFlow24CtorPrivate.h,
  HudFlow20Private.h, HudFlow24Private.h (no other users).

### clFlowBtPlease: 6 units merged into clFlowBtPlease.cpp (lane 2, landed 2026-12-01)

`game/clFlowBtPlease.cpp` replaces `fn_801D1800.cpp`, `fn_801D1890.cpp`,
`fn_801D1D9C.cpp`, `ranking_display.cpp`, `anon_801D286C.cpp`,
`anon_801D2F0C.cpp` and the autodata `sdata_806CFE78.c`, `data_8049B530.c`,
`rodata_8039C55C.c` (0x801D1800..0x801D3480). Real classes
`clFlowBtPlease : clFlowProcess` (cup banner and player plates before the race) and
`nsFlowBtPlease::clPlayerPlate : nsMenuUtil::clMenuNode` (one player's
plate with the driver model). The four hand views (RankingFlow,
RankingFlowView, RankingOwner, the Draw__14clFlowBtPleaseFv owner; RankingSpriteOwnerCtor
and RankingSpriteOwnerView) and the private headers RankingFlow_private.h,
RankingDisplayBase_private.h, RankingDisplayDispatch_private.h and
RankingCtorTables_801D286C.h are gone.

- **Flags.** GC/1.3.2, `-RTTI on -rostr -inline deferred -use_lmw_stmw on`,
  definitions highest address first. The compiler then emits `.data`
  (the two name tables, the base lists and both tables), `.sdata` (records
  clFlowProcess, clFlowBtPlease, clMenuNode, clPlayerPlate) and `.rodata`
  (tables, then "clFlowBtPlease", "clFlowProcess", "cone.dat", the plate
  name and "nsMenuUtil::clMenuNode") in target order with no reorder.
- RankingTween_ctor is the out-of-line constructor of the tween (`RankingTween`),
  defined between the plate's Draw and its destructor; an inline one comes
  out after its first user instead.
- clMenuNode is keyed in RankPanel (inline dtor, out-of-line Update/Draw),
  as in clFlowGpPlease.cpp. The row classes clStringNode / clSpriteNode /
  clFilterNode are declared here with out-of-line dtor and Draw (keyed
  elsewhere), so this unit emits no table for them.
- **What the original's inline row classes left behind.** The original
  defined the three row classes inline, so it emitted their weak tables,
  base lists, records and names. mwld zero-filled the dropped tables in
  place, kept the base lists and the pooled names, and the records are not
  in the target `.sdata`. Those leftovers are now spelled out in
  `autodata/data_8049B550.c` (three base lists {clMenuNode record, 0, 0},
  three zero tables, six more zero words) and `autodata/rodata_8039C600.c`
  (the three names and a zero word). Nothing references them, so
  `config/GNLJ82/config.yml` lists both under `force_active` (the first use
  of that key). The clMenuNode record is renamed `global:clMenuNode_RTTI_806CFE88` so
  the base lists can point at it. A real inline definition would need our
  mwld to zero-fill dropped weak tables instead of removing them, and the
  records would still come out of a GC/1.3.2 compile.
  (12-27: the row classes are whole in types/clMenuNode.h, bodies included, in every unit.) **12-24 (fable thread): done that way.** Our mwld does zero-fill them,
  and it drops the three records because they are the last objects of the
  unit's .sdata. The unit declares the three row classes with inline
  virtuals it never defines (clSpriteNode's destructor,
  NSMENUUTIL_STRINGNODE_INLINE, no NSMENUUTIL_FILTERNODE_EXTERN): their
  Draw functions' literals (640, 480, 255) are not in this unit's pool,
  so the bodies were not seen here. clMenuNode's Update and Draw are
  inline too (in every unit since 12-27): its weak table is the five zero words
  at 0x8049B5B0, and the unit's .data ends at 0x8049B5C8. Both autodata
  files and their force_active entries are gone.
- Kept as before: the clPlayerPlate argument computation in the
  clFlowBtPlease constructor (fakematch: the screen nibble is read through
  an integer address); the list stays the hand-written DoublyLinkedList
  (`RankingFlowList`, out-of-line ctor DoublyLinkedList_Init, inline dtor
  with the erase in the innermost `if (this)`).
- `tools/extab_order.json` lists the unit's extab entries: the plate
  destructor's entry comes before Update/Draw in the target.

### nsCarBodyDamage: 20 units merged into CarBodyDamage.cpp (lane 2, landed 2026-12-01)

Update 2026-12-22: the unit is NOT deferred and has no
`tools/data_order.json` (removed 12-27: no unit needs reordering after compiling, 077e71947) entry any more. Functions are in address order,
`~clDamageAction` is inline, the two `Work` members and `Snap` are inline
(docs/thread_tips.md, "data_order.json units, 12-22"). Where the text below
says `-inline deferred`, reverse order or data_order, it describes the
earlier form.

`game/CarBodyDamage.cpp` replaces `ItemEffect_BossGrab.cpp` ..
`ItemEffectTicks.cpp` (0x80052FB0..0x80056150: the ItemEffect*_Init /
_Dtor / _TryArm units, `ExplosionTumble_Init (now `nsCarBodyDamage::clFlyDamage::Start`).cpp`, `ItemEffect_TornadoLift.cpp`,
`ItemEffectImpact_TryArmInit (now `nsCarBodyDamage::clDamage::Start`).cpp`, `KartItemSubObject_Ctor/Dtor.cpp`,
`ItemEffectTicks.cpp`). Real classes: `nsCarBodyDamage::clDamageAction`
(pure Init/Tick, virtual dtor; its table has zero slots) and the five
actions clDamage (impact), clTornadoDamage, clFlyDamage, clSlipDamage,
clTractorBeamDamage, owned by `C7ItemOwners` through `C7Owner<T>`. The
compiler emits all six tables, base lists, RTTI records and names.

- **TU bounds.** The block's `.rodata` is the Ticks initializer templates
  (802EDB20..) then the six names (..802EDC30); `.data` 803F76B8..803F776C
  is only class data; `.sdata` 806CEE20..806CEE50 the six records. The
  zero 0x14 bytes after clDamage's table and everything from 802EDC30 /
  803F776C on belong to the next TUs (autodata carved). The
  `ItemStateGuard_*` units at 0x80052F20 are not part of it (the
  `auto_ONKARTHIT_block` side: clCarObject / clCollPlayer, see below).
- **GC/2.0**: every unit matches as C++ under GC/2.0 with `-inline
  deferred` (2.5..2.7 break BossGrab, ExplosionTumble_Init (now `nsCarBodyDamage::clFlyDamage::Start`) and
  TryArmInit; 1.3.2 breaks BossGrab, TornadoLift and Damp_TryArm). No
  `-use_lmw_stmw`.
- **Reverse source order.** The five derived dtors are out of line and
  defined between the C7ItemOwners ctor and dtor (implicit ones land
  elsewhere: clTractorBeamDamage's came out first in the TU).
  `clFlyDamage::Snap` (inline, two `Vec3f` aggregate locals) must be
  defined after the tornado functions: its initializer templates follow
  theirs in `.rodata`.
- (Solved 2026-12-02 by `-sym on`, no text_order entry.) The weak
  `C7Owner<T>` dtors of the damage, tornado, fly and slip owners are
  generated right after the C7ItemOwners ctor (their extab entries are
  there in the target too) and sit behind the Tick functions because they
  are game/C7ItemOwnersPrivate.h's .text. The spin owner's dtor is
  generated too, never referenced, and dead-stripped.
- FAKEMATCH (`tools/data_order.json` (removed 12-27: no unit needs reordering after compiling, 077e71947)): the class data come out as clDamage,
  Tornado, Fly, Slip, Tractor (names with clDamageAction second, records
  with clDamageAction first); the target has the derived classes in the
  opposite order and, in `.data`, clDamageAction's table between Tornado
  and clDamage. Same stack-order effect as clIntCounter.
- (12-24: `autodata/data_803F776C.c` is gone; the zero bytes are padding
  in front of KartItemRender.cpp's 32-aligned image.) Earlier note:
  `autodata/data_803F776C.c` (the zero tail + KartItem_FlushRender's image
  descriptor) starts on a 4-byte boundary: added to `DATA_ALIGN4_TUS`.
- Layouts (2026-12-03, lane 1): the Init bodies and the arming helpers
  (BossGrab, the TryArm functions, ExplosionTumble_Init (now `nsCarBodyDamage::clFlyDamage::Start`), TornadoLift,
  TryArmInit) use the classes; their C views are gone. Every action but
  clSlipDamage holds a start pose matrix (FxMatrix at 0x14/0x1C/0x24) whose
  translation is the action's position, then the current matrix; the
  arming helpers take C7ItemOwners, whose last word is the running action
  (`active`). Any change to the unit's declarations renumbers its `@`
  objects: compile without the postprocess, read the new numbers and
  shift the "@N" keys of tools/extab_user_renames.json by line.

### clCGame in MiniGameBase.cpp (GC/1.3.2, 2026-12-01, lane 3)

**Later the same day**: `MiniGameBase.cpp` was merged into `src/game/MiniGame.c` (now `src/game/clCGame.cpp`) together with `NokoNokoChallenge_GetCoinDivisor.c` and the head of `ZoneList.c` (one translation unit 0x80122E80..0x8012347C, `-inline deferred`, static initializer __sinit_MiniGame_c compiler-generated; docs/regalloc_patterns.md section 121). The class text below is unchanged apart from the file name; `Update` and `Draw` are now defined in that unit.

`clCGame : clJobRunner` (float x4) now lives in `MiniGameBase.cpp`, flags
`-Cpp_exceptions on -RTTI on -rostr`. `~clCGame` is declared first, so it is
the key function and this unit emits everything: `.rodata` 803558A8
("clJobRunner"), `.data` 8048E138..158 (base list + vtable, was autodata
data_8048E138.c), `.sdata` 806CF460..470 (the two RTTI records, carved out of
sdata_806CF3C0.c) and `.sdata2` 806D6E38 ("clCGame", carved out of
sdata2_806D5658.c; the tail is the new `sdata2_806D6E40.c`, now `sdata2_806D6E50.c`).

- The earlier attempt thought the class needed MiniGameBase + MiniGame +
  ZoneList merged into one TU because of the `.data` order (table, then the
  factory jump table, then the zone tables). It does not: the units stay
  separate and the link order gives that `.data` order by itself.
- Update/Draw are still the plain functions Update__7clCGameFv/DC in GC/2.7
  `ZoneList.c`; the vtable reaches them through renames
  (`Update__7clCGameFv` -> Update__7clCGameFv, `Draw__7clCGameFv` -> Draw__7clCGameFv).
  Making them real members means reversing ZoneList.c, not needed for the
  table.
- Byte-identical on the first build; no fakematch.

### csSceneCoinMilage.cpp: the coin-mileage family (GC/2.6, 2026-12-01, lane 3)

The 31 `anon_8021F088*` units, `fn_80224EBC.c` and four autodata units
(`data_804EDE38.c`, `data_804EDE80.c`, `rodata_803C6CBC.c`,
`sdata_806D04D0.c`) are one TU again, `game/csSceneCoinMilage.cpp` (the
name is the `__FILE__` string the scene prints). It owns .text
8021F088..80224ECC, .rodata 803C6610..6E58, .data 804EDE38..DF08 and .sdata
806D04D0..0508. Compiler-emitted: clCSSceneCoinMilage (base
clSceneInterface), clGetCoinLine, clGetSumLine, clCoinPerfect, clGetCoinSum
(base nsMenuUtil::clMenuNode), all base lists, RTTI records and names.

How the layout came out (all from the compiler, no table payload):
- `-inline deferred,noauto`, definitions in reverse address order. `auto`
  inlines the clGetCoinLine constructor into StateLines; `noauto` keeps all
  40 functions at their target sizes.
- Deferred mode writes the strong tables in the order their key functions
  are generated (address order): clCSSceneCoinMilage declares `Draw` first,
  so its key is Draw (80221104) and its table lands before Update's jump
  table; clGetCoinLine declares `Update` first (key 80224260), so its table
  comes after the jump table, followed by SumLine/Perfect/CoinSum.
- `~clGetCoinLine` is inline: the target inlines it into `~clGetSumLine`
  and emits the out-of-line copy (__dt__13clGetCoinLineFv) right after the first
  user, the clGetSumLine constructor. The NextWnd/ItemWnd constructors are
  ordinary out-of-line functions.
- nsMenuUtil::clFilterNode is fully inline (as in clFlowGpPlease.cpp): the
  constructor makes its weak table, which allocates "nsMenuUtil::clFilterNode"
  and then "nsMenuUtil::clMenuNode" in the target spot. mwld drops the weak
  table, its base list and record entirely (nothing left in .data/.sdata,
  not zero-filled), as well as the copies of its dtor/Draw.
- The node list is the real MSL `std::vector<clMenuNode *>` and the sprite
  holders `std::auto_ptr<Sprite>`: the instantiation puts the
  `vector::insert` / `vector::at` texts and the std exception names at the
  end of .rodata exactly as in the target; the weak vector/exception tables
  and records at the end of .data/.sdata are dropped by mwld.
- The explicit pool objects (kOrigin, kLineY, kItemPoses, zero aggregates,
  kDigitPositions) stay file-scope statics; the old explicit strings
  (scene/base names, debug texts, "mario_coin.dat") are now literals and
  compiler names.

Fakematches / tooling:
- (Removed 2026-12-02) tools/text_order.json (removed 12-27: no unit needs reordering after compiling, 077e71947) used to move the weak
  FadeTrack constructor (fn_80224EBC) to the end. Now FadeTrack lives in
  `game/CoinMilageFadeTrack.h` and the unit has `-sym on`: the header's
  .text section is created after the main file's, so the constructor lands
  last naturally. (Defining the inline after its last user without -sym on
  did not move it.)
- MWCC gives the extab entry of clCSSceneCoinMilage::Draw 8-byte alignment
  in .comment, so mwld padded 4 bytes before it. New renames option
  `"#align4": "extab:syms"` (tools/postprocess_extab_user.py passes `syms`
  to postprocess_data_align4_keep_comment.py) pins the extab symbols to 4.
- The .sdata2 floats stay externs into `autodata/sdata2_806DAE20.c`.
- clang check: needs the MSL headers (same as clFlowCard_Update (now `clFlowCard::Update`).cpp).

### clEzNamCam2 family in NamCamFlow.cpp (GC/1.3.2, 2026-12-01, lane 1)

The photo-taking scene is one TU, `game/NamCamFlow.cpp`, 0x801F2B70..0x801F4EB0
(`SceneListOperations.cpp` merged in), `.rodata` 0x803BDF20..0x803BE6BC,
`.data` 0x804E529C..0x804E53B0, `.sdata` 0x806D0010..0x806D0050 (four
autodata files gone). Flags `-RTTI on -rostr -inline deferred,auto`.

- Classes: `clEzNamCam2 : clNamcamMenuInterface : clSceneInterface` (the old
  NamCamScene / NamCamBase / NamCamRoot), `clEzNamCamCount :
  clMnTaskInterface` (the "3, 2, 1" digits, old NamCamCountdown; `Finish` is
  the inline `delete this`, Finish__15clEzNamCamCountFv), `clYTaskManager<clMnTaskInterface>`
  (new shared header `game/types/clYTaskManager.h`: ~ inline, Update/Draw
  pure, KillAll/Find/Add = MnTaskManager_KillAll/4DC0/4DF0 defined out of the class in
  this unit) and `clMnTaskManager` (declared here only: Update/Draw declared
  before the destructor so the key function is Update, keyed in the popup
  unit; this unit's ~clMnTaskManager is __dt__15clMnTaskManagerFv). The counters are
  declared under their real names (clCounterInterface / clIntCounter /
  clFloatCounter) so their names land in the pool.
- `__dynamic_cast(task, 0, __RTTI__15clEzNamCamCount, lbl_806D0020, 0)` is
  `dynamic_cast<clEzNamCamCount *>(clMnTaskInterface *)`.
- The pool has a dead class: "clEzNamCamDebug", eight floats and four
  "PHOTO SCALE/POS X/POS Y/FRAME SCALE" strings that nothing references.
  `clEzNamCamDebug : clNamcamMenuInterface` with a Draw that prints them is
  defined (never constructed); mwld strips its code, table and record and
  keeps the pooled names, as in the target. Its class action is what puts
  "clSceneInterface"/"clNamcamMenuInterface" before the PHOTO strings and
  clEzNamCam2's base list, table and name last: every `.data`, `.rodata`
  and `.sdata` object then comes out in target order with no reorder.
- Our mwld removes dropped weak objects; the original zero-filled them. This
  unit's three weak counter tables (3 words each) are the nine zero words at
  0x804E529C (the "owner unknown" words of the clIntCounter note); they are
  spelled out as a force_active array (FAKEMATCH), `.data` pinned to 4
  (`#align4`).
- `clEzNamCam2::Update` goes through `#define self ((NamCamFlow *)this)` (a
  local alias moved the first `mr r31,r3`, as in CharaSelect). The new list
  member type has an out-of-line ctor (`DoublyLinkedList_Init`), which the
  inlined clMnTaskManager ctor calls.
- (Solved 2026-12-02, no text_order entry.) `-sym on`: the counters moved
  to game/NamCamCounters.h (their weak dtors were creating the
  NamCamFlow_private.h section early) and KillAll/Find/Add are defined at
  the end of game/types/clYTaskManager.h under `CLYTASKMANAGER_MEMBERS`
  (only NamCamFlow.cpp defines it). The header's section is created by the
  weak ~clYTaskManager, then the inline `Finish` creates
  NamCamFlow_private.h's: the target's order.
- (extab_order removed too, 2026-12-02.) The target's extab order follows
  from: the six holder destructors inline in their classes (four are
  generated first, by the flushes of the clNamcamMenuInterface /
  NamCamCapture / NamCamBuffers / NamCamImage constructors, now defined at
  the end of the file; ScaleHolder's and ListHolder's at their users);
  clEzNamCamCount in game/NamCamCountTask.h; ~clMnTaskManager (strong, at
  0x801F4BA0) in src/game/NamCamFlow_mntask.inc, included between the
  clEzNamCam2 constructor and destructor; and NamCamListHolder owning a
  `clMnTaskManager *` (with the base pointer, ~clYTaskManager was generated
  right after ~clEzNamCam2 instead of after the constructor).

### clCarObject, clCollPlayer, teSingleton<clCollPlayer> (car.cpp, GC/2.6, 2026-12-01, lane 1)

The hit block (0x8004A238..0x80052F20) stays one TU (C with C++ islands);
the three classes are now real and the compiler generates their tables,
base lists, RTTI records and names, clCarObject's `this -= 12` thunks and
the weak `teSingleton<clCollPlayer>` destructor. main.dol unchanged.

- `class clCarObject : public clItemBoxResponder, clHitReaction` (bases as
  in `clEnemyThink.cpp`; clItemBoxResponder is keyed in clItemBoxResponder_Dtor.cpp,
  clHitReaction in WarpZone_Dtor.cpp). The bases' slots are named as in
  clEnemyThink, with clHitReaction's Method1 called PlayHitSE here.
- **Key function and the appended overriders.** The overriders of the
  private base's virtuals are appended to the primary table in the
  *derived class's declaration order*, and the table is generated only in
  the unit that defines the first declared virtual. The target order
  (OnItemHit, PlayHitSE, OnKartHit, CancelItem, GrantItem) therefore makes
  `ApplyIncomingItem` (CarObject_OnItemHit, 0x510) the key: it is now a
  member (`#define self ((KartItemOpsView *)this)` around the old body,
  compiler extab instead of the hand-written one). PlayHitSE is a member too;
  Respond, the destructor (KartItem_Dtor (now `clCarObject::~clCarObject`)), Collide, CancelItem and GrantItem
  stay C/extern "C" view functions, and their mangled member names are
  renamed to the C names. mwld resolves such a renamed undefined reference
  to the defined C symbol of the same object without trouble.
- `class clCollPlayer : public teSingleton<clCollPlayer>` (the kart list for
  the kart-kart sweep; g_carObjectList is the singleton pointer). Its
  `std::list` member is three structs (storage, base, list), each with an
  inline destructor, which gives the three nested `this` checks of
  CarObjectManager_Dtor (now `clCollPlayer::~clCollPlayer`); the storage constructor calls StlList_InitEmpty,
  so the inlined constructor in CarObject_Init gets no extra cleanup action
  (calling it from the most-derived list constructor adds one). The list
  destructors also come out as unreferenced weak copies, which the link
  strips (their extab entries are at the tail of tools/extab_order.json).
- `-RTTI on -rostr` added to the unit. GC/2.6 (and 2.7, 3.0a3) puts every
  class's tables and names at the end of the unit; the target has
  clCarObject's base list + table before the jump tables and its names before
  CarObject_MainUpdate's string, i.e. emitted at the key definition.
  FAKEMATCH: tools/data_order.json (removed 12-27: no unit needs reordering after compiling, 077e71947) moves `.data`, `.rodata` and `.sdata`
  objects back, tools/text_order.json (removed 12-27: no unit needs reordering after compiling, 077e71947) moves the six thunks and the weak
  teSingleton destructor to their places.
- tools/reorder_data.py (removed 12-27: no unit needs reordering after compiling, 077e71947) now decides 8-byte alignment from the object's own
  size (st_size), not from the size with the padding after it: the 0x37-byte
  exception type string lbl_802EDAA4 started on 8 in our object, owned 0x38
  bytes and was moved onto an 8-byte boundary.
- The data objects took over the autodata files data_803F75D0.c,
  data_803F7690.c and the records of sdata_806CEDF8.c (unit `.data`
  0x803F75D0..0x803F76B8, `.sdata` 0x806CEE00..0x806CEE20).
- Left as before: std::length_error / logic_error / exception (tables in
  `autodata/data_803F56D0.c`, names in this unit's pool).

### clGame + teSingleton<clGame> (clGame.c, GC/1.3.2, 2026-12-01, lane 1)

`src/game/clGame.c` (now `src/game/clGame.cpp`) replaces `NameCheck_CardName.c`, `RaceSys_8009B98C.c`,
`RaceScene_GetPerspFovyForCup.c`, `SetCourseParams.c` (itself 14 merged
parts) and `autodata/data_8040DE94.c`; main.dol unchanged. One TU,
0x80099994..0x8009DD64: the name "teSingleton<clGame>" sits at the end of
the card-name check's .rodata, "clGame" in .sdata2 among its strings, and the
banned-word tables (.data 0x8040E450) sit between SetCourseParams' table and
the class tables.

- **Deferred** (base list, clGame vtable, weak teSingleton vtable after all
  .data). Flags `-Cpp_exceptions on -RTTI on -rostr -inline deferred` (12-04: was
  `deferred,noauto`; the unit builds identically with auto inlining).
  The file stays a .c with C++ regions (`C_REGION`, `#pragma cplusplus`);
  only the class code is C++. The functions were moved into reverse address
  order part by part; the data definitions were moved to the top, in
  address order.
- **New rule: under `-inline deferred` `#pragma exceptions` has no per-function
  effect.** Every function gets the state at the end of the file (tested on
  a two-function file, C and C++). The "exceptions off" parts of
  SetCourseParams.c were therefore an artefact of the split; with the flag on
  for the whole unit the compiler emits exactly the target's 15 extab entries
  (leaf functions get none). `#pragma use_lmw_stmw` still works per function.
- The weak `teSingleton<clGame>` destructor follows
  RaceContext_EnsureSingleton in the target, not the constructor; an explicit
  specialization defined there gives the place, as in clRankLog (the
  `auto_inline on` around it went with `noauto`, 12-04). Its extab entry comes before EnsureSingleton's
  (`tools/extab_order.json`).
- `~clGame` deletes the clRankLog singleton through its virtual destructor;
  the hand-written extab of the old RaceContext_Dtor part is gone.
- Port: mkgp2-pc `port/patches/src/game/SetCourseParams.c.patch` (gold kart
  model fallback in GetKartModelNameEntry) has to move to `clGame.c` when the
  port takes this commit.

### clRankLog + teSingleton<clRankLog> (ranklog.cpp, GC/1.3.2, 2026-12-01, lane 1)

`src/game/RankLog.cpp` replaces `RankLog.c` (1800 lines of C),
`RankLog_UpdatePerFrame.c`, `TitleTracker_Dtor.c`, `TitleTracker_Stubs.c` and
the data-only `autodata/data_80411B18.c`; main.dol unchanged. The file name
is in the game's own error strings ("game/ranklog.cpp Line.719").

- **Deferred.** The .data order is the unit's tables, then base list,
  clRankLog vtable, weak teSingleton vtable; names derived first. Flags
  `-RTTI on -rostr -inline deferred,noauto -use_lmw_stmw on`; the 76 C
  functions were moved in reverse address order by a script (plain
  `deferred` inlined DateTitle_GetMonthSeasonIndex into
  TitleCheck_MidpointMilestone; `noauto` fixes it).
- **The weak teSingleton destructor sits mid-unit** (0x800A7500, after
  DateTitle_GetMonthSeasonIndex), not after the constructing
  GetOrCreateSingleton where the compiler would put it. An explicit
  specialization `template <> teSingleton<clRankLog>::~teSingleton() {}`
  defined at that place (with `#pragma auto_inline on/reset` so that
  ~clRankLog still inlines it) gives the position, as in clItemBoxManager.
  Possibly the original had a function there that the linker dropped.
  Superseded 2026-12-02 (no extab_order entry): the unit has `-sym on`;
  the specialization is in src/game/RankLog_singleton.inc, included right
  before ~clRankLog (so it is generated right after it, as the target's
  extab says), and the title checks (TaTitle_CheckAllCoursesRecorded ..
  DetermineNameId) are in src/game/RankLog_titlecheck.inc. Sections in
  creation order give the target's text: the main file (ending with
  DateTitle_GetMonthSeasonIndex, now defined above the title checks so it
  is generated last), the base destructor, the title checks.
- **C to C++ differences that changed code:** `int lr = a == 1;` gives a
  `bool` that is masked (`clrlwi 24`) after cntlzw/srwi; `a == 1 ? 1 : 0`
  gives C's int (3 sites). `pos = constVec;` copies floats, while
  `Vec pos = constVec;` (initialisation) copies words like the C did.
- **The "NameEntry" table was four objects**: 38 name pairs, then the
  per-mode title-check arrays (GP 32, TA 16, battle 40; total 0x290). As
  separate arrays the compiler keeps the .data and .rodata anchors in
  r30/r31 in DetermineTitle like the target; one `tbl` pointer local
  swapped them.
- The string literals after the RTTI names had been explicit arrays in
  `RankLog_rodata.inc`; they are literals in the code again, the rest of
  the .inc stays explicit (it comes before the names).
- `.sdata` 806CF228..806CF238 (the two RTTI records) carved from
  `autodata/sdata_806CF1C0.c`; `g_warpDashMgrs` is `autodata/sdata_806CF238.c`
  behind the unit.

### clCTaskManager in clCTaskManager.cpp (GC/1.3.2 + MSL, 2026-12-01, lane 3)

The `.data` 804ECA88..804ECB58 and the two string pools show two TUs, not
one: the clTimeupDisp TU (0x8020E2D8..0x8020F02C, still the hand-split
`anon_8020E2D8.cpp`, `fn_8020E388.c`, `fn_8020E3AC.c`, `anon_8020E3D0*.cpp`)
owns pool 803C35F0..3670 and records 806D0358..0388, including its own
`clYTaskManager<clCTaskInterface>` name + record and the weak table 804ECAC0;
clCTaskManager's TU (0x8020F02C..0x8020F220) owns a second copy of that name
(803C3680) and record (806D0388), its own name (803C3670), the base list
804ECB38 and the vtable 804ECB44.

`src/game/clCTaskManager.cpp` (replaces `anon_8020E3D0_sort.cpp`, `_nm1.cpp`
(GC/2.6), `_update.cpp` and three autodata files) defines Update, Draw, Sort
in reverse address order with `-inline deferred,noauto` and the real
`std::list<clCTaskInterface *>` (`include/game/types/clCTaskManager.h`). It
builds the same under GC/1.3.2 and GC/2.6; the unit uses the game default.

- The destructors are inline (`~clCTaskManager() { KillAll(); }`,
  `~clYTaskManager() { KillAll(); tasks.clear(); }`), so the key function is
  Update and the strong vtable lands here. Their weak copies (and the two
  `__list_deleter::erase`) are renamed to the clTimeupDisp TU's
  __dt__14clCTaskManagerFv / TaskListBase_dtor (now `TaskListBase::~TaskListBase`) / fn_8012215C / DoublyLinkedList_EraseRange and
  mwld drops them, as it drops the weak clYTaskManager table (renamed to
  clTimeupDisp_data_804ECAC0). Both destructors compile byte-identical to the target here.
- Sort matched only with `ta`, `tb` declared first and `tb = *b` assigned
  before `ta = *a` (the same order the hand version had).
- The header takes `clYTaskInterface::CanDraw`/`CanUpdate` from
  `game/types/clCpopTasks.h`: adding them to `clRaceCountNum.h` shifted the
  extab of `resultscene.cpp` by 4 bytes (it includes that header).
- `clYTaskManager<clCTaskInterface>` (804ECAC0) landed next with the
  clTimeupDisp TU, see the following section.

### clTimeupDisp in clTimeupDisp.cpp (GC/1.3.2 + MSL, 2026-12-01, lane 3)

`src/game/clTimeupDisp.cpp` (0x8020E2D8..0x8020F02C) replaces
`anon_8020E2D8.cpp`, `fn_8020E388.c`, `fn_8020E3AC.c`, `anon_8020E3D0.cpp`,
`anon_8020E3D0_nm2.cpp` (which kept every vtable out of the TU with dummy key
slots and a twin class for ~clYTaskManager) and three autodata files. Real
classes clTimeupDisp, clTimeupTime, clTimeupInterface, plus the template
members clYTaskManager<T>::Add / KillAll; the weak clYTaskManager table,
~clCTaskManager, ~clYTaskManager and ~VHolder<clCTaskManager> come out of the
compiler here. Every function compiled byte-identical at the first try once
the helpers were natural (`int Count() { return tasks.size(); }` for the two
signed `<= 0` / `> 0` tests, the local `clCTaskManager *l = list.p;` in the
inline clTimeupDisp ctor).

- Generation order: the target's extab blobs are not in address order while
  extabindex is (the linker sorts extabindex). The extab order is Disp
  Draw/Update/Finish/Unload/Preload, the factory, then the inline functions
  it needs (~VHolder<clCTaskManager>, ~clCTaskManager, ~clYTaskManager),
  ~clTimeupDisp, clTimeupTime Update/Finish, ~clTimeupTime, the clTimeupTime
  ctor, ~clTimeupInterface, then the template members KillAll and Add at TU
  end. That is exactly what `-inline deferred,noauto` gives for the source in
  reverse of that order, and our extab comes out identical. The code itself
  is in another order (ctor, ~clTimeupInterface and the inline functions
  before ~clTimeupTime, which is last). Solved 2026-12-02 with `-sym on`
  (no text_order entry): Add/KillAll are defined at the end of
  game/types/clCTaskManager.h (under CLCTASKMANAGER_MEMBERS), so they share
  that header's section with ~clCTaskManager/~clYTaskManager, and
  ~clTimeupTime stays the non-inline key function but is defined in
  src/game/clTimeupDisp_dtor.inc, included at its old place: its section is
  created when it is generated, after the headers', so it lands last.
  ~clTimeupInterface stays in the main file, right after the ctor.
- Data: the target allocates names, records and tables as Disp (with Y and
  C), YTM, then Time (Interface base list, Time base list and table) and the
  Interface table. Solved 2026-12-22 without `tools/data_order.json` (removed 12-27: no unit needs reordering after compiling, 077e71947):
  `clTimeupInterface::~clTimeupInterface()` is defined out of the class,
  not inline, right in front of the clTimeupTime constructor. That makes it
  clTimeupInterface's key function, so the class is queued when the
  definition is read, before clTimeupTime (queued at ~clTimeupTime); the
  queue is emitted last in, first out after clTimeupDisp, which gives the
  target's tables, records and names. The unit flag is now plain
  `-inline deferred`: the default inliner expands the destructor in
  ~clTimeupTime as the target has it (with `noauto` it stays a call,
  0x1C8 bytes instead of 0x1F0), and nothing else in the unit changes. The
  weak clYTaskInterface / clCTaskInterface tables are renamed to
  __vt__16clYTaskInterface / __vt__16clCTaskInterface and dropped by mwld;
  the unnamed std::list / alloc_ptr destructors the compiler emits are
  unreferenced and dead-stripped.
- This settles the old note in `docs/thread_tips.md` (thread B, 2026-11-07)
  that called 0x8020E2D8..0x8020F220 one TU: the second
  `clYTaskManager<clCTaskInterface>` name and record belong to
  clCTaskManager.cpp, which builds byte-identical as its own TU.

### clFloatCntScheduler / clCntSchedulerInterface in clYokome.cpp (GC/2.6, 2026-12-01, lane 3)

`anon_80209FA4.cpp`, `_nm1`, `_nm2`, `_set`, `_nm3`, `_tail` and the autodata
pieces 0x806D02F8..0308, 0x804EC808..0828 and 0x803C2DA8..2E4C are one TU,
`src/game/clYokome.cpp` (`-inline deferred`, `-RTTI on`, `-rostr`). The extab
blob follows the address order, so the definitions run in reverse address
order and no `extab_order`/`text_order` entry is needed.

- The real classes are in `game/types/clFloatCntScheduler.h`:
  `clCntSchedulerInterface` (inline ctor and virtual dtor, pure `Done`/`Update`,
  `bool loop`) and `clFloatCntScheduler` (`head`, `cur`, `VHolder<Tween>
  tween`; inline dtor; `Done`/`Update` out of line, so the vtable 0x804EC814,
  the base list 0x804EC808 and both records come from this TU). The old
  `FadeSeq`/`FadeSeqBase` views are gone.
- `Tween::Set` is non-inline here and still auto-inlined into the ctor and
  `Update` by deferred inlining; the split `_nm1`/`_set` pair only existed to
  get the inline and the out-of-line copy in separate units.
- The weak copies this TU emits are renamed to the copies mwld already keeps
  and drop out: `~clFloatCntScheduler` = __dt__19clFloatCntSchedulerFv,
  `~clCntSchedulerInterface` = __dt__23clCntSchedulerInterfaceFv (with its table __vt__23clCntSchedulerInterface),
  `~VHolder<Tween>` = dtor_801F4A80, `~Tween` = TweenInterp_Dtor (now `clFloatCounter::~clFloatCounter`),
  `~FlowFader` = TweenInterp_VtableTrim, `~VHolder<FadeKey>` = __dt__18clFloatCntScheduleFv.
- `.rodata`: solved 2026-12-22 without `tools/data_order.json` (removed 12-27: no unit needs reordering after compiling, 077e71947). These were
  two units. `clYokome.cpp` (0x80209FA4..0x8020A454) owns .rodata
  0x803C2840..0x803C2DE8: the shared speed table (`game/speed_curves.h`),
  the job names and table (the old autodata file rodata_803C2840.c), the
  names of clYokome and clJobRunner, then Draw's three format strings as
  plain literals (Draw addressed them from the start of the section, which
  the old `JobRodata` anchor struct imitated). `clFloatCntScheduler.cpp`
  (0x8020A454..0x8020AA98, file name ASSUMED) owns the digit tables, the
  scheduler names, table and records. Signs of the boundary: 4 bytes of
  padding to an 8-byte boundary in front of the digit tables, and class
  names in front of literals, which only the first class of a deferred unit
  gets.
- Tween keeps its dummy-key view: the target has no record for it in this
  TU. FadeKey became the real clFloatCntSchedule later the same day (see
  "clFloatCntSchedule / clCntScheduleInterface in clFloatCntSchedule.cpp"). `Tween::Value`/`TweenI::Value` stay the extern "C"
  `Tween_GetValue`/`TweenI_GetValue` (now `clIntCounter::Value`) forms that matched before.

### clFloatCntSchedule / clCntScheduleInterface in clFloatCntSchedule.cpp (GC/2.6, 2026-12-01, lane 3)

Update 2026-12-22: the two interfaces have INLINE destructors
(`game/types/clCntScheduleInterface.h`) and the unit does not defer code
generation; the two real destructors are written in address order. The
unit's copies of the interface destructors, tables and records are weak
and are the ones the linker keeps (first unit in the link that needs
them); clYokome's old unit, clTimeupDisp.cpp and clCpop.cpp emit copies
that drop out. This gives the target's tables, records and names with no
`tools/data_order.json` (removed 12-27: no unit needs reordering after compiling, 077e71947) entry, and the text order under `-sym on`
(this file, the interface header, VHolder.h). What follows describes the
earlier form.

`anon_801FE8B8.cpp`, `dtor_801FEA70.c` and the autodata tables 804EC1C8..0200,
records 806D01C8..01E0 and names 803BFFD8..0020 are one TU,
`src/game/clFloatCntSchedule.cpp` (`-inline deferred -RTTI on -rostr`), a TU
of its own: the names end where the 8-aligned `select_bg.dat`
pool of the next TU starts.

- The four destructors (~clCntSchedulerInterface, ~clCntScheduleInterface,
  ~clFloatCntScheduler, ~clFloatCntSchedule) are out of line here, so they
  are the key functions of clCntSchedulerInterface, clCntScheduleInterface
  and clFloatCntSchedule: this TU owns their tables and records, and every
  other user (clYokome.cpp, clTimeupDisp.cpp, anon_80216568_misc.cpp) gets no
  tables or records for them, as in the target. FadeKey/FadeKeyBase views are
  gone.
- clFloatCntScheduler declares its destructor after Done/Update. The slot
  order stays {dtor, Done, Update} (inherited from the interface), but the
  key function is the first out-of-line virtual in declaration order, Done,
  so its table stays in clYokome.cpp while its destructor lives here.
- The two weak `~VHolder<clFloatCntScheduler>` / `~VHolder<clFloatCntSchedule>`
  (dtor_801FEAB8, dtor_801FEB48) need a user in this TU. None survives in the
  DOL, so `ScheduleOwner` (a ctor that fills both holders) is a
  **reconstruction** of a user mwld dead-stripped; the build confirms the
  linker strips it and its extab entry. With it first in the file, the text
  comes out in target order; extab_order moves ~clCntSchedulerInterface
  behind the two holder dtors (the target extab order) and data_order puts
  the tables, records and names into target order (marked fakematch).
- Probes that did not give the target text: all-inline destructors (then
  every user TU also emits weak tables and local records), and a holder user
  placed after the destructors.

### Looked at and skipped by lane 2 (2026-12-01)

- **std::length_error / logic_error / exception**: the StrPcb, ClStrPcb and
  STLContainer units are built with several compilers (default, GC/1.3,
  GC/2.0, GC/2.6) and the classes come from MSL `stdexcept`. Needs the
  compiler question settled first.
- **nsCarBodyDamage family** (C7Spin etc., ItemEffect* units
  0x80052FB0..0x80055F10): the units need GC/1.3.2, 2.0 and 2.6 between
  them and no single compiler builds all of them (TornadoLift and BossGrab
  differ under 1.3.2; TryArmInit, ExplosionTumble_Init (now `nsCarBodyDamage::clFlyDamage::Start`) and Ticks under 2.6),
  so they cannot become one class unit yet. **Landed later the same day**: all of them build as C++ under GC/2.0
  with `-inline deferred`, see "nsCarBodyDamage: 20 units merged into
  CarBodyDamage.cpp".
- **clCGame**: landed later by lane 3 in `MiniGameBase.cpp` (no ZoneList change).
- **clSceneInterface** (`__vt__16clSceneInterface`): a weak copy whose owning unit is not
  clear (the DrawNamCamImage / GXChannel area).
- **clCarObject / clCollPlayer**: **landed 2026-12-01 by lane 1**, see
  "clCarObject, clCollPlayer, teSingleton<clCollPlayer>". Earlier notes: inside `auto_ONKARTHIT_block`, which was
  claimed. Looked at again 2026-12-01 18:xx (lane 2, claim gone): the block's
  `.rodata` (802EBA18..802EDB20) holds the names clCarObject,
  clItemBoxResponder, teSingleton<clCollPlayer>, clCollPlayer and the MSL
  `vector` strings and std::exception names, so these classes are its own;
  the nsCarBodyDamage names come after (802EDB68..), i.e. the ItemEffect*
  TU. Its `.data` is the `short` table at 803F75D0, clCarObject's base list
  + table, the block's jump tables (803F7640), then teSingleton<clCollPlayer>
  and clCollPlayer (803F7690..803F76B8): the deferred shape, so the whole
  7700-line hybrid C/C++ block would have to be written last-first. But only
  76 of its 200 functions have an extabindex entry while dozens of
  non-leaf functions have none (`#pragma exceptions off` today), which one
  C++ TU with `-Cpp_exceptions on` does not give: the block is probably
  several original TUs. Settle its TU boundaries first.

### std::exception / logic_error / length_error (landed 2026-12-02, lane 1)

`game/ClStrPcb.cpp` is merged into `game/STLContainer.cpp` (GC/2.0,
`-RTTI on -rostr`), which now owns the class data: `.rodata`
802E9898..802E98DC (names + "exception"), `.data` 803F56D0..803F5720 (two
base lists, three tables), `.sdata` 806CED60..806CED78 (records). The
autodata `data_803F56D0.c` is gone.

- The classes are written as in MSL with every member inline; logic_error
  holds its string in `MessageHolder` (inline dtor) around the out-of-line
  `RefCountedCString` (`_RefCountedPtr`, dtor dtor_80038E30, ctor
  SharedPtr_Init). With that shape ~length_error and ~logic_error are the
  old ClStrPcb_Dtor / ClStrPcb_Mid_Dtor byte for byte.
- First use of the reconstructed dead-stripped user rule (matching_rules §0,
  naari3 2026-12-02): `RefCountedStringUser(const char *s)` does
  `delete new std::length_error(s)`. It gives the target data and name
  order with no reorder; the linker strips it (and the weak
  ~MessageHolder only it needs).
- FAKEMATCH (text order only): `tools/text_order.json` (removed 12-27: no unit needs reordering after compiling, 077e71947) puts ~exception and
  the two what() before the `_RefCountedPtr` functions, as in the target
  (we emit them last); `tools/extab_order.json` lists the entries.

### Probes for the last blocked classes (lane 1, 2026-12-01 late)

- **nsG2DLoad**: the 12 units are one TU for sure: the helpers
  (TextureSprite_SetRect, 6D58, 7198, 7344) and fn_801F7604.cpp share the `.sdata2`
  constants 806DA710/714/718, which two TUs would each have their own copy
  of. The two behaviours: GC/1.3.2 never moves a load through a pointer
  parameter above the callee-save `stw rN,x(r1)` stores (treats them as
  possible aliases); 2.x does. The helpers match 1.3.2, NodeDesc::operator=
  (LBuf_ctor) needs 2.x. Under GC/2.6 TextureSprite_SetRect is 10 to 12 lines off
  (one `lfs` of `rect->width` scheduled early into another register); all 72
  orders of its four loads, the two stores and the two constants were tried,
  best 10. Still blocked.
- **nsG2DLoad, more probes (lane 3, 2026-12-02)**: the compiler-generated
  NodeDesc::operator= is no way out: MWCC expands implicit copy assignment
  inline even under `#pragma dont_inline`, and with `-inline off` it copies
  the char arrays word by word instead of the target's two `memcpy` calls,
  so the target's operator= is user-written. Taking the source by value
  (`operator=(NodeDesc)`) changes nothing under 1.3.2 and breaks 2.6. In the
  other direction, `const volatile TextureRect801F *rect` in TextureSprite_SetRect
  under GC/2.6 stops the early `lfs` of rect fields only partly (6 words off
  instead of 8): the target loads the three `.sdata2` constants before the
  rect fields, 2.6 the other way round. Still blocked on the compiler.
- **nsG2DLoad, why it is one TU and why no weak-copy escape (lane 3,
  2026-12-02)**: the extabindex rows 0x80028F1C..0x8002906C are in address
  order with no gap; the `.sdata2` pool 806DA710..73C is first-use ordered
  in address order (1.0/0.5/0.0 first used by TextureSprite_SetRect, -0.5 at 734 first
  by Draw__Q29nsG2DLoad8clSpriteFv), and fn_801F7E98/7F50/8404/8728 (after operator= at
  0x801F7DAC) use 710/714/718 too, so nothing after the helpers can be a
  separate TU with its own pool. NodeDesc::operator= has exactly one caller,
  fn_80157DE0 (another TU, GC/2.6, earlier in link order, which calls it out
  of line), so 0x801F7DAC is a plain out-of-line member of this TU, not a
  weak copy that mwld could have kept from another TU (a kept weak copy sits
  in its own TU's text). Sweep with the same sources over every compiler in
  build/compilers/GC (1.1 .. 3.0a5.2) and Wii/1.0..1.7: operator= matches
  only on 2.0, 2.0p1, 2.5, 2.6, 2.7; TextureSprite_SetRect only on 1.3, 1.3.2, 1.3.2r.
  Under 1.3.x operator= is not scheduled at all (each load is followed by
  its store; `this` and `o` may alias and 1.3.x ignores `__restrict`
  locals as well as params); under 2.x the helper's rect loads move above
  the callee-save stores. -proc 750/604/603e/7400, -O3/-O2, `-opt schedule`,
  `-opt nopeephole`, a by-value parameter, an implicit operator= and
  `volatile` do not bridge it. With the WIP file (docs/wip/classes/G2DLoad.cpp)
  under 1.3.2 every function except operator= (and the WIP's
  clLightSpr::Draw, off under every compiler) matches. Left: a compiler
  build we do not have (between 1.3.2r and 2.0), or operator= written as an
  `asm` function in the original.
- **nsG2DLoad, NodeDesc::operator= under GC/1.3.2 (lane 1, 2026-12-02)**:
  source changes get the body exact but never the prologue, so this
  direction is closed. With the copies written as temporaries in the
  target's order (`float a = o.v38.x; int i = o.i2C; float b = o.v38.y;
  i2C = i; v38.x = a; ...`) 1.3.2 gives everything after the prologue
  instruction for instruction; what stays off (32 lines in diff) is the
  target's `lfs f0,0x38(r4)` / `lwz r0,0x2c(r4)` / `lfs f1,0x3c(r4)` placed
  between `mflr` and the `stw r31`/`stw r30` saves. The reason is in the
  compilers' alias model (strings in mwcceppc.exe, Alias.c): 1.3.2 has one
  set `ALIAS = {worst_case}`, so a load through any pointer it cannot place
  (a parameter, a reference) may alias the callee-save stores and never
  moves above them; 2.x splits it into `{worst_case_ptr}` and
  `{worst_case_func}` and knows the frame is not reachable through a
  parameter. A scan of every GC/1.3.2 game object in the target (2335
  functions with callee saves) finds loads above the saves only through
  addresses built from globals (`lis`/`addi`, 3 functions), never through a
  parameter. Probe sources: /tmp only; the temporaries form is in this note.
  So operator= is 2.x code, and the fix has to come from the helpers' side
  (lane 3), or from a compiler build we do not have.
- **nsG2DLoad, helpers under GC/2.6 (lane 3, 2026-12-02)**: for
  TextureSprite_SetRect the target keeps every rect load behind the preceding stack
  store (the 1.3.x alias model). Tried under 2.6: a by-value rect (8 words
  off), `volatile` with all 24 read orders before/after the reciprocals
  (best 5 off), a union u16-to-float conversion, `-O4,s`,
  `-opt noschedule`, `-fp_contract off`, `-proc 750`, `-opt nolifetimes`,
  opt_* pragmas. None reproduce it. An implicit operator= with Name16/Mtx34
  member classes copies in member order, not the target's order.
  GC/1.2.5e is the only listed GC compiler we do not have (older than 1.3).
- **std::exception / logic_error / length_error**: `ClStrPcb.cpp` matches
  under GC/2.0 as well, so the merged TU (0x80038824..0x80038F54) can be
  GC/2.0. With the classes written as in MSL (`exception` with an
  out-of-line dtor and what(); `logic_error` holding the `_RefCountedPtr`
  string view `SharedPtr`, what() out of line, dtor implicit;
  `length_error` with only an inline ctor) and ONE dead function at the top
  of the TU, `void f() { throw std::length_error("x"); }`, GC/2.0 in normal
  (not deferred) mode gives the target text order exactly once f is
  stripped: ~length_error, ~logic_error, sinit, tree code, ~exception,
  exception::what, logic_error::what, ~_RefCountedPtr, its ctor. Without a
  user nothing emits length_error. The data order still differs
  (we get logicBL, vt logic, vt exception, lengthBL, vt length; the target
  has logicBL, lengthBL, vt length, vt logic, vt exception; names
  logic, exception, length against the target's length, exception, logic),
  so the real dead user was probably something else. Waiting on the user's
  call about adding dead code (asked 2026-12-01); probe sources were
  `STLContainer.cpp` plus the classes, flags `-RTTI on -rostr
  -Cpp_exceptions on -use_lmw_stmw on`.
  Later the same night: with every member inline (as in MSL) and
  logic_error's string held in a wrapper with an inline destructor
  (`MessageHolder { RefCountedCString ptr; ~MessageHolder() {} }`, the
  ClStrPcb.cpp shape), ~length_error and ~logic_error are byte-identical to
  ClStrPcb_Dtor / ClStrPcb_Mid_Dtor, and a dead user
  `new std::length_error(s); delete p;` gives the target `.data` order
  (both base lists, then tables length, logic, exception) and the target
  name order (length_error, exception, logic_error). Left: the user's
  constructor cleanup also emits a weak `~MessageHolder` and puts
  ~exception right after ~logic_error, which the target does not have
  there; `delete p` alone or `p->~length_error()` avoid that but give the
  wrong data order. Draft: `docs/wip/classes/std_exception_STLContainer.cpp`
  (claim #6709 closed for now).

- **clNoDisp (+ clNameDisp)** (landed 2026-12-02, see its section; the
  middle weak table IS zero-filled in place by our mwld): all seven units (HudSelectionStep.c ..
  AdvanceCardCtor.cpp) compile byte-identically under GC/1.3.2 and GC/2.6,
  so the merged TU has no compiler conflict. Reading of `lbl_804EE88C`
  (0x3C, after the two jump tables): the 12 zero bytes are a dropped weak
  3-word table (most likely clCDispInterface's, inline here, keyed in
  anon_8021550C; the original mwld zero-fills dropped copies), then a
  0x30 table {record 806D0850 "clCounterInterface", 0, ten zero slots}.
  A link test (`docs/wip/linker/`) shows our mwld keeps the first copy of a
  weak table whatever its size and REMOVES the others; a dropped copy in the
  target would be all zero, RTTI word included. So the 0x30 table was a
  kept copy, yet HitMessageOverlay's 3-word `__vt__18clCounterInterface`
  (0x80419DC8, earlier in link order) is also kept: the 0x30 one cannot
  have had the same symbol name. Candidates: a class with internal linkage
  (local class or anonymous namespace; its RTTI name is still the plain
  "clCounterInterface") whose inline ctor some function here used. In our
  tree it would need a rename to a unique name (`clCounterInterface_vtable_804EE898`) so the link
  keeps it, and the 12 zero bytes a force_active zero array.
  Probed next (`docs/wip/linker/anon_ns.cpp`, `local_class.cpp`, GC/1.3.2
  and 2.6): a class in an anonymous namespace gets the RTTI name
  "@unnamed@x_cpp@::clCounterInterface", so not that. A **local class**
  (declared inside a function) gets the plain name "clCounterInterface", a
  TU-local record and a weak table with a unique symbol
  (`__vt__25clCounterInterface$4d_cpp`), 0x30 bytes = {record, 0, ten
  zeros} for ten pure virtuals: the target object exactly, and a name no
  other TU can collide with, so the link keeps it. Open: in the probe the
  local derived class's table comes out too, and the target has no second
  local table here; which function held the local class is not found yet.

### Tried and left: clTestMode (2026-12-01)

- **clCSPartsPedal / Handle / PageChange**: done later the same day, see
  "clCSPartsPedal, clCSPartsHandle, clCSPartsPageChange" (the base
  destructor is an ordinary out-of-line definition with `auto_inline on`
  around it, so it is generated in its source position and still inlined).
- **clTestMode** (`game/CardCreate_Page.cpp`, 11k lines, mostly C): the
  unit owns no `.rodata`; its strings, the name "clTestMode" among them,
  sit in `autodata/rodata_8030E588.c`. Landed later the same day anyway,
  see "clTestMode (landed 2026-12-01)": the names do not need the pool.

### clSceneInterface (landed 2026-12-02, lane 1)

The one compiler-emitted `clSceneInterface` table, `__vt__16clSceneInterface` (pure
slots), its record `__RTTI__16clSceneInterface` and name `lbl_80311C50`, belong to the
file 0x8007D0D4..0x8007DC08: the weak `~clSceneInterface` (old
`CourseAuxClass_VtableDtor.c`), then the HSD tev/channel helpers
`GXChannel_PushTransform/PushChannelColors/Unbind/Bind`, `dtor_8007D9C4`
and `GXChannel_Init`. The `__FILE__` string of PushChannelColors' assert
says the file is `extlib.cpp`, so the seven units became
`src/game/extlib.cpp` (GC/1.3.2, `-Cpp_exceptions on -RTTI on -rostr`).

- 2026-12-18: the table, record, name and weak destructor are a unit of
  their own in front of extlib.cpp, `src/game/texconfig.cpp`
  (0x8007D0D4..0x8007D11C), together with the two constants extlib.cpp and
  texPalette.cpp read from memory; extlib.cpp starts at 0x8007D11C. The
  reasons are in that file's header and in docs/thread_tips.md.
- Nothing in the target uses the class there, so the table comes from an
  **assumed dead-stripped user** (`SceneInterfaceUser`, calls the dtor
  through the weak declaration `CLSCENEINTERFACE_WEAK_TABLE`), per the
  2026-12-02 rule. It has no extab entry, so it must not be in
  `extab_order.json` (the declared order then silently does not apply).
- PushChannelColors is C codegen: `#pragma cplusplus off` around it, its
  hand extab blocks gone.
- `.rodata` is name, `id2`, `@181`, `@182` with 4 zero bytes after the
  17-byte name: `id2` (12 bytes) is 8-aligned in the target.
  `tools/reorder_data.py` (removed 12-27: no unit needs reordering after compiling, 077e71947) got an `_align8` list for that (fakematch, like
  `_align4`).
- Weak class data in non-deferred mode comes after the TU's own data, so
  `.data` and `.rodata` also need `data_order.json` entries (still
  FAKEMATCH: globals, function-local statics and `-inline deferred` all put
  the table after `GXChannel_PushChannelColors_data_803FE0E0`).
- Text order is natural (text_order/extab_order entries removed later the
  same day): the user calls the destructor virtually,
  `p->~clSceneInterface()`, not qualified; then the weak destructor is
  generated right after the user instead of at the end of the file. The
  user is under `#pragma exceptions off`, else it gets an extab entry the
  target lacks (+32 bytes in the link).

### clTestMode (landed 2026-12-01)

The service menu (`ServiceMenu_Page.c` part of `game/CardCreate_Page.cpp`)
is `class clTestMode : public clJobRunner` (`game/types/clJobRunner.h`):
`Draw`, `Update` and the destructor are members (they were three
`extern "C"` functions, the destructor storing the vptr and calling
`__dt__11clJobRunnerFv` by hand), the constructor was already one.

- Flags `-RTTI on -rostr` added to the unit; nothing else in it has a
  vtable, so they change only this class.
- The two names stay in the autodata string pool through `extern:`
  renames (`@4661` -> `lbl_803100EC`, `@4663` ->
  `CardCreate_Page_rodata_803100F8`, whose first bytes are "clJobRunner"),
  so the unit still owns no `.rodata`. The two RTTI records were carved into
  the unit (`.sdata` 806CEF48..806CEF58, the tail of `sdata_806CEF18.c`).
- The compiler emits the base list and table after the unit's two jump
  tables; the target has them before. `tools/data_order.json` (removed 12-27: no unit needs reordering after compiling, 077e71947) moves them
  (marked FAKEMATCH, data order only). The jump tables got names
  (`@46`, `@1194`) for that list.

### Handover, 2026-12-01 10:10Z (149 hand-written vtables left)

State: `python3 -I tools/restoration.py` says 267 of 416 vtables come from the
compiler. No claim is open from this series and nothing is half-done in the
tree. The per-class list is `python3 -I tools/rtti_classes.py --tsv` (checked
in as `docs/notes/rtti_classes.tsv`); `--class X` prints the table address,
the bases and which units hold the slot functions.

Procedure used for the last three landings (sections above):

1. `rtti_classes.py --class X`: if the slot functions are in several units,
   the units have to be merged first (the vtable goes where the key function
   is, and all members of a class with one jump table are one TU).
2. Look at the order in `.data` of the original: base lists and vtables
   BEFORE the unit's jump tables means `-inline deferred` and the definitions
   in reverse address order; AFTER means the normal mode. A base whose name
   string comes before the derived name had its own weak table in the unit
   (`CLSCENEINTERFACE_WEAK_TABLE`, `CLCDISPINTERFACE_WEAK_TABLE`).
3. Compile the draft alone with `sh tools/helpers/rtti_probe_cc.sh <src> "<flags>"`
   (symbol order lands in `$OUT/syms.txt`) until section order and sizes are
   those of the original, then remove the autodata files with
   `tools/autodata_carve.py` (it drops a whole object when the range ends
   inside it: re-add the rest by hand, and put the second half BEHIND the
   unit in `splits.txt`).
4. Renames: `__vt__…`, `__RTTI__…`, `@N` in `tools/extab_user_renames.json`,
   then `tools/extab_renumber.py <src> --write`; a stale name in
   `tools/extab_order.json` silently disables the declared order (only
   extab/extabindex differ in the DOL).
5. `-inline deferred,noauto` is usually needed; plain `deferred` inlines more
   than the original. Use `#pragma auto_inline on/reset` around the few
   callees the original did inline.
6. Removing a struct from a shared header shifts `@N` in every other unit
   that includes it.

Looked at and not done:

| Class | Units | Why not yet |
| --- | --- | --- |
| clNoDisp + clNameDisp | `HudSelectionStep.c` .. `AdvanceCardCtor.cpp` | **Landed 2026-12-02 by lane 2**, see "clNameDisp + clNoDisp: 7 units merged into clNameDisp.cpp". |
| clCGame (mini-game base) | `MiniGameBase.cpp` | **Landed 2026-12-01 by lane 3**, see "clCGame in MiniGameBase.cpp". No merge was needed. |
| clSceneInterface (weak table 803FE0C8 + weak dtor __dt__16clSceneInterfaceFv) | `CourseAuxClass_VtableDtor.c`, then `GXChannel_*.c`, `dtor_8007D9C4.c` (0x8007D0D4..0x8007DC08; `.rodata` 80311C50.. starts with the name, `.sdata` 806CEF98 the record) | This is the copy mwld kept for the whole game (every clSceneInterface user renames to it). The TU is C (GXChannel/HSD render code) and no code in it stores the table; a probe shows MWCC does not emit a keyless class's table unless an inline ctor is used, so what made this TU emit it is unknown. Same open question as clNoDisp's unreferenced clCounterInterface table. (n3 lane 3, 2026-12-01) |
| std::exception / logic_error / length_error | `ClStrPcb.cpp` (default compiler), `STLContainer.cpp` (GC/2.0) | Lane 3, 2026-12-01: one TU 0x80038824..0x80038F54 (one `.ctors` entry 802E88EC; StrPcb_* up to 0x80038824 is the TU before, with its own `.ctors` 802E88E8). It owns the tables 803F56D0..5720, records 806CED60..78 and names 802E9898..98DC. Text: ~length_error, ~logic_error, the `__sinit` (global MSL tree), the tree code, ~exception, exception::what, logic_error::what, ~_RefCountedPtrArray, its ctor; the extab order is the weak exception/refcount functions first, then sinit and tree code, so it is a deferred-style TU. The tree is a hand view of an MSL `__tree` (recursive dispose expanded three levels with `__restrict`), so this needs the original MSL tree header, not just the classes. Not tried further. |
| clEnemyHit* | `fn_801DEF94.cpp` | Unit is NonMatching; the DOL check proves nothing there. |
| clFloatCntSchedule / clFloatCntScheduler / clCntSchedule(r)Interface | (was `anon_801FE8B8.cpp`, `dtor_801FEA70.c`, `anon_80209FA4_nm1.cpp`) | **Landed 2026-12-01 by lane 3**: clFloatCntScheduler in clYokome.cpp, the rest in clFloatCntSchedule.cpp (see both sections). |
| clEnemyRunType1 / clEnemyRunInterface | `EnemyRunType1_CalcSteering (now `clEnemyRunType1::CalcSteering`).c` .. `fn_801F0BD4.cpp` | **Landed 2026-12-01 by lane 2**, see "clEnemyRun: 27 units merged into clEnemyRunInterface.cpp". |
| clFlowCard | `clFlowCard_Draw.cpp`, `clFlowCard_Update (now `clFlowCard::Update`).cpp` | **Landed 2026-12-01 by lane 2**, see "clFlowCard: Draw merged into clFlowCard.cpp". |
| nsMenuUtil::clStringNode (TextNode) | `clFlowCard_Update (now `clFlowCard::Update`).cpp` | **Landed 2026-12-01 by lane 2** with clFlowCard (same section). |
| nsCarBodyDamage::* (6 classes), clCarObject, clCollPlayer | `ItemEffect*.c`, `ItemEffectTicks.cpp`, `car.cpp` | **All landed 2026-12-01** (CarBodyDamage.cpp; clCarObject/clCollPlayer by lane 1, see their section). |
| clFlowBtPlease + nsFlowBtPlease::clPlayerPlate | (done) | Landed by lane 2 on 2026-12-01: see "clFlowBtPlease: 6 units merged into clFlowBtPlease.cpp". |
| clMnPopup/clMnPopupCoin/clMnTaskManager (landed 2026-12-01, see "clMnPopup"), clCTaskManager, nsG2DLoad, clTPLLoad (landed 2026-12-01) | | Keyless shared FlowScene classes; a ~12-file patchwork; MSL std::list with mixed compilers; many tiny units. (n3, 2026-12-01; the clEzNamCam2 family is done, see its section) nsG2DLoad tried 2026-12-01: merging the 12 units 801F6BD0..801F8A34 into one `G2DLoad.cpp` (deferred, RTTI) reproduces every section layout (vtables, RTTI, sinit, G2DGXState global, data carves). Blocker is the compiler: under GC/2.0..2.7 four C helpers (TextureSprite_SetRect, 6D58, 6F7C, 7040) hoist pointer-param loads into the prologue (target is 1.3.2-like), and under GC/1.3.2 NodeDesc::operator= (LBuf_ctor) needs 2.x prologue interleaving. peephole/scheduling pragmas, param forms and temporaries did not help. WIP source and the splits/renames diff: `docs/wip/classes/G2DLoad.cpp`, `G2DLoad.splits_renames.diff`. (n3) |
| clCSPartsTest family + clCSSceneTest | | Done, see "clCSSceneTest and its five pages". |
| clGame + teSingleton<clGame> | `clGame.c` | Done 2026-12-01 (lane 1), see its section. |
| clRankLog + teSingleton<clRankLog> | `RankLog.cpp` | Done 2026-12-01 (lane 1), see its section. |
| clPlaneHitManager + teSingleton | `SpecialFaceMesh_Dtor.cpp`, `_Ctor.cpp`, `SpecialFace_Init.cpp`, `SpecialFace_BuildPlaneAndEdges (now `SpecialFaceNative::BuildPlaneAndEdges`).cpp`, `SpecialFaceMesh_Raycast.cpp` | One GC/2.6 TU with a `std::vector<SpecialFace *>` instantiation (`vector::insert` / `vector::reserve` texts, `!std::exception!!...` pool); the units emulate the vector by hand with fakematches. Needs the vector template first (see the RankPanel `PtrVector` section). |
| coin-mileage family (clCSSceneCoinMilage, clGetCoinLine, clGetSumLine, clCoinPerfect, clGetCoinSum) | `csSceneCoinMilage.cpp` | **Landed 2026-12-01 by lane 3**, see "csSceneCoinMilage.cpp". |

Not looked at yet, probably small (clMrrDisp2, clDNFlash, clDNStartCamera and
clFlowCardCheck, clMiyoshi done since, sections above): clIntCounter (`fn_801F0CBC.cpp`; it is `FlowFaderI` of
`game/FlowScene.h` and clCounterInterface is `FlowFader`: keyless header
classes used by many units, so removing their dummy keys changes every
user's object; not a one-unit job).

clIntCounter, looked at by lane 2 (2026-12-01): only its destructor
`__dt__12clIntCounterFv` (end of `fn_801F0CBC.cpp`) uses its table; nothing in the game
constructs one. Target `.data` after clEzMenu's base list and table
(0x804E5248/54): clIntCounter's base list (0x804E5278, record 806D0000 =
clCounterInterface, name 803BDEF8), its table {record 806D0008, 0,
`__dt__12clIntCounterFv`} and then 12 zero words (to 0x804E52C0); `.rodata` names
"clCounterInterface", "clIntCounter" after clEzMenu's two; `.sdata` the two
records after clEzMenu's. GC/2.6 with `class clIntCounter :
clCounterInterface { virtual ~clIntCounter(); }` (clCounterInterface as in
`HitMessageOverlay.cpp`) emits CI table, IC base list, IC table, then
clEzMenu's: the class actions come out in reverse order of key definition,
while the target has clEzMenu first and the weak tables last. The 12 zero
words fit dropped weak tables (mwld zero-fills them, see clEzTop), but not
the 3-word clCounterInterface table alone; with clNoDisp's 0x30 weak table
{CI record, 0, ten zero slots} in mind, the original clCounterInterface of
these units may have had nine more pure virtuals than the HitMessageOverlay
one. Settle that (lane 3, clNoDisp) before trying again.

Landed by lane 2 (2026-12-01, main.dol OK): `fn_801F0CBC.cpp` now has
`class clCounterInterface` (inline dtor, as in `HitMessageOverlay.cpp`) and
`class clIntCounter : clCounterInterface { virtual ~clIntCounter(); }` with
its destructor defined last; the hand-written table is gone. FAKEMATCH: the
`.data`, `.rodata` and `.sdata` objects of the TU are put back into the
target order (clEzMenu's first) by the new `tools/reorder_data.py` (removed 12-27: no unit needs reordering after compiling, 077e71947) with
`tools/data_order.json` (removed 12-27: no unit needs reordering after compiling, 077e71947) (user-approved 2026-12-01). The weak
clCounterInterface table is dropped at link (its copy in another TU is kept),
so mwld zero-fills its 3 words at 0x804E5290; the remaining 9 zero words
(0x804E529C..0x804E52C0) are NamCamFlow's three dropped weak counter tables
(lane 1, 2026-12-01, see "clEzNamCam2 family"), so the nine-more-virtuals
theory above is not needed. The weak `~clCounterInterface` (renamed
`TweenInterp_VtableTrim`) adds an extab entry, listed in
`tools/extab_order.json`.
