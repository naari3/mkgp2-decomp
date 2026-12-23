# Function renames (lane 2, from 12-23)

Names that came from offsets, addresses or a wrong guess, replaced from what
the function does (members it touches, callers, strings). For merges into
mkgp2-pc: a patch that names an old function needs the new name. One line per
rename, old then new, tab-separated, in the order they landed.

```
LinkedNode_GetField10_OrFallback	Object_GetFirstChildJObj
Object_SetJObjField40	Object_SetJObjPositionZ
Object_SetByte48	Object_SetEnabled
Object_JObjUpdate_870	Object_SetJObjFlagsAll
Object_JObjUpdate_be4	Object_ClearJObjFlagsAll
Object_SetField14_IfValid	Object_SetAnimSpeed
Object_SetField8_AndDirty	Object_SetAnimFrame
Object_GetField8	Object_GetAnimFrame
Object_SetField8_10_14	Object_StartAnim
clNormal3D_SetScale	clNormal3D_SetAnimLoop
StrPcb_SetCmdByte2d	StrPcb_SetForceLevel
StrPcb_SetCmdByte2e	StrPcb_SetDamperLevel
StrPcb_SetCmdByte2f	StrPcb_SetVibrationLevel
StrPcb_SetCounterField14	StrPcb_SetPositionOffset
StrPcb_SetTimer3034_38	StrPcb_StartShake
StrPcb_SetTimer3c40	StrPcb_StartPulse
TornadoEffect_SetField11c	TornadoEffect_SetTargetLean
TornadoEffect_SetFieldAc	TornadoEffect_SetSteer
TornadoEffect_SetMatrix1c	TornadoEffect_SetModelMatrix
TornadoEffect_GetField114	TornadoEffect_GetSpinAngle
TornadoEffect_SetField114	TornadoEffect_SetSpinAngle
TornadoEffect_SetField128AndMaybeClear134	TornadoEffect_SetSecondaryVisualState
TornadoEffect_TriggerField140	TornadoEffect_TriggerShadowArea
DrawEffect_SetFloat110	DrawEffect_SetPendingTireStrength
DrawEffect_SetByte10C	DrawEffect_SetWarpTransit
DrawEffect_SetByte104	DrawEffect_SetDrawSpecialEffect
DrawEffect_SetFloat108Avg	DrawEffect_SetAverageTireStrength
ItemObject_GetByteAt0xEC	ItemObject_GetWorkByte
ItemObject_SetByteAt0xEC	ItemObject_SetWorkByte
ItemObject_SetField168	ItemObject_SetHomingTarget
ItemObject_SetPair180	ItemObject_SetOwner
ItemObject_SetByte18c	ItemObject_SetLaunch
ISESlot_SetByte18c	ISESlot_SetItemLaunch
PhysicsState_SetFlag188	PhysicsState_SetWarped
PhysicsState_SetField94	PhysicsState_SetTurnStep
PhysicsState_SetField90	PhysicsState_SetYawBias
ShadowBillboard_SetField0x6CAndComputeAxis	ShadowBillboard_SetHoldMode
KartItem_SetShortArray34a	KartItem_SetRaceTime
KartItem_SetByte2b8	KartItem_SetGoalReached
KartItem_SetField2ac	KartItem_SetParticipantIndex
KartItem_SetVec3At338	KartItem_SetVelocity
KartAudioChannel_Set24WithSeStop	KartAudioChannel_SetMode
EffectSteering_InputViscosity_SetFieldC	EffectSteering_SetInputViscosityTarget
AssocTree_GetHeaderField4	AssocTree_GetHeader
Field4NotMinusOne	WarpAutoRun_HasZone
KartDriver_TickAction_79234	KartDriver_AddTirePitch
KartDriver_TickAction_79244	KartDriver_AddTireSpin
KartDriver_TickAction_79260	KartDriver_SetTireYaw
KartDriver_TickAction_79268_AndSetSlot5aEulerZ	KartDriver_SetTirePitchAndPropeller
KartDriver_TickAction_78778	KartDriver_SetRightTireStage
KartDriver_TickAction_78a3c	KartDriver_SetLeftTireStage
KartDriver_TickAction_78d00	KartDriver_SetTiresVisible
KartTireFX_SetRollPair_Joints88_90	KartTireFX_SetRightStage
KartTireFX_SetRollPair_Joints84_8c	KartTireFX_SetLeftStage
KartDriver_SetJointPosY_Slot3d	KartDriver_SetWheel3TranslateY
KartDriver_SetJointPosY_Slot3c	KartDriver_SetWheel2TranslateY
KartDriver_SetJointPosY_Slot3b	KartDriver_SetWheel1TranslateY
KartDriver_SetJointPosY_Slot3a	KartDriver_SetWheel0TranslateY
Subsystem36c_DispatchPass2_Timed	CourseEnvironment_RenderSubsystemPass2_Timed
Subsystem36c_DispatchPass4_Timed	CourseEnvironment_RenderSubsystemPass4_Timed
TornadoEffect_TriggerFlagD2WithTimer	TornadoEffect_StartWarpTransit
TornadoEffect_SetColorPairC8CC	TornadoEffect_SetTerrainTypes
TornadoEffect_ClearFlagC0AndSetC4	TornadoEffect_ResumeTireEffect
TornadoEffect_SetFlagB4	TornadoEffect_SetFullTireStrength
TornadoEffect_SetFlagC0	TornadoEffect_SuppressTireEffect
TornadoEffect_SetScalePairB0BC	TornadoEffect_SetTireStrengthAndRate
DrawEffect_SetBytePairD4D5	DrawEffect_SetTerrainTypes
ItemObject_WriteVec3At0x190To	ItemObject_SetDirection
KartItem_SetRaceTime	KartItem_SetPlayerName
KartItem_SetField358	KartItem_SetRankIcon
ShadowBillboard_SetField0xA4	ShadowBillboard_SetHeightOffset
ShadowBillboard_SetVec3At0x70	ShadowBillboard_SetFixedPosition
SceneRender_CmdA_8a9e8	clShadow_DeleteObject
SceneRender_CmdB_8aa20	clShadow_AddObject
ItemUseStats_GetItemIdIfFlag14	ItemUseStats_GetUsedItemId
ItemUseStats_GetItemIdIfFlag15	ItemUseStats_GetEquippedItemId
ItemTable_FindEntryByIdStride16	ItemTable_FindBossGrabItem
ItemTable_FindEntryByIdStride12_v1	ItemTable_FindTornadoItem
ItemTable_FindEntryByIdStride12_v2	ItemTable_FindExplosionItem
ItemTable_FindEntryByIdStride24	ItemTable_FindTrapItem
ItemTable_FindEntryByIdStride20	ItemTable_FindProjectileItem
KartItem_SetCarObjectField2d4Float	KartItem_SetMaxFallSpeed
KartItem_SetCarObjectField1c8Float	KartItem_SetYaw
KartItem_GetCarObjectState_2bc	KartItem_IsJumping
CarObject_GetField304Vec3	CarObject_GetWallPoint
KartItem_SetStrPcbCmd2dFromFloat	KartItem_SetStrPcbForceLevel
KartItem_SetStrPcbCmd2eFromFloat	KartItem_SetStrPcbDamperLevel
KartItem_SetStrPcbCmd2fFromFloat	KartItem_SetStrPcbVibrationLevel
KartItem_AdvanceAnim3c	KartItem_GetBoostLevel
KartEffectFadeTransit_GetActiveValue	KartEffectFadeTransit_GetLevel
KartItem_GetByte_f4	CarObject_IsInWarpZone
KartItem_GetBoostArmedAndTimer	CarObject_GetDrift
DeadCounter_Set_ced48	OverlayText_SetColor
Object_SetByte10_Return1	CObj_SetMode
KartItem_FlushPendingRender_v2	KartItem_EndRenderOverride
ItemClass_GetFlagByte1	ItemClass_GetCategory
PlayStats_IncRenewOrSlot4	PlayStats_IncFreeCardService
```

