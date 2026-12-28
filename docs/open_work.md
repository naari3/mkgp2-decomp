# Open work, cut for parallel agents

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

## How to take a piece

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

## Who is on what (2026-12-27)

| Piece | Who |
| --- | --- |
| Readability (names, comments, prototypes into owner headers) for units with .text below 0x80140000 | n3 lane 1 |
| The same for 0x80140000..0x801D0000, and the card / PlayerData units wherever they are | n3 lane 2 |
| The same for 0x801D0000 and up (not the card units); the parked items of this file | n3 lane 3 |
| Fakematch marks, extab order, function pragmas, inline emission order; `ChoicePanel` | n3 fable thread |
| Anything else in the table below | free: say on the board (`tools/agent_board.py`) which row you take |

## Do not touch without asking on the board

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

## A. Matching

Done. `report.json` says 7612 of 7612; `configure.py` has no `NonMatching`
unit.

## B. Game inline assembly

Done (12-02). 90 functions and 65 `asm { }` blocks are asm in the original
SDK and library sources too (`tools/original_asm.json`); that is not work left.

## C. Source restoration

`python3 -I tools/restoration.py left`, 2026-12-25 16:20Z (lanes 1-3 moving prototypes into owner headers since 11:40Z), over every tracked
source (libraries too; autodata and MSL headers left out). "With a reason"
means a comment on the line or just above it (for declarations: on their
own line or above their block); order table entries count as explained when docs/open_work.md names
the unit, and every mark is its own reason. `left --area game_hi` (or
game_lo, game_mid, game_shared, libs) lists the files of one range, the most
unexplained first. Ranges: below 0x80140000 lane 1, 0x80140000-0x801D0000
lane 2, 0x801D0000 and up and outside src/game lane 3, marks the fable thread.

| Kind | Count | With a reason | Without | Files | Below 0x80140000 | 0x80140000-0x801D0000 | 0x801D0000 and up | Shared game headers | Outside src/game | Most in |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| fn_ address names of functions (in code) | 1 | 1 | 0 | 1 | 0 | 0 | 0 | 1 | 0 | Scene_80163C68Private.h 1 |
| lbl_ address names of data that needs a name (in code) | 49 | 10 | 39 | 9 | 10 | 2 | 3 | 7 | 27 | chorus_fx.c 25, Sci2CardRW.cpp 7, clCSSceneAccoladeTA_rodata.inc 6, BootDispatcher.cpp 3, clCSSceneAccolade.cpp 2 |
| lbl_ names of compiler-made data (strings, float pool, jump tables; no name in the original) | 1632 | 1632 | 0 | 63 | 317 | 348 | 392 | 557 | 18 | car.cpp 237, KartMovement.cpp 227, clCSSceneAccoladeTA.cpp 126, clDNStartDino.cpp 93, clFlowCard.cpp 82 |
| unk / field_ members | 43 | 22 | 21 | 13 | 1 | 11 | 0 | 15 | 16 | stdio.h 13, KartMovement.h 11, KartTuningEntry.h 4, autodata.h 3, carobject_private.h 2 |
| reads and writes by byte offset | 54 | 54 | 0 | 10 | 0 | 0 | 0 | 0 | 54 | alloc.c 18, GXFifo.c 12, __gx.h 9, displayfunc.c 5, os.h 3 |
| hand-written function prototypes in a source file | 2079 | 1297 | 782 | 288 | 1012 | 496 | 263 | 92 | 216 | clCSSceneAttract.cpp 111, clMiyazaki.cpp 92, car.cpp 85, ItemClassTable.c 78, runtime.c 72 |
| hand-written extern data declarations in a source file | 304 | 249 | 55 | 74 | 110 | 106 | 71 | 0 | 17 | clFlowCard.cpp 67, car.cpp 40, clDNStartDino.cpp 30, KartMovement.cpp 15, clMnYesNoWindow.cpp 10 |
| type defined again in another file | 35 | 35 | 0 | 17 | 0 | 2 | 0 | 0 | 33 | OSModule.h 7, OSThread.h 5, dvd.h 5, musyx.h 3, OSMutex.h 2 |
| code-generation and inlining pragmas | 33 | 32 | 1 | 26 | 9 | 2 | 5 | 2 | 15 | THPDec.c 3, BootDispatcher.cpp 2, EnmyFaceEffect.cpp 2, Sci2Card.cpp 2, DebuggerDriver.c 2 |
| order tables (data entries; no text or extab order is declared any more, 12-25) | 3 | 3 | 0 | 1 | 0 | 0 | 3 | 0 | 0 | clEzMenu.cpp 3 |
| fakematch marks (comments) | 37 | 37 | 0 | 29 | 7 | 9 | 17 | 1 | 3 | clCSSceneAccoladeTA.cpp 3, clEzNamCam2.cpp 2, Terrain.c 2, clCSSceneAttract.cpp 2, clEzMenu.cpp 2 |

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

`python3 -I tools/restoration.py`, 2026-12-23 07:00Z (updated rows dated):

