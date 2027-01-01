# ASSUMED functions that stay (2027-01-01)

Every `ASSUMED` comment in src and include was read again with one question: is
the function the linker dropped a part of code that survives? docs/thread_tips.md,
"A dropped function is often a part of the surviving code", lists the 14 that
were. These stay, with the reason.

## Tried, no form matches

- **Terrain.cpp, `Terrain_Unused`**: reduced to a bare ScopedTimer. The pool is
  2.0, 0.0, 1.0, 1e6, 2^52. The first three come from `TerrainStepper::Push` and
  `TerrainTri::PlaneHeight`, steps of StepAndResolve and GetGroundHeight. The
  timer's two constants need one more timed function in front of
  GetGroundHeightWithPenetration. The body of GetGroundHeight as a function of
  its own gives the pool, but it is too large to be expanded into the wrapper.
- **clCSPartsTARanking.cpp, `AdjustColumns`** (9, 16 in front of the reverse
  mark's 394). Called by the constructors, in about 30 forms (the column step,
  the loop alone, with the sprite, with the start as an argument, every order of
  the locals), the loop counter and the offset swap r3 and r4 (6 of 165 words).
  Without it, 394 as an int, a double or a local of ReverseMark's constructor
  still stands first.
- **Draw2D.cpp, `Draw2D_SetScreenSize`** (640, 480 before the clock digits). An
  overload `DrawScreenFill(layer, colour)` keeps the code, but its other
  constants then stand in front of the digits too.
- **DrawEffectKartFx.cpp, `KartFx_Unused`** (2, 0, 1, 0.1, 5, 3, 0.2, 0.05). No
  surviving function uses them in this order. Several steps in a row could, but
  the image does not say which.

## Only the presence of a user is visible

The image shows that something used a class or named a string and nothing about
its body, and no surviving function can be that user.

- Destructors kept by their user: `SceneInterfaceUser` (texconfig.cpp),
  `SpriteHandle_FreeSprites`, `clCardErrCheck_Delete` (MnCardSys.cpp),
  `clEzMenu::clEzMenu`.
- Whole classes: `clDroppedBackTask` (clMnBackTask.cpp), `clDroppedMapEffect`
  (clDKBirdB.cpp), clFaceNamidaITask and its children (FaceEffect.cpp), the
  photo position scene (clEzNamCam2.cpp), the scene name in DbgMenu.cpp, and
  `clDroppedScene` (clRsCard.cpp, a fakematch).
- Strings no code prints: `KartAudioChannel_DebugPrint`,
  `SpriteHandle_DebugReport`, `DebugLog_MemoryReport` (BootDispatcher.cpp),
  `NamCam_GetImageBlocking`, `LegacyCardData::Pack`, the clock helpers in
  Draw2D.cpp, `HSD_CObjSetRefSize`, "BATTLE" in clEzTop.cpp.
- `CheckType` of clCGameRB and clCGamePC: naari3 decided 2026-12-02 that they
  count as ASSUMED.

## Boundaries and names

The step functions in clEnemyThinkBox, clCSResultChallenge, clFlowRound,
clFlowBtPlease, clFlowTaPlease, clDNStartDino, PathManager (`Point_Distance`),
SpriteSlot and NokoNoko are already parts of surviving code: the order fixes
where they stand, only the names are ours. Files without text (BootText.cpp,
AccumTimer.cpp, CoinInputConst.cpp) have no evidence for a name.

## Checked again against the running game and main.dol (2027-01-01, night)

Every `ASSUMED` left (91 comments in 76 files) was read once more with a second
question: can the PC port, run under gdb, or the bytes of main.dol settle it?
None could, so no comment changed. An `ASSUMED` here is always about the form
of the source, never about what the game does: what the game does beside it is
read from the code, and where it was measured the comment says so (for example
`g_vsPeerLap` in LakituStart.cpp, 0 on two linked copies). Running the game
shows what surviving code does; it cannot show a function the linker dropped,
the name of an inline function, which file owned a piece of data, or which of
two forms that compile to the same bytes was written. The bytes of main.dol
are what these comments already rest on. The files the sections above do not
name, by the kind of thing assumed:

- **A dropped function or setter** (not in the image, so nothing runs):
  card2.cpp `PlayerData_DebugPrint`, CardSaveData_Parser.cpp
  `LegacyCardData::Pack`, ClStream.cpp / ClStream.h and ClSound.cpp /
  ClSound.h (`setPan`, `setSpeed`), cobj.c (`HSD_CObjSetRefSize`,
  `HSD_CObjEraseScreen`), MWRTTI.cpp `__exception_type`.
- **The name or the boundary of a function the compiler expanded** (only the
  order of the literals or of the class names is seen): HudManager.cpp
  `SetMirrorPath`, clFlowChara.cpp `SetupModelMatrix`, clMiyazaki.cpp
  `OpenFxPlayer`, LensFlare.cpp `SetScreenSize`, ItemEffectBus.cpp
  `AddFlags`, Item_MameBlock.cpp (`Drop`, `Whirl`, `Fade`), clDrawManager.cpp
  `SetDefaultRange`, flow_course.cpp (`TickDecision`, `UpdateRemoteIcons`),
  extlib.cpp (the two pobj.c loops), clMnYesNo.h `InitButtons`,
  initialize.c `HSD_EndRender`, CObjInline.h, clMenuInput.h `Decided`,
  CreditReady.h `CreditMgr_IsReady`, ChallengeGoalLine.h, RaceSelection.h.
  What these do is plain from the code and runs in the port's plays (menus,
  coins, challenges); their names are still ours.
- **Which file or header held it** (only the link order is seen):
  clMnSetting.cpp, resultscene_nm1.cpp, LakituStart.cpp, callback.cpp,
  clFloatCntScheduler.cpp, CalcSoundDirection.cpp (the empty render hook
  first in the file), clCntScheduleInterface.h, string_node.hpp,
  unused_zero.h, CGameCoin.hpp, clDNBress_anim.inc (table names).
- **One of several forms that give the same bytes**: Sci2Card.cpp (the
  mutable pointer struct), clFloatCntSchedule.cpp (`ScheduleOwner`),
  clCGameKP.cpp (inline helper members), FadeTrack.h (a member with a written
  constructor), clCounters.h (`clCounterRange`), RaceVoice.cpp (the
  "behind you" list as a file-scope constant), Profiler.cpp (two words),
  BootDispatcher.cpp (the static's initial value, which nothing reads),
  DbgMenu.cpp (four palettes, from the size).