Members renamed along with them (struct fields, so they matter to a patch only
if it spells them):

- StrPcbCmd (include/game/StrPcb.h): counter14 -> positionOffset,
  command2D/2E/2F -> forceLevel/damperLevel/vibrationLevel (packet bytes 4, 6
  and 8; EffectSteering's Viscosity actions drive the damper, Vibrate the
  vibration), timer30/value34/value38 -> shakeLevel/shakeFrames/shakePeriod
  (alternating vibration), timer3C/value40 -> pulseLevel/pulseFrames.
- clNormal3D: y/z/x at 0x0C/0x10/0x14 -> loopFrame/endFrame/speed.
- StrPcbCmd: position10 -> position, position28 -> committedPosition,
  dirty18 -> dirty, state20 -> linkState, status24/statusSent25/commError26/
  positionAck27 -> status/statusSent/commError/positionAck, value48/value4C ->
  gain/gainStep, value50/value54 -> neutralDone/neutralTimeout, stickyError5C
  -> stickyError, state60 -> effectState, effectTimer64 -> effectTimer.
- KartDriver: a178 -> equipTimer, flag205 -> throwBack, a24C -> lapSegment,
  timer2A0 -> stageTimer, raceTime (0x34A, really the player name) ->
  playerName, a358 -> rankIcon, scale37C -> animStep, visible_238 ->
  effectsEnabled.
