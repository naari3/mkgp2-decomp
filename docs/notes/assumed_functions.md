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
