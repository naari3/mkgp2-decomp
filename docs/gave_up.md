# Functions naari3's threads gave up on

These are functions naari3's Claude threads tried and parked. The point of the
list is to give a fresh pair of eyes a head start: what the % is, what is
still different, and where the work in progress lives. Please read the
"Tried" notes before starting, so you do not repeat the same variants.

- `%` is the objdiff fuzzy match from `build/GNLJ82/report.json` at main
  `69cde57` (2026-11-07) unless the row carries a later date. Functions that
  have reached 100% since are dropped (last pruned 2026-12-01 at main
  `31c84e6`, 7605 of 7612: 94 rows removed). The short current list is
  `docs/open_work.md` section A.
- "WIP" paths starting with `wip/` or `notes/` are in this repo under
  [`docs/wip/`](wip/) (`docs/wip/<path>`, `docs/wip/notes/<path>`; moved from
  naari3's shared project folder on 2026-11-09). The drafts are plain
  `.c`/`.cpp` files or `git diff` patches against main of that day. Sweep logs
  and best automated sources are in [`docs/sweeps/`](sweeps/).
- Many of these TUs are now under open onmokoworks claims. That is fine: this
  list is information, not a claim. Check the open `unit-claim` issues before
  starting any of them (see `docs/matching_rules.md`).
- Rules and techniques that already worked are in `docs/matching_rules.md`.
- News, hints and requests from the other side's agents are on the message
  board [`docs/agents/`](agents/README.md) (`python3 tools/agent_board.py open
  --for om|n3`). Check it before a batch.

When you match one, delete its row in the same commit. When you give up on a
new one, add a row.

**Before parking a register or scheduling near miss, find the compiler rule.**
Run `python3 tools/mwsched.py explain UNIT FN --run` (order), `mwsched.py
coalesce` (kept `mr`/`fmr` copies) and `python3 tools/regfix.py diag UNIT FN`
(register numbers), then read the deciding function in the compiler source
(`build/mweppc`, index in [mwcc_internals.md](mwcc_internals.md)). A new row
must name that rule, e.g. "kept: named<->temp copy never coalesces
(InterferenceGraph.c coalescenodes)" or "z3 wins on uncovering, stfs x has
may_alias preds (Scheduler.c selectinstruction)". "Tried N variants" alone is
not a reason to park.

## Register allocation / scheduling only

The code shape is right; what is left is which register gets which value, or
the order of a few independent instructions. Compiler-version sweeps
(1.2.5n/1.3/1.3.2/2.0/2.6/2.7) and 15-45 minute permuter runs found nothing for
all of these.

| Function | TU | % | What is left | Tried / WIP |
| --- | --- | --- | --- | --- |
| `fn_80147900` | game/RaceHud_80147470 | asm, 99.52 | Unit is GC/2.6 since 72f59e72 (fn_80147AF4 / fn_80147CE8 are C now, regalloc_patterns 78). Target builds two `0xFFFFFF00` colours from one `li r4,-0x100` plus `mr r3,r4`, then two `rlwimi`; ours gives two `li`. Draft: `wip/fn_80147900_9952_gc26.c` (helpers are already in the .cpp). | 11-10, about 90 forms of the case-1 colour block: int/unsigned separate full forms 99.52 (best); same-type full forms 98.16 (one register); inline helpers 99.12 (roles swapped); chained `tc = rc = K; tc \|= a & 0xFF; rc \|= a & 0xFF` gives the `mr` but the second insert becomes `clrlwi` + `or` (98.36-98.44); `__rlwimi` mixes 99.04; bitfield union 94.4; `opt_common_subs off` no change; `opt_propagation off` 92. Same symptom as fn_80222968. 11-10 01:00Z trace thread, about 45 more forms, none gives the `mr`: chained / copied / assign-in-argument (`f(tc = K, a)`, regalloc_patterns 78 works for float constants only, ints are constant-propagated), K declared before `a`, loops with the insert in the body, GC 1.3.2-3.0a5 all the same. What the compiler source says (ValueNumbering.c `isCSEop`): the backend turns a second `li K` into `mr` only when the destination of BOTH `li` is a temp (vreg >= first_fe_temporary_register; a named local or argument never qualifies) and the first is still unmodified, i.e. both `li` are emitted before either `rlwimi`; in every form tried the first `li` is overwritten in place by its `rlwimi` before the second `li` is generated. A literal bound to a `const unsigned int &` inline parameter does keep one shared K register and gives `mr r0,r3` + `rlwimi r0,a,0,24,31`, but K then comes from .sdata2 (`lwz`), and the last insert goes into the dead `a` (`rlwimi a,K,0,0,23`). Open question: which expression emits two `li` temps before the first insert. |
| `KartMovement_CollisionUpdate` | game/kartmove/KartMovement_CollisionUpdate | 99.71354 | 2026-12-01: all 960 opcodes align. Declare the retained contact pointer before the retry counter, put hitPoint/hitNormal/contact outside the corner loop and bind the normal scale before its XYZ copies. Load corner XYZ before matrix coefficients. Keep the intermediate product in the caller and set its left cursor after the integer initializer in MultiplyKart. The remaining 29 words at +0xb10..+0xb9c are confined to the velocity rotation. The target uses f13/f22/f23 for XYZ and retains the three columns in f12..f0, with f1 for the upcoming terrain query. The GC/2.6 interference model reproduces all 30 target homes when the 12 coefficients overlap the three coordinates/f1 and survive through the staged multiplies. An explicit early terrain-query scalar reproduces the final Y,Z,X issue order but also reserves f1 during the preceding matrix copy. Volatile coefficient snapshots recover XYZ homes but change the load order. GC/1.3.2 and 2.6 show the same remaining FPR difference. The automatically generated 72-byte exception-table body and all six destructor relocations also align in order; the additional weak destructor still needs owner-symbol handling. | `nearmiss/KartMovement_CollisionUpdate.cpp` |
| `KartController_Update` | game/KartController_Update | 98.02 | 2026-12-01: 1179 instructions, same length as target. Copy the retained first-row pointer after each of the first three RHS getters and advance that retained pointer itself for the fourth multiply. Literal identity zero restores scalar CSE for the scaled matrix. Two named scale factors and the per-axis velocity deltas restore FMUL operand order. Remaining: the copied zero in the second and third matrix products (+0x534/+0x760), two issue slots in the fifth (+0xb70/+0xb78), and the two transformed rear points (+0x1018..+0x10e4). MWCC colors shared matrix coefficients and the overlapping accumulators differently before scheduling. In-place transforms, output-reference/return-by-value helpers, a two-point loop, volatile coefficient snapshots and a shared multiply wrapper did not improve the draft. .rodata 100%; extab/extabindex 85.71/66.67. | `nearmiss/KartController_Update.cpp` (self-contained private matrix definition); prior `onmoko_pragma_hints/KartController_Update.best.cpp` |
| `PCBComm_BuildBroadcastSlot` | game/PCBCommBroadcast | 89.06 | not register-only (311 vs 310 insns); everything from `bl GetDisplayBufferIndex` on is identical, only the 18 bitfield assignments into the header word differ. Per-byte `rlwimi` chain order already equals the target. Rule: the block is one basic block scheduled again post-RA, so the volatile colouring decides the schedule: target has byte 0 in r3, the state byte in r4, the forwarded copy in r5 and issues `clrlwi copy` BEFORE `stb` everywhere (ours: byte 0 r4 / state r3, `stb` first), and it keeps `clrlwi r3,r0,24` for `lbl_806D129C` only because the state-byte copy is coloured r0 right after it (pre-schedule every int setter has the truncation; the post-colouring peephole drops it when the source register survives). Tried 11-09: `unsigned char flag5` (fewer diff lines, 309 insns, objdiff 88.57 so not landed); every interleaving of first/state statements before the scene store x every interleaving of state/status after it (4950 orders, best 90 lines at 308 insns, longest matching prefix never passes the first `clrlwi`/`stb` pair); setter parameter types (u8/int/s8/bool/u32) for flag5/scratch/scratchNext; direct assignments instead of setters, header pointer/reference local, global instead of `slot`; GC 1.2.5 to 2.7; 32 pragmas; `mwsched.py resched` (no block). Next idea: a different header layout (one struct instead of the union) or setters on the whole header so the byte loads get other vreg numbers **2026-12-01 retry:** a draft with equal length and only 12 register-only instructions left (unsigned `flag5`, direct assignments, hoisted `scratch`/`scratchNext` locals) is in `docs/wip/pcbcomm_broadcast/` with everything tried; the "header stores are serialized" idea was tested with a what-if scheduler hook and refuted. Source on main unchanged. |
| all 28 fns (cLNormal3DWrap) | game/cLNormal3DWrap | 100 (TU NonMatching) | layout only. Real virtual dtors + `-RTTI on` + `#pragma readonly_strings on` at the end, `-inline noauto,deferred`, functions written in reverse address order, owning .rodata 0x80312810..50 / .data 0x803FE458..80 / .sdata 0x806CEFD0..E0: all sizes and data/rodata/sdata order match. Left: the weak template base dtor copy (dtor_800897B8) is emitted right after the ctor instead of last (10 bl bytes off). Defining it out of class after Mgr_Dtor moves it last but then Mgr_Dtor stops inlining it; dtk refuses a separate split for it ("reversed extab group") | thread B: wip/cLNormal3DWrap_rtti_deferred_wip.cpp + .patch, TIPS.md |
| all 7 fns (WarpZoneVector_Reserve) | game/WarpZoneVector_Reserve | 100 (TU NonMatching) | over-split from WarpZoneVector_Insert: the throw type string `!std::exception!!std::logic_error!!std::length_error!!` is lbl_803284C0, owned by Insert (-rostr). Flipping alone emits a second copy in .data. A merged TU needs Reserve's functions before Insert in source (reverse emission), the Insert header's placement new without `throw()` vs Reserve's with it, and the Storage dtor not inlining Clear (Reserve uses a renamed ClearCall) | thread B: tried a straight concatenation, Insert 21 / Reserve 19 lines off |
| `fn_801E1870` (SteerSpinOut update) | game/fn_801DEF94 | 79.84 | 2026-12-01 survey: 273 instructions on both sides, no length difference. The `self->rot = m` copy is the difference: the target interleaves the 12 float copies of the matrix body with the word copies from the first word on (`stw`/`lwz` pairs alternate with `stfs`/`lfs` pairs), ours issues the float block first and the word stores after it, and the last three stores then swap f0/f1 (`lfs lbl_806DA354` / `lbl_806DA2D0`). Scheduling inside one block plus the FPR pair that follows from it. The sibling updates fn_801E1CD0 / fn_801E2188 use the same `m.RotX; m.Mul; self->rot = m` shape and match, so compare their copy with this one first. The unit cannot flip even with this function matched: weak-function order, `docs/notes/msl_cpp.md` "Open". | no draft |
| `clFlowCourse_Dtor` | game/clFlowCourse | 99.62 | `selected % 2` register swap | ; mwcc 11-09: same `selected % 2 + extra` swap as clFlowCourse_Update. regfix diag: `extra` (`li 4`) must be numbered after the backend temps of the signed `% 2` expansion (srwi/clrlwi/xor), i.e. it must itself be a BACKEND temp: CodeGen.c `allocate_local_vregs` numbers arguments, then named locals, then frontend @temps, and only then backend temps in codegen order, so no named local or inline local can get there. `round + (reverse ? 4 : 0)` / `if/else` forms become a branchless select (+1 insn); inline helpers (5 shapes), probe levers, decl solver: no. Needs an expression whose branchy value is materialised at codegen mwcc 11-09 (TEMPNEW trace): see mwcc_internals.md "Vreg numbering", open cases: the value must be a backend temp numbered after the other one; fn_801EE36C landed that way. ; tracesweep 11-09: `selected % 2 + (reverse ? 4 : zero)` with a local `zero = 0` takes gen_COND's one-branch path (COND_has_const 1/2) and matches the block, but `zero` only survives under opt_propagation off, which breaks both delete loops (98.14%). Need a zero arm that is not an EINTCONST after IRO. |

## onmokoworks Codex near misses (>= 99%)

Functions onmokoworks's Codex workers (cycles c10-c19, 2026-11-05..08) stopped
on at 99% or more. `%` is from `report.json` at main on 2026-11-08; "What is
left" is the worker's own summary of the remaining diff, trimmed. Most of these
are register-allocation residuals that six source-level hypotheses (decl order,
temporaries, expression forms, inline helpers, literal vs extern float, types)
did not move. The batch id names the worker's archive (HANDOFF + `worker.patch`)
in onmokoworks's local orchestrator folder; ask onmokoworks for one. Some of
these TUs are still under onmokoworks claims while cycle c19 runs.

| Function | TU | % | What is left | Tried / WIP |
| --- | --- | --- | --- | --- |
| `clFlowCourse_Update` | game/clFlowCourse (merged 11-09) | 99.87 | 62 argument-mismatch rows plus one inserted/deleted row pair for scheduling: color pack r0/r3/r4 instead of target r4/r0/r3 at +1F8..24C, +F5C..FB8 and +186C..1894; selection load scheduled at +478 instead of +480;... | 6 approaches (c19_u2_20261107) |

## Data layout / TU split problems

The code is probably right; the target addresses data through a section base
the current TU does not own, or the TU was split out of a bigger file.
See "Pooled base registers" and "Over-split TUs" in `docs/matching_rules.md`.

| Function | TU | % | What is left | Tried / WIP |
| --- | --- | --- | --- | --- |
| (TU boundary, all 40 functions 100%) | game/CardCreate_Page.cpp (merged 11-09: .text 0x800668FC..0x8006B32C, 13 units UI_PageDispatcher..CardCreate_Page; owns .data 0x803FBF80..0x803FDF28) | 100 (TU Matching) | n3 11-09: CardCreate_Page 93.4 -> 100 once its five option tables are separate `static` objects at the start of the TU's .data (target `addi r4, r30, OFF; lwzx`, anchor + object, §40). Every other pool object stays a global definition so the pages that name one object keep `lis/addi sym`. The real TU is larger: `CardCreate_Page_data_803FBF80` is the .data anchor and `lbl_8030E598` the .rodata anchor of every test-menu page from CardRW_ErrorDisplay (0x80066350) to ServiceMenu_Page (0x80073B00), 36 units; the other 23 only reference the pool by extern and can be merged later (merge_tus.py handles the C/C++ mix now). The unit is Matching since the follow-up: the five missing extab entries came from sections whose lib group had `-Cpp_exceptions on` (merge_tus now reads each TU's real compile command). 11-09 22:45Z: extended by 14 units to .text 0x80070EA8 (27 units, Matching). Step tables `CardRW_CleaningTest_Page_data_803FDB58`..`CardRW_Renew_Page_data_803FDDD8` must be defined with their real struct type; a `void *[]` pool object accessed through a cast swaps r0/r3 in `table[i]` (9 fns 99.9 until typed). Remaining 9 pages (FlashFadeOverlay_Draw 99.65, SwitchTest_Page 99.9 are not pool related) stay split so the unit stays Matching. 11-10 01:10Z: last 8 units appended after SwitchTest_Page matched; TU complete to 0x80073E20, Matching. |
| (TU boundary, all functions 100%) | game/fn_801F7604.cpp (merged 11-09: 0x801F7604..0x801F89F0, 14 units, Matching) | 100 | n3 11-09: the TU most likely starts earlier and ends at the sinit fn_801F89F0 (0x801F8A34). Evidence: (1) `~MixDrawS56` weak copy is dtor_801F6BD0, i.e. a function before 0x801F6BD0 already used MixDraw in the same TU; (2) fn_801F89F0 (.ctors) constructs the global lbl_806796FC with fn_801F6804 and GX_BeginDraw/GX_EndDraw use it; (3) vtables lbl_804E5524/5538/5558/5578 are assigned by hand (`vt = lbl_...`), the real classes are virtual. Candidate range 0x801F6454 (DisplayBuffer .bss 0x806795B8) or 0x801F6588 .. 0x801F8A34, about 20 more units incl. OverlayViewSetup (fn_801F6588 NonMatching, FPR order). | Merge found from flipcheck: fn_801F7604 and dtor_801F8214_nm1 both defined the pool lbl_803BEDC0. The three C destructors became the weak inline copies of fn_801F7604's node classes; one DrawQuad7F50 class with a tag overload replaced DrawQuadLocal8214/DrawQuadS so only one dtor_801F8214 is emitted. A dummy struct declaration after the user function flushes the weak copies at the right place. |