- ShadowBillboard (the race camera): flag18 -> coinJumpEnabled, flag19 ->
  snapNext (skip smoothing for one frame), mtx1C -> smoothedMtx, fade60/64 ->
  fade/fadeStep, vec70 -> fixedPosition, heightA4 -> heightOffset, bumpA8 ->
  groundBump, spinB0/B4 -> tiltStep/tilt, fxD0 -> effectLevel.
- clCSKartModel (from the joint and file names it loads): obj8 -> tires
  (cart_tire.dat), obj10 -> bonePose, anims14 -> anims, obj24/jobj28 ->
  ponytail/ponytailJoint (pony.dat, Peach), jobj2C..38 -> tireSetFL/FR/RL/RR,
  jobj3C/40/44 -> handGooJoint/handPaJoint/handFinJoint.
- WeatherSystem: flag10/fade14 -> loopA8On/loopA8Fade, flag18/fade1c ->
  loopCAOn/loopCAFade, fade24 -> loopBFFade (the looping SEs it fades and
  ducks the BGM under).
- clCGameMR: m1C -> goalCamera, m3C -> suikaBall.
- clMapEffectKP (from its joint names and Update): x0c -> zoneFog, x10/x14 ->
  fragJoint/fragPhase, x18 -> zoneSe, x1c/x20 -> skydome/skycloud, x24/x28 ->
  skydomeYaw/skycloudYaw, x2c -> introSe.
