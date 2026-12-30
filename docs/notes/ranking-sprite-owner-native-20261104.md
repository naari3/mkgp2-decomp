# Ranking sprite owner / sprite browser (anon_801D286C) — 2026-11-04

Source: Codex worker cx_a2_sprite286c_20261104 (gpt-6.1-sol/medium) + coordinator acceptance.

## Observed
- Native exact (text/extab/extabindex 100%, source-linked): Draw__13clFlashViewerFv (340B), Update__13clFlashViewerFv (888B), Update__14clSpriteViewerFv (1140B, parameter browser, first compile), PlayerData_FromLegacyCard (684B, unlock snapshot).
- Update__13clFlashViewerFv: putting the increment/decrement inside the range test reproduces the target compare-before-store sequence.
- PlayerData_FromLegacyCard: a chained assignment makes the loop counter and cleared fields share the target zero register.
- Honest NonMatching: clPlayerPlate_ctor placement-constructor draft 55.76% (emits 1728B vs 1696B target, one approach); EH group 2F0C/3118/3354/3364 (anon_801D2F0C.cpp) text 99.71% (3354/3364 100%, 2F0C 99.91%, 3118 99.37%) but EH order and the C++ cleanup-symbol bridge are unresolved. The group must stay one TU. Next attempt should start from per-TU mangled bridges (tools/extab_user_renames.json, see cpp-ctor-retrofit-mangled-bridge.md) and the EH order, not from register permutations.
- No ASM, manual EH or payload.

## c17_u20_20261107
Source: Codex worker c17_u20_20261107 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

c17_u20_20261107: clPlayerPlate_ctor placement-new wrapper introduces a non-target null guard. A genuine out-of-line ctor plus per-TU bridges improves measured 55.759434% to 88.27358%; typed table-pool view/cache, int FaceEffect_GetSlotFrameRes return/evaluation order, and matrix declaration layout reach 90.68868% (1708 B vs 1696 B). Target uses entry-retained lbl_8039BF88 base r21, self r30, allocation temporary r19; draft caches base after text initialization, self r28, temporary r20, frame 0x130 rather than 0x140. Branch-return helper for variant==1 still becomes branchless arithmetic. Reconstructed separate float/string/table definitions failed to restore pool shape (89.353775%) and were removed. Primary EH cleanup symbols now resolve but registers/PCs remain non-exact. Single-function TU cannot rescue via B. Honest NonMatching, coordinator full build exit0, original DOL SHA-1 OK, source_input false, +0 native.

## c17_u66_20261107
Source: Codex worker c17_u66_20261107 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

c17_u66: all four functions already defined; no native gain. Added per-TU ResCtrl ctor/dtor bridges, anonymous @58/59/95/96/139/140 EH symbol bridges and explicit extab order 3364,2F0C,3118 (index address order; weak ResCtrl last). Owned extab144/index36 raw prefixes and relocations exact, objdiff EH100/100. Text99.72206: 2F0C99.908394 has only z/y translation-load order at305C/3060; 3118 improves99.37063->99.405594 solely from ctor bridge and retains final label scale/z/x/y FP home cycle. Combined Show+SetScale helper invariant; SetScale-before-Show90.60839 and direct fieldwise setup90.23077 reverted. Scalar z capture invariant; Vec translation aggregate91.183205 reverted. Whole four-function reversed group cannot isolate exact3354/3364. Source bodies unchanged; retain NonMatching. Full fallback DOL SHA1 exact.

## c19_u124_20261107
Source: Codex worker c19_u124_20261107 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

c19_u124: complete native separate float[255], fixed-width character names, placement and animation tables restore entry-retained pool base r21, allocation r19 and target frame0x140. Measured90.68868->96.24764; owned rodataBF88..C55C. C-language inline name-offset getter fixes language branch polarity/default scheduling; C statement mode helper gives desired branch but receiver restore remains, return/ternary folds branchlessly. Explicit pool payload check isolates exactly12 zero bytes C468..C474 between final name and placements; no filler retained, source1480 vs target1492. All other pool bytes exact. Add27 own-key pool/EH/cookie aliases. Primary1704 vs1696; self/parameter homes, mode arithmetic, table offsets and translation y/z load order persist. EH93.181816/index95; singleton TU cannot B split. RemainsNM/source_inputfalse; coordinator full fallback DOL SHA1 exact; zero native gain.

## c19_u186_20261107
Source: Codex worker c19_u186_20261107 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 4 fn / 1396 B.

c19_u186 unlocks all four ranking-owner methods (1396B). Separate static inline float RankingPlacementY/Z(const RankingPlacement*) getters used only as PSMTXTrans arguments restore z-before-y load order; prior scalar temps/reversed whole-call wrapper were invariant. All four text functions100 after first structural probe. Fresh baseline also exposed stale existing @58/@59 bridges renaming float1.0/.45 to EH symbols; getter declarations shift constants away from those IDs. Add-only six own-key EH aliases @74/75/115/116/159/160 restore named owned EH/index100. Existing reversed EH order retained, no split/data ownership/header/build-logic changes. Matching source edge true, actual ELF function addresses/sizes and all1396 text bytes plus144 EH/36 index bytes equal original. Coordinator full source-linked DOL SHA1 ea30f3b1cd90b133ce9affa3ffe3bb26408e7e65 exact. +4 native functions/1396B.

## c20_u92_20261108
Source: Codex worker c20_u92_20261108 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

c20_u92: baseline96.24764 -> retained96.29245. Same-family static inline RankingPlacementY/Z accessors fix PSMTXTrans z-before-y loads; C-language RankingNameOffset with explicit if(isJapanese()==0)return12;return-6 fixes target li-6/bne/li12 sequence. Append only own @122/@123 EH and @121 conversion-cookie aliases; EH93.181816/index95/rodata99.56244 unchanged. Inline SetupTransform method fails to move global parameter homes96.20047. Constructor adapter gives conditional mode/1700B and97.044815 unrefreshed, but adds receiver restore and bypasses canonical driver with redundant type/cast, rejected. Residual final1704B vs1696, param homes, mode branchless, existing12 zero-byte pool gap. Single non-exact function cannotB. No flags/splits/header/filler/asm changes. Full fallback-linked DOL SHA1 exact; zero native gain.
