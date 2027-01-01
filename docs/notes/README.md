# docs/notes

Long-form notes. The first table is what is still current reference; the
rest are records of how functions were matched (2026-05..12), kept because
other pages, comments and rules cite them. Add a line here when you add a note.

## Current reference

| Note | What it is for |
| --- | --- |
| `autodata.md` | data-only units for initialised data (src/game/autodata, tools/autodata.py) |
| `autodata_users.md` | who reads the data left in src/game/autodata |
| `byte_order.md` | byte order of files read from disc, and the hand-written swaps |
| `cw-versions-by-tu.md` | which CW version builds which unit |
| `data_names.md` | provisional data symbol names (tools/data_names.py) |
| `data_names_checked.txt` | data names read against their users and kept (tools/data_names_list.py --checked) |
| `data_to_name.tsv` | objects src/game still spells by address, with their users |
| `dtk-ppceabi-overrides-symbols.md` | dtk's PPCEABI heuristic overwrites SDK names in symbols.txt |
| `effect_callback_renames.tsv` | rename list used with tools/rename_fn.py --file |
| `effect_member_renames.tsv` | free function to member list (tools/helpers/to_member.py) |
| `extern_c_functions.md` | which functions defined in C++ files keep C linkage, and why |
| `fakematch_marks.md` | the marked fakematches, looked at again on 2026-12-30 |
| `assumed_functions.md` | dropped functions we had to assume: what was tried, why each stays |
| `function_renames.md` | every function rename since 2026-12-23; mkgp2-pc reads it when it merges |
| `ghidra_names_checked.txt` | Ghidra-given function names read and kept (tools/ghidra_names.py) |
| `hsd-sdata2-shared-pool.md` | the HSD library puts .sdata2 in one shared pool |
| `item_fn_prefix_renames.tsv` | rename list: item functions are Item_<Name>_<Step> |
| `item_member_renames.tsv` | free function to member list (tools/helpers/to_member.py) |
| `item_step_renames.tsv` | rename list: item step functions |
| `item_tick_renames.tsv` | rename list: Item_Tick_<Name> |
| `lane3_close_read.md` | close read of src/game from 0x801D0000 up against the callers: files read and to read |
| `literal_values.md` | float literal values are not checked by the build; tools/literal_value_audit.py |
| `melee-local-build.md` | how to build the SSBM decomp locally, for comparison |
| `merged_tu_renames.md` | removing the _pN renames of merged units (tools/merged_tu/) |
| `mkgp2-hsd-uses-cw-1.3.2.md` | the HSD (sysdolphin) library is built with CW 1.3.2 |
| `mkgp2-init-mixed-cw.md` | the .init section mixes several CodeWarrior versions |
| `msl_cpp.md` | the game uses the real Metrowerks MSL C++ library; how the headers are fetched |
| `mwcc-inline-asm-sda21-la-form.md` | MWCC inline asm: sda21 address forms with relocations |
| `objdiff-absolute-symbol-prettification.md` | objdiff can show a literal as a nearby absolute symbol and score identical bytes below 100 % |
| `open_work_history.md` | older open-work notes moved out of docs/open_work.md on 2026-12-23 |
| `original_bugs.md` | bugs in the original game code (mkgp2-pc cites it) |
| `port_abi.md` | calls and bit-fields that only work on the original ABI (tools/port_abi/) |
| `port_readiness.md` | port-readiness numbers (tools/port_readiness.py) |
| `restoration.md` | what the Source restoration page counts (tools/restoration.py) |
| `rtti_classes.md` | the original classes read from RTTI, and how each was restored |
| `rtti_classes.tsv` | data for rtti_classes.md (tools/rtti_classes.py) |
| `sdk_names_outside_game.md` | names given outside src/game (sysdolphin, TRK, THP, util) |
| `shared_data.md` | data one unit owns and other units use by name |
| `shared_types_checked.md` | shared types checked member by member |
| `guessed_names.md` | names that are ours: what the running game confirmed, what cannot be confirmed and why |
| `singleton-getter.md` | the defensive singleton getter (SINGLETON_INSTANCE) |
| `struct_dedup.md` | one definition per type: how tools/struct_dedup.py decides |
| `unit_moves.md` | every unit rename or move since 2026-12-23; mkgp2-pc reads it when it merges |

