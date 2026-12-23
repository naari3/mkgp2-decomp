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
ModelHandle_SetInstance	SetInstance__11ModelHandleFP10clNormal3D
ModelHandle_DecRefcountToZero	DecRefcountToZero__11ModelHandleFv
ModelHandle_IncRefcount	IncRefcount__11ModelHandleFv
ModelHandle_GetInstance	GetInstance__11ModelHandleFv
ModelHandle_GetArchive	GetArchive__11ModelHandleFv
SpriteHandle_Draw	Draw__12SpriteHandleFv
SpriteHandle_UpdateClipFlags	UpdateClipFlags__12SpriteHandleFv
clItemBox_IsPickedUp	IsPickedUp__9clItemBoxFv
clItemBox_ResetTimer	ResetTimer__9clItemBoxFv
Occluder_Init	Init__8OccluderFPC4Vec3PC4Vec3PC4Vec3PC4Vec3
FaceDrawModel_Draw	Draw__13FaceDrawModelFv
ItemAliasSprite_SetItem	SetItem__15ItemAliasSpriteFi
ResCtrl_IsOnScreen	IsOnScreen__7ResCtrlFv
clAreaData_Append	Append__10clAreaDataFP10clAreaData
JumpGauge_Update	Update__9JumpGaugeFP11clCarObject
LandingGrid_Update	Update__11LandingGridFv
clCSOrgKartModel_SetViewOffset	SetViewOffset__16clCSOrgKartModelFff
HudManager_ShowTimeUp	ShowTimeUp__10HudManagerFv
HudManager_ShowChallengeResult	ShowChallengeResult__10HudManagerFUcii
HudManager_ShowFinish	ShowFinish__10HudManagerFv
HudManager_ShowFinalLap	ShowFinalLap__10HudManagerFv
HudManager_SetCoinCount	SetCoinCount__10HudManagerFi
HudManager_SetBestLapTime	SetBestLapTime__10HudManagerFf
HudManager_ResultOverlayDone	ResultOverlayDone__10HudManagerCFv
DefeatDemo_Update	Update__10DefeatDemoFv
BossKoopa_UpdateAnim	UpdateAnim__9BossKoopaFv
KoopaFireball_Update	Update__13KoopaFireballFv
RefillChoice_Update	Update__12RefillChoiceFv
RefillChoice_MoveCursor	MoveCursor__12RefillChoiceFi
ItemSelectChildSprite_ApplyLayout	ApplyLayout__21ItemSelectChildSpriteFi
ItemSelectChildSprite_OnItemDecided	OnItemDecided__21ItemSelectChildSpriteFv
ItemSelectChildSprite_OnRouletteStart	OnRouletteStart__21ItemSelectChildSpriteFv
ItemSelectChildSprite_SetItem	SetItem__21ItemSelectChildSpriteFiUc
ItemSelectChildSprite_Draw	Draw__21ItemSelectChildSpriteFv
ItemSelectChildSprite_Update	Update__21ItemSelectChildSpriteFi
```

## Symbols of member functions that had free-function names (12-23)

These were member functions (or constructors and destructors) in the source
already; only config/GNLJ82/symbols.txt called them by a free-function name,
through a "mangled": "Alias" line in tools/extab_user_renames.json. The
symbol is the mangled name now, and those lines are gone. No source calls
the old names (the unused declarations that spelled some of them went too).
Old name, then the symbol:

```
FloatCntSchedule_Append	Append__18clFloatCntScheduleFif
EnemyRunType2_CalcSteering	CalcSteering__15clEnemyRunType2Ff
EnemyRunType1_CalcSteering	CalcSteering__15clEnemyRunType1Ff
EnemyRun_BaseInit	__ct__19clEnemyRunInterfaceFiiiii
AI_GrantItem	GrantItem__12clEnemyThinkFiUc
AI_Collide	Collide__12clEnemyThinkFP10KartDriver
AI_ApplyIncomingItem	ApplyIncomingItem__12clEnemyThinkFP10ItemObjecti
AI_KartInit	__ct__12clEnemyThinkFiiii
clFlowItemSelect_CommitSlotAnim	CommitSlotAnim__14clFlowRouletteFii
GameModeBase_FrameUpdate	Update__10clGameMainFv
FrameSelection_Confirm	Confirm__12clFlowNamcamFv
SeqMenuScene_Init	__ct__6clMenuFP9MenuEntry
Jyugemu_ReverseFlag_Ctor	__ct__18JyugemuReverseFlagFPv
DebrisBurst_ctor	__ct__12CastleDebrisFv
DebrisBurst_Destroy	__dt__12CastleDebrisFv
ItemSelectState_Init	__ct__15ItemSelectStateFv
ItemGridState_Init	__ct__13ItemGridStateFv
ShadowAreaEntry_Ctor	__ct__15ShadowAreaEntryFv
clFlowKart_Update	Update__10clFlowKartFv
clFlowKart_UpdateDisplay	UpdateDisplay__10clFlowKartFi
clFlowKart_HandleConfirm	HandleConfirm__10clFlowKartFv
ActionLock_Dtor	__dt__5ESSclFv
ActionVibrate_Dtor	__dt__5ESShaFv
ActionViscosity_Dtor	__dt__5ESSplFv
ActionSplit_Dtor	__dt__5ESVisFv
ActionShake_Dtor	__dt__5ESVibFv
ActionInputViscosity_Dtor	__dt__5ESLckFv
ActionScale_Dtor	__dt__5ESRngFv
ActionDelay_Dtor	__dt__5ESDlyFv
SceneRender_DrawObjectWithLights	Exec__8clShadowFv
FlowFaderF_ctor	__ct__14clFloatCounterFv
CollisionMgr_ctor	__ct__16clObjCollCheckerFv
PtrVec_ctor	__ct__6PtrVecFv
PtrVec_erase	erase__6PtrVecFPP15CollisionObject
clMnSystem01Battle_Draw	Draw__18clMnSystem01BattleFv
clMnSystem01Battle_Update	Update__18clMnSystem01BattleFv
clMnSystem01Battle_OnTaskDone	OnTaskDone__18clMnSystem01BattleFi
clMnSystem01Battle_Destroy	Destroy__18clMnSystem01BattleFv
PoseChar_ctor	__ct__8PoseCharFiiPC4Vec3PC4Vec3Pf
PoseChar_DrawScaled	DrawScaled__8PoseCharFv
PoseChar_Draw	Draw__8PoseCharFv
Sci2Card_Init	__ct__8Sci2CardFv
cLNormal3DWrap_Slot_Dtor	__dt__19cLNormal3DWrap_SlotFv
ModelHandle_Init	__ct__11ModelHandleFPCcP10clNormal3D
clRsContinueTask_Select	Select__16clRsContinueTaskFv
clRsContinueTask_Cancel	Cancel__16clRsContinueTaskFv
clRsContinueTask_Confirm	Confirm__16clRsContinueTaskFv
clRsContinueTaskBT_Select	Select__18clRsContinueTaskBTFv
clRsContinueTaskBT_Cancel	Cancel__18clRsContinueTaskBTFv
clRsContinueTaskBT_Confirm	Confirm__18clRsContinueTaskBTFv
clRsContinueTaskBT_Update	Update__18clRsContinueTaskBTFv
clRsContinueTaskBT_Draw	Draw__18clRsContinueTaskBTFv
RoundResult_Delete	__dl__11RoundResultFPv
clRubDisp_ctor	__ct__9clRubDispFv
clRubStar_Refresh	Refresh__9clRubStarFv
clStartGo_Update	Update__9clStartGoFv
clStartGo_Draw	Draw__9clStartGoFv
clStartNum_Update	Update__10clStartNumFv
clStartNum_Draw	Draw__10clStartNumFv
HudManager_HideAll	HideAll__10HudManagerFv
clItemViewer_dtor	__dt__12clItemViewerFv
clFlowFigureBT_Step	Step__14clFlowFigureBTFv
clFlowFigureBT_Draw	Draw__14clFlowFigureBTFv
clFlowFigureBT_Update	Update__14clFlowFigureBTFv
clFlowEntryBT_Step	Step__13clFlowEntryBTFv
clFlowEntryBT_Draw	Draw__13clFlowEntryBTFv
clFlowEntryBT_Update	Update__13clFlowEntryBTFv
clCGameDemoDN_Draw	Draw__13clCGameDemoDNFv
clCGameDemoDN_Update	Update__13clCGameDemoDNFv
clCSSceneAccoladeTA_ctor	__ct__19clCSSceneAccoladeTAFv
RecordBanner_ctor	__ct__12RecordBannerFv
NextWnd_Count	Count__7NextWndFv
ItemWnd_Open	Open__7ItemWndFv
ItemWnd_Setup	Setup__7ItemWndFiP10MilageItem
ItemWnd_ShowItem	ShowItem__7ItemWndFv
ItemWnd_ShowKart	ShowKart__7ItemWndFv
ItemWnd_ShowOther	ShowOther__7ItemWndFv
ItemWnd_ShowTicket	ShowTicket__7ItemWndFv
NextWnd_Start	Start__7NextWndFi
CoinResultScene_Init	__ct__19clCSSceneCoinMilageFv
ItemWnd_ctor	__ct__7ItemWndFv
NextWnd_ctor	__ct__7NextWndFv
NetJoinPopup_Draw	Draw__12NetJoinPopupFv
NetJoinPopup_Update	Update__12NetJoinPopupFv
NetJoinPopup_dtor	__dt__12NetJoinPopupFv
NetJoinPopup_ctor	__ct__12NetJoinPopupFv
clCGameDemoMR_Draw	Draw__13clCGameDemoMRFv
clCGameDemoMR_Update	Update__13clCGameDemoMRFv
SprScene_Draw	Draw__8SprSceneFUiUiUifffffffff
TimeTrial_Render	Draw__9clCGameDKFv
CGameCoin_Update	Update__9clCGameKPFv
CGameCoin_Draw	Draw__9clCGameKPFv
SuikaBall_Render	Draw__9clCGameMRFv
SuikaBall_Update	Update__9clCGameMRFv
clEFacePoly_Update	Update__11clEFacePolyFv
clEFacePoly_ctor	__ct__11clEFacePolyFP10KartDriveriii
clEFacePolyEffect_Start	Start__17clEFacePolyEffectFi
clENo3D_Draw	Draw__7clENo3DFv
clENo3D_SetPos	SetPos__7clENo3DFPCf
clENo3D_ctor	__ct__7clENo3DFP10KartDriveri
clRsCardT1_CheckErrors	CheckErrors__10clRsCardT1Fv
clRsCardT1_DrawError	DrawError__10clRsCardT1Fv
clRsCard_Receipt	Receipt__8clRsCardFv
clRsCard_Result	Result__8clRsCardFv
clRsCard_Name	Name__8clRsCardFv
clRsCard_Select	Select__8clRsCardFv
clRsCard_Initial	Initial__8clRsCardFv
clFlowCourse_Dtor	__dt__12clFlowCourseFv
clMnTaskManager_Draw	Draw__15clMnTaskManagerFv
clMnTaskManager_Sort	Sort__15clMnTaskManagerFv
clMnTaskManager_Update	Update__15clMnTaskManagerFv
clDrawMan_NodePool_Free	__dt__8DrawNodeFv
clDrawMan_Buckets_Free	__dt__10DrawBucketFv
clMapAnimManager_Dtor	__dt__16clMapAnimManagerFv
clMrrItem_ctor	__ct__9clMrrItemFP10KartDriveriPv
WarpZone_CalcEdgeVectors	__ct__8WarpZoneFPC8WarpNode
clMnCardT02_Save	Save__11clMnCardT02Fv
clMnCardT02_Eject	Eject__11clMnCardT02Fv
clMnCardT02_Select	Select__11clMnCardT02Fv
PairHolder_dtor	__dt__10PairHolderFv
TripleHolder_dtor	__dt__12TripleHolderFv
clCSSceneGetTitle_Destroy	Destroy__17clCSSceneGetTitleFv
clCSSceneGetTitle_Update	Update__17clCSSceneGetTitleFv
clCSSceneGetTitle_Draw	Draw__17clCSSceneGetTitleFv
clFlowCCBattle_Unk14	Unk14__14clFlowCCBattleFv
clFlowCCGP_Unk14	Unk14__10clFlowCCGPFv
clFlowCCCharaItem_Unk14	Unk14__17clFlowCCCharaItemFv
clFlowCCItem_Unk14	Unk14__12clFlowCCItemFv
clFlowCCDate_Unk14	Unk14__12clFlowCCDateFv
ServiceMenu_Init	__ct__10clTestModeFi
clMnCardT00_PrintCard	PrintCard__11clMnCardT00Fv
clMnCardT00_CleanCard	CleanCard__11clMnCardT00Fv
clRaceCountNum_Update	Update__14clRaceCountNumFv
clRaceCountNum_Finish	Finish__14clRaceCountNumFv
clRaceCountNum_Draw	Draw__14clRaceCountNumFv
clMnCard_Destroy	Destroy__8clMnCardFv
clMnCard_Update	Update__8clMnCardFv
clMnCard_Draw	Draw__8clMnCardFv
clMnCardT0_Start	Start__10clMnCardT0Fv
clMnCardT0_Advance	Advance__10clMnCardT0Fv
clMnCardT01_FadeIn	FadeIn__11clMnCardT01Fv
clMnCardT01_FadeOut	FadeOut__11clMnCardT01Fv
clMnCardT01_Select	Select__11clMnCardT01Fv
InputObj_GetSteering	GetSteering__12clInputJAMMAFv
InputObj_GetAccelerator	GetAccelerator__12clInputJAMMAFv
InputObj_GetBrake	GetBrake__12clInputJAMMAFv
InputObj_IsPressed	IsPressed__12clInputJAMMAFUi
InputObj_IsHeld	IsHeld__12clInputJAMMAFUi
InputObj_GetPressedMasked	GetPressed__12clInputJAMMAFUi
InputObj_GetHeldMasked	GetHeld__12clInputJAMMAFUi
JvsInput_PollAndUpdate	Poll__12clInputJAMMAFv
JvsInput_ClearBuffers	ClearBuffers__12clInputJAMMAFv
InputObj_Update_Stub	Update__16clInputInterfaceFv
InputObj_GetDefaultFloat	GetDefaultFloat__16clInputInterfaceFv
clHitReaction_ApplyIncomingItem	ApplyIncomingItem__13clHitReactionFP10ItemObjecti
clHitReaction_PlayHitSE	PlayHitSE__13clHitReactionFP10KartDriveri
clHitReaction_Collide	Collide__13clHitReactionFP10KartDriver
clHitReaction_Method3	Method3__13clHitReactionFv
clCSPartsYNWindow_IsReady	IsReady__17clCSPartsYNWindowFv
clCSPartsYNWindow_TickCountdown	Render__17clCSPartsYNWindowFv
clCSPartsYNWindow_DrawExtra	DrawExtra__17clCSPartsYNWindowFv
clEzMenu_TickTitleFadeIn	TickTitleFadeIn__8clEzMenuFv
clEzMenu_TickTitleWait	TickTitleWait__8clEzMenuFv
clEzMenu_TickTitleToSelect	TickTitleToSelect__8clEzMenuFv
clEzMenu_TickSelectToTitle	TickSelectToTitle__8clEzMenuFv
clEzMenu_TickSelectFadeIn	TickSelectFadeIn__8clEzMenuFv
clEzMenu_TickSelect	TickSelect__8clEzMenuFv
clEzMenu_TickSelectToOption	TickSelectToOption__8clEzMenuFv
clEzMenu_TickOptionToSelect	TickOptionToSelect__8clEzMenuFv
clEzMenu_TickOption	TickOption__8clEzMenuFv
clEzMenu_TickOptionToLevel	TickOptionToLevel__8clEzMenuFv
clEzMenu_TickLevelToOption	TickLevelToOption__8clEzMenuFv
clEzMenu_TickLevel	TickLevel__8clEzMenuFv
clEzMenu_TickLevelFadeOut	TickLevelFadeOut__8clEzMenuFv
clEzMenu_TickFinish	TickFinish__8clEzMenuFv
clEzMenu_DrawTitle	DrawTitle__8clEzMenuFv
clEzMenu_DrawTitleAndSelect	DrawTitleAndSelect__8clEzMenuFv
clEzMenu_DrawSelect	DrawSelect__8clEzMenuFv
clEzMenu_DrawSelectAndOption	DrawSelectAndOption__8clEzMenuFv
clEzMenu_DrawOption	DrawOption__8clEzMenuFv
clEzMenu_DrawOptionAndLevel	DrawOptionAndLevel__8clEzMenuFv
clEzMenu_DrawLevel	DrawLevel__8clEzMenuFv
clEzMenu_DrawNone	DrawNone__8clEzMenuFv
ItemHolder_Init	__ct__15clEnemyItemDeguFP10KartDriverP13TornadoEffectii
BattleScene_InitAndPromoteRole	__ct__14clRsContinue00Fv
DigitPanel_ctor	__ct__10DigitPanelFi
clItemBox_Ctor_XYZ	__ct__9clItemBoxFfff
clItemBoxResponder_DebrisParticle_Ctor	__ct__11BoxParticleFv
clItemBoxResponder_DebrisParticle_Dtor	__dt__11BoxParticleFv
clItemBox_Ctor_GroundSnap	__ct__9clItemBoxFff
clItemBox_Dtor	__dt__9clItemBoxFv
clItemBox_Tick	Tick__9clItemBoxFv
clItemBox_Draw	Draw__9clItemBoxFv
clItemBox_StepFn_PopOut	PopOut__9clItemBoxFv
clItemBox_StepFn_Bobbing	Bobbing__9clItemBoxFv
clItemBox_Debris	Debris__9clItemBoxFv
clItemBox_Idle	Idle__9clItemBoxFv
clItemBoxResponder_SpawnDebris	__ct__15DebrisResponderF9DebrisVec9DebrisVec
clItemBoxManager_Dtor	__dt__16clItemBoxManagerFv
KartItem_FindRearTarget_v1	FindRearTarget_v1__16RearTargetPickerFP10KartDriverP10RearTarget
KartItem_FindRearTarget_v2	FindRearTarget_v2__16RearTargetPickerFP10KartDriverP10RearTarget
KartItem_FindRearTarget_v3	FindRearTarget_v3__16RearTargetPickerFP10KartDriverP10RearTarget
PathFollower_dtor	__dt__16PathUser801DC29CFv
clMnYesNoWindow_Draw	Draw__15clMnYesNoWindowFv
clMnYesNoWindow_Update	Update__15clMnYesNoWindowFv
clMnCdAllow_Draw	Draw__11clMnCdAllowFv
clMnCdAllow_Update	Update__11clMnCdAllowFv
clMnCdAllowDraw_Draw	Draw__15clMnCdAllowDrawFv
clMnCdAllowDraw_Update	Update__15clMnCdAllowDrawFv
clMnSelNo_Draw	Draw__9clMnSelNoFv
clMnSelNo_Update	Update__9clMnSelNoFv
clMnSelNo_DrawLabel	DrawLabel__9clMnSelNoFv
clMnSelYes_Draw	Draw__10clMnSelYesFv
clMnYesNoInterface_Animate	Animate__18clMnYesNoInterfaceFv
clMnSelYes_Update	Update__10clMnSelYesFv
clMnSelYes_DrawCredits	DrawCredits__10clMnSelYesFv
clMnSelYes_DrawLabel	DrawLabel__10clMnSelYesFv
PcbListener_Init	__ct__11PcbListenerFv
SpritePairOwner_ctor	__ct__15SpritePairOwnerFiiiii
CreditHud_ctor	__ct__9CreditHudFi
clCSSceneCardBrowse_Destroy	Destroy__19clCSSceneCardBrowseFv
clCSSceneCardBrowse_Update	Update__19clCSSceneCardBrowseFv
clCSSceneCardBrowse_Draw	Draw__19clCSSceneCardBrowseFv
EffectHandle_ctor	__ct__12EffectHandleFv
CObj_GlobalProjPushFrame	Render__8clCameraFv
CObj_RenderPass_Execute	Ready__8clCameraFv
BananaPositionData_Init	__ct__11BananaFieldFi
BiribiriLand_Update	Update__9clCGamePCFv
DisplayStruct_Init	Init__10KartDriverFv
DriveBehavior_ctor	__ct__13DriveBehaviorFPvPv
EnemyRunType1_Init	__ct__15clEnemyRunType1Fiiiii
EnemyRunType2_Init	__ct__15clEnemyRunType2Fiiiii
FinalLapBanner_Init	__ct__14FinalLapBannerFPv
FlowFaderI_ctor	__ct__12clIntCounterFv
GameModeBase_FrameUpdate2	Draw__10clGameMainFv
HUD_Init	__ct__11HUDInitViewFi
ISESlot_Construct	__ct__7ISESlotFv
InitializeFrameSelection	__ct__13clFlowProcessFv
Jyugemu_Flag_Ctor	__ct__11JyugemuFlagFP8clCamera
KartDriver_New_Empty	__ct__10KartDriverFv
LBuf_ctor	__as__13SpriteTex801FFRC13SpriteTex801F
MiniGame_CoinChallenge_Update	Update__9clCGameYIFv
NokoNokoChallenge_Update	Update__9clCGameDKFv
PathFollower_Init	__ct__12PathFollowerFP10KartDriveri
PathManager_Init	__ct__11PathManagerFPvP9CarObjectPvPfPfPf
RaceScene_FrameUpdate	Update__12clGameSingleFv
RaceScene_RenderPass	Draw__12clGameSingleFv
ReverseChallenge_Render	Draw__9clCGameWCFv
ReverseChallenge_Update	Update__9clCGameWCFv
RivalRun_Draw	Draw__9clCGameRBFv
RivalRun_RivalInit	__ct__7RIRivalFP11PathManageriPv
RivalRun_Update	Update__9clCGameRBFv
ScoreDisplay_Init	__ct__9CoinIconsFi
SpriteAnimHandle_Create	__ct__16SpriteAnimHandleFi
SteerMgr_dtor	__dt__8SteerMgrFv
SteeringMgr_Init	__ct__8SteerMgrFP10KartDriverPv
StrPcb_Init	__ct__6StrPcbFi
TPLHolder_ctor	__ct__9TPLHolderFPCc
clCSAnim_dtor	__dt__8clCSAnimFv
clCSSceneCardBrowse_ctor	__ct__19clCSSceneCardBrowseFv
clFlowCard_Update	Update__10clFlowCardFv
clFlowChara_Destructor	__dt__11clFlowCharaFv
clFlowChara_Update	Update__11clFlowCharaFv
clItemBox_TransitionToDebris	TransitionToDebris__9clItemBoxFfff
clMapAnimManager_Ctor	__ct__16clMapAnimManagerFv
clPathNode_Append	Append__10clPathNodeFP10clPathNode
__sinit_StrPcbDevice_c	__sinit_StrPcbDevice_cpp
clRubStar_OnItem	OnItem__9clRubStarFiP10KartDriver
clRubStar_Update	Update__9clRubStarFv
clShadow_AddObject	AddObject__8clShadowFPv
clShadow_DeleteObject	DeleteObject__8clShadowFPv
clCrsDisp_SetPath	SetPath__9clCrsDispFP11PathManager
RnkDisp_SetPosition	SetPosition__9clRnkDispFi
LapDisp_SetTotalLaps	SetTotalLaps__9clLapDispFi
LapDisp_SetCurrentLap	SetCurrentLap__9clLapDispFi
HudManager_DrawAll	DrawAll__10HudManagerFv
ItemHolder_GetEffectCategory	GetEffectCategory__15clEnemyItemDeguFv
ItemHolder_GetItemType	GetItemType__15clEnemyItemDeguFv
ItemHolder_HasItem	HasItem__15clEnemyItemDeguFv
ItemHolder_SetItem	SetItem__15clEnemyItemDeguFii
ItemHolder_Update	Tick__15clEnemyItemDeguFv
JvsInput_ResetCalibration	Initialize__12clInputJAMMAFv
InputMgr_TeardownStub	Finalize__12clInputJAMMAFv
clCSPartsPlatform_Spawn	Spawn__17clCSPartsPlatformFii
clMnCardInfo_CopyName	CopyName__12clMnCardInfoFPv
clMnCardInfo_IncCardCheckCount	IncCardCheckCount__12clMnCardInfoFv
clMnCardInfo_Reset	Reset__12clMnCardInfoFv
FlashFx_Draw	Draw__7FlashFxFv
FlashFx_FadeOut	FadeOut__7FlashFxFv
FlashFx_Hide	Hide__7FlashFxFv
FlashFx_Restart	Restart__7FlashFxFv
FlashFx_Show	Show__7FlashFxFv
FlashFx_Update	Update__7FlashFxFv
DigitPanel_Update	Update__10DigitPanelFv
CollisionMgr_Add	Add__16clObjCollCheckerFP15CollisionObjecti
Jyugemu_Flag_Dtor	__dt__11JyugemuFlagFv
Jyugemu_ReverseFlag_Dtor	__dt__18JyugemuReverseFlagFv
AI_SystemInit	__ct__8AISystemFP11PathManagerP16clObjCollCheckeri
AI_CalcVSTargetSpeed	CalcTargetSpeed__20clEnemyThinkBoxVScliFi
AI_CalcTargetSpeed_PairTracking	CalcTargetSpeed__20clEnemyThinkBoxVSsvrFi
AI_CalcGPTargetSpeed	CalcTargetSpeed__24clEnemyThinkBoxGrandPrixFi
AI_PerKartUpdate	UpdateKart__24clEnemyThinkBoxGrandPrixFi
AI_UpdatePerFrameState	Update__24clEnemyThinkBoxGrandPrixFv
KartInfoPanel_Construct	__ct__13KartInfoPanelFi
HudResSet_ctor	__ct__9HudResSetFiii
ItemShowcase_ctor	__ct__12ItemShowcaseFi
RainScreen_Dtor	__dt__10RainScreenFv
DistanceSwitchList_Destroy	__dt__10SwitchListFv
clCSAnim_ctor	__ct__8clCSAnimFiiiPCvi
RivalRun_RivalAIUpdate	Update__7RIRivalFv
RivalRun_UpdatePathFollower	Update__14RRPathFollowerFPC6RRVec3
RivalRun_RivalTactics	Tactics__7RIRivalFv
RivalRun_CalcPathDistance	CalcDistance__14RRPathFollowerFP6RRVec3P6RRVec3
RivalRun_PathFollowerInit	__ct__14RRPathFollowerFPC6RRVec3
clFlowCup_Draw	Draw__9clFlowCupFv
clFlowCup_Update	Update__9clFlowCupFv
clFlowCup_Dtor	__dt__9clFlowCupFv
clRsCardT1_Finish	Finish__10clRsCardT1Fv
clRsCardT1_Update	Update__10clRsCardT1Fv
clRsCardT1_Draw	Draw__10clRsCardT1Fv
clRsCard_dtor	__dt__8clRsCardFv
clRsCard_Draw	Draw__8clRsCardFv
clRsCard_Update	Update__8clRsCardFv
clRsCard_Destroy	Destroy__8clRsCardFv
LObjList_Destroy	__dt__8LObjListFv
SceneModel_Init	__ct__8LObjListFPCcUc
CObj_DebugVizPathFlush	DebugFlush__8clCameraFv
KartItem_PlayHitSE_DifferentVictim	PlayHitSE__11clCarObjectFP10KartDriveri
CarObject_OnItemHit	ApplyIncomingItem__11clCarObjectFP10ItemObjecti
KartItem_Dtor	__dt__11clCarObjectFv
CarObjectManager_Dtor	__dt__12clCollPlayerFv
clCarObject_dtor	@12@__dt__11clCarObjectFv
KartItem_PlayHitSE_DifferentVictim_AdjThunk	@12@PlayHitSE__11clCarObjectFP10KartDriveri
KartItem_ApplyEffectToVictim_AdjThunk	@12@ApplyIncomingItem__11clCarObjectFP10ItemObjecti
KartItem_TryDropCoinsAndPlaySE	GrantItem__11clCarObjectFiUc (now a member, car.cpp)
KartItem_TryCancelIfDropAllowed	CancelItem__11clCarObjectFv (now a member, car.cpp)
KartItem_TryDropCoinsAndPlaySE_AdjThunk	@12@GrantItem__11clCarObjectFiUc
clCarObject_CancelItem	@12@CancelItem__11clCarObjectFv
KartItem_ApplyImpactReflectAndDampVelocity	Respond__11clCarObjectFPfPfPf (now a member, car.cpp)
KartItem_OnKartHit	Collide__11clCarObjectFP10KartDriver (now a member, car.cpp)
clCarObject_Collide	@12@Collide__11clCarObjectFP10KartDriver
WarpAutoRun_Init	__ct__11WarpAutoRunFb
Free_IfOwnedShort	__dt__11WarpAutoRunFv
InputCmd_Init	__ct__8InputCmdFi
KartMovement_Dtor	__dt__12KartMovementFv
clItemBoxResponder_Ctor	__ct__18clItemBoxResponderFPf
clHitReaction_Init	__ct__13clHitReactionFv
EffectSteering_Ctor	__ct__14EffectSteeringFP11clCarObjectUc
KartItemSubObject_Dtor	__dt__12C7ItemOwnersFv
KartItemSubObject_Ctor	__ct__12C7ItemOwnersFPv
EffectSpeed_Init	__ct__14SpeedInitOwnerFPv
EffectSpeed_Dtor	__dt__14SpeedInitOwnerFv
InputCmd_Dtor	__dt__8InputCmdFv
PlayCamera_Init	__ct__12clPlayCameraFiiiP12KartMovementUcUcUcf
PlayCamera_Dtor	__dt__12clPlayCameraFv
__ct__11HUDInitViewFi	__ct__10HudManagerFP11PathManager
HudManager_dtor	__dt__10HudManagerFv
BossKoopa_Init	__ct__9BossKoopaFii
CGameCoin_InitDefeatDemo	__ct__10DefeatDemoFv
CoinParticle_Update	Update__13clCGameKPCoinFv
CoinParticle_Draw	Draw__13clCGameKPCoinFv
RefillChoice_ctor	__ct__12RefillChoiceFv
LampTester_Select	Select__12clAdjustmentFi
LampTester_Update	Update__12clAdjustmentFv
LampTester_Draw	Draw__12clAdjustmentFv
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

