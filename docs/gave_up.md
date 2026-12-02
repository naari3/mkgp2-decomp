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
| all 28 fns (cLNormal3DWrap) | game/cLNormal3DWrap | 100 (TU NonMatching) | layout only. Real virtual dtors + `-RTTI on` + `#pragma readonly_strings on` at the end, `-inline noauto,deferred`, functions written in reverse address order, owning .rodata 0x80312810..50 / .data 0x803FE458..80 / .sdata 0x806CEFD0..E0: all sizes and data/rodata/sdata order match. Left: the weak template base dtor copy (dtor_800897B8) is emitted right after the ctor instead of last (10 bl bytes off). Defining it out of class after Mgr_Dtor moves it last but then Mgr_Dtor stops inlining it; dtk refuses a separate split for it ("reversed extab group") | thread B: wip/cLNormal3DWrap_rtti_deferred_wip.cpp + .patch, TIPS.md |
| all 7 fns (WarpZoneVector_Reserve) | game/WarpZoneVector_Reserve | 100 (TU NonMatching) | over-split from WarpZoneVector_Insert: the throw type string `!std::exception!!std::logic_error!!std::length_error!!` is lbl_803284C0, owned by Insert (-rostr). Flipping alone emits a second copy in .data. A merged TU needs Reserve's functions before Insert in source (reverse emission), the Insert header's placement new without `throw()` vs Reserve's with it, and the Storage dtor not inlining Clear (Reserve uses a renamed ClearCall) | thread B: tried a straight concatenation, Insert 21 / Reserve 19 lines off |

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

## Data layout / TU split problems

The code is probably right; the target addresses data through a section base
the current TU does not own, or the TU was split out of a bigger file.
See "Pooled base registers" and "Over-split TUs" in `docs/matching_rules.md`.