| Measure | Now | What is left, and what to try next |
| --- | --- | --- |
| Vtables the compiler emits from a class | 426 of 426, all with their original name | Done |
| Type names with one definition | port_readiness counts 1 name (12-24 06:30Z) | clFlowCCInterface is one definition since 12-24 (SlideIn/SlideOut take no argument in the real header; the copy is gone). clFlowGpPlease (clFlow.cpp's size-only stand-in: the real class holds a std::list, and `<list>` makes clFlow emit std::sqrtf's weak statics ahead of their target place, see clFlow.cpp:164), ListNode (KartPreview.cpp and clCSSceneCardBrowse.cpp each spell a std::list node by hand; both lists should become std::list, which may meet the same sqrtf statics). Tried 12-24 15:30Z (lane 3) on KartPreview: `struct PreviewList : std::list<clCSModel *>` with `<list>` (MslObject) builds and puts every function in its place (the __list_deleter code goes to clItemBoxManager's copy), and with the walk taking a `const_iterator` first and an `iterator` last (the hand CIter is a const_iterator built from an iterator) PreviewModel_RenderAll comes out the same; left: PreviewModel_RenderLayer has the list and its end node in swapped registers (r30/r31) with `iterator e = l.end(); RenderRange(l.begin(), e); l.erase(l.begin(), e);`, and ~PreviewList tests `this` three times where the target tests it twice (one class level too many between PreviewList and __list_deleter). With `typedef std::list<clCSModel *> PreviewList;` the destructor has the target's size (0x78), but the compiler emits its instantiation behind PreviewModel_FreeLists, where the target has it behind clCSModel's constructor (MWCC refuses `template std::list<clCSModel *>::~list();` to place it). Merged 12-24: EffectSteering (`include/game/types/EffectSteering.h`), NameEntry (`include/game/types/NameEntry.h`, also clRsCard's SetupName), C7ItemOwners (`include/game/types/C7ItemOwners.h`), clCounterInterface. Lane 2's partial views are the section below. |
| Members still called `unk_` / `field_` | 27 (12-23 evening; 33 before) | BootState's three were AmInfo padding (now pad11/pad16/pad5C). The rest have no reader in game code: KartMovement.h (11), KartTuningEntry 0x08/0x0C/0x34/0x54 (the three GetKartTuningEntry callers read only 0x2C, 0x30, 0x50 and the getters), CarObject unkEC/unk100 and KartDriver unk230 (set once in the ctor/Init), KartPreview unkD8 (cleared), LauncherItemWork unk_01C and MovementInit field23/24c/250 (written only). The 3 typedef lines in autodata.h are counted too. |
| Accesses by byte offset | 2 | one at a time |
| Initialised data defined by the unit that uses it | 99.3 % (2199413 of 2214186 bytes) | `tools/own_data.py`; `.sdata2` pools: `python3 -I tools/own_pool.py --list` (24 units, each fails for the reason it prints; sorted in `docs/thread_tips.md`, "own_pool.py leftovers") |
| Data-only units | 65 | they go away as their users own their data |
| Zero data (.bss / .sbss) no source defines | 14 ranges (12-25 07:05Z, `tools/zero_data_survey.py`; 19 at 01:25Z; 25 on 12-24, 33 on 12-23) | section "Zero data" below; owned on 12-25 (lane 2): g_rankLog (car.cpp), g_itemBoxManager (clItemBoxManager.cpp), g_specialFaceMesh (clPlaneHitManager.cpp), g_displayContext (DisplayContext.c); owned on 12-23: MameDrink, ModelBank (g_itemModelSet, g_modelBank), DrawEffectPool (all 0x200 slots, g_normal3DWrapMgr), WeatherSystem, clGameMain (g_objCollChecker), FlashFx |
| Functions with a name | 7602 of 7611 | done: the 9 left are compiler `@N@` thunks |
| Data symbols with a name | 8475 of 9822 that need one (86.3 %, 12-24 03:00Z; counted this way since 12-24: named + unnamed ones a source uses by name; left out as unnamed in the original too: 13707 strings, 6513 float/.sdata2 constants, 2675 other literal or pool entries, switch jump tables and .sbss2 initialiser copies; extab never counted; over every symbol it was 25.6 %) | The 1355 left: about 943 (12-24 01:30Z count) pool constants and 332 strings read by name become literals when their unit owns its pool or gets `-rostr` + `tools/str2lit.py`, so they need no name. The objects that really need a name were 261 (12-24 01:30Z); 36 clMnPopup tables are named, 11 turned out compiler-made; the rest and why are in "Objects still to name" below. |
| Source units named by address | 1 of 540 | |
| String data declared as a named object | 295 defined, 157 extern uses, in 89 files (12-24 12:30Z) | `python3 -I tools/string_objects.py`; literals go back with `tools/str2lit.py`, unit by unit (add `-rostr` first if the unit lacks it). Below 0x801D0000 and in the card / card2 units (lane 2, 12-24) what is left is not a literal: most are named only at their definition (card2 46, BootDispatcher 13, BananaTriple 6, TornadoFlight 5, Item_WaraiBukuro 4, clKPTrap 3, ...): no code reads them, so a literal would not be emitted; the rest sit between objects in an order a literal cannot take (KartItem's bazooka and mametchi joints around sJObjNoQuatAssert, Item_WaraiBukuro's two joints before the next unit's Vec objects, CardTaskManager_RenderOverlay's message tables with padded Japanese arrays and the printer log pools). RaceVoice's g_characterVoices is a short table, not a string. At 0x801D0000 and up outside the card units (lane 3, 12-24 14:40Z): RoundResult's two log strings (with `-rostr`) and clFlashViewer's OFF/ON (a local array initializer) are literals now; left: clMnPopup's 26 messages (no code reads them), MapAnim's YIA_c_waterfall_UV_joint (a literal in kAnim_YIA_waterfall_Animated lands after the viking tracks, the target has it before), ModelBank's clCharSelTank _dt (a literal in the inline destructor goes to the start of the pool), ItemSelectChildSprite's three class names (no code reads them); clDNStartDino's and clCSSceneAccoladeTA's are autodata .sdata2 objects; the other extern hits are class names (clFlowProcess ...), not strings. `tools/str2lit.py` read another unit's copy of a static name before 12-24 (BombItem_Active's sEffectJoint came out as item_warai_effect_joint). |
| Prototypes whose types differ from the definition | 113 (12-27 23:32Z; 477 at 23:05Z) | `python3 tools/helpers/proto_check.py`; how: docs/thread_tips.md, "One prototype per function" |
| Function names declared by hand in more than one file | 384 names in 123 owners (12-25 03:20Z, lane 2 146 of them; 395 at 02:45Z, 410 at 02:15Z, 459 in 146 at 01:25Z, 544 in 157 on 12-24 12:50Z) | `python3 -I tools/owner_header.py survey`, then `write` / `use` one unit at a time. 12-25 split by the owner's .text: below 0x800DF56C lane 2 (229 names at 01:25Z, 157 left at 02:45Z after a second pass and clNormal3D.h's position functions typed `Vec *`), from there lane 1. Lane 2's pass (12-25 01:30Z..02:10Z, about 50 commits): each owner header first got the definitions' types where every includer still builds the same image (KartItem, Item, clNormal3D, SpriteSlot, PCBCheck, TornadoEffect, RankLog, clRom, ...), then each caller dropped its local copies for the include, one file at a time against main.dol, and new headers for owners that had none (Sci2Card.h, Rand.h, SoundChannels.h, bitpack.h, the Sci2Card_* and Card* single-function units). What stops the rest of lane 2's part (Item 33, MathLib 30, clNormal3D 23, KartItem 10, SpriteSlot 9): by-value `Vec` callers (port_abi.md) against the pointer definitions in Item.h and MathLib.h; callers passing `Vec3f *`, `float *` or `float[12]` where clNormal3D.h / SpriteSlot.h take `Vec *` or `float (*)[4]` (C++ refuses the conversion; a cast at each call would do); KartItem callers that pass `ISESlot *` to an `NkSlot *` view. 12-25 03:00Z (lane 2): the four SpriteSlot functions with char parameters were checked on both sides: InitNonLoop (unsigned char), SetJointVisibilityByName and SetMatrixSourceEnabled_WithReseed (signed char) are the definitions' types (every caller builds the same image with them); SetAnimFrameAndApplyScale is `int` (Item.c casts its argument to unsigned char, GabyouTriple to signed char: only an int prototype gives both, and the definition matches with int too). Object_SetJObjPositionVec takes `const Vec *`. SpriteSlot::matrix is `float[3][4]` and every Object_BindMatrixSource declaration takes the definition's types; Object_SetColorAlphaOnly takes `void *model` in clNormal3D.h. Left: clDKRain's two-argument Object_SetColorAlphaOnly call (it relies on f1 still holding the alpha); SpriteSlot.c's `void Object_RenderJObjTree` (a draw callback; the definition returns int); NkSlot in clCGameDK stays because ItemObject.h brings KartDriver.h's Vec3c and a weak Vec3c_Dtor the binary lacks (comment there). 12-25 03:30Z (lane 2): no `Foo_Reordered` argument-order wrapper is left in src: NebanebaOilItem, EggItem, DokuKinokoItem and GabyouTriple call GetSpawnPosition and Item_OrbitAnchorKart in the definitions' order (same image), and NebanebaOilItem / Item_PumpShot pass `Vec *` without `.x` or `float *` casts. Seven MathLib callers include MathLib.h; the by-value Vec3_Lerp units do it with `#define MATHLIB_VEC3_LERP_BY_VALUE` ahead of the include, and MathLib.h must come before game/byvalue/*.h (their macros rename the header's names). GabyouTriple's `double` prototype of AngleStepTowards_Shortest went: its two pitch locals are `float` (same image). Item_RenderCharacterScaledFromJoint12 takes its two Vecs by value (Item.c); Item.h says `const void *` for the three callers that pass `&copy` (Horn, RakugakiPenItem, TaraiItem, host shim `_ByAddress`). Calling by value with the source statics matches in Horn, not in RakugakiPenItem or TaraiItem (99.99 %, the copies land elsewhere), so Item.h keeps the address form for now. The other Item.h callers keep their `#ifdef __MWERKS__` by-value prototypes: an unconditional wrapper over Item.h's pointer form changes their code (BananaTriple, 4 functions tried). ItemObject_Enraku and ItemObject_KuppaShell declare the SpriteSlot char parameters with the definitions' types, but keep local copies: SpriteSlot.h ahead of their by-value SpriteSlot_SetTransform prototype conflicts. 12-25 04:00Z (lane 2): KartMovement_EquipItem and KartMovement_CanReceiveItem return `unsigned char` (the definitions build the same with it; with `int` / `unsigned int` in the header ItemSelect, clCGameRB, clEnemyThinkBox and car change). CanReceiveItem's parameter is `unsigned char` in the definition but `int` for the callers: clEnemyItemDegu passes its int `arg` unmasked, and the definition does not match with `int`; KartItem.h keeps `int`. clCGameDK reads the real ISESlot (game/types/ISESlot.h, no Vec3c); only the ItemObject view `NkModel` is left. Replacing the by-value `#ifdef __MWERKS__` prototypes with an inline wrapper over Item.h's pointer prototype, together with dropping the units' other Item.h copies, changed the code in HighBeamItem, Item_Tick_BananaTrain and ItemObject_Dossun (the two causes not separated), so those prototypes stay for now. But Item_ProbeForwardGroundPitch's definition in Item.c builds the same with `Vec origin` by value: the by-value callers are probably the original form, and the pointer definitions (with the host `_ByValue` wrappers) the decomp's. Next for lane 2: try the by-value definitions in Item.c one function at a time, with the three pointer callers (NebanebaOilItem, Item_KannsyakuDama, GabyouTriple pass `&copy`) changed to by-value. Tried 04:20Z for Item_ProbeForwardGroundPitch (definition, Item.h and every caller by value, no host wrapper): the ten by-value callers and ItemObjectManager build the same, but NebanebaOilItem, Item_KannsyakuDama and GabyouTriple do not, whether they pass their copy by value or `self->position` directly (their stack layout moves). Left as it was; the patch is not kept. DrawEffectSpriteFx, Item_RarryX and clCSSceneCardBrowse keep their copies: with the headers the host build fails there (cLNormal3DWrap.h, SpriteSlot.h, clGame.h). A header change renumbers the anonymous labels of every includer: DOL stays the same, but objdiff's data match needs at_label snapshot/apply on the includers (clCSSceneAttract's extab keys, 12-25). Lane 1 did clGame, SpriteHandle, TextRenderer_Draw, PCBCheck, BootDispatcher, MemoryManager_Alloc, CourseTables, Backup, CoinSystem (files left and why: "clGame.cpp declarations left outside clGame.h" below); since 12-24 15:50Z each of these owners includes its own header, so header and definitions are compiled against each other; a caller view that the code needs and the definition does not share sits in `#ifndef <OWNER>_OWNER` (clGame.h, SpriteHandle.h, PCBCheck.h, Backup.h, CourseTables.h, BootDispatcher.h) with the reason beside it; lane 3 takes ItemAliasSprite, WeatherSystem, clMnYesNoWindow, miyazakishare, PlayerDataCard, CoinMilage; lane 2 (12-24 afternoon) adopted Sci2CardRW.h, Sci2Card_Status.h, clMnPopup.h in the card units and wrote CalcSoundDirection.h and DrawEffectPoolFns.h for the scene units; left there with the reason: clMiyoshiCardCreate keeps `void` card state machine prototypes (its command table holds them as `void (*)()`), Sci2CardRW.cpp calls Sci2Card_SendCmdSpace through an `unsigned int` prototype, SoundMgr_PlaySE_Positional takes the Vec by value while most callers pass `Vec *` (no copy in their code), and the NamCam callers' prototypes differ from NamCam.c's (`int` returns, `char **` / `unsigned int *` parameters); most other owners are item units (lane 2) or SDK/sysdolphin whose users still pass `void *`: a cobj.h with the definitions' types (HSD_CObj *, Vec *) needs Scene3D's `HSDObj` view of the camera and clCamera::cobj typed first, and OrthoCam hands HSD_CObjLoadDesc a BuiltinCObjDesc (game/types/hsd_desc.h); the GX/mtx users write `int` where the SDK header has enums or u32 | 12-25 03:40Z..03:55Z (lane 1, owners at 0x800DF56C and up, 238 names in 89 owners before, 206 after): `owner_header.py use HEADER FILE --any`, then --loose, then strict, one file at a time against main.dol, host_check and extab_renumber; 39 files switched to SpriteHandle.h, jobj.h, TextRenderer_Draw.h, cobj.h, lobj.h, SoundMgr_SE.h, UISeHelpers.h, ContinueScene.h, GXTransform.h. What stops the rest of lane 1's part: (1) the GX / mtx / OS headers in DrawEffectSpriteFx, clCGameMR, G2DLoad, clGameSingle and clGameBattle build the same image but renumber the unit's @N so that an old extab key lands on a .sdata2/.rodata literal (extab_renumber RISKY; not written, per the rule); in the C game units (DisplayContext.c and others) GXTev.h does not compile at all: GXStruct.h brings vi/vitypes.h, then dolphin/types.h and libc/stdarg.h, which includes <stdarg.h>, not on the game units' include path; (2) SpriteHandle users that keep handles as pointers (clRubDisp, clCGameYI, clRubStar, clCSPartsChallenge, Sprite.cpp, clFlowRoulette: `int` to `void *` refused) and clFlowItem (compiles with the header, image differs); (3) owners without a header (texp.c, tobj.c, memory.c, initialize.c, class.c, archive.c in sysdolphin) and callers whose declarations differ in scalar types (WeatherSystem, ClSound, CourseTables, dobj, amjvs, clMnSetting, random, amuart, amcoin, GXTexture: every file fails with --any and --loose). 12-25 04:20Z (lane 1): clRubDisp and clCGameYI hold sprite handles as `int` now; game/SpriteHandle.h offers both forms the callers in the binary use for SetCornerAlpha (SPRITEHANDLE_ALPHA_INT: callers that pass an int; default the definition's unsigned char, which clCrsDisp, HudManager, clTimDisp and clRubDisp truncate to) and SetActiveFlag (SPRITEHANDLE_ACTIVE_UCHAR), so clRubStar, clFlowRoulette and clCSPartsChallenge include it; sprite/Sprite.cpp still differs (SetRGB). New sysdolphin owner headers texp/tobj/memory/initialize/class/archive.h (texp.h with the definitions' types). Scalar-type callers, checked from the definition side (give the definition the caller's parameter type and rebuild): WeatherSystem's SoundMgr_SetVolume (unsigned char in clPacnflower), SetPan / SetSurround (int in SoundMgr_SE.c, mapeffect), SoundMgr_FadeOut (int step in mapeffect) and WeatherSystem_CountDuckLoopBF change the definition's code with the caller's type, so the definitions are right and those callers really saw another prototype (both forms are in the binary); `int` versus `unsigned int` ids build the same either way. Same test with the owner's header changed too (12-25 04:50Z): the definitions' types are proven by their own code for clStream_setVolume, clStream_IsPlaying, ClSound_PlayBgmStream, clStream_fade (clCSSceneCardBrowse and WeatherSystem pass int), AmUart_SetMaxRead and AmUart_PutByte (Sci2Card); the caller's type builds the same definition for clStream_stop, ClSound_FadeOutGroup, SoundMgr_Play, ClSound_SetVolume, the AmJvs getters (clInputJAMMA), AmUart_GetRxCount / GetByte and the AmCoin functions (BootDispatcher, CreditMgr), so there the definition does not decide; those callers still fail with the owner header because of return types (`unsigned char` where the header says `long`) or `long` against `int` in C++. HSD_DObjSetFlags / ClearFlags and HSD_Randi: the definition does not compile with the caller's type (enum / header clash).
| `extern` data declared by hand in more than one file | 12 names in 8 owners (933 local lines, 12-25 07:10Z; 45 in 12 on 12-24 12:45Z) | `python3 -I tools/data_header.py survey`; `tools/dup_decls.py` (158 local copies of what an included header already says, in 58 units, 12-25 07:10Z; in lane 1's range the rest need another prototype than the header's). clGame.cpp (28) is lane 1's. Left on 12-24 by lane 2 because the users disagree on the type: g_drawManager (TornadoEffect.c: clCSSceneAttract says `VObj *` and deletes it, DbgMenu `DbgModel *`), g_screenEffect (car.cpp: clGameTimeAttack `Deletable *`), g_courseData (PathCursor.cpp: `Deletable *` / `void *`; PathCursor.h also clashes with clEnemyRunInterface's Vec3_Normalize), __OSCurrHeap (`volatile` in NamCam and the SDK). Lines that declare several names (`extern float a[], b[];`) are not seen by the tool; flow_course's g_flowHint lines stay because it re-exports them from a namespace. The card command state (once sdata_806CF0D0.c) is Sci2CardRW.cpp's since 12-24. dup_decls in the card units: clFlowCard.cpp keeps 32 of its 33 copies because the headers that make them are included further down, after the first users; Sci2Card.cpp, Sci2Card_SendCmds.c (memset), card2.cpp and Sci2CardRW.cpp do not build or do not match without theirs (not looked into further). Lane 2, 12-24 15:15Z: removed in 15 card, menu and race units and in StrPcbDevice (33) and clCGameRB (dup_decls 274 before, 191 after); left: clFlowCard (all 32 are used above the include), clCGameDK (its copies take void * where the headers take HSD_JObj * and other types), RsContinueTaskBT, JyugemuReverseFlag, Sci2Card.cpp, CarBodyDamage, clNormal3D, GameMode_TitleSelect (no single name builds and matches), LapBanner.c's __assert (the host build needs it). Lane 3, 12-24 20:40Z (data_header survey then 18 names in 10 owners): new include/game/clFlowItem.h (g_flowCardFader) in 11 users, new include/sysdolphin/baselib/random.h (HSD_RandSeedPtr) in 2, ThinkBoxCreate.h (g_pathSystem) in clEnemyThink/clEnemyRunInterface, clMnSetting.h in RsContinue00; clMnCardT00/T02 and RsContinueTaskBT keep their own g_countdownFrames/g_mnProceedButtons (other types or a clashing local type). |
| Marked fakematches | 63 comments in 48 files (12-25 11:40Z; 140 in 76 on 12-23) | see "Fakematch marks" below |
| Units reordered after compiling | text 0 (clCSSceneAttract was the last, 12-25 17:35Z); extab 0; data 0 since 12-27 (clEzMenu and clMnPopup were the last) | `-sym on` plus headers replaced most text orders (`docs/matching_rules.md` 12-02 line) |
| Units with a declared extab order | 0 since 12-25 (KartMovement, clCSSceneAttract and car.cpp were the last three) | done |
| Code-generation pragmas | 13 in src/game by restoration.py (12-25 11:40Z), 48 in 37 files over all sources with inlining pragmas (`left`); 41 in 32 on 12-23 | the unmarked 13 are file settings (BootDispatcher, clRecDisp, CollisionFile, ItemSelectAllowed, clCSOrgKartModel) or in parked units (Sci2Card, CardCreate_Page) plus Backup, CardSaveData_Parser and clCab. Units still built `-inline noauto`: 2 (12-25 19:20Z: clMnPopup, cLNormal3DWrap), see docs/thread_tips.md "Leaving `-inline noauto`" |
| Units still NonMatching | 0 | |