## AM library data (12-23, lane 1)

- acsocket.c: acsocket_nm7_bss_806992A0 -> g_acSockRxBounce,
  acsocket_nm6_bss_8069D2A0 -> g_acSockTxBounce, acsocket_nm7_bss_806A12A0 ->
  g_acSockBuf, acsocket_nm7_bss_806A14A0 -> g_acSockState (the RxBounce,
  TxBounce, Buf, State macros of acsocket_private.h).
- amnet.c: amnet_nm3_bss_80693940 -> g_amNetLog, amnet_nm3_bss_806D1E40 ->
  g_amNetLogPos (the LOG() ring), lbl_806DC930 -> kAmMediaBoardIds.
- amcoin: lbl_806DC920 -> kAmCoinFmtCredit, lbl_806DC928 ->
  kAmCoinFmtCoinsPerCredit.
- amsock.c: the request parameters a0..a4 have their socket names (domain,
  type, protocol, s, buf, len, flags, addr, addrlen, backlog, nfds, readfds,
  writefds, exceptfds, tv, str, netmask); no symbol changed.
- acSetTimeOuts / NetSock_SetTimeOuts parameters a0..a3 -> s, sendTimeout,
  recvTimeout, connectTimeout (the PcbConn.cpp callers); AmSys_ExiAcquire /
  AmSys_ExiRelease a0, a1 -> chan, dev (exi_connect2's). NetLinkA (amsrv):
  unk18/unk1C -> alignTx/alignRx (set to 1 like AcState's), unk30 -> id.
- sysdolphin (12-23, lane 1): mtx.c data mtx_bss_806CE740 / mtx_bss_806CE76C ->
  vec_alloc_data / mtx_alloc_data (the source called them HSD_Mtx_804C2310 /
  HSD_Mtx_804C233C; same pattern as aobj_alloc_data etc.); texpdag.c
  texpdag_nm1_data_806D0F68 -> zero_arg (the {ZERO, HSD_TE_0} input that
  SimplifySrc puts in place of a folded source). Parameter names in
  state_cache.c (the GX names: enable, func, update, comp0, ref0, op, ...),
  mtx.c, texpdag.c and spline.c, and m2c locals in aobj/fobj/jobj/spline.
- sysdolphin data (12-23, lane 1): aobj.c HSD_AObj_804D762C / HSD_AObj_804D7630
  -> aobj_still_count / aobj_running_count (AObjs updated with and without
  AOBJ_NO_ANIM; end callbacks run when only still ones were seen); tobj.c
  HSD_TObjSetupTextureCoordGen_data_806D0C90 / _bss_806CCF80 ->
  pos_texgen_coord / pos_texgen_mtx, HSD_TObjSetupTextureCoordGen_data_804FBAAC
  -> bump_texgen, TObjSetupMtx_data_804FBA7C -> const_st_mtx; texp.c
  TExpAssignReg_data_804FDBC4 -> alpha_reg_args; cobj.c
  upvec2roll_data_804FC5A0 / _804FC5AC -> upvec2roll_orig / upvec2roll_uy
  (the `orig` and `uy` of cobj_private.h), CObjLoad_data_804FC5F0 ->
  cobjload_default_up.
- initialize.c HSD_Init_804D5E1C -> light_black; jobj.c statics
  HSD_JObj_803B94C4 / HSD_JObj_803B94D0 -> zero_vec / unit_scale (symbols.txt
  `zero_vec$3074`); robj.c HSD_RObj_80406E74 -> col_scale_tracks (the three
  track ids fed with the matrix column lengths). These were Melee addresses.
- NetResetState (include/triforce/net_reset_state.h, 12-23 lane 1): the block
  at g_amNet + 0x24 that Net_GetResetState returns. NetState's param, pad28,
  cb[4] and pad3C became `NetResetState rs` (status, memBase, cb[4], kind,
  error, word20..28); amsrv.c's `u32* base` indexing and acLib's partial
  `ResetState` struct use it (ResetState is gone). Net_GetResetState now
  returns NetResetState*.
- car.cpp (12-23, lane 1): the kart's speed effect is SpeedInitOwner (ef_speed.cpp)
  in clCarObject.h and CarObject.h too, not EffectSpeed; symbol
  __dt__20AIOwn<11EffectSpeed>Fv -> __dt__23AIOwn<14SpeedInitOwner>Fv.
- car.cpp: its CarSubObject view is C7ItemOwners (CarBodyDamage.cpp), constructor (void *kart); symbol
  __dt__21AIOwn<12CarSubObject>Fv -> __dt__21AIOwn<12C7ItemOwners>Fv where it appears.
- include/game/types/ClStr.h: ClStr is now a typedef of std::_RefCountedPtr<char, std::_Array<char> >
  (MSL); car.cpp calls its constructor as __ct__Q23std34_RefCountedPtr<c,Q23std9_Array<c>>FPc
  (bound to SharedPtr_Init until STLContainer.cpp carries that name).
- car.cpp (12-23, lane 1): the camera is clPlayCamera (types/clPlayCamera.h):
  AIOwn<clPlayCamera>, symbol __dt__19AIOwn<10PlayCamera>Fv ->
  __dt__21AIOwn<12clPlayCamera>Fv; KartEffectFadeTransit's constructor takes a
  clPlayCamera*. clCarObject's constructor takes camArg as unsigned char (the
  camera constructor's isPlayer; the target passes it unmasked), so its
  symbol alias is __ct__11clCarObjectFiifffiiUciUcUc (CarObject_Init).
  Most of car.cpp's former C blocks (HandleObstacleHit .. KartItem_Tick, the
  hand extab tables) are compiled as C++ now; the prototype block, the
  CarObject_FrameUpdate alone (compiled as C++ it makes CmuQuat's weak
  dtor get an extab entry) and the tail stay C. The ItemEffect_* block followed
  later: ItemEffect_Trap/_Projectile copy their id/flag pair through the
  shared IdFlagPair (a function-local struct type is copied differently in
  C++).
- car.cpp (12-23, lane 1): the kart's accessors are clCarObject members;
  their symbols keep the C names through json aliases, so no caller or
  symbols.txt line changed: GetCurrentSpeed (KartItem_GetCurrentSpeedWithBonus),
  GetTransformMatrix, GetMovement (CarObject_GetKartMovementPtr), GetTornado
  (KartItem_GetCarObjectSoundCh), GetDriver (CarObject_GetRenderObj),
  IsInWarpZone, IsAirborne, IsJumping (KartItem_IsJumping), ResetWheel
  (KartItem_ResetStrPcbToIdle), SetWheelPosition / SetWheelVibration /
  SetWheelDamper / SetWheelForce (KartItem_SetStrPcb*). CarObject_GetDrift
  stays free (its __restrict parameters keep the load order).
- car.cpp (12-23, lane 1), second batch of clCarObject members with C-name
  aliases: GetBoostLevel, GetSpeedRatio (CarObject_CalcSpeedRatio),
  SetGripScale (KartMovement_SetMueScale), SetSpeedScale
  (KartMovement_SetSpeedScale), SetVelocity (KartItem_SetCarVelocityVec3),
  SetTireColorY (KartItem_StopCarObjectSE), TryHop
  (KartItem_TryArmBoostOnLanding), SetMaxFallSpeed, SetYaw, SetPosition,
  SetMatrix, SetRotation. KartItem_GetMaxSpeedWithBonus stays free (as a
  member its loop gets other registers).
- car.cpp (12-23, lane 1): the head of the unit (ItemUse_Gateway, the
  CoinEvent_* functions, the extern declarations and the item tables) is
  C++ inside `extern "C"` (MWCC only; c_region.h covers the host). Three
  things changed for it: the .sbss globals are declared in address order
  (C lays them out backwards, C++ forwards), ObstacleHitEvent is one union
  block (`evt->head.kind8`) and IdFlagPair is `int v[2]`, so that C++
  copies them as a whole like C did, and the open prototypes
  (`extern void Foo();`) of constructors and destructors are gone.
  The prototype block before the definitions is C++ in `extern "C"` too;
  what stays C is CarObject_FrameUpdate and the tail (docs/thread_tips.md,
  "Weak inline functions in a .c unit with C++ regions") and the Vec3.h
  include at the top.
- car.cpp (12-23, lane 1): CarSubOwned and the C view ItemStateBlock are
  one type, ItemStateBlock (owner clCarObject*, guard AIOwn<C7ItemOwners>,
  curItemId, activeId, activeFlag). Symbol __dt__20AIOwn<11CarSubOwned>Fv ->
  __dt__23AIOwn<14ItemStateBlock>Fv. AIOwn (include/game/AIOwn.h) has
  operator-> and operator* now.
- car.cpp (12-23, lane 1): CarState50 -> ItemSecondaryLane and CarBlend4c ->
  ItemEffectTable (one type each, owner clCarObject*; ItemEffectTable's
  +0x4/+0x8 are `steering` (EffectSteering) and `speed` (SpeedInitOwner),
  formerly effectState/mediaReq). Symbols __dt__19AIOwn<10CarState50>Fv ->
  __dt__26AIOwn<17ItemSecondaryLane>Fv, __dt__19AIOwn<10CarBlend4c>Fv ->
  __dt__24AIOwn<15ItemEffectTable>Fv. Twelve calls still cast the owner to
  the C view CarObject (free functions that take CarObject*).
- car.cpp (12-23, lane 1): every function in the unit takes clCarObject*
  instead of the C view CarObject* (C linkage, so no symbol changed), except
  CarObject_FrameUpdate, which is still compiled as C. CarObject.h stays for
  that one function and for the other units.
- car.cpp (12-23, lane 1), third batch of clCarObject members with C-name
  aliases: PlaySE09 (KartItem_PlaySE_0x09), CancelEffects
  (KartItem_CancelActiveEffect), ApplyBoost (CarObject_ApplyDriftBoost),
  OnFallOff (KartItem_OnFallOffOrDeath), UpdateCamera
  (KartItem_UpdateShadowBillboardAndViewport), ApplyInputAI, ApplyInput,
  Render (KartItem_RenderPipelinedWithEffects), UpdateCoinBonus
  (CarObject_UpdateCoinSpeedBonus), ProcessWarp (CarObject_ProcessWarpAndDash),
  HandleObstacleHit, GetVelocity (KartItem_GetCarVelocityVec3).
- car.cpp (12-23, lane 1), fourth batch: SetReverse (CarObject_SetReverse),
  PlayCoinResultSE (CoinEvent_PlayResultSE), PlayCoinSE
  (CoinEvent_PlayAlternatingSE), PlayCoinMissSE (CoinEvent_PlaySE_0x13),
  ApplyImpact (KartItem_ApplyImpactImpulseAndRumble), Tick (KartItem_Tick),
  PerFrameStep (KartItem_PerFrameStep), MainUpdate (CarObject_MainUpdate).
  The hand-written extabindex entries name the members through
  `extern "C"` declarations of their mangled names, like Collide.
- car.cpp (12-23, lane 1): members of the kart's parts, with C-name aliases:
  ItemSecondaryLane::Handle (CarObject_HandleItemEffect),
  ItemEffectTable::Apply (ItemEffect_SelectAndDispatch_Wrap),
  ::SelectAndDispatch, ::OnHit (ItemEffect_OnHit), ::TickLanes
  (KartItem_TickActiveEffectsTwoLane), ::TickStatus
  (KartItem_TickStatusEffectsByFlag), ItemStateBlock::TryStart
  (ItemEffect_TryStartByCategory_Wrap).
  Then ItemStateBlock::TryStartByCategory, ::Explosion, ::Trap and
  ::Projectile (ItemEffect_*; their hand extabindex entries name the
  mangled symbols through extern "C" declarations).
  And clCarObject::UseItem (ItemUse_Gateway; ItemSelect.cpp calls the C name).
- car.cpp (12-23, lane 1): the C view CarObjectManager is gone;
  CarObjectManager_RunKartKartCollisionSweep is clCollPlayer::RunCollisionSweep
  (alias keeps the C name), clCollPlayer::f10 is `frame`.
- car.cpp (12-23, lane 1): ItemEffect_GenericHandler is
  ItemEffectTable::GenericHandler; its speed boost branch is a plain
  `owner->ApplyBoost(5, ...)` call (inlined by CW), which replaces the old
  reuse of `self` as the owner pointer.