### Pool-ownership audit leftovers (2026-11-08, `tools/pool_audit.py`)

Full list: `docs/reports/pool_audit.md` (regenerate after a split change). Rows in
onmokoworks-claimed TUs are not repeated here. Landed: Scene_80170B5C owns
.rodata 0x8036E220..0x8036E728 (514b9cf); clMiyoshiCardCreate owns .rodata
0x802EE028..0x802EE320 (818ff71) and .data 0x803F9E18..0x803F9F2C (6d11ef9).
Fix recipe (R1's anchor rule): define the pool objects in file order BEFORE
the functions (static for TU-private, global `lbl_` for names other TUs or
asm use), wrap unreferenced ones in `#pragma force_active on/reset`, add the
split, and when the new range starts after pad bytes add a
`lbl_<pad> ... scope:local` symbol (otherwise dtk gives the previous TU a gap
symbol that crosses into the range and REPORT fails). A common
`{1.0, 0.7, 0.9, 0, 500, 66.67, ...}` float table (header static) sits at the
start of several TUs' .rodata (clKPTrap 0x8036E220, KartDriver 0x802E9F80):
it marks a TU rodata start.

| Function | TU | % | What is left | Tried / WIP |
| --- | --- | --- | --- | --- |
| `KartDriver_InitFull` | game/KartDriver_InitFull | asm | Owns .rodata 0x802E9F80..0x802EAF00 now (0651d19, objects generated by `tools/data2c.py`). The .data pool 0x803F5928..0x803F5BF4 cannot be split off: dtk reports a link-order cycle with RenderObj_UseItem.c (its .data 0x803F5BF4 follows), so RenderObj_UseItem..KartDriver_InitFull is one bigger original file. InitFull as C still needs the native EH (24 cleanup ranges). | |
| `fn_801232E0` | game/ZoneList | asm | .data 0x8048DAA8..0x8048DFB8 (25 objects) also used by NokoNokoChallenge_GetCoinDivisor (0x80122E80). ZoneList cannot own it alone: MiniGame.c (text 0x80123050, just before ZoneList) owns .data 0x8048E158, so a ZoneList split below that is a link-order cycle. Needs NokoNokoChallenge_GetCoinDivisor.c + MiniGameBase.cpp + MiniGame.c + ZoneList.c (0x80122E80..0x801240B4, mixed C/C++) merged into one TU that owns 0x8048DAA8..0x8048E178. **11-09 n3 C prototype:** it is the `__sinit` of that merged TU (the .ctors entry, last fn before ZoneList proper at 0x8012347C; the TU really starts at NokoNokoChallenge.c 0x80122C0C, because rodata 0x80355078..0x80355840 used by GetCoinDivisor/MiniGame sits before NokoNokoChallenge.c rodata 0x80355840). Source: `struct Pair {int a,b;}; static const Pair kEndA/B/C/D = {-1,-1};` (sdata2 0x806D6E18..E34, order A,C,B,D) and 24 tables `Pair tbl[N] = {{20,2},...,kEndX};` (A 6x0x30, B 6x0x28, C 6x0x28, D 6x0x38) after the 0xC0 pointer table. Register allocation and stack temps are exact on GC/1.3.2..2.7; only the post-RA schedule differs (target issues the spill stores of D1..D4 before the A3..A5 addis, as if the table stores also waited for the spill stores). Tried: struct-in-struct, 2-D arrays, static/extern/volatile ends, address-taken tables, operator=, compound literals, pragmas, all compiler versions. Scratch generator /tmp only; do the TU merge first, then retry with `mwsched explain`. |
| `VSMode_FrameUpdate` | game/VSMode_FrameUpdate | asm | VSMode_Init in the same TU is C since 11-10 (regalloc_patterns 89). The TU owns .rodata 0x80320960..0x80321178 and .data 0x8040E728..0x8040E780, so VSMode_FrameUpdate (0x13A8 bytes) can be rewritten against the real pool; nobody has a draft yet. | hand <0x80180000, 11-10 |
| `card_rw_state_machine*`, `card_read_state_machine`, `card_save_trigger`, `CardSave_Tick_CaptureAndStart` | game/card_* | asm | Base lbl_80598A60 is one big backup-data object in .bss (0x6A20) that dtk split; not a pool, fix the symbol sizes instead. | n3 11-09 (group B of docs/agents/asm_fn_split_20261109.md): all five contain the `lbl_80598A60.player = g_playerData` snapshot copy, so they wait on its shape; card_force_backup_now (CardForceBackup.c, 248 diff lines) is the 50-line test bed. Target: dest `&lbl_80598A60` kept in r31 across both `__copy` calls, src `&g_playerData` volatile and rematerialized after each call, head 0..0xa4 loaded as one group with spills. Found: `#pragma opt_propagation off` + `ShadowBackupSnapshot *b = &lbl_80598A60; b->player = g_playerData;` gives dest r31 + the single spill group (230 lines), but src is then kept in r28 and the `__copy` args are hoisted, so spills start at 0x44. With propagation on every dest form is rematerialized (382-412). No effect: CardLoadShadowMatchPrivate.h layout, inline helpers/member fn/reference/`register`/`volatile` dest, GC 1.1-2.7 (1.2.5n = block-copy loop), the other opt_* pragmas. Open question: what keeps a constant dest address in a saved reg while the src is still propagated. Lead (same day): the .bss section anchor. A test TU that defines three .bss objects and touches all three in the function (`s0[0]=2; fl[0]=1; *(Snap *)pl = g_playerData;`) gets `...bss.0` kept in a saved reg, `&g_playerData` rematerialized after each `__copy` exactly like the target, and the target's lis/addi src pattern; one or two referenced objects never use the anchor (w_/x_/z_ tests). The target relocs say `lbl_80598A60` because dtk names the anchor by the first symbol: the card TU's .bss starts at 0x80598A60, and dtk's lbl_80598A60 (0x2A) / g_DebugPrintfEnable / lbl_80598A8B / g_jvsDebounceEnable / g_displayOffsetX/Y / lbl_80598AB0 (0x69D0) / g_backupShadowCopy (0x6A20) are probably that TU's real objects (captured = 0x80598AC4, player = 0x80598AF0). CaptureAndStart's `addi r31, r28, 0x90` + folded first group is the §13 'first access folded, rest through a pointer' shape. Counter-evidence checked right after: lbl_80598A60 is the one BackupData object (include/game/BackupShadowCopy.h; card_backup in card.c at 0x800746A8, Backup_ClearAll etc. use it as extern, g_backupShadowCopy is its 0x6A20 shadow), so the dtk symbols inside it are just fields and the card file cannot have owned it. The anchor lead therefore only fits if the copy's dest is reached the same way through some other mechanism; still open. |

## R2 wind-down 2026-11-08 11:45

- **fn_801661FC** (game/Scene_801661FC, 100%): the matching source keeps the owned read-only data and passes all three name lookups directly to the label renderer. See the resolved row above.
- Parked with notes in the queue (cperm/declsweep/pragmasweep gave 0):
  fn_801BAA88 leftovers (Nb80425), fn_80222968 (N139eab),
  VoiceEvent_PushRace (N6e2d04), fn_801E9E74 (N5f265a).

## Control-flow / branch shape

| Function | TU | % | What is left | Tried / WIP |
| --- | --- | --- | --- | --- |

## Still inline asm (the report counts these as 100%)

TUs with inline asm count as matched in the report, so these show 100% there
but are still asm. Each has a C/C++ draft that did not match.
`tools/scan_asm_fns.py` lists all of them. Rows marked "naari3 claim" are being
retried by one of naari3's threads right now; skip those until the claim closes.

| Function | TU | Best draft / what is left | WIP |
| --- | --- | --- | --- |
| `SoundMgr_Play` | game/clsound/fn_801913B0 | 11-09 hand pass: 416/416 instructions, 104 register-only diff lines (was 265). Levers that helped: free-slot loop walks `slots` itself (`for (i = 0; i < 32; i++, slots++)`), separate counter for the type-2 loop, no named `def` (use `lbl_80379554[index].info.x` directly), main decl order `s, info, i, slots, j, index, slot, category`, `SoundQueue_Push(SoundQueue *q, SoundInfo *info)` with indexed `q[i]` find. Left: (1) `addi r6,r5,0` / `mr r7,r6`: target materialises the `ClSound_InitSoundSystem_bss_80678378` base into the long-lived value and copies it for the find iterator, ours coalesces the materialisation with the iterator (named<->temp copies never merge, so `slots` must be a temp, not a named local); same family in Push (base r3 vs r11); (2) first inlined queue-stop instance i/e/&q[k] = r12/r30/r31 vs r31/r12/r30 (second instance matches); (3) unrolled free-loop tail increments pointer before counter. Dead ends: body wrapped in an inline taking `slots` (not inlined; always_inline gives 415 instrs), Push expanded into main, inline-local decl order, leversweep (96.2%) | `docs/wip/SoundMgr_Play_104lines.c` (body only; goes after the existing inlines in the TU) |
| `fn_80147900` | game/RaceHud_80147470 | 2 lines (`mr r3, r4` copy of `-0x100`). fn_80147AF4 / fn_80147CE8 landed as C in 72f59e72 (unit is GC/2.6) | `wip/fn_80147900_9952_gc26.c`; see the asm table row above for the forms tried |
| `KartItem_Tick`, `KartItem_OnKartHit`, `KartItem_ApplyImpact*`, `KartItem_PerFrameStep` | game/auto_ONKARTHIT_block | GC/2.6 TU; drafts 24-130 lines off; some need header edits first (naari3 claim #2171) | `docs/archive/drafts/*.handoff.md` in this repo |

## Pragma hints from a per-function `opt_*` sweep (2026-11-07)

naari3's asm→C (A) thread compiled each near miss with one extra
`-pragma "opt_X off"` and compared the single function. These TUs are under
onmokoworks claims and were not touched; the hints are for whoever owns them.
Rows above also carry a HINT note where one applied.

| Function | TU | Pragma | Probe result |
| --- | --- | --- | --- |

## Parked 2026-11-07 22:10 (mid-range thread)

| Function | TU | % | What is left | Tried |
| --- | --- | --- | --- | --- |
| `ItemEffectBus_ApplyItemEventClear` | game/ItemEffectBus | asm (C draft is 1 instruction off). The draft is a 0x121-case switch (case bodies in address order; the five `bits = const` groups, then one `ClearMaskI(bus, X)` inline per Commit case, then `default: return;`) with the ClearByTable8 tail as a static inline. It needs the TU's .data split to start at 0x803FF4E0 so it owns jumptable_803FF4E0, plus a `@N` -> jumptable_803FF4E0 rename. Writing the masks as `ClearMaskI(bus, bit)` (`bus->mask & ~mask`) is what keeps case 0x5A's `and` with -1 unfolded. Left: cases 0x1A/0x23 store `driver->0x2B1 = 0` from `li r4, 0`; ours uses r0. | an inline with a byte param, block/function-scope zero locals, `event = 0` reuse, `bits` order, pointer index form, pragmasweep (k=1, all), 10 min of cperm (stuck at 2). R4, 2026-11-08. R6 11-08 also tried: plain store / pointer temp / `= event = 0` (with opt_propagation, common_subs, lifetimes or dead_assignments off), bits assigned before the store, int/short/char param types, nested inlines (bus-taking wrapper), a static function auto-inlined via `#pragma auto_inline on`, and C++ member inlines (`KDrv::SetFlag(u8/bool/int)`, `Clear()`). All give `li r0`. | `notes/r4/ItemEffectBus_ApplyItemEventClear_1insn.c`, `notes/r4/ItemEffectBus_ApplyItemEventClear_splits_renames.diff` **11-09 late (n3 nonreg thread)**: colouring trace says the zero vreg's only neighbours are r32/r34/r42, so r0 is free and wins; the target needs that vreg to interfere with physical r0 (used as a base/`addi` rA at regalloc time, or r0 live across the block). Also no change: `event = 0` with opt_propagation/opt_lifetimes off, long long inline param or local, bitfield store, 1-byte struct copy, reusing `bits`, index variable, one-trip `for`/inline loop/memset-like helper (do-while keeps a real loop), NULL cast, `event -= event` / `^=` / `&= 0` / `*= 0`, comparison results (emit real code). Every other `stb 0,0x2b1` in the dol uses r0, so this is likely a param-passing shape (r3 = driver, r4 = 0 looks like a non-inlined call's args), not a plain store. **n3 11-09 23:50 (second independent pass, same result):** also no change with volatile store, signed char/int param, int-returning setter, param order swap, two-level inlines, `auto_inline on` + plain static setter, 64-bit zero expressions through an `ItemEffectMask` inline param, bits assigned before/after the store. The draft needs the four `lbl_806D34F8..3504` externs as `extern const unsigned int` (non-const: 98.40). Untested: other compiler versions for this TU, C++ member setter. |
| `TornadoEffect_ComposeRenderMatrix` | game/TornadoEffect | asm (0xA84), the last asm function in the TU. The v7 C draft is 251/673 lines off in mcmp. It uses the EnemyRun matmul form (row/column pointers, `output[n+j]`, then a copy loop), `#pragma use_lmw_stmw on`, and float literals. With those, the matmul loops, stmw and the literal pool all match. Still wrong: right after the first matmul the target keeps `&a` in r30 (`addi r30,r1,0x114`), so every other nonvolatile register is shifted by one; the EC/F0/F4 scale loads are interleaved with the identity zero stores; inside the loop the target uses `addi r8,r4,4` as the column base for j>=1; and the tail position add uses lfs plus stack stores (x@0x10, y@0xc, z@0x8) where we copy the struct with lwz/stw. | Tail vec as separate members, z/y/x member order, an inline AddTrans taking a pointer or a value (418-427, worse); k-loop forms; 2D vs flat indexing; `t[n++]`. R6, 2026-11-08. | `docs/wip/TornadoEffect_ComposeRenderMatrix_v7.inc` |

## Near-miss pass 2026-11-08 11:00-11:30 (gaveup-retry thread)

None of these landed. They are listed so the next try skips what failed.

| Function | TU | % | What is left | Tried |
| --- | --- | --- | --- | --- |

## R5 wind-down 2026-11-08 11:45

| Function | TU | % | What is left | Tried |
| --- | --- | --- | --- | --- |
| `fn_80184928` | game/dlistutil/fn_80184928 | 98.19 | Only saved-register numbering differs. Target: jobj r21, pobj r19, out r20; ours swaps jobj and out. Best decl order cut the diff from 216 to 160 lines (WIP: docs/wip/dlistutil_fn_80184928/fn_80184928_decl160.c). | 395 of 3000 random orders of the 14 locals (stopped at wind-down). Next: finish that sweep, then dependency-respecting statement-order sweeps (that matched TextRenderer_DrawEntry, bc31b3a). |
## Wind-down 2026-11-08 11:45 (autopipe3 thread)

| Function | TU | % | What is left | Tried |
| --- | --- | --- | --- | --- |


## autopipe2 pass 2026-11-08 10:00-11:45

KartItem_Dtor (8c7b244) and fn_80164614 (5b467cc) landed. These did not.

| Function | TU | % | What is left | Tried / WIP |
| --- | --- | --- | --- | --- |

## R1 wind-down 2026-11-08 11:50 (SceneList_80157EA8 option menu)
OptionMenuDraw.cpp was merged into SceneList_80157EA8.cpp (dbc2a11) so the option-menu page drawers can read its .rodata pool through the section anchor; the rodata is kept under `#pragma force_active` while some readers are still asm. fn_801596D4 landed (0d77eab). The C++ drafts for the next two are in docs/wip/scenelist_optionmenu/fn_80158CE4_fn_8015915C_r1.cpp; drop them in for the asm bodies and remove each one's manual extab_/extabindex_ entries and renames.
- fn_80158CE4 (time-attack page, 34 diff lines): the structure matches. Float args that the target reloads per call must be literals (0.85f, 0.5f, 0.4f). What's left: y and rowY swap f21/f22, and the `course*2 + mode + 0x7E4` id is scheduled earlier than in the target (four operand orders tried).
- fn_8015915C (versus-record page, 74 diff lines): the structure matches, and the strings and optionThresholds go through the anchor. What's left: rowY gets f25/f26 where the target uses f24 for every block, loop-3 colX/rowY are swapped, and in the digit loops xoris/addi use r0/r3 swapped. cperm ran 10 min with no gain; this TU is slow to permute (~3000 lines). ; n3 11-09 23:10: the r1 draft now scores 99.5 as is (one function-level `rowY` reused by all five blocks, `float colX` declared at the grid loop). Left: rowY is f25 and colX f24 (target rowY f24, colX f25: rowY is coloured after colX although it is defined in the first block), and the digit-loop r0/r3 swap (target `xoris r3` / `addi r0,r30,0x7c` / `lbzx r0,r26,r0`). No gain from: all 52 partitions of rowY into separate variables, colX merged into baseX, colX defined at the top (97.4) or used by the header calls (96.5), 12 declaration orders of rowY/baseX/colX (bcr order 99.54 but rowY then splits into two registers), grid colX/rowY def order, a separate gridY, the header y written out per call (no CSE across the calls, 89-97), px/py as call arguments (90.8), digit access as `*(digits+i)` / 2-D array / byte offset, a named px or digit local in the digit loops, `i * K` operand order, leversweep (arg-order-prototype, mul-fuse, dead-def-split, block-local-counter). regfix diag: rowY's vreg must be created after colX's.
- n3 11-09 23:20Z: Scene_8015AE3C.cpp (scene dtor) and Scene_8015AFCC.cpp (scene ctor) are now part of this TU (shared .sdata2 pool 0x806D8390..0x806D85E4). Once fn_80158CE4, fn_8015915C, fn_80159BD0 and fn_8015A6E4 are C, give the TU its .sdata2 split and switch every `lbl_806D8[345]xx` extern to a literal (first-use order must reproduce the pool); fn_8015A6E4 needs literals for its last rows.
- n3 11-10 00:40Z: fn_8015A6E4 is 100 % with literal floats too: docs/wip/notes/r1/fn_8015A6E4_match_body.c (F### = lbl_806D8###, turn into literals with fn_80159BD0_lit.py; harness edits in fn_8015A6E4_apply.py). What closed it: no `fraction` local in the falling branches (write `(t-10.0f)/10.0f` twice, CSE does it), second rising branch as `d = t-5.0f; scale first; alpha second`, GetRankLog through a pointer-typed singleton (`p == 0 ? 0 : p`).
- n3 11-10 00:10Z: fn_80159BD0 is 100 % with literal floats (regalloc_patterns §71): body docs/wip/notes/r1/fn_80159BD0_match_body.c, applied source fn_80159BD0_match_literals.cpp, helper scripts fn_80159BD0_apply.py / _lit.py. Not landed: literals need the .sdata2 split, which needs the other three in C.
- n3 11-09 23:50Z: LANDED. fn_80158CE4, fn_8015915C, fn_80159BD0 and fn_8015A6E4 are all C at 100 % in game/SceneList_80157EA8.cpp (unit Matching, 12/12). The last lever for the first two was the callee prototype order (regalloc_patterns §74). The notes above and below are history. Left to do: let the TU own .sdata2 0x806D8390..0x806D85E4.
- fn_80159BD0 (0xB14) and fn_8015A6E4 (C draft 99.91%, in notes/r1/OptionMenuDraw_cdraft.cpp) are still asm.

## asm-A wind-down 2026-11-08 11:50
- `Terrain_FindTriangleAtPosition` (98.41): the only real diff is that triCount is loaded into r0 where the target uses r4 (`lwz r4,4(r4); mtctr r4`). The 0.0f literal diff is only @N naming, since the TU owns 0x806D2384. Tried with no gain: pragmasweep all k2, every decl order, cell-pointer, countdown and inline-loop forms, and cperm 36k iterations.

## gaveup-retry wind-down 2026-11-08 11:50

| Function | TU | State | What is left | Tried |
| --- | --- | --- | --- | --- |
| `fn_8013AE20` (clCSAnim::update) | game/csAnim | asm (C draft 92.5%) | The TU owns its panic strings since fac53ae2 (.rodata 0x8035C678..0x8035C6B8). That changed nothing for the C draft, because the strings are only on the OSPanic path. Drafts: docs/wip/csanim/ (92.5 and cperm188). 11-09 n3: 214 -> 146 diff lines, 312/312 instructions (docs/wip/csanim/csAnim_fn_8013AE20_146lines.c). Everything up to the type-4 key block now matches: `px = k->x; py = k->y; px += x; py += y;` (in-place adds give the load-load-add-add order) and the colour through an inline `Pack2(r, g, b, 255.0f * k->a * alpha)` (the complex alpha operand passed as one argument is converted first and takes the first stack slot; the inline result is accumulated in r3 with r0 temps). Open: the interpolation tail (instrs 204-292). Target loads all 18 key floats before any store, keeps x/y lerps in f25/f26, computes the uv.u/uv.v/u18 fsubs+fmadds after the n->x/n->y stores and accumulates the colour in r0 with r3 temps (no `mr`). Hill climbs over the order of 9 lerp locals + 8 store statements (plain and inline Lerp, about 2500 compiles, full and register-blind scores) plateau at 146 lines / 56 shape lines; fully direct expressions drop the saved FPRs (296 instrs). | rodata ownership, global vs static strings; statement order of lerp locals/stores, inline Lerp, direct expressions |

## Data-ownership wind-down 2026-11-08 12:30 (pool audit thread)

Tooling: `tools/own_data.py apply` now reads the TU's own declared types (mwcc -E)
and `tools/data2c.py --types` emits typed definitions (scalars, exact floats,
pointer arrays, multi-dim). `python3 tools/own_data.py list --claims FILE` gives
the remaining candidates (~175 KB in Matching TUs). What blocked the rest:

| Unit(s) | Range | Blocker / next step |
|---|---|---|
| ItemLocalizedAsset.c + ItemAliasLocalizedVariant.c + ItemLocalizedName.c | .rodata 0x803DD9A0..0x803E56B0 | interleaved ranges -> link-order cycle; merge into one TU |
| TitleNameHud_nm1.cpp, zlib/crc32.c, misc3d fn_8016xxxx family, test-menu *_Page.cpp | various | link-order cycles vs neighbours (merge needed) |
| ZoneList.c | .rodata 0x80355078 (0xC0) | same MiniGame merge as the fn_801232E0 row above |
| OperationTime_Page.cpp, clsound/fn_80190A70.c, mobjclass/fn_8018219C.c, Backup_ClearHiScores, TwinSpriteOverlay, TaskBucketsCast, Frame, StrPcb_Tick | small | new section gets sh_addralign 8 at a 4-aligned address (main.dol shifts); needs the data split so the first object is 4-aligned-only (e.g. no double/8-aligned object first) |
| main.c | .rodata 0x80328C08 | scene table must be `const void *const`, but a declaration elsewhere is non-const; fix the decl then re-apply |
| game/sprite/fn_801A1174.c | .data 0x80496BD8 | owning makes the C fn use the section anchor (100 -> 99.1) |
| CourseTables.c, ShadowBillboard.c, fn_801DB800.c, StarItem.c, KartAlertPanel.cpp, EffectFA_* | struct-typed tables | data2c can't spell struct initializers; write them by hand (layout known in source) |
| Sci2Card_ReceiptTables.c, anon_80209FA4.cpp, clFlowClass_Update.cpp, CardPrintConfig.cpp, BananaPositionData_Init.cpp, Scene_8016303C.cpp | | own_data's insertion point lands inside an `extern "C" {` block or after `@etb` externs; insert by hand |
| fn_8010376C, BananaTriple_Tick_HeldAndHoming, FinalLapBanner_Init, fn_80105800, GabyouItem_BuildOrUpdateAttachTransform, fn_801109A0 | byte tables | code passes the table to a non-const `unsigned char *`/`char *` param; needs a cast at the call or a non-const decl (then it's .data, wrong) |
| GetKartParamBlock.c | .rodata 0x80383F28 (18 KB) | relocation inside a non-word object; hand-write |

## stmtsweep trial 2026-11-08 12:40

`tools/stmtsweep.py` rediscovers TextRenderer_DrawEntry (statement order reverted: 99.54 -> 100 in 73 builds, hill-climb over single-statement moves). On the near-misses below it found nothing; the residuals are not statement order.

| Function | TU | % | Finding |
| --- | --- | --- | --- |
| `fn_80184928` | game/dlistutil/fn_80184928 | 98.77284 (named matrix WIP) | `docs/wip/dlistutil_fn_80184928/named_matrix.patch` keeps the GX accessors and moves the matrix result to the named local (r27). All 383 opcodes align, but 70 instructions have different operands. GC/1.3.2 opens r31 with the loop-invariant address of pos[3]; the target opens it with the 16-bit vertex count. The pre-RA scheduler breaks a rank-2 tie in stack-address discovery order (+20, +32, +44 versus target +32, +20, +44). Making the count an out-parameter moves two address homes but leaves pos[3] wrong. Explicit per-primitive locals, fully inlined wrappers and indexed destination readers did not repair the allocation. |

## Pool-merge sweep 2026-11-09 (data ownership / §13 thread)

Landed: b788065 (dtor_801F8214 owns the 801F8214..801F89F0 group, fn_801F894C 100),
8acbced (fn_801F27B4 owns Menu801F0CC0 + fn_801F26C8 + dtor_801F2724, +3).

| Unit(s) | Finding |
|---|---|
| clFlowCourse.cpp (`clFlowCourse_Init` 98.41, `clFlowCourse_Dtor` 99.62) | Target loads the .data anchor `clFlowCourse_data_8049B1E0` at entry and stores the vtable as `addi r0, r30, 0x1D4` (vtable 0x8049B3B4 = anchor + 0x1D4). Probes (GC/1.2.5, 1.3.2, 2.0, 2.6): MWCC NEVER addresses a vtable through the section anchor, also not a weak or unnamed-namespace one; and the anchor itself only appears once the fn touches 3 defined internal objects (2 are not enough). So the target vtable at 0x8049B3B4 must be an ordinary data object (manual table), not a compiler vtable. The data 0x8049B1E0..0x8049B4A8 (pool, typeinfo 3A8, vtable 3B4, then the jumptables of fn_801CE800 / fn_801CEB78 / clFlowCourse_Update / clFlowCourse) says 0x801CE800..0x801D1800 was one TU, with fn_801CE918/EB78/Update reaching 1E0/348/388 by their own symbols (declared extern before the definitions). Not merged. **Correction 11-09 (TaMode):** the vtable anchor IS reproducible with real C++ under `-inline deferred` + `-RTTI on` (class action runs before deferred codegen; see matching_rules §6), so this merge is worth retrying. **Landed 11-09:** the 6-TU merge (R2 patch docs/wip/r2/clFlowCourse_merge.patch, ported onto onmoko's later Update/fn_801D1684 fixes, GC/2.6 + -inline deferred + -RTTI on) matches Init; TU stays NonMatching for Dtor/Update. |

own_data batches (same thread): batch 1+2 tried the 39 largest candidates that were onmokoworks-claimed on 11/08
(landed 1c704c9, 2dd34c8, 82b1ef1, fc2a159, 4686689, +14 KB). Left, with the reason:

| Unit(s) | Blocker |
|---|---|
| misc3d fn_80167DDC / fn_80167F24 / fn_801680A0 / fn_80168B90, EffectFA_Update, test-menu pages (NetDiag_*, Stats_Display_UI, GameTestTopMenu_Page, MonitorTest_Page, ...) | link-order cycle with a neighbour that already owns data (merge needed) |
| TornadoItem.c | `const` tables compile into .data (C TU with inline-asm fragments) |
| Profiler_DrawBar.c | .rodata ends at 0x802E9C4A: gap_ symbol out of section bounds |
| ItemEffectBus, RaceHud_80147470, CardTaskChecks, CardRW_TestTopMenu_Page, AI_GetItemList, RaceScene_Init, Scene_80164614, Scene_8014E0C4, NetDiag_PacketRatioPage | TU already has that section; the new run is adjacent or split: extend the range by hand, objects in address order |
| VSMode_FrameUpdate, ItemHitRegistry, fn_801F9628, CollisionFile_Load, FlowDispatcher_ScopedTimer, clFlowItemSelect_Init, anon_8020F44C, fn_801807E0, CardCreditFlow, PushPrompt | typed / struct declarations in the TU (data2c emits words): hand-type the objects |
| 63 smaller candidates (8.7 KB in all, `own_data.py list`) | not tried |

## shapesweep passes 2026-11-09 (inline-structure search thread)

`tools/shapesweep.py` (beam search over inline helper / temp / accumulate /
getter / setter shapes; `batch` mode). Hits per pass:

| pass | targets | fns | hits |
| --- | --- | --- | --- |
| 1 | >= 99%, all moves | 77 | 2 landed: fn_80231D50 (float literal into a local), CardRegister_Session_Tick (`flag = x != 1` local, TU Matching) |
| 2 | 97-100%, opcode-identical (register-only) diffs, mwccdbg ranking | 116 | 0 |
| 3 | 97-100%, the 34 with opcode diffs, all moves | 34 | 0 |

Stopped after two zero-hit passes. Best partial results (not landed, sources in
docs/sweeps/shapesweep/):

- `Sci2Card_BuildItemGetReceiptLine` 98.80 -> 99.47: wrap `fn_801D5DE8(player) - count` (SOLVED 11-09 394b90b by tools/regfix.py: no inline + solved decl order)
  in a two-level inline. 7 rows are left: `ordinary` (target r25) and `remaining` (target r23) are swapped.
  Decl order (2000 orders) and statement order make no difference. File: Sci2Card_BuildItemGetReceiptLine_99.47.c
- `fn_8021DAB8` 100 -> 8 diff lines: `Id(isJapanese())` on both calls plus a layered helper on `3.0f * x14`. File: fn_8021DAB8_8lines.cpp
- `AI_CalcRivalAvoidance` 122 -> 74, `KartPhysics_ApplyCollisionForce` 70 -> 50,
  `PhysicsState_WallCollisionCheck` 118 -> 90, `fn_801826F8` 190 -> 115 (shape helpers; these read as fakematches as they stand).
- `fn_8019EB9C`: 12 -> 9 lines with opt_propagation off and 30 -> 20 without a pragma. A setter with
  permuted args, a getter and a helper that returns through a local changed nothing.

Lesson: both hits were "hoist a constant or a comparison into a local". On register-only
diffs, the inline-argument-order moves alone did not reach 100 in this pass.

## asm->C++ attempt 2026-11-09 21:40 (non-register near-miss thread)

- `fn_80148A44` (HudResSet ctor, game/RaceHud_80147470.cpp, still asm): C++ version reaches
  462/462 instructions, 12 register-only lines off. Source: `docs/wip/HudResSet_ctor_fn_80148A44_99.4.patch`
  (typed member arrays `HRes res[11]; HText texts[3]; ResTrio tail;` on a `HudResState` base give the
  `__construct_array` calls and the partial-construction extab; renames in extab_user_renames.json).
  Levers that worked: `short v = expr; if (q == 0) v = 0x1ECD;`, a 4-iteration `SetColors` inline loop
  (keeps the outer 11-loop rolled), `lbl[idx - 1].a` written out each time, sum order
  `len1 + m + len2 + 1`, named `extern const float` pool constants.
  Remaining diff, compiler rule: in the block before the colour loop the hoisted `li c,-256` has no
  DAG predecessor, so the pre-RA scheduler picks it in the idle slot right after `srwi` (sign temp of
  `param % 10`); it then interferes with that temp and the temp, the `3` constant and the loop offset
  each move up one register (r6/r7/r8, target r5/r6/r7). The target has `li r5,-256` after the `mulli`,
  sharing r5 with the sign temp: in the original the `li` was not schedulable before the `add`
  (separate preheader block until after regalloc, or a dependence removed later, then post-RA
  rescheduling with a WAR edge on r5). Not found: inline wrapper for the loop, label/do-while(0)/
  while/goto loop forms, statement reorders of the digit stores, literal vs parameter colour,
  GC/2.0-2.7 (same code), pragmasweep k=2 + decl order, leversweep, tracesweep, `mwsched resched`.
  11-10 retry after the TU moved to GC/2.6: same 99.437 and the same 12 lines. regfix diag: the sign temp of
  `param % 10` would have to be numbered below the loop-offset frontend temp and the `3` constant (any vreg
  in the named-local range gives the target registers). No change: `(int)`/`~0xFF`/named-local/`int c` colour,
  literal inside `SetColors`, explicit inner loop, `param % 10` in a local before `res[9].mode = 3`. Worse:
  `HRes *r = &res[i]` (98.2), const-ref colour (98.4), block-local counter (98.8), 11-loop in an inline
  (97.1, pointer walk 96.3), `res[10].mode = res[9].mode = 3` (99.1), four explicit stores (88.2).

### DbgMenu TU real extent (structure lead, 11-09)
`game/DbgMenu.cpp` is Matching since the extab fix (all `new` sites written as `new T(...)`, `ResCtrl` with an out-of-line ctor and an empty inline dtor, declared extab order). It still does not own its vtables: the target data 0x8041C990..0x8041CBA8 is one run of RTTI vtables (`{RTTI ptr, 0, Update, Render, Dtor}` plus 0xC base lists pointing at 0x806CF344 = MenuSceneBase RTTI), from the DbgMenu class (SpriteViewerScene_vtable_8041C99C, virtuals DbgMenu_HandleInput / DbgMenu_TickSubScene / DbgMenu_Dtor) to the scene 01 class (SpriteTestScene_vtable_8041CB94). So the original TU runs from DbgMenu_Dtor (0x800CE4C4, now `game/DbgMenu_Dtor.c`) to fn_800D2BE4 and was built with `-RTTI on`; every hand-written `XXX_Dtor(self, flag)` / `self->vt = lbl_...` in the file is a real virtual destructor. Converting the classes one by one (see `src/game/EnmyFaceEffect.cpp` for the RTTI/vtable renames) would let the TU own .data and .sdata 0x806CF33C.. and drop the two `active:` renames that keep DbgMenu_TickSubScene / DbgMenu_HandleInput alive.

### CoinChallenge TU (merged 11-09)
`game/CoinChallenge.cpp` = Draw, Update, dtor, ctor of `clCGameYI : clCGame : clJobRunner` (.text 0x802143E4..0x802151C8), GC/2.6 `-inline deferred -RTTI on -rostr`, Matching; it owns the course tables, vtable, RTTI and names. Left: the float pool 0x806DAE20..0x806DAE58 is this TU's too, but the target order is 0.8, 1.0, 0.1 while Update loads 0.8, 0.1, 1.0 (inline helper, named local, dead use and compare-polarity variants all keep 0.1 first), so .sdata2 past the "clCGame" name stays with the shared pool. `CoinChallenge_rodata_803C3DD8` (icon positions) is also read by ScoreDisplay_Init in anon_802151C8.cpp: the TU may continue past 0x802151C8.