Fakematch marks on 12-25 00:45Z, counted as Pages counts them (`tools/restoration.py`): 105 comments in 63 files. Split for the retry after 12-24's shared inlines, members and declaration types: lane 2 takes the card / card2 / Item / Sprite files and the ones its own changes touched (Sprite.cpp, clPlaneHitManager, ItemAliasSprite, NebanebaOilItem, TireSprite, ItemViewer, DrawEffectKartFx, CardSave_Tick_CaptureAndStart, CardSaveData_Parser, CarBodyDamage, card2, Sci2CardRW, Sci2Card.h, clMiyoshiCardCreate, TaPassword, bitpack.c, Backup, clMrrDisp2, clCGameRB, clEnemyThinkBox, clEzNamCam2); the fable thread the rest. Guessed stand-ins (StrippedHeaderFunction.h, csSceneCoinMilage, CardCreate_Page) stay marked. First retry on lane 2's side (12-25 00:55Z): the natural form written in the mark still differs for ItemAliasSprite::Draw (DrawPrimarySprite(this)), clEzNamCam2 (both coordinates straight from the table; UiSE_TimeVoice(self->timer)) and NebanebaOilItem (`sub->child = 0; j = 0;`), with today's member calls and declaration types in place. The others on this side are register or block-shape marks inside vector, copy or card-record code that the 12-24 changes did not reach (CarBodyDamage, clMrrDisp2 RivalVector, Sci2Card / CardSave record copies, TaPassword, clMiyoshiCardCreate, card2), and Sprite.cpp and Backup.cpp are pragma marks (fable thread). Second pass (01:30Z), per function with a scorer that compiles the unit and diffs one function against the target asm: clPlaneHitManager::Raycast X bound natural 18 lines, 12 after a hill climb over the float declaration order (firstX / minX trade f2 and f0; written in the mark); TireSprite_Draw indexed loop 24 to 54 lines over six spellings of the two texture sums (in the mark). DrawEffectKartFx Chain_UpdateChildren, clCGameRB's two RR_FindNearest copies and speed read, clEnemyThinkBox and clEzNamCam2 311 are instruction-order or saved-register marks whose 12-24 notes already list the forms tried; nothing from 12-24 (members, declaration types, shared inlines) reaches the code under them.

### Fakematch marks (140, 2026-12-23)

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

## Low-range prototypes and data externs left (lane 1, 12-25 15:10Z)

12-27 01:00Z: 495 prototypes and 41 data externs left in game_lo, every one
with a reason. `python3 -I tools/recheck_reasons.py --range 80000000-800D0000`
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

## mkgp2-pc patches made unnecessary from here (lane 3, 12-24)

Checked against mkgp2-pc main 231c321c0 (44 files in `port/patches/`). The
source here was changed so that MWCC output stays byte-identical and the
port's clang accepts it as is. Done: mkgp2-pc main c7e7e799e (12-26 sync, 42
patches) has none of the five patches below any more.

| Patch | Change here |
|---|---|
| src/game/clCGameYI.cpp | `include/game/car.h` declares CarObject_Init in the constructor's order (floats third to fifth); the call follows. Same code under MWCC: floats go in their own registers. |
| src/game/clEnemyThinkBox.cpp | GroupBonusRule_GetRadius takes the rule index (`int`) and is passed it (`mode` / `setting`, already in r3). |
| src/game/DrawEffectCoinFx.c | SoundMgr_PlaySE_WithChannel: the `#ifdef __MWERKS__` by-value / by-address pair of ItemObject_GreenShell.c (docs/notes/port_abi.md). |
| src/game/Item_HigeMissile.c | the existing `SoundMgr_PlaySE_Positional_ByAddress` block moved to the unit's first declaration. |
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

## Units that need another compiler version (12-23)

One game unit matches only with a compiler other than the game's GC/2.6:
PlayerData_AllCupsCleared3rd.cpp (GC/1.2.5n). What was tried:
docs/thread_tips.md "Unit settings the dropped weak copies give away".
It carries no fakematch mark; a natural form under GC/2.6 is open work.

## Zero data still linked from auto objects (2026-12-18, count 12-23)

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
Also done 12-22: PathManager, PathCursor, TornadoEffect, LObjList,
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
- clEzNamCam2 .sbss 0x806D1960 (g_namCamLoadDelay, guard byte at +4): a
  function-local static with a run-time initialiser, but both a plain
  `static int` (no guard) and a static object with a constructor (guard
  emitted first, before the value) give another layout (12-23).
Done for text 0x801D0000 and up (lane 2, 12-18): clMnSetting, clMnLabel,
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
- clEzNamCam2's delay and guard (0x806D1960): looks like a function-local
  static, but the initializer is 0 (a static init needs no guard); the
  unit is GC/1.3.2.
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

## Units that may once have been one file (lane 2, 12-24 13:20Z)

Below 0x801D0000 and the card units; from `tools/tu_audit.py` (MERGE),
docs/notes/autodata_users.md and units with no data of their own. Strongest
first. Who takes which: card and menu units lane 2, item units fable thread.

| # | Units (text order, adjacent) | Evidence | State |
|---|---|---|---|
| 1 | clRsCard.cpp + CardPrintFlow.cpp | `clRsCardT1` split across both; `.rodata`/`.data` cut at 4-byte boundaries | done 12-27 (fable thread): one file, clRsCard.cpp, `-inline deferred,noauto -sym on`, functions last address first; docs/thread_tips.md, "clRsCard.cpp and CardPrintFlow.cpp joined" |
| 2 | clMnCardT0 + clMnCardT00 + clMnCardT01 (0x801F9F04..0x801FC614) | autodata rodata_803BFF40 read by all three | lane 2 12-24: not one file. Each class has its own file name and its own -inline / exceptions flags, and the table is not theirs: it starts 8-aligned after MnCardSys's .rodata, so it opens the .rodata of the next unit in text order, UISeHelpers.c, which now defines g_cardMenuTimeouts and g_cardMenuRetryTimeouts (autodata file removed) |
| 4 | Sci2Card_PollAndAdvanceState .. Sci2Card_PrintReceipt (20 units, 0x80091FD4..0x80094D80) + Sci2CardRW | they carry whole copies of each other's functions (Sci2Card_PrintReceipt_StartFlow / PollState, card_eject_init, card_rw_kick_state_machine ...), which only automatic inlining inside one file makes | done 12-27 (fable thread): one C++ file, `Sci2CardRW.cpp`, `-inline deferred,auto`, functions last address first. How it was found and what to look for elsewhere: docs/thread_tips.md, "Copies of real functions mean one file" |
| 5 | CardPrinterChecker_States .. CardPrinterChecker_Draw (6 units, 0x8008F074..0x8008FA2C) | StartCleaning reads States' state constants; three of the six have no data; the state constants are C++ pointers to members, so the file was probably C++ | lane 2, tried 12-24 with tools/join_units.py (States' `-str reuse,readonly` is `-rostr`): every function keeps its size, but .text grows by 0x40 (the static CardPrinterChecker_DrawTitle, 0x70, is still emitted) and extab by 0x20 (the extab keys of the joined units were not moved yet); not landed. 12-24 13:57Z: CardPrinterChecker_Draw.cpp is a file of its own: its .sdata2 repeats the int-to-float constant 0x43300000_80000000 that States' .sdata2 already holds, and one file pools it once. The other five (States, IsRunning_Thunk, IsSuccess, StartCleaning, InitStateVector) join as C with a `#pragma cplusplus on` block and main.dol stays the same (with `--cpp` the CardPrinterStatePtr copies change), but they are C stand-ins for C++ (PMF_CALL, `__dt__10PrintStateFv` and `__ct__10PrintStateFv` written as C functions, `__ptmf_null`), so the join would not be the original file either; not landed. The real merge is a C++ rewrite with a PrintState class and pointers to members. Landed 12-24 (lane 2): the five are one C++ file, src/game/PrintState.cpp (class in include/game/types/PrintState.h), built `-Cpp_exceptions on -rostr -inline deferred` and written ctor first (deferred emits in reverse, which gives the target's text and the .data order of the five state constants). The constants are the compiler's own pointer-to-member constants, one per assignment: the error path is an inline Fail() shared by the three waiting states, so it makes one constant where the C had three stores of g_printerCheckerStates. The title drawing is a plain global function the linker drops (DrawTitle). clCardPrinterChecker calls the methods. No marks were left on these units. CardPrinterChecker_Draw.cpp stays its own file: none of its functions takes a PrintState (they draw text and status labels) |
| 6 | CardSaveData_Parser + Items + CardData_InitDefaults (0x8008FA2C..0x80090FF0) | Items reads Parser's .rodata tables (g_cardSlotItems, g_ownedItemAliasRows) and has no data | landed 12-24 (lane 2): one file, CardSaveData_Parser.cpp. Items uses the header's tables (g_ownedItemAliasRows read as AliasRow rows), CardData_InitDefaults drops its BootDispatcher.h include (isJapanese is unsigned in this file) |
| 7 | PlayerData_FromLegacyCard + PlayerDataCard + PlayerData_AllCupsCleared3rd + card2 | one .sdata2 run for all four (section "Card units") | blocked: AllCupsCleared3rd is GC/1.2.5n |
| 8 | ItemHitRegistry.c + Item.c | g_itemHitKinds (.rodata) read by both | done 12-24: ItemHitRegistry.c is the head of Item.c |
| 9 | Item units 0x800E8818..0x8010BEE0 (34) | tu_audit M1: 25 .rodata objects (sHeldOffset ...) | not one file (fable thread, 12-24): each of the 34 repeats .sdata2 values of its neighbour, which one file would pool once; the tables come from a header |
| 10 | BananaTriple, HeartCompoundItem, Item_KannsyakuDama, Item_SuperStar, Item_PumpShot, Item_Tick_EiyoDrink, Item_Tick_MameDrink, ResourceTable_GetFlagsByte | autodata sdata_806CF3C0 | done 12-24 without a merge: every object has one reader, each unit defines its own |
| 11 | FlowCardCheck.cpp + FlowCardCheck_hooks.cpp (0x80232884..0x802379F8) | the four empty clFlowCCInterface hooks follow FlowCardCheck's text and have no data | done 12-27 (fable thread): they are inline bodies in the class (`virtual void SlideIn() {}`), so they come after the weak destructor like it, in a section of their own |
| 12 | Sci2Card.cpp + Sci2Card_SendCmds, card_send_track_data, Sci2Card_GetResponsePayload, Sci2Card_ForceFail, card_eject, Sci2Card_Status (.c, 0x8007660C..0x80077B..) | six data-less C units after the Sci2Card class file, all on the Sci2Card record | lane 2 12-24 14:02Z: the C units also match with Sci2Card.cpp's `-inline noauto`, and joined into Sci2Card.cpp (one prototype each for Sci2Card_BuildPacket, AllocArray, memcpy, memset) they compile, but six functions change: the status tests compare the m_status bytes with character literals and get `cmpwi` in C++ where C gives `cmplwi` (Sci2Card_IsStatusOk02, IsStatusOkNonTerm, IsStatus1OneTwoThree), and card_eject, SendCmdSpace and SendCmdRetry test `BuildPacket(...) & 0xFF` through an `unsigned int` prototype that C++ cannot keep next to the definition's `unsigned char`. Not landed; the C units are C stand-ins for Sci2Card methods, so the real merge is a C++ rewrite. Landed 12-24 (lane 2): the six are Sci2Card methods in Sci2Card.cpp (evidence: each takes the record as its first argument, and every sender ends with the same three stores and memset that the header's ClearRx already is, written out by hand: one inline StartCommand). BuildPacket and Tick are methods too (BuildPacket's first argument was the unused record). The status tests compare with integer values: C++ character literals are `char` and give `cmpwi`. BuildPacket returns unsigned char, which gives the C units' `& 0xFF` test without the unsigned int prototype. The file needs `-use_lmw_stmw on` (no change for the old Sci2Card.cpp functions: none saves more than four registers). No marks were added; Tick's register fakematch (hand) stays as it was. Shutdown and the two singleton getters stay `extern "C"` free functions: they take no record and nothing shows whether they were static members |
| 13 | AI_GetHitCooldown.c + PathRule.c + clEnemyParam.cpp (0x801DC888..0x801DE7B0) | their two table counts lie between clEnemyParam's ten in .sdata; no data of their own | done 12-24: one file, clEnemyParam.cpp |
| 14 | clAdjustmentDraw.cpp (was LampTester.cpp) + clAdjustment.cpp (+ clButtonLamp.cpp) (0x801DAA84..0x801DAF38) | tu_audit M5: g_adjustPatternRes (.rodata) read by LampTester and clAdjustment, the two lamp status bytes (.sdata2) by clButtonLamp | lane 3 12-24 14:40Z: not one file. Joined, the .sdata2 packs the two status bytes right after LampTester's three floats (0xC), where the target has them at +0x10 after the 8-aligned end of LampTester's block; all three joined also put clAdjustment's RTTI name after clButtonLamp's two log strings in .rodata, where the target has it before. g_adjustPatternRes and the status bytes are globals another file declares `extern` |
| 15 | clFlowItem.cpp + ItemSelectChoiceInit.cpp (tu_audit M10 above 0x801D0000) | g_itemGridIds read by both; the second unit is RefillChoice's constructor with no data | done 12-24: one file, clFlowItem.cpp (the constructor is its first definition) |
| 16 | clEnemyParam.cpp + EnemyParamAux.c (tu_audit M9 above 0x801D0000) | the getter returns clEnemyParam's kAIKartSpeedScales | not one file (fable thread, 12-24): .sbss has a four-byte hole between g_tableVariant (0x806D18B8) and g_enemyParamAux (0x806D18C0), the first unit's end padding |
| 17 | clCSPartsPlayDemo.cpp + clCSScenePlayDemo.cpp (0x801634C4..0x8016504C) | two RTTI names of the first sit in the second's .rodata, ahead of its code strings, while the second's own close it | done 12-27 (fable thread): one file, clCSScenePlayDemo.cpp, all of it reversed under `-inline deferred`; docs/thread_tips.md, "Which class writes its names first" |

