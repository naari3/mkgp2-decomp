# Unit moves (lane 2, from 12-23)

Source files that were renamed (a C file that held C++ became `.cpp`) or
joined into another unit. For merges into mkgp2-pc: a patch under
`port/patches/src/game/` that names an old path has to move to the new one
(and, for a join, its hunks go into the new file). One line per move, old path
then new path, tab-separated, in the order they landed. None of the files below
had a mkgp2-pc patch when it moved.

The `.c` to `.cpp` moves keep every symbol name: the C parts now sit in
`extern "C"` blocks. Where a hand-written mangled name went, the symbol is the
same, only spelled as C++ now.

```
src/game/ItemModelSet.cpp	src/game/ModelBank.cpp
src/game/ItemTables.c	src/game/ItemAliasSprite.c
src/game/ISESlot.c	src/game/ISESlot.cpp
src/game/KartItemRender.c	src/game/KartItemRender.cpp
src/game/ObjGroup.c	src/game/clCSOrgKartModel.cpp
src/game/ZoneList.c	src/game/ZoneList.cpp
src/game/bbox/BBox.c	src/game/bbox/BBox.cpp
src/game/ClRomTable_PurgeAll.c	src/game/ClRomTable_PurgeAll.cpp
src/game/RenderTargetSingleton.c	src/game/RenderTargetSingleton.cpp
src/game/KartPreview.c	src/game/KartPreview.cpp
src/game/ItemSelect.c	src/game/ItemSelect.cpp
src/game/BiribiriLand.c	src/game/BiribiriLand.cpp
src/game/RivalRun.c	src/game/RivalRun.cpp
src/game/FaceIcon_Reset.c	src/game/EName3D.cpp
src/game/CObjLineBuffer.c	src/game/CObjLineBuffer.cpp
src/game/InputMgr.c	src/game/InputMgr.cpp
src/game/Metrics.c	src/game/Metrics.cpp
src/game/clMiyoshiCardCreate.c	src/game/clMiyoshiCardCreate.cpp
src/game/TransparentDraw.c	src/game/TransparentDraw.cpp
src/game/PcbListener.c	src/game/PcbListener.cpp
src/game/CardPrinterChecker_Draw.c	src/game/CardPrinterChecker_Draw.cpp
src/game/CardSave_Tick_CaptureAndStart.c	src/game/CardSave_Tick_CaptureAndStart.cpp
src/game/card_save_trigger.c	src/game/card_save_trigger.cpp
src/game/RaceContext.c	src/game/RaceContext.cpp
src/game/WarpDashMgr.c	src/game/WarpDashMgr.cpp
src/game/ChallengeGoalCamera.c	src/game/ChallengeGoalCamera.cpp
src/game/csAnim.c	src/game/csAnim.cpp
src/game/csAnim_Reset.c	src/game/csAnim_Reset.cpp
src/game/ResultFx.c	src/game/ResultFx.cpp
src/game/FlowPanel.c	src/game/FlowPanel.cpp
src/game/LampTester.c	src/game/LampTester.cpp
src/game/OrthoCam.c	src/game/OrthoCam.cpp
src/game/PcbConn.c	src/game/PcbConn.cpp
src/game/Backup.c	src/game/Backup.cpp
src/game/ItemObjectManager.c	src/game/ItemObjectManager.cpp
src/game/SuikaBallObj.c	src/game/SuikaBallObj.cpp
src/game/BtMode_RenderFrame.c	src/game/BtMode_RenderFrame.cpp
src/game/ItemAliasSprite.c	src/game/ItemAliasSprite.cpp
src/game/KartPreviewObj.c	src/game/KartPreviewObj.cpp
src/game/StrPcbDevice.c	src/game/StrPcbDevice.cpp
src/game/KartItem.c	src/game/KartItem.cpp
src/game/zprobe/ZProbe.c	src/game/zprobe/ZProbe.cpp
src/game/clFlowCup.c	src/game/clFlowCup.cpp
src/game/clFlowRound.c	src/game/clFlowRound.cpp
src/game/ConfettiField.c	src/game/ConfettiField.cpp
src/game/ResultFxScene.c	src/game/ResultFxScene.cpp
src/game/LogoAnim.c	src/game/LogoAnim.cpp
src/game/PushPrompt.c	src/game/PushPrompt.cpp
src/game/PodiumPose.c	src/game/PodiumPose.cpp
src/game/CSPartsResultRank.c	src/game/CSPartsResultRank.cpp
src/game/CSPartsResultStage.c	src/game/CSPartsResultStage.cpp
src/game/CSPartsResultTimeNum.c	src/game/CSPartsResultTimeNum.cpp
src/game/clCSPartsYNWindow.c	src/game/clCSPartsYNWindow.cpp
src/game/ShadowTree.c	src/game/ShadowTree.cpp
src/game/nokonoko/NokoNoko.c	src/game/nokonoko/NokoNoko.cpp
src/game/BananaField.c	src/game/BananaField.cpp
src/game/mapeffect/WeatherSystem.c	src/game/mapeffect/WeatherSystem.cpp
src/game/clstream/ClStream.c	src/game/clstream/ClStream.cpp
src/game/HomingTarget_Draw.c	src/game/HomingTarget_Draw.cpp
src/game/SceneFog.c	src/game/SceneFog.cpp
src/game/bitread/TaPassword.c	src/game/bitread/TaPassword.cpp
src/game/kartmove/DebugOverlay_KartPhysics.c	src/game/kartmove/DebugOverlay_KartPhysics.cpp
src/game/misc3d/Backup_Region.c	src/game/misc3d/Backup_Region.cpp
src/game/nokonoko/BBox_HideAll.c	src/game/nokonoko/BBox_HideAll.cpp
src/game/voice/RaceVoice.c	src/game/voice/RaceVoice.cpp
src/game/auto_ONKARTHIT_block.c	src/game/car.cpp
include/game/auto_ONKARTHIT_block.h	include/game/car.h
src/game/StrPcb.c	src/game/Vec3cDtor.c
src/game/StrPcb_988.c	src/game/TerrainStepperDtor.c
src/game/mapeffect/WeatherSystem.cpp	src/game/RaceSound.cpp
src/game/CardTaskManager_RenderOverlay.cpp	src/game/BootCheckManager.cpp
src/game/CardCreate_Page.cpp	src/game/clTestMode.cpp
src/game/RenderTargetSingleton.cpp	src/game/PreviewLight.cpp
src/game/KartPreview.cpp	src/game/KPPlayerKart.cpp
src/game/DrawEffectCoinFx.cpp	src/game/DrawEffectFollowFx.cpp
```

