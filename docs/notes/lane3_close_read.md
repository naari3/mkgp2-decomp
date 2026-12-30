# Lane 3 close read

Files from 0x801D0000 up (lane 3's range) read against their callers: do the
names of parameters, fields and functions say what the callers and the
disassembly show, and do the comments say what the code does. A thread that
continues the work takes the next file under "To read" and moves it to "Read"
when it lands. Since 12-30 06:00Z lane 3 reads the files below 0x80200000 and
the fable thread those from 0x80200000 on.

## Read

- 12-30: clEnemyParam, clEnemyRunInterface, TextRenderer_Draw, FlowCardCheck,
  acLib, clResult, FlashFx, clEnemyFace, clCSSceneAccoladeTA,
  clCSSceneNextRaceBT, clCSSceneGetRace, CupRoundTable, csSceneCoinMilage,
  FlowPanel, clFlowKart, clMnSetting, clEnemyThinkBox, clEnemyThink,
  clEnemyHitPosture, PathFollower, PathFollowerAux, PathData, EnemyParamAux,
  CollisionFile, ModelBank, clMnBackTask, clEzNamCam2, clEzTop, clFlowBtPlease,
  G2DLoad, clEzMenu, clMnCardT0, clMnCardT00, clMnCardT01, clMnCardT02,
  MnCardSys
- 12-30, items (fable thread): Item, ItemObjectManager, Item_Bagubaguti,
  Item_BikuuriBall, Item_Pooka, WanwanItem, Item_HigeMissile, ItemObject_Enraku,
  Item_UsaMimi, ItemHitFlash, HeartCompoundItem, Item_NezumiBakudan,
  Item_Explosion, Item_KartPart, Item_Kumo and the shared inlines
  (ItemHitInline.h, ItemReactInline.h). The item ticks had their names and
  comments right already; what was wrong stood in the shared functions.
- 12-30, 0x80200000 and up (fable thread; that half is finished):
  clMnLabel, clMnTaskInterface, clObjCollChecker, CardReward, clYokome,
  clFloatCntScheduler, clMnSystem, clFlowFigureBT, clFlowEntryBT, clTimeupDisp,
  clCTaskManager, CardSession, clRaceCountNum, clCoinDisp, CoinMilage, TextRow,
  clCpop, CreditHud, clCrsDisp, clCSOrgKartModel, clCSPartsContPlayerBT,
  clCSSceneChangeSingle, clCSSceneNextRaceGP, dnBress, clDNFlash, DNLensflare,
  clDNStartCamera, clDNStartDino, TireSprite, EName3D, FaceEffect, FAllDisp,
  TimerDisp, clFRnkDisp, clGameOver, SpritePairOwner, KartVariantBindings,
  SpriteAnimHandle, LapDispControls, MapAnim, MnCardRenew, clMrrDisp2,
  clMslDisp, clNameDisp, clRecDisp, clResultType00, clResultType01,
  clResultType02, clResultInterface, clRnkDisp, clRsCard, clRsContinue,
  RsContinue00, RsContinueTaskBT, RoundResult, clRubDisp, clRubStar, clStartNum,
  clTimDisp, clTitleDisp2, HudManager,
  clMnPopupText, clMnPopup, clMnYesNoWindow
- 12-30 (fable thread): DisplayContext, clFlowFigure, clTPLLoad, clSpriteViewer,
  clFlashViewer, CourseUiTables, UISeHelpers, clMnCardErr, DisplayBuffer,
  clFloatCntSchedule, clAdjustmentDraw, clMnCardT0Interface, clButtonLamp,
  clAdjustment, clMiyazaki, miyazakishare, DbgMenu (both), miyazakiconsole,
  Draw2D

## To read, below 0x80200000

None left: lane 3's half is all read (12-30 06:49Z).
