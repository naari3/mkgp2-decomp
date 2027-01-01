# Shared types checked member by member

Types in include/game used from more than one file, checked against every
writer and reader (names and comments). Lane 3, 12-30. Card and PlayerData
types are lane 2's and are not listed. A type is listed once its members
have been traced; "guess" marks in the header say where a name is not
confirmed.

## Karts and AI (12-30 morning)

KartDriver, KartMovement, AIPairRecord, AIItemSlot, CommRing (CommKartSlot,
CommCpuSlot, CommRingEntry), PcbLinkSlot (PcbLinkInfo), MenuMode,
DriveBehavior, clEnemyRunInterface (jump members).

## Items, effects, screens, sound (from 12-30 09:20Z)

- ItemObject: `released` is only ever 0 (marked as a guess).
- SpriteSlot: `animated` -> `shown` (0 stops the animation and the draw).
- ItemWorkCommon: unions checked for the writers of tornadoWidth, raceSlot,
  trackState, hitCooldown.
- clCamera: flag9 never read; radius is used by both modes.
- clMenuInput: `held`/`edge` -> `command`/`prevCommand` (the filtered command
  and the one before); flag5 never read.
- clInputInterface, ResCtrl, clShadow, RoundResult, LakituStart, ItemSelect,
  Coin: names and comments agree with their users; no change.
- clCarObject: `boostBlend` -> `catchUpFrames` (the VS catch-up's counter,
  KartMovement_UpdateCatchUp, which is a catch-up, not a visual).
- RaceContextSlot: `modeTimer` -> `phaseTimer`; driverIndex is
  never read. targetDist is (TryAcquireTarget picks the nearest target by it;
  this page said otherwise until 2027-01-01).
- KartVisual: `renderFrames` -> `tornadoFadeFrames`; matrixRow, localMatrix
  never read.
- TextManager: mode 1 draws at z, depth-tested (EName3D).
- VfxSlot: visible stops the animation too (same as SpriteSlot::shown).

- RankSlot: flag18, flag19, value20, value24 always 0, never read.
- DrawEffect (and its work views): thunder.hidden is never set; the rest
  agrees with the callbacks.
- PcbSyncTable: `tail` -> `pad_19` (padding of the message).
- Checked with no change: CameraFrustum, clACamera, NamCamCapture,
  SceneLightSlot, KartTuningEntry, ZoneVisibility, KartTireFX, KPPlayerKart,
  PcbListener, clItemBoxResponder, TaEntry, clCSAnim, FlowPanel, ISESlot,
  CharacterData, KartAudioChannel, FinalLapBanner, PathEntry, clShadow,
  clEffectSteering, clEffectSpeed, WarpZone, RearTarget. Members the scan
  found never written (BobItemWork, ThrownItemWork, SpeedTable,
  KartParamSet, CourseSelectEntry ...) are table data or are written
  through another union member or a pointer.

Not traced member by member: the HSD_* shapes (SDK), ChoicePanel (the fable
thread's), and the per-scene classes used by 2-3 files (clFlow*, clCGame*,
clMn*), which their own close reads covered.

## Screen classes used by 2-3 files (12-30 from 10:50Z)

Ranked by members named flag/timer/state/value/count/unused.

- clCSPartsGetTitle (resultscene_shared.h): `rank`/`character` ->
  `titleParam`/`titleName` (clRankLog::GetTitleResult's outputs, stored in
  PlayerData under those names); `flag` -> `cardInReader`; mode, timer2,
  resource are never read.
- clEFacePolyEffect: faceScale is never read; `sub` is the step or a frame
  count.
- Checked with no change: ResultFlakes, ResultFade, clDNBress, clFlowCup,
  clCSPartsPedal/Handle/PageChange, clRecDisp, clNameDisp, clTimDisp,
  clFAllDisp, clRnkDisp, HitPostureMgr, clTitleDisp2, clFlowRound,
  clFlowClass, clFaceEffect, clCSPartsContPlayerBT, clCrsDisp, clRubStar,
  clRsContinueTask, clMnSystem01Battle, clLapDisp, clFlowFigureBT,
  clDNStartDino, KartParamSet (table data).