## Edits to files that have a mkgp2-pc patch (not moves)

- Item_HigeMissile.c (12-23, lane 3): its spawned effect `e` is a DrawEffect * (members instead of byte offsets) and the file includes game/types/DrawEffect.h after its first include; the patched lines 20-27 are unchanged.
- clCSScenePlayDemo.cpp (12-23, lane 3): the two raw KartDriver offsets (0x238, 0x2D0) became effectsEnabled and localPlayer through typed locals; outside the patch hunks.
- KartItem.cpp (12-23, lane 3): the call RaceVoice_SetEntryItemSlot became RaceVoice_SetHomingTarget (outside the patch hunks).
- Sci2Card_BuildRetryReceiptLine.c and clGame.c (12-23, lane 3, for lane 2's PlayerData members): compiled with `-lang=c++` now (names kept: their static initializers are __sinit_*_c). clGame.c's source is unchanged; Sci2Card got an extern "C" block and `extern const` titles.
- KartMovement members (12-23, lane 3): car.cpp calls movement->CalcMaxSpeed/CalcCurrentSpeed/CalcSpeedWithCoinBonus/GetWheelDrop/SetPosition/SetTravelProgress/TryJump/SyncPrevMatrices; its eight `extern ... KartMovement_*(void *...)` prototypes went.
- KartMovement.cpp and clFlow.cpp (12-23, lane 3): `#pragma cplusplus off` / `reset` became `extern "C" {` / `}`; KartMovement.cpp also lost seven duplicate `extern const float lbl_806D96D0/D4/DC` and `g_suspParams` declarations inside those blocks (clang: different language linkage). The two port patches may need their context refreshed.
- RaceVoice.c -> RaceVoice.cpp (12-23, lane 3): the three `return;` in RaceVoice_OnItemUse now carry the port patch's `#ifdef __MWERKS__` / `return (int)(g_bgmStateTime >> 32)` form in the decomp source, so RaceVoice.c.patch can be dropped; ClStream.c.patch must move to ClStream.cpp.
- RaceVoice.cpp (12-23 evening, lane 3): the six expanded `do { ... VoiceQueue_Push ... } while (0);` alternatives in the item-call voice code are `PUSH_ONE_OF_3` / `PUSH_ONE_OF_2` macro calls (defined just above that function); no other line changed.
- sprite/Sprite.cpp (12-23 evening, lane 3): `g_sprSlotState.rc.mode = 4` reads `RESCTRL_TEV_ADD` (macros added to include/game/types/ResCtrl.h); outside the patch hunks.
- clFlowEntry.cpp (12-23 evening, lane 3): `g_gameMode = 2` / `= 0` read `GAMEMODE_VS` / `GAMEMODE_GP` (and the file includes game/GameIds.h); the line at 148/149 is context of the port patch's third hunk, which needs refreshing.
- RaceVoice.cpp, ThinkBoxCreate.cpp, clFlow.cpp (12-23 evening, lane 3): reindented by tools/reindent_flat.py, formatting only, one commit each; their port patches need their context regenerated (`git diff -w` shows no change).
- WeatherSystem members (12-23, lane 3): the frame call is `g_weatherSystem->Update()` (or `((WeatherSystem *)g_weatherSystem)->Update()` where the file sees another type) in CoinChallenge.cpp, RivalRun.cpp, TaMode_FrameUpdate.cpp, clCSScenePlayDemo.cpp and clGameBattle.cpp, and RivalRun/BiribiriLand `delete` it; their local WeatherSystem_Dtor / _Update prototypes went.
- src/game/nokonoko/NokoNoko.cpp (was NokoNoko.c, 12-23, lane 3): the
  `#ifdef __MWERKS__` return of NokoNoko_CheckHitAndKill from the port's
  NokoNoko.c.patch is in the source now, so that patch can go.
- src/game/BootDispatcher.cpp (12-23, lane 1): `#pragma opt_propagation off`
  is now the first line of the file, and the `push` / `opt_propagation off` /
  `pop` lines and the fakematch comment around `BootDispatcher()` are gone. No
  other line changed; a port hunk near either spot needs its context adjusted.
- include/game/BootDispatcher_private.h (12-23, lane 1): BootState's
  `unk11`, `unk16`, `unk5C` are `pad11`, `pad16`, `pad5C` (padding of
  amsys.c's AmInfo).
- Host compiler fixes (12-23, lane 1; docs/thread_tips.md "Host compiler
  check before a push"): small edits in files that port/patches also patch.
  GabyouItem.cpp and GabyouItemHeld.cpp lost a duplicated
  `ItemObject_GetGroundTypeAt_ByValue` block and got `(void *)` casts on
  `DrawEffect_SpawnDirect` arguments; Item.c one cast on
  `ItemHoming_FindTarget`; PCBCheck.c two casts on `GetDisplayContext`;
  Scene3D.c and SpriteHandle.cpp C_REGION markers moved to the top (and
  SpriteHandle.cpp's `GXWGFifo` is `#ifdef __MWERKS__`); clGame.c's
  string tables are `char *` with `0` for null, `CharacterDataRow` has
  `char *` names and `char **handleFiles`, and include/game/types/CourseData.h
  has `char *` for its file-name members. Port hunks whose context sits on
  these lines need it adjusted; some port fixes may no longer be needed.
- car.cpp rename (12-23, lane 1): CoinChallenge.cpp, ThinkBoxCreate.cpp and
  clGameBattle.cpp include "game/car.h" instead of
  "game/auto_ONKARTHIT_block.h" (and a comment names car.cpp); a port hunk
  on that line needs its context adjusted.
- GameIds enums (12-23, lane 3): ThinkBoxCreate.cpp, clCSScenePlayDemo.cpp,
  clFlow.cpp, clFlowItem.cpp, clFlowTitle_PollEntry.cpp and
  objview/Item_MameBlock.c compare g_gameMode / g_ccClass / g_cupId /
  g_characterId with GAMEMODE_/CCCLASS_/CUP_/CHARA_ names instead of numbers
  and include "game/GameIds.h" after their first #include; a port hunk on
  those lines needs its context adjusted. clFlow.cpp also passes
  BGM_SYS_SLT to its clStream/ClSound calls instead of 1.
- 2026-12-23 lane 3: src/game/Item.c includes "game/GameIds.h" after its first #include (line 2) and names two item-kind comparisons (lines ~505 and ~1910); the port hunk at line 240 only moves by one line.
- 2026-12-24 lane 3: src/game/voice/RaceVoice.cpp drops the three `_pN` call declarations and their fakematch comments (about 25 lines before line 4327) and wraps BgmStateTimedOut (~line 1138) in `#pragma auto_inline on/reset`; the port hunks at 4327, 4357 and 4406 move up by that much, their own lines are unchanged.
- 2026-12-24 lane 1: files with a port patch touched today: clLineManager.cpp (one line added near the top, the struct Waypoint forward declaration: hunks move by one), CalcSoundDirection.c (line ~56 casts the root matrix; the hunks are elsewhere), clFlowItem.cpp (clTimerDisp calls are member calls, ~lines 1035/1343/1375/1397; the hunk at 870 is unchanged), Item.c (one declaration line replaced by `#include "game/KartItem.h"` near line 241; the hunk at 220 is unchanged).