## Compiler research and matching recipes (2026-05..08, CW 1.3.2 era)

Findings about the register allocator, scheduler and exception tables that
docs/regalloc_patterns.md and docs/mwcc_internals.md build on. Each title
says the idiom; `tools/compiler_probe/` holds the probes.

| Note | Subject |
| --- | --- |
| `SESSION-HANDOFF.md` | セッション引き継ぎ (2026-06-11) |
| `approachA-roadmap.md` | approach A 完遂ロードマップ (auto_ONKARTHIT_block.c) |
| `approachB-exceptions-off-regalloc-hardblock.md` | approach-B #pragma exceptions off vs CW 1.3.2 late-web register pick (2026-06-10, CarObject_HandleObstacleHit 0x8004AE28) |
| `cpp-ctor-retrofit-mangled-bridge.md` | C++ ctor retrofit + mangled-name bridge (2026-07-19, ServiceMenu_Init) |
| `cpp-scoped-timer-pattern.md` | C++ scoped object with cross-TU dtor: matching hurdle (2026-05-19) |
| `cw-rodata-string-pool-ownership.md` | CW section-relative string addressing: define the strings in the TU (2026-06-10) |
| `cw132-allocator-phase2f-research.md` | CW 1.3.2 register-allocator coloring-order model (Phase 2f, batch_research_allocator_phase2f, 2026-06-11) |
| `cw132-bool-oob-pattern.md` | CW 1.3.2 bool intermediate + `== 1` compare idiom |
| `cw132-carobject-init-park.md` | CarObject_Init 0x8004E618 promote attempt: 98.23% park (2026-06-11, batch_promote_carobject_init) |
| `cw132-class1-batch1-verification.md` | Class-1 recipe: first real-TU verification (2026-06-11, batch_promote_phase1_class1batch1) |
| `cw132-class1-batch2-verification.md` | Class-1 recipe: batch-2 verification (2026-06-11, batch_promote_phase1_class1batch2) |
| `cw132-class1-batch3-verification.md` | Class-1 recipe: batch-3 verification (2026-06-11, batch_promote_phase1_class1batch3) |
| `cw132-class1-batch4-verification.md` | Class-1 recipe: batch-4 verification (2026-06-11, batch_promote_phase1_class1batch4) |
| `cw132-class1-solved-probe-matrix.md` | HANDOFF: class-1 hard-block final probe (Phase 0, batch_research_class1_phase0) |
| `cw132-class2-expansion.md` | CW1.3.2 class-2 / loop-copy recipe expansion (batch_promote_class2_expansion, 2026-06-10/11) |
| `cw132-class2-validation.md` | CW 1.3.2 class-2 loop-copy recipe: in-TU validation (2026-06-11, batch_promote_class2_validation) |
| `cw132-const-float-hoist-vs-reload.md` | const-float hoist vs per-site reload conflict in one TU (2026-07-19, TripleBladeRing) |
| `cw132-dead-counter-ctr-loop-hardblock.md` | CW 1.3.2 dead-counter-in-ctr-loop hard-block (2026-06-10, batch_promote_8004f858_handleitemfx) |
| `cw132-duplicate-literal-equality-dead-block.md` | CW 1.3.2 duplicate-literal equality dead block idiom |
| `cw132-effect-waveglow.md` | Effect_KartWaveGlow_Update native match (2026-10-23): observed slot byte +0x1E uses lbz/cmpwi 1 without extsb. Declaring that field signed char reprod |
| `cw132-effectsrun-batch-idioms.md` | EffectsRun batch idioms (2026-06-10, batch_promote_80051648_effectsrun) |
| `cw132-extern-const-float-hoist.md` | extern const float for sdata2 literal pool refs (2026-07-19, LapBannerScene) |
| `cw132-fp-decl-order-regalloc.md` | CW 1.3.2 fp register allocation order tied to declaration order |
| `cw132-fp-scratch-web-order-levers.md` | CW 1.3.2 fp scratch web-order levers (Vec2 unit, 2026-07-19) |
| `cw132-fpnumbering-phase2a-research.md` | HANDOFF batch_research_fpnumbering_phase2a |
| `cw132-fpnumbering-phase2a-validation.md` | Phase-2a recipe in-TU validation (2026-06-11, batch_promote_phase2a_validation) |
| `cw132-frsp-store-forward-negative-probes.md` | CW 1.3.2 frsp store-forward interleave: negative probe ledger (2026-06-10, batch_promote_80050410_dispatchpair) |
| `cw132-frsp-storeforward-phase2b-research.md` | CW 1.3.2 frsp store-forward interleave (class 2): SOLVED by loop-written copy block (2026-06-11, batch_research_frsp_phase2b) |
| `cw132-global-array-cse-web-idioms.md` | CW 1.3.2: global-array base address CSE web ownership (2026-07-19, TransparentDraw) |
| `cw132-itemeffect-batch-idioms.md` | ItemEffect batch idioms (2026-06-10, batch_promote_8004f6b0_itemeffect1) |
| `cw132-mrsrinit-phase2c-research.md` | mr-SR-init (mr-vs-li const-fold): SOLVED via inline helper (2026-06-11, batch_research_mrsrinit_phase2c) |
| `cw132-onapplyrun-batch-idioms.md` | OnApply/TryStart batch idioms (2026-06-10, batch_promote_80051100_onapplyrun) |
| `cw132-phase2e-research.md` | Phase 2e research: dead-counter SOLVED (invisible-use), per-site coloring levers, mtx-loop still open (2026-06-11, batch_research_phase2e) |
| `cw132-prologue-load-hoist-unreproduced.md` | CW 1.3.2 scheduling/allocation idioms unreproduced in the smallrun batch (2026-06-10, batch_promote_8004efd8_smallrun) |
| `cw132-scopedtimer-phase2d-research.md` | ScopedTimer subi/lwz scheduler pair: SOLVED via one-expression dtor tail (2026-06-11, batch_research_scopedtimer_phase2d) |
| `cw132-sparse-switch-duplicate-exit-branch.md` | CW 1.3.2 sparse switch duplicate exit branch (unmatched idiom) |
| `cw132-sprite-copyloop-dead-counter.md` | CW 1.3.2 unsolved idiom: dead row counter in sprite template copy loop (2026-07-19) |
| `cw132-spritevoice-native.md` | Source: Codex worker c6_nt1_801a1714_20261105 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ran |
| `cw132-stllistfinal-batch-idioms.md` | StlList-final batch idioms (2026-06-11, batch_promote_80052508_stllistfinal) |
| `cw132-strpcbrun-batch-idioms.md` | strpcbrun batch idioms (2026-06-10, batch_promote_8004f174_strpcbrun) |
| `cw132-sweepbitset-batch-idioms.md` | SweepBitset batch idioms (2026-06-10, batch_promote_80051dec_sweepbitset) |
| `cw132-twolane-batch-idioms.md` | TwoLane batch idioms (2026-06-10, batch_promote_80050410_dispatchpair) |
| `exceptions-on-eh-scaffolding-unpromotable.md` | Precan class: -Cpp_exceptions on EH scaffolding (bl __unexpected islands) is un-promotable under approach B (2026-06-10, KartItem_Dtor 0x8004E2B0) |
| `onkarthit-fable-recheck-brief.md` | OnKartHit recheck brief (Fable セッション用、2026-06-11) |
| `powitem-batch-idioms.md` | PowItem batch idioms (2026-08-09, batch_text_800f5b7c_powitem) |
| `pragma-exceptions-on-enable-direction.md` | `#pragma exceptions on` as enable-direction (Approach B inverse) |
| `sdata-deleting-dtor-idiom.md` | sdata-loaded deleting-destructor: local-inside-outer-if idiom (2026-05-18) |
| `shellitem-retrofit-idioms.md` | ShellItem retrofit idioms (2026-08-10, batch_retrofit_shellitem) |
| `unnamed-functions-in-scope-20261025.md` | placeholder 名関数を pending に含める (2026-10-25) |