| Function | TU | % | What is left | Tried / WIP |
| --- | --- | --- | --- | --- |
| (TU boundary, all 40 functions 100%) | game/CardCreate_Page.cpp (merged 11-09: .text 0x800668FC..0x8006B32C, 13 units UI_PageDispatcher..CardCreate_Page; owns .data 0x803FBF80..0x803FDF28) | 100 (TU Matching) | n3 11-09: CardCreate_Page 93.4 -> 100 once its five option tables are separate `static` objects at the start of the TU's .data (target `addi r4, r30, OFF; lwzx`, anchor + object, §40). Every other pool object stays a global definition so the pages that name one object keep `lis/addi sym`. The real TU is larger: `CardCreate_Page_data_803FBF80` is the .data anchor and `lbl_8030E598` the .rodata anchor of every test-menu page from CardRW_ErrorDisplay (0x80066350) to ServiceMenu_Page (0x80073B00), 36 units; the other 23 only reference the pool by extern and can be merged later (merge_tus.py handles the C/C++ mix now). The unit is Matching since the follow-up: the five missing extab entries came from sections whose lib group had `-Cpp_exceptions on` (merge_tus now reads each TU's real compile command). 11-09 22:45Z: extended by 14 units to .text 0x80070EA8 (27 units, Matching). Step tables `CardRW_CleaningTest_Page_data_803FDB58`..`CardRW_Renew_Page_data_803FDDD8` must be defined with their real struct type; a `void *[]` pool object accessed through a cast swaps r0/r3 in `table[i]` (9 fns 99.9 until typed). Remaining 9 pages (FlashFadeOverlay_Draw 99.65, SwitchTest_Page 99.9 are not pool related) stay split so the unit stays Matching. 11-10 01:10Z: last 8 units appended after SwitchTest_Page matched; TU complete to 0x80073E20, Matching. |
| (TU boundary, all functions 100%) | game/fn_801F7604.cpp (merged 11-09: 0x801F7604..0x801F89F0, 14 units, Matching) | 100 | n3 11-09: the TU most likely starts earlier and ends at the sinit fn_801F89F0 (0x801F8A34). Evidence: (1) `~MixDrawS56` weak copy is dtor_801F6BD0, i.e. a function before 0x801F6BD0 already used MixDraw in the same TU; (2) fn_801F89F0 (.ctors) constructs the global lbl_806796FC with fn_801F6804 and GX_BeginDraw/GX_EndDraw use it; (3) vtables lbl_804E5524/5538/5558/5578 are assigned by hand (`vt = lbl_...`), the real classes are virtual. Candidate range 0x801F6454 (DisplayBuffer .bss 0x806795B8) or 0x801F6588 .. 0x801F8A34, about 20 more units incl. OverlayViewSetup (fn_801F6588 NonMatching, FPR order). | Merge found from flipcheck: fn_801F7604 and dtor_801F8214_nm1 both defined the pool lbl_803BEDC0. The three C destructors became the weak inline copies of fn_801F7604's node classes; one DrawQuad7F50 class with a tag overload replaced DrawQuadLocal8214/DrawQuadS so only one dtor_801F8214 is emitted. A dummy struct declaration after the user function flushes the weak copies at the right place. n3 12-01: the 0x801F6BD0..0x801F8A34 merge as nsG2DLoad classes reproduces the layout but fails on a compiler conflict; see docs/notes/rtti_classes.md (nsG2DLoad row) and docs/wip/classes/G2DLoad.cpp. |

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
| `Tornado_FlightTick` | game/TornadoItem (`tornado_fragments/ti_flight.inc`) | asm, C draft 96.27 -> 99.96 (2026-12-01). What moved it: `#pragma use_lmw_stmw on`; the three slot loops walk a `char *` from `sub` and read the slot at `+0x5C`; `+=`, `*=`, `-=` for the float updates (operand load order); one stack temporary per struct copy (4 of them, frame 0x60); the last loop has its own index and pointer, initialised `j = 0; p = sub;`, declared `j, p, slot, sub` before the floats and `i` last (120 orders tried, 8 give the target registers); `k = (float)sin(..); x *= (1.0f + k) / 2.0f` (division by 2 gives the `sum * 0.5` operand order, `* 0.5f` gives `0.5 * sum`). LEFT, 2 instructions + the 0.8 register: `SpriteSlot_SetScaleXYZ(o, sx, sy, sx)` with `sx = sy * sub->f20` before `if (j != 0) sy = sy * (0.8f * phase + 0.2f)`. Target `fmuls f3,f2,f0 ... lfs f1,0.8 ... fmr f1,f3`, draft `fmuls f1 ... lfs f3,0.8 ... fmr f3,f1`. Reading of InterferenceGraph.c `coalescenodes`: arg moves are merged with the physical register in instruction order, so `sx` goes to f1 unless it interferes with f1 at that point (a tiny test where `phase` is a parameter living in f1 gives exactly the target shape). In the target nothing visible keeps f1 busy. About 60 source shapes tested on GC/1.3.2 without effect: separate `sz` (copy before/after the branch, chained `sx = sz = ..` puts the `fmr` BEFORE the branch and 0.8 in f4), inline wrappers (xyz, xz+y, with the `if` inside, modified parameter), ternary in the argument, compound product, extern floats instead of literals, double-typed copy, reuse of the local at other calls (webs are split, no effect), declaration orders. Second pass (after regalloc_patterns 127): the pre-colouring scheduler orders the three argument moves of the call block in pcode order when they tie (trace: `FMR f1,sx; FMR f2,sy; FMR f3,sx`, all roots), so the coalescer meets f1 first. The target needs `FMR f3,X` met first, i.e. the f1 move must have a predecessor in the call block: a copy `T = X` that reaches the backend as its own register (then `X` merges into f3, `T` into f1 and the copy is the `fmr f1,f3`). Every source-level copy is folded by IRO before the backend sees it; a local `float[3]` is promoted by IRO too (and `changearraytoregisters` only takes 8-byte float elements). Pragmas checked on the function without effect or worse: scheduling 603 / 604 / off, opt_common_subs, opt_lifetimes, opt_propagation, opt_dead_assignments, opt_loop_invariants, opt_strength_reduction, opt_unroll_loops, peephole off, fp_contract off. Next idea: any construct whose copy survives IRO (a value that IRO sees as two definitions). Data: when the asm goes, the float literals must come out in the target order (`lbl_806D628C` 0.0888, `6290` 0.00556, `6298` -12.57, `629C` 25.13, `62A0..A8`). |
| `card_read_state_machine` (`card_save_trigger` and `CardSave_Tick_CaptureAndStart` are matched: 6debb75, regalloc_patterns 126) | game/card_* | asm | Base lbl_80598A60 is one big backup-data object in .bss (0x6A20) that dtk split; not a pool, fix the symbol sizes instead. | n3 11-09 (group B of docs/agents/asm_fn_split_20261109.md): all five contain the `lbl_80598A60.player = g_playerData` snapshot copy, so they wait on its shape; card_force_backup_now (CardForceBackup.c, 248 diff lines) is the 50-line test bed. Target: dest `&lbl_80598A60` kept in r31 across both `__copy` calls, src `&g_playerData` volatile and rematerialized after each call, head 0..0xa4 loaded as one group with spills. Found: `#pragma opt_propagation off` + `ShadowBackupSnapshot *b = &lbl_80598A60; b->player = g_playerData;` gives dest r31 + the single spill group (230 lines), but src is then kept in r28 and the `__copy` args are hoisted, so spills start at 0x44. With propagation on every dest form is rematerialized (382-412). No effect: CardLoadShadowMatchPrivate.h layout, inline helpers/member fn/reference/`register`/`volatile` dest, GC 1.1-2.7 (1.2.5n = block-copy loop), the other opt_* pragmas. Open question: what keeps a constant dest address in a saved reg while the src is still propagated. Lead (same day): the .bss section anchor. A test TU that defines three .bss objects and touches all three in the function (`s0[0]=2; fl[0]=1; *(Snap *)pl = g_playerData;`) gets `...bss.0` kept in a saved reg, `&g_playerData` rematerialized after each `__copy` exactly like the target, and the target's lis/addi src pattern; one or two referenced objects never use the anchor (w_/x_/z_ tests). The target relocs say `lbl_80598A60` because dtk names the anchor by the first symbol: the card TU's .bss starts at 0x80598A60, and dtk's lbl_80598A60 (0x2A) / g_DebugPrintfEnable / lbl_80598A8B / g_jvsDebounceEnable / g_displayOffsetX/Y / lbl_80598AB0 (0x69D0) / g_backupShadowCopy (0x6A20) are probably that TU's real objects (captured = 0x80598AC4, player = 0x80598AF0). CaptureAndStart's `addi r31, r28, 0x90` + folded first group is the §13 'first access folded, rest through a pointer' shape. Counter-evidence checked right after: lbl_80598A60 is the one BackupData object (include/game/BackupShadowCopy.h; card_backup in card.c at 0x800746A8, Backup_ClearAll etc. use it as extern, g_backupShadowCopy is its 0x6A20 shadow), so the dtk symbols inside it are just fields and the card file cannot have owned it. The anchor lead therefore only fits if the copy's dest is reached the same way through some other mechanism; still open. 2026-12-01 (asm->C thread), CardSave_Tick_CaptureAndStart 82.97 -> 94.18: a flat struct is copied field by field (lbz/lhz/lwz) but a struct of structs is copied as words, so the snapshot type needs one FLAT struct for 0..0x64 and one for 0x68..0xA4 (card_force_backup_now's prefix/progress/records split gives one merged group here). With `bk->player.stats.head = g_playerData.stats.head; dst->stats.records = g_playerData.stats.records; ...` and `dst = (CardPlayerSnapshot *)((char *)bk + 0x90)` the group order, the spills, both `__copy` calls and the inventory group line up; `use_lmw_stmw on` is needed. Left: target has bk in r28 and dst = `addi r31, r28, 0x90` (records and later stores go through r31, the first range through 0x90+k(r28), which is what Peephole.c ADDI_L_S leaves when dst is a real register variable), ours folds everything onto one base; and ours hoists the 0x68/0x6C loads into the first group. No effect or worse: `__restrict` on dst or src (72), dst via member/array/int cast, two defs, operator= / member Capture() (83), implicit memberwise copy (32), `opt_propagation off` (75, P still folded). Same day: `card_save_trigger` landed at 100% (inlined capture = `lbl.captured = 1; dst->stats = *stats;` with ONE flat 42-field stats struct read through `const CardPlayerStats *__restrict`, then unlockFlags / bytes121 / inventory member by member; a prefix/progress/records split leaves the last two loads behind the stores, 95.67). The `rand() % 20 == 0` flags are `(bool)OneIn(20)` with `static inline int OneIn(int n) { return (rand() % n == 0) ? 1 : 0; }` (srwi 5 + neg/or/srwi 31). That flat-42 form gives 74.65 in CaptureAndStart, whose target splits at 0x68 and keeps the +0x90 pointer. 2026-12-01 (asm->C thread B), `card_read_state_machine` NON_MATCHING draft 62.19 -> 92.83 on main c82c578, 812 = 812 instructions, 14 lines left when registers are ignored (docs/regalloc_patterns.md §122). What worked: ONE flat class for the whole 0x1DC bytes (30 scalar members for 0..0x64, `unsigned int rec[16]`, the two byte arrays, the inventory scalars) copied with the implicit `operator=` (a new block starts when a block passes 100 raw pcodes at a statement start, scalar members are 7 each, so the first copy splits after 15 + 15 members like the target); the same typed object for the conditions; `*(T *)&lbl.player = g` for the snapshots; `#pragma exceptions on` + `use_lmw_stmw on`. A cast-only variant (same class, every access through `*(T *)&..._p14`) scores 97.43 but reloads the condition bytes, so it is further away in structure. Left: the target reads words 4 and 8 of both snapshots through the fresh `&g_playerData` of word 0 (lwzu), ours through the r15 base shared with the first copy; r3/r4 and r25/r26 swaps in the first copy. Next idea not tried: find a member form for words 4/8 that costs the same raw pcodes but whose address is not shared between the first copy and the snapshots. 2026-12-01 later (thread B, CardSave_Tick_CaptureAndStart stays at 94.18, claim #6658): measured with a statement-start dump of the raw pcode count (one `fprintf` in CodeGen.c `newstatement`, native GC/2.6 build). The draft's case block is: two inventory stores 5 + 5 raw pcodes, `dst` 3-4, `captured` 4, head members 6 each (lis/addi/load + lis/addi/store, both sides global), record members 4 each (through `dst`). The cut after 100 therefore falls after 15 head members, the second raw block holds 15 members (90) and takes two or three record words before it is cut: that is the '0x68/0x6C hoisted into the first group' difference. The target needs the second cut exactly at the first record word, i.e. the first raw block must end after 13 head members (start of the 14th > 100) so that the second holds 17 (102). Ours reaches 99-100 at that point in every natural form tried (D before/after `captured`, `bk` via `void *`, char/int cast `dst`, a nested slot struct at 0x64, signed-char sources which add one `extsb` per byte member). Forms that do reach 101 and give the target's two groups: two extra member pointers derived from `dst` (`CardStatsRecords *dr = &dst->stats.records; CardPlayerInventory *di = &dst->inventory;`) together with signed char head bytes in the source type and a hand-written 30-line head copy (93.03: the split is right but see next point). Second open point: the target keeps `addi r31, r28, 0x90` (dst) across blocks, ours always folds it into the base. That fold is AddPropagation.c (`propagateaddinstructions`): an `ADDI reg, reg, imm` is folded into ALL its uses or not at all; it is kept when one use is not a load/store/ADDI-imm/MR, or when the candidate is not available at a use in another block (one of its two registers is written again after it in its block, or in a block on the way). At -O4 the pass runs up to 4 times, so 'derived from another folded ADDI' does not protect it. Assigning `dst` twice with the same value, a pointer derived from a slot pointer, and `dst` defined after the head did not keep it. Next idea: find what writes the dst or base pseudo-register a second time in the target (a real local that is reassigned, e.g. a walking pointer), since that also changes the raw counts. **2026-12-01 round 2 (thread B, claim #6666, draft unchanged at 92.83):** the words-4/8 difference is explained. IRO keeps one address temporary per member of g_playerData for the whole function (made at the first copy, reused by both snapshots), except for offset 0, which is a bare object reference. The target reads words 0, 4 and 8 of the snapshots through one fresh base (`lwzu`), so those three words are ONE block-copied member: a nested struct or array `w3` at offset 0 (`struct { unsigned int a, b, c; } w3;`). With it both snapshot sites and the r3/r4 order of the first copy come out like the target (traced: the block copy materialises dst then src, and the forward peephole makes the `lwzu` before the second value numbering can replace the base). What breaks is the first copy's grouping: a block copy costs 10 raw pcodes where three scalar members cost 20, so the head is 10 + 27*7 = 199, and two cuts at >100 need at least 202; the record words then join the head group (87.98). Needed: 7..13 more raw pcodes in the first block of the first copy (w3 + 12 members must pass 100) that leave no code, or 3 more among the last 14 head members. No effect on the counts: char[12] / nested / ctor forms of w3 (all 10), an empty base class with or without operator=, an empty member with operator= in the padding byte 0x1B, bit-field/volatile/1-element-array word members, pointer/reference/operator= call forms of the copy statement. An empty struct member at 0x1B does add 7 and gives the right groups (97.48) but is copied as a real byte. A user-written operator= turns w3 back into three scalar copies (IRO propagates the addresses); with the arrays wrapped in structs it is far off (84). A second class type only for the snapshots loses the shared address temporaries (61). Tools: /tmp scripts were `cr_stm.py` (raw pcode count per statement via the `newstatement` fprintf) and `mwtrace_pcode("init")`, both described in regalloc_patterns 126. **MATCHED 2026-12-02 (878f4fd2a, asm -> C++ 100 %)**: the first 12 bytes and the 12 bytes at 0x18C are structs moved as blocks; the first copy is written in pieces with a two-use pointer for the block cut (regalloc_patterns 128). |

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
| `CarObject_MainUpdate` | game/auto_ONKARTHIT_block | asm (690 insns); NON_MATCHING C++ in the file, 87.60 %, 324 diff lines (2026-12-01, second asm->C thread; 86.19 before, 80.61 before that). Rewritten as C++ (quaternion class with ctor and empty dtor, inlines `CmuVecCross`, `CmuQuatAxisAngle`, `CmuMtxFromQuat`, `CmuMtxMul`, `CmuSlotTick`); docs/regalloc_patterns.md section 118 has the rules. Matching now: prologue apart from the fifth saved float register, self/arg/bus/slot registers, the cross product, normalize, quaternion init, the cosine in f29, x/y/z in f30/f31/f28, the item-timer block, the singleton null checks, the variadic DebugPrintf. Left: (1) `w` must be f27 (target `frsp f27, f29`), i.e. the LOWEST float vreg of the block; ours is a backend temporary (f7). Making `w` a twice-assigned local (`float w = q->w; w = (float)(double)w;`) does make it the lowest vreg, but then `y` drops to f13, because (2) the seven sums are scheduled in a different order: target `xy+wz, xy-wz, xz+wy, xz-wy, xx+zz, xx+yy, yy+zz`, ours `yy+zz, xy-wz, xz+wy, xy+wz, xx+zz, xz-wy, xx+yy` (statement order). The multiplies and the nine stores are in statement order m0, m4, m8, m1, m5, m9, m2, m6, m10 in both, so the target's sums are numbered separately from their multiplies. (3) The matmul loop: target reads the row through r26 (`lfs f7, 0(r26)`) and keeps four row values in f7/f5/f3/f1 across the three outputs, ours reloads through r7; target's copy back to `a` loads eight values then interleaves. (4) Literal symbols: the unit must own the .sdata2 floats when it lands. (5) Six this-adjusting thunks stay asm until the classes have real multiple inheritance. | No effect or worse on (1)/(2): quaternion parts as float parameters of a second inline in any order, accessor inlines for x/y/z/w, named locals in any declaration order (cos falls to f0), merging setter and matrix builder into one inline, a `double c`, statement orders m1,m4,m8,m2,m5,m10,m0,m9,m6 and m0,m1,m2,m4,...  2026-12-01 second pass, quaternion-to-matrix part (docs/regalloc_patterns.md section 124): items (1) and (2) are solved in the draft: `frsp f27, f29` is the store-to-load forward of plain `q->w` and survives only when the read is in another block than `q->w = cos` (zero loop first); the sum order needs a block boundary between the seven sums and the nine results (second loop). After that the cosine, x, y, z, w (f29/f30/f31/f28/f27), five of the seven sums and all nine results have the target's registers. Still off in this part: the seven products (target xx f13, yy f12, zz f8, xy f4, wz f0, xz f7, wy f2; ours f12, f8, f7, f3, f1, f2, f0), the sums xz-wy and xx+yy (target f2/f0, ours f13/f12) and the late products yz/wx (target f13/f12, ours f2/f0): in the target yz and wx are coloured AFTER the sums. Declaring `float yz, wx;` before the sums and assigning them after the loop does that but drops `y` to f13 (86.84). Items (3) to (5) untouched. | in tree |
| `KartItem_ApplyImpact*` (`KartItem_Tick`, `KartItem_PerFrameStep` and `KartItem_OnKartHit` landed as C 12-01, docs/regalloc_patterns.md sections 113, 115 and 116: class objects with the empty destructor, C++ virtual calls, and `tools/mwtrace_passes.py` for the order of the saved registers) | game/auto_ONKARTHIT_block | GC/2.6 TU; drafts 24-130 lines off; some need header edits first (naari3 claim #2171) | `docs/archive/drafts/*.handoff.md` in this repo |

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
| `TornadoEffect_ComposeRenderMatrix` | game/TornadoEffect | asm (0xA84), the last asm function in the TU. The v7 C draft is 251/673 lines off in mcmp. It uses the EnemyRun matmul form (row/column pointers, `output[n+j]`, then a copy loop), `#pragma use_lmw_stmw on`, and float literals. With those, the matmul loops, stmw and the literal pool all match. Still wrong: right after the first matmul the target keeps `&a` in r30 (`addi r30,r1,0x114`), so every other nonvolatile register is shifted by one; the EC/F0/F4 scale loads are interleaved with the identity zero stores; inside the loop the target uses `addi r8,r4,4` as the column base for j>=1; and the tail position add uses lfs plus stack stores (x@0x10, y@0xc, z@0x8) where we copy the struct with lwz/stw. | Tail vec as separate members, z/y/x member order, an inline AddTrans taking a pointer or a value (418-427, worse); k-loop forms; 2D vs flat indexing; `t[n++]`. R6, 2026-11-08. | `docs/wip/TornadoEffect_ComposeRenderMatrix_v7.inc` 2026-12-01 (asm->C thread): the in-tree NON_MATCHING C now has `#pragma use_lmw_stmw on` (92.70 -> 93.75). First block studied with tools/mwtrace.py: the target emits `lfs zero; stfs 0; lfs one; stfs 4; lfs 1.2; stfs 8; lfs 0xEC(e); stfs 0xC; lfs 0xF0(e); ...`, so the three scale loads behave as nodes with NO memory edge to the 20 identity stores (they are picked as fillers in source order after the 1.2 constant). In every C form tried the loads and stores are both worst-case aliases (Alias.c may_alias), so the loads either all come first (written before the identity, height 63) or after all stores (written after it, 92.75). Not found: a source form in which either the `out` stores or the `e` loads carry an object alias. A `TE_MtxScale` inline made no difference. `__restrict` (regalloc_patterns §30) on the `e` parameter, on `out`, or on a local `const float *` view of `e` changes nothing in this GC/1.3.2 unit. 2026-12-01 (second asm->C thread): the question "which source form makes the three `e` loads independent of the `out` stores" was put to GC/1.3.2 itself with a small test (16 zero stores from a loop, 4 one stores, then `out->f[0] *= 1.2f * e->sx`; look for `stfs, lfs, stfs, lfs` at the top). Only ONE form interleaves like the target: the scale read from a non-escaping STACK local (`E e = *ee;`). No effect, all loads stay behind the 20 stores: `__restrict` on either pointer (`restrict` under `#pragma c99 on` is a syntax error here), `T *const`, `const T *`, `const T *const`, a by-value struct parameter, a C++ reference, `this` of a member function (const or not), `register`, array parameter syntax for `e` or for `out` (`float out[16]`, `float out[4][4]`, `float *out`), nested member / local pointer / float-pointer views of `e`, inline getters, a getter returning the Vec3 by value or by reference, const members, a scale inline taking floats or a Vec3 by value, `#pragma opt_pointer_analysis off`, and different scalar types on the two sides (int/short/double loads against float stores and the reverse). The decompiled compiler's rule (CodeGen.c `is_unique_pointer`: restrict or const pointer parameters get their own alias set) belongs to 2.x; the 1.3.2 binary has no `@worst_case@` alias object at all, so do not reason from Alias.c for this unit. An early load is also never passed by a later store (`float sx = e->x;` before the loop stays in front), so writing the loads first cannot give the target either. Open: what, other than a stack local, 1.3.2 treats as not aliasing a pointer store. 2026-12-02 (third pass): read Alias.c/Scheduler.c of the decompiled compiler. A load through a register only gets an object alias when every definition of its base register is an address load of an object (`addi r, r1/r13/rHi, obj`, or a copy of one); a pointer PARAMETER never does, so in that model `lfs 0xEC(e)` is always a worst-case load and waits for the 20 stores through `out`. The target order is exactly "free nodes by height" (zero 63, one 31, 1.2 24, the three loads 23/16/9), so the loads had no memory edge at all. More forms without effect on GC/1.3.2: `e` as a by-value struct parameter, `e` or `out` typed `int` with casts, the matrix returned by value. Still open: what gives a load through r3 an object alias (or what removes the edges). |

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

## Data-ownership wind-down 2026-11-08 12:30 (pool audit thread)

Tooling: `tools/own_data.py apply` now reads the TU's own declared types (mwcc -E)
and `tools/data2c.py --types` emits typed definitions (scalars, exact floats,
pointer arrays, multi-dim). `python3 tools/own_data.py list --claims FILE` gives
the remaining candidates (~175 KB in Matching TUs). What blocked the rest:

| Unit(s) | Range | Blocker / next step |
|---|---|---|
| ItemLocalizedAsset.c + ItemAliasLocalizedVariant.c + ItemLocalizedName.c | .rodata 0x803DD9A0..0x803E56B0 | interleaved ranges -> link-order cycle; merge into one TU |
| TitleNameHud_nm1.cpp, zlib/crc32.c, misc3d fn_8016xxxx family, test-menu *_Page.cpp | various | link-order cycles vs neighbours (merge needed) |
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

own_data batches (same thread): batch 1+2 tried the 39 largest candidates that were onmokoworks-claimed on 11/08
(landed 1c704c9, 2dd34c8, 82b1ef1, fc2a159, 4686689, +14 KB). Left, with the reason:

| Unit(s) | Blocker |
|---|---|
| misc3d fn_80167DDC / fn_80167F24 / fn_801680A0 / fn_80168B90, EffectFA_Update, test-menu pages (NetDiag_*, Stats_Display_UI, GameTestTopMenu_Page, MonitorTest_Page, ...) | link-order cycle with a neighbour that already owns data (merge needed) |
| TornadoItem.c | `const` tables compile into .data (C TU with inline-asm fragments) |
| Profiler_DrawBar.c | .rodata ends at 0x802E9C4A: gap_ symbol out of section bounds |
| ItemEffectBus, RaceHud_80147470, CardTaskChecks, CardRW_TestTopMenu_Page, AI_GetItemList, RaceScene_Init, Scene_80164614, Scene_8014E0C4, NetDiag_PacketRatioPage | TU already has that section; the new run is adjacent or split: extend the range by hand, objects in address order |
| ItemHitRegistry, fn_801F9628, CollisionFile_Load, FlowDispatcher_ScopedTimer, clFlowItemSelect_Init, anon_8020F44C, fn_801807E0, CardCreditFlow, PushPrompt | typed / struct declarations in the TU (data2c emits words): hand-type the objects |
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

- `fn_80148A44` (HudResSet ctor): landed 2026-12-01 at 100% (14e773c), see docs/regalloc_patterns.md section 120.

### DbgMenu TU real extent (structure lead, 11-09)
`game/DbgMenu.cpp` is Matching since the extab fix (all `new` sites written as `new T(...)`, `ResCtrl` with an out-of-line ctor and an empty inline dtor, declared extab order). It still does not own its vtables: the target data 0x8041C990..0x8041CBA8 is one run of RTTI vtables (`{RTTI ptr, 0, Update, Render, Dtor}` plus 0xC base lists pointing at 0x806CF344 = MenuSceneBase RTTI), from the DbgMenu class (SpriteViewerScene_vtable_8041C99C, virtuals DbgMenu_HandleInput / DbgMenu_TickSubScene / DbgMenu_Dtor) to the scene 01 class (SpriteTestScene_vtable_8041CB94). So the original TU runs from DbgMenu_Dtor (0x800CE4C4, now `game/DbgMenu_Dtor.c`) to fn_800D2BE4 and was built with `-RTTI on`; every hand-written `XXX_Dtor(self, flag)` / `self->vt = lbl_...` in the file is a real virtual destructor. Converting the classes one by one (see `src/game/EnmyFaceEffect.cpp` for the RTTI/vtable renames) would let the TU own .data and .sdata 0x806CF33C.. and drop the two `active:` renames that keep DbgMenu_TickSubScene / DbgMenu_HandleInput alive.

### CoinChallenge TU (merged 11-09)
`game/CoinChallenge.cpp` = Draw, Update, dtor, ctor of `clCGameYI : clCGame : clJobRunner` (.text 0x802143E4..0x802151C8), GC/2.6 `-inline deferred -RTTI on -rostr`, Matching; it owns the course tables, vtable, RTTI and names. Left: the float pool 0x806DAE20..0x806DAE58 is this TU's too, but the target order is 0.8, 1.0, 0.1 while Update loads 0.8, 0.1, 1.0 (inline helper, named local, dead use and compare-polarity variants all keep 0.1 first), so .sdata2 past the "clCGame" name stays with the shared pool. `CoinChallenge_rodata_803C3DD8` (icon positions) is also read by ScoreDisplay_Init in anon_802151C8.cpp: the TU may continue past 0x802151C8.

