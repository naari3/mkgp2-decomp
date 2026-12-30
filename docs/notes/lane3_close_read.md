# Lane 3 close read

Files from 0x801D0000 up (lane 3's range) read against their callers: do the
names of parameters, fields and functions say what the callers and the
disassembly show, and do the comments say what the code does. A thread that
continues the work takes the next file under "To read" and moves it to "Read"
when it lands.

## Read

- 12-30: clEnemyParam, clEnemyRunInterface, TextRenderer_Draw, FlowCardCheck,
  acLib, clResult, FlashFx, clEnemyFace, clCSSceneAccoladeTA,
  clCSSceneNextRaceBT, clCSSceneGetRace, CupRoundTable, csSceneCoinMilage,
  FlowPanel, clFlowKart, clMnSetting

## To read (most likely to hold guessed meanings first)

Computer karts, items and paths: clEnemyThinkBox, clEnemyThink,
clEnemyHitPosture, PathFollower, PathFollowerAux, PathData, EnemyParamAux,
clObjCollChecker, clYokome, clRubDisp, clRubStar, clMslDisp, EName3D,
clDNStartDino, dnBress, MapAnim, CollisionFile, KartVariantBindings, ModelBank,
TireSprite, clCSOrgKartModel

The rest, largest first: clEzNamCam2, clMnBackTask, clMrrDisp2, FaceEffect,
G2DLoad, clRsCard, clMnSystem, MnCardRenew, clEzTop, clFlowBtPlease, clEzMenu,
HudManager, clRecDisp, clCrsDisp, CoinMilage, RsContinue00, clMnCardT02,
CardReward, clMnCardT00, clDNFlash, RsContinueTaskBT, clFRnkDisp, clMnCardT01,
clMnCardT0, clRsContinue, clTimDisp, clCpop, clNameDisp, MnCardSys,
clCSPartsContPlayerBT, DisplayContext, clMnLabel, clFlowEntryBT,
clFlowFigureBT, clStartNum, clTPLLoad, clRnkDisp, clFlowFigure, clTitleDisp2,
clCoinDisp, clFloatCntScheduler, clSpriteViewer, LapDispControls,
clDNStartCamera, clResultType00, clFlashViewer, SpriteAnimHandle, TimerDisp,
SpritePairOwner, clTimeupDisp, clGameOver, CardSession, clButtonLamp,
clCSSceneNextRaceGP, TextRow, clResultInterface, clResultType01,
CourseUiTables, CreditHud, clCSSceneChangeSingle, clRaceCountNum,
clMnTaskInterface, clResultType02, UISeHelpers, clMnCardErr, RoundResult,
DNLensflare, FAllDisp, clCTaskManager, DisplayBuffer, clFloatCntSchedule,
clAdjustmentDraw, clMnCardT0Interface, clAdjustment