Done on 12-24 without a merge (the data's owner was clear): rodata_803BFF40 to UISeHelpers.c, sdata_806CF0D0
to Sci2CardRW.cpp, data_803FE8D8 to
CardPrinterChecker_States.c (now src/game/PrintState.cpp).

## C units that may be class methods (lane 2, 12-24 18:20Z)

Found by scanning the 191 .c units under src/game for definitions whose
first argument is a pointer to a class (a type with a constructor,
destructor or vtable in symbols.txt, or a header with C++ methods), then
reading each hit. No .c unit holds a pointer to member. Left out on
purpose: KartAudioChannel.c and miyazakishare.cpp (docs/thread_tips.md, "Stay
C"), the Sci2Card units (section above). Owner = the thread that takes the
row; tell the board or the thread before taking another lane's row.

| # | Unit | Evidence | Owner / state |
|---|---|---|---|
| 1 | TornadoEffect.c (0x80056CB0..0x80058DE8) | holds the C++ constructor `__ct__13TornadoEffectFUcP10KartDriverffiUcf` in a `#pragma cplusplus on` block; 25 C functions take TornadoEffect * (TornadoEffect_Tick, _SetSteer, _ApplyItemVisual_*, ...) | stays C (lane 2, 12-24): ApplyItemVisual_Primary is called without a prototype with two arguments (the inlined compact step at 0x80058884: nothing in r5) and with three (Compact and Secondary: `eq` computed into r5 right before the call), and the C++ units call it with two. Only C allows one function to be called both ways, and a member cannot be; so the item-visual functions were C. The constructor block stays as it is |
| 2 | Terrain_FlagsToTypeId.c, first function RaceContextSlot_Init (0x800A51C4) | RaceContext.cpp, the unit right before it, calls it as `__ct__15RaceContextSlotFv` (json rename); so it is RaceContextSlot's constructor and maybe RaceContext.cpp's last function | done 12-24 (lane 2): the constructor is the last function of RaceContext.cpp, after the destructor; the split moved |
| 3 | ShadowBillboard.c: PlayCamera_Dtor, PlayCamera_Init, Camera_RotateByYaw | PlayCamera_Dtor has the deleting destructor's shape (`short flags`, tests `this`) | done 12-24 (lane 2): RotateByYaw and the destructor are clPlayCamera members before the constructor; the destructor is the implicit one (its PCMtxBuf member frees the buffer) |
| 4 | Scene3D.c: the CObj_* functions of its C region (11 take clCamera *) | the same file defines clCamera's constructor, destructor, Ready, DebugFlush and Render | done 12-24 (lane 2): clCamera members in the same place |
| 5 | kartmove/KartMovement_SetReverse.c | one setter on KartMovement, the unit right before KartMovement.cpp | done 12-24 (lane 2): KartMovement::SetReverse, the first function of KartMovement.cpp |
| 6 | ItemUseStats.c (10 functions on ItemUseStats) | a header type with C++ parts; follows KartItem.cpp | done 12-24 (lane 2): methods at the end of KartItem.cpp (its .data continued KartItem.cpp's, four-byte aligned) |
| 7 | Terrain.c (5 functions on TerrainStepper) | a header type with C++ parts | stays C (lane 2, 12-24): as TerrainStepper methods four of the five match, but WallEdgeTest's `seg = emptyWallSegment` (four floats) is copied with lwz/stw in the target, which is C; C++ copies the struct with lfs/stfs. A method cannot be C, so these were C functions that the C++ raycast (and the stepper's inline constructor) call |
| 8 | Item.c: KartDriver_GrantItemIfBounded, KartDriver_CancelItem (+2 on KartDriver) | KartDriver is a class (ctor/dtor in symbols.txt); weaker: a free function can take a class too | stays (lane 2, 12-24): all four test the kart pointer for null before anything else (FinalLapCoinJump_CheckActiveForObject twice), the shape of a wrapper that callers use on possibly-null drivers (ItemTracker_GetTargetKart results), not of a member |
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
| PathManager (PathManager.cpp) | 6 Path_* / PathManager_* | 12-24 (lane 2): LookupMaxProgressOffset, GetEntry (was PathManager_GetEntrySubStruct), RefreshFinishPositions, CompareKartProgress and ResetCursorForKart are members in types/PathManager.h, called as members from 7 C++ units; CalcSoundDirection.c and lane 1's clEnemyThink / clEnemyRunInterface still call the C names, which the symbols keep. Stay: Path_LookupCheckpointOffset and PathManager_UpdateAll need the callers' prototypes |
| clCamera (CObjLineBuffer.cpp) | CObj_SetMode, CObj_GetLineBufferPtr | 12-24 (lane 2): SetMode is a member, called from 11 units; the unit has no extab, so configure.py runs the rename step for it the way it does for triforce/jvsio, and the member has to follow IsDisplayModeEnabled and precede CObj_GetLineBufferPtr. CObj_GetLineBufferPtr stays: it needs the callers' prototype |
| PlayerData (PlayerData*.cpp, CoinMilage.cpp) | about 12 | stay: see thread_tips "Free functions left as they are" (GetStreak, HasReachedRound) |
| clNormal3D (clNormal3D.cpp) | 28 Object_* / JObj_* / clNormal3D_* | done 12-27 (fable): 27 members; ObjectTree_BlendOrCopy stays extern "C" (function order, docs/thread_tips.md) |
| clEnemyThink, clEnemyRunInterface | 24 AI_*, 11 | clEnemyThink done 12-27 (fable): 23 members; clEnemyRunInterface done the same day: 11 members, EnemyRun_GetWaypointIndex (a second copy) stays |
| clPlaneHitManager (clPlaneHitManager.cpp) | SpecialFaceMesh_Raycast, SpecialFace_RaycastSegment (+ AddFace, RaycastThunk, _Create) | done 12-24 (lane 2): Raycast and SpecialFaceNative::RaycastSegment are members; RaycastThunk is the C wrapper that calls the member, so it and AddFace / _Create stay C (their callers, clRom, clKPTrap, CarBodyDamage and Terrain.c, are built without the MSL C++ headers the class needs) |
| TextManager (TextRenderer_Draw.cpp) | 9 TexMgr_* setters | done 12-24 (lane 2): SetPos, SetPosZ, SetScale, SetAngle, SetAlign, SetMode, SetTexture, SetTextureW (its format is `const void *`: callers pass SJIS strings and the UTF-16 player name alike) and ApplyAlign are members; 29 units and 8 headers call them. Left on the C names: PCBCheck.c and clFlowKart.cpp (C), csSceneCoinMilage (TextSprite view, see below), clMnYesNoWindow, clCSSceneAttract, ChoicePanelInline.h (fable thread) and anon_8021BC44Types.h (fails to build as members). TexMgr_Apply as a member `Apply()` makes TextRenderer_Draw.cpp emit a weak ResCtrl destructor that the target does not have, so it stays a C function (12-28: as members, Apply and TextDraw_ReleaseLargeGlyphs / _ReleaseNormalGlyphs swap the registers of the counter and `this` in all 28 loop forms tried, inline accessors and a local copy of `this` included; only a `void *` parameter converted to a local gives the target's order), like TexMgr_Init (the inline constructor calls it with `this`). |
| clMapAnimManager (MapAnim.cpp) | 6 TaskBucket_* / MapAnim_* | done 12-24 (lane 2): members (LoadCupGroup, LoadGroup, AddInstances, UpdateGroup, DrawGroup, SeekMapAnims); clDNStartDino's `Load(..., const void *)` view is gone, and DinoMotionFile was the same struct as TrackGroup (types/TrackGroup.h) |
| StrPcb (StrPcbDevice.cpp) | 30 StrPcb_* in an `extern "C"` block | done 12-27 (fable): 30 members; class in types/StrPcb.h |
| KartDriver (KartItem.cpp 53, RaceVoice.cpp 10, KartVariantBindings, clEnemyFace) | item handlers, voice cues | KartItem.cpp done 12-27 (fable): members. RaceVoice.cpp checked 12-28 (lane 2): stays free functions. The eight cue functions first return 0 while g_voiceSystemInitDone is clear, then test the kart for null, and write the voice system's g_raceEntryArray, not the kart; KartDistanceAhead / Behind measure one kart from another's root matrix for the voice's cone tests and are declared among the voice functions. KartVariantBindings and clEnemyFace open |
| clFlowCourse (flow_course.cpp) | CourseSel_SetCourse | done 12-24 (lane 2): member SetCourse (uncalled) |
| CreditHud (CreditHud.cpp) | CreditHud_Draw | done 12-24 (lane 2): member Draw beside Update; callers call the members |
| KartInfoPanel, SwitchList | ItemInfoPanel_SetItem, DistanceSwitchList_Update | done 12-24 (lane 2): members (each sits among its class's own methods) |
| clCSAnim (csAnim_Reset.cpp) | CSAnim_Reset | done 12-27 (fable thread): clCSAnim::Reset, in csAnim.cpp. With `-inline deferred,auto` and the functions in reverse order it is the first definition, so its own copy is generated last while every caller still inlines it; the two flag constants then enter the pool in the image's order by themselves |
| ItemSelect (ItemSelect.cpp) | ItemSelect_DrawUIHelperIfActive, ItemBox_ProcessPickup | done 12-24 (lane 2): members |
| SpriteAnimHandle (SpriteAnimHandle.cpp) | SpriteAnimParamBlock_SetAnimParamCached, SpriteAnimHandle_Flush | done 12-24 (lane 2): SetAnimParamCached is a member (98 calls in 7 units). Flush done 12-27 (lane 3): SpriteAnimHandle::Flush is an ordinary member defined where the strong copy is; the destructor behind it expands it, the header's inline copy and the C prototype header are gone, and the three callers in other units call `->Flush()` (the symbol keeps the name SpriteAnimHandle_Flush through tools/extab_user_renames.json). Reload, defined in front of it, still expands the unit's own static inline copy, since the unit is not deferred |
| clCGameKP (clCGameKP.cpp) | clCGameKP_DrawRace, CGameCoin_InitFields | done 12-24 (lane 2): members |
| LObjList (LObjList.cpp) | LObjList_ApplyForCObj | done 12-24 (lane 2): member; clCSSceneAttract and clFlowKart.cpp still call the C name |
| clRom (clRom.cpp) | Archive_GetCurrent | done 12-24 (lane 2): member GetCurrent; Scene3D.c and clMiyazaki.cpp keep the C name |
| clHidaka_test02 (DbgMenu.cpp) | 3 DbgScene03_TplTest_* | done 12-24 (lane 2): members |
| C7ItemOwners (ItemStateGuard.cpp, CarBodyDamage.cpp) | ItemStateGuard_IsActive, _PruneIfDeadAndReport; 4 ItemEffect* in CarBodyDamage | done 12-24 (lane 2) for the two guards, and ItemStateGuard.cpp is the start of CarBodyDamage.cpp (the class's file, in address order, matched as one unit); the four effects wait for car.cpp's float * / void * views to go. Tried 12-24 23:50Z (lane 2): KartMovement::orientation as Matrix44 (its type in kartmove/carobject_private.h; car.cpp, car_clCollPlayer.inc and KartMovement.cpp then write .m[r][c] / .v, and the three calls pass &movement->orientation) compiles to the same code in every unit, but car.cpp's .rodata puts the RTTI names clCarObject and clItemBoxResponder later and its .data shifts, so main.dol changes; reverted. ItemEffectDamp_TryArm also gets one argument fewer from car.cpp than the definition takes |
| clTimerDisp (TimerDisp.cpp) | clTimerDisp_Draw, clTimerDisp_SetTime | done 12-24 (lane 1): the definitions were already members under C names (json); the 18 calls in 11 files call the members now |
| Sprite (sprite/Sprite.cpp) | 17 SpriteAnim_* / Sprite_* | done 12-24 (lane 2): members of Sprite (list in docs/notes/function_renames.md), 46 units and 7 headers call them; the constructors call `Load()` so it is still inlined into them as in the target (calling the C name instead leaves it out of line and the constructors shrink and the .text comes out 0x25C short). Left: clFlowKart.cpp (C), clCSSceneAttract, ChoicePanelInline.h (fable thread). The SpriteAnim_SampleTree / DrawFrames helpers and SprSlot_* / SpriteAnimData_* stay free functions (no Sprite argument, or static helpers). |
| others (SpriteHandle ResCtrl, CarBodyDamage C7ItemOwners, clCSSceneAttract SceneCache_*, DbgMenu, clEnemyThinkBox, single functions) | 1 to 4 each | thread_tips reasons for most; clCSSceneAttract is avoided |

## Card, PlayerData and Item sources: unnamed members and literal ids (lane 2, 12-25 00:10Z)

Counted before starting, over include/game{,/types}/{PlayerData,*Card*,Item*,Sci2*}*.h and the
146 src/game files named *Item*, *Card*, *card*, PlayerData*, Sci2*, CoinMilage*, clFlowCard* (plus KartItem.cpp, car.cpp for ids):

| What | Count | Notes |
|---|---|---|
| `unk_` / `field_` members | 0 in the headers; 2 uses in src (Item_PumpShot.c `sub->unk_01C`, KartItem.cpp `unk230`) | both are written once and never read (LauncherItemWork::unk_01C = 0 at init, KartDriver::unk230 = 1 at Init), so they stay unnamed; the two comments in ItemAliasSprite.cpp name a field, not a member |
| `pad` members | 41 (33 after the removals below) | most are alignment tails after a char (`pad1D[3]`); the ones that may hold data: ItemEffectBusPrivate.h pad0C, ItemModelTables.h pad10, ItemSelect.h pad_68 / pad_74, ItemSelectRefillPrivate.h pad00[0xc0], ItemObject.h pad_00[0x20] / pad_080 / pad_0E8. 12-25 (lane 2): ItemSelectView.h and ItemUseVoiceItem.h had no user left (clGameBattle included the first and read nothing from it) and are gone; ItemSelect.h pad_68 / pad_74 are only zeroed by the constructor, so they stay unnamed |
| literal ids compared with an id field that GameIds.h has constants for (character, cup, item id, game mode) | 20 sites; 10 have a constant (CHARA_COUNT x6, CHARA_MAMETCH, ITEM_DASH_KINOKO, ITEM_BLOCK_L / _M, ITEM_TRIPLE_TERESA) | the others are loop bounds (cup < 8) or flags |
| literal state / mode / phase comparisons (`!= 0` left out) | 481, plus 2122 `case N:` | per-class state machines; GameIds.h has no enum for them, so a new one only where the meaning of each value is checked |
| lane 3's list, second half (file names from clG on, 12-25 00:50Z) | 5 cup / character literals named (CourseTables, CourseEnvironment, PathData, RoundResult, clMrrDisp2) | left: clGame.cpp cup >= 17 / chara >= 15 (lane 1's file; 15 is no CHARA_ value), clCGame.cpp course >= 9 (lane 1). Placeholder members in that half: HSD_MObj x23 (SetMObjFlag writes it for the adjust-colour class only, the reader is in sysdolphin), ClStream x68 and TornadoEffect x14 (only cleared; x14 is tested by SpawnHitEffect but nothing sets it), KartPreviewObj unkD8 (written only). 12-28 (lane 2): HSD_MObj x23 is adjustAlpha (the alpha of AdjustColorMObj's TEV constant, ext.color[3] in MObjView; SetMObjFlag is MObj_SetAdjustColorAlpha), ClStream x68 is unused68 |

## Card units: pool order and the PlayerData file (lane 2, 12-23)

Tried on 12-23 evening; none landed. No stand-in functions or pragmas were
used to force an order.

- **PlayerData is one file.** PlayerData_FromLegacyCard.cpp (0x801D4118),
  PlayerDataCard.cpp, PlayerData_AllCupsCleared3rd.cpp and card2.cpp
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
- **CardTaskManager_RenderOverlay strings**: "Device Check" and
  "MK2100-1-NA-MPR0-A36" stand before the nsWakeup checkers' debug
  strings, but MWCC emits literals after every named .rodata object, so
  they become literals only if the checkers' strings do too. All of those
  are used only by the nsWakeup headers this unit includes, but two of the
  objects (`..._rodata_80312E40`, `..._rodata_80312E9C`) hold three
  strings each that no code reads (dropped code), so they stay data, and
  with them the two strings in front.
  Checked 12-28 (lane 2): both are literals now
  (CardTaskManager_RenderOverlay.cpp, beside the per-check lines of the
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
  g_nokoNokoCoinTables mixes step tables with plain int arrays (YI), so its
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
  few (Sci2Card_IsStatus1Zero `int *` vs `Sci2Card *`, ShellPile_Spawn
  TaruState vs ItemWorkCommon, Tween_GetValue, TEXLoadPalette_Retry).
  SpriteGroup_CreateOrInit's was fixed on 12-23.
  Checked 12-28 (lane 2): proto_mismatch.py lists 12, all the same type
  spelled two ways (MathLib.h's `float (*)[4]` against the definitions'
  Mtx / Mtx44, CardSaveData_Parser.h's `unsigned char` against `u8`).

## Fakematch marks, count by kind (lane 1, 12-23 21:40Z)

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

## Order tables and hand-written order left (lane 1, 12-24 00:10Z)

Every unit whose layout still comes from a declaration rather than the
compiler. Method for all of them: read the target's extab (generation order)
next to its text order; under `-sym on` each file gets its own .text in the
order its first function was generated (thread_tips "car.cpp under -sym on").

None left since 12-28.

## Pool order above 0x801D0000 (lane 1, 12-23; checked 12-27, lane 3)

Landed: clMnPopup, clFlowBtPlease, KartInfoPanel, clTPLLoad, clMnBackTask,
MapAnim, and since 12-23 clMnCardT01, clFlowEntryBT, RsContinue00,
MnCardRenew, CardPrintFlow, clEnemyRunInterface and MnCardSys (each has its
own .sdata2 in splits.txt now; see docs/notes/function_renames.md and
thread_tips "A unit that reads its strings off another unit's first object
is the tail of that file"). Left as autodata:

- **clEzNamCam2** (sdata2_806DA570): as literals, `(int)lbl` folds at
  compile time and the stack frame changes; named kNamCamNamePos/
  kNamCamModePos objects and literals in NamCamCountTask.h did not help.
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

## unk members left in include/game (lanes 1 and 3, 12-23; checked 12-27, unchanged)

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

## Local structs that copy a shared type (lane 2, 12-23)

`python3 -I tools/partial_views.py --md` lists structs defined inside a .c/.cpp whose
named members sit at the offsets and sizes of a type in include/game. Count on 12-23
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

## Object rewrites after the compiler (lane 2, 12-28)

Every step that changes a compiled object before the link, found in
configure.py, tools/project.py and the tools they call. Measured 12-28 with a
clean build where each step logged what it changed in every object, then two
more clean builds with a step switched off.

| Step (tool) | What it changes | Objects | Needed for main.dol? | Proper fix | State |
|---|---|---|---|---|---|
| postprocess_sdata2, "export" | an `@N` literal in `.sdata2` gets the target's name and global binding | 117 (MSL math, most item units, BlockItem, CalcSoundDirection, ...), 1245 literals | no: a clean build with exports switched off gives the same main.dol (no other object reads one of these names) | none for main.dol; the names only line up objdiff's data symbols | leave, or move the naming into the report step |
| postprocess_sdata2, "import" | an `@N` literal becomes an undefined reference to another unit's pool entry | DrawEffectKartFx 129, cobj.c 13, clEzNamCam2 9 (clDNStartDino 4 until 12-28) | yes | the literals in the unit that reads them, in the target's order | DrawEffectKartFx: needs a function the link dropped (lane 1, 12-28, not added). clDNStartDino: done 12-28 (lane 2, its floats defined after their readers). cobj.c: cobj.c compiles 0.0f, 1.0f, deg2rad, 0.5, 2.0f, u32 magic, -1.0f, s32 magic, then the rest as the target; the target starts 0.5, 0.0f, 1.0f, u32 magic, s32 magic, deg2rad: a function in front of setupTopHalfCamera that uses 0.5 and both int conversions and that the link dropped (the file already keeps the assert texts of a dropped ref_width setter); needs that function, not added (lane 2, 12-28). clEzNamCam2: the compiler's s32 magic (0x806DA5A0) sits between objects the unit reads by name, and a literal the compiler makes cannot be an object, so the clDNStartDino form does not apply; needs the dropped code of the first pass (autodata table below) |
| postprocess_extab_user, target_names | local `@N` objects and extab entries get the names the split target object uses (`@etb_`/`@eti_`, `lbl_`, `jumptable_`) | 380 extab units, about 24,700 symbols | no: a clean build without this renaming gives the same main.dol (SDK data in the report drops 236,396 to 236,060 bytes) | none for main.dol | leave |
| postprocess_extab_user, tools/extab_user_renames.json | weak function names, `extern:`, `active:` (force_active), local renames | car.cpp 3 (StlList_*), KartMovement.cpp (GroundHeight destructor), MnCardSys.cpp (`@788`, active), MWRTTI.cpp (`@stringBase0`), MWRTTI_bad_cast.cpp (`@11`, `@13` extern), clCSSceneAttract.cpp (G2DNodeDesc_ctor) | yes | per entry: the real template or class, a reader of the object | fable thread trying car, KartMovement, MnCardSys; clCSSceneAttract's entry goes with its 19:52Z push; MWRTTI / MWRTTI_bad_cast: library (autodata table below) |
| mwcc_sjis_ctor_bridge rule (configure.py) | runs postprocess_extab_user on five units without extab | jvsio, JigenBakudanItem, PieItem, Rumble, PlayerData_FromLegacyCard | no: none of them has a json entry left, so only the target_names step runs | drop them from the list once the report does not need the names | leave |
| reorder_extab (from postprocess_extab_user) | puts extabindex in address order; extab in a declared order | every extab unit; tools/extab_order.json declares 0 | extabindex order: MWLD refuses an index out of order | none | done for extab order |
| dtk extab clean --padding | writes the original padding bytes into extab entries | 375 units (232 with bytes, 143 empty) | yes | none: the original's padding is whatever the compiler left there | standard dtk step |
| postprocess_autodata | drops `.comment`, pins 4-byte alignment (align4.txt) | the autodata units: rodata_803F1C9C, sdata2_806D51BC, sdata2_806D52E0, sdata2_806DA570 | yes, while the data has no unit of its own | define the objects in the unit that owns the range | sdata2_806DA080 (PlayerDataCard.cpp) and sdata2_806DB500 (clDNStartDino.cpp) are gone (12-28); the rest: table below |

How it was measured: a wrapper around each postprocess command compared the
object's symbol table and section list before and after the step (local
renames that change nothing for the link are counted apart). The two switch-off
builds were done with copies of the tools under the scratchpad, so nothing in
tools/ changed.

## Data left in src/game/autodata, and why (lane 3, 12-24)

**State 12-25 19:00Z (lane 3), biggest first; checked again 12-27, unchanged.** 10 files, 1,417 bytes, 264
objects. Users are taken from the built objects' undefined symbols.

| autodata | Objects | Bytes | Read by | Range / lane | Why it stays |
|---|---:|---:|---|---|---|
| sdata2_806D51BC + sdata2_806D52E0 | 129 | 544 | DrawEffectKartFx | below 0x80140000, lane 1 | literal order: eight constants sit where no function of the unit numbers them (table below) |
| sdata2_806DB500 | 32 | 140 | clDNStartDino | 0x801D0000 and up, lane 3 | owning it changes Hinoko::Spawn's registers |
| sdata2_806DA570 | 32 | 144 | clEzNamCam2 | lane 3 | the pool was numbered in two passes, and the first one belongs to code that is not in the image (table below) |
| sdata2_806DA080 | 21 | 139 | card2 18, PlayerDataCard 13 | lane 2 | two units read one pool |
| sdata2_806D2380 | 9 | 48 | Terrain | lane 1 | the `const volatile float &` sentinel read needs an object |
| rodata_803F1C9C | 3 | 38 | MWRTTI_bad_cast | library, lane 3 | CW writes "std::bad_cast" before "std::exception"; the target has them the other way round (the unit's comment). Tried 12-27 (lane 3, unit compiled alone with the literal): exception::what inline (adds its own string), `throw()` on every member, ~exception out of line, a non-inline bad_cast constructor defined here, the destructor first: always "std::bad_cast" first. The RTTI records in .sdata already come out exception first, as in the target; only the two names are swapped. 12-28 (fable thread): a mention of `typeid(exception)` anywhere, or ~exception defined last in the file, puts exception first. But the range starts at 0x803F1C9C, which is not on 8 bytes, and no other unit's .rodata starts there: MWRTTI.cpp and this file are one file, and in one file both names come in front of the throw string while the target has the throw string first (tried: inline and in-class members, a helper for the throw, dropped users of either class, `#pragma RTTI` in every place, both orders, deferred or not, every compiler from 1.3 to 3.0a5) |
| rodata_802E9828 | 1 | 16 | Terrain | lane 1 | see Terrain.c |

Named pools still written as `lbl_` objects in their own unit (`restoration.py
left`, "compiler-made data"): 586 in 41 files, every one with a reason next
to it. The biggest: clDNStartDino.cpp 93, resultscene_shared.h 80,
card2.cpp 61, clEzNamCam2.cpp 60 (+ NamCamFlow_private.h 22,
NamCamFlow_missing_private.h 14), Terrain.c 27, clCSSceneAttract 51 (.inc 26
+ .cpp 25), ItemEffectBus.c 25, C7Mtx44Inline.h 19, Scene_8016234CPrivate.h
18, cobj_constants.c 13, BootDispatcher.cpp 13, miyazakishare.cpp 12,
clMnYesNoWindow.cpp 11.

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
| sdata2_806D2380 | Terrain.c | the `const volatile float &` sentinel read needs an object, not a literal |
| sdata2_806D51BC, sdata2_806D52E0 | DrawEffectKartFx | literal order. Tried 12-24 with the two files joined and `OWN_POOL_EXTEND=1`: the compiled pool matches through 0x806D51BB (the owned part), then the target goes on with 2.0, 1.0, 0.1, 3.0, 0.2, 0.05 (first read by DrawEffect_Cb_WheelSpark_Bind4D and the KartItem/KartTrail callbacks) and ours with 15.0, 500.0, -20.0; 2.0 and 3.0 come only at +0x88/+0xC4. Looked at again 12-24 (fable thread): the source already has every constant as a literal, and the compiled pool is the target's with eight entries moved: the target has 2.0, 0.0, 1.0, 0.1, 5.0, 3.0, 0.2, 0.05 right after the initialiser objects and then exactly our order without them. KartFx_MasterTick is the last function of the file and so the first one generated, and it starts with 15.0, 0.0, 500.0, -20.0; no function of the unit reads the eight in that order (2.0 is first read by the 13th function, 3.0 by the 23rd). Small aggregate initialisers are written when parsed and are not shared with literals, so they are not it either. What fits is one or more functions defined after KartFx_MasterTick that are not in the image (thread_tips "A pool constant no function order explains"); their bodies would be a guess Confirmed 12-28 (lane 1): with DrawEffectKartFx's .sdata2 split extended to 0x806D53E0 and both autodata files deleted, one unreferenced function added as the last of the file that stores 2.0f, 0.0f, 1.0f, 0.1f, 5.0f, 3.0f, 0.2f, 0.05f in that order makes main.dol identical (MWLD strips the function, its constants stay). Put first in the file instead, it changes nothing. Not committed: the body is a guess and would be a fakematch mark. |
| sdata2_806DA570 | clEzNamCam2 | the pool was numbered in two passes, and the first belongs to code that is not in the image. Measured 12-24 (fable thread): the `(int)lbl` reads no longer block it (four `float` locals with the literal values keep the run-time conversion and give the same code), and `OWN_POOL_RUN=0x806DA570 python3 -I tools/own_pool.py game/clEzNamCam2.cpp` writes every label as a literal (the unit's object also reads 0x806DA84C..0x806DA85C, so the run has to be named). The compiled pool then follows the functions from the last to the first, as `-inline deferred` does: capture rectangle, 640, 480, 320, 240, 1.0, 0.0, 160, 0.25, 1.1, ... The target has, behind the two position pairs: 640, 480, 320, 240, 1.0 (read by Update), 160 (DrawPrompt), 144 (DrawLabels), 0.0, the int conversion constant (only NamCamImage::Draw, the unit's first function), 0.75 (DrawLabels, which reads it before 144), the string and 1.25 (constructor); then a second pass in the same last-to-first order with what is left: capture rectangle (Update), 0.25, 1.1, 108, 180, 532 (TickCountdown), 0.85, 1.5 (clEzNamCamCount::Update), 16, 12, 305, 140, 0.8, 1.0667, 120 (NamCamImage::Draw). Strings, named `const float`, function-local `static const float` and the conversion constant are all numbered when code is generated (measured), and literal arguments of inline setters are numbered with their caller, so the first pass is functions generated ahead of clEzNamCam2::Update: defined behind it in the file and removed by the linker (my reading: an earlier version of the screen, clEzNamCam2 being the second). Only guessed stand-ins would reproduce it; not written. Second look 12-24 16:35Z (fable thread, `OWN_POOL_KEEP=1` leaves the literal form to look at): the unit's .text is in the reverse of the source order, so the numbering order is the address order (clEzNamCam2::Draw, Update, DrawPrompt, TickCountdown, DrawLabels, ..., the constructor, then the header sections with clEzNamCamCount::Update and NamCamImage::Draw). Read as one pass in that order the target differs from our pool in four places only: Update does not number the capture rectangle or 0.0 (it reads both), TickCountdown numbers nothing (it reads 0.0 four times, 0.25, 1.1, 108, 180, 532), 0.0 and the conversion constant come between DrawLabels' 144 and its 0.75, and the capture rectangle and TickCountdown's five values come behind the constructor's 1.25, where only ~clNamcamMenuInterface and functions the linker dropped are generated. The tail (0.85, 1.5, then NamCamImage::Draw's seven) is ordinary. Tried, each with the pool printed: the capture helper as an ordinary function defined in front of the constructor (Update still expands it, same size, and numbers the rectangle first); the helper in a header of its own (no change); integer zeros in the GXInitTexObjLOD call (folded at parse, no change); dead `(float)player` code between the two DrawLabels calls (leaves nothing); the rectangle as function-local `static const float` (folded, Update 0x40 shorter). 640, 480, 320, 240, 1.0 stand together in eight units' pools (the full-screen sprite calls), so that group is not special to this unit Third look (12-24 16:15Z): the capture rectangle as named constants. `static const float` is folded to ints and leaves the pool; `extern const float` defined before the helper keeps only 100.75, at the pool front; declared before and defined after the functions keeps all four at the pool front and makes Update 0x40 longer (run-time conversion). None puts them after the constructor's 1.25. |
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
  nothing yet says which),
  rodata_803F1C9C (MWRTTI bad_cast
  strings, runtime library).

## Objects still to name (lane 3, 12-24)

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
  DemoFlow_ResetTwoFlags_bss_806D14A4, the TornadoEffect_bss_806D10A8
  counter); hand-built type_info of the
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
  - item ids without an enum name (CardSaveData_Parser/PlayerData_GrantItem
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

## void * left above 0x801D0000 on purpose (lane 3, 12-24; checked 12-27)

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
  (the ring's tail from 0xD4 is not DrawEffect's) and DrawEffect_NoopUpdate
  (void). CharaPop12_SpawnAll and CelebPop17_Update take the DrawEffect
  since 12-24 11:30Z (lane 2).
  Item_Tick_Magnet.c still declares TripleBladeRing_SetWorldYaw with
  DrawEffect * for the same reason.

## Not remaining work

- Asm that is asm in the original sources (Dolphin OS/mtx, TRK, MusyX
  runtime, `HSD_SaveContext`): `docs/agents/asm_fn_split_20261109.md`.
- PC-only behaviour, renderer or platform code: that is mkgp2-pc.

## void * redeclarations left (lane 1, 12-24 09:50Z, updated 11:10Z)

`python3 -I tools/helpers/redecl_void_params.py` counts 11 on 12-27 22:40Z (lane 1 typed WanwanItem, NebanebaOilItem, GabyouTriple and ItemObject_Tick's), 39 at 12-24 21:45Z (clLineManager's Waypoint view typed then; most of the rest are rows below, other lanes' card/sprite units, or Item.c's HitItem), 127 at 11:05Z (229 at
09:50Z, 1227 at 07:08Z). Lane 1's types that stay, with the reason (details
in docs/notes/function_renames.md, 12-24 lines):

| Type / functions | Count | Why it stays |
|---|---|---|
| clCSSceneAttract.cpp: RaceCam (RaceCamera is clShadow, and clItemBoxManager / SetActiveCamera come from their headers since 13:50Z), FlashOverlay, NamCamTexture | ~10 | RaceCam's comment: typed as clACamera the unit emits clACamera's inline destructor elsewhere. The clNormal3D, LObjList, TextManager, CObj_*, SprScene, CoinSystem and get_title_name ones are typed since 11:00Z. |
| csSceneCoinMilage.cpp TexMgr_* / TextRenderer_Draw | 6 | Its TextSprite members passed as `text.tm()` move the DOL (12-24 11:08Z try); a plain cast would only hide the view. |
| ClSoundVec (clsound_spatial_private.h, ClSound.h) | 1 type | ClSound.h with `struct Vec` clashes on the host with dolphin/mtx.h's anonymous `Vec` typedef (CardCreate_Page.cpp, ClSound.c). |
| WeatherSystem.cpp SoundMgr_* / ClSound_* | 3 | Including ClSound.h there gives a multiply-defined g_weatherSystem at link; ClSound.h's comment says the unit keeps its own prototypes. |
| clRom / Archive_GetCurrent, clRom_Release | 5 | Lane 2 types the archive fields of clNormal3D, clCamera and LObjList as clRom * (push 12-24 11:37Z). |
| PathManager_UpdateAll | (counted) | Callers now use PathManager * as PathManager.h; the definition keeps its UpdateManager view, so the tool still counts them. |
| NamCamTexture / NamCamTexture_Restore (clTPLLoad.h void *) | 4 | Each caller passes its own wrapper of the 0x4C-byte texture state: TransitionRenderState<T> (opaque bytes with an inline constructor), clEzNamCam2's NamCamByteHolder (deletes it as bytes, so no destructor call), G2DLoad's G2DGXState (out-of-line destructor) and a clCSSceneAttract local. NamCamTexture has a user destructor, so putting it in those places changes what each unit emits; take each wrapper with its unit's order work. |
| Single prototypes tried 12-24 12:20Z (lane 3) | ~20 | Typing the parameter fails because the caller holds another view of the object, so each needs that view replaced first: MJObj_SetColorRGBA_Float (clNormal3D.cpp passes void *), Waypoint_FindBestAhead (PathManager's UpdateManager), RankSlot_AppendOrUpdate (KartItem), ShadowBillboard_Tick / CObj_* (car.cpp's and ShadowBillboard's LineCam), PlayerData_LoadFromCard (CardReadPlayer), Path_CountWaypointsAndSnapGround (clLineManager's void * table), Item_PropagateHitToDriversInRadius / ItemHitRegistry_RemoveEntry (ItemObject passed as HitItem), StrPcb_ForceRun_Neutral (CoinStrPcb), clMnPedalSprTask_Close (clCSPartsChallenge's HandleF; clRsCard's three take hand-written __dynamic_cast results), SpecialFaceMesh_AddFace (clKPTrap's void * mesh), MObj_SetRenderModeFlags (LensFlare), FlashFadeOverlay_Draw, PreviewModel_Queue, SpriteAnim_Draw, KartController_GetRenderObj (clEnemyRunInterface's Read_U32 table). |
| Item* / SpriteHandle* / card declarations (lane 2, 12-24 23:00Z) | 91 files-by-function left | tools/helpers/decl_variants.py --game: each caller's own prototype was replaced by the definition's, one file at a time, kept where main.dol stayed the same (ItemHit_Dispatch and 51 more functions, about 180 files). Left: the callers that pass another type the compiler needs (a Vec by value, a float timer, an int where the definition takes unsigned char, void * handles), most in Item_ComputeYawRelativeApproach (12), Item_ProbeLateralGroundPitch (10), Item_ProbeForwardGroundPitch (9). Those three are the by-value pattern of docs/notes/port_abi.md: the callers pass `Vec` by value (MWCC passes the address of a copy) while other callers pass a plain address, so neither form fits all and the wrapped prototypes stay. |
| SoundMgr_* (lane 3, 12-24 15:10Z) | WeatherSystem 8 + SE ~25 units | SoundMgr_SE.h now has the definitions' types (position by value; SoundMgr_PlaySE_WithChannel's definition took it as `int`, now `Vec`, with a host `_ByAddress` entry like Positional's) and 20 units use it. Left: (1) the WeatherSystem.cpp wrappers return int, but clPacnflower, mapeffect, MapEffectFA, KartAudioChannel and SoundMgr_SE.c read the result as unsigned char (the target masks it, e.g. clPacnflower::Update after SoundMgr_IsReady / SoundMgr_PlaySE) and pass the pan as int (no mask), so the original callers had their own prototypes too; returning unsigned char from the definitions adds the mask to the ~20 WeatherSystem.h users instead. (2) Callers that copy the position into a named local and pass its address (Item_UsaMimi, Item_GunyaGummi, DokuKinokoItem, Item_PrincessBird, Item_ItemFuuinMisile, Item_Kamen, Item_OjamaFrame, Item_Explosion, Item_PetitMonster, RakugakiPenItem, Item_BikuriHako, Item_BossGaraga, NebanebaOilItem, ItemObject_Harisenbon, ItemObject_Teresa, ti_flight / ti_active): passed by value, the compiler's copies take other stack slots (ShellItem_TickActive: the two copies swap places), so these keep the pointer prototype; ItemObject_Tick, Item_Kumo, Item_PumpShot, TaruItem and Item.c mix both forms in one file. |
| MathLib.h / clNormal3D.h users (lane 3, 12-24 15:45Z) | 11 + ~45 | `owner_header.py use --loose` one file at a time: BananaTripleDispatchPrivate.h and 16 clNormal3D users switched. The MathLib ones left hold another view that MWCC needs (Mtx44_TransformVec3 / Vec3_Lerp with the vector by value, GetSpawnPosition with reordered parameters, AngleStepTowards_Shortest with a `double` target in GabyouTriple, DrawEffectAccess.h's 15); the clNormal3D ones mostly fail with "illegal function overloading" (their own prototype returns another type, e.g. `void Object_RenderJObjTree` or `int clNormal3D_Exec`, or takes `HSD_JObj *` where the header has `void *`), clDKRain.cpp builds but its host compile meets dolphin's Vec typedef. Item.h (24 users), KartItem.h (44) and SpriteSlot.h (30) the same way at 16:00Z: none of Item.h's, 16 of KartItem.h's and 7 of SpriteSlot.h's switch; the rest keep a by-value or reordered MWCC view (SpriteSlot_SetTransform with the Vec by value, Item_ProbeForwardGroundPitch, Item_CheckWallCollision, ItemHit_Dispatch) or a prototype with another return type ("illegal function overloading": KartDriver_GetKartRootMtx and others in the race scene units). jobj.h (16:45Z) now declares the 13 jobj.c functions game units call, with the definitions' types (HSD_JObjDispAll takes the view matrix; mapobject.h and clMRAirShip_inlines.h say so too) and 41 of 66 users include it (three more wait for open unit-claims); the rest declare another return or parameter type (model.c `HSD_JObjLoadJoint(void *)`, HSD_JObjGetDObj returning a local DObj view, clMiyazaki's namespaces). New include/sysdolphin/baselib/cobj.h (17:00Z, the callers' `void *` view of HSD_CObj; cobj.c itself takes HSD_CObj *) in 6 users (clCGameMR and clCSSceneCourceAdj wait for open unit-claims); miyazakishare.cpp keeps its own. GX SDK headers (17:40Z): only ConfettiField.cpp could drop its local GX prototypes; in the other 13 users `dolphin/gx/*.h` pulls dolphin/types.h, whose libc/stdio.h needs `<stdarg.h>` on a path game units do not have (or clashes with their own INT_MAX/va_list/GXColor), and DbgMenu, DrawEffectSpriteFx, G2DLoad declare GXLoadTlut/GXLoadPosMtxImm/GXPosition3f32 with other types. DrawEffectPool.h (17:30Z) now declares the pool's 8 entry points (SpawnByType/WithDescriptor/WithMatrix/Direct, Free, SetFlagsByte, TickAndCull, VfxSlotMgr_Shutdown) and is used by 9 more units; DrawEffect_NoopUpdate (defined `(void)`, called as a `(DrawEffect *)` callback) and VfxSlotMgr_Update (MgrVec vs Vec3) stay local; clCSSceneAttract and mapeffect have other types; DrawEffectAccess.h/DrawEffectSpawn.h/DemoKartScene.h keep their copies because including the pool header there renumbers @N in ~45 item units. 18:20Z: ItemObjectManager.h in 17 more users (the rest declare AllocFromPool with `void (*)(void)`/`void *` or GetGroundTypeAt with a by-value Vec / other third argument: Item_UsaMimi, OjamaFrame, RarryX, BananaTrain, DokuKinokoItem, NebanebaOilItem, HighBeamItem, KannsyakuDama, Item_MameBlock, JigenBakudanItem, tornado fragments); MemoryManager_Alloc.h in 46 (CardCreate_Page, Sci2Card, Rumble, ef_speed, BBox, Sci2Card_SendCmds declare AllocArray/Alloc with other types; CoinSystem.c calls MemoryManager_Free undeclared); BootDispatcher.h in 11. New include/sysdolphin/baselib/lobj.h (18:55Z, callers' view) in 13 users (clCSSceneAttract, TransparentDraw, RenderTargetSingleton, KartPreview, LObjList declare HSD_LObj* functions with other types; Scene3D.c left for lane 2's C++ rewrite) and new include/game/NamCam.h in 3 (nsWakeup.h and NamCamFlow_missing_private.h differ). 19:35Z, existing owner headers in more users: DrawEffectHitFx.h 3, ItemAlias.h 6, SoundMgr_SE.h 1 (ItemObject_Teresa waits for an open unit-claim), PathManager.h 1, CreditMgr.h 6, Cull_SphereInFrustum.h 21; new include/sysdolphin/baselib/mobj.h in 5. Left: Effect_SparkSpray_PlaceChildren `(unsigned char *, Vec *, …)` views (GreenShell, BananaTripleDispatchPrivate.h), clDrawMan_Buckets_Reset called with VObj */DbgModel *, ItemAlias_DestToSource with signed char */int * out (card2, clRubDisp), Cull_SphereVisible with float[3] (clKPThunder), g_noCreditAtTitle and the CreditMgr views in clFlowCard/ChoicePanelInline/ContinueScene/FlowScene. OSAlloc_Game.h (19:55Z) gained the callers' `void *heap` view of OSAllocFromHeap/OSFreeToHeap/MemoryHeap_GetStats (the definitions take `int heap`, so OSAlloc_Game.c does not include it) and replaces 6 users' copies. CourseTables.h: the 4 remaining scene users declare Chara_GetName/Item_GetDisplayXform with other types. bitpack.c users are card units (lane 2). |
| Item.h users (lane 2, 12-24 20:25Z) | 22 files, 2 to 21 names each | `owner_header.py use --loose include/game/Item.h` fails in all 22 (BananaTriple, PieItem, DokuKinokoItem, ItemObject_GreenShell, the other item units, DrawEffectKartFx, DrawEffectCallbacks): each also holds a by-value `Vec` view of a function the header declares with `const Vec *` (Vec3_AddNormalizedXZ, Item_ComputeYawRelativeApproach, KartDriver_TransformWorldToLocalY0, Item_ProbeForwardGroundPitch, FindNearestDriverWithinConeAndRadius, ...), with a host `_ByValue` shim. MWCC copies the struct in the caller for the by-value form, so both forms were in the original callers; the include would need the header to hide those names per file. |
| SpriteSlot.h, ItemObjectManager.h, DrawEffectPool.h, ItemAliasSprite.h, KartItem.h, clDrawManager.h users (lane 2, 12-24 20:20Z) | 78 files tried | `owner_header.py use --loose` one file at a time: only Item.c took one (DrawEffectPool.h). 48 fail to build or change the DOL (their own view differs: SpriteSlot * vs the item's sprite view, ItemObject held as another struct, signed / unsigned returns), the other 29 hold copies the tool does not treat as the same name. |
| Caller views checked per function at 0x801D0000 and up (lane 3, 12-24 22:00Z) | 70 functions where two or more callers agree on a declaration the definition does not have (tools: a scan of file-scope prototypes against the definition line) | Changing the definition to the callers' type keeps main.dol for six: GetCourseShortIdByCupAndMirror and Course_GetPreviewAnimId return `short`, FaceEffect_GetRes and FaceEffect_GetSlotRes `unsigned char`, Fraction_GetDigit takes and returns `int`, YesNo_IsOpen returns `unsigned char`; their `#ifndef <UNIT>_OWNER` caller views are gone and 9 callers use the owner header. Kept: FaceEffect_GetNameRes (a third `int` parameter changes FaceEffect.cpp), clFlowGpPlease's `int` view of Course_GetPreviewAnimId (with the short the caller sign-extends). The `void` views of YesNo_Close/Finish, MsgPopup_Close/Finish, AcLib_Update, CalcEarnedCoins only drop a return value the definitions compute. clEnemyThink/KartController (lane 1), TexMgr (lane 2) and the card/PlayerData functions were left to their lanes. |
| Offset accesses and casts at 0x801D0000 and up (lane 3, 12-24 23:00Z) | offsets 3 sites (PlayerDataCard: lane 2; clEnemyHitPosture:637: lane 1; UISeHelpers.c writes clMnSetting::cup from C); casts 318 in 50 units | Each cast was taken out alone and kept only when the unit's object stayed byte-identical (then main.dol, host_check): 32 casts gone in 10 units (clEnemyThinkBox 10: AIPairRecord::driver is already KartDriver *; clMnPopup 8; clMnBackTask, clMnLabel, TextRow, HudManager users, ...). Kept: clEzMenu's sprite loops walk `(char *)sprites + offset` with offset += 0x94; as `sprites[i]` ten functions change (the target steps a byte offset); clTPLLoad's `(NamCamTexture *)self_` (the host build needs it, void * in C++). The rest convert between distinct types (view structs, float arrays used as Vec2f / G2DRectEntry, `char *` byte steps) and need the types unified first. clEnemy* is lane 1's, card units lane 2's. |
| Casts below 0x801D0000 (lane 3, 12-24 23:30Z) | 66 game units with 3 or more pointer casts (card/PlayerData units and claimed units left out) | Same method: 92 casts gone in 27 units (Vec3 / Vec views of one struct, `void *` returns in C, KartDriver * returns, `delete` through the declared type) plus the parentheses they left. Six units passed MWCC but failed the host build (C sources compiled as C++ by host_check: AnimState, CourseEnvironment, DrawEffectSpriteFx, SpriteSlot, extlib, miyazakishare), so they keep their casts. ChallengeGoalCamera.cpp is left alone: extab_renumber already reports it stale and RISKY on main (@108 would land on a .rodata object). Then by type: ModelEntry / ModelPath / ModelDef point to const (mapobject, 363 casts; clModel's constructors keep ModelDef *, as their mangled names say); clCSPartsSales_Create / clCSPartsExplain_Create / SceneCache_AcquireNormal return their real types. Left: car.cpp's ItemLaneCursor / ItemLaneRunCursor walks (the target keeps displacement +0x28 from the table base, so `lanes[i]` or a lane pointer changes the code), Attract's CourseCamAnim / clACamera / RaceCam views of one camera, clCGame's course table (each cup points to a different struct; MiniGame_GetCourseData's users read float; its six `(const float *)&array` casts can simply name the arrays, not done while another lane holds the unit), DrawEffect* Vec3 / Vec / TBRVec3. Duplicate inlines: clEnemyThinkBox's three SetSpeed copies merged (clCGameDN's GetTransition = getTransition is left while another lane holds the unit); clEzMenu DrawFirstSprites into DrawSprites6 changes ~clEzMenu, and clMnYesNoWindow LocalX/Y into SpriteX/Y shifts its `active:` string renames in extab_user_renames.json, so both stay. |
| Placeholder members and literal ids in game sources (lane 3, 12-25 00:20Z; card, PlayerData and item units left to lane 2) | members: 45 unk/field names in 12 headers (KartMovement.h 11, its private views carobject_private.h 5 and carobject_init_private.h 4, KartTuningEntry.h 4, CarObject / clCarObject 2 each, ...) plus about 60 offset-style names (f_04, b_00, x1C; clCGame.cpp 8, car.cpp 12, RaceVoice.cpp 5, clTestMode.h 5, clDNBress.h 5); 322 pad members (no reader by definition). Literal ids: g_gameMode / g_ccClass / g_cupId / g_characterId compares are done (1 left, RankLog_titlecheck.inc); about 50 left on locals and fields named cup / chara (clCrsDisp 12, clEnemyParam 7, flow_course 7, FaceEffect 6, ...), mkgp2-pc patched files left out | Names only where a reader or writer shows the meaning; enum_apply output checked by hand (`x < 0` stays 0, FaceEffect's `chara = 13` is a fallback row, not CHARA_COUNT; clEnemyParam's `if (cup > 9) cup -= 9` stays). 12-25 00:40Z: KartMovement.cpp's private views take KartMovement.h's names (jumpBoost, terrainL/R, wallPoint); clDNBress::breathFrame; clMapEffectDK seDelay / volumeRand / panRand; cup and chara literals named in clCrsDisp, clEnemyParam, PathData, RankLog, RoundResult, clCSSceneAccolade, FaceEffect, KartPreview, RankLog_titlecheck (42; RsContinue00.cpp waits for the lane holding it). Left: most other unk/field/xNN members are only set by a constructor or Init (KartTuningEntry unk08/0C/34/54, CarObject unkEC/unk100, KartMovement unk2C0/2D0/2FD..., clCSSceneChangeSingle, clCSSceneNextRaceBT, BootTextBuffer); DemoKartScene.h's `struct DrawMan` view is gone: the demo units include game/types/clDrawManager.h and read DrawManager_Get() (their `delete g_drawManager` needs the complete class; a bare `struct clDrawManager` makes MWCC emit an extra ~clSceneInterface). clCGameDK x34/x36/x38/x3C (started, cleared, result delay, result frame) and flow_course's cup cases wait for the lane holding those units. |
| Partial views standing in for real classes (lane 3, 12-25 01:30Z) | 30 vtable-only structs in game sources (a class reduced to `virtual ~X();` or a few virtual slots, used to delete or call through a pointer): RRVirtual, RCVirtual / RCCarVirtual, BiribiriCarVirtual, VObj / VObject / VObjSub / CoinVObj, Deletable, Handle, DeleteObject162 / DeleteCar162, HudDeleteView / HudEnterView, DemoDeleteView, CarDeletable, Destroyable, ItemMsgTarget, BootInput, BootShutdownObject, PhysicsCollisionCar, C7Effect, Runner, ModeTaskBase, TitlePreview, Scene, HudModeInput, InputStateObject, VtableSlot2 | Replaced so far: DemoKartScene.h's DrawMan and clCSSceneAttract's VObj g_drawManager by clDrawManager (game/types/clDrawManager.h + DrawManager_Get; the deletes need the complete class); clCGameRB's RRVirtual and clGameSingle's Deletable for g_courseData by clLineManager (class moved to game/types/clLineManager.h). An include that adds a class renumbers the unit's @N names: when main.dol differs after such a change, run extab_renumber --write (and data_key_check --write) before judging it. g_pInputState (12-25 02:10Z): game/types/InputState.h defines clMenuInput and InputState is its other name (C units keep a plain struct); constructing units define CLMENUINPUT_CONSTRUCTED for the inline constructor/destructor (clMiyazaki and clCGameKP at their top, because an earlier header includes InputState.h; with the constructor defined out of the class, teSingleton's constructor came out as a weak function). CoinInput, InputOwner, InputStateObject, HudModeInput, C8Input, char *, VObject and InputImpl are gone; main.cpp, clFlow, clFlowTitle and clResultInterface (RaceHudSceneCtorPrivate.h) now build it with `new clMenuInput` (12-27; the unit defines CLMENUINPUT_CONSTRUCTED and maps the clMenuInput tables and ms_instance in tools/extab_user_renames.json). Only clMnSystem.h still stores both tables through `*(void **)p`: with `new clMenuInput` there, clMnSystem01Battle's constructor is inlined into clMnSystem01Battle_Create, which the target calls. clCGameKP keeps a no-op `(InputState *)` cast on one load (without it the load goes to r0). Kept: clCSSceneAttract's `VObj *g_pInputState`, which fixes where the weak clMenuInput tables are generated (see the comment there). 12-25 02:30Z: g_itemBoxManager is clItemBoxManager in clCGameWC, clCGameMR and clCGameKP (RCVirtual, Deletable, CoinVObj views gone); clGameTimeAttack, clCSScenePlayDemo and clGameBattle delete the real clScreenEffect, clLineManager and clCarObject (Deletable, DeleteObject162 and DeleteCar162 gone, game/types/Deletable.h removed); HudDeleteView, HudEnterView, DemoDeleteView, Destroyable, LoaderDelete162 and Trace162 were unreferenced and are removed. PhysicsCollisionCar was clCarObject after all (12-28): its primary table goes on with the clHitReaction overriders, and slot 0x3C is Collide. VObj, RaceCam, CourseFx, RCCarVirtual and BiribiriCarVirtual are gone too (12-28). Does not match a real class: clGameSingle's CarDeletable (`g_carObjects[0]->Destroy(1)` through slot 0xC, not the destructor).. Also replaced: ZoneList_Attract's ModeTaskBase / ModeTask by clSceneInterface, clCSSceneTest's TitlePreview by HudPart (TitleNameHudUpdate.h), PCBCheck's BootInput by clInputInterface (its slot 0x24 "IsPressed" is IsHeld); a clCDispInterface with CLCDISPINTERFACE_WEAK_TABLE in clCSSceneTest moved data (1609 misplaced keys), HudPart did not. Left on purpose: C7Effect (the template only gives each owner its own EH region), VtableSlot2 (generic slot-2 call helper), CoinVObj (clCGameKP m60 is only cleared and deleted, never set), BootShutdownObject / ServiceOwned (g_clGameInstance is never assigned in the source, its class is unknown), clCSSceneAccolade's Runner (the object is DbgMenu's opaque MenuJointView), RCCarVirtual / BiribiriCarVirtual (see CarObject below), ItemMsgTarget (car.cpp, lane 2). Lane 2 (12-25 03:00Z): ItemMsgTarget is gone (car.cpp's ItemEffectTable::SelectAndDispatch builds a stack ItemObject and calls clCarObject::ApplyIncomingItem, the primary table's slot 0x34). Handle / HandleF (clCSPartsChallenge.cpp, clCSPartsChallenge::handle) is clMnPedalSprTask (Stop = Finish, x/y at 0x1C/0x20, made by clMnPedalSprTask_Create); not replaced yet: clMnPedalTasks.h needs `<memory>` (clCSPartsChallenge.cpp would become an MslObject) and then clCSPartsChallenge's C++-linkage SpriteHandle_SetActiveFlag(int, unsigned char) clashes with SpriteHandle.h's extern "C" one (lane 1's owner). |
| CarObject | 2 units | clCGamePC and clCGameWC build the kart through BLPlayerCar / RCPlayerCar on the CarObject view: their targets read g_characterId before GetDisplayBufferIndex. |
| clMiyazaki.cpp (PcbLink, DbgMenu Menu, RankSlot, Archive_GetCurrent) | ~6 | Debug console with per-function view namespaces. |
| clGameTimeAttack namespaces | 0 | Gone 12-24 13:40Z: the tafu / tadtor namespaces of the three merged units are removed, every name has one global declaration (clGame.h, TaModeInitPrivate.h), and the two views that were left are casts at their one use: `HsdRef_Unref((HsdRefObj *)g_taShadowLight)` and `delete (Deletable *)g_screenEffect` (typing g_screenEffect as clScreenEffect needs types/clScreenEffect.h, which moves this unit's data). |
| clEnemyThink | | Postponed (12-24 split). SpriteSlotInit is gone (lane 2, 12-24 10:07Z): the initialisers take the SpriteSlot. |

## Prototypes with more than one form (lane 1, 12-24 23:20Z)

`python3 -I tools/helpers/decl_variants.py --game [-v]` lists every game function that files declare with different types (401 names on 12-24 23:00Z). Lane 1 takes them from the top, minus Item*, SpriteHandle*/Sprite*, card, DrawEffect and SoundMgr names (lanes 2 and 3) and the rows below that were tried. Done: KartDriver_GetKartRootMtx, ReleaseResource, PreloadResource, GetTextureByIdAndLang, clNormal3D_SetAnimLoop, GetDisplayBufferIndex, Object_RenderJObjTree, clNormal3D_Exec, Object_SetColorAlphaOnly (details in docs/notes/function_renames.md). Left on purpose: DemoKartScene.h's DrawMan (taking types/clDrawManager.h shifts every demo unit's @N keys by 16), DbgMenu's DbgModel and clCSSceneAttract's VObj views, Object_DtorWithGXSync (the clNormal3D destructor called by its C name; `delete` would be a virtual call).

Casts in the clEnemy* units (lane 1, 12-24 23:10Z): clEnemyHitPosture.cpp:637 `(Vec3f *)(other + 0xb8)` is the ItemObject's velocity; `ApplyItemHit(int, ItemObject *)` with `&other->velocity` keeps the code, but including types/ItemObject.h moves data by 0x20. clEnemyRunInterface's `((float*)&self->previous)[0]` is needed (previous.x changes the code). clEnemyThink's `(clEnemyItemDegu *)item.p` calls Degu's non-virtual members: a real downcast.

## Units that do not include their own header yet (lane 1, 12-24 16:10Z)

Since 12-24 afternoon 64 game units include `include/game/<Unit>.h` themselves (the eight owners above, 35 that needed nothing, 21 where a caller view that the code needs is hidden from the owner by `#ifndef <UNIT>_OWNER`, with the definition's signature in the comment). A unit compiled against its own header cannot drift from it. Tachometer.c and Cull_SphereInFrustum.cpp joined 12-24 20:40Z (the headers now give the definitions' types; clCamera::projection is `float[18]`, the frustum Cull_BeginFrame takes; clCGameDemoYI, clKPThunder and DrawEffectPool keep their own views, which pass a local LineBuffer, a `float[3]` and a `Vec *`), ChallengeGoalCamera.cpp joined 22:20Z (KartDriver_GetKartRootMtx is `float *` everywhere now, so the update takes `const float *`); StrPcb.c is now Vec3cDtor.c (it holds only Vec3c_Dtor; game/StrPcb.h is the StrPcb controller's), and TimerDisp.h has no C declarations left (the callers call clTimerDisp::Draw / SetTime as members, so the header only includes the class). Not done, with the reason (Terrain.c is Terrain.cpp since 12-27 and includes game/Terrain.h): TornadoEffect.c (the header and the unit both define struct TornadoEffect), clFloatCntScheduler.cpp (Tween_Set is Tween::Set called through a C view with the frame count first, which fixes the argument load order, see types/tween_set_order.h; Tween_GetValue is clFloatCounter::Value under a C name, and its ~100 callers hold clCounterInterface pointers); and the single-function units whose only declaration is a caller view (Mtx4x4_TransposeTo4x3, DbgScene_CopyMatrix3x4Transpose, Mtx_TransposeToMtx44, ChallengeDemo_Create, SpriteGroupCreate, acLib), where hiding it would check nothing. Item, card, DrawEffect and 0x80140000..0x801D0000 units were not tried (other lanes). Tool: `python3 -I tools/helpers/self_include.py src/game/Unit.cpp` (one unit at a time; it builds and checks the SHA-1 itself).

## clGame.cpp declarations left outside clGame.h (lane 1, 12-24 12:25Z)

`owner_header.py use include/game/clGame.h FILE` was run on every file that
declares a clGame.cpp name by hand; 49 files now take clGame.h, after
ProcessSystemTick, GetStartPosition, RaceSlot_InitSlot,
GetKartModelNameEntry and g_playerRenderObj were made to agree with
clGame.cpp. `data_header.py use` then moved 55 files' own `extern` lines for clGame.cpp data to clGame.h (12-24 13:35Z; data_header survey 59 names / 18 owners before, 35 / 14 after). Since 12-24 14:40Z clGame.cpp includes clGame.h itself, so the header and the definitions are checked against each other (SetRaceResultLatestPtr's REG_ARGS view is hidden there by `CLGAME_OWNER`). The rest keep their own lines because the header and the file
disagree, and the caller's type is what produces its code:

| Name | clGame.h / clGame.cpp | Files that differ |
| --- | --- | --- |
| `Input_IsItemButtonPressed` | `(int buttons)`; both it and IsRaceStarted are defined `unsigned char` since 12-24 14:40Z (same DOL) | none since 12-27: KartItem takes clGame.h (lane 1) |
| `GetDisplayBufferIndex` | `(void)`; clEnemyFace.h says `(KartDriver *)`, clGameOver `signed char` | clEnemyFace.h (clEnemyFace.cpp passes `e->kart`, which loads it), clGameOver |
| signedness / volatile of data | `g_raceCounter` (volatile in clEzTop), `g_ccClass` (`long` in clCSSceneAccolade), `g_characterId` (`long` in clFlowItem, changes the DOL) | clEzTop, clCSSceneAccolade, clFlowItem. clCSSceneAttract takes clGame.h since 12-24 15:05Z (its `unsigned` g_courseVariantIdx / g_longRoundFlag views gave the same DOL as `int`) |

## .c units whose original was C++ (2026-12-27, lane 3)

- Scene3D.c (clCamera): as C++, `Vec v = s_cameraOrigin` (file-scope const) becomes float loads
  instead of the target's word copy (CObj_ProjectPoint, ~clCamera) and the data stops matching.
- clGame.c is clGame.cpp since 12-27: compiled whole as C++ it matches once the card-name check's
  NAMECODE_* calls cast to the byte-string types (game/types/namecode_str.h) and GetCoinSpawnTable's
  `cc = g_ccClass == CCCLASS_150` is written `? 1 : 0` (a C++ bool converted to int is masked to a
  byte: `extrwi` instead of `srwi`). The extab and data keys were renumbered.
- RankLog.cpp -> ranklog.cpp (the name in its strings) is case-only and left alone for Windows checkouts.