## Per-function matching records

166 notes written by onmokoworks's Codex workers (each starts with
"Source: Codex worker cNN_..." and names the function and the accepted
build), and 62 notes by naari3's threads (names end in `-native`,
a date, or a cycle id). Each records how one function or family was matched.
Their file names say the function or family:

`BombItem_Update-native-c`, `CardRW_TestTopMenu_Page-native`, `EffectItemChainIndicator_Tick`, `GameTestTopMenu_Page-native`, `ItemObject_Tick_Kind29_LightAttachment`, `KartItem_QueryEffectStateFromIse`, `QuadFrame_FromCornerPtrs`, `ai-new-tu-lane`, `amboot-inline-save-region`, `amjvs-near-miss-matching`, `amnet-unlock`, `anon-801f8250-native-drafts`, `asm-retrofit-c11-a2`, `asm-to-c-retrofit`, `asm-to-c-retrofits`, `asm2c-idioms`, `asm2c-lessons`, `asm2c-retrofit`, `auto_800A8F4C_block`, `banana-trio-spawner-native`, `boost-charge-ring-inline-copy`, `c10-u8-tamode-frameupdate`, `c13-u11-terrain-unlock`, `c13-unlocks`, `c16-o18-asm2c`, `c17-u88-terrain-debug-string`, `c24_scene_fn_801502AC_partial`, `c24_scene_fn_80154304_partial`, `c3-n9-nearmiss-20261105`, `card-backup-native`, `card-force-backup-unlock`, `card-print-flow-native-20261026`, `card-print-owner-native-20261026`, `card-register-session-tick`, `card-reward-pickers`, `card-save-parser-native`, `card-setup-flow-native`, `card-task-manager-native`, `card-unpack-v1-residual`, `card-verify-checksum-pool`, `cardcreate-page-table-addressing`, `carddata-check-ui-native`, `cardrw-cleaning-native`, `cardrw-dispense-native`, `cardrw-error-display-native`, `cardrw-hardware-init-native`, `cardrw-print-native`, `cardrw-readwrite-native`, `cardrw-reprint-native`, `cardsave-cleaning-native`, `cardtask-printjob-state-vector`, `celebpop17-table-addressing`, `chain-shell-pair-unlock`, `clFlowChara-native-retry`, `clItemBox-bobbing-native-c`, `clItemBox-popout-native`, `clMiyoshiCardCreate-native`, `clNormal3D_Exec-natural`, `clflowcourse-nm-20261104`, `clsound-native`, `clstr-native-20261023`, `clstream-updateall-string-pool`, `cobj-linepath-unlock`, `coin-event-native-20261023`, `collision-file-fixup-native`, `collision-file-load-near-match`, `collision-support-unlock`, `countdown-task-buckets-native-20261026`, `cxc-u9-small-native`, `displaycontext-flush-shared-pool`, `dlistutil-extractors`, `dn-static-initializers-native`, `effect-compound-ring-native`, `effect-dustburst4-native`, `effect-hitflash-native`, `effect-kart-aura-native`, `effect-native-20261023`, `effect-native-callbacks`, `effect-smokering3-native`, `effect-sparkplain-native`, `effectsteering-actions-residual`, `effectsteering-split-native`, `eggitem-native-20261025`, `flow-card-check-unlock`, `flow-panel-native-20261104`, `flowadvance-unused-state-guard`, `frame-update-native`, `frameselection-native-20261025`, `gabyou-active-reconstruction`, `gabyou-dispatch-native-match`, `gabyou-fall-recovery-match`, `gabyou-hand-transform-native-match`, `gabyou-held-homing`, `gabyou-return-to-hand`, `gabyou-tick-native-cpp`, `gabyou-triple-parent-native`, `gabyou-update-bounded-20261007`, `gabyou-update-native-draft`, `game-setting-native`, `gameboot-init`, `graphics-native-20261023`, `grounded-movement-unlock`, `hsd-tu-rescue`, `inputmgr-native-20261024`, `item-hit-burst-native`, `item-hit-propagation`, `item-select-child-native`, `item-select-refill-native-20261104`, `item-state-native`, `item-unlock-grid-native`, `item4-subflame-near-miss`, `itemalias-native-retrofit`, `itemeffectbus-retrofit-c15-20261106`, `itemhoming-native-unlock-c17`, `itemlaunch-native-retrofit-c15`, `items-alias-native-20261023`, `itemselectallowed-retrofit`, `jump-distance-update-retrofit`, `jvsinput-poll-native-draft`, `jvsinput-reset-native-pool`, `kart-choice-finish-native-20261105`, `kart-choice-native-20261104`, `kart-controller-update`, `kart-dust-ring-native`, `kartdriver-joint-matrix`, `kartfx-auxaccel-native`, `kartfx-boost-native`, `kartfx-burnout-native`, `kartfx-dispatch-native`, `kartfx-drift-spark-particle-native`, `kartfx-dust-native`, `kartfx-exhaust-native`, `kartfx-flash-native`, `kartfx-horn-native`, `kartfx-jump-native`, `kartfx-slot60-native`, `kartpair3armupdate-match`, `mapfx16a-native`, `mapobject17b-native-20261105`, `matrix-inline-reconstruction`, `mileageflow-init-unlock`, `misc3d-native-family`, `miyazakiconsole-native-20261105`, `mukadeitem-native-retrofit`, `namecheck-cardname-native`, `namecheck-scanbanned-native`, `native-retrofit`, `native-static-initializer-retention`, `newtu-c13-u35`, `newtu-c7-s7`, `newtu-c8-s55`, `nokonoko-course-index`, `normal3d-scale-native-draft`, `objview-part-native-20261104`, `onchi-speaker-native`, `onkarthit-c12-asm2c`, `onkarthit-c24-bitset`, `onkarthit-c24-partials`, `operation-clock-native-20261023`, `pcb-slot-reset`, `pcbcheck-process-c17-u33-20261107`, `pcbcheck-process-c19-u233-20261107`, `pcbcheck-recv-c15-u53-20261106`, `pcbcheck-recv-c20-u101-20261108`, `pcbcheck-recv-c21-p35-20261108`, `pcbcheck-recv-c21-u87-20261108`, `pcbcomm-compute-c16-u22-20261106`, `pcbcomm-lifecycle-c17-u34-20261107`, `pcbcomm-phase1-unlock`, `pcbcomm-phase5-c15-20261106`, `pcbcomm-sendpeers-c16-u60-20261106`, `pcbcomm-sendpeers-c19-u297-20261107`, `playerdata-construct`, `playerdata-progress`, `playerdata-unlock-grant`, `race-announcer-tick`, `race-context-native-20261023`, `race-flow-cold-reset`, `race-voice-announcers`, `race-voice-event-native`, `ranking-sprite-owner-native-20261104`, `ranklog-unlock`, `renderobj-itemstatemachine-native-draft`, `replay-rand-cursor-native-20261023`, `scene-draw-native-20261023`, `scene-role-lifecycle-20261026`, `scene-role-variants-native-20261026`, `scene162-native`, `scene163b-native-drafts`, `scene166-native`, `scenelist-optionmenu-c24`, `sci2card-item-get-receipt-pool`, `service-mode-schedule-gate`, `set-course-params-unlock`, `shadowbillboard-lerp`, `shadowbillboard-tick-native`, `sprite-anim-matching`, `sprite-pair-native-20261026`, `sprite-voice-native`, `staritem-native-retrofit-c15`, `steering-ring-native`, `strpcb-lifetime-unlock`, `suikaball-updatephysics-native`, `switch-test-near-miss`, `taruitem-dispatch-25-native`, `terrain-findtriangle-native`, `tex-palette-native-20261023`, `textrenderer-drawentry-unlock`, `tornado-native-c26-partials`, `tornado-native-c26`, `transition-effect-native-newtu`, `triforce-acsocket`, `triforce-amsys-ambackup-unlock`, `triforce-dvdlow-unlock`, `triforce-jvsio-unlock`, `triforce-random-unlock`, `triforce-tu-unlock`, `triplet-fader-native-20261026`, `tu-rescue-pool-boundaries`, `vfx-child-spin-matrix-native`, `vfx-slot-mgr-native-20261023`, `vfx-slot-tickanim-native`, `vfx-two-child-spin-sound-native`, `vfxeffect-child-vis-scale-native`, `voice-event-push-race`, `voice-item-event-addressing`, `voice-pool-addressing`, `zonelist-ctor-alias`

