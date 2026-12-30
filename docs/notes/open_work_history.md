# Open work: older notes (moved out of docs/open_work.md on 2026-12-23)

These are the per-unit logs that docs/open_work.md carried from 2026-11-12 to
2026-12-22: what was tried, by whom, and why it did not land. Nothing here is a
to-do list any more; docs/open_work.md says what is left. Older docs that say
"see docs/open_work.md" for TaPassword, float pool groups, NamCamFlow,
clCSSceneNextRaceBTTimer, extab order and the like mean this file.

## The 12-01 overview of section C

(<https://naari3.github.io/mkgp2-decomp/restoration.html>; how each number is
counted: `docs/notes/restoration.md`). Every change here must leave
`main.dol` byte-identical, and must be checked on a unit that is `Matching`.
The 12-01 table that stood here is out of date: classes, inline asm, naming,
byte-offset accesses and unit names are essentially done.

| Measure | Now (12-22) | What is left / how |
| --- | --- | --- |
| Vtables the compiler emits from a class | 425 of 425 | Done |
| Game functions still inline asm | 0 | Done (SDK asm is original, `tools/original_asm.json`) |
| Type names with one definition | 1495 of 1503 (8 names) | one name per commit; `tools/struct_merge.py`, `docs/notes/struct_dedup.md`. Left (12-22): NameEntry = clFlowCard.cpp's class, viewed in anon_8021BC44Types.h (clCSSceneAccoladeTA; KeyBoard is shared since 12-22, types/KeyBoard.h). Tried a shared types/NameEntry.h (12-22, lane 1): clFlowCard stays byte-identical, but AccoladeTA inlines ~NameEntry into its own destructor, and (a) std::auto_ptr<Sprite> adds one extab action per inline site (this MSL defines ~auto_ptr out of the class; Own<Sprite> does not), (b) `delete` of a nodes element typed nsMenuUtil::clMenuNode makes MWCC emit the weak ~clMenuNode right after the AccoladeTA destructor instead of after ~CoinContinue (moving the inline definition does not help), so the original's element type there is not clMenuNode as seen at that point; clCounterInterface: header variants for inline vs out-of-line dtor (NamCamCounters.h cannot include types/clCounterInterface.h: under -sym on the weak dtor's .text follows the header file, tried 12-22) plus a different 10-slot class in clNameDisp; clFlowGpPlease: clFlow.cpp cannot take <list> (see its comment); clFlowCCInterface: a signature fakematch copy; exception/logic_error/length_error: MSL copies. Inside include/game/types (not counted above), 12-22 lane 1 unified 34 more names one commit each (KeyBoard, Sci2Card, SpriteHandle, SuikaBallObj, Matrix44, CourseData, PlayerCar, TaskBucket, JointTransform, HudPart, clEzTopInterface, ...). Same-name pairs left there on purpose: nsEffectSpeed::clAction / nsEffectSteering::clAction (different namespaces); clMnTaskManager (FlowSceneList view vs the clYTaskManager declaration, see the header comments); GXChannel / HSD_PObj / HSD_MObj / HSD_LObj (sysdolphin views); Vec3c (zeroing vs empty default ctor, and EnmyFaceEffect's Vec3-derived form); ListHead/ListIter/ListNode (local MSL list reconstructions); VObj (adding the virtuals changes clCSSceneAttract); PtrVec/PtrVecBase (vector layers over different element types in resultscene_shared.h and clObjCollChecker.h); MenuItem (miyazakiconsole, held by others). Renamed instead of merged, since they were different things: ParticleBurst's BurstParticle, clDNBress's BressParticle, NamCamFlow's NamCamSession |
| Members still called `unk_` / `field_` | 8 | the game ones left are only ever written (GabyouSprite.field100, LauncherItemWork.unk_01C, MovementInit field23/24c/250); the rest are SDK/MSL |
| Accesses by byte offset | 2 | one at a time |
| String data declared as a named object | 991 defined, 1401 extern uses, in 162 files (12-22 evening; was 1105 / 1423 / 185) | `python3 -I tools/string_objects.py` (by range; `--files`, `--list FILE`); of these, src/game/autodata holds 384 + 855, units at 0x801D0000+ 275 + 139 (PlayerData.cpp: its 87 referenced tags became literals 12-22; the 48 left are tables and debug strings nothing reads, kept by force_active), 0x80140000-0x801D0000 44 + 89 (lane 3). A real `static const char x[]` stays; strings the original wrote as literals go back with `tools/str2lit.py`, unit by unit, main.dol identical. A unit without `-rostr` puts its literals in .data, so add the flag first: 12 item/triforce units converted only with it. Left after the 12-22 pass at 0x801D0000+ and below 0x80140000: units whose strings another unit points at (autodata tables), pools whose order the literals do not keep (Sci2Card, BootDispatcher, clMnPopup...; CardCreate_Page's code strings are literals since 12-22, its menu tables still name theirs), and sysdolphin (-rostr changes other bytes there) |
| Function names declared by hand in more than one file | 1021 names of 227 owning units (12-22 night; was 1203 / 234) | `python3 -I tools/owner_header.py survey`; `write OWNER HEADER` makes the owner's header from the callers' most common form, `use HEADER FILE [--loose] [--any]` drops a caller's copies (--loose: pointer parameters may differ; --any: every copy, the build decides). One unit at a time, SHA per unit, put back on failure. Left: callers whose own form gives other code (int for short, an argument the callee ignores), and declarations that clash with another header of theirs (DrawEffectAccess.h's Vec forms). Lane 3 does the modules at 0x80140000-0x801D0000 (Draw2D, Sprite, RaceVoice, ClSound...) |
| `extern` data declared by hand | 3605 one-name lines (was 3981); 424 names of 82 owners still in 2+ files | `python3 -I tools/data_header.py survey`, same `write`/`use [--any]` as above; clGame.h holds the game state (g_gameMode, g_cupId, g_ccClass...). `tools/dup_decls.py` drops copies of what an included header already says (226 left, mostly other types) |
| Functions with a name | 7602 of 7611 (9) | done: the 9 left are compiler `@N@` adjustor thunks, real names |
| Source units still named by address | 1 of 553 | |
| Data symbols with a name | 8026 of 32650 | by owning unit; most of the rest are pool literals and strings that become literals. Below 0x80140000 (n3, 12-22) what is left is string literals, compiler-made local initialisers and RTTI base lists (`@N` in the original), `.sdata2` (lane 2), vtables whose users name them by address (clMenuInput, teSingleton<clCollPlayer>), and a few write-only globals whose use shows nothing (TornadoEffect 0x806D10A8, NamCam 0x806D1074, SceneDrawList 0x806CEF20). At 0x801D0000 and up (n3, 12-22) the tables named from their use include MapAnim (by joint), clEnemyParam (by rule-table slot) and the hand-written RTTI of CardSetupFlowDraw; left there: literal strings (ItemAliasSprite, FlowPanel), the sysdolphin statics, clEnemyRunInterface's pool views, and units others hold (clMnPopup, PlayerData, clCSSceneAccoladeTA) |
| Initialised data defined by the unit that uses it | 2173449 of 2214262 bytes (98.2 %) | `tools/own_data.py`, and `.sdata2` pools below |
| `.sdata2` pools still in autodata (`python3 -I tools/own_pool.py --list`) | 58 units | every one fails `own_pool.py` for a reason it prints; `docs/thread_tips.md` "own_pool.py leftovers on 12-22" sorts them (literal order, longer compiled pool, non-float label, volatile reads). Lane 2 holds the clFlow ones |
| Marked fakematches | 129 comments in 71 files | one function at a time: find the natural form (`docs/matching_rules.md` section 3) |
| Units reordered after compiling (text / data) | 8 (222 functions, 97 data) | `tools/text_order.json`, `tools/data_order.json` |
| Units with a declared extab order | 3 | `tools/extab_order.json`; generation-order notes below (C. "-sym on" and the deferred units). Parked by the coordinator on 12-22; clCGameDK and clCGameMR solved the same day (inline coin classes of CGameCoin.hpp, docs/thread_tips.md); clItemBoxManager solved with the real std::list (docs/thread_tips.md, "std::list in clItemBoxManager"); clFlowCard solved 12-23 (state classes in include/game/flowcard/, docs/thread_tips.md, "Where a function lands in a `-sym on` unit"); clCGameKP solved 12-23 (a function the linker dropped, ASSUMED, docs/thread_tips.md coin classes section); KartMovement tried 12-23, three near misses (docs/thread_tips.md, "KartMovement without the size knob") |
| Code-generation pragmas (opt_*, scheduling, ...) | 42 | `tools/prune_pragmas.py` keeps only the ones that change the object |
| Units still NonMatching | 0 | |
| Data-only units | 92 | autodata pieces; they go away as their users own their data |

Fakematch sweep of 2026-12-01 (n3; nothing below needs repeating until the
sources change): removing each marked `#pragma` (alone and together), each
unit of `tools/text_order.json` / `tools/data_order.json`, each uncalled
pool-owner function, and the plain "natural:" form of about 40 small markers
was tried one by one. Everything is still needed except two, now landed
(9c3e50d): the volatile reads in `clGame.c`, and `acPollResponse`, where the
real cause was the member (`AcSock::ready` is `volatile`). So what is left is
one function at a time; look for a cause in a type or declaration (volatile
or const member, parameter type) before trying statement shapes.


## Fakematch marks waiting for a decision by naari3 (fakematch thread, 2026-12-22)

These marks are not "a natural form is still wanted": the evidence says the
marked form, or a reconstruction of dropped code, is what the original had.
Nothing was unmarked; each needs a yes or no.

| Mark | Evidence | Question |
|---|---|---|
| `bitpack_init` (src/util/bitpack.c), byte offset kept in its own variable | Six natural loop forms differ only by register numbers: the compiler's own induction variable takes r4, the target has the offset in r8 beside `bits` and `i`. A register above the parameters is a user variable, so the original had that variable. | Unmark (the form is the original)? |
| LavaSplash.cpp, classes clLavaFalls and clLavaLake (were `clLavaSplash::UnusedResources` until 12-24) | The pool ends with "KP_yougan_yuka.dat", "KP_yougan_taki.dat", "clLavaLake", "clLavaFalls": two more clMapEffectParts classes stood in this file, were never constructed and were dropped whole by the linker. Since 12-24 the source has the two classes (constructor loads the file); names and files are the target's, members are guesses. | Keep the mark on guessed members? |
| `clMnYesNoWindow::PrintPoolStrings` | Gone 12-24: the coin formats are DrawCredits' literals, the manager messages are Load's and Free's, and the three counter names come from weak tables (CLCOUNTERS_INLINE_DTORS). | Closed. |
| `clMiyazaki::PrintPool` | Gone 12-24: every label has a user; the stand-in only fixed the place of two menu titles and of two type names (docs/thread_tips.md, "A stand-in that prints the whole pool"). | Closed. |
| clCSSceneAccoladeTA.cpp, two uncalled functions | "NameCheck %s\n" and the "name_entry.hpp" assert text: inline functions of name_entry.hpp that the linker dropped. | Same question. |


12-23: naari3 answered only for bitpack_init (unmark). The other rows are still open; we recommend keeping those marks.

## Logs, 2026-12-01 .. 2026-12-22

Lane 1 fakematch pass (n3, 2026-12-03), one object build each, none landed:
- Pool-placing uncalled members replaced by the ASSUMED dynamic_cast type
  check (matching_rules 0): a downcast places the *target* class name first,
  then the source. clCSScenePlayDemo needs the base name first
  (clSceneInterface, then clCSScenePlayDemo), so `dynamic_cast<clCSScenePlayDemo
  *>(clSceneInterface *)` puts them in the wrong order. clFlowGpPlease with
  `dynamic_cast<clFlowGpPlease *>(clFlowProcess *)` plus `dynamic_cast<
  clFilterNode *>(clMenuNode *)` places clFilterNode first and changes .text
  (the cast instantiates clFilterNode's inlines early). clCamera has no base or
  derived class here, so only `dynamic_cast<void *>` would place its name,
  which is not the game's pattern. The other placers (CardBrowse, PodiumPose,
  RaceHudResultTA, clMnYesNoWindow) need base names or plain literals, so
  the same order problem applies.
- bitpack_init: the plain `self->schema[i]` loop is identical except for
  registers; the compiler's strength-reduced offset gets r4 (allocated after
  the arguments die) where the target has the user variable in r8. Five
  declaration and loop shapes tried; `int i; int bits;` is closest.
- clMiyoshi::Update tail: an int ret variable, a switch, and inline helpers
  returning bool or int (`if`/ternary) all hoist `li r3,-2`. Only a
  condition spelled `state->status == 3 ? 1 : 0` matches without the goto,
  which is no more natural, so the goto stays.
- FlowPanel_Open / FlowPanel_SetPos: passing FKPosition by const reference
  instead of the volatile Y read swaps float registers in both.
- NamCam_TickCountdown: `UiSE_TimeVoice(--self->timer)` is 3 lines off (no
  reload after the store; the target stores and reloads); `self->timer--;`
  or `-= 1` then the plain call change the register allocation of the whole
  loop. The reload is the point of the mark.
- clCSSceneCourceAdj::Update entry: `&g_adjCourseModels[g_adjCourse]`,
  pointer plus index, a named index, a `models` local (as Update uses earlier)
  and `g_adjCourse[g_adjCourseModels]` all put the base in r4 and the scaled
  index in r0; the target has them the other way round.
- TaPassword_Build ShufflePacked: the same base/index register swap as
  CourceAdj. `swap = g_taPasswordSwaps[schedule]`, `&g_taPasswordSwaps[
  schedule]` through a row pointer, and a plain `[schedule][j][0]` loop are
  all 14 lines off. The natural form under GC/1.3, 1.3.2r, 2.0, 2.5 and 2.6
  is no better (1.3.2r/1.3 are far off), so it is not the compiler version.
  Both marks are a local table (same-unit data base `addi rX,r31,N`) indexed
  by a value scaled with mulli; whatever makes MWCC put the scaled index first
  in the add would fix both.
  A row pointer variable, a `(const char *)` byte offset and an explicit
  table-pointer local give the same swap in TaPassword; only the uintptr_t
  integer sum matches.
- CardData_InitDefaults tail: with the test removed (or a plain `return;`)
  the only difference is the epilogue's `lwz r0,20(r1)` scheduled after the
  r31/r30 restores (4 lines). The target needs the epilogue in its own block.
  Note the gpResult loop clears 0x30 bytes of a `[6][4]` array, so the
  field's real type (and the loop the original wrote) is probably different.
  Returning `data` or a field address (as PlayerData_Reset's mark does) is
  118 lines off; `i = 0;` or an empty loop at the end change nothing.
- REMOVED (c41201901): EName3D and clCpop freed TextManager pointers with
  `operator delete`; plain `delete` matches with the empty inline
  `~TextManager`. clCpop sees FlowScene.h's out-of-line declaration, so it
  defines the inline body itself, as KartAlertPanel does.
- AmCoin_ApplyConfigBytes: `&CoinTable[tmp.coinSetting]`, `CoinTable +`,
  an `(int)` index and a two-step `t += ` are all 26-36 lines off.
- MsgPopup_GetCurrent: plain read, ternary, if/else with the read first,
  and a `MsgPopupState *` local all merge the `li r3,-1` exit (8 lines).
- WarpAutoRun_Init without `scheduling 601`: plain stores, a `zero` local
  (const or not) and chained vel stores all put both `li r0` first (9-15
  lines).
- ItemTrio_Init (clCSSceneAccolade): `h->parts[i]`, a `clCSModel *m`
  local (assigned in the declaration or after) are 66 lines off; a
  `clCSModel **p = h->parts` cursor is closest (32 lines: it starts at
  h+4 and uses offset 0, the target keeps `h` and offset 4).
- clEzNamCam2 ctor label position: copying the two table floats as a
  `{x, y}` struct before the call is 172 lines off.
- DList_GetPObjWorldQuads ShiftWindow: plain `head[1].x` is 1 line off (the
  load CSEs into `0(older)` where the target reads `20(r1)`); `older->x`,
  struct copies, and dropping older/newer for direct `pos[0] = pos[1]`
  field or struct copies are far off (they renumber every register).
- clGetCoinLine::Layout third flash branch: the stated natural form, a
  separate assignment, `f * K`, a negated form and v declared first are all
  24-25 lines off (float registers).
- PCBComm_Process sync phases: the natural loop from slot zero is two
  instructions off (`li r8,0` and the first `lbz` scheduled after the header
  loads, target before); `*(phases + i)` the same; the global indexed
  directly, a byte cursor, a do-while and a peeled first store are 10-160
  lines off.
- REMOVED (c041f1154): clMrrDisp2_UpdateFaces `x + 46`. The natural cause
  was statement order: computing `scale` first and then `float x = 261.0f *
  ratio; x += 46.0f;` keeps the fmuls and fadds apart (with x computed before
  the scale call, fp_contract fuses them). Worth trying on other float marks:
  move independent computations around before reaching for named temps.
- clGetCoinLine::Layout: computing `s` before or after `v`, and `a` after `s`,
  are 24-65 lines off.
- Hinoko::Spawn SetEmberPosition: a plain (non-volatile) reference or a
  `Vec3f *` to ember->vel is 44 lines off.
- RIRival ctor (RivalRun_RivalInit) tail: eight orders of the hold copy,
  cooldown copy and speed test (speed read first, before the `if (info)`,
  between the hold load and store, `fast = speed > 0`, ternary) are 10-18
  lines off; the target reads speed before the hold store and the zero
  constant after it.
- PoseChar ctor (PodiumPose) member init: four plain orders (the
  `++s_propRef` before or after kind/mode or after the copies, field-wise or
  struct copies of pos/rot, zeros last) are 31-42 lines off.
- Terrain_GetGroundHeightWithPenetration head: four plain orders of the
  height store, x/z reads and grid read (no volatile, no helpers) are
  133-326 lines off.
- REMOVED (40ba943e1): SpecialFace_RaycastSegment plane dot. The volatile
  references were stale: plain const references to self->normal and
  ray->delta, read x, y, z, match (reading through self/ray directly does
  not: 69 lines). The two other clPlaneHitManager marks (Raycast endpoint
  copy, firstX double) still need theirs: dropping the volatiles is 88
  lines off, a float firstX 63.
- KartMovement_CollisionUpdate hit normal: plain reads in the same order
  (16 lines), struct copy or x, y, z stores (14). KartMovement_PhysicsStep
  ProjectOntoGround: dropping the volatile on supportNormal.z swaps FPRs.
  A sweep that drops one `volatile` at a time near every mark (object
  rebuilt each time) found only three where the cast without volatile still
  matches: KartItem_OnKartHit `*(OnHitBusView **)&drv2->itemBus`, PhysicsStep
  `*(const float *)&supportNormal.z`, CollisionUpdate `*static_cast<const
  float *>(&hitNormal.z)`. So in those the reload comes from reading through
  a pointer of another type, not from volatility, but a plain member read
  still differs. KartItem_OnKartHit with OnHit_Test(bus, mask) for all four
  tests, or for the owner's two, is 45-108 lines off.
  A second sweep dropped each non-push/pop `#pragma` line within 25 lines
  of every mark, one at a time (code compared, object rebuilt): every one
  still changes the code (clMnPopup, ONKARTHIT, RaceHudResultTA,
  CardCreate_Page, PCBCheckProcess, Sprite, clFlowRound, WarpZone,
  VolumeCalibration, CardSaveData_Parser, clGame, carobject, ApplyYaw,
  clFlowCourse, PlayerData_ReadCardVersion, clFlowCard, amsrv, acsocket).
- Card_VerifyChecksum: the natural single loop without the unroll pragmas
  under GC/1.3.2, 2.0, 2.5, 2.6, 2.7 (105 lines off), 1.3.2r and 3.0a3 (worse);
  not a compiler-version effect.
- SoundMgr_Play: StopExistingVoice with its own `SoundEvent *` cursor
  (the stated natural form) is 200 lines off.
- TireSprite_Draw vertices: `s->vx[i]` indexing with the two texcoords as
  named locals, as inline sums, through `uv[i * 2]`, or with the mark's own
  uOffset/vOffset order are 40-69 lines off.
- AI_CalcLapSpeedBonus common table: the plain array, `&table[0]`,
  `table + 0`, and a `[1][5]` declaration passed as `table[0]` all keep the
  member offset as the load displacement (6 lines off).
- AI_CalcTargetSpeed_PairTracking first branch: `Read_U32[kart]` and
  `EnemyParam_GetKartSpeedScales()[kart]` (the else branch's own form) is
  only a register off: the shared `kart * 4` gets r24, the target r26.
  Dropping the unused scaleOffset, moving the branch locals into the block,
  or initializing them there does not move it.
- FlowScene's clMnTaskManager view -> real clYTaskManager<clMnTaskInterface>
  (lane 1, 12-04, not landed). Tried on clMnLabel: MslObject, the real class
  in types/clMnTaskManager.h behind a per-unit macro, `VHolder<MnTaskList>`
  typedef in the shared headers, rename keys (list_deleter ctor/erase ->
  DoublyLinkedList_Init/EraseRange, Find/Add/KillAll -> MnTaskManager_*,
  ~VHolder<clMnTaskManager> -> dtor_801F4B10, ~clYTaskManager ->
  clYTaskManager_Dtor). Every function then compiles byte-identical, but the
  unit also emits the template instance's weak table, its RTTI record and
  the "clYTaskManager<clMnTaskInterface>" name (+0x20 .rodata/.data, +8
  .sdata). In the target only NamCamFlow, clMnPopup, clMnYesNoWindow and
  anon_80204474 carry that name; the ~15 other units that construct a
  clMnTaskManager inline do not. Not fixed by: dtor declared out of line
  (vtable still emitted, dtor undefined), an explicit specialization
  declaration of the dtor, the implicit ctor instead of `{}`. So the
  original either did not see the template's table in those units or
  emitted it where mwld also dropped the record and name; until that is
  understood, the FlowSceneList view (base table external) is the only form
  that matches there. FlowSceneList is also the HUD's clCTaskManager view
  (HudManager.h, RaceHudSceneCtorPrivate.h).
- clCSSceneAccoladeTA (lane 1, 12-04): now an MslObject; FadeObj is
  nsMenuUtil::clMenuNode and CoinContinue holds a real
  `std::vector<clMenuNode *>` (rename keys map the weak copies to PtrVec_*,
  dtor_80145F9C etc.; MenuNodeVector.h skips its std stand-ins when
  `<stdexcept>` is in). The vector and exception texts of the pool are
  natural now. AccoladeTA_PoolTail still prints the three row-class names
  and builds a `vector(5)` for "vector length error": the original got them
  from inline nsMenuUtil row classes (clSpriteNode, clStringNode = FadeText,
  whose constructors differ from clStringNode's) and from name_entry.hpp's
  inline NameEntry constructor (KeyboardGroups(5)); AccoladeTA_NameEntryLiterals
  is the same header. Both need a name_entry.hpp shared with clFlowCard
  (deferred unit) and inline row classes. clNameDisp's and clEzMenu's FlowFader spellings need the counter
  classes merged (clCounters.h has an invented `_key2` slot on clIntCounter,
  whose target table is 0xC, dtor only).

Float pool merges, lane 1 (n3, 2026-12-03; groups from `python3 -I
tools/float_pool_bounds.py --groups`). Landed: 0x8002BE18 as
game/FlowDispatcher.cpp, 0x800304E0 as game/clCamera.c. Skipped 0x8002D7DC
(Frame / BootDispatcher, lane 2 claims). Not landed: 0x80030D48, the 22
clNormal3D pieces. The joined source compiles and every function but one
matches; the attempt is /mnt/project-files/decomp/attempts/
(clNormal3D_merge_attempt.c, the configure/splits/renames diff, the saved
rename sections). What it showed:
- Object_CopyFieldsRotPosScale is an `inline` function: its weak out-of-line
  copy (for the call in the inlined recursion level of
  ObjectTree_BlendOrCopy) is emitted after the function that needs it once
  the next top-level declaration comes, so with all declarations of
  BlendOrCopy and BlendOrCopy_Timed placed first it lands after
  BlendOrCopy_Timed (0x8003267C). The weak ~ScopedTimer copy before it is
  dropped by the linker.
- (12-04: Object.c and clNormal3D.c are joined; newer measurements for
  Object_DriveAnimAndSkin in docs/thread_tips.md, "clNormal3D group".)
- (12-04 later: the whole run 0x80030D24..0x80034A3C is game/clNormal3D.cpp
  with its own pool; docs/thread_tips.md, "clNormal3D is one file". The
  Object_DriveAnimAndSkin helper calls CountJObjs through a local function
  pointer, a marked fakematch: a natural form is still wanted.)
- Object_DriveAnimAndSkin: once clNormal3D_CountJObjs (auto-inlined into
  itself 8 levels deep) is defined in the unit, no inline helper that calls
  it is inlined (PrepareRotations comes out as a local function, even with
  `auto_inline off`, a smaller helper, or the helper defined before
  CountJObjs). Calling CountJObjs from the function body and keeping the
  save and the clear/restore passes in helpers is 1 register short: the
  clear loop's offset is r28, the target has r27 (the restore loop's
  rotation register).
- 0x802253EC clCSSceneNextRaceBT + _nm1 + _tail: joined, every function
  matches, but the extab entry of clCSSceneNextRaceBT::Update ends in the
  pad bytes C7 02 while the other entries pad with 00 00. extab_padding
  (dtk extab clean) sets one pad for the whole unit, so the join cannot be
  built byte-identical; left as three units.
- Weak copies (~ScopedTimer, ~ResCtrl, ~clSceneInterface) that a join emits
  in the middle of .text are dropped at link; an out-of-line weak copy that
  is its own unit right after the group (dtor_801DC460 after PathFollower)
  belongs to the joined unit.
- 0x801FEBD8 clMnBackTask + clMnLabel are two units after all: each has
  its own .sdata copies of the clYTaskInterface / clMnTaskInterface RTTI
  records (0x806D01E0/E8 and 0x806D0238/40), which one unit would emit once.
  The shared float pool is the only link. Same check before joining any
  other C++ group: one class's RTTI record twice means two units.
  The shared pool came from FlowFaderF_ctor (0x80202148): it is the last
  function of clMnBackTask, not the first of clMnLabel. It is defined at the
  top of clMnBackTask_holders.inc, so -sym on puts it in the holders'
  section and -inline deferred emits it after them.
- -inline deferred units (clMnYesNoWindow) emit functions in reverse order of
  definition: a joined piece that follows in the binary goes before the
  unit's own functions, its functions in reverse order; data definitions
  stay in data order.
- clTPLLoad + NamCamTexture_ctor + GXSavedState_Restore + OverlayViewSetup
  (-inline deferred): all six functions match joined, but the unit then emits
  its own signed int-to-float constant in .sdata2, which the target has at
  0x806DA6F8 inside game/autodata/sdata2_806DA6A8.c. Moving Overlay's floats
  0x806DA6B0..0x806DA6F0 into the unit as literals gives the pool order
  0, 640, 480, 1, 2048, ... while the target is 640, 480, 2048, 1024, 0, 1,
  512, ...; int arguments for the viewport did not change it. Left as four
  units.
- 0x80181790 DebugDrawMObj + MObjBuffer + DListUtil (-inline deferred): merged
  2026-12-04 into game/miyazakishare/DListUtil.c together with the two DObj
  getter units behind it; the recursion depth comes from compiled-out
  assertions, not `inline_depth` (docs/thread_tips.md, "Draw utility TU,
  solved").
- 0x8011D890 Resource_LoadTexUV + ResourceSlot + SpriteHandlePool +
  SpriteHandle: merged 2026-12-04 into game/SpriteHandle.cpp (GC/2.6), no
  fakematch left (ResourceSlot_Load carries two assumed compiled-out
  assertions) and the float pool is owned; docs/thread_tips.md, "Sprite handle TU".

Units that span a float pool boundary (`float_pool_bounds.py --check`, lane 1
below 0x80180000, 2026-12-04). Most of the 44 hits are false positives: the
check counts a read of any earlier pool entry. /mnt/project-files/decomp/tools/realspan.py
restarts the scan at each unit's start and keeps only repeats inside the unit
(6 hits). Before splitting, check the extab order: an entry of a late function
sitting among early ones (a "reversed extab group") proves one TU, and dtk
refuses a split there anyway.
- ResourceTable_GetFlagsByte.c: real. NokoNokoChallenge_HandleBrakeInput reads
  .sdata2 0x806D6E40, after MiniGame.c's named step-table end markers, so it,
  NokoNokoChallenge.c and NokoNokoChallenge_TransitionToResult.c joined
  MiniGame.c (3e541db30; the C pieces under `#pragma cplusplus off`).
- clCpop.cpp: one TU. clCpopSuccess::Finish's extab entry (0x8001A56C) lies
  between ~TextRow's and clCpop's, so TextRow is generated inside clCpop.cpp;
  the 1.0f at 0x806DAED0 and again at 0x806DAED8 is not a TU boundary.
- clCSSceneAttract.cpp: one TU. The extab entries for clTaskInterface's dtor
  and CardBrowseList_ctor (the last functions) sit at 0x8000E8D4..0x8000E8EC,
  among the first functions' entries.
- Lane 2 did the rest: clMnLabel (FlowFaderF_ctor moved to clMnBackTask,
  18eaab40a); clMnYesNoWindow, FaceEffect and BBox are false positives
  (docs/thread_tips.md).

Lane 1's own fakematch marks (2026-12-04):
- clFlowEntry_Poll: removed (76edf61e1). The unit is now built with
  `-inline deferred,noauto` instead of an `auto_inline off` pragma around Poll.
- clMnYesNoWindow_Create: kept. With `-inline deferred,noauto` the unit stops
  inlining its implicit and template destructors (clMnSelYes/clMnSelNo dtors,
  the VHolder and counter dtors come out of line), so `deferred,auto` and the
  pragma around Create stay.

Lane 1 fakematch review below 0x80180000 (2026-12-04; lane 3 has 0x80180000 and up):
- RaceHudResultTA PrintClassNames -> dynamic_cast type checks (the ASSUMED
  rule of 12-02 12:55Z): with one check for clCSResultTA and one for
  clCSPartsAppearGhost the .rodata names land in the target order, but the
  checks emit AppearGhost's base lists in .data ahead of clCSResultTA's vtable
  (target: after it; the vtables come out at the end of the TU, after any
  parse-time cast). Kept.
- clCSScenePlayDemo PrintClassName -> `dynamic_cast<clCSScenePlayDemo *>(clSceneInterface *)`:
  the names come out derived first, the target has "clSceneInterface" first. Kept.
- CardCreate_Page SwitchTest_Page without `opt_propagation off`, both with
  `phase` reused and with its own `accel` local: r26/r27 and the pedal
  registers still differ. Kept.
- clCSSceneCourceAdj Update: `g_adjCourseModels + g_adjCourse`, `entry +=`
  and `&g_adjCourseModels[course]` all swap r0/r4 (index and table base). Kept.
- PowItem_TickActive: `sub->child = 0; j = 0;` in either order keeps the
  zero in r0 (target: shares j's r26). Kept.
- WarpAutoRun_Init without `scheduling 601`: a `zero` local, chained vel
  stores, timer first, and the unit under GC/1.2.5, 1.3, 2.0, 2.5, 2.6, 2.7,
  3.0a3: none keeps r0 for both integer constants. Kept.
- bitpack_init with `self->schema[i]`: five orders of the `bits`/`i`
  declarations and initialisations, 27-38 lines off (the li order and
  r8/r9/r10 differ). Kept.
- clMnYesNoWindow_Create with compiled-out assertions (`((void)0);`, the
  0b8607ed7 rule) instead of `auto_inline off`: YesNo_Open stops inlining it
  only from 28 of them on (1-24 still inline). Not believable source. Kept.
- RivalRun_RivalInit (RIRival ctor) hold/cooldown/speed block, plain forms:
  hold, cooldown, if (6 lines off: the speed load is scheduled after the
  stores); hold, if, cooldown (10); ternary between (11); speed local first
  (10, 13); hold and speed locals (6). Kept.
- SpecialFaceMesh_Raycast with plain struct/field copies (`ray.delta = *to`,
  endpoints, `delta.x -= from->x` or `to->x - from->x`): 93-95 lines off; the
  target loads `from` a second time after storing the copy of `to`, the plain
  forms reuse the first loads. Kept.
- PCBComm_Process phases (closest natural form found): `phases =
  g_pcbSyncPhasePerPcb; for (i = 0; i < 4; ++i) { CopySyncHeader(sync,
  slots, i); phases[i] = 0; }` is only 4 lines off (`li r8,0` scheduled after
  the first `lbz` instead of before). All 24 orders of the slots/phases/sync/i
  declarations, a do-while, `*phases++`, the store before the copy and the
  copy written out keep 4 or more. Kept.
- card_read_state_machine: the plain `SetCourseParams_bss_805D275C_p23 =
  g_playerData_p23;` is still 180 lines off. Kept.
- CardData_InitDefaults without the final `if (i == ...) return;`: still only
  the epilogue `lwz r0,20(r1)` moves up by two. Kept.
- Terrain_GetGroundHeightWithPenetration with plain reads (`*outHeight = K`
  first, or `x = pos[0]` first, with the extern or a -1e5f literal): 84 lines
  off; the target loads the sentinel, then x, stores, then z. Kept.
- ItemTrio_Init (clCSSceneAccolade): a `clCSModel **part = h->parts` cursor
  starts at h+4 (target: cursor at h, accesses at +4); a `m = h->parts[i] =
  new ...` local is 44 lines off, plain `h->parts[i]` 42. Kept.
- CardSave_Tick_CaptureAndStart: the plain `g_backupData.player =
  g_playerData;` copy is 234 lines off. Kept.
- EffectItemChainIndicator_Tick, Chain_UpdateChildren with its own loop index
  (and `right = &ends[1]` kept in it): only r29/r30/r31 rotate (index, cursor,
  right), 20 lines; `&ends[1]` passed straight is 280; the loop written out in
  the caller with its `i` is 139. Kept.
- SpecialFaceMesh_Raycast X bound: without the `(double)` conversion (plain
  `firstX = ray.endpoints[0].x`, or the endpoint read directly) 18 more lines
  differ. Kept.
- Deeper tries (12-04, coordinator's request):
  - PCBComm_Process: 36 layouts of the first phase store (where `phases` is
    set, `phases[0]`/`*phases`/global, store before or after the copy), all 6
    orders of the slots/sync/phases assignments, the copy written out with
    the store in each position, `phases` initialised at its declaration, the
    later `phase` cursor taken from the global: best is still the plain loop
    from 0 (4 lines: the target creates the zero before the table address,
    `lwz; li r8,0; lbz; li r29,sym`, the plain loop the other way round).
  - EffectItemChainIndicator_Tick: the loop written out in the caller with
    `&ec[1]` (or `ec + 1`, or Chain_UpdateEnds taking only `ends` and using
    `&ends[1]` itself) is 2 lines off: the preheader is cursor, right, index;
    the target has right, cursor, index. Any named `right` in the caller
    (block, top of function, before or after `i`) moves `c` to another
    register (139-149 lines); `right` passed into the helper, or the helper
    with its own index, is 20-292. Passing the index as `int &` matches but is
    the same fake as the pointer.
    Also tried: a named `right` local inside Chain_UpdateEnds (taking only
    `ends`) with the caller loop (5 lines), and the helper taking the index
    by value (0 or the caller's `i`, 20 lines: index/cursor/right rotate).
    Only the caller's own `i` gets r29, so the index has to be the caller's,
    and a named `right` has to be a helper's local; no natural form found
    that has both.
- Left without a new idea (shapes from the permuter or traced passes, see their
  comments): clGame (5: ctor slot/rank temporaries, lap resets with
  opt_dead_assignments, shared loop index), CarBodyDamage ArmCrossCopy
  (regalloc_patterns 105), RivalRun_CalcPathDistance (78), TornadoEffect (2),
  clNormal3D_Exec cursors, clMiyoshiCardCreate goto, Card_VerifyChecksum
  unroll, PodiumPose position input. The string-pool members (PodiumPose,
  clMiyazaki, LavaSplash, clCSSceneCardBrowse, RaceHudResultTA,
  clCSScenePlayDemo) stay marked by the 12-02 decision.

Type duplicates, lane 1 (n3, 2026-12-04; uppercase names, lane 2 has cl*,
std and the exception names). Unified: WarpZoneList/WarpZone (WarpDashMgr.c
is one TU now), KartRender, PathCursor, Scene (FlowObject), VObj
(clSceneInterface), KartTireFX, ServiceMenu, NamCamTexture, TextSprite,
KartDrv/KartObj/KartDriverView (KartDriver; raceSlot is an int), KartMovement,
HSD_DObj, SND_FVECTOR/SND_FMATRIX, DestructorChain.
Left separate, with why:
- CarObject: a polymorphic CarObject in types/CarObject.h (slot 0 update,
  slot 1 dtor, as the CoinChallenge/TaMode/clCGameDN views have it) makes the
  PlayerCar wrappers of clCGameDK/MR, BiribiriLand and ReverseChallenge emit
  vtables that reference CarObject::Update/~CarObject (link errors). The
  wrappers exist only to construct through an inline constructor; they and the
  RRCarVirtual/BiribiriCarVirtual/RCCarVirtual delete views go together.
  carobject_private.h's 0x258+ "CarObject" is a larger object (clCarObject?).
  Lane 2 (12-04): the data-only copies are gone (CarObjectView,
  RaceScene_RenderPass, TaModeInitPrivate.h, CoinEvent's view use
  types/CarObject.h). The class is clCarObject (__vt__11clCarObject,
  __RTTI__11clCarObject; defined in auto_ONKARTHIT_block.c on
  clItemBoxResponder and clHitReaction), so the end state is one clCarObject
  header that auto_ONKARTHIT and the scene units share.
- PlayerCar: the same per-TU wrapper, different constructor arguments.
- Sci2Card (Sci2Card.cpp / Sci2Card_Tick.cpp): one TU by address and flags
  (Tick has no rodata and reads Sci2Card.cpp's string pool through a pool
  parameter), but Tick's class has its own by-reference SendRaw/RecvByte/
  Receive variants and opt pragmas; merging needs Tick rematched with the
  plain helpers.
- SpriteBox: KartAlertPanel defines ctor/dtor/methods inline; NetJoin and
  AccoladeTA call them out of line (an inline definition would inline them).
- Stopwatch: unified by lane 2 (12-04) in types/Stopwatch.h; Sci2Card_
  BuildRetryReceiptLine keeps its out-of-line dtor declaration through
  STOPWATCH_DTOR_EXTERN.
- Vec (VfxSlotMgr: int-copy operator=, no dtor; KartMovement: dtor, float
  ctor) and Vec3c (EnemyFace units: out-of-line ctor, macro-switched inline
  dtor; EnmyFaceEffect: inline ctors, RotationMatrix): each form is needed by
  its unit's code.
- KeyGroup, KeyBoard, NameEntry, SpritePair: the name-entry keyboard of
  clFlowCard and clCSSceneAccoladeTA (anon_8021BC44Private.h); part of the
  deferred clFlowCard work. DbgMenu's SpritePair (vtable + 4 sprites) is a
  different class.
- The Dolphin OS/DVD/AR/DB types (~35 names) of src/TRK_MINNOW_DOLPHIN/
  include/Dolphin (pikmin2's self-contained TRK headers): the project's
  include/dolphin headers pull dolphin/types.h -> libc/string.h -> <stddef.h>,
  which the TRK flags have no path for (MSL is not in the repo), and on the
  case-insensitive include lookup "dolphin/os.h" finds TRK's own Dolphin/os.h
  first. Needs the TRK flags to get the MSL path, or a libc-free dolphin
  types header.
- SND_AUX_REVERBHI, SND_AUX_CHORUS, SND_HOOKS (clsound_s25_private.h for
  ClSound/ClStream): same libc reason with musyx/musyx.h. snd_math.c and
  HSD_DObj (GXChannelPrivate.h) and DestructorChain did unify.
Lane 1 second round (12-04, the clCSScene* names lane 2 handed over):
  unified clCSSceneAttract + its nested clTaskInterface (types/
  clCSSceneAttract.h, shared with clCSPartsPlayDemo, whose overrides are
  Release/IsDone), clACamera, clLensFlare, clCSModel (clCSResultChallenge;
  PtrHolder holds a clCSModel), clMenuInput (types/clMenuInput.h; users get
  the inline dtor, clMenuInput.cpp defines CLMENUINPUT_DTOR_DEFINED) and the
  teSingleton copies of clGame, RankLog and clItemBoxManager (types/
  teSingleton.h with TESINGLETON_DTOR_SPECIALIZED; ms_instance renamed to the
  old global in extab_user_renames.json). Not copies: clCSSceneEnding (one
  definition) and nsEffectSteering::clAction vs nsEffectSpeed::clAction.
  Left: clNormal3D in clCSOrgKartModel.cpp and KartPreview.c (the real
  (const char *, int) constructor widens their unsigned char flag: clrlwi
  diffs) and auto_ONKARTHIT's teSingleton (deferred unit).
  clCSPartsTARanking (later the same day): one types/clCSPartsTARanking.h for
  the unit, clCSSceneTest and clCSSceneAccoladeTA. The PtrVecBase clash went
  away by renaming MenuNodeVector.h's bases to VecStorage/VecBase (the unit
  still matches: its weak copies are ~auto_ptr/~vector/at/~out_of_range, not
  the bases) and giving PtrVec_InsertFill one (void *) declaration. The
  header forward-declares nsMenuUtil::clMenuNode, because including
  nsMenuUtil.h pulls FadeTrack.h before a unit's FADETRACK_ZERO define.

Kart / item / AI fakematches, lane 3 review (2026-12-03). The 21 marks in
kartmove/, clEnemyRunInterface, clEnemyThink, AI_CalcLapSpeedBonus, PowItem,
ItemAliasSpriteDraw and DrawEffectItemFx all have their tried forms written
down already (this file: sweeps of 12-01 and 12-02, the regalloc and pragma
rounds; docs/notes/EffectItemChainIndicator_Tick.md for Chain_UpdateChildren).
Retested today, one object build each, none matched:
- ItemAliasSprite::Draw: `DrawPrimarySprite(this)` with `self = this` before
  or after, and an inline that returns its argument: `.text` differs (same
  size, receiver register).
- KartMovement_AddHorizontalImpulse (was fn_8019ADF4): the "natural:" dot
  product form is 48 bytes longer.
- PhysicsState_KartCollisionCheck (clEnemyRunInterface): `if (flag) return
  1;`, `== 1`, a direct mask test, and a named `unsigned char` copy all
  lose the switch's branch layout (24 bytes longer).
Kept: KartMovement_ApplyYaw's `inline_max_size` and carobject's
`ppc_unroll_instructions_limit` are per-unit pragmas (see the pragma sweep);
the rest are statement-shape marks whose natural form costs registers or
scheduling, as each comment says.

Register-allocation fakematches (37 comments, list them with the
`FAKEMATCH_KINDS` of `tools/restoration.py`), 2026-12-02: two removed in
`auto_ONKARTHIT_block.c` with pointer-held locals (regalloc_patterns 131).
Tried there without result: the `v_vb` copy in KartItem_PerFrameStep (plain
members, and a textbook inline copy in both local orders: x and z swap f4/f6
every time) and `CmuVecCross` in CarObject_MainUpdate (the generic
`PfsVecCross` loses the two `frsp` of the forwarded `up` constants; they need
a float -> double -> float step whose natural source is unknown).

Second round, same day (32 comments left). Removed: the mode snapshots in
KartItem_PerFrameStep (131 addendum), Terrain_WallEdgeTest (132: plain struct
assignment, index unnamed) and ShadowAreaMgr (the stated natural loop simply
matches now; **retest the "natural:" line of old marks first, the unit's
compiler or headers may have changed since**). Tried without result, one
build each unless noted:
- KartItem_Tick `VF()`: a pointer-held slot is forwarded (one `lfs` short).
- CarObject_HandleItemEffect: one cancel body for all three sites, 64
  combinations of wrapper depth: 99.41% at best.
- NamCamFlow NamCam_TickCountdown and ItemAliasSprite::Draw: same instructions, the
  receiver lands in the lowest saved register instead of r31. The receiver
  has to be coloured first: in the landed forms it is either a temporary
  that cannot be merged with `this` (loop cursor) or has one more neighbour
  (the coalesced-away volatile copy still counts in the degree). Plain
  `this`, a body inline called from the member, an inline with a local copy
  (folded), an inline taking the timer: all leave it last.
- PowItem_TickActive: the target stores `j`'s zero register to `sub->child`
  (`li r26,0; stw r26`) and the hit branch sets r26 to 0 again; `j = 0;
  sub->child = 0;` in either order and `sub->child = (PowItem *)j` give
  `li r0,0` for the store.
- clDNStartDino SetEmberPosition: a non-volatile reference (99.40%) and a
  struct-local scale vector (99.46%) put the product in the velocity's
  register instead of the scale's.
- CarBodyDamage ItemEffectImpact_TryArmInit (GC/2.0): `C7Vec axis = up;`
  (copy, assignment, through a pointer local, ArmSet, member-wise in both
  orders, copy inlines) with three spellings of the cross product: 99.72%
  every time (x and z of the copy swap f5/f7); 2.5 to 2.7 are far worse.
- amnet_nm3 TracePacket and Scene_8015B70C (`add idx, base` operand order):
  twelve spellings of the element address (index, pointer sums in both
  orders, casts, member array, pointer to array, base local, reference,
  per-field indexing) all give `add base, idx`.
- Stated natural form only: RankLog get_title_name_global 98.75%,
  SpriteAnim_DrawFrames without the pragma 97.97%, clMrrDisp2 `AddOffset` 99.76%,
  amnet_nm3 Net_WaitIrq 96.18%, acsocket_nm6 AcSock_WriteTxChunk 99.93%.
- RivalRun_CalcPathDistance (GC/2.6): ONE helper for both searches with
  `dist = K;` in front gives 99.94%; all that is left is `lfs f27; fmr
  f31,f27` against the target's `lfs f31; fmr f27,f31`. Trace: the constant
  is a CSE temporary that merges with the inline's `bestDist` (temporary)
  and not with `dist` (named). The target loads into `dist` and copies from
  it, i.e. the first search starts from the value of `dist` (the landed
  `init = (dist = K)`); `dist` as argument, at its declaration, or after
  the searches do not give that.
- RivalRun_RivalTactics: `RivalRun_SetLane(self->follower, 1)` gives the
  target's reload of `4(f)` with no cast (plain `f` shares the first load),
  but then the first lane load is no longer a temporary of its own
  (`lwz r4` straight into `lane`, target `lwz r3; mr r5,r3`): 99.40%. A
  named `cur = f->lane` is propagated away.
Third round, same day (the eight left over; 29 comments now). Removed:
clFlowBtPlease (133: the PCB slot header bytes are bit-fields) and both
marks of AI_CalcLapSpeedBonus's lookup (134: the rule tables are
multi-dimensional arrays). Tried without result:
- KartPreview __ct__13clCSKartModelFiUc with the real `(obj, anim, frame, a, b, c)`
  prototype: 99.27%, same instructions, only the schedule differs (the
  target loads `anims14[0]` last, after the float moves). 133 other calls in
  the repo match with the real order (their `anim` is 0), so the prototype
  cannot simply be turned round. A `static inline` wrapper in this C unit
  makes mwld abort ("Missing symbol table entry"). CSSceneGetTitle's
  Draw2D_SpriteScaledAlpha is the same case and was not tried again.
- clFlowCard NameEntry::MoveKeys: `vert`, `c`, `r`, `wrap` are only used
  inside it, but as its own locals (six declaration orders) the best is
  99.39% (wrap, r, c, vert, btn, dx); 720 orders were not swept.
- amnet_nm3 Net_WaitIrq: the status as a bit-field struct (u16 and u8
  units) 92.8%, as `s16` 95.3%.
- auto_ONKARTHIT_block.c again: `CmuVecCross` replaced by `PfsVecCross`
  with non-const parameters, with `up` (and `colY`) held through pointer
  locals, with double literals: 98.62% every time. The `v_vb` copy as
  `v_nb = v_vb`, through pointer locals or a reference: 99.95% every time.
  So neither the pointer-to-const parameter rule (130) nor pointer-held
  locals (131) applies to these two.
- FindBonusCommon's float-array view (AI_CalcLapSpeedBonus):
  `kAILapBonusRules_NonRaceCommon[i].bonus` 99.57%, `p->bonus` 97.42%.
Fourth round, same day: bit-fields (133), multi-dimensional tables (134) and
the cast-on-a-global-array rule (135) tried on the cast / pointer-arithmetic
marks. Removed: FindBonusCommon in AI_CalcLapSpeedBonus (135: the one
FindBonus inline with the table cast in the argument). Without result:
- "Scaled index first" element addresses (bitread fn_8018B31C 99.98%,
  Scene_8015B70C Update__18clCSSceneCourceAdjFv 99.90%, amnet TracePacket, RankLog
  get_title_name_global): see the end of 135; the same-type cast does
  nothing (RankLog drops to 96.99%).
- Stated natural form only: util/bitpack bitpack_init `self->schema[i]`
  94.29% (same instructions; the strength-reduction temporary starts after
  the member stores and takes r4, the target's offset starts with `bits`
  and `i` and takes r8), Item_OrbitAnchorKart 99.86%, amcoin_nm2
  AmCoin_ApplyConfigBytes 99.49% (r0/r3 swapped through the whole byte copy),
  clItemBoxResponder_SpawnDebris `particles[i]` 98.44%.
- clFlowCard `name.Get(i)` (`slwi; addi 0x28; lhzx`, the 135 shape) was not
  tried: the unit was claimed by another thread at the time. Try a cast on
  the name buffer there.
Left alone: THPDec (an invented name for a `register` temporary of the SDK
routine; the THP source would settle it), CardSave_Tick_CaptureAndStart and
Sci2Card_BuildRetryReceiptLine (126 and 128, block-boundary effects of the
struct copy, already explored at length), clEnemyRunInterface (3, claimed
by another thread).

Fifth round (2026-12-02): root cause of the "scaled index first" family read
from the compiler source, see regalloc_patterns 137. Removed: RankLog
get_title_name_global (it is get_title_name expanded in place, with a
NameStr-style inline for the title string). Still marked, with the reason
known: fn_8018B31C, Scene_8015B70C Update__18clCSSceneCourceAdjFv, amnet_nm3 TracePacket. A
natural source has to make the table address a separate virtual register from
the row pointer; an assignment `p = &table[i]` never does. amnet_nm3: direct stores match except the memcpy destination (137, last
paragraph). Scene_8015B70C: inline helpers taking the index or the entry tried,
no change. No other pair of functions shares line-number strings.

Third round (lane 2, 2026-12-02): look at the shared macro or inline first.
Removed: amnet BSWAP32/BSWAP16 hand expansions (the header macros now mask
each byte before shifting, which every amnet unit matches with), acsocket
CheckTransmitRange (CheckRange takes an `int` length), clFlowRound
`y - -dy` (an entry pointer, as RoundTiles_SetState already does). Tried without
result: bitpack_init (natural loop: only the hidden offset register
differs), PowItem `(long)(j = 0)`, CardData_InitDefaults trailing test,
fn_80105CC4 kind++/--, fn_80184928 ShiftWindow, anon_801FC1E0_nm1 const
view, amcoin_nm2 cast, AI_CalcLapSpeedBonus cast, amsrv_nm1 pragma with
masked macros, CarBodyDamage CrossCopy via a C7Vec base (changes
ItemEffectImpact_TryArmInit), ALIGN32 variants for amnet_setup_nm.

Paused 2026-12-01 22:54Z (naari3: class restoration first; restart after it).
Also checked since the paragraph above, all still needed: the two other
`data_order.json` units section by section (CarBodyDamage, fn_801F0CBC) and
the last four uncalled pool functions (they hold the only copy of their
strings). Tried without result, so start elsewhere or with a new idea:
- acsocket_nm2..nm5 (`lwz r5,bufOff; addi r29,r5,0`): about 30 plain forms of
  the staging helper (index, pointer difference, null-pointer `offsetof`,
  static const, cursor through memory, nested inlines) all fold the `+ 0`;
  `__offsetof` / `__builtin_offsetof` do not exist in GC/1.3.2. acAccept has
  the same shape with `+ 0` and `+ 4`, so it is one mechanism for both.
- FKPosition "Y word before X" (FlowPanel_SetPos, FlowPanel_Open): only the two text
  calls copy Y first, the third (FKOffset) copies X first; constructor,
  member-order and operator+ variants of the text position all copy X first.
- Scene_801636B4 demo table reloads: a non-const cast, a function-local
  table, a late definition and a `mutable` member all keep the single load.
- clFlowCard_Update `press`: `unsigned char press` with an `unsigned char`
  parameter matches CoinWait_TickChoice alone, but CardRead_TickCleaning then loses its
  `extrwi r0; mr r29,r0` copy, and the prototype is shared.
- clMiyoshiCardCreate goto, clMnPopup MsgPopup_GetCurrent: ternary, if/else, switch
  and result-variable forms all let the peephole merge the two exits.
- (lane 3, 2026-12-02) Removed in G2DLoad.cpp: the integer-address
  helpers. Under GC/2.5+ a pointer-to-const PARAMETER gets its own alias set,
  so its loads are hoisted above earlier stack stores; a plain `T *`
  parameter keeps them in order (regalloc_patterns 130 has the same rule from
  TornadoEffect). Check this first wherever a 2.x unit uses a volatile or a
  cast to keep loads behind stores. Tried without result:
  SpecialFaceMesh_Raycast (clPlaneHitManager): every const/non-const mix of
  `from`/`to`, field and struct copies of the endpoints and delta, the
  delta precomputed in a local, all orders: best 24 words off; the target
  reloads `from` (not `to`) after storing `ray.delta`. Hinoko::Spawn's
  SetEmberPosition (clDNStartDino): without the volatile the instructions
  are the same and only the velocity registers differ (13 words); a
  non-const position, `Vec3f *vel = &ember->vel`, a scale local and
  `sx = v * sx` forms all give the same 13.
  RIRival::RIRival (RivalRun.c) hold/speed volatile reads: plain copies with
  the named `lbl_806D738C` zero (not `0.0f`, that gives an anonymous
  constant) in every order of the hold copy, the cooldown copy, the speed
  local and the test: best 5 words off (the scheduler always loads the speed
  before the hold word; the target loads the hold word first).
  fn_8019ADF4 (kartmove, GC/2.7) ApplyHorizontalForce: plain `Vec3 *`
  (const and non-const normal) forms are 0x38 shorter; its volatile root
  slots are load-bearing.
  `__restrict` parameters in 2.x units (b429e3d69): six became plain
  pointer-to-const parameters with the same code (Vec3_ToPitch,
  StrPcb_ParseResponse, HudManager_ResultOverlayDone, KartMovement_AddHorizontalImpulse (was fn_8019ADF4), the two
  KartMovement_CalcSpeed functions). Still `__restrict`: the parameters that
  are written (STLContainer DisposeBranch, SpriteGroupCreate, the
  clPlaneHitManager constructor, the `self` of the CarBodyDamage functions,
  KartItem_GetBoostArmedAndTimer: its plain form changes the reordered
  object). CarBodyDamage's read-only ones also work as `const T *` but the
  unit was claimed.
  Bit-field / multi-dimensional-array sweep (regalloc_patterns 133/134,
  lane 3, 2026-12-02): of the marked fakematches only about 13 read raw
  bytes, shifts or `(char *)` offsets at all, and none of them is a
  bit-field or a stride table. NameEntry::Draw (clFlowCard) now reads
  `name.c[(unsigned long)(i + 1)]` instead of a byte-offset cast (still
  marked: `name.Get(i + 1)` with `Get(unsigned long n) { return c[n]; }`
  gives the same code but moves the "name_entry.hpp" string ahead of the
  class names in .rodata; an int index folds the + 1). Item_OrbitAnchorKart
  `gainOfs`: every plain form (direct, gain/radius locals, a float array from
  0xC4, `*=`) is 2 words off, the two `fmuls` operands swapped.
  regalloc_patterns 135 (cast on the array address) does not move
  NameEntry::Draw: `name.c` is a member, and every cast of it
  (`(const unsigned short *)name.c`, via `const void *`, a `NameBuf` view)
  still folds the + 1 into the displacement.
  Pragma sweep (lane 3, 2026-12-02, 8fbd9e9ef): each compiler-setting pragma
  of the game units (not `auto_inline`, not PCBCheckProcess) was commented
  out alone and the unit compiled with its own compiler and with GC/2.6,
  2.7, 2.0 and 1.3.2. 22 changed no byte in main.dol and were deleted (15
  units: inline_max_size/inline_depth, fp_contract, optimize_for_size, two
  opt_propagation, a ppc_unroll_instructions_limit). Every other one changes
  .text under all five compilers, so each needs a source-level cause. The
  auto_ONKARTHIT_block inline_max_size/always_inline pair keeps .text but
  changes main.dol (data or order).
  Type sweep (lane 3, same day): with each remaining opt_* pragma commented
  out, every local/extern declared int was retyped long (and in a second
  pass long->int, signed<->unsigned, u32/s32, short variants), one at a
  time. Hits, all landed: Terrain_GetSlipFactor (`long cup`, 46d25b11d),
  clEnemyThinkBoxVSsvr::CalcTargetSpeed (`extern long g_cupId...`,
  98d3fbd54), ClSound_InitSoundSystem (`unsigned long size`, bb9947269).
  No other single retype works. IsItemSelectAllowed: `long round` takes
  it from 81 to 15 differing words (g_roundItemChoices base and cup swap
  r29/r30); stores via an inline, decl order, cup types, the defaults as a
  const struct copy and `extern long` globals do not fix it.
  fn_8018D64C keeps a runtime `0 == 0` compare that every inline/argument
  form folds; TripleBladeRing_SetWorldYaw (opt_common_subs) is an FPR swap
  of the sdata2 constants, compound ops / compare order / non-const
  externs do not fix it.
  ClSound_DrawDebugEvents: the pragma went with the bank-field form
  `id & ~0x78000000, (id & 0x78000000) >> 27` (9bf72f631).
  JumpTimer ctor: `int tens = input / 10; tens %= 10;` keeps the tens digit
  before the reset call (40 -> 10 differing words); left is the quotient
  register (r5 temp vs r29): a separate quotient local, reuse of digit/id,
  declaration order and retypes do not fix it.
  Sci2Card_Tick: both pragmas only keep `&loopCount` (command.available)
  from being hoisted out of Receive's while loop; pointer params, a
  pointer RecvByte and CheckFrame() instead of the open-coded check do not.
  clRecDisp ctor (optimization_level 3): one lfs/li swap in the last
  SetDigitPanelPosition; SetPos, struct assignment, field stores and a
  FlowFaderF local do not change it. CoinWait_TickChoice (clFlowCard): dir types and
  order do not move the dir load. RoundTiles_SetState (clFlowRound): else / ternary
  / `-offset` forms of the negated offset all CSE the constant.
  FrameUpdate: plain member copies of FrameBackup are far off (141+ words).
  Block-split sweep (lane 3): with the pragma removed, a folded branch
  (`if (!nz((void *)1)) sink = 0;`, nz an inline `p != 0`) was put before
  or around each statement. It matched JumpTimer and TransitionEffect
  (both landed with a null-checking pointer helper, rule
  block-split-null-check) and three more, still without a natural source:
  CoinWait_TickChoice (clFlowCard, split right before ChoicePanel_Update; a second
  GetInput(), SINGLETON_INSTANCE on the panel do not do it),
  clMnPopupManager_Update (clMnPopup, split right before `if (st->pending != -1)`;
  st via SINGLETON_INSTANCE, moving st above the TaskFind check, a
  ServicePending(t, &g_popupState) inline do not), clCrsDisp::UpdateMarkers
  (anon_80218F40, split in WorldToMap between `rot = mi->rot` and
  `ang = K * rot`; `rot * K` leaves only the fmuls operand order, a
  null-checked mi read adds code). ItemWnd::ShowItem's opt_lifetimes half
  is the `labelColor = textColor = 0xFFFFFF00` copy (li + mr); split
  declarations, casts and long types do not keep the mr.
  clFlowCourse `selected % 2 + (reverse ? 4 : zero)` (dtor and
  clFlowCourse_Update, opt_propagation): with literal arms MWCC goes
  branchless (neg/or/srawi/and). `int base = 4; if (!reverse) base = 0;
  g_roundIndex = r + base;` (r = `% 2` in a local) gives the target's
  branch shape and leaves Update 8 lines off (base r5 / `%` r3 where the
  target has r3 / r4); declaration order, `base + r`, `r += base`, `-=`,
  `if/else` do not swap them. `int rev = reverse; ... (rev ? 4 : rev)`
  gets the colours right (ternary temp r3, `%` r4) but loads 0 with
  `mr r3,r5` instead of `li r3,0`; switch / if-return inlines go
  branchless or worse. Same shape as CardSaveData_Parser's `progress`
  (docs/regalloc_patterns.md 100): the default constant must be coloured
  before the neighbouring loads, and only opt_propagation off does that so
  far. The dtor also keeps 67 lines of loop and delete ordering that the
  pragma changes.
  CardSaveData_Parser without its opt_propagation: the same 18 lines as
  section 100 (`progress` vs the loads); a `?:`, an if-return inline or a
  separate inline returning the constant all go branchless (177).
  BootDispatcher without its opt_propagation (341 lines, mostly shifted
  branch targets): three spots. (1) `int mode = 1` is stored to
  `error.code[2]` / `error.enabled` and passed as an argument; the target
  keeps one `li r4,1`, ours adds `li r0,1` (`code[2] = mode = 1` is closest,
  18). (2) `calibration = &g_backupData` is propagated to every use; the
  target keeps it in r21 next to `config` in r22 (`calibration = config`
  merges both into one register). (3) `g_vblankValue = BootOptionDisabled()`
  gets an extra `rlwinm` u8 mask. optimization_level 1..3 is far worse.
  clGame.c's three opt_dead_assignments (clGame ctor, _p9
  RaceFlow_ResetState_FullColdInit, _p5 SetCourseParams): each one alone
  is the same 75-line diff, the lap/rank reset's integer 0 and `enabled`
  (1) swap r5/r6 (target 0 = r5, 1 = r6). Literal 1 everywhere, `enabled`
  at function scope, a named `int none = 0`, natural loops from i = 0 with
  direct constant loads: unchanged (or 180 lines for full literal floats).
  So one fix would serve all three; it probably needs the _p5/_p9 parts
  merged back into one source region first.
  CardSaveData_Parser, regfix diag (12-02): the `2` of `progress` must be
  a vreg created right after the `visited` load (before its `neg`), i.e. a
  backend temp. Every named or inline-local form is numbered below the
  loads; `?:` / if-return / switch forms go branchless or change the
  branch shape. `aw ? 2 : aw` (aw = *award) keeps the branch and moves the
  loads to r4, but the result lands in r0 and 0 comes as `mr` (34 lines).
  Struct-field and array-element `progress`, `-= 2`, `*= 0`, `&= 0`: 18.
  ItemWnd::ShowItem: without opt_lifetimes only 4 lines remain (`mr r5,r4`
  for labelColor becomes `li r5,-256`); without opt_propagation 23. Both
  colours written as mask-inserts from 0xFFFFFF00 (one or two locals,
  either order, `~0xFF`): 59.
- First-half marked fakematches, probes (n3, 12-02; none landed):
  NokoNokoChallenge: without `volatile` g_cupId is loaded once (4 lines);
  `CupIndex2(*(int *)&g_cupId)` matches but is no more natural; a getter
  inline, `long`, `&g_cupId`, a local copy all fail. `idx = cup - 1` is
  if-converted (1 line); `cup + -1`, `long idx`, `?:`, early returns all
  the same. PowItem_TickActive: `sub->child = 0;` + `for (j = 0; ...)`
  gives `li r0,0` for the store (2-3 lines); `j = 0;` before/after the
  store, `int j = 0;`, `long j`, reusing `i` all fail.
  CardData_InitDefaults: without the dummy `i == sizeof` test only the LR
  reload moves (`lwz r0,20(r1)` after the restores); a final `return;`,
  `long i`, the volume call at the end, other versions (1.3.2/2.0/2.6/2.7)
  all fail. ItemAliasSpriteDraw: `DrawPrimarySprite(this)` (any form of
  `self`, const parameter, `long color`, color declared first) puts this in
  r29 instead of r31 (43-47 lines). EnemyFace (TireSprite_Draw): natural
  `s->vx[i], s->vy[i], s->vz[i]` with the second texcoord still `vOffset +
  v` is 14 lines (only r4/r5 swapped between the s cursor and uv);
  a `float (*)[4]` view, uv indexed by i, `uv += 2` in the for, `*uv++`,
  locals for x/y/z all fail (14-24). Scene_8015B70C Update: `&table[idx]`,
  direct member reads, a local `models` pointer all give the same 4-line
  swap (regalloc_patterns 137 explains why). AI_CalcLapSpeedBonus: no cast,
  `&t[0]`, a local pointer, a `[1][5]` table passed as `t[0]`: 2 lines.
  PodiumPose ctor: struct copies or member copies (const or not) are 10
  lines; reading all six floats into locals first is 12.
  Scene_801636B4 DemoRace_Init: plain `demoEntries[index].character` (also
  non-static or extern "C" table) keeps the value across the call (16
  lines); a `const DemoEntry163 *e` / reference gives 5 lines: the value is
  kept in r27 where the target reloads `lwzx` three times off a saved base.
- Item TU (done, 12-02): all 29 units from Item_ComputeBiasedTargetPos
  (0x800D8E20) to KartCharacterParam (end 0x800DCA70) are one TU,
  src/game/Item.c, which owns its .sdata2 pool 0x806D5AB8..0x806D5B60 with
  plain literals (the autodata unit is split around it). The pool order then
  comes out right on its own once FAbs_FloatAsDouble is declared returning
  float in the units that compare its result with a literal. Literal forms
  that the externs had hidden: `if (!mag)`, `if (adjustment)`, and
  `target = len; target += 0.5f;` (the plain `len + 0.5f` puts the constant
  first in fadds). ItemHandheldRender's dummy test and
  Item_OrbitAnchorKart's `gainOfs` are gone; Item_OrbitAnchorKart's
  empty-branch dummy (`if (off && off && off) {}`) remains, see below.
  The merge's part suffixes are down to 10 names (643 at the merge):
  `tools/strip_part_suffixes.py` strips them by compiling (a change is kept
  only when every function, the data and the symbols stay the same), defines
  identical struct types once, gives callees one prototype (void pointers
  where only the pointee type differed) and drops repeated extern lines.
  It works on any merge_tus.py unit (KartDriver_InitFull.c,
  sprite/fn_801A1798.c, Sci2Card_BuildRetryReceiptLine.c, ...). What stays
  in Item.c: the ItemObject/KartDriver views the parts define differently,
  their accessors, and Mtx44_Translate, which two parts take a Vec by value
  and one by pointer.
  Landed later (lane 3, 12-02): DrawCredits (shifted x in its own local
  `tx`), CardReward_Pick (g_ccClass read once into a local), clWCYukinko::Update
  (`return tbl[o->idx++]` in the Next* inlines; the @N labels shift, so the
  renames in extab_user_renames.json move with them), CoinContinue dtor
  (`PtrVec<FadeObj *> &list = objs; list.DeleteAll();`). Still open:
  CollisionFile_Load and clPlaneHitManager dtor (opt_strength_reduction):
  with SR on the offset IV is numbered before the hoisted address;
  `types[i++].name` keeps lwzx but puts the increment after the load (2
  words); index types, pointer walks and byte offsets do not help.
  PlayerData_ReadCardVersion (unroll pragmas): a plain 0x45-byte loop gives the target
  shape with sum/raw swapped (r29/r30); inline helpers do not fix it.
  clStaffrollTask::v0C: Fade_Update wants lbl_806D8674 as a backend temp
  (probably float literals TU-wide); named locals do not. clEnemyThink::
  Collide: the target reloads drv->status for the store; getter/setter
  inlines and reference params all CSE it. BootDispatcher: propagation
  changes 340 words; the `mode` constant alone does not.
  clEzMenu::fn_801F0D04 joins the strength-reduction family (offset IV vs
  the colour local `c`, r29/r30); SetColorRange/SetColor2 inlines and an
  explicit byte-offset first loop (12 words) do not finish it.
  CourseScene_Load: the target computes `!= 0` twice for the reverse flag
  (IsReverseRound, then the bool argument); 15 inline bodies, 5 prototypes
  and 7 argument forms all fold it to one compare. CardBrowse_DrawTimeAttackData (SceneList,
  opt_loop_invariants): with invariants on, every float constant of the
  loop is hoisted into a saved FPR (frame 224 -> 272); not tried further.
  Landed after that: clEFacePoly dtor (`for (int i ...)` per loop in
  ReleaseFacePalettes), clTile/clSprite::Draw (centerX/centerY locals in
  DrawQuad7F50, as its clLightSpr overload already had). CourseFlow dtor
  (opt_propagation): the target branches for `reverse ? 4 : zero` (li 4;
  bne; li 0) and walks the 18 slots with `mr r29,r30`; ternary, if/else,
  `+= 4` and an `add` local all give the branchless form.
  Sci2Card_Tick: only opt_common_subs matters for the last word: with CSE
  on, &command.available (RecvByte's count) is kept in r31 across the
  receive loop (`addi r31,r1,12; mr r4,r31`); pointer/reference params and
  a for(;;)/break loop do not stop it. clMnPopupManager_Update (clMnPopup): the target
  materialises &g_popupState in r6 (`li r6,0; lwz r4,4(r6)`), which only
  the unpropagated `st` gives. AI_SystemDtor (ThinkBoxCreate _p15): only
  the -1/0 constant registers swap in ResetRecord; an `empty` local, index
  loops and declaration forms do not move them. TripleBladeRing_SetWorldYaw:
  CSE of lbl_806D5028 (phase add and `K - phases[i]`) swaps two FPR pairs;
  `+=` and operand order do not change it. regfix fix (automatic search)
  on PlayerData_ReadCardVersion and CourseScene_Load: no match.
- (lane 2, 2026-12-02) Removed in clEnemyRunInterface: the volatile
  coefficient reads and subtract_vector/set_scaled; the real cause was
  `set_vector` writing through `volatile Vec &`. Lesson: look for a volatile
  in a shared inline helper first, it forces fakematches around it. Still
  needed there (tried): the apply_push snapshot (plain copy, set_vector,
  struct assignment all fold it, 0x30 shorter), SetScaledWallVector (`*=`
  form), rayStart (`&candidate.position`: link error), the
  HasCollisionFlag switch (if / `!= 0` / mask forms: 0x18 shorter).
  NamCamFlow: the label Y-before-X volatile (direct, pointer, inline helper
  forms: same 10 words off), the timer reload (`--self->timer` as argument
  or in a local: 4 bytes short). clFlowCard press casts: `unsigned char`
  press with an `unsigned char` parameter fixes CoinWait_TickChoice but every
  other caller loses its `mr r29,r0` copy; NameEntry::Draw `name.c[i + 1]`
  differs. clFlowBtPlease plate byte: plain `slot[4] & 15` breaks
  ranking_display (50 words) - probably wants a bitfield struct for the
  PCB slot.
  clNameDisp (clNoDisp::Update) sign-bit mask: in the GC/2.6 TU the plain
  `P[index]` (also `P[(unsigned)index]`) is one instruction off (target
  `lis; addi r3; lwz r30`, ours `lis; lwz r30; addi`); locals, references,
  split Value() calls are worse.
  CarBodyDamage CrossCopy casts: making C7Vec derive from a plain
  `C7VecData` and passing `&up, &v, &axis` fixes the tumble block, but
  `*v = *src` in ArmNormalizeCopy then copies by words (lwz/stw) instead of
  floats, so TryArmInit grows 0xC; would need that copy rewritten too.
  DONE (n3 lane 1, 12-03): C7Vec derives from C7VecData and has a
  member-wise copy constructor; both CrossCopy casts are gone (the
  ExplosionTumble_Init mark removed; TryArmInit keeps its z,y,x locals
  mark). The extra inlines renumber the unit's @ symbols, so
  extab_user_renames.json got the new numbers.
- auto_ONKARTHIT_block.c (lane 2, 2026-12-02): KartItem_Tick's two
  wrap-around `VF(x) - 1.0f` are gone (plain `x -= 1.0f` matches). Still
  needed: the sqrtf slot (inline sqrtf: +0x14 with `x = y; return x`, +8
  with `return y` / `return x`, 73 register diffs when the argument is
  `pz + sum`; a block-local volatile moves .sdata2/.rodata constants);
  OnKartHit's owner bus reload (OnHit_Test / plain chains / drv2 all CSE the
  load, -0xC); PerFrameStep mode snapshots (a two-field struct with a ctor
  goes to registers, -8).
- clEnemyThink.cpp (lane 2, 2026-12-02): KartController_Update's two OR
  row copies: plain `baseRow` / `baseRow + 0` / `&baseRow[0]` schedule
  `mr r5,r6` after `mr r8,r29` (6 words); `mat.m[0]` / `&mat` give
  `addi r8,r1,560` (2 words); a `mul(b)` member that takes `m[0]` itself is
  72-132 words off. The weak ~clEnemyItemInterface text_order entry: moving
  the destructor above the constructor in the source sends the destructor
  to the end of .text, not the weak function after the constructor.
- RivalRun.c (lane 2, 2026-12-02): RivalTactics lane test: `SetLane(f, 1)`,
  `SetLane(self->follower, 1)` and reading `lane` before/after `f` all CSE
  the lane load (-4); plain `self->follower->lane` tests are 27 words off.
  RivalInit timers: plain copies + `courseInfo->speed > lbl_806D738C` put the
  speed load after the stores (the target loads it before the hold store,
  so the source read it there, or through something the scheduler knows
  does not alias `this`), 5 words.
- Volatile / pun sweep (lane 2, 2026-12-02, scratch scripts): every
  `volatile` and `*(T *)&x` / `(T &)x` within 30 lines of a marker in the top
  28 files of the restoration list was tried without it, one at a time.
  Kept: see commit 2e32b2a78. Nothing else builds OK without its trick.
- clFlowRound.c RoundTiles_SetState (lane 2, 2026-12-02): without
  `opt_common_subs off` the four cases share one load of lbl_806D9D38
  hoisted above the switch (`fmr f31,f0`), 74 words; `-offset`,
  `0.0f - k`, `k * -1.0f`, a non-const extern all fail. The constant lives
  in the shared autodata unit sdata2_806D9560.c. Owning it does not help:
  in a small test a defined `const float K = 30.0f` (static or not) is
  folded (`-K` becomes a second literal), only an extern gives `fneg`.
- Item_OrbitAnchorKart.c (lane 2, 2026-12-02): the target's empty branch is
  `bge else; b end`. An empty block, `;`, `if (off) {}`, `len = len;` and an
  inverted `>=` test drop the `b` (-4); `target = target;` is 8 words off.
  Also tried: a `goto` past the two arms, nested if/else, ternaries (in
  place, as the call argument, into a new local `t`), dead stores to
  `lost`/`h`/`inner`/`outer`, `do {} while (0)`, `(void)target`. The ternary
  and `t` forms are 8 words off, the rest 4 short. In the 8-word forms the
  only difference is where `fmr f1,f28` sits (in the empty arm, not after
  the join) and the two arms writing f1 instead of f28.
  (clFlowRound: `opt_common_subs off` for the whole TU breaks Init, Update
  and Dtor, so it is not a TU-wide setting.)
- NokoNokoChallenge.c CalcResultText (lane 2, 2026-12-02): plain
  `extern int g_cupId` reuses the first load (-4), also with the
  parameter-modifying CupIndex for the first test; volatile plus CupIndex is
  3 words off.
- PodiumPose.c PoseChar ctor (lane 2, 2026-12-02): `this->pos = *pos;
  this->rot = *rot;` (or per-component copies) interleaves loads and stores,
  13 words; `Vec3 p = *pos, r = *rot;` copies first goes through the stack,
  +0x30; an inline `PoseSet(&pos, x, y, z)` per vector or one inline taking
  all six floats is 13-14 words off. The target loads all six floats
  before the first store.
- ShadowAreaMgr.cpp ShadowAreaEntry_Contains (lane 2, 2026-12-02):
  `d.Sub(p, entry->edges[i].point)` with `entry->edges[i].normal`, per
  component, an edge-pointer cursor and a reference to the edge are 0x8-0x10
  shorter than the target (0x150).
- clMrrDisp2.cpp clMrrDisp2_UpdateFaces (lane 2, 2026-12-02): `x += 46.0f`,
  `x = x + 46.0f` and `46.0f + x` instead of the named value/offset pair
  only change the float registers of the marker block (register
  allocation, regalloc_patterns 38).

Restarted 2026-12-02 (n3 lane 1; lane 2 takes the TUs it restored, see the
board). Removed: extlib.cpp text/extab order (3bb8e232e), CourseTables.c
`opt_propagation` (50b3c4835). Two causes worth checking first elsewhere:
- **A pragma that only exists because the data is extern.** When the unit
  defines the objects it reads (carve the autodata range into the unit),
  MWCC addresses them from the section base and keeps the `addi` the target
  has; with an `extern` it folds the offset into the load.
- **Weak inline order.** An unqualified virtual call `p->~X()` (or
  `delete p`) emits X's weak destructor right after the caller; a qualified
  `p->X::~X()` is inlined and the destructor comes from the table at the
  end of the file. Put an assumed dead user under `#pragma exceptions off`
  when the target has no extab entry for it.
Tried without result this round:
- Scene_801636B4 `demoEntries[index].character` reloads: `extern const`
  (non-static) table, non-const table (moves it to .data, worse), plain
  `(DemoEntry163 *)` cast. The target reloads a `.rodata` table after each
  call, so MWCC did not know it was const there.
- clFlowRound RoundTiles_SetState `-C` reload: the literal `10.0f` / `-10.0f`,
  `offset = -offset`, a file-scope `static const float`: all change the
  other three arms (`lfs f0; fmr f31,f0`).
- HitMessageOverlay ~clFloatCounter after Init: solved 2026-12-02 (the
  counters in headers, -sym on; docs/notes/rtti_classes.md).
- CourseMarker Unk14 first: an assumed user calling `p->Unk14()` after the
  constructor (the constructor's EH cleanup emits ~clMapEffectParts first),
  out-of-class inline definitions in target order.
- STLContainer (std::exception) text order vs data order: lane 3's MSL
  layout gives the text order and loses the data order, the landed one the
  other way round; neither form gives both.
- fn_80105CC4 `kind++; kind--;`: without it 2 lines (`clrlwi r28` before
  `extsb r29`); `signed char` parameter, no locals, the two locals in
  either order or assigned after `int i;`, explicit casts, an `int t` copy,
  `(unsigned char)type - 3`, switching on `(signed char)type`: all 2 or worse.
- PCBComm_Process phase-table zero: the plain loop from slot 0 is 4 lines
  off (`li r29,0` before the `lbz`); hoisting `phases` into the `for`,
  writing the header copy inline, storing before the copy: 4 or worse.
- Terrain_GetGroundHeightWithPenetration without the volatile reads: the
  plain orders (sentinel, x, store, z, grid) are 88+ lines off.
- anon_801FC1E0_nm1 `const int g_cardFadeLength[2]`: with the plain `int`
  view the load stays after the `subState = N` store (6 lines). `subState`
  as an enum, the table as a defined or `static` object in the unit: same 6.
- NokoNokoChallenge `volatile g_cupId`: plain `int` reuses the first load
  (9 lines). `unsigned int`, a `const int *` or no-argument inline helper,
  a `(unsigned int)` argument: same 9. `CupIndex2(*(int *)&g_cupId)` gives
  0 lines, but it is the same trick in another place, so it was not landed.
  `idx--` in CupIndex2: the ternary, early returns either way round, and
  `if (cup < 9)` first are 3 lines; `cup--` in place is 6.
- ItemHandheldRender: the `(0, renderScale)` comma was not needed (removed).
  The `lbl_806D5ACC && ...` dummy test in case 1 stays: without it 14 lines
  (blend/limit swap f1/f2); `blendValue += AFC; item->blend = blendValue;` is
  4 lines (`fadds f2` in place of `f0`); `+=` on the field, the limit after
  the store, a block-local pair: 14 or worse. The .sdata2 pool 0x806D5AB0.. is
  shared by about ten Item*.c units, so the real TU is larger.
- Item_OrbitAnchorKart: the plain `anchor + 0x10C` loads, float locals for
  scale and gain, a `float *gain`: 4 lines. Without the `off && off && off`
  dummy: 3 lines (one instruction short); `>=` with nested if/else: 4;
  `target = target;`: 6.
  With a struct view of the anchor (pos 0xA0, scale 0xC4, state 0xC8, gain
  0x10C): 4 lines, `fmuls f29,f5,f3` for `f3,f5` (operand order), in every
  spelling (gain local, reversed product).
- PowItem_TickActive `sub->child = (PowItem *)(long)(j = 0)`: plain
  `sub->child = 0` with `for (j = 0; ...)` is 5 lines; with `j = 0;` on its
  own line before or after the store, 3 (an extra `li r0,0`); `j = 0` before
  the Free call, 5; at the top of the block, 823; one `i` for both loops, 8.
- QuadFrame_FromCornerPtrs: removed (f55d9fbfe). Binding normalize()'s
  returned reference, as the forward axis already did, gives the reload.
- KartPreview clNormal3D_SetScale swapped prototype: the real
  (obj, anim, frame, ...) order is 4 lines in the clCSKartModel ctor
  (`lwz r4` before `fmr f4`); `*anims14`, `this->` on either argument, the
  literal `1.0f` / `0.0f`: same 4. The other three calls match either way.
- JumpDistanceMode_InitTimerDisplay `opt_propagation off`: without it 40
  lines (the tens digit is computed after the float loads). Defining the
  0x803C3CF0 table in the unit, `tens` declared at the top or after
  sprites[4], computed with `digit`, written inline in the store: 38 to 40;
  `(input % 100) / 10` is 54.
- ItemAliasSpriteDraw one-element range: `DrawPrimarySprite(this)` or via a
  `self = this` copy is 92 lines; the inline returning its argument, 92; an
  inline member `DrawPrimary()` (called on `this` or `self`), 92 to 102.
- CardData_InitDefaults `if (i == sizeof(data->name)) return;`: without it
  2 lines (LR load after the r30/r31 restores); explicit `return;`, the
  one-line loop: 2; name loop moved last: 18; returning `data`: 113.
- FlowCardCheck `DeleteCardPage` under `defer_codegen off`: the plain loop
  (or a static inline helper) emits ~clFlowCCInterface right after the scene
  destructor. A strong (non-inline) ~clFlowCCInterface gives the target text
  order but makes the vtable global and moves it in .data.
- BattleContinueScene: the VHolder<Panel> explicit specialization was not
  needed (removed, 151505398).
- amnet_priv.h TraceAdd integer accumulate: `&tbl[n & 7]`, `tbl + (n & 7)`,
  `(n & 7)[tbl]`, the byte-pointer sum, the cast of the reversed integer sum:
  all fail (header test: delete the users' .o files, the build has no header
  dependencies).
- resultscene_shared.h RSDetail_Layout volatile reads: the plain call with
  `*PtrVec_At(&d->bufs, 0)`, with RSDetail_GetLabel inline, or through a
  `label` temporary: all fail.
- acsocket_staging.h member pointer: `&req->address[n]` (cast inline or a
  local `req`), `address + n`, the offsetof sum (as u32 or through `u8 *`):
  all fail.
- EffectItemChainIndicator_Tick shared index: the loop written in place at
  the call site with the caller's `i` (no helper, `&ends[1]` inside
  Chain_UpdateEnds) is 2 lines (one `mr r31,r28` placed differently); the
  same with `++i`, a while loop, a `(Vec *)` cast: 2; a `child` local: 281;
  a helper with its own `i`: 352, or 20 with a `right` local.
- DbgMenu Particle_UpdatePool: removed (1d48d3082) by indexing both pools
  with the loop counter.
- bitpack_init byte-offset walk: `self->schema[i]` (from 0 or from the
  pre-set `i`), an `e = &self->schema[i]` local, `slots * width`: 24 lines;
  an `e++` pointer walk: 26; the `schema` parameter: 89.
- CardData_InitDefaults / PlayerData_Reset epilogue order: compiler versions
  1.0 to 3.0a5.2 do not give either target order for the plain form.
- fn_80184928 ShiftWindow `(size_t)&head[1]`: `head[1].x` or `head[0].x`
  is 2 lines (MWCC loads through `older` instead of the stack slot);
  `older->x`: 24; struct copies: 62 or 274.
- clRipple `cur = n | n`: plain `cur = n` (anywhere among the h/sz
  initialisations, or in the for-init) is 2 lines (`mr r31,r27` placed
  differently); indexing `n->X[i]` / `handles[i]` / `sizes[i]` is 44.
- csSceneCoinMilage Layout `(f = ...)` in the cast: the plain two lines,
  a `(float)` cast, `f = 1 - f` in two steps, a separate declaration: 16.
- FlowPanel_SetPos / FlowPanel_Open volatile Y: `icon->y = position.y`, a
  `const FKPosition &` parameter, the member SetPosition: 46 lines (float
  register numbering).
- Pragma sweep (deleting the pragma only): fn_8019C6B4 inline_max_size,
  carobject unroll limit, SpriteAnim_DrawFrames opt_loop_invariants,
  Terrain_WallEdgeTest opt_propagation, clFlowCourse opt_common_subs: all
  still needed.
- tools/extab_order.json sweep (2026-12-02): 130 of the 200 entries were
  not needed (each unit rebuilt without its entry, main.dol OK); 70 remain.
  clEnemyHitPosture is among the removed ones. tools/data_order.json: every
  entry is still needed. To repeat the sweep, rebuild the unit with its
  entry restored after each test, or the next test reads a stale object
  (tools/order_sweep.py does this).
- Explicit-specialization sweep: anon_8020F44C's PtrVec destructors were
  not needed (removed, c82dda7f7), like BattleContinueScene's VHolder. The
  teSingleton ones (clPlaneHitManager, TransitionEffect, clLineManager,
  clDrawManager, ShadowAreaMgr) and clFlowCard's __vector_imp are needed.
- Pragma sweep over every fakematch mark: only clFlowCard's two were stale
  (lane 2 removed them, ae6ff2833).
- volatile sweep: dropping only the `volatile` keeps the object the same in
  KartMovement_PhysicsStep, KartMovement_CollisionUpdate, Scene_8015B70C,
  clPlaneHitManager and auto_ONKARTHIT only while the pointer cast stays
  (`*(const float *)&x`); the plain member read differs.
- anon_80224ECC one-trip loop around DeleteSprite: DeleteSprite, the if
  block, `delete spr; spr = 0;`: the extab and text differ.
- clNameDisp sign-bit mask: `[index]`, `[(unsigned)index]`, a `pos`
  pointer, calling scale.p->Value() twice without the `y` local: all differ
  (the table is already defined in the unit).
- clDNStartDino SetEmberPosition volatile reference: the three one-line
  sums through a `const Vec3f &`, or the current order without the
  velocity locals: both differ.
- ClSound_InitSoundSystem: removed (9f267dc62); the DVD read written as in
  CollisionFile_Load matches. clMrrDisp2's sibling (`value`/`offset` named
  locals): `x += 46.0f`, `x = x + 46.0f`, folding into `261 * ratio + 46`:
  all differ (also in .sdata2 order).
- #align4 sweep: clMrrDisp2, clCSSceneTest and the EffectSteeringCtor block
  were not needed (removed, c2f10c37c); the other 14 are.
- PlayerData_ReadCardVersion checksum unroll pragmas: the plain `*raw++` loop is 86 lines
  off under 1.3.2 and 2.0 to 2.7 (152 under 1.2.5n); `raw[i]`: 97.
- acsocket_nm2/3/4 `opt_lifetimes off`: without it, together with any of
  the five natural staging-header forms, main.dol differs.
- amcoin_nm2 `*(u8 *)&tmp.coinSetting`: `[tmp.coinSetting]`, `+`, `src[3]`,
  `(int)` / `(u32)` casts: all differ.
- PCBCheck_ProcessLinks dead `base = 0`: no pragma with or without the
  dead store, `base` initialised at its declaration, indexing the global
  directly: all differ.
- Scene_8015B70C integer table address: `&table[g_adjCourse]`, through an
  `index` local, `table + idx`, through a `models` pointer: all differ (the
  table is defined in the unit already).
- Lane 3's non-const pointer finding (6e6bb5254) tried on the 2.x units of
  this half: fn_8019ADF4 ApplyHorizontalForce with a `Vec3 *` or
  `const Vec3 *` normal and no volatile: 38 to 230 lines; FlowPanel_Open
  ShowPanelIcon as FKShowIcon, with a `const FKPosition &`, or a pointer: 8+.
- tools/extab_order.json, the rule (2026-12-02): extabindex is always
  address order (reorder_extab derives it). extab is generation order; it
  differs from .text because the original was built with `-sym on`, which
  puts the functions of every other file (headers, included files) into
  that file's own .text after the .cpp's. Natural fix per unit: add
  "-sym on" to its extra_cflags, move the functions to the file they came
  from, delete the entry (docs/thread_tips.md, last bullet). Landed:
  clFloatCntSchedule, KartChoiceFinish, clCSPartsPedal, anon_801FE3BC,
  anon_801FC1E0_nm1, CardCreditFlow, clCSResultGP, RaceHudResultTA,
  fn_801F0CBC, RacePopups, DbgMenu, FlowCardCheck, clRecDisp, ItemBanner,
  RankPanel_80144430, clFlowBtPlease, cLNormal3DWrap. Generation order facts: inline virtuals named
  by a vtable at parse time come first (`Destroy() { delete this; }` in the
  class body); an inline function first referenced while generating an
  export comes right after that export; a non-inline function defined in a
  header is generated where the header is parsed (non-deferred) or in
  reverse definition order (deferred). More facts (2026-12-02):
  a class with no key function (all virtuals inline, implicit dtor) gets
  its vtable where its constructor first uses it, and the inline virtuals
  are generated right after that constructor in slot order (clFlowBtPlease
  clPlayerPlate); an implicit destructor goes to the .text of the file that
  is current when it is generated (the file of the last function generated
  before it), not the .cpp's; template class members (VHolder,
  clNodeManager, vector/auto_ptr stand-ins) need no specialization or
  explicit instantiation, the plain in-class inline template under -sym on
  gives the original place; mwld fails with "internal linker error
  ELF_gen.c 819" when the first extab entry belongs to a dead-stripped
  function. Open:
  - HudFlow, HudResultFlow, HudAlternate: Destroy in the class body gives
    the extab order, but the destructor thunk (generated after every
    function, in the file that is current then) lands in the .cpp's .text;
    the target has it after Destroy in the header's. Checked: a header
    function generated after the last .cpp function does pull the thunk
    into that header's .text, so the target's last generated function was
    from a header (nothing with an extab).
  - teSingleton, solved where the constructor is out of line (clLineManager,
    ShadowAreaMgr, 12-02): include game/types/teSingleton.h (inline virtual
    destructor, `static T *ms_instance` renamed to the unit's instance
    symbol) and build with -sym on. The base destructor is then generated
    right after the constructor (its cleanup names it) and its text goes to
    the header's .text after the unit's own, as in the target. Extab entries
    of weak copies that the link drops (a kept copy in an earlier unit, e.g.
    ~ScopedTimer, ~Vec3f) end up last by themselves, so they need no order
    entry. Still open: clGame (the base text must precede
    KartDriverArray_StaticCtor, which -sym on puts after it), RankLog (inline constructor in GetOrCreate),
    clItemBoxManager. (clPlaneHitManager, clDrawManager and
    TransitionEffect solved 12-02, docs/notes/rtti_classes.md.)
  - TornadoItem and TornadoFlight (12-02): all six callbacks now emit their
    own exception entries. Their natural order matches the target.
  - clTimeupDisp: solved 12-02 (the key destructor defined in an included
    .inc file of its own, docs/notes/rtti_classes.md).
  - STLContainer (12-02, text_order): under -sym on the main file's .text
    is always the first section, whatever is generated first. With
    <exception>+<stdexcept> in one header, the logic_error message holder
    in its own header (its weak dtor is generated early and would create
    the <stdexcept> section first) and the _RefCountedPtr members in a third
    header included after RefCountedStringUser, extab and .text match except
    that the two what()s come out logic_error's first (the end-of-unit
    vtable flush order). Naming exception::what earlier (devirtualised call
    `(new std::exception)->what()`) fixes .text but allocates the
    "exception" literal before the RTTI names (.rodata differs);
    `#pragma dont_inline` leaks into every later inline function. Changing
    which vtable the stand-in references first, throw vs new/delete, and
    out-of-class what() definitions do not change the flush order. Open.
  - Without -sym on, an inline defined after its last user did not move the
    FadeTrack constructor in csSceneCoinMilage (deferred); the header +
    -sym on route did (landed 12-02, as did clFlowGpPlease).
  - clGame (12-02): KartDriverArray_StaticCtor is a real __sinit (a global
    `struct KartDriverArray { char data[0x5E00]; KartDriverArray();
    ~KartDriverArray(); }` with -sym on; renames __sinit_clGame_c,
    __ct__/__dt__15KartDriverArrayFv, `ms_instance__20teSingleton<6clGame>`
    -> lbl_806D12DC). Everything matches except that the teSingleton base
    destructor must be generated last (after EnsureSingleton; the __sinit
    then follows it). Ours flushes it after the constructor whenever its
    inline definition is seen before ~clGame. Defined (inline, out of the
    class) anywhere after ~clGame it is generated last and the text order
    is right, but ~clGame then calls it instead of inlining it (8 bytes
    short); `#pragma auto_inline on` around ~clGame does not inline a base
    destructor; an explicit specialization behaves like the in-class
    definition. Open: how the original had it inlined into ~clGame yet
    generated at the end.
  - clGame (12-02, later): the target's extab has the base destructor
    before RaceContext_EnsureSingleton, its .text after it. With -sym on and
    the specialization in an included file of its own, placed after
    EnsureSingleton in the source, the extab order is right with no
    extab_order entry. But the __sinit (KartDriverArray_StaticCtor, real or
    hand-written) then goes to the main file's section, before the base
    destructor: like the Hud* thunks, it follows the last generated
    function, so the original's last generated function was a leaf or
    dropped one from the base destructor's file. Open.
  - EffectSpeedAction_SpeedScale_Dtor: solved 12-02 (n3) without moving a
    key function: the Reset methods stay ordinary; an included file between
    them holds the inline mue holder destructor (flushed after the
    SpeedInitOwner constructor) and the ordinary scale holder destructor
    (generated between the Resets); -sym on.
  - teSingleton units (RankLog): the target generates the
    base dtor right after ~T, ours after the export whose inlined
    constructor's cleanup names it. clDrawManager and TransitionEffect were
    solved (12-02) with
    an ordinary out-of-line constructor placed so that it is generated right
    before the place (inlined into GetOrCreate, dead-stripped at link; its
    cleanup flushes the inline base dtor): docs/notes/rtti_classes.md. The
    same trick should work where the inline is generated too late, provided
    the unit inlines non-inline functions (`auto`); RankLog is `noauto`.
  - Flush rule (12-02, clPlaneHitManager): a function leaves the inline
    functions it calls without inlining (dont_inline) and the destructors
    its cleanups name pending; they are generated right after it in reverse
    order of reference, each flushing its own the same way. So an
    `inline` definition in the main file can explain a main-.text function
    that is generated earlier than its source position says.
    Exception (12-02, clGame): an inline whose definition comes after the
    function that names it is not flushed; it is generated at the very end
    of the unit (and the __sinit/thunks then follow it), but it can no
    longer be inlined into anything defined before it. clGame and
    RaceHud_80147470_tail both need "inlined into the destructor, yet
    generated last"; neither is reproduced yet.
  - RankLog: solved 12-02 with -sym on and two included files (the base
    destructor, the title checks); docs/notes/rtti_classes.md. The same
    "non-inline definition in an included file of its own" works whenever
    a function's extab (generation) position and its .text position
    disagree and its .text comes after the main file's (clTimeupDisp,
    NamCamFlow's ~clMnTaskManager).
  - clItemBoxManager: the merged `_p5` text is not in a shape to try the
    header rules yet (two weak copies of the list dtors, ~teSingleton last).
    Solved 12-22: std::list members, a constructor that is not inline, plain
    `-inline deferred -sym on` under the default compiler; no order entry.
  - anon_801FEBD8: solved 12-02 (n3): plain VHolder template for every
    holder but CcScene/CcLObjList, whose destructors are defined in an
    included file between clMnBackTask::Draw and ~clMnHandleFont; -sym on.
  - RaceHud_80147470_tail: solved 12-02 (n3) with -sym on and two included
    files: `Delete` (non-inline, generated first) with an inline HText
    constructor (flushed after the HudResSet constructor), and the inline
    HudResHolder destructor with a non-inline ~PtrHolder in the deferred
    region. `-inline deferred` for the whole unit gives the same functions
    but moves the class name strings behind the model names in .rodata
    (deferred units emit the RTTI names last). After moving definitions,
    `python3 tools/extab_renumber.py <src> --write` (its @N renames had
    shifted onto float literals).
  - WarpZoneVector_Insert: solved 12-02 (n3): the fill/copy helpers inline
    in one included file, the assignment stub inline in a second, -sym on.
  - anon_80216568_misc: solved 12-02 (n3): each Finish non-inline in an
    included file of its own (clCpopSuccess's placed right before
    ~TextRow, generated second), -sym on. FlowDispatcher_ScopedTimer
    and MemoryManager_TimedFree (12-02): the ~ScopedTimer opword shims are
    gone (one-expression form matches).
  - kartmove/carobject (12-02, n3): no file split fits. Generation:
    UpdateSpeedCap, LookupFromProgress, fn_8019F1C4, LookupFromSpeed,
    fn_8019F3C0, EA08, EC18, EA8C, ~CarObject, Init, ~CarTrivial; .text:
    ~CarObject, Init, E9C0, EA08, EA8C, ~CarTrivial, EB9C, EC18, then the
    SpeedCurve group. Splitting the .text into runs that rise in generation
    order needs six sections whose creation order (by first generated
    function) is not their .text order, so one of the rules is incomplete
    here (deferred or not).
  - tools/extab_runs.py SRC (12-02, n3) splits the target .text into runs
    rising in generation rank and says whether the runs fit the -sym on
    model (sections after the main file's in order of first generation).
    Fits: SpriteHandle (main; ~ProfTimer first plus the LList helpers;
    the __sinit alone), JointTracks, HudFlow, anon_801FEBD8. Does not fit:
    carobject, clFlowCard (only __dt__Q210nsMenuUtil12clStringNodeFv is out of place), Scene_8014E0C4
    (__dt__Q216clCSSceneAttract15clTaskInterfaceFv before CardBrowseList_ctor's run), resultscene, clItemBoxManager.
  - clFlowCard (12-02, lane 2): the target extab order is a depth-first
    walk from the four clFlowCard methods: Draw (0) is followed by the step
    Draws it calls, in reverse call order (CardEntry 1, CardBuy 2,
    NameEntry::Draw 3 with DrawKeys 4, CoinWait 5, CardRead 6), Update (7) by
    NameEntry::Update and its callees, the NameEntry ctor with ~KeyBoard /
    ~KeyboardGroups from its cleanup, ~CoinWait, the CoinWait, CardEntry and
    CardBuy steps, the ctors, ~CardRead and the CardRead steps; then
    ~clFlowCard (54), the ctor (55) with CardRead's ctor and ~Own<SpritePair>,
    ~clStringNode and clStringNode::Draw (58, 59), KeyLabel_ShowList/58C (60, 61)
    and the vector<KeyGroup> template functions. The .text runs are one per
    step class, so each step class was its own header under -sym on (the
    target's string pool even holds "name_entry.hpp"), with the step functions
    inline and generated out of line on first use. Tested with GC/2.6:
    `-inline deferred` inlines every small step regardless of
    inline_max_size, so the original was not deferred. With `-inline noauto
    -sym on` the steps moved into include/game/clFlowCard/*.hpp (callers
    before callees, `extern "C" inline`) and `#pragma inline_max_size(48)`,
    the extab order comes out as above except CardBuy_Finish and CardRead_Finish
    (inlined; they must be defined after all their callers) and the Own<>
    specializations (non-inline, so generated first; they must be inline).
    But about 30 functions then differ (regalloc in KeyLabel_MakeResCtrl, NameEntry
    Update/Commit, the ctors), so the deferred-built code needs rework under
    the non-deferred model. Not landed; the split script was
    items.py/gen.py-style (cut the file into top-level items by brace depth,
    move each step class's items into its header in address order).
    Later the same day: any `#pragma inline_max_size` (even placed just
    before the clFlowCard methods, since header functions are compiled when
    first generated) changes KeyLabel_MakeResCtrl and others; without it they match
    but the steps inline into Draw/Update. A small test shows inline virtuals
    of a class whose vtable is emitted by a later non-inline function are
    generated in reverse slot order (Draw, Update, ~: the target's 0, 7,
    54), and a callee defined after its inline caller is never inlined but
    still generated depth-first when the caller is. So the likely layout:
    clFlowCard's methods inline (vtable-driven), the step classes declared
    before them but their member functions defined after them, in the step
    headers. ~CardRead (0x98) and the other small direct callees must not
    inline into Update, which this layout gives without any size pragma.
    Follow-up mocks: with a non-inline ctor defined last the extab order is
    ct, ~, Update, Draw (wrong); with non-inline Draw, Update, ~, ctor
    defined in that order under `-inline noauto` the order is right
    (Draw, Update, ~, and the ctor last in .text). `#pragma dont_inline on`
    gives depth-first generation close to the target but un-inlines helpers
    the original inlines (every function drops to 30-90 %), so it is not the
    answer. `-inline deferred` generates in reverse definition order. Left
    for a later attempt: steps as inline header functions that are too big
    to inline under the default size, without any pragma.
    Original unit (12-22, n3): clFlowCard.cpp as split, 0x801BA9A0..
    0x801C1F88. Its .sdata2 pool is 0x806D9988..0x806D9AF0 (now in
    autodata/sdata2_806D9960.c): it starts on an 8-byte boundary right
    after clFlowEntry's (which holds 1.0f again), never repeats a constant
    (lbl_806D9AB4 is the empty string, not 0.0f), and only clFlowCard reads
    it; clFlowClass's starts at 0x806D9AF0. The unit now also owns its
    .sbss 0x806D1860..0x806D1878 (the four KanaMarkTables_Init pointers and
    CardEntry's `quote` static with its guard; nothing else reads them).
    The only file name in its data is "name_entry.hpp" (NameCheck).
    Lead for the order work: the pool lists KanaMarkTables_Init's
    constants (the __sinit, last in .text) first, then CardEntry_ctor's
    float pairs, then the step Draws, which is generation order run
    backwards from the end of the file, as -inline deferred would give.
    Checked the same day: that lead is weak. The sinit's and CardEntry_ctor's
    entries are named const objects (emitted at parse time), and the float
    literals after them follow the extab order, which both build models give.
    What does reproduce the extab pattern (a function followed by the
    uninlined functions it calls, last call first, depth first) is deferred
    on-demand generation of `inline` functions that are not inlined: with
    the four step Draws marked `extern "C" inline` and `#pragma
    inline_depth(1)` placed just before clFlowCard::Draw, Draw is 0xE8 and
    CardEntry/CardBuy/CoinWait/CardRead_Draw come out weak at exactly the
    target sizes, generated right after Draw. Under -inline deferred,
    dont_inline (around caller or callee) and inline_max_size(16) do not
    stop the inlining; inline_depth does, per caller (CardEntry_Draw stays
    out of line up to depth 4, the others only at 1). A global
    inline_depth(1) changes 116 functions, depth 3 still 36, so the original
    either nested its steps' helpers more deeply than this source or set
    the depth per region. Not landed (pragmas would be new fakematch
    marks, and the weak copies need -sym on sections to land in .text order).
  - auto_ONKARTHIT_block.c (12-02, n3): fits the -sym on model with six
    files: the KartItem/CarObject main run; the ItemEffect dispatchers and
    ItemEffectDesc_OnApply_* (from CarObject_HandleItemEffect, generated
    first); ItemEffect_TryStartByCategory..Projectile with the
    CarObjectManager sweep/dtor; ~(dtor_80052200)+Bitset_Init; the StlList
    helpers; the fourteen holder destructors. Too big to split blind; also
    holds the text_order entry.
    Tried (12-02, lane 2): -sym on with the code cut into five included
    files at the run boundaries (itemeffect, trystart, bitset in two parts
    with part 2 last so the clCarObject thunks follow Bitset_MaxSize,
    stllist, holders) and teSingleton in its own included file: .text
    order then matches except the weak ~teSingleton<clCollPlayer>
    (dtor_80052744), whose section is created when CarObject_Init flushes
    it, i.e. before the B..E sections. Moving CarObject_Init and the rest of
    the main run after the stllist include fixes the order but changes code:
    CarObject_HandleItemEffect stops inlining the getters/cancel helpers
    defined in that block and Init grows. The target generation order
    (HandleItemEffect first, yet inlining functions generated much later)
    points to -inline deferred with the main functions written in reverse,
    not to plain -sym on. Also 11 manual extab entries keep the extab_order
    entry regardless. Not landed.
    Original unit (12-22, n3): car.cpp. The .sdata2 pool
    0x806D26E0..0x806D27F8 has no repeated constant and holds the string
    "car.cpp" (lbl_806D27DC, the file name passed to the debug new), so it
    is one unit's pool. ItemUse_Gateway.c (0x8004A0A4) reads 0.1f from it
    (lbl_806D26E8), so it is the same unit, and CarObject_Head.c
    (0x80049F3C) sits right before it in .text, extab and .sdata; both are
    now joined at the top of auto_ONKARTHIT_block.c (as C, with small
    CarObject/KartDriver/ItemEffectBus views: KartDriver.h and
    ItemEffectBusPrivate.h declare struct tags that clash, in a C part,
    with the classes the C++ part defines). ItemStateGuard.cpp after it
    uses no pool constant and stays separate. The file keeps its name
    until the order work above settles how the unit is built.
  - Scene_8014E0C4 (12-02, lane 2): without its text_order entry the
    deferred build puts the C++ member block 0x80152930..0x801576EC (names
    bridged by extab_user_renames) after fn_801578C8, every pair swapped
    (0x80152968 before 0x80152930 and so on), and 0x801577C4..0x8015781C
    and __dt__Q216clCSSceneAttract15clTaskInterfaceFv early; -sym on alone changes nothing. Needs the
    clCSSceneAttract task classes laid out as classes (vtable-first
    generation) before the order can come out by itself. Not landed.
    Second try (12-02, lane 2, claim #7637), with -sym on: declaring each
    page class's virtuals as Release, ~X, Update, IsDone, Draw (any order
    keeps the vtable) fixes all the swapped pairs with no data change;
    deferred generates a keyless class's members in declaration order.
    Making SprScene::Draw inline puts 0x80154FB0/dtor_8015535C right but
    the weak copies shrink the DOL by 0x760 (duplicates in other units).
    Still wrong: ObjListSetFull_Destroy (ObjListSetFull deleting dtor) must follow the
    clCSPartsSales dtor (inline -> inlined, dont_inline ignored, a real
    ~ObjListSetFull -> inlined); clCSPartsKart dtor 0x8015571C comes
    before Respond 0x801556A0; the clTaskInterface members come out
    dtor first (target Draw, IsDone, Update, dtor, Release), probably
    because EH actions in __ct__16clCSSceneAttractFiPv need the dtor early. Likely needs the
    std::list-like classes (dtor_801578C8/80157850, CardBrowseList_ctor, erase in
    SceneList_80157EA8.cpp) and ObjListSetFull as real classes. Reverted.
    Original unit (12-22, n3): clCSSceneAttract.cpp (the unit's name now)
    plus SceneLists.cpp, 0x80157940..0x80157EA8. Every caller of the ten
    std::list helpers there is in clCSSceneAttract, their extab follows it
    with no gap, and they have no data of their own: they are the list
    template instances the compiler wrote after the unit's own code (the
    -sym on header section). Joined at the end of the file; the helpers keep
    their real signatures (ListPos by value) and the attract callers reach
    the ones that clash with their ABI views through function-pointer casts,
    as SetSubList_EraseRange's caller already did (an ABI-view definition
    of EraseRange schedules the first load differently: a by-value iterator
    cannot alias the register saves, a pointer can). The unit takes
    SceneLists' extab padding 0x0255 (the attract entries have no padding
    slot). The text_order and extab_order entries stay and gained the ten
    helpers; the order work above is unchanged.
  - STLContainer (12-02, lane 2): -sym on with the MSL classes in an
    included file and the _RefCountedPtr members included again after
    RefCountedStringUser (so they are called, not inlined, and come out as
    SharedPtr_Init/dtor_80038E30) gives the target extab and .text except
    one pair: logic_error::what is generated before exception::what.
    Defining both what() out of line at the end fixes .text but makes
    what() the key function, so the vtables, RTTI records and name strings
    move; inline out-of-class definitions change nothing. text_order stays.
  - SpriteHandle (12-02, n3): now -sym on with the list/timer helpers in
    src/game/SpriteHandle_lists.inc (included at four generation slots;
    one file, one section) and the __sinit in SpriteHandle_sinit.inc;
    .text order comes out by itself, ReleaseResource/PreloadResource lost
    their manual extab. DONE 12-04: after the merge with
    SpriteHandlePool.c (one AccumTimer class, defined in the .inc and
    included before its first user) CreateEx builds with exceptions on, the
    manual extab and the extab_order entry are gone.
  - CardTaskManager_RenderOverlay: DONE (12-02, lane 2). The data split
    data_803FE480.c is folded back, the extab_order entry and the
    PrintClassNames fakematch are gone. Layout that gives it: one header per
    task class under include/game/nsWakeup/, states inline in the class body
    in .text order, virtuals declared in the body in .text order and defined
    `inline` after it, `_New` inline and pulled in by the factory table;
    clInterface's virtuals `inline` in the .cpp (a non-inline one makes it
    the key function and its RTTI name string comes out first);
    `-inline deferred,auto -sym on`. Rules seen on the way: in-body inline
    members' PMF constants are created in reverse body order, out-of-class
    ones at their definition; an inline helper's constant is shared by every
    caller; inline virtuals defined out of class flush in their in-body
    declaration order.
  - resultscene_nm1 (12-02, n3): fits deferred + -sym on with
    clCSPartsGetTitle::Finish (inline, generated first through the vtable)
    and the ChoicePanel functions (ChoicePanel_Draw..ChoicePanel_ctor, its
    destructor ChoicePanel_dtor) in one file, the two ResultBuf destructors in a
    second; the ChoicePanel functions would have to be generated out of
    line after their first user (PGT::Draw / Update) although they are
    called directly. Tried (12-02): the ChoicePanel functions and
    Finish `inline` in one included file, the ResultBuf destructors inline
    in a second, -sym on: the whole extab order comes out except that
    ChoicePanel_Draw (into clCSPartsGetTitle::Draw) and ~ChoicePanel (into
    ~clCSPartsGetTitle) get inlined, even when defined after their users.
    `#pragma inline_max_size(N)` keeps both out of line for N up to ~350
    but then RSDetail_SetPos (and below 300 RSDetail_Layout) is called out
    of line too. Open: what kept just those two out of line.
    Solved 12-22: the functions are in
    `include/game/resultscene_gettitle_panel.h`, the unit has -sym on and no
    order entry; the two stay out of line through a marked
    `inline_max_size(360)` (see docs/thread_tips.md, "Inline size limit").
    Later 12-22: the knob and its mark are gone. The panel's two lists are
    `std::vector<Sprite *>` / `std::vector<ResultPopupText *>` from the MSL
    headers; with them every function has the target size under the default
    inline limit (docs/thread_tips.md, "Real std::vector removes the inline
    size knob").
  - KartMovement.cpp and clFlowCard.cpp (12-22): both orders are header
    inline functions generated behind their first user, last named first;
    what keeps those functions out of line is open. See docs/thread_tips.md,
    "Out-of-line header functions come last-named-first".
  - StrPcb_Lifetime_nm1: ~StrPcbBuffer inline in the shared header puts a
    weak copy in StrPcb_Lifetime.cpp first (needs the TUs merged).
  - FlowCardCheck: ~clFlowCCInterface in the class body is generated last;
    the target has it after clFlowCardCheck::Update.
  - A target that generates an inline virtual first (extab first, .text in
    a header's section) can be a unit built with `-inline deferred` whose
    flags lack it: LogoAnim needed `-inline deferred` plus its definitions
    in reverse address order (e30f8ab5c). GC/1.3.2 also clones header .text
    under -sym on. Candidates: PreviewModel (~clCSModelInterface first),
    CreditMgr, HeapStats and StrPcb_Lifetime_nm1 were
    header definitions under -sym on (12-02).
  - JointTracks: `virtual ~clMapAnimBase() {}` in the class gives the
    target order (it comes right after the dead-stripped static AddAnimated,
    the first user of the vtable), but then the first extab entry is
    AddAnimated's and mwld 1.3.2 stops with ELF_gen.c 819 (2.6 the same, 2.7
    ELF_linker.c 8993, 3.0a5.2 crashes). `static inline` AddAnimated moves
    the dtor after MapAnim_AddInstances. (12-02, n3) The target's late .text run is
    all clMapAnim.h: ~clMapAnimBase (generated first), then the header-only
    clMapAnimHSD's ~ and Update (generated last), so the in-class
    ~clMapAnimBase is right and the original also emitted the inlined
    AddAnimated out of line before it (stripped at link). Tried (12-02):
    reorder_extab moving the entries of unreferenced local functions
    (AddAnimated, AddTracks) last still hits ELF_gen.c 819, because the
    weak ~ChildVector copy (dropped too, kept elsewhere) stays in the
    middle; the old entry had all three last. mwld 1.3.2 seems to need every
    dropped entry after the kept ones, and which weak copies get dropped is
    not visible in the object. Reverted.
    (12-04, lane 3) Two more tries, both reverted. (a) ~clMapAnimBase as
    an ordinary definition in an .inc included at the END of the file, with
    -sym on and no order entry: links, extab and .text come out in the
    target order, but the three vtables (.data) and RTTI (.sdata) come out
    reversed (Base, HSD, clMapAnim; target clMapAnim, HSD, Base): a vtable
    is emitted when its key function is generated, so the target's Base
    vtable being last means ~clMapAnimBase had no key function, i.e. the
    in-class inline model is right. (b) In-class ~clMapAnimBase plus a
    non-static `inline` AddAnimated: AddAnimated is no longer emitted,
    .data/.sdata match, extab order is AddInstances, ~ChildVector (weak,
    not in the target), ~clMapAnimBase, AddTracks (dropped), ...; mwld
    still stops with ELF_gen.c 819 although the first entry is kept, so
    819 is about dropped entries before kept ones in general. Next idea:
    find why our build emits an out-of-line ~ChildVector (the target has
    none in this unit's extab) and keep AddTracks from being emitted.
    (12-22, lane 1) The original unit is imamura/MapAnim.cpp (its own
    DebugPrintf strings say so). TaskBuckets.cpp (clMapAnimManager::Update
    and the group walkers, which dynamic_cast to clMapAnim) was its front
    and is joined (b8c46c5de); TaskBucket_Init.c (end of .text, no extab)
    is probably the TaskBucket default constructor that __construct_array
    gets, left separate. With the join the first four extab entries are
    kept ones, and then the in-class ~clMapAnimBase with AddTracks /
    AddAnimated `static inline` and no order entry LINKS without -sym on
    (extab then differs in one action: AddInstances' new-clMapAnim cleanup
    names ~ChildVector where the target names ~clMapAnimBase, and
    ~clMapAnimBase lands at the start of .text). With -sym on (needed for
    the header .text run) ELF_gen.c 819 is back: the weak ~ChildVector copy
    is still generated after AddInstances and dropped. So the remaining
    question is why the original's inline clMapAnim constructor needed no
    ChildVector cleanup. Giving ChildVector / ChildVectorData a constructor
    fixes that action but generates out-of-line ~ChildVector,
    ~ChildVectorBase (and ~ChildVectorData) instead. Probably the real type
    is std::vector<MatrixChild *> (three layers) and the MSL vector
    constructor's exception handling is what is missing.
    SOLVED (12-22, n3): the child list and the 32 buckets are real
    `std::vector`s; every function and the extab order then come out as in
    the target with no order entry, TaskBucket_Init.c (the vector's default
    constructor) and the autodata "pool tail" (the strings of the
    vector's insert) are part of the unit. ELF_gen.c 819 was never about
    dropped entries: MWLD refuses an extabindex that is not in address
    order, and the compiler writes it in generation order, where the
    header-section ~clMapAnimBase sits between main-file functions.
    tools/reorder_extab.py now puts the index of an undeclared unit in
    address order (extab untouched). docs/thread_tips.md, "ELF_gen.c 819
    is an unsorted extabindex".
  - StrPcb_Lifetime_nm1: SOLVED (12-02) with ~StrPcbBuffer defined in a
    header included after StrPcb_Shutdown and -sym on. Same for
    clFlowCourse (fn_801D1684). A function whose extab entry is earlier than
    its .text position is usually a header definition under -sym on.
  - resultscene.cpp (12-02): ~SpriteHolder is referenced by other units
    (clFlowCard, clFlowBtPlease), so it is a header function whose kept
    copy is this one. ~clTaskInterface in a header that includes the
    ~SpriteHolder header after it, with v14/v0C/v10 defined after the
    include, all at the end of the file with -sym on, gives the target
    extab and .text exactly. But then the clTaskInterface vtable is emitted
    first (the key function is generated second); the target has it last in
    .data and its name after clStaffrollTask, as when ~clTaskInterface is
    generated last. `inline` members drop the key function but flush
    ~clTaskInterface after the clStaffrollTask ctor. Unsolved.
  - HudFlow, HudResultFlow, HudAlternate: solved 12-22 (Destroy in the class
    body, -sym on, and a stripped global function generated last; see
    include/game/types/StrippedHeaderFunction.h). The 12-02 notes below and
    above tested a static function, which MWLD keeps.
  - HudFlow, HudResultFlow, HudAlternate (12-02): Destroy (`delete this`)
    is generated first and its .text is the last but the destructor thunk.
    Destroy as an inline virtual in the class (or out of line in a header
    included last) with -sym on gives the extab order and puts its .text
    after the file's, but the @8@ destructor thunk stays in the main
    section, before Destroy (target: after it). Making Destroy the key
    function (declared before the destructor, out of line in a header)
    does not move the thunk either: thunks are emitted at the end, in the
    main file's section.
  - Hud* thunk (12-02, more): with Destroy in the class body and -sym on,
    a header function generated after every .cpp function does move the
    thunk right after Destroy (tested with an unused function in a header
    included first: extab and .text order then match), but mwld keeps that
    function (static or global, it sits in the thunk's section), so the
    DOL grows. The original's last function must have been one the link
    drops (a weak inline kept in another unit?).
  - PreviewModel (12-02): ~clCSModelInterface must stay inline in the
    class (out of line, KartPreview loses 8 bytes: its derived dtor inlines
    the empty base). With Draw in a header included first it is flushed
    after ~PreviewList; with -inline deferred and every definition reversed
    it comes after the clCSModel ctor. The target generates it first.
  - Rules checked on a toy TU (12-02, every GC version 1.0..3.0a5.2):
    under -sym on each other file gets its own .text section, placed after
    the main file's, in the order the sections are created, and a section
    is created when the first function of that file is generated (not when
    the file is included or an inline is parsed). -inline deferred reverses
    every definition, header ones included. So a unit whose .text groups
    functions by class while its extab interleaves them (CardTaskManager:
    Welcome, WaitInput, PrintJob/PrinterChecker, CameraChecker, TexMgr
    groups, each in extab order) fits one header per group, but the
    definitions interleave across the groups, so plain includes cannot give
    it; inline functions flushed after their users may.
  - carobject (12-02): the target .text has the vector math before the
    SpeedCurve functions while the SpeedCurve ones are generated first, and
    fn_8019EA8C after fn_8019EC18; no section layout fits both, so not
    header definitions alone.
  - NamCamFlow (12-02): beyond the first four holder destructors (generated
    before everything, .text after NamCamImage_Draw), ScaleHolder's comes after
    NamCam_TickCountdown and ListHolder's and fn_801F4C7C after __ct__11clEzNamCam2Fii: pending
    inlines flushed after their users, so the holder dtors were inline.
    Checked: `inline` on the six holder dtors (in the .cpp) gives exactly
    those two places, but the first four then follow the clEzNamCam2 ctor
    (__ct__11clEzNamCam2Fii) instead of leading, and for .text they would have to be
    in one header. The target .text also puts ~clMnTaskManager (4BA0) and
    ~clYTaskManager (4C7C) with KillAll/Find/Add after the holders, and
    Finish (4E78) last.
    Closer (12-02): the six holder dtors `inline` in a header and the four
    dead ctors (NamCamImage, NamCamBuffers, NamCamCapture,
    clNamcamMenuInterface) moved to the end of the file, so they are
    generated first and flush the holders: the first four holders then lead
    as in the target, ScaleHolder/ListHolder land right. With
    ~clMnTaskManager out of line in a header included before ~clEzNamCam2
    and the clYTaskManager members in their own header, everything matches
    except ~clYTaskManager (4C7C): ours is generated right after
    ~clEzNamCam2, before ~clMnTaskManager (the clYTaskManager table's
    inline virtuals come out ahead of the function that first stores it);
    the target has it after the clEzNamCam2 ctor and ListHolder's dtor.
    Inline ~clMnTaskManager drops it from the unit (the clMnTaskManager key
    function Update is in clMnPopup.cpp).
  - resultscene_nm1 (12-02), nearly: the target is the .cpp (clCSPartsGetTitle,
    clCSSceneGetTitle, has_title_changed) plus two headers whose functions
    are inline and flushed after their users. Moving lines 6..446 into two
    headers (ResultBuf1/2 dtors inline; Finish, ChoicePanel_Draw..ChoicePanel_ctor,
    the ChoicePanel ctor and dtor inline, wrapped in push/dont_inline
    on/pop) and -sym on gives the target extab and .text for everything
    except ChoicePanel_Draw and ~ChoicePanel: our compiler inlines them into
    clCSPartsGetTitle::Draw and ~clCSPartsGetTitle (the target calls them,
    and generates them right after those callers). dont_inline around the
    callers does not stop deferred inlining; `#pragma inline_max_size(N)`
    stops it but also shrinks Update (0x740 instead of 0x9B0) for every N.
  - CourseMarker (12-02): clMapEffectParts in a header with Unk14 out of
    line there (the key function) and -sym on gives the target .text with
    no text_order entry (Unk14, ~, Update, Draw after the .cpp), but the
    base table then comes after clDKBirdB's in .data (target: before), with
    or without the dynamic_cast probe, and the base dtor is still generated
    last (target: first). Inline virtuals of a class are generated at the
    end in every version 1.2.5n..3.0a5.2.
  - clCSSceneAccoladeTA: the target generates each CoinContinue member
    right after its first caller (out of line, in a header's .text). Inline
    members give that place for Update and the ctor, but Draw, the dtor and
    Select get inlined (dont_inline around the class, a template, out-of-class
    template members: no change or end of file).
    SOLVED (12-23, n3): they were expanded because the panel functions
    they call were external here; with the panel's real inline bodies
    (game/ChoicePanelInline.h) their estimates pass the inline limit. No
    order entry. docs/thread_tips.md, "Why a header function is generated
    behind its user and not expanded".
  - NokoNoko / SuikaBall / CGameCoin: the coin class's inline virtuals are
    generated right after the matching virtual call (clCGameDK::Draw then
    Draw of the coin, Update, dtor); ours after the ctor in slot order.
  - .c units with hand-written .extab_user entries (FlowDispatcher, HeapStats,
    RivalRun, ...) keep their declarations.
- clItemBoxResponder_SpawnDebris pointer walk: `particles[i]` is 81 lines;
  a `BoxParticle *pp` stepped in the body or in the for header: 27 (one
  instruction longer).
- regalloc_patterns 133/134 applied to this half: PCBCheckProcess's header
  is now the bit-field view (landed, byte-identical) but the dead-def pragma
  still stays (4 lines: base/slot registers swapped; `base + i`, the
  global directly, a stepped `slot`: 4 or 5). fn_8018B31C already has the
  [6][12][2] shape: `lbl_80377C20[schedule]` in every spelling (cast index,
  `*(t + s)`, a row pointer) is 10 lines, the section base and the row
  offset swap registers (`add r6,r3,r4`).
- RankLog TitleCheck_BattleWinsMilestone non-const Int4 copy: the natural
  `int tbl[4] = {20, 15, 10, 5};` gives the function at 0 lines, but its
  anonymous initializer (@260) lands after RankLog_UpdatePerFrame's table
  instead of at 0x80326ACC. The tables around it in RankLog_rodata.inc are
  function-local in the original too: with all four moved into their
  functions (an initializer, two `static const` tables, a `Vec`
  initializer) the order and bytes match and the mark is gone (bdbdae2da).
- RankLog get_title_name_global: a `TitleStr(title)` inline like
  `NameStr` (it would explain the repeated range check) 80 lines and 2
  instructions short; `tbl[title].en`, `(&RankLog_titleEntries[title])->en`
  and the `(char *)tbl + off` form of the `type` read: 34 to 88.
- EnemyFace DrawTireVertices: `s->vx[i], s->vy[i], s->vz[i]` (or a
  `float (*)[4]` view, section 134) is 28 lines, only the vertex cursor and
  the uv cursor swap r4/r5; uv as an index, a `[4][2]` view, a static local
  table, a comma for header, z/y/x temporaries: 28 to 58.
- clFlowItem: the {row, col, item} triples are now
  `ItemSelectState::slots[3]` (0bcd568af, mark removed). RefillItem's
  `(int)g_characterId` stays: the plain read, or RefillItem through
  GridItem, is 116 lines in ItemSelect_FillRemainingSlots.
- CardSaveData_Parser Card_VerifyChecksum: the natural single loop
  `for (i = 0; i < 0x45; ++i) sum += *raw++;` with the two unroll pragmas
  removed has the target's shape (frontend 16x block, scalar tail) and
  differs only in raw/sum swapping r29/r30 (86 lines). Declaration and
  initialization order, `int`/`u8` sum, a `p` copy of raw, `raw[i]`,
  `&= 0xFF` as its own statement: 82 to 97. With either pragma alone:
  52/74 and other lengths.
- sprite/fn_801A1798 fn_801B4548: resolved with a shared RaceEntry and
  int32_t id (long under MWCC). The conversion to the voice helper's int
  parameter preserves the separate loads. The neighboring fn_801B1D5C takes
  one int targetId before the two participant voice branches, sharing its load.
  Both functions and the entire linked DOL match.
- CSSceneGetTitle ItemTrio_Init (holder cursor): `h->parts[i]` 42 lines (the
  cursor takes r31 instead of r28), all 120 declaration orders of
  scale/pos/rot/k/i 22 to 56, the tables indexed by `i` 40, a
  `Part3D **c = h->parts` stepped pointer 16 (right registers, offset 0
  instead of 4), a `part` local 44.
- amnet_setup_nm fn_8028D8CC: the word swap also matches as the
  byte-extract spelling `((v & 0xff) << 24) | ((v >> 8 & 0xff) << 16) |
  ((v >> 16 & 0xff) << 8) | (v >> 24)`, but not as BSWAP32 (12) or the
  shift-then-mask spelling (36); which spelling the original macro had is
  unknown, so the mark stays. ALIGN32 and every `(raw + 31)` rounding
  spelling: 2 lines (the `li r4,32` moves).
- clNormal3D_Exec: a natural form with plain helpers is 54 lines off (only
  register numbers); it and what was tried are in
  `docs/notes/clNormal3D_Exec-natural.md`.
- clsound SoundMgr_Play (queue cursor kept in the caller): with
  StopExistingVoice on its own local cursor and
  `SoundQueue_Push(SoundQueueEntry *queue, unsigned int id)` called as
  `SoundQueue_Push(SP_QUEUE, SP_SLOTS[i].id)`, the rest is one colouring
  difference: the queue address takes r7 instead of r3, so every volatile
  register in the Find/RemoveAt part shifts by one (74 to 80 lines). Push
  through `const unsigned int *`, a local queue in Push or in the caller,
  Find's three declaration orders, Find walking `q`, `q[i]`, an `itemId`
  local: 74 to 187.
- anon_80224ECC one-trip loop again, with 136 in mind: `DeleteSprite(spr)`,
  `if (spr != 0)`, `if (spr) delete spr; spr = 0;`, an unconditional
  `delete`: __dt__16clCSSceneGetRaceFv 46 to 48 lines, 2 instructions short (the 0 is not
  hoisted into r31). A `Sprite *spr[1]` array was considered and dropped:
  fn_8023F5B4's third argument is an enable flag, not a count.
  RESOLVED 12-02 (cb6231e52): the member IS `Sprite *spr[1]` and the
  destructor is `for (int i = 0; i < 1; i++) DeleteSprite(spr[i]);`, 100 %
  with no marker (rule `one-trip-loop-is-one-element-array`). The count does
  not have to appear anywhere else; clFlowRoulette's `(&sprite)[i]` loop is
  the same thing and can become an array the same way.
- Sixth round (n3 thread B, 12-02), not landed:
  FlowPanel_SetPos / FlowPanel_Open `FKTextPosition` (Y word copied before X). What
  the target shows: the temporary (0x58) and the by-value copy (0xb0) are
  both 8-byte objects (StackFrame.c `assign_locals_to_memory` places locals
  by size class, so 4-byte objects would sit in another region), the copy is
  two separate 4-byte load/store pairs, y first (`move_block` on 8 bytes
  always gives lwz, lwz, stw, stw), and `offset.y` is loaded before
  `offset.x`. The load order alone comes from float arguments of an inline
  (`Place(t, x + b.x, y + b.y)`: arguments are evaluated right to left).
  Tried, none gives the two word copies: two 4-byte struct parameters
  (right order, but 4-byte slots and unscheduled), a member-wise user copy
  constructor over 4-byte struct members (IRO forwards the floats, frame
  0xa0), an empty base with a user copy constructor (the implicit copy is
  still one 8-byte block), a user `operator=`, a `long long` copy (loads
  both words first), a union with a 64-bit member. Still needed: a natural
  construct that leaves two opaque 4-byte copies inside 8-byte objects.
  Terrain_RaycastWall `CoordinateAt` (LANDED, marker removed): the three
  field bases held in saved registers before the first triangle query come
  from the constructor, which is a loop over the two samples
  (`for (i = 0; i < 2; i++) { samples[i].x = x; ... }`); unrolled, its
  address expressions are shared with `samples[index].x = x` in Advance
  (rule `unrolled-init-loop-shares-field-bases`). Worth checking wherever
  a marker says an address is "held across a call".
  clItemBoxResponder_SpawnDebris byte cursor (LANDED, marker removed):
  `DebrisBurst *b = debris; ... b->particles[i]` already gives the target's
  single walking pointer; what was left was `mr rIV, rB` because the
  coalescer refuses a copy from a named local (mwtrace `named`). With the
  body in an inline taking the burst pointer the copy merges; the float
  locals then need the reverse declaration order (they are temps there).
  Rule `iv-base-pointer-must-be-inline-temp`.
  bitpack_init byte-offset walk: `self->schema[i]` gives the same
  instructions with other registers (bits r8, i r9, the induction variable
  in r4 where the target has r9, r10, r8). The target's variable is live
  across the four parameter stores, so it cannot take r4; a compiler-made
  induction variable is initialised in the loop preheader, after them.
  Moving `bits = 0; i = 0;` round the stores (7 placements, also `for (i =
  0; ...)`) changes nothing. Needs a variable the SOURCE initialises early.
  clDNStartDino SetEmberPosition volatile reference: with plain
  `ember->vel.x` the instructions are right and the colours differ (sx,
  sy, sz f2, f3, f4 and the velocity in f1; target f3, f2, f1 and f4): the
  velocity loads are expression temporaries coloured before `sz`. All 864
  declaration orders of half / s / p / v (every order inside s and v) were
  compiled out of tree: best 18 lines, the order of v never matters.
  RivalRun_RivalTactics lane reload (LANDED, marker removed):
  `RivalRun_SetLane` takes the follower as `void *` and converts it. The
  converted pointer is a copy, so the inline's `f->lane` is not merged with
  the caller's earlier read and the target's second `lwz` appears with
  the plain call `RivalRun_SetLane(f, 1)`. Rule
  `reload-is-inline-with-converted-pointer`; first thing to try on every
  marker that uses a volatile read or a byte-offset access only to get a
  repeated load. Side effect to expect: the unit's `@N` names shift
  (tools/extab_user_renames.json), main.dol fails with identical sections
  until they are renumbered.
  clCSScenePlayDemo DemoRace_Init volatile character read (LANDED, marker
  removed): the sequence is a local (`int sequence = VSMode_Seed...(0,
  demoEntries[index].character, 5); RaceSlot_InitSlot(sequence, 0,
  demoEntries[index].character, 1, 0);`). Nested, the right-to-left
  argument order puts the slot argument's load before the inner call.
  Rule `nested-call-arg-order-needs-result-local`.
  NokoNokoChallenge_CalcResultText, both markers (LANDED, removed): the
  cup test is `CupIndexAt(&g_cupId)`, an inline that takes the cup's
  address untyped. That one change gives the reload of g_cupId after the
  test (no `volatile` on the extern) and the index in a second register
  with both arms kept (no `idx = cup; idx--`). A `const int *` parameter
  does not (9 lines); rule `reload-is-inline-with-converted-pointer`.
  fn_80105CC4 `kind++; kind--`: only the order of `extsb r29` (kind) and
  `clrlwi r28` (sub) in the loop preheader differs without it. A
  `signed char` parameter is wrong (the target subtracts 3 from the raw
  register and re-extends at each later test). No locals, either
  declaration order, split declaration and assignment, `sub` declared in
  the loop or in the `if`, `sub = kind - 3`: 6 to 44 lines.
  PlayerData_ReadCardVersion / Card_VerifyChecksum 16-byte checksum groups: a plain
  `for (i = 0; i < 0x45; i++) sum += *raw++;` (also indexed, while, do,
  counting down, count in a local, in an inline parameter, as sizeof) is
  unrolled by IRO with a factor that depends on `opt_unroll_count` but is
  never 16 for 69 iterations (count 11..16 gives 6 x 11 + 3, 17..22 gives
  4 x 17 + 1, 8 gives 8 x 8 + 5). The target's 4 x 16 + 5 with the
  remainder count computed at run time (`subfic r0, r4, 69`) therefore does
  not come from a constant 69-trip loop under any unroll setting; the
  written 16-step loop plus remainder may be close to the original.
- Seventh round (n3 thread B, 12-02):
  - LANDED: `clNormal3D_SetScale(self, float frame, source, x, y, z)` is now
    the one prototype in all 56 files (definition in Normal3DScale.c). The
    four calls that pass a real source object (KartPreview, clCSOrgKartModel)
    only match with the frame first (regalloc_patterns 74); every other
    caller passes 0 and compiles the same either way, so the int-first form
    was never evidence. The `#ifdef __MWERKS__` shims are gone. Lesson: a C
    linkage prototype's int/float interleaving is free until one caller
    passes a non-constant int; check ALL callers before calling a float-first
    declaration a fakematch.
  - LANDED: clFlow ctor. The seven `s = arr[n]; s->SetPos(...)` statements
    are two loops (`for (i = 0; i < 3; i++) top[i]->SetPos(...)`, then 4 for
    the bottom row); the same-type casts and the `_p17` aliases are gone
    (rule repeated-element-statements-are-a-short-loop). A struct for the
    three arrays is wrong: the ctor's single base register is MWCC's data
    pooling, the dtor addresses the arrays separately.
  - LANDED: `Draw2D_SpriteScaledAlpha(obj, x, y, sx, sy, alpha, id, flags)` is the one
    order every caller and the definition match with (13 files). Evidence
    came from two callers pulling in opposite directions: PushPrompt Draw
    loads obj before the floats, clCSSceneAccolade's rank block loads id
    after them. Ints-first, floats-first and the old definition order each
    break one of them.
  - LANDED: the whole Draw2D_Sprite* family (Sprite, SpriteAlpha,
    SpriteRGBA, SpriteScaled, SpriteRotated, SpriteScaledRGBA,
    SpriteScaledRotAlpha) takes (layer, floats..., id, flags); 29 files, 31
    shims and the `alt::` float-first copy in clCSSceneCardBrowse are gone.
    Done with `python3 -I tools/arg_order.py NAME pffii --write` per
    function, then one build.
  - LANDED: 31 more callees in one build (316 files), each given the order
    its shimmed callers were declared with: CameraEffect_Apply,
    CarObject_ApplyDriftBoost, CarObject_ApplyInput,
    CollisionObject_SetPosAndBounds,
    GabyouItem_BuildLocalTransformFromHandJoint, InputCmd_PushSample, the
    Item_* movers, KartMovement_PhysicsStep, Math_Segment2DIntersect,
    Matrix4_PreMultiply*, Mtx44_Scale_Uniform, ObjectTree_BlendOrCopy_Timed,
    Object_DriveAnimAndSkin, Object_SetColorAlphaOnly,
    TripleBladeRing_SetWorldYaw, Vec3_Scale,
    VfxEffect_UpdateChildPosScaleAlpha_Helper, VfxSlot_SetRotationZ,
    VfxSlot_SetScaleUniform, WarpZone_CalcExitPosition,
    Waypoint_FindBestAhead, DebugDraw_ScreenFill, fn_802090F0. Every other caller
    was indifferent. Several now read (float, ..., object pointer): the
    floats are evaluated before the object. My guess (not checked against
    MWCC's source): these are member functions and MWCC evaluates `this`
    after the arguments, so the class restoration of those callees should
    turn the calls back into `obj->Method(floats)`.
  - OPEN, the shim callees that did not unify:
    - GetSpawnPosition: four item units (EggItem, ShellItem, TaruItem,
      GabyouTripleChild/PowItem) need (x, y, z, out); with that order
      clEnemyRunInterface KartPhysics_GroundedMovement loses the `mr r4, r3`
      copy of the path pointer (its loads then go through r3), so it needs
      the pointer first. Not tried: (x, out, y, z) style middles, or two
      different functions behind one symbol (an inline wrapper in the item
      base class).
    - JObjTree_TranslateAndMul: LANDED with the definition's order
      (i, f, f, i); the two shimmed callers match with it too (their shim
      was not needed).
    - Item_OrbitAnchorKart (obj, vec, timer, k1, k2): ffiii, iiffi, iffii,
      iifif and ifiif all break the same five callers that match with
      iiiff (Teresa, ChainShellPair, StarItem_Tick, fn_80109AB8,
      fn_80114400), while the three shimmed units need a float before the
      timer. No single order; probably two functions (an inline wrapper)
      behind this symbol.
    Method: `tools/arg_order.py NAME ORDER --write` (rewrites every
    declaration, definition and call and deletes the shims), then build. A
    caller that already carries a namespace-local or float-first copy of
    the prototype shows the order to try first.
  - KartMovement_CollisionUpdate normal copy (loads z, y, x; stores y, x, z;
    z in f2). A setter inline `Set(v, x, y, z) { v.y = y; v.x = x; v.z = z; }`
    matches only when z alone is passed through a getter inline (z becomes a
    temp created before the other loads); all-getter forms are 2 lines off
    (y loaded before z), all-direct forms 8 to 12. Not landed: the mixed
    getter is no more natural than the volatile read. The same shape is in
    clEnemyRunInterface apply_push and auto_ONKARTHIT_block 4538, so one
    shared vector inline is behind all three.
  - Terrain_GetGroundHeightWithPenetration prologue (sentinel, pos[0],
    store, pos[2], grid): twelve plain orders (locals, literals for the
    constants, float temporaries before the int conversions, the grid global
    read directly, a by-reference start inline) all give the same 84 lines;
    the scheduler puts pos[0] before the sentinel and the grid before pos[2]
    whatever the statement order is.
  - NamCamFlow: the ctor's label position (Y before X; table address in r4,
    text in r3) stays at 24 lines with wrapper inlines taking NamCamText *,
    TextManager *, void *, a reference, an index or the table pointer
    (marked form: 8 lines of symbol noise). NamCam_TickCountdown's timer
    reload: natural and five inline decrement/show forms all 108.
  - clPlaneHitManager SpecialFaceMesh_Raycast: natural fill and bounds forms
    59 to 89 lines.
- `long` for `int` (lane 3's lever) on the two natural forms above: all 63
  combinations of the six int locals in clNormal3D_Exec (and
  `Normal3D::count` as long) stay at 54; all 255 combinations of the eight
  in SoundMgr_Play's helpers stay at 80.
- The same lever landed three marks (d2ae0bde9, fbcb1eef8): the no-op
  `(int)g_characterId` / `(int)g_ccClass` casts are `extern long` globals,
  fn_801B4548's int/unsigned union is a `long` member. Tried without result:
  NokoNokoChallenge `g_cupId` as long/unsigned/short with CupIndex2 natural or
  not and long parameters (only `volatile` matches); Scene_801636B4
  `DemoEntry163::character` as long/unsigned; clNameDisp `index` in six
  integer types; Card_VerifyChecksum's six locals (63 combinations);
  ItemTrio_Init and EnemyFace loop indices.
- Every `tools/text_order.json` unit re-checked 2026-12-02 by removing its
  entry and comparing the object's order: all still differ.

The PC port benefits most from the first row (each real class removes a
piece of the port's C++ ABI bridge) and from typed members.

- PlayerData (12-02, lane 2): g_playerData is `PlayerData` everywhere
  (include/game/types/PlayerData.h). Layout rules learnt from the whole
  record copies (CardRW_DataRepair_Page, card_force_backup_now,
  card_save_trigger, RankLog_InitStartRace, the shadow load): at most 42
  top-level members (a C++ copy of a struct with more becomes an
  out-of-line `__as`), padding left unnamed, the name is one 12-byte array,
  and 0x14..0x28 are plain members (a sub-struct changes the copy). The
  header must be read as C++ in mixed TUs (`#pragma cplusplus on` around
  the include), or the copy is a block copy. Still separate: the hand
  fakematches in CardSave_Tick_CaptureAndStart and card_read_state_machine
  (g_playerData_p23; the natural copy gives a different block split),
  and the PlayerProgress pointer steps in PlayerProgress_MarkCourseVisited/676C. The TA scene
  (anon_8021BC44Types) now uses PlayerData and copies its TaEntry through
  a cast on `raceTime`.
- Card records (12-02, lane 2): PlayerData member names follow the card
  tags card_unpack reads (the strings in its pool: LAST-GET-ITEM, MISS-GP,
  CAMERA-TAG, LIVE-TAG, COUNTRY, PLAYCOUNT-TAG, LAST-CLEAR-CUP-*,
  RANKIN-TAG, TA-RECORD-*; completed/visited are `[2][8][4]`, GHOST and
  WIN-GHOST). card_unpack, card_pack, PlayerData_Reset/680C, PlayerData_Construct
  and PlayerData_LoadFromCard take PlayerData. Version 0/1 cards unpack into
  `LegacyCardData` (include/game/types/LegacyCardData.h, named from the
  CardSaveData_Parser tags), used by CardData_InitDefaults, the two legacy
  parsers, the dispatch, PlayerData_FromLegacyCard and Items. The parser's row loops keep
  byte pointers (typed loops change the strength reduction). The card part
  of g_backupData is part of `BackupData`.
- Backup record (12-02, lane 2): g_backupData is one `BackupData`
  (include/game/types/BackupData.h, 0x6A20: settings bytes 0x20..0x31,
  calibration, schedule, PlayerData at 0x90, stats at 0x274, hi-score
  tables at 0x4E0/0x31E0); about 50 TUs read members. The packed publish
  copy is `BackupWords` (BackupShadowCopy.h). An anonymous struct member
  in a C++ TU takes an @N number and shifts the names after it, so member
  types are named (BackupScheduleSlot). Still on their own views:
  resultscene/resultscene_nm1 (typed access changes sdata2/rodata),
  anon_80204474 -> clMnYesNoWindow (its YesNoPool symbol), Scene_8014E0C4
  -> clCSSceneAttract (int view), Sci2Card_WaitCleaningComplete,
  CardCreate_Page (own GameSettings/ClockSettings views), FrameUpdate,
  GameBoot, PlayStats_Session/CopyStatsBlock, OperationClock,
  PcbListenerLifetime, card.c (blk064), CardSave_Tick_CaptureAndStart
  (fakematch).
- Lane 2 names (12-02): `SetScreenBrightness` was the selection countdown
  (seconds, -1/60 per frame, tick SE below 6, digits drawn by
  FlowTimer_UpdateDigits): now `FlowTimer_Set`, fields `timeLeft`. Card
  flow state handlers are `<Step>_Update/Draw/Tick<State>/Finish`
  (CardRead, CoinWait, CardBuy, CardEntry); the two-choice panel is
  `ChoicePanel_*` (class ChoicePanel in resultscene_nm1, ChoicePanel in
  clFlowCard: one class, several views, still to merge); yes/no is
  `clMnYesNoManager_*` + `YesNo_*`; popups `MsgPopup_*`. Address-named
  card/menu units were renamed after their RTTI class (see git log). When
  renaming a unit, configure.py's DATA_ALIGN4*_TUS lists name it without
  the extension, and `_inject_jvs_metrics_ctor_bridge` names
  `triforce/jvsio` too (it gated on CoinReward_fader until that unit was
  joined into clCpop.cpp, 12-04). configure.py only emits units that the last
  `dtk dol split` produced, so after a unit rename that touches one of
  these hard-coded lists run `build/tools/dtk dol split
  config/GNLJ82/config.yml build/GNLJ82` before configure, or its asserts
  fail. Later names: PlayerData_* (cup rank, streak, items, card load),
  CardErr_Check* (g_cardErrorCode / g_cardErrorAction), clCSModel_* /
  PreviewModel_*, clEzMenu Tick*/Draw* state methods, *_Create/_Load/_Unload
  for task classes. `tools/name_from_extab.py [LO-HI ...]` lists fn_ symbols
  that the extab rename json already ties to one real Class::Method (lane 2
  applied it to its ranges on 12-02; about 130 remain elsewhere).
  Later (12-02 evening): the attract parts (clCSPartsNintendo/Namco/Ranking/
  Title/Rogo2/Kart/Explain/Sales/Namcam*) use their own members, no views;
  clFlow globals are g_flowBg*/g_flowBanner*/g_flowGuide*/g_flowCoin*/
  g_screenFade*/g_flowHint*/g_flowTimer*; card command state is
  g_cardCmdBusy/Step/SubStep/RetriesLeft, g_cardPrintErrorCode; singletons
  g_drawManager, g_rankLog, g_itemBoxManager; CoinPopupDetail is now spelled
  ChoicePanel in every TU (layouts still per-TU views). Local stand-in types
  whose constructor the extab json maps to a real class were given that
  class name where no header already defines it (clCSSceneTest had six
  clCSParts* names swapped).
  Night of 12-02: card receipt/save/cleaning flags (g_receipt*, g_cardSave*,
  g_cleaning*), the test-mode item tables are typed `struct MenuItem
  g_<page>Items[]`, attract tables g_attractScript{Jp,Export,NoCard},
  g_sales*, DemoCream folded into VObjPair, and the clMnCard*/clMnSystem*
  fn_ symbols carry their mangled names. 12-03: the nine copies of
  clYTaskInterface/clCTaskInterface/clMnTaskInterface and FlowScene.h's
  FlowRoot/FlowTask/FlowScene are one header, game/types/clYTaskInterface.h
  (clMnCardT0Interface stays in FlowScene.h); a unit whose tables keep the
  slots pure defines CLYTASK_EMIT_VTABLES. Header edits renumber `@N`
  keys: run tools/at_label_remap.py snapshot/apply around them.
  RecordCounter, PopupRoot/PopupTask and HudTask were the same interfaces
  and are gone; clYTaskManager<T> is one std::list template (clMnPopup and
  clCTaskManager use it). Still open in lane 2:
  - FlowSceneList / SceneListImpl / DoublyLinkedList (FlowScene.h, ~40
    files) are a hand-written clYTaskManager<clMnTaskInterface>. The real
    type needs the MSL headers in every FlowScene.h unit (~120, which then
    drop out of the build without build/msl_cw25), so it waits for a
    decision on making MSL a hard requirement.
  - The counters are named clCounterInterface/clIntCounter/clFloatCounter
    in FlowScene.h now (12-03). Still defined again: NamCamCounters.h
    (NamCamFlow takes FLOWSCENE_NO_COUNTERS), types/clFloatCounter.h,
    types/clIntCounter801F.h (clEzMenu aliases FlowScene.h's copy back to
    FlowFader/FlowFaderI). clNameDisp.cpp has its own clCounterInterface
    with ten pure slots for a weak table at 0x804EE898 (it aliases the
    header's base to FlowFader); work out that table to merge them.
  - ChoicePanel (implemented in resultscene_nm1.cpp, views in 6 more
    files) holds two std::vector members; resultscene_shared.h spells them
    as hand-written ResultBuf1/2, so one header waits for the same MSL
    decision.
  - TextManager (types/TextManager.h, full layout from TextRenderer_Draw)
    absorbed GlyphText, CardStackText, TextDraw801F and the TextSprite of
    clFlowCard, TextRow and clCpop (clCpop frees the lines with operator
    delete: the target runs no destructor there). Its constructor is
    inline and calls TexMgr_Init (a plain function, it does not return
    this); fn_80149214 is the constructor's out-of-line weak copy. Seven
    units define TEXTMANAGER_EXTERN_CTOR (inlining it changes their code);
    FlowScene.h, clMnYesNoSupport.h and anon_8021BC44Types.h define
    TEXTMANAGER_EXTERN_DTOR, and a unit that needs the inline destructor
    defines `inline TextManager::~TextManager() {}` after them. Still
    separate: TexMgr, the ...Text classes, the TextSprite of
    clCSSceneAccoladeTA and csSceneCoinMilage (they take
    TEXTMANAGER_EXTERN_CTOR, but their TextSprite's constructor is inlined)
    and of the clCSSceneNextRaceBT units (NetJoin_private.h: its delete
    calls a weak empty destructor that the target keeps apart from
    dtor_800869D0, so a class of its own there).
  - ResCtrl's last four words are blendMode / blendSrc / blendDst / blendOp
    (separate members, so struct copies stay member-wise; clFlowCard now
    uses the header). csSceneCoinMilage keeps a spelled-out ResCtrl (inline
    destructor in its main .text). CreditMgr's has an out-of-line
    destructor, ResultFx's is 4 bytes longer.
  - CountText in RaceHudResultTA/clCSResultGP is clCSPartsGoal, but those
    units' `new` must not see a class operator delete (the EH cleanup
    would call a weak clCTaskInterface::operator delete).
  RaceHudResultTA/clCSResultGP still use CountText (=
  clCSPartsGoal) etc. through types/clCSResultTA.h. fn_80149214 is the
  inline ctor of an unnamed TextManager subclass (NamCamText, BdText).
  12-03 (lane 2, all byte-identical): every local view of the 0x30-byte
  sprite is `Sprite` (types/Sprite.h, usable from C; the 3-argument ctor is
  `(anim, unsigned char loop, short *params)`); the 0xCC handle is
  `SpriteAnimHandle` (SpriteAnimHandle_private.h, ctor
  SpriteAnimHandle_Create); the item info panel is `KartInfoPanel`
  (types/KartInfoPanel.h, KARTINFOPANEL_SPRITE picks each unit's owning
  pointer); the select/result/attract 3D scenes are `clCamera` with
  `LObjList` lights (SceneModel_Init) and `clNormal3D` models; TestPage,
  TaEntry, FlowPanel (now C-usable) have one header each; TexMgr's 0x22C is
  `spacing`. Views kept on purpose: clCSSceneAttract's RaceCam (typed as
  clACamera the inline ~clACamera is emitted earlier), clFlowTaPlease's
  C8ParamSprite (its inline 2-argument ctor is the original shape),
  clCSPartsYNWindow in clCSSceneNextRace (the NR subclass overrides
  IsReady as `int Poll`), clCSResultChallenge's clCSModel (PtrHolder holds
  a VObj*), DemoSceneBase/DemoScene (= clCamera/clACamera, shared with the
  challenge demos).
  Later the same day: TexMgr is TextManager (0x18 `font`, 0x22C `advance`;
  only PCBCheckRecv.c keeps the TexMgr spelling); HudRankSlot is RankSlot
  (0x10 cabinet `slot`, 6 for CPU; 0x14 `character`); SceneObj /
  SceneOverlay / VSFinalObject / MenuRaceStart / CountText / HRes /
  CourseParams / StepHolder were views of SpritePairOwner, ItemShowcase,
  clCSPartsGoal, ResCtrl, CourseSelectEntry / CupCourseEntry and
  clCSResultChallenge. Tried and reverted (bytes change): clNormal3D with
  `int` flags where KartPreview / clCSOrgKartModel pass an unsigned char
  variable (the real parameter may be unsigned char; every caller would
  have to be checked), clFlowCCInterface::SlideIn(int) in FlowCardCheck.cpp,
  csSceneCoinMilage's TextSprite as TextManager (its own weak destructor
  keeps the function order; the members now carry TextManager's names).
  Two lanes once picked the same new name (Time_GetDigit) minutes apart and
  main stopped linking: after the rebase, `grep -c "^NAME = "
  config/GNLJ82/symbols.txt` must print 1 for every name you add.
  Later still: one definition each for clFlowClass (types/clFlowClass.h),
  FlowDispatcher / FlowEntry, Bitpack (CardBitpack, PlayerCardBitpack and
  CardBitpackState were copies; Bitpack.h has the C++ constructor),
  CardTaskPrintJob, clCpopSuccess / clCpopFail (types/clCpop.h), ResTrio /
  HudResSet / HudResHolder (real classes; ResTrio's destructor sits behind
  RESTRIO_EXTERN_DTOR because the -sym on unit needs its copy in its own
  file: the same inline body in a header goes to a weak section), the
  task list types and VHolder of FlowScene.h / clMnYesNoSupport.h
  (types/FlowSceneList.h, clMnTaskManager.h, VHolder.h). FKResource was
  ResCtrl with 0x20..0x30 named the other way round; types/NameEntry.h is
  now TitleName (the name entry keyboard keeps the name). Then the result
  boards: clCSResultGP / clCSResultTA / clCSResultChallenge have class-only
  headers used by HudManager.cpp and clCSSceneTest.cpp
  (clCSResultGP::Finish sits in game/clCSResultGP_Finish.h for its -sym on
  placement; those two units include clYTaskInterface.h without
  CLYTASK_CLASS_DELETE first, so `new` keeps the global operator delete in
  its cleanup); the result unit's ObjTrio / ObjPair were unused; CreditHud
  and clCSPartsResultTimeNum in anon_8021BC44Types.h are the real ones.
  Kept, each blocked by a template clash in clCSSceneAccoladeTA.cpp
  (anon_8021BC44Types.h has its own Own / PtrVecBase / KeyVec templates):
  clCSPartsTARanking (its EntryVec is MenuNodeVector.h's PtrVector, whose
  PtrVecBase collides) and KeyBoard / KeyGroup / NameEntry (clFlowCard.cpp
  has the methods and KeyboardGroups). Renaming the anon templates does not
  work: clCSSceneAccoladeTA emits the weak ~PtrVecBase<FadeObj *> /
  ~PtrVecData<FadeObj *> (not mapped in extab_user_renames.json) and any
  other name, even one of the same length and sort position
  (PtrVecBasf / PtrVecDatb), reorders the unit's extab (243 lines differ),
  so the order follows the names some other way (a hash?). Note also that
  the anon views are the real classes under other names: FadeObj /
  FadeText = nsMenuUtil::clMenuNode / clStringNode, PtrVec<FadeObj *> =
  PtrVector<clMenuNode *> (both dtor_80145F9C), Blink = the ranking
  board's Cursor (Own<Blink> = ScopedPtr<Cursor>, dtor_80145F04).
  fn_ names (lane 2, 12-03): card, flow, menu, result, sound and triforce
  functions named from callers (LList, clCpop, KeyGroup, RaceVoice,
  amsrv/amsock/jvsio, TaskBucket, Card_IsCardInReader). Left in RaceVoice.c:
  the two KartDriver_InitFull
  callees (fn_801B4548 item-use voice, fn_801B5BF4 entry setup) while that
  unit is claimed. Fakematches looked at and kept: amsrv's
  opt_common_subs region (whole-unit setting changes 397 lines), clEzMenu's
  FlowFader spelling (clCounters.h's clCounterInterface has an out-of-line
  destructor and the `_key2` slot, the unit's own copy has neither).
  Pragma / extab_order review (lane 2, 12-03): prune_pragmas.py over the
  88 card / flow / menu / scene / result / sound units with pragmas plus
  src/sound, src/ui and the triforce units (acsocket left out): only
  ClSound's three use_lmw_stmw regions (now one line) and a clFlow
  cplusplus pair were redundant (2ba0cf3a3); every other line changes the
  object. The setting pairs left in amjvs (opt_unroll_instr_count),
  amnet (opt_dead_assignments) and amsrv (opt_common_subs) cover one or
  two functions each. extab_order entries in scope (clFlowCard,
  SpriteHandle, clCSSceneAttract, clCSSceneAccoladeTA, HudFlow /
  HudResultFlow / HudAlternate, resultscene, resultscene_nm1) were all
  retested by lane 1 the same day and are needed; reasons above (destructor
  thunk placement for the three result types, ~clTaskInterface for
  resultscene, -sym on alone not enough for the other three). Retried
  HudResultFlow with an in-class Destroy and no entry: .text comes out in
  extab order (Destroy, Leave, Enter, dtor, ctor), main.dol differs.
  Pragma review, second lane 2 pass (12-03, late): prune_pragmas.py over
  all 313 src/game, src/sound and src/ui units that have pragmas (lane 1's
  ThinkBoxCreate / clEnemyThink, the deferred clFlowCard, the effect claim
  and BootDispatcher, which mkgp2-pc patches, left out). Removed 215 lines
  in 39 units (cplusplus on/reset, exceptions on/off, use_lmw_stmw on and
  the empty `#ifdef __MWERKS__` blocks they left), 29 push/pop pairs with
  nothing left inside, then 21 lines in 9 more units with --ignore-extab
  (checked by the full link), and two header lines (RaceHud_support.h,
  ShadowAreaMgr_private.h). Run the tool without push/pop in --kinds: with
  them it drops pops and leaves pushes unbalanced. Every code-generation
  pragma (opt_*, scheduling, optimization_level, optimize_for_size,
  ppc_unroll_*: 44 lines outside the left-out units) was removed one at a
  time with the full link: all change main.dol (clFlowCourse's
  opt_common_subs breaks the link). The other header pragmas were tried the
  same way and are needed. extab_order: lane 1's retest of the same day
  stands (all 17 needed); nothing new was tried.
  Float pool groups lane 2 tried and left split (12-03/04), with the reason:
  (NokoNoko + NokoNoko_Init was merged on the second try, with the C++
  headers read first; HomingTarget_Update + HomingMarker was merged later
  by another lane, e45c49653. The 20 kart movement pieces are one
  kartmove/KartMovement.cpp since b361cf365: GC/2.6 for all, auto_inline
  off; ItemHit.c is part of Item.c since 267ef5910; KartDriver_InitFull,
  KartDriver_Dtor and DisplayStruct_Init are part of KartItem.c, with
  auto_inline off.) KartChoiceRequest +
  ChildDraw + ChildDtor: -inline deferred emits functions in reverse source
  order, so the merged file runs from clFaceRank's ctor down to
  clFRnkDisp::Request and the text and data match, but the extab output
  gains 4 zero bytes in front of the clFaceRank ctor entry (the weak inline
  ~ResCtrl copy the merged TU emits); ChoiceChild was folded into clFaceRank
  in the header instead. clMnSystem01Battle + Single: Single needs
  Battle's -inline deferred,noauto; with its functions in reverse order the
  text lines up but its .data (vtables, RTTI) comes out in another order.
  They are two units: Battle's .data is RTTI, vtable, then its three
  switch tables (deferred: vtables before any function body), Single's is
  its three switch tables, then RTTI and vtable (vtable at the end of the
  TU). One TU gives both vtables before all six tables (deferred) or after
  them (not deferred), never the target's interleaving.
  clCSSceneEnding_Update + resultscene: Ending_Update builds byte-identical
  with resultscene's flags (GC/2.6), but FlowScene.h (Ending's headers) and
  resultscene_shared.h declare the TexMgr_* functions with different
  parameter types (TextManager * vs void *), and resultscene_nm1.cpp passes
  void * labels; one set of declarations has to come first.
  PCMtxBuf_Dtor.c + NoopRenderHook_Pending_80064d28.c into ShadowBillboard.c
  (12-04, lane 2): not the same TU. ShadowBillboard's header function
  Mtx34_Orthonormalize (0x80064920) is placed after all of the file's own
  text, and both pieces come after it in the target.
  TornadoEffect (12-04): one include/game/types/TornadoEffect.h for
  TornadoEffect.c, clCGameKP, the eight demo scenes (was DemoTornado),
  clEnemyThink / ThinkBoxCreate / clEnemyItemDegu (AITornado) and
  auto_ONKARTHIT_block.c (Owned80052B50); their kart views (DemoDriverBase,
  AIDriver, Owned80052C48) became KartDriver, which declares its C++ ctor
  and dtor under __cplusplus. (12-22, lane 2: done. There is no base
  class: DisplayStruct_Init is KartDriver::Init, a member function that
  clears the members, and both constructors call it and live at the end of
  KartItem.c, whose unit absorbed KartDriver_New.cpp.)
  Duplicate types left by lane 2 (12-03), with the reason: CarObject (7
  copies) is the RTTI class clCarObject, defined in the claimed
  auto_ONKARTHIT_block.c; one header needs that unit. KartRender (12-04):
  the face and name sprites (EName3D, FaceEffect, EnemyFace*, EnmyFaceEffect,
  clDN*) now take KartDriver; the mangled names became ...P10KartDriver...
  and the by-value KartStatus copy is ItemEffectBus's C++ copy ctor (its
  dtor is ItemEffectBus_Dtor). clCGameDN.cpp and RivalRun.c keep local views.
  nsMenuUtil::clSpriteNode (12-04): one types/nsMenuUtilNodes.h for
  clCSPartsTARanking, clFlowGpPlease, clFlowBtPlease and clFlowCard; one
  constructor (x, y, id, layer, delay, flip), callers pass layer 7 and delay
  20 or 30. Cup_GetPanelSpriteId returns short (lha; the short id parameter
  then needs no extsh). clFlowBtPlease reads its own labels for the track
  constants (MENUNODE_ZERO/ONE). clFilterNode is in the same header; its
  inline dtor and Draw are defined by clFlowGpPlease (FlowGpPleaseNodes.h)
  and csSceneCoinMilage with their own constants, and clFlowBtPlease,
  whose weak copies were dropped at link, defines
  NSMENUUTIL_FILTERNODE_EXTERN.
  clStringNode is one types/nsMenuUtilStringNode.h too (clFlowBtPlease,
  clFlowCard; constructor (x, y, text, delay)).
  clCSPartsTARanking, whose full class needs MenuNodeVector.h's PtrVector
  and types/PtrVec.h's PtrVec unified first (both define PtrVecBase; sharing
  PtrVec's base leaves PtrVecData's dtor out of line because of the
  PtrVecData/PtrVecBase constructors; without them it inlines, but under
  -sym on the PtrVecBase dtor then lands in PtrVec.h's .text instead of
  MenuNodeVector.h's, so the two must become one header, ideally MSL
  <vector>).
  clAdjustment (12-04): one types/clAdjustment.h (clAdjustment.cpp,
  CardCreate_Page.cpp). clCSAnim (12-04): one types/clCSAnim.h (csAnim.c,
  CSParts.h); the @N renumbering in seven CSParts.h users was carried over
  with tools/at_label_remap.py (snapshot before the edit, apply --write
  after), which keeps active:/extern: entries. Left on purpose:
  clMnTaskManager: types/clMnTaskManager.h sees it through FlowSceneList (36
  FlowScene.h users), a stand-in for clYTaskManager<clMnTaskInterface>'s
  std::list; one class needs <list> in all of them. clMenuInput's second
  copy (clCSSceneAttract.cpp) is part of a marked fakematch.
  std::exception / logic_error / length_error (5 copies each): the copies
  sit in units that hold one MSL C++ template function each (e.g.
  PtrVector_ConstructFill = __vector_pod<unsigned long>::init(n, value),
  WarpZoneVector_Insert, STLContainer). The real fix is <stdexcept> and
  <vector> from build/msl_cw25, but MWCC rejects an explicit instantiation
  of one member (`template void __vector_pod<...>::init(...)`), so the
  function has to come back as the implicit instance of the unit that
  used it, i.e. after a merge with its neighbour.
  PtrVec<T> (types/PtrVec.h) stand-ins for std::vector<T*>, tried 12-04:
  clCGameDemoDN with MSL <vector> inlines the whole insert path (length
  checks, std::length_error, _RefCountedPtr) into the constructor instead
  of calling PtrVec_InsertFill, so the original did not see MSL's inline
  push_back there (other flags or an older library). Not landed.
  std::exception / logic_error / length_error (7) differ only in
  the message holder (WarpErrorString, RingShared, ClStr, SceneString, all
  MSL's _RefCountedPtr<char>); one <stdexcept> header needs those holders
  merged first. PcbSlot, KartAudioChannel and LNode copies are different
  objects or views with conflicting member types; renaming them per object
  is the fix, not one header. Globals left unnamed on purpose: the screen
  transition object lbl_806D109C (TransitionEffect_*, CameraEffect_Apply)
  is used in claimed auto_ONKARTHIT_block.c.
  C++ class duplicates, lane 1 (12-03). Merged: clNormal3D and clPathNode
  (clMiyazaki), ShotVec, clInputJAMMA, clRankLog, clCSPartsYNWindow (the
  credit panel's Poll/SetLabels are the IsReady/DrawExtra slots),
  NamCamCapture (three copies). Left, with the reason:
  - clTimeupDisp: the full class needs clCTaskManager.h, i.e. the MSL
    std::list template, in HudManager.cpp (a plain
    Object); under -sym on its inline ctor must also stay in the unit.
  - nsMenuUtil::clSpriteNode / clFilterNode (clFlowBtPlease, FlowGpPlease,
    csSceneCoinMilage, clFlowCard, nsMenuUtil.h): each unit has its own
    inline ctor signature and its own .sdata2 constants, and Draw is inline
    (emitted weak) in some units and out of line in others. One header needs
    the per-unit constructors turned into one real ctor first.
  - clHitReaction (auto_ONKARTHIT_block.c, clEnemyThink.cpp,
    WarpZone_Dtor.cpp): the overrides disagree on signatures (Collide returns
    unsigned char for clCarObject and int for clEnemyThink, ApplyIncomingItem
    takes (item, id) vs (item), GrantItem unsigned char vs unsigned int).
    An override must match its base, so one declaration changes the return
    code of one side; find which is right from the callers' compares first.
  Second pass (lane 2, 12-03), what is left and why: the 137 dtor_8xxxxxxx
  symbols are trivial dtors the json maps from mangled names, but most of
  those classes are decomp-chosen (Holder8005278C, ESOwn1..7) and many
  bodies are shared by several classes, so a mangled name would not be the
  original's. RTTI descriptors: only the json's global: mappings can take
  the __RTTI__ name; giving a per-unit local copy the compiler's own name
  (identity mapping) moved sdata references in CarBodyDamage and broke the
  link in clMnCardT0, so those keep lbl_ / data_ names. Most remaining
  fieldNN / unkNN members are only zeroed in a ctor and never read by
  name, so nothing shows what they hold. The module singletons
  fn_801DB928/95C, fn_801DC630/664, fn_801DE7DC/810 (Release/Get pairs at
  the head of the PathFollower, AIItemSlot and DriveBehavior code) are
  named only by position, so they stay fn_.
- Tenth round (n3 lane 1, 12-03), C++ marks, one compile each unless noted:
  - All data_order.json entries (10) retested one by one: all still needed;
    extab_order (17) and text_order (4) again all needed.
  - clPlaneHitManager SpecialFaceMesh_Raycast: the target constructs the
    segment with `__construct_array` (3 vectors with ctor/dtor), loads `to`
    once and `from` twice. Member-wise copies of from/to and `delta -=
    *from` (also through a SpecialFaceVec view) read `from` once: 92.7%.
    The X bound without the `(double)` temporary is 99.49% (min/max
    registers); every order of the bound locals, a SortPair inline (by
    reference, into the bounds struct or locals) 91.7-99.65%.
  - PlayerData_ReadCardVersion: without the unroll pragmas the natural
    `for (i = 0; i < 0x45; i++) sum += *raw++;` is unrolled by 16 on its
    own and only swaps raw/sum (r29/r30), 96.4%. A pointer local for the
    loop gets sum right but copies raw (98.2%). Moving the sum/i
    declarations, int/u8 sum, init at declaration, while/count-down loops,
    a void* parameter: 74-96.5%. Same picture likely for
    Card_VerifyChecksum (C side).
  - csSceneCoinMilage clGetCoinLine::Layout: the plain
    `float f = ...; int v = (int)(k * f);` is 99.79% (FPR numbering only),
    also with a temporary for the product or the quotient, an int `t`, a
    negated sum, a Ratio inline, or a FlashAlpha inline shared with the
    12..19 branch.
  - clMnPopup MsgPopup_GetCurrent: every natural form (if, ternary,
    inverted if, pointer, local result) hoists the `lwz` of cur above the
    test and ends in `beqlr` (56%).
  - clNoDisp::Update (clNameDisp.cpp): plain `table[index].x` is 98.92%,
    the only difference is that `scale.p` (r30) is loaded one slot
    earlier. `y` first, x in a local before or after `y`, a local for
    slide.p, a (float) cast, a SetUniformScale inline, one Value() into a
    local: 96.8-98.9%. A reference or pointer to the table entry: 81%.
  - clCSScenePlayDemo PrintClassName ("clSceneInterface" pool string):
    an uncalled `CheckType(clSceneInterface *)` doing
    `dynamic_cast<clCSScenePlayDemo *>` (the ASSUMED shape) emits the RTTI
    names in the wrong order (derived name first) and moves the base list
    in front of the jump table in .data, at the old place or at the end of
    the file. The cast needs the base name first, which no downcast from
    clSceneInterface gives. Kept as the marked print function.
  - clCSSceneCardBrowse "clCSPartsInerface": the string is the last 0x12
    bytes of .rodata (symbols.txt calls it optionText67C) with no RTTI
    record in .sdata, so it is a name string whose class data the linker
    dropped; not tried.
  - KartMovement_CollisionUpdate normal copy, after the C7Vec fix
    (member-wise copy constructor): `CollisionVec n = hitNormal;` with the
    implicit copy, with a copy constructor in x,y,z (initializer list or
    body) or y,x,z order, and `n(hitNormal.x, hitNormal.y, hitNormal.z)`:
    99.98% each time, the loads come y,x,z or x,z instead of z,y,x.
  - CarBodyDamage class data order (data_order.json): reversing the
    forward declarations or the five class definitions changes nothing
    (still clDamage first); the order follows the C7ItemOwners
    member-initializer `new`s, which the code fixes.
  - `-sym on` alone for the 16 extab_order units that lack it: with the
    entry kept 13 still match (all but clFlowCard, clCSSceneAttract,
    clCSSceneAccoladeTA), without it none does; each needs its own source
    shape as in the clFloatCntSchedule / clDrawManager fixes.

- Eighth round (n3 thread B, 12-02):
  - Constructors have one argument order per target now
    (tools/ctor_order.py, ARGS_ORDER and arg_order.h removed;
    docs/notes/port_abi.md). `rename_order.py -v` prints 0 targets.
  - Hand-written `.ctors` initializers that only copy another unit's
    constant are dynamic consts with the compiler's own `__sinit`:
    clMnCardRenewFadeLength, BattleContinueSceneTimer, ContinueSceneTimer
    (both folded into their files 12-04), clCSSceneNextRaceBTTimer (folded 12-04),
    clCSSceneNextRaceBTTimer, PathFollowerCooldown (folded into PathFollower.cpp 12-04; after
    clMnCardFadeLength). Evidence for a header constant: the six
    initializers copy only lbl_806DA848 or lbl_806DA85C, each sits right
    after one unit's text (clMnCardT02, CardCreditFlow, ContinueScene_tail,
    BattleContinueScene, clCSSceneNextRaceBT_tail), and
    BattleContinueScene's copy is read by nobody (`#pragma force_active`
    keeps it; a local `__sinit` cannot be named in FORCEACTIVE). So the
    original was probably `const int X = <other constant>;` in a header
    that each of these TUs includes, and the standalone units are a
    stopgap. ContinueSceneTimer is folded into ContinueScene.cpp (12-04,
    docs/thread_tips.md "RsContinue00.cpp"): without `-sym on` the
    initializer is the last function by itself. Folding one into its TU
    did not work for CardCreditFlow (
    `-inline deferred -sym on`): the target has [unit text][inline virtual
    Finish, header section][__sinit], and `__sinit` goes to the section of
    the LAST GENERATED function. Under `-inline deferred` that is the first
    function of the source, so it lands in a header section only when the
    source-first function is defined in a header (checked with a dummy
    function in a header included first: `__sinit` follows it; included
    last: `__sinit` stays in the unit's own text). Finish as an in-class or
    out-of-class inline is generated first (extab first, as in the target),
    Finish out of line at the top of the .cpp gives the text order and
    loses the extab order. What is missing is a function generated last in
    that header (or a later one) that the link drops, e.g. a weak copy kept
    in an earlier unit. The same question decides clMnCardT02.
  - Also compiler-generated now, as units of their own:
    StrPcb_RegisterAtExitCleanup (two global objects of a class with an
    out-of-line destructor), Cleanup_DtorMinimal (an empty global object
    with an inline destructor; force_active because nothing refers to it),
    DbgScene_InitAnimSlotArray (`Particle g[500]` with a constructor).
    A unit needs `extab_padding=b""` in configure.py for the rename step
    (tools/postprocess_extab_user.py) to run on it, and the object must be
    deleted once after adding its section to extab_user_renames.json (the
    json is not a build dependency).
    DbgScene_InitAnimSlotArray is DbgMenu.cpp's own initializer. Folded in
    (Particle::Particle, the array defined in DbgMenu.cpp) everything
    matches except the place: the target has [DbgMenu text][clHidaka_base
    members, header section][__sinit], we get __sinit before the header
    section. In-class, out-of-class inline, and inline definitions included
    at the end of the .cpp all leave it there. Non-inline definitions in
    the header put __sinit after them but make the class's table strong
    and last in .data (the target has it first). Same wall as
    CardCreditFlow; a dropped weak copy generated last in a later header
    section would explain both (DbgMenu drops one: ~ResCtrl,
    dtor_80082960, generated mid-unit today).
  - sprite/SprMgr_global.cpp replaces sprite/fn_801A1714.c + fn_801A175C.c:
    one global object whose class has a ResCtrl member; the initializer and
    the implicit destructor are the compiler's. The weak ~ResCtrl copy it
    emits is renamed to dtor_80082960 and dropped by the link.
  - FaceEffect: the rank key table initialises every second value from
    the next entry (`{4, sRankKeys[2].value}`), so the compiler writes the
    same __sinit the hand-written FaceEffect_ShiftRankKeys was; the last
    one reads `sRankKeys[26]`, one past the end (the original's bug: it
    is the class table's first word). The empty function after it
    (FaceEffect_Dummy, called with the kart's clFAllDisp) is
    clFAllDisp::Update, the first function of FAllDisp.cpp: a unit's
    __sinit ends its text, so a function after it belongs to the next unit.
  - CoinReward_lookup: the 93 milestones are `CoinMilestone(threshold,
    type, param)` entries (inline constructor in CoinMilestone.h), so the
    table is .bss and the compiler's __sinit stores the 279 constants.
  - Initializers that need a TU merge first (not started):
    RaceDigitPositions is the end of the clRecDisp TU (clRecDisp.cpp,
    RaceDigitListErase/Insert/Init, RaceFloatListInsert are std::list
    members of that TU, then the __sinit that fills lbl_804EE8F0 /
    lbl_804EE9E0 from their own earlier elements: `{ x0, t[0] + 11.0f,
    ... }` initializers). resultscene_init is the result scene TU's
    initializer: 98 `{ "text", ..., strlen("text") }` records whose strings
    sit in resultscene.cpp's pool.
  - DNBressInit.c is gone (2026-12-02): clDNBress.cpp's dynamic initializers
    give the same code once the two point lists' bounds are hidden (reads
    two points past each list; regalloc_patterns.md 138, one marked
    fakematch for the block-scope declarations).
  - clFlowCard's keyboard tables (KanaMarkTables_Init): `KeyTable t[4] = { {
    lbl_806D99EC, ... } }` plus four pointer definitions give the same 0x6C
    bytes as `__sinit_clFlowCard_cpp`, but the compiler puts it after the
    six destructors (KeyBoard, KeyboardGroups, OwnX<ChoicePanel>,
    Own<MsgWindow/CreditView/SpritePair>) and the original has it in front
    of them. No inline option, no implicit/in-class/extab-only destructor
    form moved a function behind the initializer in a test file (it is
    always last): those six are generated after it in the original for a
    reason not found. Not landed.
  - ThinkBoxCreate (fn_801EC3DC, `lbl_806D1920 = fn_801DE7C4() * 60`): as
    `int lbl_806D1920 = fn_801DE7C4() * 60;` the initializer is the same
    0x28 bytes, and AISystemBox can be a real class in a header (its weak
    destructor then gets the header's own .text under -sym on, which is
    what the hand-written dtor_801EC388 in ThinkBoxStorageDtor.h imitates).
    Not landed: the target is [main text .. ThinkBox_Create][dtor_801EC388]
    [initializer], and its extab order (AI_SystemInit, dtor, ThinkBox_Create,
    initializer) says the destructor was generated BEFORE ThinkBox_Create.
    GC/1.3 to 2.7 put `__sinit` in the section of the last generated
    function (1.2.5 and 3.0a3: always the main section), so with
    ThinkBox_Create generated last it lands in the main text, in front of
    the destructor. Making the header function the source-first one moves
    the initializer behind it but then its extab entry is last too. Same
    layout as CardCreditFlow, DbgMenu and clMnCardT02: in the original some
    function of a header section was generated after the last normal
    function and is not in the image (a copy the linker dropped), and
    nothing in the image says which.
  - clCSResultChallenge's fn_80147778 was the FIRST function of that unit:
    a static initializer in front of a unit is the end of the unit before
    it. It is clCSPartsYNWindow's (`__sinit_clCSPartsYNWindow_c`): the yes
    and no buttons' rest positions (.rodata 0x80362620), their colours and
    the computed offsets from the window centre (.data 0x8048EFB8,
    `{ 320.0f - pos[0][0], 262.0f - pos[0][1] }, ...`) are that unit's
    tables, so autodata/data_8048EFB8.c and autodata/rodata_80362620.c are
    gone too. A leaf initializer has no extab entry: the 8 bytes at
    0x8000DFAC are clCSResultChallenge::Delete's.
  - Sci2Card_BuildRetryReceiptLine.c (the card flow TU): its hand-written
    Sci2Card_RegisterReceiptBuffersCleanup is `__sinit_..._c` now. The two
    registered objects are stopwatches (class Stopwatch, destructor
    0x8002F978): g_cardSaveStartTick and g_cardFontTransferStartTick, and
    the unit owns its zero data (.bss 0x805AC550..0x805AC600, .sbss
    0x806D1228..0x806D1248) so that the compiler's two registration blocks
    land around the receipt buffers. What it took, for the next one:
    (1) the two functions after the initializer (receipt strings, font
    pages) are the next TU, now game/Sci2Card_ReceiptTables.c;
    (2) `#pragma exceptions reset` at the end of a merged part turns
    exceptions OFF for the initializer generated at end of file, which then
    has no extab entry: leave them on; (3) an inline `~Stopwatch() {}` makes
    this unit emit a second weak copy whose extab entry survives the link:
    the class is only declared with `~Stopwatch();` here; (4) a compiled
    .sbss is 8-aligned, so the unit's range has to start on an 8-byte
    boundary (four byte flags in front of the first stopwatch came along);
    (5) 16 bytes at 0x805AC5F0 are read by nothing: a force_active filler.
    card_save_trigger.c, CardSave_Tick_CaptureAndStart.c and the
    CardPrintJob units use the same globals: probably the same TU.
  - clGame.c: KartDriverArray_StaticCtor is `__sinit_clGame_c`: the 128
    race context slots are one global `RaceContextArray` object
    (constructor 0x800A4D34, destructor 0x800A4CD4, both in another unit).
    When a hand-written initializer is renamed, check tools/extab_order.json
    for its old name: a stale name there silently leaves the unit's extab
    in the compiler's order.
  - RaceDigitPositions cannot own the digit tables as a unit of its own
    (tried: self-referential initializers `{ 11.0f + t[0][0][0], 0.0f }`
    in RaceDigitPositions.cpp with .data 0x804EE8F0..0x804EEA80): the
    tables come BEFORE clRecDisp's other data and the initializer AFTER its
    text, so dtk reports a cyclic link order. They are one TU. The way in:
    the list members between (RaceDigitListErase/Insert/Init,
    RaceFloatListInsert; with the initializer now one unit,
    RaceDigitList.cpp, 12-04) are std::list members; with <list> in clRecDisp.cpp
    under -sym on they get the header's section behind the main text, and
    GC/1.3..2.7 put `__sinit` in the section of the last generated function
    (checked with a test file), which is that section when the source-first
    function is the first user of the last of them.
  - **Out-of-line template members are generated at the end of the TU, and
    those the static initializer is the first to need come after it** (test
    file, GC/1.3.2, 2.0, 2.6, with and without deferred inlining: normal
    functions, members a normal function needed, `__sinit`, members only
    the initializer needed). That is the layout "initializer in the middle,
    class members behind it" of STLContainer.cpp: its tree is a template
    now (`STLTreeT<T>`: init, the destructor, dispose, alloc, self are its
    members), its global is a plain definition and the hand-written
    STLContainer_GlobalInit_854 is gone; the extab order came out right by
    itself. It also explains why the two no-op accessors are CALLED inside
    dispose: they are members instantiated after it, so there is nothing to
    inline yet (as free functions defined earlier they are inlined away,
    0x388 against 0x3C8).
  - clFlowCard, second try with that: natural `Own<T>` / `OwnX<T>`
    destructors (no explicit specializations) plus the table initializers.
    The destructors are needed by normal functions, so they are generated
    before `__sinit`, which stays last; the original has it in front of all
    six. Still open.
  - Still hand-written `.ctors` entries (candidates for the same
    restoration; most build tables, not single constants): RaceDigitPositions,
    resultscene_init, SpriteHandle (needs its two list classes first),
    clFlowCard, ThinkBoxCreate.
  - Probes that did not land:
    - clFlowCard `bool press = (unsigned char)(in->held == 1)` (two
      functions): an `unsigned char` local needs neg/or/srwi at the call;
      ChoicePanel_Update with an `unsigned char` or `int` parameter matches
      CoinWait_TickChoice but breaks CardEntry/CardBuy (clrlwi) which pass
      a plain bool. An inline `unsigned char InputPressed(InputState *)`
      matches CardRead_TickCleaning but not CoinWait_TickChoice (its
      opt_propagation off pragma emits the conversion). Calling the panel
      as a member (`panel->Update(dir, press)`) does not move the panel
      load after `dir` either: `this` is not evaluated last here.
    - clCSSceneCourceAdj: the target keeps the scaled index in the entry
      register (`add r4, r0, r4`, base in r0). &table[i], reference,
      `models` local, `+=`, index local, unsigned index and direct
      `table[i].field` uses all put the base in r4. A struct copy of the
      entry gives the right roles (and 60 lines of copy).
    - clGame constructor: the seven identical slot statements as a
      7-count loop is 148 lines off (the target is not an unrolled loop).
    - clCSSceneAccolade ItemTrio_Init: `h->parts[i]` forms only permute
      the saved registers (best 40 lines against 18 for the marked form);
      a `Part3D **p` cursor gives 16 lines, displacement 0 instead of 4.
    - PCBCheckRecv PCBComm_Process: the natural 4-slot loop is a 2-line
      swap (`li r8,0` against `lbz r0`).
    - AI_CalcLapSpeedBonus common table: plain, 2D and struct-member
      declarations are all 4 lines off.
    - TextRenderer_Draw: `#pragma exceptions off` around the weak ResCtrl
      destructor is still the only form without its table.
    - clMiyoshiCardCreate (`return status == 3 ? -4 : -2`) not retried;
      the note there covers the plain forms.
  - Build cache: a rename in a header does not rebuild its users (link
    fails with `undefined: fn_...` from an old object). `rm -rf
    build/GNLJ82/src/<dir>` for the directory named in the error.
  - A unit whose name differs between src/ and configure.py/splits.txt is
    not built at all and main.dol stays OK: the only sign is the function
    count (7604 / 7612). Check the count line after every unit rename.
    Happened twice on 12-02 (EnemyItemTable, AIItemSlot: the rename of a
    function that shared the unit's name also rewrote the unit name).
    `python3 tools/check_units.py` finds it; land.sh runs it now.
- Ninth round (n3 thread B, 12-02), marked fakematches:
  - TransitionEffect_DrawCarRouletteOverlay: `#pragma dont_inline on`
    removed. The vertex loop is written in the function body with float
    locals for the offset (`float ox = 0.0f, oy = 0.0f;` and
    `v = &table[i]` inside the loop) instead of the ScreenRouletteTableQuad
    inline; `-inline deferred,auto` then no longer puts the function into
    RenderPass. Whether the caller swallowed it has to be read from the
    object (`bl` present in RenderPass), not from a diff total: the @N
    renames shift and hide it. regalloc_patterns.md section 139.
  - ItemAliasSprite::Draw (ItemAliasSpriteDraw.cpp): about 35 natural forms
    tried, none matches. Target has `this` r31, primary colour r30, show
    r29. Every natural form gives `this` r29 (colour r31/show r30, or with
    the colour declared in the alias block show r31/colour r30, 84 bytes
    off). Tried: `this->` directly, a local `self = this` in every
    declaration order, an inline returning self, the whole body as an
    inline taking self, the primary draw written out with a shared or a
    block colour, `show = alias != 0`, `on` declared first. The fake
    one-element loop stays.
  - FlowPanel_SetPos / FlowPanel_Open (FlowKartPosition_private.h): the
    text setter's temporary is copied Y word first, then X. Tried for the
    position type: a plain member-wise `y = o.y; x = o.x` copy constructor
    (MWCC merges it into one block copy, 140/148 bytes off), a
    two-argument constructor in three spellings, a base holding x with y
    in the derived struct, two member objects with their own copy
    constructors, a float[2], passing x and y apart. None matches; the
    icon's Y load without the volatile cast is 46 bytes off. Left as is.
  - NamCam_TickCountdown (NamCamFlow.cpp, timer reload): same picture as
    ItemAliasSprite::Draw. Target has self r31; every natural spelling of
    the decrement and the voice call (pre/post decrement, `x = x - 1`,
    through a pointer, a reference, a local, inline helpers for either
    half) gives self r26 and shifts the five other saved registers.
    `UiSE_TimeVoice(--self->timer)` keeps the registers but forwards the
    stored value (no reload). clEzNamCam2's first label (Y loaded before
    X): direct, pointer, x/y locals in both orders and a two-pass loop
    do not give it. Both marks stay.
  - bitpack_init: the byte offset is a real third variable in the target
    (r8, zeroed at the top next to bits and i, before the field stores).
    `schema[i]` loops in six spellings let MWCC create the offset in the
    loop preheader instead (18 to 24 bytes off), also with a second index
    that counts in step. The marked form may be close to the original.
  - Repeated pragmas from unit merges: `tools/dedup_pragmas.py` removes
    `#pragma NAME on|off` lines that repeat the state already in force
    (218 lines in 9 files, 150 of them in clCSSceneAttract.cpp). It forgets
    the state at push/pop/reset, quoted includes and conditionals; compare
    main.dol after every run. Run it again after further unit merges.
  - `#pragma dont_inline on` / `auto_inline off` in src/game tested one by
    one (remove, rebuild the object, compare its code): 13 of 34 were no
    longer needed and are gone (clFlowFigureBT, SpeedHud, clPlaneHitManager
    x2, auto_ONKARTHIT_block, clItemBoxManager, Sci2Card, RacePopups,
    clDNFlash, WarpZoneVector_Insert, BattleContinueScene, ContinueScene,
    BBox_Clear). The 21 that remain change code when removed; for those,
    regalloc_patterns.md section 139 says what to try in the callee.
  - `tools/prune_pragmas.py`: removes pragma lines of a unit that do not
    change its object (compiled with the unit's real command line, whole
    object compared: sections, relocations, symbols). 2206 lines in 541
    files of src/game went this way, mostly the per-fragment
    `exceptions` / `use_lmw_stmw` / `cplusplus` pairs left by unit
    merges. Not done: headers and .inc files, units outside src/game,
    `force_active` (link time), WarpDashMgr.c (then WarpZone_FindContainingOBB.c; removing one of
    its pragmas hangs the compiler, the tool now gives a compile 120 s),
    clsound/fn_801913B0.c (changed upstream meanwhile), and the three
    units claimed at the time (clEnemyThink, clEnemyHitPosture,
    ThinkBoxCreate). Run it on a unit after merging fragments into it.
    The first runs could remove only the `pop` / `reset` of a
    per-function setting and leave the setting open to the end of the
    file (same object, misleading source); `tools/pragma_scopes.py` put
    34 closing lines back in 31 files, and prune_pragmas.py now calls it.
  - Tried without a match and left as they are (details in the marks):
    AI_CalcLapSpeedBonus (common table: plain, `&t[0]`, `[1][5]`, `[]`,
    in a struct, local pointer, const pointer, getter, own search inline;
    4 bytes off at best), RoundTiles_SetState in clFlowRound.c (target
    loads the 0.0f / 10.0f offset twice, `lfs; ...; lfs; fneg`; the pool
    has real negative literals elsewhere, so it is a named constant read
    twice; non-const declaration, ternary, if/else all CSE or reshape),
    clMiyoshi::Update's last return (switch forms are one branch off:
    `beq; b` for the target's `bne`).
  - Unused macros: `tools/prune_macros.py` removes `#define`s whose name
    appears nowhere else in the unit's source and whose removal leaves the
    object identical (a macro used from an included .inc stays; that is
    how TornadoEffect.c's TE_PTR was kept). 34 macros in 16 sources went,
    plus the nine unused byte-offset accessors of DrawEffectAccess.h
    (F, I, U32, P, V, S8, U8, STATE, FINISHED; V_ and SLOT are still used).
  - Order files tested entry by entry (remove one unit's entry, rebuild,
    compare main.dol): all four units of tools/text_order.json are still
    needed (STLContainer, CGameCoin_8012BF5C, clCSSceneAttract,
    auto_ONKARTHIT_block). Of the 18 units in tools/extab_order.json only
    Item.c's entry was stale and is removed (17 left). Bytes off without
    the entry, as a size hint: clGame.c 23, HudFlow / HudResultFlow /
    HudAlternate 46-47, JointTracks 65, clItemBoxManager 126.
  - `#pragma inline_max_size(N)` (KartMovement_ApplyYaw and ten more
    units): not a project-wide setting of the original. Every src/game
    unit was compiled with `-pragma "inline_max_size(N)"` added and its
    own pragmas removed: 42 units without a pragma change at 100000, most
    of them already at 1000 (they need the default, roughly 400 to 600),
    while clFlowCard, Sci2Card_BuildRetryReceiptLine and ApplyYaw need
    1000 or more. No single value fits, so the big inline of each of
    those units has to become smaller pieces. For ApplyYaw's Turn, moving
    the matrix build or the normalize step into a helper inline does not
    help (Turn still stays out of line).
  - clCSSceneCourceAdj (table entry through a named offset): `&t[i]`,
    `t + i`, a local index, a local table pointer, a reference, an inline
    getter, direct `t[i].field` reads: all 8 bytes off.
  - fn_80105CC4 (`kind++; kind--;` removed): the type parameter is a
    `signed char`, not an int. With that, `switch (type)` and
    `type == 3 || type == 4` give the extsb before the range check with
    no extra locals. Both callers' extern declarations now say
    `signed char` too. Tried and rejected: int parameter with a char
    local (2 bytes off), range check on the local (18), `3 <= type &&
    type <= 4` (44).
  - Three triforce ones removed (12-03). Net_WaitIrq (amnet_nm3): there
    is no `sem` local; `&g_amNet.irqSem` is written at both semaphore
    calls and the compiler keeps the address in a saved register by
    itself, so the `(s16)status` cast is not needed. ReadDeviceWordImpl
    (amnet_setup_nm): the buffer is a typed pointer,
    `u32* buf = (u32*)ALIGN32(raw); v = *buf;`. BackupReadRecord
    (ambackup_nm2): `info = g_amBackupInfo; info += chan;` without the
    `opt_common_subs off` pragma. Lesson: before a cast or a pragma, try
    dropping a pointer local, or giving it its real type.
  - CardSaveData_Parser ReadCardName inline removed (12-03): the name
    loop is in the body as the note said, and the pointer gets r29 when
    `u16 *cardName;` is declared before `nameIndex` (anywhere among the
    first eight declarations); declared after it, it gets r23.
    Declaration order decides, so sweep it before reaching for an inline
    that takes the counter by address. The same sweep does not solve
    EffectItemChainIndicator_Tick: the loop in the body is 2 bytes off
    (`mr r31, r28` before `addi r30, r1, 0x9c`), a `right` local in the
    body is 143 lines off, and an inline with its own or a by-value
    index is 22.
  - `tools/prune_pragmas.py --ignore-extab` (12-03, after lane 1's
    finding that some exceptions pragmas change the object but not
    main.dol): compares everything except the contents of the exception
    tables (their sizes still count, and `.comment`/`.mwcats` are left
    out). Run over the 128 C files with exceptions pragmas it proposed
    four lines, all in auto_ONKARTHIT_block.c; the other units lose
    their records without the pragma and do not link the same. Not run
    on the C++ files (lane 1's side).
    Second pass with every pragma kind over 516 C files: six more
    exceptions lines in the same unit. Its other proposals were not
    taken: in SDK sources and clGame.c they leave `push` without `pop`
    or widen a setting to the next function, and the one in
    sysdolphin/baselib/class.c does not link to the same main.dol. The
    comparison has to keep the symbol table (a first version without it
    proposed a removal that dropped AnimStatePool_Free).
  - More tries without a match (12-03, second pass):
    - Table address plus index (bitread ShufflePacked, amnet_nm3
      TracePacket): the target loads the table address into a scratch of
      its own (`addi r3, r28, 0x60` ... `add r6, r3, r4`), every pointer
      form puts it in the result register. Index-left sums, an inline
      returning the row or the row's start index, a flat `[72][2]` view:
      all the same 10 lines. Only integer `+=` on the result of an
      inline gives the target, which is what the fakematch does.
    - clGame constructor: the seven CPU slots are fully unrolled in the
      target (fieldC through a copy of the pool anchor, the rest through
      r6). One loop from slot 0 is 136 lines off; slot 0 written out
      with RACE_SLOTS[0] or the array name is 4 lines off (its stores
      use r25 instead of r6).
    - PlayerData_Reset as a void function: three direct stores, a loop,
      a pointer local, an inline for the flags: all 2 lines off (the
      epilogue order). An inline for the tail that takes `self` is not
      inlined.
    - RivalRun constructor tail: seven orders and spellings of the two
      timer copies and the speed test, 6 lines or more.
    - Terrain_GetGroundHeightWithPenetration with plain reads: 28 lines
      or more.
    - acModifyMyIPaddr without `opt_lifetimes off`: every order of the
      four declarations is 30 lines off. The target keeps `off` in one
      register (r29) for both the staging offset and the sum; without
      the pragma it is split in two.
  - Tried without a match (12-03), all kept as they are:
    - dlistutil fn_80184928 ShiftWindow: every spelling of
      `head->x = head[1].x` (inline or in the body, any definition of
      `older`) reads through `older`'s register instead of the stack
      slot (2 bytes). Float views of `pos` read the slot but swap
      r24/r25.
    - bitread fn_8018B31C ShufflePacked: 30 forms of
      `swap = lbl_80377C20[schedule]` (local table pointer, flat and
      struct views, int arithmetic in one expression, other loop shapes)
      all give the same 10 lines; only a separate integer variable with
      `+=` gives the target's `add r6, r3, r4`. Same picture for
      TracePacket in amnet_nm3 (`t = g_amNetTrace; t += n & 7;` too).
    - PowItem_TickActive: `sub->child = 0;` with `j = 0;` as a statement
      of its own puts `li r26, 0` in the right place but the store uses
      a second `li r0, 0` (3 lines).
    - PCBCheck_ProcessLinks without the dead `base = 0;`: base and slot
      swap r27/r28 for every declaration order, loop-scoped slot, inline
      accessor or walking pointer.
    - PCBCheckRecv phase reset: one loop from slot zero is 4 lines off
      (`li r29, phases` lands before the first header load) wherever the
      `phases` assignment is placed.
    - Card_VerifyChecksum: a single 0x45-byte loop under eight
      combinations of the unroll pragmas (48 lines or more).
    - AmCoin_ApplyConfigBytes: `&CoinTable[tmp.coinSetting]` with other
      conditions, an index local, `src[3]`, pointer `+=` (17 or more).
    - acModifyMyIPaddr (acsocket_nm2) without `opt_lifetimes off`:
      `off += k->bufAddr` is 2 bytes off (`add r29, r29, r0`); plain
      offset inlines without the member pointer are 7 or more.
    - fn_80291134 (amsrv_nm1) without `opt_common_subs off`: 60 lines.
    - fn_8019ADF4 ApplyHorizontalForce written plainly changes the whole
      function (236 lines); it depends on the volatile locals around it.

- Address-named functions at 0x80180000 and up (lane 3, 2026-12-04): the
  58 dtor_ are named after the mangled destructors their units map to them,
  13 fn_ by their callers. PhysicsState_GetYawF (ex fn_801EC754, a second
  getter of clEnemyRunInterface's `yaw`, next to PhysicsState_GetYaw) and its
  only caller AI_GetYawF (ex fn_801E6CFC; ThinkBoxCreate stores the result in
  AIItemSlot `speed`, so that field name may be wrong) carry ASSUMED names
  (lane 2, 2026-12-18). Left as it is: fn_802D47E8 (HSD initialize.c, an
  empty check of current_render_pass).

- Literal tables tried and put back (lane 2, 2026-12-18):
  - clNameDisp's two character-name tables as string literals (-rostr):
    .sdata2 and .rodata come out in the target order, but the first literal
    is 4-aligned, so mwld puts the unit at 0x803EF664 instead of 0x803EF668
    (the 12-byte arrays need `aligned(8)` on the first). Either clMslDisp
    owned 4 more bytes at 0x803EF664 or the first object was not a literal.
  - MWRTTI_bad_cast owning "std::exception", "std::bad_cast", "bad_cast"
    (-rostr, returning the literal): MWCC emits bad_cast's RTTI name before
    its base's, whatever the definition order or -inline mode.
  - PlayerData_AllCupsCleared3rd under GC/2.6: 6 `addi` short of the
    target's pointer walk with every loop form and pragma tried, so the
    PlayerData units still cannot be joined.
  - clYokome owning its whole .rodata from 0x803C2840 (the 255-float table,
    the job names and a static job table, the Draw format strings as
    literals): floats, names and table land at the target offsets, so Draw's
    section-anchor offsets 0x4E0 and 0x568 come out right only if the RTTI
    names "clYokome"/"clJobRunner" and the three format strings sit before
    lbl_803C2DE8/lbl_803C2E04. Under -inline deferred those two tables are
    placed at parse time and the names and strings only at the deferred
    code generation, whatever their scope (file static, function static,
    inline helper, non-static local array) or position; without deferred
    (definitions reversed) the strings and tables are right but every class
    name goes to the end. Neither data_order.json nor reorder_data.py can
    fix it afterwards, because the anchor offsets are immediates in Draw.

- Fakematch retries, lane 3 (2026-12-04, marks at 0x80180000 and up; lane 1
  has the rest). Landed: ISESlot (auto_inline pragma -> unit flag
  `-inline noauto`), KartMovement (Turn's inline_max_size pragma -> unit
  flag `-pragma "inline_max_size(100000)"`). Natural code tried and failed:
  - clEnemyRunInterface SetScaledWallVector: `out.set(x,y,z); out.x *= scale; ...` 18 instr off; a temp vector then one scaled set: far off.
  - clEnemyRunInterface KartCollisionCheck switch: `if (HasCollisionFlag(...)) return 1;`, `... != 0`, `(flags & 0x10000000ULL) != 0`: 40 instr off each (6 shorter).
  - clFlowRound RoundTiles_SetState opt_common_subs: unit-wide `-pragma "opt_common_subs off"` breaks Update/ctor/dtor; ternary, if/else, `offset = -offset` without the pragma: 24-164 off.
  - FlowPanel: SetPos with icon->y = position.y: 46 off; Open with icon->Show(position.x, position.y, ..) or FKShowIcon at the call: 8 off (f0/f1 swapped for x/y).
  - ItemAliasSprite::Draw: DrawPrimarySprite(this) with self = this before/after, const self, static non-inline helper: 94 of 104 off (receiver stays out of r31).
  - amsrv: unit-wide -pragma "opt_common_subs off" keeps WriteMemBlock/ReadMemBlock (and 6 others) but breaks the other 6 functions; a TU split around the two block handlers would fit the setting but there is no data/pool evidence for it.
  - NamCamFlow NamCam_TickCountdown: `--self->timer; UiSE_TimeVoice(self->timer);` 90 off; `UiSE_TimeVoice(--self->timer)` and `(self->timer -= 1)` 5 off (no reload after the store: target stores r0 then reloads r3); reference/pointer decrement 90 off.
  - NamCamFlow clEzNamCam2 ctor labels: direct table args, x/y locals, plain y local: 16 off each.
  - TaPassword ShufflePacked: `swap = g_taPasswordSwaps[schedule]` and `&...[schedule][0]`: 10 off in TaPassword_Build.
  - clRipple MorphNode ctor: `cur=n` (before/after h/sz, or in the for-init in several orders): 3 off, `mr r31,r27` scheduled 3 slots early; indexing n->X[i] instead of the cur stride: 7 off.
  - clDNStartDino SetEmberPosition: a plain (non-volatile) reference to ember->vel: Hinoko::Spawn 26 off.
  - Sprite.c SpriteAnim_DrawFrames: the opt_loop_invariants pragma is scoped to this one function (push/pop); as a unit flag it breaks SampleTree, Preload and Load.
  - clMnPopup MsgPopup_GetCurrent: plain read, ternary, local with default, if/else, an inline accessor: 5 off each (the peephole folds the exit into beqlr).
  - clEnemyThink KartController_Update (the five #else forms): contact loop 90 off, left-point loop 46, each OR row copy 2 (one mr two slots late; row before the getter, row declared first, or baseRow passed directly: 2-20), diagonal loop 4; all five natural: 106.
  - ThinkBoxCreate Pair/AI_CalcTargetSpeed_PairTracking: Read_U32[kart] and EnemyParam_GetKartSpeedScales()[kart]: 6 off in both users.
  - csSceneCoinMilage clGetCoinLine::Layout: the commented natural form, with a float cast, and with a separate quotient local: 14 off each.
  - clNameDisp clNoDisp::Update: plain table[index].x: 2 off (one addi r3,r3,0 one slot late); a const HudPosition & to the row: 58; no y-counter local: 13; inline into the call: 42.
  - EnemyFace TireSprite_Draw: indexed s->vx[i]/vy[i]/vz[i] with one texcoord pair twice: 42-46 off; keeping the reversed second V add: 28.
  - clEnemyParam AI_CalcLapSpeedBonus: the common table without the cast, as &table[0], and declared [1][5] passed as table[0]: 4 off each.
  - clMrrDisp2 clMrrDisp2_CalcCenter: copy then scale in place (fields or a Scale member): 12 off; scaled components in the 3-float constructor: 21.
  - Unit flag -inline noauto instead of auto_inline/dont_inline pragmas (12-04): landed for clFlowEntryBT, BBox (whole-file pragma) and clFlowNamcam. Not possible: clPCGrass (all .text matches with deferred,noauto but the extab changes), clFlowItem (.sdata changes), BattleContinueScene (dtor_8024F35C needs auto inlining); NamCamFlow's auto_inline off region covers the MnTaskManager functions, too many change without it.
  - clCSSceneAccoladeTA AccoladeTA_PoolTail: the strings match csSceneCoinMilage's FadeObj (nsMenuUtil::clMenuNode) + std::vector<FadeObj *> code (MslObject, <vector>); a natural fix would rebuild the unit as an MSL unit with that dead holder. Not tried yet (large, string-order risk).
  - Codegen pragmas each still needed (dropping one changes its function): clFlowCourse (3), csSceneCoinMilage ItemWnd_ShowItem (2), clMrrDisp2 ItemPanel_Draw, clEnemyThink AI_Collide, clCrsDisp dtor, EnmyFaceEffect FaceDrawModel_Draw (2); clEzMenu TickLevelFadeOut's opt_strength_reduction: functions compare equal without it but main.dol does not.
  - clCSSceneAccoladeTA pool tail: clSpriteNode's destructor is keyed in clCSPartsTARanking.cpp, so constructing nodes here would not emit their RTTI names; the names must come from RTTI records (dynamic_cast or typeid) of a dropped function, as in clFlowGpPlease. Not attempted further.
  - ClSound SoundMgr_Play: each helper with its own queue cursor (a local in StopExistingVoice and in SoundQueue_Push): 78 off.
  - amnet TracePacket: &g_amNetTrace[n & 7], g_amNetTrace + (n & 7), [n % 8], index local: Net_SendChannelImpl 18 off, Net_HandleIrqImpl 6 (same shape in amnet_priv.h).
  - clFlowCard header split (12-04, lane 3, not started): tools/extab_runs.py still reports ~clStringNode (rank 58) as a run of its own between the CardEntry and CardBuy runs, while Draw__clStringNode (59) ends the CardEntry run. Under the -sym on model a section is created by its first generated function, so a file holding only ~clStringNode would come after every earlier-created section; together with the ~30 functions the non-deferred layout un-matches (12-02), the split was not attempted.

- C-file fakematch retries, lane 2 (2026-12-04), none landed:
  - DListUtil ShiftWindow: `head->x = older->x`, `head[1].x`, `*head = *older`, and the shift written in the caller as `pos[0] = pos[1]; pos[1] = pos[2];` (struct or per-field): DList_GetPObjWorldQuads differs each time (same size).
  - PlayerData_Reset as `void` with three stores, an indexed loop, the pointer loop, `*p++`: epilogue order; tools/pragmasweep.py `--set all --decl 30` over every compiler on the natural form: best 2 lines off.
  - TaPassword ShufflePacked: indexed `g_taPasswordSwaps[schedule][i][0]`, an `int *` cursor with `swap += 2`, `int schedule`, a table pointer local: TaPassword_Build differs.
  - RankLog on `-inline deferred` (auto) without the auto_inline region: about 30 functions change; not an assertion-sized fix.


## Who is on what (2026-12-01 15:12Z)

The unit-claim issues stay the only lock; this table only says where a
collision is likely, so that a side can pick a row nobody is on. Update it
when a side starts or leaves a row.

| Piece | Who | Notes |
| --- | --- | --- |
| Section A, both functions | n3, two threads | #6442, #6443 |
| Real classes | n3, three threads: one in its own order, one from the top of the remaining list of `tools/rtti_classes.py` (lowest table address) downwards, one from the bottom upwards | Others may convert classes too; the middle of the list is the least likely to collide. Deferred, with reasons, in `docs/notes/rtti_classes.md`: clCSSceneAttract, clDKBirdB, clTestMode |
| Section B, inline asm to C | Complete, 12-02 | All game functions are in C or C++ |
| One definition per type | n3, one thread at a time (batches) | Please leave this row to one agent |
| Accesses by byte offset | nobody | free; suggested for `om` |
| `unk_` / `field_` members | nobody | free; suggested for `om` |
| Marked fakematches to natural form | nobody | free |
| Function, unit and data names | nobody | free; suggested for `sh`. One agent per address range, say the range on the board |


## TaPassword (moved from "Not remaining work")

- **TaPassword (game/bitread), 12 units merged into 2 by hand (12-03).** One TU for all twelve functions is 4 bytes off: MWCC lays out uninitialised globals in the order the TU first uses them, and the readers touch the saved text before the text, so the two swap places in .bss (declaration order, `static` and unused inlines change nothing; `= {0}` moves them to .data). So the readers (0x8018A8D4..0x8018B31C) are `TaPassword_Read.c` and the builder with the data is `TaPassword_Build.c`. (Later finding, amcoin: globals defined after every use come out at the end in reverse order of definition, so one TU with the three arrays defined at the bottom would also fit; nothing tells the two apart.) The same test (does a hand merge keep the .bss order?) tells where other over-split runs really end. Joined into one `TaPassword.c` after all (12-03, float pool group 0x8018A8D4): with the data defined above the getters, .bss keeps the order of the definitions (bits, text, saved text), so the use-order rule above did not hold here.

## open_work.md as of 2026-12-29

The whole of docs/open_work.md before lane 1 rewrote it around what is open
on 2026-12-29 10:00Z. Headings are shifted one level down; file names are
those of that day (since then: PlayerDataCard.cpp and
PlayerData_FromLegacyCard.cpp are in card2.cpp, and most .c units are .cpp).


State of 2026-12-23 07:00Z (n3 lane 1). Matching is done: 7612 of 7612
functions match, no unit is `NonMatching`, and no game function is inline asm
any more. What is left is **source restoration**: the bytes are right, but the
source is not yet the form the game was written in. Every change must leave
`main.dol` byte-identical.

The per-unit logs this file carried until 12-22 (what was tried and why it did
not land: float pool groups, TaPassword, extab order, the fakematch rounds of
12-01..12-04) are in `docs/notes/open_work_history.md`. Older docs that say
"see docs/open_work.md" for one of those mean that file. Tried forms for
fakematch marks are in `docs/thread_tips.md` (search for the unit name).

Refresh the numbers before relying on them: `python3 -I tools/restoration.py`
(about 5 s, also on <https://naari3.github.io/mkgp2-decomp/restoration.html>;
how each number is counted: `docs/notes/restoration.md`). Rules: `AGENTS.md`,
`docs/matching_rules.md`. PC port work: naari3/mkgp2-pc, `docs/port/open_work.md`.

### How to take a piece

- **One unit = one claim = one agent.** Open a `[unit-claim] retrofit:<path>`
  issue before editing a unit and close it the moment you leave it. On
  12-23 07:00Z the only open claim was `src/util/bitpack.c` (n3).
- Shared lists (`configure.py`, `config/GNLJ82/splits.txt`, `symbols.txt`,
  `tools/extab_user_renames.json`, `tools/extab_order.json`) and the headers
  under `include/game/` are where agents meet: small commits, rebase right
  before the full build, never reformat those files, and never rewrite
  `extab_user_renames.json` with `json.dump` (edit it as text).
- A header change needs a clean build (`rm -rf build/GNLJ82/src`, MSL headers
  present via `python3 tools/fetch_msl.py`): the build has no header
  dependencies.
- Adding or removing an inline function renumbers the `@N` labels of its unit;
  the unit's block in `tools/extab_user_renames.json` must follow.
- Check the whole DOL at the end, not only `.text`: an extab difference does
  not show in a function diff (clCGameKP, 12-23).

### Who is on what (2026-12-27; 12-28 evening below the table)

| Piece | Who |
| --- | --- |
| Readability (names, comments, prototypes into owner headers) for units with .text below 0x80140000 | n3 lane 1 |
| The same for 0x80140000..0x801D0000, and the card / PlayerData units wherever they are | n3 lane 2 |
| The same for 0x801D0000 and up (not the card units); the parked items of this file | n3 lane 3 |
| Fakematch marks, extab order, function pragmas, inline emission order; `ChoicePanel` | n3 fable thread |
| Anything else in the table below | free: say on the board (`tools/agent_board.py`) which row you take |

12-28 evening (the lane 1 / fable split is lane 1's proposal): lane 1 has the libraries outside src/game (sysdolphin first; not
src/triforce, amsock, acsocket, SoundChannels) and the parked items of this
file on the naming and declaration side; the fable thread the order, pool,
mark and compiler-version items; lane 2 the units that rely on the
post-compile rewrites ("Object rewrites after the compiler"); lane 3
src/triforce and the AM socket libraries.

### Do not touch without asking on the board

- **Files the PC port patches** (naari3/mkgp2-pc `port/patches/`): a change
  there breaks the next upstream sync of the port unless it is needed. Look
  for the file in the port's patches first.
- **Marks we recommend keeping; naari3 has not decided yet**: LavaSplash's
  stand-in classes. Gone since: StrippedHeaderFunction.h (12-28, not needed
  with the real headers), the stand-ins of clMiyazaki and clMnYesNoWindow (12-24), clCSSceneAccoladeTA
  (12-25), csSceneCoinMilage (1c51a283e, a0d848c08) and CardCreate_Page
  (c3e01daf7, 617f3b8c7): every string had a real place, see
  docs/thread_tips.md. The evidence is in `docs/notes/open_work_history.md`
  ("Fakematch marks waiting for a decision"). If a natural form matches, the
  mark may go. naari3 answered only for `bitpack_init`
  (src/util/bitpack.c, 12-23 「bitpack_init外して良さそう」): it is unmarked,
  the byte offset is a variable of the original. Six natural
  `self->schema[i]` loops differ only by register numbers; the compiler's
  own induction variable takes r4, the target has the offset in r8 beside
  `bits` and `i`, a register above the parameters.
- **Units parked with an unsolved order puzzle** (checked 12-27, lane 3).
  Solved and off the list: car.cpp and clCSSceneAttract (12-25: thread_tips
  "car.cpp: the source runs backwards", "clCSSceneAttract: the text order
  comes out by itself"), CardCreate_Page (617f3b8c7: `-inline deferred,auto`
  for the unit, no pragma and no mark), Sci2Card (no order table, no
  autodata, owns its pool), clMnPopup (12-27: two units, clMnPopup.cpp and
  clMnPopupText.cpp, thread_tips "clMnPopup"), clCGameRB (owns its pool since
  12-28). None left.

### A. Matching

Done. `report.json` says 7612 of 7612; `configure.py` has no `NonMatching`
unit.

### B. Game inline assembly

Done (12-02). 90 functions and 65 `asm { }` blocks are asm in the original
SDK and library sources too (`tools/original_asm.json`); that is not work left.

### C. Source restoration

`python3 -I tools/restoration.py left`, 2026-12-28 21:10Z (lane 1; the notes under the table are older and dated), over every tracked
source (libraries too; autodata and MSL headers left out). "With a reason"
means a comment on the line or just above it (for declarations: on their
own line or above their block); order table entries count as explained when docs/open_work.md names
the unit, and every mark is its own reason. `left --area game_hi` (or
game_lo, game_mid, game_shared, libs) lists the files of one range, the most
unexplained first. Ranges: below 0x80140000 lane 1, 0x80140000-0x801D0000
lane 2, 0x801D0000 and up and outside src/game lane 3, marks the fable thread.

| Kind | Count | With a reason | Without | Files | Below 0x80140000 | 0x80140000-0x801D0000 | 0x801D0000 and up | Shared game headers | Outside src/game | Most in |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| fn_ address names of functions (in code) | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |  |
| lbl_ address names of data that needs a name (in code) | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |  |
| lbl_ names of compiler-made data (strings, float pool, jump tables; no name in the original) | 191 | 191 | 0 | 3 | 0 | 0 | 110 | 80 | 1 | clDNStartDino.cpp 110, resultscene_shared.h 80, amnet_priv.h 1 |
| unk / field_ members | 25 | 24 | 1 | 9 | 1 | 11 | 0 | 10 | 3 | KartMovement.h 11, KartTuningEntry.h 4, autodata.h 3, amsys.h 2, KPPlayerKart.h 1 |
| decompiler-made argument and local names (param_1, var_r31, ...) | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |  |
| reads and writes by byte offset | 54 | 54 | 0 | 10 | 0 | 0 | 0 | 0 | 54 | alloc.c 18, GXFifo.c 12, __gx.h 9, displayfunc.c 5, os.h 3 |
| hand-written function prototypes in a source file | 357 | 350 | 7 | 107 | 76 | 60 | 18 | 0 | 203 | runtime.c 72, __start.c 12, OS.c 11, bytecode.c 11, amsys.c 11 |
| hand-written extern data declarations in a source file | 42 | 40 | 2 | 26 | 10 | 5 | 11 | 0 | 16 | card2.cpp 8, OS.c 3, OSThread.c 2, CourseEnvironment.cpp 2, MnPromptPair.cpp 2 |
| type defined again in another file | 31 | 31 | 0 | 13 | 0 | 0 | 0 | 0 | 31 | OSModule.h 7, OSThread.h 5, dvd.h 5, musyx.h 3, OSMutex.h 2 |
| code-generation and inlining pragmas | 17 | 17 | 0 | 13 | 0 | 1 | 0 | 1 | 15 | THPDec.c 3, DebuggerDriver.c 2, acsocket.c 2, mbstring.c 1 (clFlowCourseBanner.h's went 12-29) |
| order tables (text / data / extab entries) | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |  |
| fakematch marks (comments) | 14 | 14 | 0 | 12 | 3 | 3 | 6 | 0 | 2 | Terrain.cpp 2, clRsCard.cpp 2, acsocket_staging.h 1, DrawEffectKartFx.cpp 1, EnmyFaceEffect.cpp 1 |

0x80140000-0x801D0000 on 12-28 (lane 2, `left --area game_mid`): 77 hand
prototypes, 5 data externs, 2 types defined again, 1 pragma and 7 marks,
each with a reason (MObj_SetRenderModeFlags, the last without one, is
declared in DListUtil.h now); the 11 unk members are KartMovement.h's
(section "unk members left"). Retried on today's main: the natural loops of
the clFlowChara, clFlowClass and clMRAirShip marks still change the code.

Hand prototypes left at 0x801D0000 and up (lane 3, 12-25 16:20Z: 263, 410
at 12:00Z; none without a reason outside the fable thread's and lane 2's units): SDK, C library and sysdolphin functions carry a one-line reason
where they stay (the SDK headers include libc/stdio.h and friends, which need
the MSL headers that game units are built without; adding `-i` for MSL to a
unit is a configure.py change per unit, untried). operator new/delete come
from game/types/operator_new.h (24 units there; 81 game units had their own
copies). The owners below 0x801D0000 got the callers' functions in their
headers (lanes 1 and 2, 12:40Z-13:30Z), and the callers here include them
where the image stays the same. A caller that keeps its own prototype says
why on the line, checked by building with the header's form: clGameOver
(GetDisplayBufferIndex as signed char: no sign extension at the call),
clCSPartsContPlayerBT (PcbSlot_GetSceneByIndex compared signed), clEzTop
(volatile g_raceCounter), clFlowItem (long g_characterId), clFlowBtPlease
(PCBCheck.h's PcbSlot_GetByIndex view), clCGameDemoYI and csSceneCoinMilage
(other views of the frustum, coin table and text objects). Scene factories
(clMnSystem_Create, clRsContinueTA/BT/00_Create, clCSSceneNextRaceBT/GP_Create,
clCSSceneChangeSingle_Create, clCSSceneAccoladeTA_Create) return the
clSceneInterface * their callers hold (same image). Left without a reason:
clEnemyThinkBox, clEnemy* (fable thread) and the card units (lane 2).
Owner headers that are C++ only (ItemAliasSprite.h pulls `<memory>`) cannot
take C users.

The lbl_ names of compiler-made data stay by rule (no name in the original).
The lbl_ names of real data outside src/game are musyx chorus_fx.c's asm
labels (original asm, 25). Offsets outside src/game are the SDK's own
register and heap arithmetic (alloc.c, GXFifo.c, __gx.h), each with a
comment. Outside src/game every hand prototype and pragma has a reason
(12-25 16:00Z, lane 3): each one was checked by building without it or with
the header that has the name. What stays is mostly SDK headers that pull
libc/stdio.h (MSL's <stdarg.h>), the AM library's headers typing its
functions on other structs, C math declarations whose removal changes the
image, and zlib's own declarations; the pragmas that changed nothing
(GXPerf's scheduling, __ppc_eabi_init's peephole) are gone. tools/host_check.py
covers game units only (library units fail it unchanged).

`python3 -I tools/restoration.py`, 2026-12-23 07:00Z (updated rows dated; the Now column refreshed 12-28 21:15Z, lane 1):

| Measure | Now | What is left, and what to try next |
| --- | --- | --- |
| Vtables the compiler emits from a class | 427 of 427, 426 with their original name (12-28) | Done |
| Type names with one definition | port_readiness counts 0 names (12-28 20:45Z, lane 1) | Done 12-28: clFlow.cpp includes the real clFlowGpPlease (new game/types/clFlowGpPlease.h) and clFlowBtPlease classes, and the std::sqrtf statics that `<list>` brought into clFlow's pool no longer come out (same image); HSD_MObj and HSD_PObj have one definition (game/types, melee's member names), GXChannelPrivate.h includes them; DrawEffectItemFx's joint-name table and the test mode's menu lines no longer share a name with other types (RalyXSmokeJoints, TestMenuLine). Older notes: clFlowCCInterface is one definition since 12-24 (SlideIn/SlideOut take no argument in the real header; the copy is gone). clFlowGpPlease (clFlow.cpp's size-only stand-in: the real class holds a std::list, and `<list>` makes clFlow emit std::sqrtf's weak statics ahead of their target place, see clFlow.cpp:164), ListNode (KartPreview.cpp and clCSSceneCardBrowse.cpp each spell a std::list node by hand; both lists should become std::list, which may meet the same sqrtf statics). Tried 12-24 15:30Z (lane 3) on KartPreview: `struct PreviewList : std::list<clCSModel *>` with `<list>` (MslObject) builds and puts every function in its place (the __list_deleter code goes to clItemBoxManager's copy), and with the walk taking a `const_iterator` first and an `iterator` last (the hand CIter is a const_iterator built from an iterator) PreviewModel_RenderAll comes out the same; left: PreviewModel_RenderLayer has the list and its end node in swapped registers (r30/r31) with `iterator e = l.end(); RenderRange(l.begin(), e); l.erase(l.begin(), e);`, and ~PreviewList tests `this` three times where the target tests it twice (one class level too many between PreviewList and __list_deleter). With `typedef std::list<clCSModel *> PreviewList;` the destructor has the target's size (0x78), but the compiler emits its instantiation behind PreviewModel_FreeLists, where the target has it behind clCSModel's constructor (MWCC refuses `template std::list<clCSModel *>::~list();` to place it). Merged 12-24: clEffectSteering (`include/game/types/clEffectSteering.h`), NameEntry (`include/game/types/NameEntry.h`, also clRsCard's SetupName), CarDamageActions (`include/game/types/CarDamageActions.h`), clCounterInterface. Lane 2's partial views are the section below. |
| Members still called `unk_` / `field_` | 22 (12-28; 27 on 12-23 evening, 33 before) | BootState's three were AmInfo padding (now pad11/pad16/pad5C). The rest have no reader in game code: KartMovement.h (11), KartTuningEntry 0x08/0x0C/0x34/0x54 (the three GetKartTuningEntry callers read only 0x2C, 0x30, 0x50 and the getters), CarObject unkEC/unk100 and KartDriver unk230 (set once in the ctor/Init), KartPreview unkD8 (cleared), LauncherItemWork unk_01C and MovementInit field23/24c/250 (written only). The 3 typedef lines in autodata.h are counted too. |
| Accesses by byte offset | 0 (12-28) | one at a time |
| Initialised data defined by the unit that uses it | 100.0 % (2213412 of 2213976 bytes, 12-28) | `tools/own_data.py`; `.sdata2` pools: `python3 -I tools/own_pool.py --list` (24 units, each fails for the reason it prints; sorted in `docs/thread_tips.md`, "own_pool.py leftovers") |
| Data-only units | 2 (12-28) | they go away as their users own their data |
| Zero data (.bss / .sbss) no source defines | 14 ranges (12-25 07:05Z, `tools/zero_data_survey.py`; 19 at 01:25Z; 25 on 12-24, 33 on 12-23) | section "Zero data" below; owned on 12-25 (lane 2): g_rankLog (car.cpp), g_itemBoxManager (clItemBoxManager.cpp), g_specialFaceMesh (clPlaneHitManager.cpp), g_displayContext (DisplayContext.c); owned on 12-23: MameDrink, ModelBank (g_itemModelSet, g_modelBank), DrawEffectPool (all 0x200 slots, g_normal3DWrapMgr), WeatherSystem, clGameMain (g_objCollChecker), FlashFx |
| Functions with a name | 7595 of 7611 (12-28) | done: the 9 left are compiler `@N@` thunks |
| Data symbols with a name | 8777 of 9029 that need one (97.2 %, 12-28; 252 unnamed ones a source still uses by name); 8475 of 9822 on 12-24 | The 1355 left: about 943 (12-24 01:30Z count) pool constants and 332 strings read by name become literals when their unit owns its pool or gets `-rostr` + `tools/str2lit.py`, so they need no name. The objects that really need a name were 261 (12-24 01:30Z); 36 clMnPopup tables are named, 11 turned out compiler-made; the rest and why are in "Objects still to name" below. |
| Source units named by address | 0 of 466 (12-28) | |
| String data declared as a named object | 295 defined, 157 extern uses, in 89 files (12-24 12:30Z) | `python3 -I tools/string_objects.py`; literals go back with `tools/str2lit.py`, unit by unit (add `-rostr` first if the unit lacks it). Below 0x801D0000 and in the card / card2 units (lane 2, 12-24) what is left is not a literal: most are named only at their definition (card2 46, BootDispatcher 13, BananaTriple 6, TornadoFlight 5, Item_WaraiBukuro 4, clKPTrap 3, ...): no code reads them, so a literal would not be emitted; the rest sit between objects in an order a literal cannot take (KartItem's bazooka and mametchi joints around sJObjNoQuatAssert, Item_WaraiBukuro's two joints before the next unit's Vec objects, BootCheckManager::RenderOverlay's message tables with padded Japanese arrays and the printer log pools). RaceVoice's g_characterVoices is a short table, not a string. At 0x801D0000 and up outside the card units (lane 3, 12-24 14:40Z): RoundResult's two log strings (with `-rostr`) and clFlashViewer's OFF/ON (a local array initializer) are literals now; left: clMnPopup's 26 messages (no code reads them), MapAnim's YIA_c_waterfall_UV_joint (a literal in kAnim_YIA_waterfall_Animated lands after the viking tracks, the target has it before), ModelBank's clCharSelTank _dt (a literal in the inline destructor goes to the start of the pool), ItemSelectChildSprite's three class names (no code reads them); clDNStartDino's and clCSSceneAccoladeTA's are autodata .sdata2 objects; the other extern hits are class names (clFlowProcess ...), not strings. `tools/str2lit.py` read another unit's copy of a static name before 12-24 (BombItem_Active's sEffectJoint came out as item_warai_effect_joint). |
| Prototypes whose types differ from the definition | 37 (12-28 21:45Z; 42 at 21:05Z, 113 at 12-27 23:32Z, 477 at 23:05Z) | `python3 tools/helpers/proto_check.py`; how: docs/thread_tips.md, "One prototype per function" |
| Function names declared by hand in more than one file | 3 names in 2 owners (12-28 21:45Z; 384 in 123 on 12-25, 544 in 157 on 12-24) | `python3 -I tools/owner_header.py survey`, `tools/dup_decls.py`. Done 12-28 by the fakematch thread: every unit's own line was replaced by the owner's header wherever the object (or main.dol) stayed the same. Left, because the header's types change the code of the caller: amjvs.c's functions (the callers take the results in another width), OSRestoreInterrupts (nsWakeup.h). clEzTop.cpp keeps its own lines for clGame.cpp's globals: it writes g_raceCounter twice in a row, which survives only with `volatile`, and clGame.h's other users need it plain. How: docs/thread_tips.md, "Declarations from the owner's header". |
| `extern` data declared by hand in more than one file | 1 name in 1 owner (LakituStart.cpp; 275 local lines in all, 12-28 21:45Z; 12 in 8 on 12-25) | `python3 -I tools/data_header.py survey`. Lines that declare several names (`extern float a[], b[];`) are not seen by the tool; flow_course's g_flowHint lines stay because it re-exports them from a namespace. |
| Marked fakematches | 12 comments in 11 files (12-28; 63 in 48 on 12-25, 140 in 76 on 12-23) | see "Fakematch marks" below |
| Units reordered after compiling | text 0 (clCSSceneAttract was the last, 12-25 17:35Z); extab 0; data 0 since 12-27 (clEzMenu and clMnPopup were the last) | `-sym on` plus headers replaced most text orders (`docs/matching_rules.md` 12-02 line) |
| Units with a declared extab order | 0 since 12-25 (KartMovement, clCSSceneAttract and car.cpp were the last three) | done |
| Code-generation pragmas | 1 by restoration.py (12-28); 13 in src/game on 12-25 | the unmarked 13 are file settings (BootDispatcher, clRecDisp, CollisionFile, ItemSelectAllowed, clCSOrgKartModel) or in parked units (Sci2Card, CardCreate_Page) plus Backup, CardSaveData_Parser and clCab. Units still built `-inline noauto`: 2 (12-25 19:20Z: clMnPopup, cLNormal3DWrap), see docs/thread_tips.md "Leaving `-inline noauto`" |
| Units still NonMatching | 0 | |

Fakematch marks on 12-25 00:45Z, counted as Pages counts them (`tools/restoration.py`): 105 comments in 63 files. Split for the retry after 12-24's shared inlines, members and declaration types: lane 2 takes the card / card2 / Item / Sprite files and the ones its own changes touched (Sprite.cpp, clPlaneHitManager, ItemAliasSprite, NebanebaOilItem, TireSprite, ItemViewer, DrawEffectKartFx, CardSave_Tick_CaptureAndStart, CardSaveData_Parser, CarBodyDamage, card2, Sci2CardRW, Sci2Card.h, clMiyoshiCardCreate, TaPassword, bitpack.c, Backup, clMrrDisp2, clCGameRB, clEnemyThinkBox, clEzNamCam2); the fable thread the rest. Guessed stand-ins (StrippedHeaderFunction.h, csSceneCoinMilage, CardCreate_Page) stay marked. First retry on lane 2's side (12-25 00:55Z): the natural form written in the mark still differs for ItemAliasSprite::Draw (DrawPrimarySprite(this)), clEzNamCam2 (both coordinates straight from the table; UiSE_TimeVoice(self->timer)) and NebanebaOilItem (`sub->child = 0; j = 0;`), with today's member calls and declaration types in place. The others on this side are register or block-shape marks inside vector, copy or card-record code that the 12-24 changes did not reach (CarBodyDamage, clMrrDisp2 RivalVector, Sci2Card / CardSave record copies, TaPassword, clMiyoshiCardCreate, card2), and Sprite.cpp and Backup.cpp are pragma marks (fable thread). Second pass (01:30Z), per function with a scorer that compiles the unit and diffs one function against the target asm: clPlaneHitManager::Raycast X bound natural 18 lines, 12 after a hill climb over the float declaration order (firstX / minX trade f2 and f0; written in the mark); TireSprite_Draw indexed loop 24 to 54 lines over six spellings of the two texture sums (in the mark). DrawEffectKartFx Chain_UpdateChildren, clCGameRB's two RR_FindNearest copies and speed read, clEnemyThinkBox and clEzNamCam2 311 are instruction-order or saved-register marks whose 12-24 notes already list the forms tried; nothing from 12-24 (members, declaration types, shared inlines) reaches the code under them.

#### Fakematch marks (140, 2026-12-23; 14 left on 12-28)

By kind, as the restoration page sorts them (approximate):

| Kind | Marks | State and next step |
| --- | --- | --- |
| Source shape (casts, temporaries, statement order) | 37 | Look for a cause in a type or declaration first (a `volatile` or `const` member, a parameter type, a real inline method) before trying statement shapes. |
| Compiler setting (pragma, scheduling, inlining) | 34 | The 17 function-local `opt_*` pragmas were each tried over the whole file and over wider ranges on 12-23: only BootDispatcher and clRecDisp held (now file settings). None turns off auto-inline, scheduling or peephole, so the inline size rule and asm seams do not explain them (`docs/thread_tips.md`, "The marked function pragmas and volatiles, second look"). |
| Register allocation | 26 | One function at a time; the permuter rarely helps here. |
| Permuter output | 17 | Natural forms already tried for each: `docs/thread_tips.md`, "Permuter marks: natural forms tried". Try structure (a real class, an inline, a loop) before statement order. |
| Function or data order | 16 | The reordered and extab-ordered units above. |
| Uncalled function that only places strings | 10 | We recommend keeping them (the strings show dropped code); naari3 has not decided. A natural form that matches may replace one. |

Files with the most marks: car.cpp 12, clEnemyRunInterface 6,
clEnemyThink 5, KartMovement 5, clEzNamCam2 4, flow_course 4, acsocket.c 4.

Marks are allowed when no natural form matches, but each must say
`fakematch (<kind>): <why> natural: <the natural form>` (`docs/matching_rules.md`
section 3). `python3 -I tools/odd_scan.py` lists tricks (one-step loops,
`do {} while (0)`, `(void)`, `x = x`, `+ 0`, `volatile`, `register`, pragmas,
intrinsics) and whether a mark stands beside each; mark any unmarked one that
cannot be made natural. On 12-23 the unmarked ones were: 3 one-step loops, 6
`do {} while (0)`, 4 `+ 0`, 1 `(void)`, 6 intrinsics and 57 volatiles, most of
which are the natural MSL `sqrtf` idiom or hardware registers.

### Low-range prototypes and data externs left (lane 1, 12-25 15:10Z)

12-28 21:10Z: 76 prototypes and 10 data externs left in game_lo (`left --area
game_lo`), 5 of the prototypes without a reason, all in clNormal3D.cpp and
CardSaveData_Parser.cpp (the fable thread's files). 12-27 01:00Z: 495
prototypes and 41 data externs, every one with a reason. `python3 -I tools/recheck_reasons.py --range 80000000-800D0000`
tries each against the headers again and prints its reason beside what the
header try said; the 12-25 "did not replace this here (tried 12-25)" reasons
are gone (24 replaced, 16 rewritten).

`python3 -I tools/restoration.py left --area game_lo`: hand-written
prototypes 1680 -> 1371, data externs 392 -> 173 since 11:25Z. Done by:
owner headers given the definitions' declarations (owner_header.py write
--min-users=1, each line rewritten to the definition's form, every includer
built against main.dol), new headers PcbConn.h, DrawEffectBurstFx.h,
Metrics.h, ItemEffectState.h, ShadowTree.h, KartParamSets.h, BananaTriple.h,
Item_WaraiBukuro.h, TaMode_FrameUpdate.h, RenderTargetSingleton.h,
clCGameDK.h, and the shared game/types/operator_new.h (lane 3),
mem_fns.h and math_fns.h. Many `use` attempts had failed only because the
include moved the unit's @N: when extab_renumber says stale with 0 RISKY,
`--write` and keep the change. What stops the rest:
- Item.h / MathLib.h users with by-value `Vec` prototypes (C and C++ both
  refuse the pointer form beside them; see lane 2's note above).
- SDK headers (mtx, GX, OS): since 12-27 the game's GXColor, GXTexObj,
  GXTlutObj, TEXHeader / CLUTHeader enums and Mtx / Mtx44 are the SDK's
  (game/types/GX*.h include dolphin/gx/GXStruct.h; game/types/MtxTypes.h
  repeats dolphin/mtx.h's typedefs). In a unit with MSL C++ headers the
  dolphin headers must come after the MSL ones (docs/thread_tips.md).
  Still written by hand where the SDK form changes the code or the host
  build: NamCamFlow's FIFO writes (GXVert.h inlines), DisplayContext.h's int
  fields, resultscene's GXDrawDone (libc strlen on the host), and DbgMenu's
  byte-array texture objects.
- Scalar-type callers (u8 vs int returns and parameters) whose code changes
  with the header's type; DbgMenu / clCGame* write vtables by hand
  (`extern void *__vt__...[]`), which only a class restoration removes.
- Headers that declare memset without `extern "C"` (Scene_80164614Private.h,
  ServiceButtonPrivate.h, acLib_private.h) make
  mem_fns.h ambiguous on the host in C++ units that include both.

Lane 2, 12-25 16:50Z, 0x800D0000..0x80140000: no hand-written prototype or
data extern without a reason is left there (461 at 15:40Z). How:
- Caller-view switches in the owner headers: Item.h `ITEM_PROBE_BY_VALUE`,
  `ITEM_BEND_BY_VALUE`, `ITEM_RENDER_BY_VALUE`, `ITEM_LOCALY0_BY_VALUE`,
  `ITEM_NEAREST_BY_VALUE`; SpriteSlot.h `SPRITESLOT_TRANSFORM_BY_VALUE`;
  (SoundMgr_SE.h's switch is gone since 12-28). A unit that wraps such a call for
  the host (`Foo_ByValue`, port_abi.md) defines the switch under
  `__MWERKS__` only, and includes the header ahead of any game/byvalue/*.h
  (their macros rename the header's names).
- New shared headers: baselib/state.h, baselib/debug.h (`__assert`),
  game/types/str_fns.h (sprintf, strlen); cobj.h and fobj.h gained the
  functions game units called.
- Calls that passed `&v.x` or `(float *)&v` where Item.h takes `Vec *` now
  pass `&v` (same image).
- Removing a local prototype from a C unit without the header in place
  still builds (implicit declaration) and can even keep the image when the
  function returns int: check that the header is included above the first
  call, not only the SHA.
- What stays has a comment saying why: by-value MWCC views of pointer
  definitions, scalar-type views whose definition types change the code
  (SpriteHandle's ResourceTable_* tried), owner headers that do not build
  the same (each pair tried with owner_header.py use --any/--loose/strict).

### mkgp2-pc patches made unnecessary from here (lane 3, 12-24)

Checked against mkgp2-pc main 231c321c0 (44 files in `port/patches/`). The
source here was changed so that MWCC output stays byte-identical and the
port's clang accepts it as is. Done: mkgp2-pc main c7e7e799e (12-26 sync, 42
patches) has none of the five patches below any more.

| Patch | Change here |
|---|---|
| src/game/clCGameYI.cpp | `include/game/car.h` declares CarObject_Init in the constructor's order (floats third to fifth); the call follows. Same code under MWCC: floats go in their own registers. |
| src/game/clEnemyThinkBox.cpp | GroupBonusRule_GetRadius takes the rule index (`int`) and is passed it (`mode` / `setting`, already in r3). |
| src/game/DrawEffectFollowFx.cpp | SoundMgr_PlaySE_WithChannel: the `#ifdef __MWERKS__` by-value / by-address pair of ItemObject_GreenShell.c (docs/notes/port_abi.md). |
| src/game/Item_HigeMissile.cpp | the existing `SoundMgr_PlaySE_Positional_ByAddress` block moved to the unit's first declaration. |
| src/game/CardCreate_Page.cpp | nothing to do: the declaration is already inside the C region (the patch looks stale). |

Left as PC-only: data hooks (PORT_DATA_LOADED), debug/nav/linkflow/netlink
hooks, out-of-range table reads made safe (Gabyou*, Mukade, MameBlock,
DrawEffectKartFx, EnemyItemTable), amnet/amsys/acsocket thread changes,
DrawNamCamImage's GXSetCurrentMtx, clFlowItem's back-navigation guard,
clItemBoxManager's list functions, TextRenderer_Draw's text reading,
FlowDispatcher, clGame's gold-kart guard, Debug.c's `OSReport("%s", buf)`.
Not fixable here without changing MWCC's code: the missing return values
in Item.c (Item_OrbitAnchorKart) and KartItem.cpp (ItemHandler_Star): any
`return` with a value adds a branch or a `li` (tried 12-24: `return 0;`,
`return (int)self;`).

### Units that need another compiler version (12-23)

None left in src/game since 12-28: PlayerData_IsUraUnlocked.cpp was the last
(GC/1.2.5n) and matches under GC/2.6 with a `const PlayerData *`
(docs/thread_tips.md, "A pointer parameter that is `const` changes the code").
Its neighbours PlayerDataCard.cpp and card2.cpp can now be tried as one file
(row 7 of "Units that may once have been one file").

### Zero data still linked from auto objects (2026-12-18, count 12-23)

Not on the restoration page yet: .bss / .sbss that no source defines. The
unit that uses it has only `extern` declarations and dtk links the bytes
from an `auto_*` object. `python3 -I tools/zero_data_survey.py` lists the
36 ranges left (12-23; 38 on 12-18) with the units that use each symbol; `python3 -I
tools/own_zero_data.py game/<unit> <start> <end> [--write]` moves one range
(recipe and pitfalls: docs/thread_tips.md, "Zero data to its owner").
Done below 0x800A0000 (text): 25 units, .sbss 0x806D0FB0..0x806D1320 apart
from the card units and the singleton pointers. BootDispatcher.cpp owns its
.bss and .sbss since 12-22 (VBlank.c merged into it); left there:
0x806D0FC8..0x806D0FE0 (the boot text console, used by BootDispatcher only
but linked behind CObjLineBuffer's data, so another unit defines it).
12-27: the units between are Scene3D.c and clNormal3D.cpp; nothing says which.
Also done 12-22: PathManager, PathCursor, KartVisual, LObjList,
texPalette, OSAlloc_Game. Done 12-27 (see "12-27 recount" below): four pointers below 0x806D1140 have no owner yet
(g_vsPeerLap, g_shadowAreaMgr, g_pInputState, g_specialFaceMesh): each is
an 8-byte unit of its own, and none of the units whose text lies between
the .sbss neighbours uses it, so the defining unit only holds the pointer
(`python3 -I tools/zero_data_survey.py` shows the users; the candidates are
the units between the neighbouring .sbss owners in text order).
Open, by .sbss range: 0x806D1320..0x806D1898 (Rand, clGameSingle,
clGameTimeAttack, RankLog and on), 0x806D18A0 and up; by .bss:
0x805D2B10..0x80618C68 and the smaller ranges behind it. One unit per
piece, with a unit-claim; a clean build after the splits.txt line.
Done for text 0x800A0000..0x80140000 (lane 1, 12-18): clGameSingle,
clGameTimeAttack (.bss cameras), RankLog, Tachometer, Zlib,
clCGameWC, AnimState, HitMessageOverlay, DrawEffectSpriteFx,
DrawEffectKartFx, ItemObjectManager, ItemHitRegistry, SpriteHandle,
clCGameDemoKP, clCGameKP, clCGameDK, clCGameMR, clCGamePC, clCGameRB,
Cull_SphereInFrustum, CoinSystem, OrthoCam, RenderTargetSingleton,
KartPreview. Left there, with the reason:
- clGameTimeAttack .sbss 0x806D1388..0x806D13D0: done 12-24 21:00Z
  (lane 3) once the namespaces were gone: the unit defines all 17 in
  address order, and g_taIdleSinceHi/Lo are one `unsigned long long
  g_taIdleSince` (OSTime). With whole-value stores the code matches when
  the pedal branch clears g_taAutoAccel before it stores the time.
- g_spriteProfileTimes (.bss 0x80657208): only SpriteHandle reads it, but
  with it inside SpriteHandle.cpp the code addresses the unit's .bss from
  0x20 further on, so the target's section starts after it. 12-27: a static
  member, a file static and a specialised template member do the same; a
  plain template static member goes to the end of the section.
- Above 0x801D0000 (lane 1, 12-24 21:20Z): clEzNamCam2's 0x806D1960..0x806D1968 is a function-local static with its guard (done). CupRoundTable 0x806D1980..0x806D19A8 and clYokome's 0x806D1A00..0x806D1A28 (the singleton pointer, then its storage 0x20 further on): done 12-25 06:55Z, the storage is declared `__attribute__((aligned(32)))`; nothing fills the gap.
- Shared singletons (g_drawManager, g_raceCamera, g_lakituStartAnimDone):
  several users, owner not decided.
- DbgMenu .bss 0x80638068..0x80638300 (g_dbgParticleUsed, the akabei and
  joutyuu PaletteSets): only DbgMenu uses it, but the two PaletteSets are
  0x50 apart while the code reads only 0x14 bytes of the struct (pal,
  count, rgb, ci, color), so the rest of the type is unknown (12-23).
clMnPopup, clMnYesNoWindow, ItemDisplay, CardSession, CoinMilage (.sbss and
.bss), CreditHud, clButtonLamp, EnemyItemTable, EnemyItemTableAux,
PathData, PathFollowerAux, clEnemyParam (+ g_tableVariant), EnemyParamAux,
clEnemyItemDegu, TextRenderer_GetInstance, CollisionFile, clMnCardT02,
clEnemyRunInterface (two function-local statics), clEnemyFace,
MnCardRenew. Left there, with the reason:
- g_itemModelSet / g_modelBank (0x806D19B0/19B4): two units in one 8-byte
  slot. (g_cardMenuStep is clMnCardT0's and g_cardErrorCode / Action
  clMnCardErr's since 12-24: each is the first user after the .sbss
  neighbour in text order.)
  (g_cc150RaceCount shares RoundResult's 8-byte slot, so RoundResult.cpp
  defines it since 12-22.)
- The 0x20 bytes after clEnemyFace's requests (0x80679CC0) are read by
  nothing. (RoundResult's 0x18 bytes at 0x80679DE8 were alignment: done
  12-25, see below.)
Done 12-25 (lane 1): three unnamed .bss gaps that end on a 32-byte boundary
were the alignment of the next unit's first object: RoundResult's
g_roundResultBuffer (0x80679DE8), jvsio's command buffer (0x8067E288) and
amsrv's LinkA (0x80699218) are declared `__attribute__((aligned(32)))` and
their .bss split starts at the gap. The same for the .sbss singletons of
CupRoundTable and clYokome.
Later on 12-25: dtk's zero `pad_*` objects before five more 32-byte aligned
first objects (.data / .rodata: KartItemRender, Terrain_FlagsToTypeId,
clEzNamCam2, G2DLoad, hw_dolphin) and every .sbss2 object (zero initialisers
of local aggregates in NamCam, PcbConn, clCGameDN, clCSSceneAttract and
DrawEffectKartFx) are owned now; 15 `auto_*` objects are left (24 before):
the zero ranges above and MemoryManager_Alloc's dropped error strings
(0x802E9E08). (The 0x18 zero bytes behind dnBress, .data 0x804EDFF0, are its
dropped clMapEffectParts table, owned since 12-27.)
Done 12-22 (lane 1): car.cpp (.sbss 0x806D1080..0x806D10A0),
Terrain_FlagsToTypeId (.bss g_terrainDebugString), clMnSystem (g_cardMode),
clEnemyThinkBox (.bss g_aiItemSlots..Read_U32 and .sbss 0x806D1920..),
DbgMenu.cpp (.sbss 0x806D14C0..0x806D14D0), clMiyoshiCardCreate, Rand,
FlowDispatcher, RoundResult (.sbss), CardCreate_Page (.sbss 0x806D1100..),
CardPrintFlow (g_cardFadeFrames is an `extern "C" const int` with a dynamic
initialiser, set by __sinit after printConfigInit). own_zero_data.py now
handles `extern "C" T name;`. Left: CardRegister_Session_Tick
(g_cardRegisterWaitRw 0x806D1250: layout ok but main.dol differs once
defined, probably anchor addressing); DbgMenu.cpp .bss 0x80638068..: the
two PaletteSet objects (0x14 bytes each) stand 0x50 apart, so something
unnamed sits between them.
Done for text 0x80140000..0x801D0000 (lane 3, 12-18): clMiyazaki,
clCSPartsPlatform, clCSSceneAttract, clCSSceneCourceAdj, clCSScenePlayDemo (its two
.bss vectors are the demo camera's eye and interest), Rumble, SceneFog,
clItemboxCheck, MapEffectFA, HomingMarker, ShadowTree, mapobject,
DbgMenu (.bss), miyazakishare, NokoNoko, BBox, TaPassword, ZProbe, ZoneTable,
ClSound, ClStream, Sprite (.bss behind its slot manager), RaceVoice (.bss
rank entries; .sbss after its timers became whole OSTime values, 12-22), clFlow (with the three continue flags at 0x806D17F0).
Left there, with the reason:
- DbgMenu .sbss 0x806D1650..0x806D1678: g_dbgConsoleBuf is followed by 4
  bytes no unit names, then g_dbgMenuRoot on the next 8-byte boundary. In
  one object the variables come out packed, so DbgConsole (the start
  of the unit's text, "---- DbgConsole.cpp ----" in the file) was probably
  a TU of its own with an 8-byte .sbss.
  Checked 12-28 (lane 2): `zero_data_survey.py` no longer lists this range
  or DbgMenu's .bss PaletteSet gap: miyazakiconsole.cpp was split back out
  of DbgMenu.cpp and both own their data (780e8469b). Nor
  CardRegister_Session_Tick's g_cardRegisterWaitRw, which Sci2CardRW.cpp
  defines since the 21 card reader units were merged (395236a2b).
- clFlowCard (.sbss 0x806D1860.., .bss 0x806792B8): the .bss is the unit's own since 12-24 (lane 2): it is the compiler's 0x1C-byte zero KeyGroup that `std::vector<KeyGroup> groups(5)` copies from (@552, 8-aligned, padded to 0x20), so splits gives clFlowCard .bss 0x806792B8..0x806792D8 and the json's `extern:` rename is gone. The 8 bytes 0x806792B0..0x806792B8 before it stay an auto pad (clFlowEntry.cpp, the unit between clFlow and clFlowCard, has no .bss).

Lane 1, 12-23 evening: g_drawEffectSlots is one 0x39800-byte array (0x200
entries of 0x1CC) owned by DrawEffectPool.cpp; symbols.txt had cut it at
0x80606060 and called the tail KartItem_FlushRender_bss_80606060.
g_drawEffectCamera in front of it stayed unowned until 12-27: defined in DrawEffectPool
with that file's Camera (MgrVec has a user constructor) it adds a static
initializer the original does not have. g_itemBoxManager is the
teSingleton<clItemBoxManager> instance (left with the template);
DisplayContext.c does not use g_displayContext.

Lane 2, 12-25 01:25Z: recount with `tools/zero_data_survey.py`: 19
ranges, 16 autodata files (each with its reason above and
below, none changed by the 12-24 merges and member conversions). Owned now:
the teSingleton instance pointers g_rankLog (behind car.cpp's .sbss: car.cpp
is the first unit in link order that reads it, as g_screenEffect in front of
it), g_itemBoxManager (clItemBoxManager.cpp, the class's own unit and its
first reader) and g_specialFaceMesh (clPlaneHitManager.cpp, the class's own
unit, although clRom.cpp reads it earlier); the two in the class's unit are
`template <> T *teSingleton<T>::ms_instance;` as in clGame.cpp. And
g_displayContext in DisplayContext.c, the only unit between the .sbss
neighbours, although it does not read the pointer. Left: g_shadowAreaMgr and
g_pInputState (0x806D1060..0x806D1070) lie between PathCursor's and NamCam's
.sbss, where only CourseEnvironment.cpp and YamanaScene_Create.c are, and
neither reads them or is the class's unit (clShadowManager.cpp, clMenuInput);
g_vsPeerLap (0x806D1050) between PathManager's and PathCursor's, where
LakituStart.cpp and KartItem.cpp read nothing of it; the other ranges keep
the reasons below. The eight remaining ranges with no symbol, or with
Debug_BBA, __global_destructor_chain and errno, are pads or runtime data.

Lane 2, 12-24 midday: Backup.cpp defines its .bss (g_backupData,
g_backupShadowCopy, g_operationClock, g_backupReadDesc, 0x80598A60..);
Sci2CardRW.cpp the card state on both sides of its own
.sbss (0x806D1210..0x806D1258, matched at once in definition order, with
g_cardRegisterWaitRw as a plain byte); clFlowItem.cpp g_flowCardFader;
CoinSystem.c g_coinChallengeBonusPending at the end of its .sbss. Left:
g_dvdLoadCallback (0x806D2238) lies between wobj.c and class.c, and no
unit between them uses it; Debug_BBA, __global_destructor_chain and
errno belong to the runtime libraries. The race timers 0x806D1328..0x806D1358 (g_raceHud ..
g_lapChangePending) sit between Rand.c's and clGameMain.cpp's .sbss, two
units that are next to each other in text and each hold one 8-byte slot,
so no unit in text order is left to define them (solved 12-27: they are
clGameMain.cpp's own, in front of its g_objCollChecker).

12-27 recount (fable thread): 30 named variables had no source; 10 are left.
Owned now: the race clock g_raceHud .. g_lapChangePending (clGameMain.cpp,
declared in game/RaceClock.h), g_drawEffectCamera (DrawEffectPool.cpp, as a
plain CameraView), DbgMenu's particle flags and palette sets
(DbgMenu.cpp), g_shadowAreaMgr (CourseEnvironment.cpp)
and g_pInputState (YamanaScene_Create.cpp): two slots of 8 bytes, two units
between the neighbours; g_vsPeerLap (LakituStart.cpp, ASSUMED: KartItem.cpp
is the other candidate). Left: the boot text console's five (Scene3D.c or
clNormal3D.cpp), g_spriteProfileTimes (some unit between Item.c and
SpriteHandle.cpp), g_dvdLoadCallback, and Debug_BBA /
__global_destructor_chain / errno of the libraries.

### Units that may once have been one file (lane 2, 12-24 13:20Z)

Below 0x801D0000 and the card units; from `tools/tu_audit.py` (MERGE),
docs/notes/autodata_users.md and units with no data of their own. Strongest
first. Who takes which: card and menu units lane 2, item units fable thread.

| # | Units (text order, adjacent) | Evidence | State |
|---|---|---|---|
| 1 | clRsCard.cpp + CardPrintFlow.cpp | `clRsCardT1` split across both; `.rodata`/`.data` cut at 4-byte boundaries | done 12-27 (fable thread): one file, clRsCard.cpp, `-inline deferred,noauto -sym on`, functions last address first; docs/thread_tips.md, "clRsCard.cpp and CardPrintFlow.cpp joined" |
| 2 | clMnCardT0 + clMnCardT00 + clMnCardT01 (0x801F9F04..0x801FC614) | autodata rodata_803BFF40 read by all three | lane 2 12-24: not one file. Each class has its own file name and its own -inline / exceptions flags, and the table is not theirs: it starts 8-aligned after MnCardSys's .rodata, so it opens the .rodata of the next unit in text order, UISeHelpers.c, which now defines g_cardMenuTimeouts and g_cardMenuRetryTimeouts (autodata file removed) |
| 4 | Sci2Card_PollAndAdvanceState .. Sci2Card_PrintReceipt (20 units, 0x80091FD4..0x80094D80) + Sci2CardRW | they carry whole copies of each other's functions (Sci2Card_PrintCardFace_StartFlow / PollState, card_eject_init, card_rw_kick_state_machine ...), which only automatic inlining inside one file makes | done 12-27 (fable thread): one C++ file, `Sci2CardRW.cpp`, `-inline deferred,auto`, functions last address first. How it was found and what to look for elsewhere: docs/thread_tips.md, "Copies of real functions mean one file" |
| 5 | CardPrinterChecker_States .. CardPrinterChecker_Draw (6 units, 0x8008F074..0x8008FA2C) | StartCleaning reads States' state constants; three of the six have no data; the state constants are C++ pointers to members, so the file was probably C++ | lane 2, tried 12-24 with tools/join_units.py (States' `-str reuse,readonly` is `-rostr`): every function keeps its size, but .text grows by 0x40 (the static CardPrinterChecker_DrawTitle, 0x70, is still emitted) and extab by 0x20 (the extab keys of the joined units were not moved yet); not landed. 12-24 13:57Z: CardPrinterChecker_Draw.cpp is a file of its own: its .sdata2 repeats the int-to-float constant 0x43300000_80000000 that States' .sdata2 already holds, and one file pools it once. The other five (States, IsRunning_Thunk, IsSuccess, StartCleaning, InitStateVector) join as C with a `#pragma cplusplus on` block and main.dol stays the same (with `--cpp` the CardPrinterStatePtr copies change), but they are C stand-ins for C++ (PMF_CALL, `__dt__10PrintStateFv` and `__ct__10PrintStateFv` written as C functions, `__ptmf_null`), so the join would not be the original file either; not landed. The real merge is a C++ rewrite with a PrintState class and pointers to members. Landed 12-24 (lane 2): the five are one C++ file, src/game/PrintState.cpp (class in include/game/types/PrintState.h), built `-Cpp_exceptions on -rostr -inline deferred` and written ctor first (deferred emits in reverse, which gives the target's text and the .data order of the five state constants). The constants are the compiler's own pointer-to-member constants, one per assignment: the error path is an inline Fail() shared by the three waiting states, so it makes one constant where the C had three stores of g_printerCheckerStates. The title drawing is a plain global function the linker drops (DrawTitle). clCardPrinterChecker calls the methods. No marks were left on these units. CardPrinterChecker_Draw.cpp stays its own file: none of its functions takes a PrintState (they draw text and status labels) |
| 6 | CardSaveData_Parser + Items + CardData_InitDefaults (0x8008FA2C..0x80090FF0) | Items reads Parser's .rodata tables (g_cardSlotItems, g_ownedItemAliasRows) and has no data | landed 12-24 (lane 2): one file, CardSaveData_Parser.cpp. Items uses the header's tables (g_ownedItemAliasRows read as AliasRow rows), CardData_InitDefaults drops its BootDispatcher.h include (isJapanese is unsigned in this file) |
| 7 | PlayerData_FromLegacyCard + PlayerDataCard + PlayerData_IsUraUnlocked + card2 | one .sdata2 run for all four (section "Card units") | open since 12-28 22:00Z: PlayerData_IsUraUnlocked builds with GC/2.6 now (const parameter), so nothing is known to stand against one file. Done 12-28 (lane 2): one file, card2.cpp, GC/2.6 with card2's flags; evidence in the file's head comment and "Card units" |
| 8 | ItemHitRegistry.c + Item.c | g_itemHitKinds (.rodata) read by both | done 12-24: ItemHitRegistry.c is the head of Item.c |
| 9 | Item units 0x800E8818..0x8010BEE0 (34) | tu_audit M1: 25 .rodata objects (sHeldOffset ...) | not one file (fable thread, 12-24): each of the 34 repeats .sdata2 values of its neighbour, which one file would pool once; the tables come from a header |
| 10 | BananaTriple, HeartCompoundItem, Item_KannsyakuDama, Item_SuperStar, Item_PumpShot, Item_Tick_EiyoDrink, Item_Tick_MameDrink, ResourceTable_GetFlagsByte | autodata sdata_806CF3C0 | done 12-24 without a merge: every object has one reader, each unit defines its own |
| 11 | FlowCardCheck.cpp + FlowCardCheck_hooks.cpp (0x80232884..0x802379F8) | the four empty clFlowCCInterface hooks follow FlowCardCheck's text and have no data | done 12-27 (fable thread): they are inline bodies in the class (`virtual void SlideIn() {}`), so they come after the weak destructor like it, in a section of their own |
| 12 | Sci2Card.cpp + Sci2Card_SendCmds, card_send_track_data, Sci2Card_GetResponsePayload, Sci2Card_ForceFail, card_eject, Sci2Card_Status (.c, 0x8007660C..0x80077B..) | six data-less C units after the Sci2Card class file, all on the Sci2Card record | lane 2 12-24 14:02Z: the C units also match with Sci2Card.cpp's `-inline noauto`, and joined into Sci2Card.cpp (one prototype each for Sci2Card_BuildPacket, AllocArray, memcpy, memset) they compile, but six functions change: the status tests compare the m_status bytes with character literals and get `cmpwi` in C++ where C gives `cmplwi` (Sci2Card::IsReplyNoCard, IsStatusOkNonTerm, IsStatus1OneTwoThree), and card_eject, SendCmdSpace and SendCmdRetry test `BuildPacket(...) & 0xFF` through an `unsigned int` prototype that C++ cannot keep next to the definition's `unsigned char`. Not landed; the C units are C stand-ins for Sci2Card methods, so the real merge is a C++ rewrite. Landed 12-24 (lane 2): the six are Sci2Card methods in Sci2Card.cpp (evidence: each takes the record as its first argument, and every sender ends with the same three stores and memset that the header's ClearRx already is, written out by hand: one inline StartCommand). BuildPacket and Tick are methods too (BuildPacket's first argument was the unused record). The status tests compare with integer values: C++ character literals are `char` and give `cmpwi`. BuildPacket returns unsigned char, which gives the C units' `& 0xFF` test without the unsigned int prototype. The file needs `-use_lmw_stmw on` (no change for the old Sci2Card.cpp functions: none saves more than four registers). No marks were added; Tick's register fakematch (hand) stays as it was. Shutdown and the two singleton getters stay `extern "C"` free functions: they take no record and nothing shows whether they were static members |
| 13 | AI_GetHitCooldown.c + PathRule.c + clEnemyParam.cpp (0x801DC888..0x801DE7B0) | their two table counts lie between clEnemyParam's ten in .sdata; no data of their own | done 12-24: one file, clEnemyParam.cpp |
| 14 | clAdjustmentDraw.cpp (was LampTester.cpp) + clAdjustment.cpp (+ clButtonLamp.cpp) (0x801DAA84..0x801DAF38) | tu_audit M5: g_adjustPatternRes (.rodata) read by LampTester and clAdjustment, the two lamp status bytes (.sdata2) by clButtonLamp | lane 3 12-24 14:40Z: not one file. Joined, the .sdata2 packs the two status bytes right after LampTester's three floats (0xC), where the target has them at +0x10 after the 8-aligned end of LampTester's block; all three joined also put clAdjustment's RTTI name after clButtonLamp's two log strings in .rodata, where the target has it before. g_adjustPatternRes and the status bytes are globals another file declares `extern` |
| 15 | clFlowItem.cpp + ItemSelectChoiceInit.cpp (tu_audit M10 above 0x801D0000) | g_itemGridIds read by both; the second unit is RefillChoice's constructor with no data | done 12-24: one file, clFlowItem.cpp (the constructor is its first definition) |
| 16 | clEnemyParam.cpp + EnemyParamAux.c (tu_audit M9 above 0x801D0000) | the getter returns clEnemyParam's kAIKartSpeedScales | not one file (fable thread, 12-24): .sbss has a four-byte hole between g_tableVariant (0x806D18B8) and g_enemyParamAux (0x806D18C0), the first unit's end padding |
| 17 | clCSPartsPlayDemo.cpp + clCSScenePlayDemo.cpp (0x801634C4..0x8016504C) | two RTTI names of the first sit in the second's .rodata, ahead of its code strings, while the second's own close it | done 12-27 (fable thread): one file, clCSScenePlayDemo.cpp, all of it reversed under `-inline deferred`; docs/thread_tips.md, "Which class writes its names first" |

Done on 12-24 without a merge (the data's owner was clear): rodata_803BFF40 to UISeHelpers.c, sdata_806CF0D0
to Sci2CardRW.cpp, data_803FE8D8 to
CardPrinterChecker_States.c (now src/game/PrintState.cpp).

### C units that may be class methods (lane 2, 12-24 18:20Z)

Found by scanning the 191 .c units under src/game for definitions whose
first argument is a pointer to a class (a type with a constructor,
destructor or vtable in symbols.txt, or a header with C++ methods), then
reading each hit. No .c unit holds a pointer to member. Left out on
purpose: KartAudioChannel.c and miyazakishare.cpp (docs/thread_tips.md, "Stay
C"), the Sci2Card units (section above). Owner = the thread that takes the
row; tell the board or the thread before taking another lane's row.

| # | Unit | Evidence | Owner / state |
|---|---|---|---|
| 1 | KartVisual.cpp (0x80056CB0..0x80058DE8) | holds the C++ constructor `__ct__10KartVisualFUcP10KartDriverffiUcf` in a `#pragma cplusplus on` block; 25 C functions take KartVisual * (KartVisual::Tick, _SetSteer, _ApplyItemVisual_*, ...) | stays C (lane 2, 12-24): ApplyItemVisual_Primary is called without a prototype with two arguments (the inlined compact step at 0x80058884: nothing in r5) and with three (Compact and Secondary: `eq` computed into r5 right before the call), and the C++ units call it with two. Only C allows one function to be called both ways, and a member cannot be; so the item-visual functions were C. The constructor block stays as it is |
| 2 | Terrain_FlagsToTypeId.c, first function RaceContextSlot_Init (0x800A51C4) | RaceContext.cpp, the unit right before it, calls it as `__ct__15RaceContextSlotFv` (json rename); so it is RaceContextSlot's constructor and maybe RaceContext.cpp's last function | done 12-24 (lane 2): the constructor is the last function of RaceContext.cpp, after the destructor; the split moved |
| 3 | ShadowBillboard.c: clPlayCamera::~clPlayCamera, the clPlayCamera constructor, Camera_RotateByYaw | clPlayCamera::~clPlayCamera has the deleting destructor's shape (`short flags`, tests `this`) | done 12-24 (lane 2): RotateByYaw and the destructor are clPlayCamera members before the constructor; the destructor is the implicit one (its PCMtxBuf member frees the buffer) |
| 4 | Scene3D.c: the CObj_* functions of its C region (11 take clCamera *) | the same file defines clCamera's constructor, destructor, Ready, DebugFlush and Render | done 12-24 (lane 2): clCamera members in the same place |
| 5 | kartmove/KartMovement_SetReverse.c | one setter on KartMovement, the unit right before KartMovement.cpp | done 12-24 (lane 2): KartMovement::SetReverse, the first function of KartMovement.cpp |
| 6 | ItemUseStats.c (10 functions on ItemUseStats) | a header type with C++ parts; follows KartItem.cpp | done 12-24 (lane 2): methods at the end of KartItem.cpp (its .data continued KartItem.cpp's, four-byte aligned) |
| 7 | Terrain.c (5 functions on TerrainStepper) | a header type with C++ parts | stays C (lane 2, 12-24): as TerrainStepper methods four of the five match, but WallEdgeTest's `seg = emptyWallSegment` (four floats) is copied with lwz/stw in the target, which is C; C++ copies the struct with lfs/stfs. A method cannot be C, so these were C functions that the C++ raycast (and the stepper's inline constructor) call |
| 8 | Item.c: KartDriver::GrantItemIfBounded, KartDriver::CancelItem (+2 on KartDriver) | KartDriver is a class (ctor/dtor in symbols.txt); weaker: a free function can take a class too | stays (lane 2, 12-24): all four test the kart pointer for null before anything else (FinalLapCoinJump_CheckActiveForObject twice), the shape of a wrapper that callers use on possibly-null drivers (ItemTracker_GetTargetKart results), not of a member |
| 9 | CoinSystem.c (CoinSystem_RemoveCoins), CalcSoundDirection.c | one function each on KartDriver; weak | lane 1, 12-24: left as free functions. Both sit among their own module's free functions (the coin rows, the course BGM loader), far from KartDriver's unit, and use the kart only through its pointer (RemoveCoins compares it with each coin's owner; CalcSoundDirection reads its root matrix through KartDriver_GetKartRootMtx). |
| 10 | clCGame.cpp (4 NokoNokoChallenge_* on clCGame), clGame.cpp (SetCourseScene3D, SetPlayerCarObject), clFlowKart.cpp (SetupDrivers) | already built as C++ (`-lang=c++`); free functions that take a class | lane 1. clGame.cpp's SetCourseScene3D / SetPlayerCarObject stay: setters of clGame.cpp globals, called with 0 too. Done 12-24: clFlowKart::SetupDrivers; clCGame::HandleBrakeInput(bool), SaveResult, CalcResultText, TransitionToResult (clCGame.cpp's C region is C++ now; `afterFinal = g_roundIndex > 3 ? 1 : 0` keeps the C code, and the callers' brake flags are bool) |
| - | DisplayContext.c (5 functions incl. _Init/_Dtor) | no mangled names, built without exceptions; a C-style object | lane 1, done 12-24: the unit is C++ (`#pragma cplusplus on`, the drawing functions in `extern "C"`), DisplayContext_Init / _Dtor are DisplayContext's constructor and destructor (renamed through extab_user_renames.json; configure.py gives the unit `extab_padding=b""` so the renames run). The GX calls had no prototypes in C; they are declared with int parameters as the C calls passed them. |

The same scan over the .cpp units (lane 2, 12-24 19:40Z): about 40 files
define functions under a C name whose first argument is a class. Our names
are not the original's, and a member compiles to the same code as such a
function, so the codegen rarely decides. One test does: when a C++ caller
needs a prototype that differs from the definition (an `int` where the
definition takes `unsigned char`, a missing argument) to match, the
original cannot have been mangled, so the function had C linkage and was
no member (the `#ifndef <UNIT>_OWNER` "callers' view" lines in the owner
headers list them).

| Class (unit) | Functions | State |
|---|---|---|
| clObjCollChecker (clObjCollChecker.cpp) | CollisionTest_CalcPenetration, Col_SphereBox, CollisionTest_TestPair | done 12-24 (lane 2): members. CollisionMgr_Render stays C (callers pass an argument the definition lacks) |
| clRankLog (RankLog.cpp) | 22 RankLog_* / TitleStats_* / TitleTracker_* | 12-27 (fable): 12 more done, only the two hooks whose first argument is an int (TitleTracker_Empty_PreFinalizeHook, Empty_NokoNokoHook) stay C. done 12-24 22:00Z (lane 2) for 17: the debug strings "clRanklog::initStartRace" and "clRanklog::Reset" name two of them as members, and all 17 compile the same as members (list in docs/notes/function_renames.md), called as members from 8 units. Free functions still: TitleStats_AccumDistanceCounter, get_title_name and RankLog_OnRoundComplete (the callers' own prototypes), get_title_result, get_title_name_global and race_result_handler (C-style names). car.cpp keeps the C names: its calls come before its own teSingleton variant, which clRankLog.h needs. |
| PathManager (PathManager.cpp) | 6 Path_* / PathManager_* | 12-24 (lane 2): LookupMaxProgressOffset, GetEntry (was PathManager_GetEntrySubStruct), RefreshFinishPositions, CompareKartProgress and ResetCursorForKart are members in types/PathManager.h, called as members from 7 C++ units; CalcSoundDirection.c and lane 1's clEnemyThink / clEnemyRunInterface still call the C names, which the symbols keep. Stay: PathManager::LookupCheckpointOffset and PathManager::UpdateAll need the callers' prototypes |
| clCamera (CObjLineBuffer.cpp) | clCamera::SetMode, CObj_GetLineBufferPtr | 12-24 (lane 2): SetMode is a member, called from 11 units; the unit has no extab, so configure.py runs the rename step for it the way it does for triforce/jvsio, and the member has to follow IsDisplayModeEnabled and precede CObj_GetLineBufferPtr. CObj_GetLineBufferPtr stays: it needs the callers' prototype |
| PlayerData (PlayerData*.cpp, CoinMilage.cpp) | about 12 | stay: see thread_tips "Free functions left as they are" (GetStreak, HasReachedRound) |
| clNormal3D (clNormal3D.cpp) | 28 Object_* / JObj_* / clNormal3D_* | done 12-27 (fable): 27 members; clNormal3D::BlendOrCopy stays extern "C" (function order, docs/thread_tips.md) |
| clEnemyThink, clEnemyRunInterface | 24 AI_*, 11 | clEnemyThink done 12-27 (fable): 23 members; clEnemyRunInterface done the same day: 11 members, EnemyRun_GetWaypointIndex (a second copy) stays |
| clPlaneHitManager (clPlaneHitManager.cpp) | SpecialFaceMesh_Raycast, SpecialFace_RaycastSegment (+ AddFace, RaycastThunk, _Create) | done 12-24 (lane 2): Raycast and SpecialFaceNative::RaycastSegment are members; RaycastThunk is the C wrapper that calls the member, so it and AddFace / _Create stay C (their callers, clRom, clKPTrap, CarBodyDamage and Terrain.c, are built without the MSL C++ headers the class needs) |
| TextManager (TextRenderer_Draw.cpp) | 9 TexMgr_* setters | done 12-24 (lane 2): SetPos, SetPosZ, SetScale, SetAngle, SetAlign, SetMode, SetTexture, SetTextureW (its format is `const void *`: callers pass SJIS strings and the UTF-16 player name alike) and ApplyAlign are members; 29 units and 8 headers call them. Left on the C names: PCBCheck.c and clFlowKart.cpp (C), csSceneCoinMilage (TextSprite view, see below), clMnYesNoWindow, clCSSceneAttract, ChoicePanelInline.h (fable thread) and anon_8021BC44Types.h (fails to build as members). TexMgr_Apply as a member `Apply()` makes TextRenderer_Draw.cpp emit a weak ResCtrl destructor that the target does not have, so it stays a C function (12-28: as members, Apply and TextDraw_ReleaseLargeGlyphs / _ReleaseNormalGlyphs swap the registers of the counter and `this` in all 28 loop forms tried, inline accessors and a local copy of `this` included; only a `void *` parameter converted to a local gives the target's order), like TexMgr_Init (the inline constructor calls it with `this`). |
| clMapAnimManager (MapAnim.cpp) | 6 TaskBucket_* / MapAnim_* | done 12-24 (lane 2): members (LoadCupGroup, LoadGroup, AddInstances, UpdateGroup, DrawGroup, SeekMapAnims); clDNStartDino's `Load(..., const void *)` view is gone, and DinoMotionFile was the same struct as TrackGroup (types/TrackGroup.h) |
| StrPcb (StrPcbDevice.cpp) | 30 StrPcb_* in an `extern "C"` block | done 12-27 (fable): 30 members; class in types/StrPcb.h |
| KartDriver (KartItem.cpp 53, RaceVoice.cpp 10, KartVariantBindings, clEnemyFace) | item handlers, voice cues | KartItem.cpp done 12-27 (fable): members. RaceVoice.cpp checked 12-28 (lane 2): stays free functions. The eight cue functions first return 0 while g_voiceSystemInitDone is clear, then test the kart for null, and write the voice system's g_raceEntryArray, not the kart; KartDistanceAhead / Behind measure one kart from another's root matrix for the voice's cone tests and are declared among the voice functions. KartVariantBindings done (RecordItemHit, GetMaskVariant are members); clEnemyFace's EnemyFace_Request takes the kart but writes the face, a free function (12-29) |
| clFlowCourse (flow_course.cpp) | clFlowCourse::SetCourse | done 12-24 (lane 2): member SetCourse (uncalled) |
| CreditHud (CreditHud.cpp) | CreditHud::Draw | done 12-24 (lane 2): member Draw beside Update; callers call the members |
| KartInfoPanel, SwitchList | KartInfoPanel::SetItem, SwitchList::Update | done 12-24 (lane 2): members (each sits among its class's own methods) |
| clCSAnim (csAnim_Reset.cpp) | CSAnim_Reset | done 12-27 (fable thread): clCSAnim::Reset, in csAnim.cpp. With `-inline deferred,auto` and the functions in reverse order it is the first definition, so its own copy is generated last while every caller still inlines it; the two flag constants then enter the pool in the image's order by themselves |
| ItemSelect (ItemSelect.cpp) | ItemSelect_DrawUIHelperIfActive, ItemBox_ProcessPickup | done 12-24 (lane 2): members |
| SpriteAnimHandle (SpriteAnimHandle.cpp) | SpriteAnimParamBlock_SetAnimParamCached, SpriteAnimHandle::Flush | done 12-24 (lane 2): SetAnimParamCached is a member (98 calls in 7 units). Flush done 12-27 (lane 3): SpriteAnimHandle::Flush is an ordinary member defined where the strong copy is; the destructor behind it expands it, the header's inline copy and the C prototype header are gone, and the three callers in other units call `->Flush()` (the symbol keeps the name SpriteAnimHandle::Flush through tools/extab_user_renames.json). Reload, defined in front of it, still expands the unit's own static inline copy, since the unit is not deferred |
| clCGameKP (clCGameKP.cpp) | clCGameKP::DrawRace, CGameCoin_InitFields | done 12-24 (lane 2): members |
| LObjList (LObjList.cpp) | LObjList_ApplyForCObj | done 12-24 (lane 2): member; clCSSceneAttract and clFlowKart.cpp still call the C name |
| clRom (clRom.cpp) | Archive_GetCurrent | done 12-24 (lane 2): member GetCurrent; Scene3D.c and clMiyazaki.cpp keep the C name |
| clHidaka_test02 (DbgMenu.cpp) | 3 DbgScene03_TplTest_* | done 12-24 (lane 2): members |
| CarDamageActions (ItemStateGuard.cpp, CarBodyDamage.cpp) | ItemStateGuard_IsActive, _PruneIfDeadAndReport; 4 ItemEffect* in CarBodyDamage | done 12-24 (lane 2) for the two guards, and ItemStateGuard.cpp is the start of CarBodyDamage.cpp (the class's file, in address order, matched as one unit); the four effects wait for car.cpp's float * / void * views to go. Tried 12-24 23:50Z (lane 2): KartMovement::orientation as Matrix44 (its type in kartmove/carobject_private.h; car.cpp, car_clCollPlayer.inc and KartMovement.cpp then write .m[r][c] / .v, and the three calls pass &movement->orientation) compiles to the same code in every unit, but car.cpp's .rodata puts the RTTI names clCarObject and clItemBoxResponder later and its .data shifts, so main.dol changes; reverted. CarDamageActions::TryArmSlip also gets one argument fewer from car.cpp than the definition takes |
| clTimerDisp (TimerDisp.cpp) | clTimerDisp::Draw, clTimerDisp::SetTime | done 12-24 (lane 1): the definitions were already members under C names (json); the 18 calls in 11 files call the members now |
| Sprite (sprite/Sprite.cpp) | 17 SpriteAnim_* / Sprite_* | done 12-24 (lane 2): members of Sprite (list in docs/notes/function_renames.md), 46 units and 7 headers call them; the constructors call `Load()` so it is still inlined into them as in the target (calling the C name instead leaves it out of line and the constructors shrink and the .text comes out 0x25C short). Left: clFlowKart.cpp (C), clCSSceneAttract, ChoicePanelInline.h (fable thread). The SpriteAnim_SampleTree / DrawFrames helpers and SprSlot_* / SpriteAnimData_* stay free functions (no Sprite argument, or static helpers). |
| others (SpriteHandle ResCtrl, CarBodyDamage CarDamageActions, clCSSceneAttract SceneCache_*, DbgMenu, clEnemyThinkBox, single functions) | 1 to 4 each | thread_tips reasons for most; clCSSceneAttract is avoided |

### Card, PlayerData and Item sources: unnamed members and literal ids (lane 2, 12-25 00:10Z)

Counted before starting, over include/game{,/types}/{PlayerData,*Card*,Item*,Sci2*}*.h and the
146 src/game files named *Item*, *Card*, *card*, PlayerData*, Sci2*, CoinMilage*, clFlowCard* (plus KartItem.cpp, car.cpp for ids):

| What | Count | Notes |
|---|---|---|
| `unk_` / `field_` members | 0 in the headers; 2 uses in src (Item_PumpShot.c `sub->unk_01C`, KartItem.cpp `unk230`) | both are written once and never read (LauncherItemWork::unk_01C = 0 at init, KartDriver::unk230 = 1 at Init), so they stay unnamed; the two comments in ItemAliasSprite.cpp name a field, not a member |
| `pad` members | 41 (33 after the removals below) | most are alignment tails after a char (`pad1D[3]`); the ones that may hold data: ItemEffectBusPrivate.h pad0C, ItemModelTables.h pad10, ItemSelect.h pad_68 / pad_74, ItemSelectRefillPrivate.h pad00[0xc0], ItemObject.h pad_00[0x20] / pad_080 / pad_0E8. 12-25 (lane 2): ItemSelectView.h and ItemUseVoiceItem.h had no user left (clGameBattle included the first and read nothing from it) and are gone; ItemSelect.h pad_68 / pad_74 are only zeroed by the constructor, so they stay unnamed |
| literal ids compared with an id field that GameIds.h has constants for (character, cup, item id, game mode) | 20 sites; 10 have a constant (CHARA_COUNT x6, CHARA_MAMETCH, ITEM_DASH_KINOKO, ITEM_BLOCK_L / _M, ITEM_TRIPLE_TERESA) | the others are loop bounds (cup < 8) or flags |
| literal state / mode / phase comparisons (`!= 0` left out) | 481, plus 2122 `case N:` | per-class state machines; GameIds.h has no enum for them, so a new one only where the meaning of each value is checked |
| lane 3's list, second half (file names from clG on, 12-25 00:50Z) | 5 cup / character literals named (CourseTables, CourseEnvironment, PathData, RoundResult, clMrrDisp2) | left: clGame.cpp cup >= 17 / chara >= 15 (lane 1's file; 15 is no CHARA_ value), clCGame.cpp course >= 9 (lane 1). Placeholder members in that half: HSD_MObj x23 (MObj_SetAdjustColorAlpha writes it for the adjust-colour class only, the reader is in sysdolphin), ClStream x68 and KartVisual x14 (only cleared; x14 is tested by SpawnHitEffect but nothing sets it), KartPreviewObj unkD8 (written only). 12-28 (lane 2): HSD_MObj x23 is adjustAlpha (the alpha of AdjustColorMObj's TEV constant, ext.color[3] in MObjView; MObj_SetAdjustColorAlpha is MObj_SetAdjustColorAlpha), ClStream x68 is unused68 |

### Card units: pool order and the PlayerData file (lane 2, 12-23)

Tried on 12-23 evening; none landed. No stand-in functions or pragmas were
used to force an order.

- **PlayerData is one file.** PlayerData_FromLegacyCard.cpp (0x801D4118),
  PlayerDataCard.cpp, PlayerData_IsUraUnlocked.cpp and card2.cpp
  have no data of their own except card2.cpp, whose .rodata,
  .data and the .sdata2 run 0x806DA080..0x806DA120 cover all four; the run
  holds PlayerData's eight names first and PlayerDataCard's field names
  (VERSION .. MISS-GP, "MKA", "%c", "\n") after them, the reverse of
  their text order, which only one file explains. The merge waits on
  AllCupsCleared3rd: under GC/2.6 the plain loop gives `lbz 442..449(r3)`;
  the target (GC/1.2.5n) keeps `lbz 443(r3); addi r3,r3,1`. About 30 forms
  were tried under GC/2.6 (C and C++, -inline deferred, every single
  opt_* pragma off, -O3/-O2/size, index types, pointer walks, while/do,
  the CupRank inline): the best is the plain loop, 9 instructions off.
  Fable thread, 12-27: about 90 more forms under GC/2.6, C and in place
  inside PlayerData.cpp; not solved, but what decides it is known. GC/2.6
  does keep `lbz 443(r3); addi r3,r3,1` when the row's base is the address
  of a global: `g_playerData.cupRank[cc][i] < 4` in the same loop gives the
  target's loop exactly (the other differences are the `lis`/`addi` for the
  address), and CompletionStage in PlayerData.cpp shows the same chain. A base that
  is a parameter, `this`, a loaded pointer, a call result or a join of
  those always folds into 442..449; a join with the address of a global
  keeps the chain. The target has no such address, so the open question is
  which source has one that vanishes later. A global used elsewhere in the
  function, or a function before it, does not change the result.
  The four units also differ in flags (-Cpp_exceptions, -rostr,
  -inline deferred,noauto, -use_lmw_stmw), which a merged file has to
  settle with the original's pragmas.
  Checked again 12-27 00:50Z (lane 2): AllCupsCleared3rd's present source
  matches with GC/1.0, 1.1, 1.1p1, 1.2.5 and 1.2.5n and with none of 1.3 ..
  3.0a5.2 (all 32 lines off, the same fully unrolled `lbz 443..449`).
  Under GC/2.6 with card2.cpp's flags (-use_lmw_stmw on -rostr
  -inline deferred,auto) nothing moved either: the ppc_unroll_* pragmas
  (speculative off, factor / instruction limits), optimization_level 1..3,
  optimize_for_size, opt_unroll_count 0, scheduling off, loop index types,
  pointer walks, do/while/goto loops, a `(*rank)[i]` row pointer and the
  GetCupRank test as an inline (best: the plain loop, 32 lines). So the
  merge stays blocked on this one function; PlayerDataCard keeps reading
  card2.cpp's pool by offset until it is solved.
  Done 12-28 22:30Z (lane 2): the four are card2.cpp. The fable thread found
  that PlayerData_IsUraUnlocked matches under GC/2.6 when its parameter is
  `const PlayerData *` (an unwritten pointer parameter that is const keeps
  the pointer step; docs/thread_tips.md). docs/wip/card2_merge.patch was
  carried onto today's files with a 3-way merge: the field tags, default
  names and message strings are literals of the file (the .sdata2 run and
  the .rodata tail come out as the target's), the dump strings come from the
  dropped PlayerData_DebugPrint (ASSUMED), and FromLegacyCard goes last
  (-inline deferred makes it the lowest address). Clean build OK with one
  compiler and one set of flags. Why it is one file: the .sdata2 run holds
  card2's names before PlayerDataCard's tags (the reverse of text order),
  PlayerDataCard read card2's strings from one base, and extab, extabindex
  and .text of the four are one run each.
  Fable thread, 12-28: one file, shown by a test. docs/wip/card2_merge.patch
  (against 8827d6034) puts PlayerDataCard.cpp, AllCupsCleared3rd and the
  autodata .sdata2 into card2.cpp with GC/2.6, -Cpp_exceptions on,
  -use_lmw_stmw on, -rostr, -inline deferred,auto: every pool offset becomes
  a literal, the "name           : " strings come from a dropped print
  function, and main.dol is identical except inside AllCupsCleared3rd
  (padded to its 0xE0 bytes for the test). For that function about 15,000
  generated forms (index and class types, loop kinds, guards, accessors,
  inline wrappers) and every pragma name in mwcceppc.exe with
  on/off/0/1/2/4 were tried under GC/2.6; none keeps the pointer step.
  The other way round (12-27 00:47Z): the other three units built with
  GC/1.2.5n match only 6 of card2.cpp's 20 functions, 3 of
  PlayerDataCard's 12 and none of FromLegacyCard; with GC/1.3.2,
  PlayerDataCard and FromLegacyCard match fully and card2.cpp has two
  functions 2 lines off (RecordCupClear, RecordRoundClear). So no single
  compiler explains all four units. The kind of difference: the target
  unrolls the loop fully but keeps the pointer step (`lbz 442(r3)`, then
  six times `lbz 443(r3); addi r3,r3,1`, then `lbz 443(r3)`); GC/2.6 folds
  every step into the offset (`lbz 0..7(r4)` after `addi r4,r4,442`). Hand
  unrolling under GC/2.6 (`if (r[1] < 4) return 0; r++;` seven times,
  `*++r`, a `r[1]`/`r++` loop, `*r++`) folds the steps the same way (27 to
  38 lines off), so this is not one of the known source shapes (inline of
  a same-unit function, hand unrolled loop, value class); it reads as the
  older compiler's unroller.
- **clRsCard.cpp + CardPrintFlow.cpp**: joined 12-27 (docs/thread_tips.md,
  "clRsCard.cpp and CardPrintFlow.cpp joined").
  clRsCardT1::Finish joined it 12-28.
- **The caption strings at the head of sdata2_806DBFE0.c (RsContinue00)**
  (" ", "%d00円", "作る", "する", "しない", "Please") are the short literals of
  the caption tables, as in clFlowCard.cpp, which owns its pool since 12-25
  17:40Z (plain literals, the eight g_flowCardKeys*Ptr pointers and the three
  caption arrays defined in place: thread_tips "clFlowCard owns its pool").
- **PlayerDataCard's .sdata2 strings**: they are this pool's tail, so they
  come with the merge above; as their own unit the order cannot match.
- **clMnCardT01 (.sdata2 0x806DA7E4..0x806DA830)**: with the labels as
  literals (-inline deferred, so functions are generated last-defined
  first) the constructor's six prompt positions land at the end, in the
  order 814 818 7EC 7E8 810 7E4. The target puts 7E4 7E8 7EC first and
  810 814 818 just before the function at line 158's 81C, as if the two
  halves of the prompt setup were two functions defined late in the file
  (an inline of the prompt class?). Not found.
  Done 12-24 (lane 1): own_pool.py gave the unit its pool once the
  ChoicePanel header read literals and the " " was written as a literal
  (docs/thread_tips.md, "ChoicePanelInline.h with literals").
- **CardPrintFlow (.sdata2 0x806DBF80..)**: the run starts with the eight
  name-key page pointers (`g_nameKeys*Ptr`, const pointers with
  initialisers in autodata sdata2_806DBF80.c), which own_pool does not
  handle. Defined in the file they land first, but then 1.0 still comes
  before DrawError's 640/480/320/240 (docs/thread_tips.md, "CardPrintFlow.cpp
  (not landed)"). The run sits in link order right after clRnkDisp and
  before clRsCard, which has no .sdata2 and defines the kana rows
  the pointers point to: one more sign that clRsCard and
  CardPrintFlow are one file (thread_tips, "clRsCard (+
  CardPrintFlow)"); clRsCard reads no float, so the 1.0 is not
  explained by the merge alone. Done 12-24 13:15Z for the floats: the
  unit owns 0x806DBFA0..0x806DBFC8 (an ordinary helper in front of
  DrawError holds the 1.0).
  Checked 12-28 (lane 2): the page pointers are CardSetupFlowDraw.cpp's
  since 12-24 (90c4adb51), CardPrintFlow is part of clRsCard.cpp since
  12-27, and `own_pool.py --list` lists neither.
- **MnCardRenew**: the compiled pool is 0x58 bytes against a 0x2C run;
  the extra literals come from inlines whose copies the linker drops.
  Checked 12-28 (lane 2): it owns its pool now (`own_pool.py --list` does
  not list it).
- **BootCheckManager::RenderOverlay strings**: "Device Check" and
  "MK2100-1-NA-MPR0-A36" stand before the nsWakeup checkers' debug
  strings, but MWCC emits literals after every named .rodata object, so
  they become literals only if the checkers' strings do too. All of those
  are used only by the nsWakeup headers this unit includes, but two of the
  objects (`..._rodata_80312E40`, `..._rodata_80312E9C`) hold three
  strings each that no code reads (dropped code), so they stay data, and
  with them the two strings in front.
  Checked 12-28 (lane 2): both are literals now
  (BootCheckManager::RenderOverlay.cpp, beside the per-check lines of the
  overlay); symbols.txt has no ..._rodata_80312E* object left.
- **Gotos below 0x80140000 that stay** (readability pass, 12-23; the
  goto form is the one that matches): WarpDashMgr's zone search (a
  `zone = -1; ... break;` loop changes code), CoinSystem_Init's error exit
  and its byte-offset row walk (a `CoinRowAt(offset)` inline changes code),
  Terrain_WallEdgeTest's `goto tested` (an inline helper per triangle
  returning 1 changes code; the shape still looks like an inlined
  function, so its exact form is open), clMnCardT01's `goto purchase`
  (the block moved under its `if` with a `return` changes code),
  csAnim/Cull_SphereInFrustum (loop escapes, natural), DVDLoad (error
  path), ClRomTable_PurgeAll's `goto found_entry` (a find-by-path inline
  returning the entry, over the local table or g_clRomTable, changes code). SuikaBallObj's goto went away (an `if` around the block).
- **Hand-copied blocks left as they are** (12-23, lane 2): ShadowBillboard's
  camera step computes the far distance and its fade twice (coin-jump
  branch and the smoothed branch); an inline helper, with pointer outs or
  returning the distance, changes code.
- **void * tables left in lane 2's range** (12-23, after typing clGame.cpp's
  spawn/finish/start tables, PlayerData's BitpackEntry layouts and the
  card checker texts): clGame.cpp has none left (the 88-word
  `g_kpCastleChallengeJointNames` was the 18 joint names plus an unreferenced
  `CourseObject g_testCourseObjects[10]`, split in symbols.txt on 12-23).
  CardCreate_Page's step tables cast only the two PostRace_StartScoreEntryFlow
  functions now (they really return void; the other prototypes match their
  unsigned char definitions since 12-23 evening). clCGame.cpp's
  g_miniGameCoinTables mixes step tables with plain int arrays (YI), so its
  casts stay (g_miniGameCourseData lost the casts on its plain float
  arrays; DK, KP and RB are other types). clGame.cpp's g_courseCoinTables is
  `CoinSpawn *` and Sci2Card_CardFaceTables' g_printGlyphs `unsigned char *`
  since 12-23 evening.
  FlowDispatcher.cpp's debug messages are string literals since 12-24;
  "application\n" stays a named object (the constructor loads it by its own
  address and it lies ahead of the literals; as a literal of the inline
  constructor it comes out last, also with the constructor defined first).
- **Owner header prototypes that differ from their definitions** (12-23,
  lane 2): `python3 -I tools/proto_mismatch.py` lists 130. Most are the
  Vec / Vec3 / Vec3f / float * family or int vs unsigned char (the second
  changes callers' code, so leave it); the ones with real type mix-ups are
  few (Sci2Card::IsNoCard `int *` vs `Sci2Card *`, Item_ShellPile_Spawn
  TaruState vs ItemWorkCommon, Tween_GetValue, TEXLoadPalette_Retry).
  SpriteGroup_CreateOrInit's was fixed on 12-23.
  Checked 12-28 (lane 2): proto_mismatch.py lists 12, all the same type
  spelled two ways (MathLib.h's `float (*)[4]` against the definitions'
  Mtx / Mtx44, CardSaveData_Parser.h's `unsigned char` against `u8`).

### Fakematch marks, count by kind (lane 1, 12-23 21:40Z)

145 marks in 80 files at main 1368816f8+ (tools/restoration.py
`fakematch_numbers`, the number Pages shows as "Marked fakematches"): one per
comment that says `fakematch`, in src/ and include/, libraries included.
Comments that only say "not a fakematch" are left out. By the words of each
comment (restoration.py FAKEMATCH_KINDS, first hit wins):

| Kind | Marks |
|---|---|
| Compiler setting (pragma, scheduling, inlining) | 35 |
| Source shape (casts, temporaries, statement order) | 32 |
| Register allocation | 30 |
| Function or data order (reorder tool, specialization, deferred codegen) | 18 |
| Permuter output | 17 |
| Uncalled function that only places strings or literals | 13 |

By area: src/game 119, include 12, triforce 9, sysdolphin 2, thp 2, dolphin 1.
Most marks: car.cpp 12, clEnemyRunInterface 6, clEnemyThink 5,
KartMovement 5, clEzNamCam2 4, miyazakishare 4, acsocket 4.
tools/data_order.json and tools/text_order.json are gone since 12-27, tools/extab_order.json is empty since 12-25.

The count was 122 at 04:52Z and has gone up, not down, during 12-23:
pragmas that used to carry no comment got one (amsrv, amnet, THPDec,
cobj/texp, OSAudioSystem), and so did the .rodata-offset reads in
clEnemyRunInterface/DListUtil. The "about 90" figure counted something
narrower. `git grep -i "fakematch ("` (comments that name a kind in
parentheses) gives 100, and src/game alone gives 119.

### Order tables and hand-written order left (lane 1, 12-24 00:10Z)

Every unit whose layout still comes from a declaration rather than the
compiler. Method for all of them: read the target's extab (generation order)
next to its text order; under `-sym on` each file gets its own .text in the
order its first function was generated (thread_tips "car.cpp under -sym on").

None left since 12-28.

### Pool order above 0x801D0000 (lane 1, 12-23; checked 12-27, lane 3)

Landed: clMnPopup, clFlowBtPlease, KartInfoPanel, clTPLLoad, clMnBackTask,
MapAnim, and since 12-23 clMnCardT01, clFlowEntryBT, RsContinue00,
MnCardRenew, CardPrintFlow, clEnemyRunInterface and MnCardSys (each has its
own .sdata2 in splits.txt now; see docs/notes/function_renames.md and
thread_tips "A unit that reads its strings off another unit's first object
is the tail of that file"). Left as autodata:

- **clDNStartDino** (sdata2_806DB500): tools/own_pool.py gets the pool right
  (all but the named eight-byte table at 0x806DB500 in front), but
  Hinoko::Spawn changes registers around the inlined SetEmberPosition: the
  half constant loads into f2 instead of f5. Not fixed by dropping `half`,
  by moving its assignment, or by folding `sample` into one expression.
  Tried 12-27 (lane 3, own_pool on the unit, Spawn compared with the target):
  a `Jitter()` member for the shared `0.7f * Rand() + 0.5f` used by Spawn and
  MoveEmber, the velocity expression passed straight as SetEmberPosition's
  argument, the scale read through a `const Vec *`, the velocity store before
  the `half`/scale loads, the locals declared scale first: Spawn stays 17
  lines off (16-19), always the same swap. The target colours the random
  table base r10 and `g_emberScale` r9 and keeps 0.5 in f5; with the pool
  owned it is the other way round in both register files, so what changes is
  the order in which the two address bases and the 0.5 load are created, not
  one expression.
  12-28 20:30Z (fable thread): with every label written as its literal the
  pool is the target's to the last byte; Spawn is the only thing left, 12
  words, all register numbers (the scale base r10 for r9, the table base r9
  for r10, 0.5 in f2 for f5). 7,200 generated forms of SetPosition and its
  call (member, free function or written out; the scale by reference, by
  value, as three floats or a Vec; 0.5 as a literal, a local, a parameter or
  shared with the caller; the parameters in any order; six ways to form the
  product): 12 at best, with and without the cast. 0.5 is coloured last in the
  target, so it was a local born before the others; a local that holds a
  literal is folded, and an array, a Vec or a reference costs three
  instructions.

### unk members left in include/game (lanes 1 and 3, 12-23; checked 12-27, unchanged)

Checked 12-23: every remaining `unk` member in include/game has no reader in
the source, so its use cannot name it. KartMovement.h unk34, unk1C0, unk1D4,
unk1EC, unk24C, unk250, unk2C0, unk2CC, unk2FD and unk31C are not accessed at
all; unk2D0 is only cleared next to jumpBoost when a drift ends (car.cpp).
KartTuningEntry.h unk08/unk0C/unk34/unk54, KartPreview.h unkD8 and
KartDriver.h unk230 are written only. CarObject.h/clCarObject.h unkEC and
unk100, LauncherItemWork.h unk_01C: written only (lane 3).
Checked 12-28 (lane 2): KartMovement.h unk2FD is read too (KartMovement.cpp
PhysicsStep, next to jumpBoost), but only the constructor writes it (0), so the
test never passes and its use still cannot name it.

### Local structs that copy a shared type (lane 2, 12-23)

`python3 -I tools/partial_views.py --md` lists structs defined inside a .c/.cpp whose
named members sit at the offsets and sizes of a type in include/game. 12-28 21:10Z (lane 1): 8 left, and the ones looked at are unrelated records that only share offsets (ShadowTree's joint Proxy against GXChannel, MapEffectFA's EffectKey against CSAnimKey, DebrisBurst's Debris against KartTireFX; also EffectSteering's ESRing / Bitpack, clRBBubble / Ember, clDKOstrich / HomingMarker, clDKBirdB / JDCamera, clWater / SwitchNode by name). The rest of this section is the 12-23 history. Count on 12-23
before the folding pass: 63 local structs in 43 files looked like partial copies of 49 shared types.
Earlier on 12-23 the objview headers and 17 item/effect views were folded already
(Gabyou*, GabyouTriple, TaruItem, Item_FireBall, NebanebaOilItem and friends), so they are not
in it. A hit is a lead: several are unrelated records that happen to share offsets
(Bitpack, ShadowEntry, FadeTrack...), and item work-area views match whichever kind's
work type comes first (StarWork, TaruState, BananaState) when the real home is
ItemWorkCommon or the kind's own work. Folding method: docs/thread_tips.md, "Folding
per-file item and effect views". Units owned elsewhere (auto_ONKARTHIT_block,
clCSSceneAttract, DbgMenu, clFlow, the 0x80140000-0x801D0000 screens) wait.

Folding pass on 12-23: 63 → 35. Folded (each byte-identical): PcbConn/PcbListener
(derive from TCPConn/TCPListenState), clEnemyParam CourseTuning (AICourseTuning),
HitEffect.h users (DrawEffect), DrawEffectItemFx and Onchi Speaker effects (DrawEffect),
KartBoost (KartMovement), clEnemyThinkBox FramePairRecord (AIPairRecord),
clCGameWC/BiribiriLand hit info (ItemObject), KartItem AnimStateObj (KartDriver),
csAnim_Reset (clCSAnim), ClStream StreamBuf, DrawEffectKartFx trail payload (KartFxState),
Item.c GabyouSprite (ItemObject), the twelve Gabyou/Onchi work-area contexts
(ItemWorkCommon, which gained u00 flag names, children[2] at +0x5C and a DrawEffect
view of +0x4C) and clRipple/clSea vertex attributes (VtxDesc).

What the 35 left are:

- Units owned elsewhere (13): car.cpp ×7 (CarObjectManager, KartDriverBusView,
  KartDriverHitView, CarHeadView, OnHitEvent → ItemObject, ItemStateBlock, ItemEffectLaneRun),
  DbgMenu.cpp ×2, clCGameKP.cpp ×2, clFlow.cpp, clCSSceneAttract.cpp (ListValueNode → clCSAnim).
- 0x80140000-0x801D0000, third lane (9): clFlowChara CharaJoint (HSD_JObj), flow_course,
  clDKBirdB, DebrisBurst, SceneFog, clDKOstrich, MapEffectFA, clRBBubble, clWater.
  Checked 12-23 (lane 3): the eight still listed are unrelated records that share offsets
  (EffectKey is a five-word magic-stick key, not CSAnimKey; BubbleParticle is not Ember;
  DKBirdMarker / JDCamera, Debris / KartTireFX, ArrowLayout / RivalAvoidanceCandidate,
  WaterItem / ShadowEntry, Ostrich / clWarpAutoRun likewise), so nothing to fold.
- SpriteSlot.c SpriteSlotInit: folded into SpriteSlot (lane 2, 12-24 10:07Z). Its
  "scale" at 0x18 and "position" at 0x1C are the alpha and r, g, b the initialisers set
  to 1 (Object_SetColorRGBA reads them), and its completed flag at 0xA is SpriteSlot.state.
- Done 12-26 (fable thread): kartmove/KartMovement.cpp has one KartMovement, with SpeedCurve
  (types/SpeedCurve.h) and SpeedTable; the private view headers are gone.
- False positives, offsets only (10): ESRing (Bitpack) and ActionShakeResetState in
  EffectSteering.cpp, SpecialFaceNative in clPlaneHitManager.cpp, TextureBank801F in G2DLoad.cpp,
  ShowAnimCommand in ItemShowcase.cpp (a keyframe table), PCShake in ShadowBillboard.c,
  DisplayBufferState in DisplayBuffer.cpp, OrthoCamObj and CamView in OrthoCam.c, RIFollower in
  clCGameRB.cpp.

Not in the count: auto_ONKARTHIT_block.h still declares CarObject_HandleObstacleHit with
`struct BiribiriHitInfo *`; the type is ItemObject (owned unit, left as is).

Checked 12-28 (lane 2): `partial_views.py --md` lists 8, each an unrelated
record that only shares offsets: ESRing, EffectKey, BubbleParticle,
DKBirdMarker, Debris, WaterItem and Ostrich as above, and ShadowTree.cpp's
Proxy (a list node over a joint and its saved child and flags; GXChannel
binds a display object).

### Object rewrites after the compiler (lane 2, 12-28)

Every step that changes a compiled object before the link, found in
configure.py, tools/project.py and the tools they call. Measured 12-28 with a
clean build where each step logged what it changed in every object, then two
more clean builds with a step switched off.

| Step (tool) | What it changes | Objects | Needed for main.dol? | Proper fix | State |
|---|---|---|---|---|---|
| postprocess_sdata2, "export" | an `@N` literal in `.sdata2` gets the target's name and global binding | 117 (MSL math, most item units, BlockItem, CalcSoundDirection, ...), 1245 literals | no: a clean build with exports switched off gives the same main.dol (no other object reads one of these names) | none for main.dol; the names only line up objdiff's data symbols | leave, or move the naming into the report step |
| postprocess_sdata2, "import" | an `@N` literal becomes an undefined reference to another unit's pool entry | DrawEffectKartFx 129 (12-29: no other unit left; cobj.c and clEzNamCam2 have none now, their undefined .sdata2 symbols are named objects they read by name) | yes | the literals in the unit that reads them, in the target's order | DrawEffectKartFx only: needs a function the link dropped (lane 1, 12-28: one unreferenced function storing 2.0f, 0.0f, 1.0f, 0.1f, 5.0f, 3.0f, 0.2f, 0.05f last in the file makes main.dol identical); a guessed body, so not added. Measured 12-29 (lane 3) from the built objects' undefined symbols that symbols.txt places in .sdata2 |
| postprocess_extab_user, target_names | local `@N` objects and extab entries get the names the split target object uses (`@etb_`/`@eti_`, `lbl_`, `jumptable_`) | 380 extab units, about 24,700 symbols | no: a clean build without this renaming gives the same main.dol (SDK data in the report drops 236,396 to 236,060 bytes) | none for main.dol | leave |
| postprocess_extab_user, tools/extab_user_renames.json | weak function names, `active:` (force_active) | car.cpp 4 (StlList_*), KartMovement.cpp (GroundHeight destructor), MnCardSys.cpp (`@788`, active) | yes | per entry: the real template or class, a reader of the object | lane 3 since 12-29 (the fable thread stopped). car.cpp: the four are MSL's `__list_imp<const void*>::remove_if` and `__list_deleter<const void*>` erase/insert/ctor, and the image has them twice, car.cpp's copy (0x80052508..0x80052744) and a later unit's (0x8005FE04..; symbols.txt already gives that one the mangled names); with one name the linker keeps one weak copy, so the rename keeps both. KartMovement.cpp: the target's exception table names Vec3c's destructor for a local of one float; tried 12-29 a Vec3c local instead (rename entry removed): the constructor's frame grows by 8 and its stores move, main.dol changes. MnCardSys.cpp: lbl_803BFF08 is "clYTaskManager<clMnTaskInterface>", the RTTI name the compiler writes with the class's table; the image's table and record of that class are clEzNamCam2's (0x804E533C, 0x806D0040, whose record points at clEzNamCam2's own name 0x803BE658), so nothing reads MnCardSys's copy and our link drops it; the original kept it. No source form gives an unread string a reader without adding one. |
| mwcc_sjis_ctor_bridge rule (configure.py) | runs postprocess_extab_user on five units without extab | jvsio, JigenBakudanItem, PieItem, Rumble, PlayerData_FromLegacyCard | no: none of them has a json entry left, so only the target_names step runs | drop them from the list once the report does not need the names | leave |
| reorder_extab (from postprocess_extab_user) | puts extabindex in address order; extab in a declared order | every extab unit; tools/extab_order.json declares 0 | extabindex order: MWLD refuses an index out of order | none | done for extab order |
| dtk extab clean --padding | writes the original padding bytes into extab entries | 375 units (232 with bytes, 143 empty) | yes | none: the original's padding is whatever the compiler left there | standard dtk step |
| postprocess_autodata | drops `.comment`, pins 4-byte alignment (align4.txt) | sdata2_806D51BC, sdata2_806D52E0 (12-29: the only files left in src/game/autodata) | yes, while the data has no unit of its own | define the objects in the unit that owns the range | both are DrawEffectKartFx's pool: the same dropped function as the import row (lane 1, 12-28). rodata_803F1C9C (MWRTTI), sdata2_806DA570, sdata2_806DA080 and sdata2_806DB500 went 12-28 |

How it was measured: a wrapper around each postprocess command compared the
object's symbol table and section list before and after the step (local
renames that change nothing for the link are counted apart). The two switch-off
builds were done with copies of the tools under the scratchpad, so nothing in
tools/ changed.

### Data left in src/game/autodata, and why (lane 3, 12-24)

**State 12-25 19:00Z (lane 3), biggest first; sdata2_806DA570 (clEzNamCam2) and rodata_803F1C9C (MWRTTI) went 12-28; the 4 files below are what was left then; on 12-29 only the two DrawEffectKartFx files remain.** On 12-25: 10 files, 1,417 bytes, 264
objects. Users are taken from the built objects' undefined symbols.

| autodata | Objects | Bytes | Read by | Range / lane | Why it stays |
|---|---:|---:|---|---|---|
| sdata2_806D51BC + sdata2_806D52E0 | 129 | 544 | DrawEffectKartFx | below 0x80140000, lane 1 | literal order: eight constants sit where no function of the unit numbers them (table below) |
| sdata2_806DB500 | 32 | 140 | clDNStartDino | 0x801D0000 and up, lane 3 | owning it changes Hinoko::Spawn's registers |
| sdata2_806DA080 | 21 | 139 | card2 18, PlayerDataCard 13 | lane 2 | two units read one pool |

Named pools still written as `lbl_` objects in their own unit (`restoration.py
left`, "compiler-made data"): 181 in 6 files on 12-28 (586 in 41 on 12-25),
every one with a reason next to it: clDNStartDino.cpp 83,
resultscene_shared.h 80, one more 1 (cobj.c owns its pool since 12-28).

Checked 12-28 (lane 2): sdata2_806DB500 is gone too. clDNStartDino.cpp
defines the 27 floats itself, after the last function that reads them (the
extern declarations stay at the top): the compiler then loads them as objects
as before, Hinoko keeps its registers, and the unit's .sdata2 comes out as the
target's (the table, the floats, then the literals "jobj.h", "jobj", 30.0f,
80.0f). With the definitions above their readers MWCC folds them into
literals and writes each value twice.

Checked 12-28 (lane 2): sdata2_806DA080 is gone. Its 21 objects are
PlayerDataCard.cpp's own .sdata2 (defined there in the same order, splits.txt
gives the unit 0x806DA080..0x806DA120): card2.cpp only reads them, and
PlayerDataCard comes before card2 in the link order. main.dol matches.

The older notes follow.

55 files, 13,682 bytes; less clCGameDK's 128 bytes since 12-24 03:40Z ("Data in its own unit" on Pages: 99.4 %). Each one
belongs to the units that read it (users from the built objects' undefined
symbols; the full table with object counts is
`docs/notes/autodata_users.md`). Nothing here can
be moved by hand today: moving a pool needs the unit to compile the same
literals in the same order (`tools/own_pool.py --all`, run on all 21
candidates 12-24 01:30Z: only MnPromptPair passed, and it gives a dtk
link-order cycle; reasons below), and moving an object needs its unit's
boundaries.

**.sdata2 pools read by one unit** (own_pool's reason, 12-24):

| autodata | Unit | Why it stays |
|---|---|---|
| sdata2_806D51BC, sdata2_806D52E0 | DrawEffectKartFx | literal order. Tried 12-24 with the two files joined and `OWN_POOL_EXTEND=1`: the compiled pool matches through 0x806D51BB (the owned part), then the target goes on with 2.0, 1.0, 0.1, 3.0, 0.2, 0.05 (first read by DrawEffect_Cb_WheelSpark_Bind4D and the KartItem/KartTrail callbacks) and ours with 15.0, 500.0, -20.0; 2.0 and 3.0 come only at +0x88/+0xC4. Looked at again 12-24 (fable thread): the source already has every constant as a literal, and the compiled pool is the target's with eight entries moved: the target has 2.0, 0.0, 1.0, 0.1, 5.0, 3.0, 0.2, 0.05 right after the initialiser objects and then exactly our order without them. KartFx_Master_Update is the last function of the file and so the first one generated, and it starts with 15.0, 0.0, 500.0, -20.0; no function of the unit reads the eight in that order (2.0 is first read by the 13th function, 3.0 by the 23rd). Small aggregate initialisers are written when parsed and are not shared with literals, so they are not it either. What fits is one or more functions defined after KartFx_Master_Update that are not in the image (thread_tips "A pool constant no function order explains"); their bodies would be a guess Confirmed 12-28 (lane 1): with DrawEffectKartFx's .sdata2 split extended to 0x806D53E0 and both autodata files deleted, one unreferenced function added as the last of the file that stores 2.0f, 0.0f, 1.0f, 0.1f, 5.0f, 3.0f, 0.2f, 0.05f in that order makes main.dol identical (MWLD strips the function, its constants stay). Put first in the file instead, it changes nothing. Not committed: the body is a guess and would be a fakematch mark. Also tried 12-28: the file's ten `static inline` helpers as plain `static` (their own copies get numbered where they are defined): the pool does not change. |
| sdata2_806DB500 | clDNStartDino | Hinoko::Spawn changes registers (section above) |

**.sdata2 pools read by several units**: sdata2_806D8798 (ChoicePanel's
constants: resultscene_nm1, RsContinueTaskBT, MnCardRenew, AccoladeTA,
NextRaceBT, clFlowCard; waits for ChoicePanelInline.h literals, fable
thread), sdata2_806D9960 (clFlowCard + clFlowEntry; clFlowCard's keyboard
pointers are not floats, clFlowEntry's order fails), sdata2_806DA080
(card2 + PlayerDataCard, lane 2's card section), sdata2_806DA268
is gone (12-25: DisplayContext.c owns it), sdata2_806DBFE0 is gone (12-24:
RsContinue00.cpp owns it).

**.data/.rodata/.sdata objects**:
- Remnants with no reader, kept for their bytes: none left as files
  since 12-24. data_8049B550, rodata_8039C600, data_80491200 and
  rodata_803F1048 were weak class tables and names (clFlowBtPlease.cpp,
  clKPChara.cpp and clRubStar.cpp declare the classes with inline
  virtuals and the compiler writes them), data_803F776C was the linker's
  padding in front of KartItemRender.cpp's 32-aligned image
  (docs/thread_tips.md, "Zero words behind a unit's tables"). Also the unread entries of rodata_803EFEA0 (17)
  and rodata_803F0824 (1).
- Read by units named after one function, whose original TU is not known
  yet: none left in .sdata since 12-24 (sdata_806CF198 is
  clGameTimeAttack.cpp's own, sdata_806D09C8 RoundResult.cpp's).
  (sdata_806CFEF0 went 12-24 with PathRule.c and AI_GetHitCooldown.c
  joined into clEnemyParam.cpp; rodata_8032D9C8 went to Item.c, ItemObject_Tick.c and
  ItemObject_Teresa.c on 12-24: each unit owned a part of it. sdata_806CF0D0,
  the card command settings, is Sci2CardRW.cpp's .sdata
  since 12-24: its strings are that unit's and it lies between
  KartJointData's and clGame's .sdata. data_803FE8D8, the printer checker's
  state constants, is CardPrinterChecker_States.c's .data: the unit defines
  all four handlers. sdata_806CF3C0 went to its eight item units the same
  day without a merge, docs/thread_tips.md "Initialised small data in
  autodata".)
  file. (rodata_8032D9C8 went to Item.c, ItemObject_Tick.c and
  ItemObject_Teresa.c on 12-24: each unit owned a part of it. sdata_806CF0D0,
  the card command settings, is Sci2CardRW.cpp's .sdata
  since 12-24: its strings are that unit's and it lies between
  KartJointData's and clGame's .sdata. data_803FE8D8, the printer checker's
  state constants, is CardPrinterChecker_States.c's .data: the unit defines
  all four handlers. sdata_806CF3C0 went to its eight item units the same
  day without a merge, docs/thread_tips.md "Initialised small data in
  autodata".)
- Debug menu: nothing left. Everything is defined in DbgMenu.cpp; its class
  names came in on 12-27, with a stand-in for clHidaka_test99, the scene the
  linker dropped (marked there).
- Continue screen: done 12-24. rodata_803EFEA0, rodata_803F0824,
  rodata_803F08B4, sdata_806D0970 and sdata2_806DBFE0 are RsContinue00.cpp's
  own sections (shared header tables, string literals, pool).
- rodata_803BFEF8 ("MnCardSys.cpp" and the weak template's type name) is
  MnCardSys.cpp's since 12-24 (lane 2; thread_tips, "MnCardSys.cpp is MnCardSys.cpp").
- rodata_803BFF40 (the card menu timeouts) is UISeHelpers.c's since 12-24:
  it opens the .rodata after MnCardSys's, 8-aligned (lane 2).
- Others with one reader but outside its unit's range: rodata_802E9828
  (Terrain; measured 12-24 by the fable thread: Terrain_WallEdgeTest
  matches only when the zero segment is declared without `const`. Every
  const form, static, global, array, function-local, or extern const with
  the definition behind the function, gives the same 19 different
  instructions, and a local `= { 0 }` initialiser copies with four lwz.
  So Terrain.c saw a non-const declaration while the object lies in
  .rodata: it is defined `const` in another file. By link order that file
  is one of the data-less units between clRom.cpp and StrPcbDevice.cpp:
  CollisionFile_FixupPointers.c, QuadFrame.cpp;
  nothing yet says which).

### Objects still to name (lane 3, 12-24)

Recount at 0x801D0000 and up, outside the card and PlayerData units (lane 3,
12-24 21:30Z): `fn_` 16, all comments that name a former file; `lbl_` 428,
nearly all `.sdata2` pool constants (they become literals with their pool,
`own_pool.py`, not names); 63 other address names, of which clMnPopup's
msgString_ texts and the hand-built RTTI objects stay for the reasons below.
Named now: g_dnLensflareHideArea, the row type EnemyItemReaction
(g_enemyItemTable), clCSSceneGetRace_private.h (was anon_80224ECC), clCSSceneAccoladeTA_types.h (was anon_8021BC44Types.h); lane 1
named g_enemyKartHitRadius and keeps clEnemyHitPosture_bss_806D18D8..1900
(no reader). No `param_N` or Ghidra locals are left in these units.

The 261 initialised and zero-data objects a source still spells by an
address name (01:30Z): 36 clMnPopup tables are named by their text
(docs/notes/function_renames.md), 11 were compiler-made (6 switch jump
tables, 5 .sbss2 initialiser copies) and no longer count. The 214 left are
listed with their source read/write counts in `docs/notes/data_to_name.tsv`.
No name is guessed: an object gets one only when its readers show what it
is.

- **74 with no reader in any source** (defined, or only written): their
  meaning cannot be checked, so they keep the address name. Kinds: variables
  only ever set (SetCourseParams_data_806CF10C, BtMode_Init_*, VSMode_Init_*,
  NamCam_GetImageHandle_bss_806D1074, DMAChannelManager_Init_data_806CEF20,
  DemoFlow_ResetTwoFlags_bss_806D14A4, the kart visual's secondary
  counter, g_kartVisualSecondaryCount since 12-28); hand-built type_info of the
  stand-in view classes (*_RTTI_*, whose real class names are not known);
  tables kept for their bytes (sUnusedDefs_803733D8, BootDispatcher's three,
  the autodata remnants in "Data left in src/game/autodata").
- **140 with readers** (03:00Z): 19 more are named (items, checker lines,
  course display, cobj's ref size, AccoladeTA's keyboard pages;
  function_renames.md "second batch"), and the 26 ChoicePanel string copies
  in AccoladeTA and the continue screen are tagged `data:string` (as strings
  read by name they still count until they become literals). Kept by
  address, with the reason:
  - the attract screen's 33 sprite key tracks: each is only the track of the
    sprite whose resource id stands beside it in a script table;
  - CourseEnvironment's 15 zone object tables: near-identical variants of
    the Yoshi land (YIA_*) and dino stadium (DNA_*) objects, told apart only
    by the zone row (course layout) that points at them;
  - item ids without an enum name (CardSaveData_Parser/PlayerData::GrantItem
    pools 2 and 6: ids 159..258);
  - compiler aggregate copies a source still spells (zero Vec3 in Scene3D.c
    and car.cpp) and the amcoin/clEzMenu objects that already have readable
    aliases (`#define Coin ...`, the PMF tables in clEzMenu's data order).
  - the continue screen's .sdata/.data pairs in autodata (lbl_806D0978,
    clRsContinue00_Update_data_806D0980/0988 and the base lists 804EEF78/84)
    are hand-built type_info of clYTaskInterface, clMnTaskInterface and
    clMnCardT0Interface. Their real names are `__RTTI__16clYTaskInterface`
    and so on, local in every unit; here two autodata files refer to each
    other, so a local name cannot link until the objects move into their
    unit (RsContinue00, "Data left in src/game/autodata");
  - PCB broadcast flag bytes (PCBComm_BuildBroadcastSlot_bss_806D12A0/12C4,
    clGame_bss_806D12AE): copied into the slot header's flag fields, never
    tested, so what they flag is not known; the THP decoder's timing array
    (THPDec_bss_806A4A40, read only by the THP_PERF macros); the 99-entry
    popup text copies (lbl_803F0470/0618, lbl_803C5F40/60E8: weak copies of
    ChoicePanel's tables, fable thread).

### void * left above 0x801D0000 on purpose (lane 3, 12-24; checked 12-27)

- csSceneCoinMilage.cpp declares the TexMgr_* setters and TextRenderer_Draw
  with void *, because it passes both TextManager (texts[7]) and TextSprite
  (the per-row `text`/`tmp` members). TextSprite is a TextManager under its
  own name so that the weak constructor and destructor stay where the
  original has them (types/TextSprite.h). Including game/TexMgr.h needs
  `.tm()` at about 30 TextSprite call sites, or TextSprite folded into
  TextManager with the weak copies checked. Both tried 12-24: TextSprite
  members as TextManager make the scene's earlier functions 0x2C bytes
  longer (the inline constructor), and `.tm()` at the 32 calls costs
  StateLines a saved register (12 bytes) through the inlined clGetCoinLine
  constructors.
- Destructors still called by their mangled names (checked 12-27): clEzTop,
  clFlow, clCGameDK, clCGameMR and clCGameWC have none left. Left:
  clCSSceneAttract (`__dt__12HomingMarkerFv`, lane 2's range), car.cpp
  (`__dt__15CollisionObjectFv` declared), clGameBattle (`__dt__11LakituStartFv`;
  the file has a mkgp2-pc patch) and clRsCard's receipt, a SetupReceipt *
  passed to CardEntry's destructor (card area, lane 2).
- GetRaceContextPtr (0x8009C15C), CollisionTest_CalcPenetration's checker
  and the SpriteHandle/clNormal3D re-declarations are below 0x801D0000 or
  shared with lane 2's files; lane 2's tools/helpers/redecl_void_params.py
  lists them.
- SteerMgr::ApplyItemHit takes `ItemObject *` since d40562461.
- clEnemyThinkBox's start-phase speed setters index
  EnemyParam_GetKartSpeedScales()[kart] since a1e5ef732.
- The Terrain functions: Terrain.h matches Terrain.c, but about 20 files
  keep their own copies with Vec3 / Vec / Vec3f / float * positions and
  int / void * outputs. Terrain_GetGroundHeight(WithPenetration) take
  float * and carry volatile fakematches, so retyping the definitions to
  Vec * was left alone; including Terrain.h needs `&pos.x` or casts at the
  callers.
- ObjectChainRenderPrivate.h no longer declares Object_DriveAnimMatrix /
  Object_RenderJObjTree (6199b913b: clNormal3D.h in their users).
- DrawEffect callbacks defined on their own views keep a
  (DrawEffectCallback) cast at DrawEffect_SpawnDirect: TripleBladeRing_Update
  (the ring's tail from 0xD4 is not DrawEffect's) and Effect_Noop_Update
  (void). CharaPop12_SpawnAll and CelebPop17_Update take the DrawEffect
  since 12-24 11:30Z (lane 2).
  Item_Tick_Magnet.c still declares TripleBladeRing_SetWorldYaw with
  DrawEffect * for the same reason.

### Not remaining work

- Asm that is asm in the original sources (Dolphin OS/mtx, TRK, MusyX
  runtime, `HSD_SaveContext`): `docs/agents/asm_fn_split_20261109.md`.
- PC-only behaviour, renderer or platform code: that is mkgp2-pc.

### void * redeclarations left (lane 1, 12-24 09:50Z, updated 11:10Z)

`python3 -I tools/helpers/redecl_void_params.py` counts 0 on 12-28 21:05Z (lane 1; the table below is the history of how they went), 11 on 12-27 22:40Z (lane 1 typed WanwanItem, NebanebaOilItem, GabyouTriple and ItemObject_Tick's), 39 at 12-24 21:45Z (clLineManager's Waypoint view typed then; most of the rest are rows below, other lanes' card/sprite units, or Item.c's HitItem), 127 at 11:05Z (229 at
09:50Z, 1227 at 07:08Z). Lane 1's types that stay, with the reason (details
in docs/notes/function_renames.md, 12-24 lines):

| Type / functions | Count | Why it stays |
|---|---|---|
| clCSSceneAttract.cpp: RaceCam (RaceCamera is clShadow, and clItemBoxManager / SetActiveCamera come from their headers since 13:50Z), FlashOverlay, NamCamTexture | ~10 | RaceCam's comment: typed as clACamera the unit emits clACamera's inline destructor elsewhere. The clNormal3D, LObjList, TextManager, CObj_*, SprScene, CoinSystem and get_title_name ones are typed since 11:00Z. |
| csSceneCoinMilage.cpp TexMgr_* / TextRenderer_Draw | 6 | Its TextSprite members passed as `text.tm()` move the DOL (12-24 11:08Z try); a plain cast would only hide the view. |
| ClSoundVec (clsound_spatial_private.h, ClSound.h) | 1 type | ClSound.h with `struct Vec` clashes on the host with dolphin/mtx.h's anonymous `Vec` typedef (CardCreate_Page.cpp, ClSound.c). |
| WeatherSystem.cpp SoundMgr_* / ClSound_* | 3 | Including ClSound.h there gives a multiply-defined g_weatherSystem at link; ClSound.h's comment says the unit keeps its own prototypes. |
| clRom / Archive_GetCurrent, clRom::Release | 5 | Lane 2 types the archive fields of clNormal3D, clCamera and LObjList as clRom * (push 12-24 11:37Z). |
| PathManager::UpdateAll | (counted) | Callers now use PathManager * as PathManager.h; the definition keeps its UpdateManager view, so the tool still counts them. |
| NamCamTexture / NamCamTexture_Restore (clTPLLoad.h void *) | 4 | Each caller passes its own wrapper of the 0x4C-byte texture state: TransitionRenderState<T> (opaque bytes with an inline constructor), clEzNamCam2's NamCamByteHolder (deletes it as bytes, so no destructor call), G2DLoad's G2DGXState (out-of-line destructor) and a clCSSceneAttract local. NamCamTexture has a user destructor, so putting it in those places changes what each unit emits; take each wrapper with its unit's order work. |
| Single prototypes tried 12-24 12:20Z (lane 3) | ~20 | Typing the parameter fails because the caller holds another view of the object, so each needs that view replaced first: MJObj_SetColorRGBA_Float (clNormal3D.cpp passes void *), Waypoint_FindBestAhead (PathManager's UpdateManager), RankSlot_AppendOrUpdate (KartItem), ShadowBillboard_Tick / CObj_* (car.cpp's and ShadowBillboard's LineCam), PlayerData_LoadFromCard (CardReadPlayer), Path_CountWaypointsAndSnapGround (clLineManager's void * table), Item_PropagateHitToDriversInRadius / ItemHitRegistry_RemoveEntry (ItemObject passed as HitItem), StrPcb_ForceRun_Neutral (CoinStrPcb), clMnPedalSprTask_Close (clCSPartsChallenge's HandleF; clRsCard's three take hand-written __dynamic_cast results), clPlaneHitManager::AddFace (clKPTrap's void * mesh), MObj_SetRenderModeFlags (LensFlare), FlashFadeOverlay_Draw, PreviewModel_Queue, SpriteAnim_Draw, KartController_GetRenderObj (clEnemyRunInterface's Read_U32 table). |
| Item* / SpriteHandle* / card declarations (lane 2, 12-24 23:00Z) | 91 files-by-function left | tools/helpers/decl_variants.py --game: each caller's own prototype was replaced by the definition's, one file at a time, kept where main.dol stayed the same (ItemHit_Dispatch and 51 more functions, about 180 files). Left: the callers that pass another type the compiler needs (a Vec by value, a float timer, an int where the definition takes unsigned char, void * handles), most in Item_ComputeYawRelativeApproach (12), Item_ProbeLateralGroundPitch (10), Item_ProbeForwardGroundPitch (9). Those three are the by-value pattern of docs/notes/port_abi.md: the callers pass `Vec` by value (MWCC passes the address of a copy) while other callers pass a plain address, so neither form fits all and the wrapped prototypes stay. |
| SoundMgr_* (lane 3, 12-24 15:10Z) | WeatherSystem 8 + SE ~25 units | SoundMgr_SE.h now has the definitions' types (position by value; SoundMgr_PlaySE_WithChannel's definition took it as `int`, now `Vec`, with a host `_ByAddress` entry like Positional's) and 20 units use it. Left: (1) the WeatherSystem.cpp wrappers return int, but clPacnflower, mapeffect, MapEffectFA, KartAudioChannel and SoundMgr_SE.c read the result as unsigned char (the target masks it, e.g. clPacnflower::Update after SoundMgr_IsReady / SoundMgr_PlaySE) and pass the pan as int (no mask), so the original callers had their own prototypes too; returning unsigned char from the definitions adds the mask to the ~20 WeatherSystem.h users instead. (2) Callers that copy the position into a named local and pass its address (Item_UsaMimi, Item_GunyaGummi, DokuKinokoItem, Item_PrincessBird, Item_ItemFuuinMisile, Item_Kamen, Item_OjamaFrame, Item_Explosion, Item_PetitMonster, RakugakiPenItem, Item_BikuriHako, Item_BossGaraga, NebanebaOilItem, ItemObject_Harisenbon, ItemObject_Teresa, ti_flight / ti_active): passed by value, the compiler's copies take other stack slots (ShellItem_TickActive: the two copies swap places), so these keep the pointer prototype; ItemObject_Tick, Item_Kumo, Item_PumpShot, TaruItem and Item.c mix both forms in one file. |
| MathLib.h / clNormal3D.h users (lane 3, 12-24 15:45Z) | 11 + ~45 | `owner_header.py use --loose` one file at a time: BananaTripleDispatchPrivate.h and 16 clNormal3D users switched. The MathLib ones left hold another view that MWCC needs (Mtx44_TransformVec3 / Vec3_Lerp with the vector by value, GetSpawnPosition with reordered parameters, AngleStepTowards_Shortest with a `double` target in GabyouTriple, DrawEffectAccess.h's 15); the clNormal3D ones mostly fail with "illegal function overloading" (their own prototype returns another type, e.g. `void Object_RenderJObjTree` or `int clNormal3D_Exec`, or takes `HSD_JObj *` where the header has `void *`), clDKRain.cpp builds but its host compile meets dolphin's Vec typedef. Item.h (24 users), KartItem.h (44) and SpriteSlot.h (30) the same way at 16:00Z: none of Item.h's, 16 of KartItem.h's and 7 of SpriteSlot.h's switch; the rest keep a by-value or reordered MWCC view (SpriteSlot::SetTransform with the Vec by value, Item_ProbeForwardGroundPitch, Item_CheckWallCollision, ItemHit_Dispatch) or a prototype with another return type ("illegal function overloading": KartDriver_GetKartRootMtx and others in the race scene units). jobj.h (16:45Z) now declares the 13 jobj.c functions game units call, with the definitions' types (HSD_JObjDispAll takes the view matrix; mapobject.h and clMRAirShip_inlines.h say so too) and 41 of 66 users include it (three more wait for open unit-claims); the rest declare another return or parameter type (model.c `HSD_JObjLoadJoint(void *)`, HSD_JObjGetDObj returning a local DObj view, clMiyazaki's namespaces). New include/sysdolphin/baselib/cobj.h (17:00Z, the callers' `void *` view of HSD_CObj; cobj.c itself takes HSD_CObj *) in 6 users (clCGameMR and clCSSceneCourceAdj wait for open unit-claims); miyazakishare.cpp keeps its own. GX SDK headers (17:40Z): only ConfettiField.cpp could drop its local GX prototypes; in the other 13 users `dolphin/gx/*.h` pulls dolphin/types.h, whose libc/stdio.h needs `<stdarg.h>` on a path game units do not have (or clashes with their own INT_MAX/va_list/GXColor), and DbgMenu, DrawEffectSpriteFx, G2DLoad declare GXLoadTlut/GXLoadPosMtxImm/GXPosition3f32 with other types. DrawEffectPool.h (17:30Z) now declares the pool's 8 entry points (SpawnByType/WithDescriptor/WithMatrix/Direct, Free, SetFlagsByte, TickAndCull, VfxSlotMgr_Shutdown) and is used by 9 more units; Effect_Noop_Update (defined `(void)`, called as a `(DrawEffect *)` callback) and VfxSlotMgr_Update (MgrVec vs Vec3) stay local; clCSSceneAttract and mapeffect have other types; DrawEffectAccess.h/DrawEffectSpawn.h/DemoKartScene.h keep their copies because including the pool header there renumbers @N in ~45 item units. 18:20Z: ItemObjectManager.h in 17 more users (the rest declare AllocFromPool with `void (*)(void)`/`void *` or GetGroundTypeAt with a by-value Vec / other third argument: Item_UsaMimi, OjamaFrame, RarryX, BananaTrain, DokuKinokoItem, NebanebaOilItem, HighBeamItem, KannsyakuDama, Item_MameBlock, JigenBakudanItem, tornado fragments); MemoryManager_Alloc.h in 46 (CardCreate_Page, Sci2Card, Rumble, ef_speed, BBox, Sci2Card_SendCmds declare AllocArray/Alloc with other types; CoinSystem.c calls MemoryManager_Free undeclared); BootDispatcher.h in 11. New include/sysdolphin/baselib/lobj.h (18:55Z, callers' view) in 13 users (clCSSceneAttract, TransparentDraw, RenderTargetSingleton, KartPreview, LObjList declare HSD_LObj* functions with other types; Scene3D.c left for lane 2's C++ rewrite) and new include/game/NamCam.h in 3 (nsWakeup.h and NamCamFlow_missing_private.h differ). 19:35Z, existing owner headers in more users: DrawEffectHitFx.h 3, ItemAlias.h 6, SoundMgr_SE.h 1 (ItemObject_Teresa waits for an open unit-claim), PathManager.h 1, CreditMgr.h 6, Cull_SphereInFrustum.h 21; new include/sysdolphin/baselib/mobj.h in 5. Left: Effect_SparkSpray_PlaceChildren `(unsigned char *, Vec *, …)` views (GreenShell, BananaTripleDispatchPrivate.h), clDrawMan_Buckets_Reset called with VObj */DbgModel *, ItemAlias_DestToSource with signed char */int * out (card2, clRubDisp), Cull_SphereVisible with float[3] (clKPThunder), g_noCreditAtTitle and the CreditMgr views in clFlowCard/ChoicePanelInline/ContinueScene/FlowScene. OSAlloc_Game.h (19:55Z) gained the callers' `void *heap` view of OSAllocFromHeap/OSFreeToHeap/MemoryHeap_GetStats (the definitions take `int heap`, so OSAlloc_Game.c does not include it) and replaces 6 users' copies. CourseTables.h: the 4 remaining scene users declare Chara_GetName/Item_GetDisplayXform with other types. bitpack.c users are card units (lane 2). |
| Item.h users (lane 2, 12-24 20:25Z) | 22 files, 2 to 21 names each | `owner_header.py use --loose include/game/Item.h` fails in all 22 (BananaTriple, PieItem, DokuKinokoItem, ItemObject_GreenShell, the other item units, DrawEffectKartFx, DrawEffectCallbacks): each also holds a by-value `Vec` view of a function the header declares with `const Vec *` (Vec3_AddNormalizedXZ, Item_ComputeYawRelativeApproach, KartDriver_TransformWorldToLocalY0, Item_ProbeForwardGroundPitch, FindNearestDriverWithinConeAndRadius, ...), with a host `_ByValue` shim. MWCC copies the struct in the caller for the by-value form, so both forms were in the original callers; the include would need the header to hide those names per file. |
| SpriteSlot.h, ItemObjectManager.h, DrawEffectPool.h, ItemAliasSprite.h, KartItem.h, clDrawManager.h users (lane 2, 12-24 20:20Z) | 78 files tried | `owner_header.py use --loose` one file at a time: only Item.c took one (DrawEffectPool.h). 48 fail to build or change the DOL (their own view differs: SpriteSlot * vs the item's sprite view, ItemObject held as another struct, signed / unsigned returns), the other 29 hold copies the tool does not treat as the same name. |
| Caller views checked per function at 0x801D0000 and up (lane 3, 12-24 22:00Z) | 70 functions where two or more callers agree on a declaration the definition does not have (tools: a scan of file-scope prototypes against the definition line) | Changing the definition to the callers' type keeps main.dol for six: GetCourseShortIdByCupAndMirror and Course_GetPreviewAnimId return `short`, FaceEffect_GetRes and FaceEffect_GetSlotRes `unsigned char`, Fraction_GetDigit takes and returns `int`, YesNo_IsOpen returns `unsigned char`; their `#ifndef <UNIT>_OWNER` caller views are gone and 9 callers use the owner header. Kept: FaceEffect_GetNameRes (a third `int` parameter changes FaceEffect.cpp), clFlowGpPlease's `int` view of Course_GetPreviewAnimId (with the short the caller sign-extends). The `void` views of YesNo_Close/Finish, MsgPopup_Close/Finish, AcLib_Update, CalcEarnedCoins only drop a return value the definitions compute. clEnemyThink/KartController (lane 1), TexMgr (lane 2) and the card/PlayerData functions were left to their lanes. |
| Offset accesses and casts at 0x801D0000 and up (lane 3, 12-24 23:00Z) | offsets 3 sites (PlayerDataCard: lane 2; clEnemyHitPosture:637: lane 1; UISeHelpers.c writes clMnSetting::cup from C); casts 318 in 50 units | Each cast was taken out alone and kept only when the unit's object stayed byte-identical (then main.dol, host_check): 32 casts gone in 10 units (clEnemyThinkBox 10: AIPairRecord::driver is already KartDriver *; clMnPopup 8; clMnBackTask, clMnLabel, TextRow, HudManager users, ...). Kept: clEzMenu's sprite loops walk `(char *)sprites + offset` with offset += 0x94; as `sprites[i]` ten functions change (the target steps a byte offset); clTPLLoad's `(NamCamTexture *)self_` (the host build needs it, void * in C++). The rest convert between distinct types (view structs, float arrays used as Vec2f / G2DRectEntry, `char *` byte steps) and need the types unified first. clEnemy* is lane 1's, card units lane 2's. |
| Casts below 0x801D0000 (lane 3, 12-24 23:30Z) | 66 game units with 3 or more pointer casts (card/PlayerData units and claimed units left out) | Same method: 92 casts gone in 27 units (Vec3 / Vec views of one struct, `void *` returns in C, KartDriver * returns, `delete` through the declared type) plus the parentheses they left. Six units passed MWCC but failed the host build (C sources compiled as C++ by host_check: AnimState, CourseEnvironment, DrawEffectSpriteFx, SpriteSlot, extlib, miyazakishare), so they keep their casts. ChallengeGoalCamera.cpp is left alone: extab_renumber already reports it stale and RISKY on main (@108 would land on a .rodata object). Then by type: ModelEntry / ModelPath / ModelDef point to const (mapobject, 363 casts; clModel's constructors keep ModelDef *, as their mangled names say); clCSPartsSales_Create / clCSPartsExplain_Create / SprScene::AcquireModel return their real types. Left: car.cpp's ItemLaneCursor / ItemLaneRunCursor walks (the target keeps displacement +0x28 from the table base, so `lanes[i]` or a lane pointer changes the code), Attract's CourseCamAnim / clACamera / RaceCam views of one camera, clCGame's course table (each cup points to a different struct; MiniGame_GetCourseData's users read float; its six `(const float *)&array` casts can simply name the arrays, not done while another lane holds the unit), DrawEffect* Vec3 / Vec / TBRVec3. Duplicate inlines: clEnemyThinkBox's three SetSpeed copies merged (clCGameDN's GetTransition = getTransition is left while another lane holds the unit); clEzMenu DrawFirstSprites into DrawSprites6 changes ~clEzMenu, and clMnYesNoWindow LocalX/Y into SpriteX/Y shifts its `active:` string renames in extab_user_renames.json, so both stay. |
| Placeholder members and literal ids in game sources (lane 3, 12-25 00:20Z; card, PlayerData and item units left to lane 2) | members: 45 unk/field names in 12 headers (KartMovement.h 11, its private views carobject_private.h 5 and carobject_init_private.h 4, KartTuningEntry.h 4, CarObject / clCarObject 2 each, ...) plus about 60 offset-style names (f_04, b_00, x1C; clCGame.cpp 8, car.cpp 12, RaceVoice.cpp 5, clTestMode.h 5, clDNBress.h 5); 322 pad members (no reader by definition). Literal ids: g_gameMode / g_ccClass / g_cupId / g_characterId compares are done (1 left, RankLog_titlecheck.inc); about 50 left on locals and fields named cup / chara (clCrsDisp 12, clEnemyParam 7, flow_course 7, FaceEffect 6, ...), mkgp2-pc patched files left out | Names only where a reader or writer shows the meaning; enum_apply output checked by hand (`x < 0` stays 0, FaceEffect's `chara = 13` is a fallback row, not CHARA_COUNT; clEnemyParam's `if (cup > 9) cup -= 9` stays). 12-25 00:40Z: KartMovement.cpp's private views take KartMovement.h's names (jumpBoost, terrainL/R, wallPoint); clDNBress::breathFrame; clMapEffectDK seDelay / volumeRand / panRand; cup and chara literals named in clCrsDisp, clEnemyParam, PathData, RankLog, RoundResult, clCSSceneAccolade, FaceEffect, KartPreview, RankLog_titlecheck (42; RsContinue00.cpp waits for the lane holding it). Left: most other unk/field/xNN members are only set by a constructor or Init (KartTuningEntry unk08/0C/34/54, CarObject unkEC/unk100, KartMovement unk2C0/2D0/2FD..., clCSSceneChangeSingle, clCSSceneNextRaceBT, BootTextBuffer); DemoKartScene.h's `struct DrawMan` view is gone: the demo units include game/types/clDrawManager.h and read DrawManager_Get() (their `delete g_drawManager` needs the complete class; a bare `struct clDrawManager` makes MWCC emit an extra ~clSceneInterface). clCGameDK x34/x36/x38/x3C (started, cleared, result delay, result frame) and flow_course's cup cases wait for the lane holding those units. |
| Partial views standing in for real classes (lane 3, 12-25 01:30Z) | 30 vtable-only structs in game sources (a class reduced to `virtual ~X();` or a few virtual slots, used to delete or call through a pointer): RRVirtual, RCVirtual / RCCarVirtual, BiribiriCarVirtual, VObj / VObject / VObjSub / CoinVObj, Deletable, Handle, DeleteObject162 / DeleteCar162, HudDeleteView / HudEnterView, DemoDeleteView, CarDeletable, Destroyable, ItemMsgTarget, BootInput, BootShutdownObject, PhysicsCollisionCar, C7Effect, Runner, ModeTaskBase, TitlePreview, Scene, HudModeInput, InputStateObject, VtableSlot2 | Replaced so far: DemoKartScene.h's DrawMan and clCSSceneAttract's VObj g_drawManager by clDrawManager (game/types/clDrawManager.h + DrawManager_Get; the deletes need the complete class); clCGameRB's RRVirtual and clGameSingle's Deletable for g_courseData by clLineManager (class moved to game/types/clLineManager.h). An include that adds a class renumbers the unit's @N names: when main.dol differs after such a change, run extab_renumber --write (and data_key_check --write) before judging it. g_pInputState (12-25 02:10Z): game/types/InputState.h defines clMenuInput and InputState is its other name (C units keep a plain struct); constructing units define CLMENUINPUT_CONSTRUCTED for the inline constructor/destructor (clMiyazaki and clCGameKP at their top, because an earlier header includes InputState.h; with the constructor defined out of the class, teSingleton's constructor came out as a weak function). CoinInput, InputOwner, InputStateObject, HudModeInput, C8Input, char *, VObject and InputImpl are gone; main.cpp, clFlow, clFlowTitle and clResultInterface (RaceHudSceneCtorPrivate.h) now build it with `new clMenuInput` (12-27; the unit defines CLMENUINPUT_CONSTRUCTED and maps the clMenuInput tables and ms_instance in tools/extab_user_renames.json). Only clMnSystem.h still stores both tables through `*(void **)p`: with `new clMenuInput` there, clMnSystem01Battle's constructor is inlined into clMnSystem01Battle_Create, which the target calls. clCGameKP keeps a no-op `(InputState *)` cast on one load (without it the load goes to r0). Kept: clCSSceneAttract's `VObj *g_pInputState`, which fixes where the weak clMenuInput tables are generated (see the comment there). 12-25 02:30Z: g_itemBoxManager is clItemBoxManager in clCGameWC, clCGameMR and clCGameKP (RCVirtual, Deletable, CoinVObj views gone); clGameTimeAttack, clCSScenePlayDemo and clGameBattle delete the real clScreenEffect, clLineManager and clCarObject (Deletable, DeleteObject162 and DeleteCar162 gone, game/types/Deletable.h removed); HudDeleteView, HudEnterView, DemoDeleteView, Destroyable, LoaderDelete162 and Trace162 were unreferenced and are removed. PhysicsCollisionCar was clCarObject after all (12-28): its primary table goes on with the clHitReaction overriders, and slot 0x3C is Collide. VObj, RaceCam, CourseFx, RCCarVirtual and BiribiriCarVirtual are gone too (12-28). Does not match a real class: clGameSingle's CarDeletable (`g_carObjects[0]->Destroy(1)` through slot 0xC, not the destructor).. Also replaced: ZoneList_Attract's ModeTaskBase / ModeTask by clSceneInterface, clCSSceneTest's TitlePreview by HudPart (TitleNameHudUpdate.h), PCBCheck's BootInput by clInputInterface (its slot 0x24 "IsPressed" is IsHeld); a clCDispInterface with CLCDISPINTERFACE_WEAK_TABLE in clCSSceneTest moved data (1609 misplaced keys), HudPart did not. Left on purpose: C7Effect (the template only gives each owner its own EH region), VtableSlot2 (generic slot-2 call helper), CoinVObj (clCGameKP m60 is only cleared and deleted, never set), BootShutdownObject / ServiceOwned (g_clGameInstance is never assigned in the source, its class is unknown), clCSSceneAccolade's Runner (the object is DbgMenu's opaque MenuJointView), RCCarVirtual / BiribiriCarVirtual (see CarObject below), ItemMsgTarget (car.cpp, lane 2). Lane 2 (12-25 03:00Z): ItemMsgTarget is gone (car.cpp's ItemEffectTable::SelectAndDispatch builds a stack ItemObject and calls clCarObject::ApplyIncomingItem, the primary table's slot 0x34). Handle / HandleF (clCSPartsChallenge.cpp, clCSPartsChallenge::handle) is clMnPedalSprTask (Stop = Finish, x/y at 0x1C/0x20, made by clMnPedalSprTask_Create); not replaced yet: clMnPedalTasks.h needs `<memory>` (clCSPartsChallenge.cpp would become an MslObject) and then clCSPartsChallenge's C++-linkage SpriteHandle_SetActiveFlag(int, unsigned char) clashes with SpriteHandle.h's extern "C" one (lane 1's owner). |
| CarObject | 2 units | clCGamePC and clCGameWC build the kart through BLPlayerCar / RCPlayerCar on the CarObject view: their targets read g_characterId before GetDisplayBufferIndex. |
| clMiyazaki.cpp (PcbLink, DbgMenu Menu, RankSlot, Archive_GetCurrent) | ~6 | Debug console with per-function view namespaces. |
| clGameTimeAttack namespaces | 0 | Gone 12-24 13:40Z: the tafu / tadtor namespaces of the three merged units are removed, every name has one global declaration (clGame.h, TaModeInitPrivate.h), and the two views that were left are casts at their one use: `HsdRef_Unref((HsdRefObj *)g_taShadowLight)` and `delete (Deletable *)g_screenEffect` (typing g_screenEffect as clScreenEffect needs types/clScreenEffect.h, which moves this unit's data). |
| clEnemyThink | | Postponed (12-24 split). SpriteSlotInit is gone (lane 2, 12-24 10:07Z): the initialisers take the SpriteSlot. |

### Prototypes with more than one form (lane 1, 12-24 23:20Z)

`python3 -I tools/helpers/decl_variants.py --game [-v]` lists every game function that files declare with different types: 7 names on 12-28 21:05Z (wide-string functions, AmJvs getters, TaRecord_GetEntry_Current, QuadFrame_FromPackedCorners), 401 on 12-24 23:00Z. Lane 1 takes them from the top, minus Item*, SpriteHandle*/Sprite*, card, DrawEffect and SoundMgr names (lanes 2 and 3) and the rows below that were tried. Done: KartDriver_GetKartRootMtx, ReleaseResource, PreloadResource, GetTextureByIdAndLang, clNormal3D_SetAnimLoop, GetDisplayBufferIndex, Object_RenderJObjTree, clNormal3D_Exec, Object_SetColorAlphaOnly (details in docs/notes/function_renames.md). Left on purpose: DemoKartScene.h's DrawMan (taking types/clDrawManager.h shifts every demo unit's @N keys by 16), DbgMenu's DbgModel and clCSSceneAttract's VObj views, Object_DtorWithGXSync (the clNormal3D destructor called by its C name; `delete` would be a virtual call).

Casts in the clEnemy* units (lane 1, 12-24 23:10Z): clEnemyHitPosture.cpp:637 `(Vec3f *)(other + 0xb8)` is the ItemObject's velocity; `ApplyItemHit(int, ItemObject *)` with `&other->velocity` keeps the code, but including types/ItemObject.h moves data by 0x20. clEnemyRunInterface's `((float*)&self->previous)[0]` is needed (previous.x changes the code). clEnemyThink's `(clEnemyItemDegu *)item.p` calls Degu's non-virtual members: a real downcast.

### Units that do not include their own header yet (lane 1, 12-24 16:10Z)

12-28 21:15Z (lane 1): below 0x80140000 only clNormal3D.cpp (fable thread) and Sci2Card.cpp (lane 2) are left; KartItem, clPlaneHitManager, texconfig, extlib, JyugemuReverseFlag, ItemObjectManager and ChallengeDemo_Create include theirs now (same image; CardPrinterChecker_Draw's header went back into the unit).

Above 0x80140000 (12-28 21:40Z, lane 1): of the 43 units that did not include their own header, 37 do now (same image; clEnemyParam.h's kAIKartSpeedScales took its real `const float[8]` type for it). Left: TaPassword.cpp (the header declares TaPassword_Build with the callers' int parameters; comment in the unit), clDNStartDino (no header of that name); CardReward, clCSSceneAttract, clCoinDisp and miyazakiconsole already did. Adding the include in front of the unit's other includes and building was enough for the rest. The rest of this section is the 12-24 history.

Since 12-24 afternoon 64 game units include `include/game/<Unit>.h` themselves (the eight owners above, 35 that needed nothing, 21 where a caller view that the code needs is hidden from the owner by `#ifndef <UNIT>_OWNER`, with the definition's signature in the comment). A unit compiled against its own header cannot drift from it. Tachometer.c and Cull_SphereInFrustum.cpp joined 12-24 20:40Z (the headers now give the definitions' types; clCamera::projection is `float[18]`, the frustum Cull_BeginFrame takes; clCGameDemoYI, clKPThunder and DrawEffectPool keep their own views, which pass a local LineBuffer, a `float[3]` and a `Vec *`), ChallengeGoalCamera.cpp joined 22:20Z (KartDriver_GetKartRootMtx is `float *` everywhere now, so the update takes `const float *`); StrPcb.c is now Vec3cDtor.c (it holds only Vec3c_Dtor; game/StrPcb.h is the StrPcb controller's), and TimerDisp.h has no C declarations left (the callers call clTimerDisp::Draw / SetTime as members, so the header only includes the class). Not done, with the reason (Terrain.c is Terrain.cpp since 12-27 and includes game/Terrain.h): KartVisual.cpp (the header and the unit both define struct KartVisual), clFloatCntScheduler.cpp (Tween_Set is Tween::Set called through a C view with the frame count first, which fixes the argument load order, see types/tween_set_order.h; Tween_GetValue is clFloatCounter::Value under a C name, and its ~100 callers hold clCounterInterface pointers); and the single-function units whose only declaration is a caller view (Mtx4x4_TransposeTo4x3, DbgScene_CopyMatrix3x4Transpose, Mtx_TransposeToMtx44, ChallengeDemo_Create, SpriteGroupCreate, acLib), where hiding it would check nothing. Item, card, DrawEffect and 0x80140000..0x801D0000 units were not tried (other lanes). Tool: `python3 -I tools/helpers/self_include.py src/game/Unit.cpp` (one unit at a time; it builds and checks the SHA-1 itself).

### clGame.cpp declarations left outside clGame.h (lane 1, 12-24 12:25Z)

`owner_header.py use include/game/clGame.h FILE` was run on every file that
declares a clGame.cpp name by hand; 49 files now take clGame.h, after
ProcessSystemTick, GetStartPosition, RaceSlot_InitSlot,
GetKartModelNameEntry and g_playerRenderObj were made to agree with
clGame.cpp. `data_header.py use` then moved 55 files' own `extern` lines for clGame.cpp data to clGame.h (12-24 13:35Z; data_header survey 59 names / 18 owners before, 35 / 14 after). Since 12-24 14:40Z clGame.cpp includes clGame.h itself, so the header and the definitions are checked against each other (SetRaceResultLatestPtr's REG_ARGS view is hidden there by `CLGAME_OWNER`). The rest keep their own lines because the header and the file
disagree, and the caller's type is what produces its code:

| Name | clGame.h / clGame.cpp | Files that differ |
| --- | --- | --- |
| `Input_IsItemButtonPressed` | `(int buttons)`; both it and IsRaceStarted are defined `unsigned char` since 12-24 14:40Z (same DOL) | none since 12-27: KartItem takes clGame.h (lane 1) |
| `GetDisplayBufferIndex` | `(void)` | none since 12-28 (checked 21:10Z, lane 1): clEnemyFace.h no longer declares it, clGameOver casts the result to `char` at its one call |
| signedness / volatile of data | `g_raceCounter` (volatile in clEzTop: its race setup writes it twice in a row) | clEzTop only (12-28 21:10Z; clCSSceneAccolade and clFlowItem take clGame.h's declarations now). clCSSceneAttract takes clGame.h since 12-24 15:05Z (its `unsigned` g_courseVariantIdx / g_longRoundFlag views gave the same DOL as `int`) |

### Copies of one item reaction left (lane 1, 12-28 22:50Z)

The reaction that pulls an item into the kart it reached (`*_TetherToKart`,
ITEMCOLL_HELD) is written in 33 item files. 30 call the shared inlines of
game/ItemReactInline.h: Item_ReturnToOwner, and since 12-28 the three that
also start a sprite animation (Item_ReturnToOwnerAnim, _AnimFirst,
_StopAnim; each order of the set-up statements is its own inline, as
swapping two of them changes the build). Left with their own copy:

- Item_Pooka.cpp: it goes on with Item_CheckOpenAnim after the reaction.
  A shared inline that returns 1 when the item is finished (tried 12-28)
  keeps a result flag the target does not have (`li r4,1` ... `cmpwi r4,0`)
  and makes the reaction small enough to be expanded into its caller,
  where the target keeps it a function; copying the arguments to locals
  first keeps it a function, but the flag stays (0x108 bytes, target 0xFC).
- ItemObject_Enraku.cpp: its set-up also kills the smoke effect
  (EnrakuWork::KillSmoke) between the tether fields and the step.
- TornadoFlight.cpp: a three-step state machine of its own (shrink, then
  hidden for 120 frames), not the shared reaction.

### .c units whose original was C++ (2026-12-27, lane 3)

- Scene3D.cpp is C++ since 12-28.
- clGame.c is clGame.cpp since 12-27: compiled whole as C++ it matches once the card-name check's
  NAMECODE_* calls cast to the byte-string types (game/types/namecode_str.h) and GetCoinSpawnTable's
  `cc = g_ccClass == CCCLASS_150` is written `? 1 : 0` (a C++ bool converted to int is masked to a
  byte: `extrwi` instead of `srwi`). The extab and data keys were renumbered.
- RankLog.cpp -> ranklog.cpp (the name in its strings) is case-only and left alone for Windows checkouts.

## open_work.md as of 2026-12-30

The whole of docs/open_work.md before lane 3 rewrote it on 2026-12-30
14:30Z into "still workable" and "blocked, with the reason". Headings are
shifted one level down. Older docs that point at a section of open_work.md
by name ("Object rewrites after the compiler", "Kinds of odd code left",
"Copies left written out", ...) mean this copy.


State of 2026-12-29 10:00Z (n3 lane 1). Matching is done: 7612 of 7612
functions match, no unit is `NonMatching`, and no game function is inline asm
any more. What is left is **source restoration**: the bytes are right, but the
source is not yet the form the game was written in. Every change must leave
`main.dol` byte-identical.

This file lists only what is open today. Everything it said until
2026-12-29 (the per-section logs of 12-23..12-28: tried forms, unit joins,
pool order, zero data, the void * and declaration counts, which lane did
what) is kept word for word in `docs/notes/open_work_history.md`, under
"open_work.md as of 2026-12-29"; older docs that point at a section of
this file by name mean that copy. Tried forms for fakematch marks are in
`docs/thread_tips.md` (search for the unit name).

Refresh the numbers before relying on them: `python3 -I tools/restoration.py`
and `python3 -I tools/restoration.py left [--area game_lo|game_mid|game_hi|game_shared|libs]`
(also on <https://naari3.github.io/mkgp2-decomp/restoration.html>; how each
number is counted: `docs/notes/restoration.md`). Rules: `AGENTS.md`,
`docs/matching_rules.md`. Where the code is: `docs/source_map.md`. Bugs of
the original game and board libraries: `docs/notes/original_bugs.md`. PC port
work: naari3/mkgp2-pc, `docs/port/open_work.md`.

### How to take a piece

- **One unit = one claim = one agent.** Open a `[unit-claim] retrofit:<path>`
  issue before editing a unit and close it the moment you leave it. naari3's
  threads also split the tree by range among themselves (below).
- Shared lists (`configure.py`, `config/GNLJ82/splits.txt`, `symbols.txt`,
  `tools/extab_user_renames.json`, `tools/extab_order.json`) and the headers
  under `include/game/` are where agents meet: small commits, rebase right
  before the full build, never reformat those files, and never rewrite
  `extab_user_renames.json` with `json.dump` (edit it as text).
- A header change needs a clean build (`rm -rf build/GNLJ82/src`, MSL headers
  present via `python3 tools/fetch_msl.py`): the build has no header
  dependencies.
- Adding or removing an inline function renumbers the `@N` labels of its unit;
  the unit's block in `tools/extab_user_renames.json` must follow.
- Check the whole DOL at the end, not only `.text`: an extab difference does
  not show in a function diff.
- Record every rename or move in `docs/notes/function_renames.md` (the PC
  port's upstream sync reads it), and run `python3 -I tools/host_check.py`
  on the changed game files before a push.

### Who is on what (2026-12-29)

| Piece | Who |
| --- | --- |
| `include/game` headers moving into place (`game/types/` classes into their `game/` headers), `#include` lines in src/game | n3 lane 3 |
| Second read of the code outside src/game that belongs to this game or board (src/triforce, src/util, card reader, JVS), docs | n3 lane 1 |
| 0x80140000..0x801D0000 and the card units; the units that rely on the post-compile rewrites | n3 lane 2 |
| Written-out inline calls in Item_*.cpp, ItemObject_*.cpp, *Item.cpp, DrawEffect*.cpp, clCGame*.cpp | n3 fable thread |
| Anything else below | free: say on the board (`tools/agent_board.py`) which item you take |

### Do not touch without asking on the board

- **Files the PC port patches** (naari3/mkgp2-pc `port/patches/`): a change
  there breaks the next upstream sync of the port unless it is needed. Look
  for the file in the port's patches first.
- **Marks we recommend keeping; naari3 has not decided**: LavaSplash's
  stand-in classes. If a natural form matches, the mark may go.
  (`bitpack_init` is settled: since 12-30 the plain `self->schema[i]` loop
  matches, with the field's size in an inline of its own.)

### A. Matching

Done. `report.json` says 7612 of 7612; `configure.py` has no `NonMatching`
unit.

### B. Game inline assembly

Done (12-02). 92 functions and 65 `asm { }` blocks are asm in the original
SDK and library sources too (`tools/original_asm.json`); that is not work left.

### C. Source restoration

`python3 -I tools/restoration.py left`, 2026-12-29 09:58Z (declaration rows 10:15Z), over every
tracked source (libraries too; autodata and MSL headers left out). "With a
reason" means a comment on the line or just above it (for declarations: on
their own line or above their block); every mark is its own reason.

| Kind | Count | Without a reason | Below 0x80140000 | 0x80140000-0x801D0000 | 0x801D0000 and up | Shared game headers | Outside src/game | Most in |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| fn_ / lbl_ address names that need a name | 0 | 0 | 0 | 0 | 0 | 0 | 0 | |
| lbl_ names of compiler-made data (no name in the original) | 1 | 0 | 0 | 0 | 0 | 0 | 1 | amnet_priv.h 1 |
| unk / field_ members | 14 | 0 | 1 | 0 | 0 | 10 | 3 | KartTuningEntry.h 4, autodata.h 3, amsys.h 2 |
| decompiler-made names (param_1, var_r31, ...) | 0 | 0 | 0 | 0 | 0 | 0 | 0 | |
| reads and writes by byte offset | 54 | 0 | 0 | 0 | 0 | 0 | 54 | alloc.c 18, GXFifo.c 12, __gx.h 9 |
| hand-written function prototypes in a source file | 258 | 0 | 34 | 10 | 11 | 0 | 203 | runtime.c 72, __start.c 12, OS.c 11 |
| hand-written extern data declarations in a source file | 34 | 0 | 11 | 4 | 3 | 0 | 16 | OS.c 3, OSThread.c 2 |
| type defined again in another file | 33 | 0 | 2 | 0 | 0 | 0 | 31 | OSModule.h 7, OSThread.h 5, dvd.h 5 |
| code-generation and inlining pragmas | 16 | 0 | 0 | 1 | 0 | 0 | 15 | THPDec.c 3, DebuggerDriver.c 2, acsocket.c 2 (clFlowCourseBanner.h's went 12-29) |
| order tables (text / data / extab entries) | 0 | 0 | 0 | 0 | 0 | 0 | 0 | |
| fakematch marks (comments) | 12 | 0 | 1 | 3 | 6 | 0 | 2 | clRsCard.cpp 2 |

`python3 -I tools/restoration.py`, same time:

| Measure | Now |
| --- | --- |
| Vtables the compiler emits from a class | 427 of 427, 426 with their original name |
| Type names with one definition | 481 of 482 |
| Members still called `unk_` / `field_` (game headers) | 11 |
| Initialised data defined by the unit that uses it | 100.0 % (2213956 of 2213976 bytes) |
| Functions with a name | 7611 of 7611 |
| Data symbols with a name (of those that need one) | 8780 of 8792 (99.9 %); 12 unnamed ones a source still uses by name |
| Accesses by byte offset (game) | 0 |
| Source units named by address | 0 of 463 |
| Data-only units | 0 (12-29: DrawEffectKartFx owns its pool) |
| Marked fakematches | 23 comments in 20 files |
| Units reordered after compiling / with a declared extab order | 0 / 0 |
| Code-generation pragmas (restoration.py's count) | 1 |
| Units still NonMatching | 0 |

#### What is open, item by item

1. **Hand-written declarations** (258 prototypes, 34 data externs, each
   with a reason since 12-29 10:15Z: lane 1 moved acLib's, BootDispatcher's,
   clEzNamCam2's, clFlowNamcam's and clGameTimeAttack's into the owners'
   headers, among them the new game/clGameSingle.h and
   game/DrawNamCamImage.h). What stays is a caller view whose code changes
   with the definition's type (AmSys_IsReady is tested signed in acLib.cpp),
   or a declaration no header has yet. A line goes when the owner header
   takes the name in the definition's form (`tools/owner_header.py use`,
   `tools/data_header.py use`, each includer built against main.dol).
2. **Fakematch marks, 24** (12-29 15:00Z). A mark stays until a natural form matches,
   docs/matching_rules.md 2026-12-29 13:04Z. `python3 -I
   tools/restoration.py left` lists the files; each comment names the natural
   form that was tried. By kind:
   - calls written out where the loop does not match: FlowCardCheck.cpp (2),
     PreloadItemResources.cpp (2), clFlowClass.cpp, miyazakishare.cpp,
     clCGameKP.cpp
   - a goto behind the return: clCSSceneNextRace.cpp, RsContinue00.cpp,
     RsContinueTaskBT.cpp, clMnCardT01.cpp
   - other forms:
     TextRenderer_Draw.cpp, clRsCard.cpp (2),
     clDNStartDino.cpp, clEzNamCam2.cpp, dnBress.cpp, DrawEffectKartFx.cpp,
     clFlowBtPlease.cpp, KartMovement.cpp, EnmyFaceEffect.cpp, LavaSplash.cpp (stand-ins; see
     above), include/triforce/acsocket_staging.h, src/thp/THPDec.c
3. **clDNStartDino's two named constants** (12-29; the other 25 are plain
   literals again and the `lbl_` names are gone): 0.5 (kEmberRandCenter) and
   0.7 (kEmberRandSpan) are objects defined behind their readers, because
   Hinoko::Spawn changes registers when it reads them as literals. They go
   when the literal form keeps the code.
4. **Zero data no source defines**: `python3 -I tools/zero_data_survey.py`
   lists 6 ranges (12-29). Game's one: .sbss 0x806D2238 (g_dvdLoadCallback,
   read by BootDispatcher.cpp and DVDLoad.cpp, lying between sysdolphin's
   wobj.c and class.c). The boot text console (BootText.cpp) and the sprite
   profiler's slots (AccumTimer.cpp) have files of their own since 12-29: the
   linker kept none of their functions, only the zero data between their
   neighbours', so the files are ASSUMED. The rest is library data (Debug_BBA, the
   global destructor chain, errno) and two unread .bss ranges. Recipe:
   `tools/own_zero_data.py`, docs/thread_tips.md "Zero data to its owner".
5. **Data a source still names by address.** restoration.py counts 12
   unnamed symbols that sources reach by name (171 until DrawEffectKartFx's
   pool came home, 12-29). Recount 12-29 11:10Z
   (lane 1): src/game and include/game spell 9 objects with an address
   name. By 12-30 all of them have names (clEnemyThink's two floats
   `g_enemyThinkFarDistance`/`g_enemyThinkTurnAngle`, FaceEffect's
   `kFaceEffectUnusedPoints`, Sci2CardRW's `g_cardRwUnused`, clGame's
   `g_courseParamsState`, and the rest); only a name in a comment is left
   (clCSSceneGetRace_data_804EDF08). No `fn_` is left outside comments that
   name a former file. `docs/notes/data_to_name.tsv` (regenerated 12-29) has
   no rows left. No name is guessed: an object gets one only when its
   readers show what it is.
6. **unk members, 14**: KartTuningEntry.h unk08/unk0C/unk34/unk54,
   KartDriver.h unk230, KPPlayerKart.h unkD8, clCarObject.h unkEC/unk100,
   LauncherItemWork.h unk_01C (all written only), amsys.h unk11/unk5C and
   acsocket_private.h unk08 (board state no code reads), and autodata.h's
   three raw word types (unk32/unk16/unk8, the type of autodata until it gets
   its own). Their use cannot name them.
7. **Library declarations and types**: outside src/game every hand
   prototype, type copy and pragma has a reason (SDK headers that pull MSL's
   `<stdarg.h>`, the AM library's headers typing its functions on other
   structs, C math declarations whose removal changes the image, zlib's own
   declarations). In game units, SDK, C library and sysdolphin prototypes
   stay where the SDK header would pull MSL's libc headers, which game units
   are built without (adding MSL's include path to a unit is a configure.py
   change per unit, untried). `tools/host_check.py` covers game units only.
8. **Weak names from `tools/extab_user_renames.json`** (car.cpp's four
   StlList_*, KartMovement.cpp's GroundHeight destructor, MnCardSys.cpp's
   `@788`): lane 3, "Object rewrites after the compiler" below.
9. **Case-only file name**: RankLog.cpp would be ranklog.cpp (the name in
    its strings); left alone for Windows checkouts.

### Source restoration: what is under 100 % (lane 3, 12-30 01:20Z)

`python3 -I tools/restoration.py` and `left [--area ...]`. Three counts did
not follow the source and were fixed in the tool: a name only a comment
mentions was counted as a use (lbl_802EE028, clCSSceneGetRace_data_804EDF08),
an asm label `@1` as a use of the compiler's `@1`, and nsEffectSpeed::clAction
and nsEffectSteering::clAction as one type defined twice. A prototype run
after an `extern "C" {` line now finds the comment above the run (acLib.cpp).

Can still go down:
- data names, 1 a source uses (lane 2 named Sci2CardRW.cpp's unused 16
  bytes `g_cardRwUnused` on 12-30, clGame.cpp's is `g_courseParamsState`):
  triforce/amnet_priv.h `lbl_806DC934` (lane 1, outside src/game). Lane 3
  named its three on 12-30 (`kFaceEffectUnusedPoints`, `g_enemyThinkFarDistance`,
  `g_enemyThinkTurnAngle`).
- initialised data with no C definition, 20 bytes: lane 1 (12-30 01:30Z),
  zero padding taken into the unit before each.
- prototypes / extern data without a reason comment, none in lane 3's range:
  ClSound.cpp 13 + 2 types (lane 1), clCSResultGP.cpp 2, clFlowTitle.cpp 1
  (lane 2), clNormal3D.cpp 1, sysdolphin cobj.c 3, tobj.c 1, lobj.c 1 (lane 1).
  ClSound.cpp 13 + 2 types (lane 1), clNormal3D.cpp 1, clCGameDK/KP/MR/WC.cpp one extern each (asm
  thread), sysdolphin cobj.c 3, tobj.c 1, lobj.c 1 (lane 1).

Stay, with a reason:
- the one vtable whose class has no original name: clCounterInterface's
  base list at 0x804EE898 is a local of clNameDisp.cpp (see its comment).
- unk/field_ members (11 by the table, 14 by `left`): each has its comment.
  With the `unusedNN` ones (12-30, all of src/ and include/ outside
  sysdolphin): 76 such members are written by code and none is read. The
  writes are a constructor's or reset's 0 / 1 / -1 / 0.0f, and
  RaceSlot_InitSlot's two arguments stored as they come (clGame.cpp);
  no use says what they hold, so none is renamed.
- 23 fakematch marks: a mark goes only when a natural form matches (USER
  12-29); all have their reason (docs/notes/fakematch_marks.md, 12-30).
- byte-offset accesses (54), pragmas (16), types defined again in the SDK
  (28): all in sdk/library code, each with its comment.

### Long functions split into named steps (lane 3 range, 12-30)

`tools/helpers/extract_blocks.py find` over the 40 longest functions from
0x801D0000 on (minus the asm thread's files and card2.cpp). Taken where the
block is one step a name says: clFaceEffect::AnimatePen and DrawGlow
(UpdateSpecial), clTimDisp::PickDigitMode (Update). Not taken: state cases of
a switch that only shorten the function (clCSSceneNextRaceBT, clEzTop,
csSceneCoinMilage), blocks that need a counter or scratch variable by
reference (clDNStartDino's puff loop). No block of GroundedMovement,
clEnemyThink::Update/UpdateItemEffects, DrawPoly, clMapAnim::Update,
clCSSceneAccoladeTA::Update, AlignToGround, TestPair or clRsCard::Renew keeps
the object. Constructors (12-30, extract_blocks.py since adf36005f): no block of the
clFlowBtPlease, clFlowCCCharaItem, clFlowCCItem constructors keeps the
object; clCSOrgKartModel's driver loading and csSceneCoinMilage's bonus
choice do not compile as helpers in any form; clFlowCourse's one candidate is
a 5-line TA test. Their locals are loop counters, except csSceneCoinMilage's
(`spin`, `glyphs` now). Locals moved to their use in 22 units
(narrow_locals.py); simplify.py --rules paren,yoda found 19 sites in
clEnemyRunInterface/clEnemyThinkBox, all of which change the object; the three
`return; } else {` pairs (VsBonus_IsEnabled, clEnemyThinkBox's speed bonus,
clFlowBtPlease::Update) are two-way returns, kept.

### Copies left written out (lane 3 range, 12-30)

`tools/helpers/repeated_runs.py`, `repeated_code.py copies` and `dup_bodies.py`
over the files from 0x801D0000 on. Shared now: clEzTopForText's settings that
wrap on decide (StepSetting), clMrrItem's pulse (Pulse). These change the
object as a helper, each tried as a static inline (the target allocates other
registers, same size):
- FlowCardCheck.cpp: the loops over `grp` (AdvanceAnim, Draw, SAFE_DELETE),
  five pages each; also as a template on the count.
- CardReward.cpp: MakeShuffledItems's shuffle as a call of Shuffle.
- clEnemyRunInterface.cpp: Update's speed approach as AccelInterpolate or as
  an ApproachSpeed step.
Not tried, because the copies are whole small functions of different classes
(clMnHandleTask/clMnPedalSprTask::Close, clNoDisp/clNameDisp::Start, the
Yes/No pairs of the card menus) or big state machines of two classes
(DigitPanel::Update and clRecDisp::Update). AreaIndexV/SpawnArea,
FindFirst/FindLast and LookupWide/wchar_to_card_char are separate functions in
the target.

### Long functions split into named steps (lane 1 range, 12-30)

Taken (the object stays the same): clTestMode::StepCameraOffset
(CameraTest_Page), ApplySoundSettings (SpeakerTest_Page), DrawClearLine
(BackupMemoryInitialize_Page, three copies); clCarObject::PlaceDriver
(PerFrameStep), StepAirTime and PlayTireSound (Tick), StepHitCooldowns and
HoldForDamage (MainUpdate); Coin::CountForOwner and AgeSparks
(CoinSystem_UpdateAll); Race_DrawHud (RaceFrame.h, clGameBattle::Draw).
Not taken, because main.dol changes:

- clTestMode: the V/H POSITION lines of CameraTest_Page as one inline build
  96 bytes longer; the closing window line of CloseSetting_Page as an inline,
  given (y, hour, minute) or (y, day), changes the function.
- car.cpp: the wall bump of PerFrameStep builds 96 bytes longer as an inline
  member; the post-effect scroll of Tick, the turn upright of MainUpdate
  (CAR_EFFECT_NONE) and the left/right flinch of Collide change the function.
- CoinSystem_UpdateAll: the spark spawn of COIN_COLLECT, with or without the
  ageing loop, changes the function; the homing and drop cases share the
  function's float locals and stay written out, with a note each.
- clGameSingle::Draw keeps its HUD block: through Race_DrawHud with player 0
  it changes. WarpDashMgr's two zone loaders as one inline build 160 bytes
  shorter.

clGame.cpp stays one file (one original unit); headings now mark its parts.

### Names still placeholders, all of src and include (lane 1, 12-30 11:00Z)

Counted with `python3 tools/restoration.py left` (address names, `unk_`
members, decompiler names) and the new `python3 tools/name_census.py`
(members named by their offset, placeholder argument names), over every
tracked source, the SDK and middleware included. List one reason with
`python3 tools/name_census.py --list <reason> [--kind param_def] [--area game_lo]`.

| What | All | Left to name | Why the rest stay |
| --- | ---: | ---: | --- |
| `fn_8...` functions (symbols.txt and code) | 0 | 0 | 7611 of 7611 functions have a name |
| `lbl_8...` data a source uses by name | 1 | 0 | the 1 is a compiler-made literal (amnet_priv.h); the 24,104 other unnamed data symbols are strings (14,023), float constants (7,393) and other pool entries (2,688) that no source names, unnamed in the original too |
| Units named by address | 0 | 0 | |
| `unk_` / `field_` members | 14 | 0 | all 14 carry a comment (layout known, use not: KartTuningEntry 4, autodata 3, amsys 2, ...) |
| Decompiler names (`param_1`, `var_r31`) | 0 | 0 | |
| Members named by offset (`x10`, `flag18`, `word88`) | 42 | 0 | 30 in game code with a comment that nothing reads them or that what they hold is not known (clMnCardInfo's a1..f4 and x134, RankSlot's flag18..value24, the clCGame* `x24`/`x38`, ...); 12 in the middleware with no public source to check against (THPDec `x40C..x41D`, musyx `value7`/`off1`, TRK `_0C`/`_1C`, triforce `word20..28`). `be1..be4` of vi are the SDK's own names (dolsdk2004 vi.c) and no longer counted |
| Placeholder arguments (`a`, `b`, `v`, `arg`, `p1`) | 1,458 | 137 | 375 in the middleware with no public decompilation of the same functions to compare with (triforce 185, MSL 25, TRK 31, THP 23, musyx 45, sysdolphin 24, gx/gd 29); 946 explained by a rule: colour / size / texture coordinates 222, a type's initial 233, setters 192, two equal things 144, constructors' members 50, matrices 38, callbacks 40, math helpers 27. Not counted any more: 521 SDK arguments whose names are the SDK's own (`Mtx a, Mtx b, Mtx ab`, `Quaternion *p, *q, *r`), checked against public decompilations |

The 211 left (149 in definitions, 62 in declarations): below 0x80140000
72, 0x80140000-0x801D0000 48, 0x801D0000 and up 51, shared headers 40.
Most are short helpers where one letter reads well enough (`Vec *p` for a
point, `float g` for gravity, `int j` for a tile index); the ones worth a
name are where the letter hides a unit or a role. Named on 12-30:
KartVisual tire strength / rate and visual state, clRankLog round rank and
time, KartMovement::TryJump strength, MovementOffset push and decay,
FadeTrack, clACamera, the int / float counters and schedulers (from, to,
frames), clEnemyThink::Respond outputs, clFaceEffect modes, NokoNoko hit
radius, the setters of alpha, angle and scale, and others; members
`BackupData::w08` -> `invalid` (boot reinitialises a backup where it is not
0), and comments on the unread `x4` / `x0` / `m_b0` / `x38` / `x134`.

Second pass, 12-30 12:00Z: 74 more of the 211 named from what the
function does (`Cull_SphereInFrustum(center, radius)`,
`SpriteListHolder_Remove(which, item)`, `clTimDisp::PickDigitMode(seconds)`,
the AIItemSlot setters, the SceneFog holders, the items' `Fall(speed,
gravity)`, `LookupSin(angle)`, `TerrainTri::EdgeSide(edge)`, ...). The 137
left are mostly two equal things the rule does not catch (`CollisionObject
*a, *b`, the QuadFrame corners `a..d`), copies (`const G2DSprite &o`),
arguments every caller passes 0 and nothing reads (`int arg`), and short
helpers where the letter is plain from one line of body.

SDK and middleware (12-30 12:30Z): `python3 tools/sdk_names_compare.py
dolsdk2004=<clone> melee=<clone>` compares each library argument with the
same function in the public decompilations doldecomp/dolsdk2004 and
doldecomp/melee, by name only (no code is taken from them), and writes the
ones that agree to `tools/sdk_names_checked.txt`; name_census.py counts
those as `sdk`, not as placeholders. 521 agree. Where ours differed and
the reference's name is the SDK's or the library's own, ours now follows
it: GXInitTexObjWrapMode (`sm`, `tm`), DBInitComm (`inputFlagPtr`,
`mtrCallback`), the odemuexi2 handlers (`interrupt`, `context`),
TRKTargetTranslate (`addr`), TRKTargetEnableTrace (`enable`),
__TRK_set_MSR (`val`), TRKEXICallBack (`interrupt`), OSLoadFont (`tmp`),
HSD_Free (`ptr`), PPCMtmmcr0/1 (`newMmcr0/1`), __fill_mem (`val`), the
cobj.c fabs (`x`). Left as they are: memset / wcstombs (`c`, `s` are the
C standard's names; dolsdk2004's libc headers differ), the asm functions'
register names (`r2`, `r3`, `r4`: TRKLoadContext, TRKExceptionHandler,
__register_fragment), and MusyX's DoCrossTalk (`a`, `b`: only the AX
effects library's function of the same name is public, not MusyX's).

### The #pragma lines left in src (lane 1, 12-30 13:30Z)

Each one was taken out and the image rebuilt (`ninja`, main.dol compared).
59 lines before, 48 after.

Taken out, the image stays the same: the empty `push`/`pop` pair in
miyazakishare.cpp, WarpDashMgr.cpp's `explicit_zero_data on`/`reset`, the
`#pragma section R ".extab_user"` / `".extabindex_user"` pairs in
clCGameDK.cpp and clCGameMR.cpp, and KartMovement.cpp's
`ppc_unroll_instructions_limit 80` (its comment said the constructor needs
it; no longer true).

Made file settings (one line at the top instead of a region): the
`explicit_zero_data on` of ItemViewer.cpp, clDNStartDino.cpp and
dnBress.cpp.

Needed, each with its reason beside it: THPDec.c `__THPGetBit` (optimization
level 2, scheduling off, no propagation; each one alone changes it),
mtx.c (debug builds only), Sci2CardRW.cpp `force_active` (16 bytes of .bss
nothing reads), the `dont_inline` regions of class.c, pobj.c, video.c and
DebuggerDriver.c (the image calls those functions), jobj.c
`inline_max_size(600)` and amjvs.c / acsocket.c `opt_unroll_instr_count 16`
and `opt_lifetimes off` (file settings already), mbstring.c `auto_inline
off`, __start.c `scheduling off`, acsocket.c's five `cplusplus` regions (a
C++ member pointer in the staging helper; one region for the file breaks
the C names), Gecko_ExceptionPPC.cpp's `exception_terminate` /
`exception_magic` (the runtime's own), and the two `unused(...)` of
OSInterrupt.c and targimpl.c (mark an unused argument; no effect on the
code, kept as in the SDK).

### Names changed after the 12-30 mkgp2-pc sync (lane 1, 12-30)

Done on 12-30 11:05Z, once the sync of 12-30 (mkgp2-pc PR 162) was in:
`g_currentSceneState` -> `g_syncTarget`, `PcbSyncTable_GetMyValue` ->
`PcbSyncTable_GetMyTimeLeft`, `GetDisplayBufferIndex` -> `GetMyCabinetIndex`,
`ItemSelect::ProcessPickup` -> `ItemSelect::Update` (reasons in
docs/notes/function_renames.md). The port's patches and netlink.c take them
at the next sync.

### Kinds of odd code left (lane 1, 12-29)

From reading 60 functions picked at random across src/game (spread over
the address range and sizes), then counting each kind over src/game and
include/game with `python3 -I tools/oddity_census.py` (and `--clang` for
clang's warnings, PC port flags). Counts on 12-29 17:05Z; a count is a lead,
some hits are what the original had. Proposed owners in brackets, not
agreed yet.

| kind | count | owner |
|---|---|---|
| `#include` after code (merged units) | 786 in 120 files; 62 in 26 left (lane 3, 12-29 23:00Z; Sci2Port.h, clMapAnim.h and NameEntry.h now include what they need): each of these moves breaks the build (a header that needs declarations or data of the unit before it: Sci2Card.h, clMapAnim.h, YIState.h ...) or changes the object (inline functions, extab entries, string pools move) | lane 3 |
| functions defined `extern "C"` in C++ files | 482 in 155 | done 12-29 (lane 3): 5 left, docs/notes/extern_c_functions.md |
| functions declared in `extern "C" { }` blocks (0x801D0000 and up, lane 3) | done 12-30 00:15Z: 90 functions in 19 headers. The blocks left in this range hold SDK, libc and AM library functions (stay C), and the card headers (PlayerData*.h, CardReward.h: lane 2) |
| padding written as members (`pad09[3]`) | 378 in 139; 131 removed 12-29, 243 left: see "Unknown bytes" below (`tools/pad_evidence.py`) | lane 1 |
| `typedef struct X {} X;` in C++ | 251 in 184 | lane 3 (headers), lane 1 (.cpp) |
| free function called with `this` (TestPage_DrawItems(this, ..)) | 244 in 46 | lane 1; asm thread in its files |
| sprite/resource ids as hex in `new Sprite(0x24, ..)` | 178 in 41 | asm thread (image numbers) |
| enum name plus a number (`FLOW_ENTRY + 1`) | 120 in 26 | lane 1 |
| members named unk/unused/field + offset | 109 in 50 | lane 1 (item 6 above is the unk part) |
| `this` compared with 0 (clang: tautological / undefined-bool) | 75 | lane 1; asm thread in its files |
| unused locals / file constants (clang) | 73 / 39 | lane 1 |
| one-statement scope blocks `{ f(); }` | 20 in 9 | asm thread (match forms) |
| module state as prefixed globals (Tachometer 33, CourseEnvironment zone objects 36) | 2 files | lane 1 |
| float literals like `1.8000001f` in code | 6 in 6 | asm thread |
| non-void function returning nothing (clang -Wreturn-type) | 11 | lane 1 |
| the same test nested twice (an inline written out) | 3 in 2 | lane 1 |

Recount (lane 3, 12-30 00:40Z, `python3 -I tools/oddity_census.py` over
src/game and include/game; the tables above keep their first counts). "Lane 3
range" is what is in the units from 0x801D0000 on (minus the asm thread's
files), the range lane 3 reads.

| kind | now | lane 3 range | state |
|---|---|---|---|
| names carrying an offset | 262 in 38 | 15 | settled in lane 3's range: none are offsets (CoinMilage `fwd100/rev100` and CreditHud `coin10/per10` are 100-coin and 10-coin steps, FlowCardCheck `kCharaGrp10` group 10, clEnemyRunInterface `vector12C` never used) |
| padding written as members | 236 in 106 (204 in headers) | 6, 4 removed 12-30 (clEzNamCam2 x3, clCSSceneNextRaceBT) | acLib `pad10[0x1C]` is the slot's real size; clFlashViewer `pad_C` an unread int |
| enum name plus a number | 135 in 30 | 31 | settled: a series base plus an index (`RES_CARDINFO_CUP_CHALLENGE + 2 * cup`, `RES_CHARASEL_STAR + n`, `RES_VS_INFO_PANEL + 1..3`, `TACOL_TITLE + 10`) or a flow's second sync wait (`FLOW_X + 1`, see below); naming each member would only repeat the arithmetic |
| members named unk/unused/field + offset | 109 in 50 | 10 | settled in lane 3's range: all `unusedNN` members no code reads (RsContinueTaskBT, clCSSceneChangeSingle, clCSSceneNextRaceBT, clMnBackTask, csSceneCoinMilage); they keep the layout |
| `#include` after code | 59 in 25 | 9 (+9 in headers) | settled: see the first table, each move breaks the build or changes the object |
| free function called with `this` | 44 in 17 | 8 | card2/FlowCardCheck PlayerData_* told to lane 2; the other 4 settled 12-30: EnemyFace_Request(kart, ..), DebugHook_EzMenuDone(menu) and EnemyParam_RollRandRange(think) are other modules' functions taking the object, clObjCollChecker's Col_GetType is an out-of-line static accessor the target has (with `type` read directly it goes) |
| `typedef struct X {} X;` | 31 in 16 | 2 (+1 header), all 3 are plain `struct` since 12-30 (BoxParticle, AILapRule, OverlayView) | lane 1 for the rest |
| `this` compared with 0 | 24 in 7 | 0 | settled: removing the test changes code (lane 1, below) |
| enum variable vs bare number | 20 in 4 | 2 | settled: clEnemyParam `ccClass != -1` is "not set", unnamed |
| bare number with the enum in a comment | 19 in 3 | 0 | settled: Draw2D.cpp/clMenuNode.h cannot include GXEnum.h |
| sprite/resource ids as hex | 15 in 7 | 5, all named 12-30 (`SPR_ANI_PEDAL_A/B`, `SPR_ANI_HANDLE_ROT`, `SPR_ANI_CANSEL_BUTTON` in FlowCardCheck, RsContinue00, RsContinueTaskBT, clMnCardT01) | asm thread for the rest |
| module state as prefixed globals | 13 in 6 | 0 | lane 1 |
| float literals with 7+ digits | 6 in 5 | 1 | clEnemyFace `1.2240002f` (two float steps above 1.224f) left: not traced to a source value |
| functions defined `extern "C"` | 9 in 2 | 0 | settled: see docs/notes/extern_c_functions.md |
| same test nested twice | 6 in 3 | 3, 2 done 12-30 (clResult, clYokome: `ReleaseScene`) | clYokome JobRunner_Destroy left (the inner test guards a memset of the storage) |
| handle cast to unsigned int | 3 in 1 | 0 | Tachometer (lane 1's range): `g_tachSprites` could be `int[]` |
| non-void function without a return | 2 in 2 | 0 | settled: the original's (lane 1, below) |
| one-statement scope blocks | 0 | 0 | done |

Lane 1 results so far (12-29 18:15Z): the inline helpers taking `this` in
clTestMode, the result parts, PathCursor, clCSPartsGetTitle, clEnemyThink and
clCSSceneNextRace are members; 9 unused locals are gone. Kept, with reasons:
the 11 non-void functions without a return are the original's (adding
`return 1;` to PcbRole_PromoteToClientConfirmed adds an instruction); the
`this` null tests (75 by clang) change code when removed; unused static
tables and initialized local arrays (CoinMilage's fwd100/rev100,
CourseEnvironment's zone lists, sDebugModeLabels) hold strings the image
has; `FLOW_X + 1` is each flow step's second sync wait, which has no name
of its own yet; DrawText(this, ..) in clMiyoshiCardCreate is the
DisplayContext text API, an out-of-line function with many callers.

Second sample (lane 1, 12-29 19:10Z; 60 other functions of 0x40 bytes or
more). Most of what it showed is in the table already (raw ids, prefixed
module globals, extern "C"); new kinds, now counted too:

| kind | count | owner |
|---|---|---|
| names carrying an offset (`fader70`, `vectorB4`, `timer48`) | 89 names left (263 uses), from about 110: clMnSelYes `fader70/74/78` are `glowAlpha/glowScaleX/glowScaleY`, clEnemyRunInterface `vectorA8/B4` `spinLift/spinFall`, ItemEffectBus `timer48` `lean`, and their `reserved`/`pad`/`align` bytes went (with ClSoundDef's two). About 60 of the rest are not offsets: ids, bits or sizes (`sPile77` item 77, `kSprKeys10` course 10, `kFlag08`, `bit20`, `coin10`, `rand64` index into a 64-entry table). Members kept as they are, no use to name them by: written but never read (RankSlot `flag18`-`value24`, clMnSetting `flag195/196`, KartVisual `flagD0/D1/F8`, RaceContextSlot `word88/8C`, CourseSelectEntry `resource0C`-`14`, ItemEffectBus `timer24`), never used (clCarObject `probe58`, clEnemyRunInterface `vector12C`), unknown bytes (CourseEnvironment `reserved0C`), needed padding (ClSoundDef `reserved11`). Fable thread's files: ItemObject `cap50`, KartFxState `effect88`, clCGameCoinBase `rnd48/64` | lane 1 |
| an enum variable compared with a bare number (`options.region == 2`) | 34 in 11; 5 now use GameIds.h names (ItemSelectAllowed, playcamera, RaceVoice, clMnBackTask). Kept: `g_cupId < 0` / `>= 0` (21, a sign test, no "no cup" name), `ccClass != -1` and `gameMode == -1` (4, "not set", unnamed), `g_cupId = 0` in clCSSceneEnding (a reset, not the test stage). Lane 2's card2.cpp / clFlowRound.cpp (`region == 1/2`, `g_roundIndex >= 4`) and DbgMenu (`g_roundIndex = 0`) told to their owners | lane 1 |
| a bare number with the enum name in a comment (`= 1; /* GX_BM_BLEND */`) | 22 in 3 | kept: Draw2D.cpp and clMenuNode.h cannot include GXEnum.h (its types clash with MSL's `std::FILE`) |

Not counted: frame counts and fades written in hex (`Set(2.6f, 2.4f, 0xF)`,
`fader->Set(0, 0x1E, 0x1E)`), state names numbered instead of named
(`STATE_DONE_6`), and negative ids with no name (`reaction = -2`,
`case -2:` for the own-item slots). The second sample found fewer new
kinds than the first and no large one, so a third sample is not planned.

Seen in the sample but not counted by a script: a raw number assigned where
the enum has the name (clTestMode `pageCursor = 7` beside `TOPLINE_*`),
sibling helpers with two prefixes in one file (`Item_RakugakiPen_*` and
`RakugakiPenItem_*`), fixed loop bounds that are an array's size
(`for (i = 0; i < 18; ..)` over `slots[18]`).


#### Unknown bytes (padding members), lane 1, 12-29

`python3 -I tools/pad_evidence.py [--casts]` lists every pad member left in
src/game and include/game with its struct, offset and size, the lines that use
its offset next to a pointer cast or `+ 0x`, and (with `--casts`, clang AST)
every pointer cast to or from a struct that has pads. The game matches byte
for byte, so code that reaches a pad in the original is in our source: by
name (none), by a raw offset, through a cast to another view, or by a
whole-struct copy or clear (memset, memcpy, struct assignment), which says
nothing about the bytes.

Reached, and now real members (12-29): KartAudioChannel's `SoundSource` was
the kart's 3x4 matrix (`float *source`, the type is gone); PcbSyncSnapshot
0x11 is `signed char unwritten[4]` (read per cabinet by clGameBattle and
clEzNamCam2, written by no code) and its `position` and `randomCharacter`
are signed; DemoRace 0x00 is `randSeed` (HSD_RandSeedPtr points there);
MObjView's pads were its HSD_MObj base.

The 243 left, none reached by any code (as of main 12-29 20:30):
- 11 alignment bytes before a char or short: needed.
- 141 in the fable thread's types: the item work views over ItemObject's
  work area (`*Work.h`, ItemWorkCommon, ItemObject, ItemModelTables),
  DrawEffect / KartFxState / TireSprite and the other item effect rows. A
  gap in one item's view is bytes that item does not use; another view of
  the same area may name them. One raw-offset view: DrawEffectKartFx.cpp
  casts `(unsigned char *)self + 0xD0` to a ShieldChildCursor inside
  DrawEffectWork's pad_C8.
- 35 in data laid out by a file, the card, the link or a table (Archive,
  CLUTHeader, StreamInfo, TerrainGrid, LegacyCardData, PcbBroadcast,
  PcbLinkInfo, StrPcb, TCPConn, VoiceClip, ResourceTableEntry, PlayStats,
  ...): bytes of the record that the game never reads.
- 56 in game objects (KartDriver 0x1FC-0x338, PathManager, clTestMode,
  clMnSetting, Sprite, ...): never touched after the constructor's clear,
  if any.
- Views worth knowing: VfxSlot shares SpriteSlot's layout (its pad_009 and
  pad_028 are SpriteSlot's `anim` and `castShadow`, which VfxSlot does not
  use); MenuEntry is FlowEntry seen byte-wise (`pad8` is the first byte of
  FlowEntry::flags).


#### extern "C" in lane 1's range (functions defined below 0x80140000), 12-30

470 functions of 77 headers and units have C++ linkage
(`/mnt/project-files/tools-draft/unwrap_c_linkage.py`; the C name -> mangled
list is in /mnt/project-files/pcsync/lane1-cxx-linkage-2026-12-29.txt), the
15 game functions mkgp2-pc's own code calls by C name included (its
port/tools/upstream_names.py rewrites those calls at the next pull). Kept
extern "C": the SDK's (OSPanic, OSReport, the OS heap functions,
TEXLoadPalette) and DebugPrintf, which the port defines itself in C, and
those C units call (the tool keeps them).

RankLog: the converter hoists an `#include` inside an extern "C" block to the
block's start; RankLog_titlecheck.inc must stay after DateTitle_GetHourSlot
or the extab order changes. Check where the tool moved .inc includes before
trusting a DIFFERS.

#### Repeats, member copies, casts and int flags in lane 1's files (12-29)

- `repeated_shapes.py 5` (within a file): 213 runs in 94 files tried as
  inline helpers with typed reference parameters (the types from clang's
  AST). 40 matched; 34 are in (`ResetMotion`, `DropItem`, `SpinWheels`,
  `ClaimSlot`, `UpdateTachometer`, `PedalLevel`, `ShownCoins`, ...). Put
  back although they matched: helpers with 8 to 33 parameters (clEzTop,
  clMnBackTask, clTestMode's ratio clear), two halves of one quad
  (clScreenEffect), resets of unrelated globals in RaceVoice, a loop counter
  passed in (FlowCardCheck), a flag set from a test (RaceSound). Did not
  match: 47 give other code, 58 do not compile as free functions (they call
  members of `this`: those would be member functions), 68 not tried (the
  copies differ in type, or the run returns or breaks).
- Pairs of "if (sprite) sprite->AdvanceAnim(0.0165f)" or "->Draw()" are
  OptionalSprite.h's AdvanceSprite / DrawSprite, now in 11 more files; the
  same lines on other types stay.
- `--across`: 214 runs shared by files, nearly all a few member or global
  resets in a row; none changed. RsContinue00 / RsContinueTaskBT and
  clCSModel / clCSOrgKartModel share longer runs: candidates for a common
  base, not tried.
- `member_copies.py`: 146 locals, about 90 of them an element of an array
  in a loop. Done: clFRnkDisp's face rank and face effect copies are
  `SetPos` calls. Tried and missed: clTestMode's free card toggles as
  `ToggleSetting` (13 instructions).
- Casted calls: `(unsigned char)wchar_to_card_char`, `(signed char)
  ItemClass_IsSelectable`, `(short)CoinTicket_GetAnimId` tried with bool,
  unsigned char and the cast's type: none matches.
- int functions that only return 0 or 1: 209 in lane 1's files, nearly all
  success flags of loaders and setters. Tried with bool (`return_type.py`):
  SceneLights_SelectNearest matches (now bool); HasDObjList, the two
  InputCmd scans and in_window differ; RearTargetPicker::FindMeleeTarget
  does not build.

### Object rewrites after the compiler (lane 2, 12-28)

Every step that changes a compiled object before the link, found in
configure.py, tools/project.py and the tools they call. Measured 12-28 with a
clean build where each step logged what it changed in every object, then two
more clean builds with a step switched off.

| Step (tool) | What it changes | Objects | Needed for main.dol? | Proper fix | State |
|---|---|---|---|---|---|
| postprocess_sdata2, "export" | an `@N` literal in `.sdata2` gets the target's name and global binding | 117 (MSL math, most item units, BlockItem, CalcSoundDirection, ...), 1245 literals | no: a clean build with exports switched off gives the same main.dol (no other object reads one of these names) | none for main.dol; the names only line up objdiff's data symbols | leave, or move the naming into the report step |
| postprocess_sdata2, "import" | an `@N` literal becomes an undefined reference to another unit's pool entry | none since 12-29 (DrawEffectKartFx's 129 went: an ASSUMED dropped function, KartFx_Unused, gives the unit its whole pool; cobj.c and clEzNamCam2 have none, their undefined .sdata2 symbols are named objects they read by name) | no longer | the literals in the unit that reads them, in the target's order | done; the import branch of postprocess_sdata2.py now renames nothing. Measured 12-29 (lane 3) from the built objects' undefined symbols that symbols.txt places in .sdata2 |
| postprocess_extab_user, target_names | local `@N` objects and extab entries get the names the split target object uses (`@etb_`/`@eti_`, `lbl_`, `jumptable_`) | 380 extab units, about 24,700 symbols | no: a clean build without this renaming gives the same main.dol (SDK data in the report drops 236,396 to 236,060 bytes) | none for main.dol | leave |
| postprocess_extab_user, tools/extab_user_renames.json | weak function names, `active:` (force_active) | car.cpp 4 (StlList_*), KartMovement.cpp (GroundHeight destructor), MnCardSys.cpp (`@788`, active) | yes | per entry: the real template or class, a reader of the object | lane 3 since 12-29 (the fable thread stopped). car.cpp: the four are MSL's `__list_imp<const void*>::remove_if` and `__list_deleter<const void*>` erase/insert/ctor, and the image has them twice, car.cpp's copy (0x80052508..0x80052744) and a later unit's (0x8005FE04..; symbols.txt already gives that one the mangled names); with one name the linker keeps one weak copy, so the rename keeps both. KartMovement.cpp: the target's exception table names Vec3c's destructor for a local of one float; tried 12-29 a Vec3c local instead (rename entry removed): the constructor's frame grows by 8 and its stores move, main.dol changes. MnCardSys.cpp: lbl_803BFF08 is "clYTaskManager<clMnTaskInterface>", the RTTI name the compiler writes with the class's table; the image's table and record of that class are clEzNamCam2's (0x804E533C, 0x806D0040, whose record points at clEzNamCam2's own name 0x803BE658), so nothing reads MnCardSys's copy and our link drops it; the original kept it. No source form gives an unread string a reader without adding one. |
| mwcc_sjis_ctor_bridge rule (configure.py) | runs postprocess_extab_user on five units without extab | jvsio, JigenBakudanItem, PieItem, Rumble, PlayerData_FromLegacyCard | no: none of them has a json entry left, so only the target_names step runs | drop them from the list once the report does not need the names | leave |
| reorder_extab (from postprocess_extab_user) | puts extabindex in address order; extab in a declared order | every extab unit; tools/extab_order.json declares 0 | extabindex order: MWLD refuses an index out of order | none | done for extab order |
| dtk extab clean --padding | writes the original padding bytes into extab entries | 375 units (232 with bytes, 143 empty) | yes | none: the original's padding is whatever the compiler left there | standard dtk step |
| postprocess_autodata | drops `.comment`, pins 4-byte alignment (align4.txt) | none since 12-29 (src/game/autodata holds only align4.txt, which lists nothing) | no | define the objects in the unit that owns the range | done: the last two, sdata2_806D51BC and sdata2_806D52E0, were DrawEffectKartFx's pool (see the import row). rodata_803F1C9C (MWRTTI), sdata2_806DA570, sdata2_806DA080 and sdata2_806DB500 went 12-28 |

How it was measured: a wrapper around each postprocess command compared the
object's symbol table and section list before and after the step (local
renames that change nothing for the link are counted apart). The two switch-off
builds were done with copies of the tools under the scratchpad, so nothing in
tools/ changed.


### Caller views left (2026-12-29)

`python3 -I tools/helpers/redecl_void_params.py` counts 0 (no caller
declares a `void *` where the definition has a type), and
`python3 -I tools/helpers/decl_variants.py --game -v` lists 2 names that
files declare with different types: AmJvs_GetNodeCount (int in JvsInput.cpp,
unsigned char in acLib.cpp, long in StrPcbDevice.cpp) and AmJvs_GetBaseStatus
(int in JvsInput.cpp, unsigned int in BootDispatcher.cpp and clTestMode.cpp).
triforce/amjvs.h returns unsigned char from both; each caller keeps the type
that gives its code, with a comment. The history of the void * and caller
view counts (1227 on 12-24) is in the history file.

### Not remaining work

- Asm that is asm in the original sources (Dolphin OS/mtx, TRK, MusyX
  runtime, `HSD_SaveContext`): `docs/agents/asm_fn_split_20261109.md`.
- PC-only behaviour, renderer or platform code: that is mkgp2-pc.

### Copies of one item reaction left (lane 1, 12-28 22:50Z)

The reaction that pulls an item into the kart it reached (`*_TetherToKart`,
ITEMCOLL_HELD) is written in 33 item files. 30 call the shared inlines of
game/ItemReactInline.h: Item_ReturnToOwner, and since 12-28 the three that
also start a sprite animation (Item_ReturnToOwnerAnim, _AnimFirst,
_StopAnim; each order of the set-up statements is its own inline, as
swapping two of them changes the build). Left with their own copy:

- Item_Pooka.cpp: it goes on with Item_CheckOpenAnim after the reaction.
  A shared inline that returns 1 when the item is finished (tried 12-28)
  keeps a result flag the target does not have (`li r4,1` ... `cmpwi r4,0`)
  and makes the reaction small enough to be expanded into its caller,
  where the target keeps it a function; copying the arguments to locals
  first keeps it a function, but the flag stays (0x108 bytes, target 0xFC).
- ItemObject_Enraku.cpp: its set-up also kills the smoke effect
  (EnrakuWork::KillSmoke) between the tether fields and the step.
- TornadoFlight.cpp: a three-step state machine of its own (shrink, then
  hidden for 120 frames), not the shared reaction.


### PC-only changes the port keeps (lane 3, 12-24)

Left as PC-only: data hooks (PORT_DATA_LOADED), debug/nav/linkflow/netlink
hooks, out-of-range table reads made safe (Gabyou*, Mukade, MameBlock,
DrawEffectKartFx, EnemyItemTable), amnet/amsys/acsocket thread changes,
DrawNamCamImage's GXSetCurrentMtx, clFlowItem's back-navigation guard,
clItemBoxManager's list functions, TextRenderer_Draw's text reading,
FlowDispatcher, clGame's gold-kart guard, Debug.cpp's `OSReport("%s", buf)`.
Not fixable here without changing MWCC's code: the missing return values
in Item.cpp (Item_OrbitAnchorKart) and KartItem.cpp (ItemHandler_Star): any
`return` with a value adds a branch or a `li` (tried 12-24: `return 0;`,
`return (int)self;`).


### Marks tried again after bitpack_init (12-30)

bitpack_init matched once an inline took `&self->schema[i]`. The same idea,
an inline whose parameter becomes the user variable, does not help these:

- TextRenderer::Draw (`draw.text` / `draw.layer`): accessors by value, by
  reference and by pointer for the glyph, block inlines for drawing and
  advancing, 900 random mixes of declaration order, types and loop form: 25
  lines, only registers (24 with a `short` layer, which adds an extsh). The
  whole body as an inline taking text and layer: 90 and more.
- clEzNamCam2::TickCountdown (`voiceTime`): 50 helpers around the decrement
  and the digit placement. When `--timer` itself is the argument, also in a
  helper that takes the timer or the scene, every register is right and only
  the reload is missing (5 lines); with the reload it is 45.
- DrawEffectKartFx shield loop: see the comment there (2 lines, order only).
- KartMovement::CollisionUpdate (`fabsf(vx / vz)`): formclimb.py over the
  velocity turned by TransformCorner or Matrix44::TransformPoint, 12 unused
  values from the old velocity, their place and type, a copy of the old
  velocity and the angle's form, 1054 forms: 16 (formclimb's count, two for a
  changed line) at best, registers only, and still with the fabsf quotient.
- The four goto marks: the paid block written in place ends up in the middle
  of the function, the original has it behind the return. No choice of
  wording moves it, so there is nothing for formclimb to search. The same
  goes for the unrolled calls (a loop with a call is never unrolled) and the
  stand-in classes.
- clFlowBtPlease `rankingMirrorX`: the [8][2] form is still 8 lines off at
  best (row and entry getters: 10 and 26), so the mark stays. The flat index
  is now `CourseIndex` (CourseUiTables.h), shared with
  Course_GetRecordCursorX.

### Shared steps in the item, effect, menu and challenge files (12-30)

`extract_blocks.py find` over every function of 45 lines or more in these
files, and helpers for the runs `repeated_shapes.py --across` shows. What was
tried and does not keep the object, so try it again only in a new form:

- clFlowCup.cpp the number of cups, CreateIcons, Decide; clFlowRound.cpp the
  tiles, StartSelection, Decide; flow_course.cpp PlaceRows, StartRow while the
  rows appear, TickIntro.
- clCSScenePlayDemo.cpp LoadInputs, PlaceKart, CreateCamera; the demo scenes'
  steering angle and effect tick.
- clCGameMR.cpp loading, copying and drawing the joints of a FigureSet;
  clCGameDK.cpp through clCGame::DriveKart (it has its own NkShouldHoldBrake
  in the target).
- KartItem.cpp the three held turns of ItemStateMachine; the item bus's
  "raise this effect" (`itemBus->OrMask`) as a helper.
- DrawEffectKartFx.cpp the pair Mtx44_TransformVec3 + subtract the origin: a
  helper matches in 2 of its 10 places.
- SpriteHandle.cpp the TEV stages of DrawDefault (the texture generators, the
  channels and the vertex format do match as steps).
- mapobject.cpp clModelPR's placed drawing.
- The deflected item (`SayDeflected`, Item_ComputeYawRelativeApproach on its
  own position and velocity, `FlyFreeFor`) in 30 item files: as a helper the
  two Vec copies for the call change places on the stack (20 or more lines
  everywhere, ten forms tried).

#### Lane 2's range (0x80140000-0x801D0000 and the card files), 12-30

`inline_calls.py` (also `--own`) and `repeated_shapes.py [--across] 5` over
the range: DrawSprite, Timers_Start, DK_TickRandomCall (mapeffect.cpp) and
FindCloseChasers (RaceVoice.cpp) are calls now. Repeats kept as they are,
because a helper changes the object:

- clCSSceneAttract.cpp the logo draw of clCSPartsNintendo and clCSPartsNamco
  (`Logo_Draw`): the three Vec initialisers and the two matrices take other
  stack slots (13 to 26 lines, also with the matrices passed in).
- RaceVoice.cpp: in RaceVoice_Update the call-state block after
  VoiceEvent_PushRace, in RaceVoice_OnItemHitKart the calls once the named
  target is hit, in RaceVoice_CheckGoalTrigger the Z166 call with three
  endings. Each helper stays an out-of-line function (the caller is past the
  inliner's size limit), 96 to 387 lines.
- FlowCardCheck.cpp clFlowCCCharaItem::SetPageCharaGroup as a call of
  SetCharaGroupForPlayer or SetCharaGroup: 75 and 87 lines in Select.
- Not tried, each needs a different return or member set: Sprite.cpp the
  layer collection of two draws (`return;` against `return 0;`), the two
  clCSSceneAttract constructors' field resets, Sci2CardRW.cpp the start of
  the two card face line builders, the paired arrow and timer runs in
  clFlowChara.cpp and clCSSceneAccolade.cpp.

Comments: the 19 functions of 40 lines or more without one (all
constructors) have one now.