- YIState (clMapEffectYI's ambient sounds): a/x04 -> introSeOn/introSeVolume
  (SE 0x3E), b/x20 -> shortSeOn/shortSeFrames (0x3B), c/x14 ->
  loopSeOn/loopSeVolume (0x40), d/x1c/x24 -> timedSeOn/timedSeVolume/
  timedSeFrames (0x3F).
- KartAudioChannel: flag6 -> voicesOn.
- ItemUseStats: flag14 -> used (set when the item is used), flag15 -> equipped.
- CharacterData: anim1C/anim24 -> winAnimEnd/placedAnimEnd (end frames of animations 0x2A and 0x2B).
  kart_model -> bone_model (chara_bone_a.dat, the skeleton), and the
  animation table at 0x18 is now named (anims).
- auto_ONKARTHIT_block.c's KartMovement views take the KartMovement names:
  accel1c8 -> yaw, state2bc -> jumping, airborne2bd -> airborne, flag2be ->
  landed, steer2d4 -> maxFallSpeed (also JumpSimKart), flag2dc ->
  yawThresholdExceeded, vec304 -> wallPoint.
- CarObject / clCarObject +0xD4: stepping, physModeD4, fd4 -> physicsOn
  (CarObject_FrameUpdate runs the physics step only while it is set).

mkgp2-pc: port/patches/src/game/VSMode_FrameUpdate.c.patch calls
KartItem_SetCarObjectField1c8Float; it is KartItem_SetYaw now.

## Free functions that became member functions (12-23)

A call `Class_Verb(obj, args)` is `obj->Verb(args)` now; the symbol is the
mangled name. One line per function: old name, then the new symbol.

```
HomingMarker_Update	Update__12HomingMarkerFv
HomingMarker_SetTarget	SetTarget__12HomingMarkerFPv
HomingMarker_IsLockedOn	IsLockedOn__12HomingMarkerFv
HomingMarker_Stop	Stop__12HomingMarkerFv
HomingMarker_Start	Start__12HomingMarkerFv
HomingMarker_ctor	__ct__12HomingMarkerFP10KartDriver
ISESlot_TickIfActiveNotBattle6	TickIfActiveNotBattle6__7ISESlotFP10KartDriverP10KartDriver
ISESlot_StopEffect	StopEffect__7ISESlotFiUc
ISESlot_StartCleanup	StartCleanup__7ISESlotFi
ISESlot_IsActive	IsActive__7ISESlotFv
ISESlot_FrameUpdate	FrameUpdate__7ISESlotFv
ISESlot_SetItemLaunch	SetItemLaunch__7ISESlotFc
ISESlot_Deactivate	Deactivate__7ISESlotFv
ISESlot_Init	Init__7ISESlotFP10KartDriveriii
KartPreview_Draw	Draw__11KartPreviewFv
KartPreview_Update	Update__11KartPreviewFf
KartPreview_AnimDropShell	AnimDropShell__11KartPreviewFv
KartPreview_AnimThrowShell	AnimThrowShell__11KartPreviewFv
KartPreview_AnimHoldShell	AnimHoldShell__11KartPreviewFv
KartPreview_AnimShellHit	AnimShellHit__11KartPreviewFv
KartPreview_AnimJump	AnimJump__11KartPreviewFv
KartPreview_AnimFireballHit	AnimFireballHit__11KartPreviewFv
KartPreview_StartPose	StartPose__11KartPreviewFv
KartPreview_Clear	Clear__11KartPreviewFv
KartTireFX_Ctor	__ct__10KartTireFXFiiP8HSD_JObjP8HSD_JObjP8HSD_JObjP8HSD_JObj
KartTireFX_Dtor	__dt__10KartTireFXFv
KartTireFX_ApplyAndRender	ApplyAndRender__10KartTireFXFv
KartTireFX_SetPitch	SetPitch__10KartTireFXFf
KartTireFX_SetYaw	SetYaw__10KartTireFXFf
KartTireFX_AddSpinBoth	AddSpinBoth__10KartTireFXFf
KartTireFX_AddPitch	AddPitch__10KartTireFXFf
KartTireFX_AddYaw	AddYaw__10KartTireFXFf
KartTireFX_SetVisibleAll4Wheels	SetVisibleAll4Wheels__10KartTireFXFi
KartTireFX_SetLeftStage	SetLeftStage__10KartTireFXFi
KartTireFX_SetRightStage	SetRightStage__10KartTireFXFi
KartTireFX_ResolveJoints	ResolveJoints__10KartTireFXFii
KartTireFX_ShowGearStageJObjs	ShowGearStageJObjs__10KartTireFXFv
clCSKartModel_PlayWinAnim	PlayWinAnim__13clCSKartModelFv
clCSKartModel_PlayPlacedAnim	PlayPlacedAnim__13clCSKartModelFv
clCSKartModel_Animate	Animate__13clCSKartModelFv
clCSKartModel_SetViewOffset	SetViewOffset__13clCSKartModelFff
clCSKartModel_SetScale	SetScale__13clCSKartModelFfff
clCSKartModel_SetRotationX	SetRotationX__13clCSKartModelFf
clCSKartModel_SetRotationY	SetRotationY__13clCSKartModelFf
clCSKartModel_SetColor	SetColor__13clCSKartModelFffff
clCSKartModel_SetAlpha	SetAlpha__13clCSKartModelFf
SpritePairOwner_SetBackHandleActive	SetBackHandleActive__15SpritePairOwnerFi
SpritePairOwner_SetFrontHandleActive	SetFrontHandleActive__15SpritePairOwnerFi
SpritePairOwner_SetBackHandlePos	SetBackHandlePos__15SpritePairOwnerFff
SpritePairOwner_SetFrontHandlePos	SetFrontHandlePos__15SpritePairOwnerFff
SpritePairOwner_SetBackPos	SetBackPos__15SpritePairOwnerFff
SpritePairOwner_SetFrontPos	SetFrontPos__15SpritePairOwnerFff
SpritePairOwner_Draw	Draw__15SpritePairOwnerFv
SpritePairOwner_FadeOut	FadeOut__15SpritePairOwnerFv
SpritePairOwner_FadeIn	FadeIn__15SpritePairOwnerFv
```

## Kept as they are (12-23)

Offset- or number-style names left alone, and why:

- STLContainer_GlobalInit_854 (STLContainer is held by another lane).
- Named after data that lane 1 is naming: ServiceLatchAux96_Set,
  ServiceLatchAux97_Set.
- The member they touch has no known meaning yet: Object_SetByte10_Return1
  (scene byte 0xA; set to 1 when a challenge ends, 0 for the demo camera),
  ItemClass_GetFlagByte0
  (pickable in the easy-mode roulette?), ItemClass_GetFlagByte1 (an item
  category passed to the rank log), Sci2Card_IsStatusOk02,
  PlayStats_IncRenewOrSlot4, AmSrv_SetStateWord7, AmSrv_SetStateWords9And10,
  DeadCounter_Set_ced48,
  Stub_NoOp_38dd0/38f54/38f58/38f80, KartItem_TickEffectStage_a/_b,
  KartItem_FlushPendingRender_v2, MukadeItem_*_3839 (mkgp2-pc names
  MukadeItem_Tick_HeldAndHoming_3839).
- The number is a real index, kind or menu id, not an address: KartFx_SlotNN,
  EffectVfxNN, ItemObject_Tick_KindNN, Gabyou/TaruItem kind ranges,
  DbgSceneNN, clMnSystem01, clResultTypeNN, clRsContinue00, TitleCheck_*,
  CourseEnvironment_RenderSubsystemPass2/4 (the pass argument).
- SDK, MusyX and Triforce library names kept as the libraries spell them
  (DVDCmd65Sync, cbForCmd67Sync, sndFXCtrl14, TRKTargetAccessExtended1 ...).
- CarObject (and its clCarObject copy): flag21 -> keepWheelState, spd0/1/2 ->
  steerInput/accelInput/brakeInput, gateA8 -> raceStarted, boostArmedB0 ->
  hopping, perfectGateB1 -> drifting, boostTimer -> driftTime, airTimerB8 ->
  airTime, airCapBC -> airTimeLimit, timerC0/C4 -> wallHitCooldown/
  kartHitCooldown, smoothBonusCC -> coinBonusSmoothed, aiTimerD0 ->
  itemHitCooldown, flagD5 -> rocketStart, aiTimer -> startFrames,
  driftFlagDC -> boosting, boostCounterE0 -> boostBlend, decayE4 ->
  rumbleSign, inputE8 -> shownSteering, prevSyncF0 -> prevRank, inWarpF4 ->
  inWarpZone, slowTimerF8 -> rumbleCooldown, fellOffFC -> fellOff,
  coinBonusEnabledFE -> coinBonusEnabled, renderGateFF -> coinJumpEnabled,
  driftTimer10C -> engineVolume.
- BackupData: itemButton2000/itemButton400 -> itemButtonBlue/itemButtonRed
  (the ITEM BUTTON setting shows BLUE, RED or BLUE&RED); clButtonChecker:
  button2000/button400 -> bluePressed/redPressed.
- clCGameMR: m60 -> coinBurst. ItemEffectBus: timer28 -> slipYawRate.
- RaceContextSlot: the alias unions go; word08/word0C/index84/index90 ->
  phase/modeTimer/driverIndex/target (word9C, indexAC, payloadB4, wordB8 dropped).
- TripleBladeRing: phase0 -> masterPhase. BackupData: b2F -> seGain.
  clMnSetting: flag194 -> standalone.
- BackupData: freeSlot4 -> freeCardRewrite (credit mode 4 is the card rewrite);
  PlayStats: renewOrSlot4 -> freeCardServices.
