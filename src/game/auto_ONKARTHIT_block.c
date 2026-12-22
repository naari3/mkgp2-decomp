#include "game/types/c_region.h"
C_REGION_BEGIN
/* ---- was CarObject_Head.c (0x80049F3C) ---- */
/* The C part sees CarObject, KartDriver and ItemEffectBus through these views: KartDriver.h names
 * `struct clHitReaction` (and the others `struct KartDriver`), which as C tags would clash with the classes the
 * C++ part below defines. */
typedef struct CarKartView {
    char pad_000[0x1F8];
    /* 0x1F8 */ int chara;
    char pad_1FC[0x304 - 0x1FC];
    /* 0x304 */ struct CarItemBusView *itemBus;
} CarKartView;
typedef struct CarHeadView {
    /* 0x000 */ char pad_000[0x24];
    /* 0x024 */ void *soundCtrl;
    /* 0x028 */ void *movement;  /* KartMovement (kart physics) */
    /* 0x02C */ struct CarKartView *driver;
    /* 0x030 */ char pad_030[0xFD - 0x30];
    /* 0x0FD */ unsigned char coinSePending;  /* CoinEvent_PlayResultSE clears it */
    /* 0x0FE */ char pad_0FE[0x109 - 0xFE];
    /* 0x109 */ unsigned char resultSePlayed;  /* CoinEvent_PlayResultSE sets it */
} CarHeadView;

extern unsigned int g_playerCarObject;
extern signed char g_coinSeAlternateInit;
extern int g_coinSeAlternate;
/* The two coin pickup sounds, played in turn. */
int g_coinAlternatingSe[2] = { 7, 8 };

extern void KartMovement_SetReverse(void *, int);
extern void SoundObj_PlaySE(void *, int);
extern int WrapInRange(int, int, int);
extern void DebugOverlay_KartPhysics(void *physics);

#pragma exceptions on

void CarObject_SetReverse(CarHeadView *self, int v) {
    KartMovement_SetReverse(self->movement, v);
}

void CoinEvent_PlayResultSE(CarHeadView *self, int result) {
    int se;
    if (self->driver->chara == 12) {
        if (result == 0) se = 0x13; else se = 4;
    } else {
        if (result == 0) se = 0x13; else se = 0xf;
    }
    SoundObj_PlaySE(self->soundCtrl, se);
    self->resultSePlayed = 1;
    self->coinSePending = 0;
}

void CoinEvent_PlayAlternatingSE(CarHeadView *self) {
    if (g_coinSeAlternateInit == 0) {
        g_coinSeAlternate = 0;
        g_coinSeAlternateInit = 1;
    }
    g_coinSeAlternate = WrapInRange(g_coinSeAlternate + 1, 0, 1);
    SoundObj_PlaySE(self->soundCtrl, g_coinAlternatingSe[g_coinSeAlternate]);
}

void CoinEvent_PlaySE_0x13(CarHeadView *self) {
    SoundObj_PlaySE(self->soundCtrl, 0x13);
}

void DebugOverlay_KartPhysicsForLocalPlayer(void) {
    if (g_playerCarObject != 0) {
        DebugOverlay_KartPhysics(((CarHeadView *)g_playerCarObject)->movement);
    }
}
#pragma exceptions reset
/* ---- was ItemUse_Gateway.c (0x8004A0A4): reads this unit's pool (0.1f) ---- */
typedef struct CarItemBusView {
    char pad_00[0x10];
    /* 0x10 */ unsigned long long mask;
} CarItemBusView;

typedef struct ItemGuardHolder {
    unsigned char pad[4];
    void *guard;
} ItemGuardHolder;

typedef struct KartItemUser {
    unsigned char pad_00[0x10];
    int player;
    unsigned char pad_14[0x18];
    CarKartView *movement;
    unsigned char pad_30[0x10];
    ItemGuardHolder *guards;
    unsigned char pad_44[0xC];
    void *carObject;
    void *slot;
} KartItemUser;

extern void *g_rankLog;
extern unsigned char Field4NotMinusOne(void *);
extern unsigned char ItemStateGuard_IsActive(void *);
extern unsigned char KartMovement_CanReceiveItem(void *, int);
struct ItemSecondaryLane;
extern int CarObject_HandleItemEffect(struct ItemSecondaryLane *, int);
extern unsigned char RenderObj_UseItem(void *, unsigned char, unsigned char);
extern int ItemClass_GetFlagByte1(int id);
extern void RankLog_OnPlayerVictory(void *, int, int);

static inline unsigned char has_flag(CarItemBusView *flags, unsigned long long mask) {
    unsigned char result;

    if ((flags->mask & mask) == 0) {
        result = 0;
    } else {
        result = 1;
    }
    return result;
}

static inline void *rank_log(void) {
    void *log = g_rankLog;

    if (log == 0) {
        return 0;
    }
    return log;
}

int ItemUse_Gateway(KartItemUser *kart, int item, float distance) {
    int effect;
    unsigned char strong;
    unsigned char close;
    void *log;

    if (Field4NotMinusOne(kart->slot) == 1) {
        return 0;
    }
    if (has_flag(kart->movement->itemBus, 0x40000000) == 1) {
        return 0;
    }
    if (ItemStateGuard_IsActive(kart->guards->guard) == 1) {
        return 0;
    }
    if (item == 0x7D) {
        item = 0x17;
    }
    if (!KartMovement_CanReceiveItem(kart->movement, 1)) {
        return 0;
    }
    effect = CarObject_HandleItemEffect((struct ItemSecondaryLane *)kart->carObject, item);
    if (effect == 1) {
        return 0;
    }
    strong = 0;
    close = 0;
    if (effect == 2) {
        strong = 1;
    }
    if (distance < 0.1f) {
        close = 1;
    }
    if (!RenderObj_UseItem(kart->movement, strong, close)) {
        return 0;
    }
    log = rank_log();
    if (log != 0 && item < 0x115) {
        RankLog_OnPlayerVictory(log, kart->player, (signed char)ItemClass_GetFlagByte1(item));
    }
    return 1;
}


/* sdata symbols referenced from asm */
#include "game/types/size_t.h"
extern unsigned char lbl_806D27DC[8];
#include "game/singleton.h"
/*
 * dtk reversed-extab group `auto_KartItem_OnKartHit_text` bundle (1 TU, indivisible).
 * Functions with a plain extab entry get it from `#pragma exceptions on`;
 * the eleven whose entries carry cleanup actions (Vec3c_Dtor etc.) are
 * still emitted by hand via .extab_user/.extabindex_user, and
 * tools/extab_order.json interleaves the two sets.
 *
 * Phase 3a/3b probe: all fns held as asm_fn initially, promote 1 fn at a
 * time via sub-agent dispatch (asm_fn -> matched).
 *
 * Generated by `python tools/scaffold_mega_bundle.py --group auto_KartItem_OnKartHit_text`.
 * Re-run to regenerate; hand edits below this header may be overwritten.
 *
 * See docs/archive/per_fn_matching_strategy.md and docs/archive/large_extab_group_strategy.md.
 */

/* === extracted from auto_KartItem_OnKartHit_text === */
/* Copy into the TU between forward decls and function bodies; */
/* keep emit order = target section layout (do not sort). */

/* --- extern decls: branch callees (bl/b targets) --- */
/* Open prototype (`extern void Foo();`) accepts any call signature; */
/* refine if the real prototype matters for header consumers. */
extern void *Alloc(unsigned long);
extern void AudioChannel_DtorWithSeStop();
extern float *CObj_GetViewMatrix_Cached(void *scene);
extern void CameraEffect_Apply(void *cam, float v, int kind);
extern void Camera_RotateByYaw(void *cam, float yaw);
extern void CarObject_Dtor();
extern void CoinSystem_RemoveCoins(void *, int);
extern float CollisionTest_CalcPenetration(void *checker, void *a, void *b);
extern int DashZone_ProcessAutoRun(void *ctx, float x, float y, float z, float yaw);
extern void DebugPrintf(void *);
extern void EffectSpeed_ApplySpeedScale(void *req, float a, float b);
extern void EffectSpeed_Init();
extern float EffectSpeed_TickAndGet(void *obj);
extern void EffectSpeed_TickTimer(void *);
extern unsigned char EffectState_HasContent(void *effectState);
extern void EffectState_ReleaseAndClear(void *);
extern void EffectSteering_Ctor();
extern void EffectSteering_Dtor();
extern void EffectSteering_InitForDelay(void *, int, float);
extern void EffectSteering_InitForLock(void *, float, float);
extern void EffectSteering_InitForScale(void *, float, float);
extern void EffectSteering_InitForShake(void *, float, float, float, float);
extern void EffectSteering_InitForSplit(void *, int, float);
extern void EffectSteering_InitForVibrate(void *steer, float a, float b, float c);
extern void EffectSteering_InitForVibrate_Sub(void *, float, float);
extern void EffectSteering_InitForViscosity(void *, float, float, float, float, float, float);
extern void EffectSteering_InitForViscosity_Uniform(void *, float, float, float);
extern void EffectSteering_InputViscosity_SetFieldC(void *steer, float v);
extern void *AllocArray(unsigned long);
extern unsigned char Field4NotMinusOne(void *ctx);
extern void Free_IfOwnedShort();
extern void *GetCourseScene3D(void);
extern void *GetInputManager(void);
extern void GetKartParamBlock();
extern int GetKartStartSlot(int);
extern void InputCmd_Dtor();
extern unsigned char InputCmd_GetDetectedFlag(void *cmd);
extern void InputCmd_Init();
extern void InputCmd_PushSample(void *, int, float, float, float);
extern void InputCmd_SetCooldown(void *, int);
extern void InputCmd_TickAndDetectAndClear(void *);
extern void InputMgr_GetPlayer(void *, int);
extern void InterpolationStep(void *, float, float);
extern unsigned char IsAudioMutedItem(void *soundCtrl, int channel);
extern unsigned char IsRaceStarted(void);
extern int ItemClass_GetFlagByte1(int id);
extern void ItemEffectBus_ApplyItemConfirm(void *, int);
extern void ItemEffectBus_ApplyItemEventClear(void *, int);
extern void ItemEffectBus_ApplyItemEventSet(void *, int, int);
extern unsigned char ItemEffectBus_ArmTornadoAndQuery(void *bus, int id);
extern void ItemEffectBus_ClearByTable8(void *, int);
extern void ItemEffectBus_ClearMask(void *bus, unsigned long long mask);
extern void ItemEffectBus_OrMask(void *bus, unsigned long long mask);
extern void ItemEffectBus_RegisterBonkPosition(void *, float, float, float);
extern void ItemEffectBus_SnapshotAndClearSpawnFlags(void *);
extern void ItemEffectBus_SnapshotAndFullReset(void *);
extern void ItemEffectBus_TickTornadoCooldown(void *);
extern void ItemEffectDamp_TryArm(void *guard, float *vec, int mode, float accel, float scale, float k);
extern void ItemEffectImpact_TryArm(void *guard, float *vec, float *mtx, int mode);
extern void ItemEffect_BossGrab(void *guard, float *mtx, void *arg, int param);
extern void ItemEffect_TornadoLift(void *guard, float *mtx);
extern int ItemObject_GetByteAt0xEC(void *itemObj, int idx);
extern unsigned char ItemSelect_GiveItemOrQueueDrop(void *itemSelect, void *driver, int count, int flag);
extern unsigned char ItemSelect_OnDropAllCancel(void *itemSelect, void *driver);
extern int ItemSelect_StartRouletteSpin(void *, void *, int, int);
extern unsigned char ItemStateGuard_IsActive(void *guard);
extern unsigned char ItemStateGuard_PruneIfDeadAndReport(void *guard);
extern void ItemStateSlotC_TryArm(void *, void *, void *, void *);
extern void KartAudioChannel_Init();
extern void KartAudioChannel_PlayColorMatchSE(void *snd, int a, int b, float spd);
extern void KartAudioChannel_PlayJumpSE(void *snd, int mode);
extern void KartAudioChannel_Set24WithSeStop(void *, int);
extern void KartAudioChannel_StopSE8a(void *snd, int a);
extern void KartBody_SetWarpTransitFlag(void *body, int flag);
extern void KartDriver_Dtor();
extern void *KartDriver_GetKartRootMtx(void *driver);
extern void KartDriver_New_Full();
extern void KartDriver_RenderTimed(void *, int, int);
extern void KartDriver_SetJointPosY_Slot3a(void *, float);
extern void KartDriver_SetJointPosY_Slot3b(void *, float);
extern void KartDriver_SetJointPosY_Slot3c(void *, float);
extern void KartDriver_SetJointPosY_Slot3d(void *, float);
extern void KartDriver_TickAction_79260(void *, float);
extern void KartDriver_TickAction_79268_AndSetSlot5aEulerZ(void *, float);
extern void KartEffectFadeTransit_Dtor();
extern unsigned int KartEffectFadeTransit_GetActiveValue(void *);
extern void KartEffectFadeTransit_Init();
extern unsigned char KartEffectFadeTransit_IsActive(void *obj);
extern void KartEffectFadeTransit_Tick(void *);
extern void KartItemAudio_PlayHitConfirmSE(void *, int);
extern void KartItemAudio_PlayThrowConfirmSE(void *, int);
extern void KartItemAudio_StopSEByItemId(void *, int);
extern void KartItemSubObject_Ctor();
extern void KartItemSubObject_Dtor(void *self, short flag);
extern int KartItem_CancelIfNotForced(void *driver);
extern void KartItem_DispatchEffectRenderByState(void *);
extern void KartItem_FlushPendingRender(void *);
extern void KartItem_FlushPendingRender_v2(void *);
extern void KartItem_FlushRenderIfReady(void *);
extern void KartItem_SetVec3At338(void *, void *);
extern unsigned char KartItem_Stub_Returns0(void *obj, float t);
extern float KartMovement_CalcCurrentSpeed(void *mov, int flag);
extern float KartMovement_CalcMaxSpeed(void *mov, int flag);
extern float KartMovement_CalcSpeedWithCoinBonus(void *mv, int flag);
extern int KartMovement_GetCurrentItemId(void *driver);
extern void KartMovement_Init();
extern void KartMovement_PhysicsStep(void *, float, float, float, int);
extern void KartMovement_RotateByYaw(void *mv, float yaw);
extern void KartMovement_SetPosition(void *mv, void *pos, int flag);
extern void KartMovement_SetTravelProgress(void *mov, float v);
extern void KartReaction_Front(void *);
extern void KartReaction_Side(void *);
extern void MediaBoard_PollCompletion(void *snd, float v);
extern void MediaBoard_SendAndCheck(void *);
extern void MemoryManager_AllocTagged();
extern void MemoryManager_TimedFree(void *p);
extern void Mtx4x4_TransposeTo4x3(void *, void *);
extern unsigned long OSGetTick(void);
extern void PlayCamera_Dtor();
extern void PlayCamera_Init();
extern void Profiler_RecordFrame(int slot, float ms);
extern void RankLog_OnHit(void *, int);
extern void RankLog_OnMatchEnd(void *, int, void *, void *);
extern void RankLog_OnPlayerDefeated(void *, int);
extern void RenderObj_ItemStateMachine_Timed(void *, void *, float, float);
extern void RenderObj_ToggleLapSegment(void *obj, int seg);
extern float Saturate_Double(float v, float lo, float hi);
extern void SceneRender_SetViewportRect(unsigned int, float, float, float, float, float, float);
extern void SetAnimSpin(void *);
extern unsigned char ShadowAreaMgr_QueryPoint(void *mgr, float x, float y, float z);
extern unsigned char ShadowBillboard_IsRenderReady(void *billboard);
extern void ShadowBillboard_SetField0x6CAndComputeAxis(void *bb, int mode);
extern void ShadowBillboard_SetField0xA4(void *bb, float v);
extern void ShadowBillboard_SetTargetSaturation(void *, float);
extern void ShadowBillboard_SetVec3At0x70(void *bb, void *vec);
extern void ShadowBillboard_StepSimple(void *, int, int);
extern void ShadowBillboard_Tick(void *, int, int);
extern void ShadowBillboard_TriggerSpinFlash(void *);
extern void SharedPtr_Init();
extern void SoundCtrl_SetVolume(void *snd, float v);
extern void SoundObj_PlaySE(void *snd, int id);
extern void SoundObj_PlaySE_Direct(void *snd, int id);
extern void SoundVolumePan_Update(void *snd);
extern void SpeedBoost_Apply(void *obj, int id, float v);
extern void StrPcb_ForceRun_Neutral(void *);
extern void *StrPcb_GetInstance(void);
extern void StrPcb_ResetCommands_Neutral(void *, int);
extern void StrPcb_SetCmdByte2d(void *pcb, int v);
extern void StrPcb_SetCmdByte2e(void *pcb, int v);
extern void StrPcb_SetCmdByte2f(void *pcb, int v);
extern void StrPcb_SetCounterField14(void *pcb, int v);
extern void StrPcb_SetTimer3034_38(void *pcb, int a, int b, float f);
extern void StrPcb_SetTimer3c40(void *pcb, float t, int mode);
extern void Tachometer_SetCoinCount(int count);
extern void Tachometer_UpdateDisplaySpeed(float current, float max);
extern void TireEffect_ResetSpin(void *body, float a, float b);
extern void TitleStats_IncCurrentRaceScore(void *, int, int);
extern void TitleStats_IncPerfectCount(void *stats, int score, signed char flag);
extern void TitleStats_IncTotalRaces(void *stats, int score);
extern void TitleStats_MarkAllCoursesClearedIfDistance(void *, int, float dist);
extern void TitleStats_OnItemBoxHit(void *, int);
extern void TitleTracker_Empty_PreFinalizeHook(unsigned int tracker, int kartSlot);
extern void TornadoEffect_ApplyItemVisual_Compact(void *, int, int);
extern void TornadoEffect_ApplyItemVisual_Primary(void *, int);
extern void TornadoEffect_ApplyItemVisual_Secondary(void *fx, int itemId, int flag);
extern void TornadoEffect_ClearFlagC0AndSetC4(void *obj, float v);
extern void TornadoEffect_ComposeRenderMatrix(void *, void *, void *);
extern void TornadoEffect_Ctor();
extern float TornadoEffect_GetField114(void *effect);
extern void TornadoEffect_SetColorPairC8CC(void *obj, int a, int b);
#ifdef __MWERKS__
extern void TornadoEffect_SetColorRGBLerp(void *fx, int mode, float r, float g, float b);
#else /* the definition's order (TornadoEffect.c) */
extern void TornadoEffect_SetColorRGBLerp(void *fx, float r, float g, float b, unsigned char now);
#define TornadoEffect_SetColorRGBLerp(fx, mode, r, g, b) TornadoEffect_SetColorRGBLerp(fx, r, g, b, mode)
#endif
extern void TornadoEffect_SetColorY(void *, float); /* StopCarObjectSE forwards its own float argument (f1 is left alone) */
extern void TornadoEffect_SetField114(void *, float);
extern void TornadoEffect_SetField11c(void *, float);
extern void TornadoEffect_SetField128AndMaybeClear134(void *, int, int);
extern void TornadoEffect_SetFieldAc(void *obj, float v);
extern void TornadoEffect_SetFlagB4(void *, int);
extern void TornadoEffect_SetFlagC0(void *obj);
extern void TornadoEffect_SetMatrix1c(void *obj, float *m);
extern void TornadoEffect_SetMatrixRow0_5c(void *obj, float x, float y, float z);
extern void TornadoEffect_SetScalePairB0BC(void *obj, float a, float b);
extern void TornadoEffect_SubmitRender(void *);
extern void TornadoEffect_Tick(void *obj, int score);
extern void TornadoEffect_TriggerField140(void *obj);
extern void TornadoEffect_TriggerFlagD2WithTimer(void *);
extern void TornadoEffect_TriggerWheelScaleAnim(void *fx, float scale);
extern void TwoSubDtor_Pending_80064f58();
extern void VisualEffectHolder_Dtor();
extern int WarpAutoRun_GetParam(void *ctx, float *vx, float *vy, float *vz, float *yaw);
extern void WarpAutoRun_Init();
extern void WarpAutoRun_OnEnter(void *ctx, float x, float y, float z, float yaw, float vx, float vy, float vz);
extern void *WarpDashMgr_GetInstance(unsigned char id);
extern void WarpZone_CalcExitPosition(void *mgr, int zone, float *ox, float *oy, float *oz, float *yaw, float x, float y, float z);
extern unsigned char WarpZone_CheckEntry(void *ctx, float x, float y, float z);
extern int WarpZone_FindContaining(void *mgr, float x, float y, float z);
extern void clHitReaction_Init();
extern void __unexpected();
extern void clItemBoxResponder_Ctor();
extern void __dt__18clItemBoxResponderFv();
extern void __dt__13clHitReactionFv();
extern void __dt__15CollisionObjectFv(void *, int);
extern void KartMovement_SetMatrix(void *, float *);
extern void KartMovement_SetRotation(void *, float *); /* ForwardToCarMovement_8019a6a4 forwards its own second argument (r4 is left alone) */
extern float KartMovement_GetWheelDrop(void *movement, int wheel);
extern unsigned char KartMovement_TryJump(void *mv, float f);
extern void KartMovement_PitchUpAndLift(void *, float, float, float);
extern void KartMovement_SyncPrevMatrices(void *);
extern void RaceVoice_MarkAnnounced(void *);
extern void RaceVoice_SetRivalPair(void *, void *);
extern void RaceVoice_SilenceEntry(int);
extern void CollisionObject_SetBox(void *obj, void *center, void *half, float f1, float f2, float f3);
extern void __ct__15CollisionObjectFii(void *, int, int);
extern void __throw();
extern char *strcpy(char *, const char *);
extern double cos(double x);
extern double sin(double x);
extern void HSD_TObjSetReflectionOffset(float x, float y);
extern void HSD_TObjClearReflectionOffset();
extern void HSD_FObjForceLinearInterp(int);
extern void HSD_MtxGetRotation(void *, void *);
extern float HSD_Randf(void);
extern int HSD_Randi(int range);
extern void *memset(void *, int, unsigned long);
extern unsigned long strlen(const char *);

/* --- extern decls: sda21-referenced data --- */
extern int g_carObjectCount;
extern unsigned int g_carObjectList;
extern unsigned int g_gameMode;
extern unsigned char g_lakituDropStarted;
extern void *g_objCollChecker;
extern unsigned int g_playerCarObject;
extern unsigned int g_raceCamera;
extern unsigned int g_ezTopUseMenuSystem;
extern void *g_shadowAreaMgr;
extern float KartMovement_UpdateBoostVisualBlend_bss_806D1080;
extern float KartMovement_UpdateBoostVisualBlend_bss_806D1084;
extern void *g_screenEffect;
extern void *g_rankLog;
extern const int lbl_806D26E0[1];
extern const float lbl_806D26E4;
extern const float lbl_806D26E8;
extern const float lbl_806D26EC; /* 0.0f */
extern const float lbl_806D26F0;
extern const float lbl_806D26F4;
extern unsigned int lbl_806D26F8;
extern const float lbl_806D26FC; /* 1.0f */
extern const float lbl_806D2700;
extern float lbl_806D2704;
extern const float lbl_806D2708;
extern unsigned int lbl_806D270C;
extern unsigned int lbl_806D2710;
extern float lbl_806D2714;
extern const float lbl_806D2718;
extern const float lbl_806D271C;
extern const double lbl_806D2720; /* 0.5 */
extern const double lbl_806D2728; /* 3.0 */
extern const float lbl_806D2730;
extern const float lbl_806D2734;
extern const float lbl_806D2738;
extern const float lbl_806D273C;
extern const float lbl_806D2740;
extern const float lbl_806D2744;
extern unsigned int lbl_806D2748;
extern const float lbl_806D274C;
extern const float lbl_806D2750;
extern const float lbl_806D2754;
extern const float lbl_806D2758;
extern const float lbl_806D275C;
extern const float lbl_806D2760;
extern const float lbl_806D2764;
extern const float lbl_806D2768;
extern const float lbl_806D276C;
extern const float lbl_806D2770;
extern unsigned int lbl_806D2774;
extern const float lbl_806D2778;
extern unsigned int lbl_806D277C;
extern unsigned int lbl_806D2780;
extern const float lbl_806D2784;
extern const float lbl_806D2788;
extern const double lbl_806D2790; /* 0x4330000080000000 int-to-float cookie */
extern unsigned int lbl_806D2798;
extern unsigned int lbl_806D27A0;
extern unsigned int lbl_806D27A8;
extern float lbl_806D27AC;
extern float lbl_806D27B0;
extern unsigned int lbl_806D27B4;
extern unsigned int lbl_806D27B8;
extern unsigned int lbl_806D27BC;
extern unsigned int lbl_806D27C0;
extern unsigned int lbl_806D27C4;
extern const float lbl_806D27C8; /* 1e+06f (ScopedTimer divisor) */
extern unsigned int lbl_806D27D0;
extern const float lbl_806D27D8;
extern const float lbl_806D27E4;
extern const float lbl_806D27E8;
extern const float lbl_806D27EC;
extern const float lbl_806D27F0;
extern const float lbl_806D27F4;

/* --- extern decls: large-data refs (@ha/@l pairs) --- */
/* Open array (`[]`) avoids sda21 strict-mode link errors when a future */
/* promote rewrites the asm_fn to C and references the symbol as `arr[i]`. */
extern unsigned int ClStrPcb_Dtor[];
extern unsigned int jumptable_803F7640[];
extern unsigned int jumptable_803F7668[];

extern unsigned int __vt__Q23std12length_error[];
extern unsigned int __vt__Q23std11logic_error[];
extern unsigned int __vt__Q23std9exception[];
/* the unit's first .data object (0x803F75D0) */
short CarObject_HandleItemEffect_data_803F75D0[14] = {
    0x24, 0x26, 0x25, 0x0C, 0x14, 0x0D, 0x11, 0x18, 0x13, 0x27, 0x0F, 0x8B, 0x91, 0
};
extern unsigned int __vt__11clCarObject[];

/* --- function index (107 fns, .text 0x8004A238..0x80052F20) ---
 * [  0] 0x8004A238 size:0x680   global KartItem_OnKartHit
 * [  1] 0x8004A8B8 size:0x60    global KartItem_PlayHitSE_DifferentVictim (clCarObject::PlayHitSE)
 * [  2] 0x8004A918 size:0x510   global CarObject_OnItemHit (clCarObject::ApplyIncomingItem, key function)
 * [  3] 0x8004AE28 size:0x2F0   global CarObject_HandleObstacleHit
 * [  4] 0x8004B118 size:0x28    global KartItem_PlaySE_0x09
 * [  5] 0x8004B140 size:0x254   global KartItem_ApplyImpactReflectAndDampVelocity
 * [  6] 0x8004B394 size:0x9C    global KartItem_TryDropCoinsAndPlaySE
 * [  7] 0x8004B430 size:0x6C    global KartItem_TryCancelIfDropAllowed
 * [  8] 0x8004B49C size:0x520   global KartItem_ApplyImpactImpulseAndRumble
 * [  9] 0x8004B9BC size:0xF0    global KartItem_RenderPipelinedWithEffects
 * [ 10] 0x8004BAAC size:0x874   global KartItem_Tick
 * [ 11] 0x8004C320 size:0xC44   global KartItem_PerFrameStep
 * [ 12] 0x8004CF64 size:0x244   global CarObject_UpdateCoinSpeedBonus
 * [ 13] 0x8004D1A8 size:0x25C   global CarObject_ProcessWarpAndDash
 * [ 14] 0x8004D404 size:0xAC8   global CarObject_MainUpdate
 * [ 15] 0x8004DECC size:0x114   global CarObject_FrameUpdate
 * [ 16] 0x8004DFE0 size:0x174   global CarObject_ApplyInput_AI
 * [ 17] 0x8004E154 size:0x15C   global CarObject_ApplyInput
 * [ 18] 0x8004E2B0 size:0x368   global KartItem_Dtor
 * [ 19] 0x8004E618 size:0x7BC   global CarObject_Init
 * [ 20] 0x8004EDD4 size:0x204   global KartItem_UpdateShadowBillboardAndViewport
 * [ 21] 0x8004EFD8 size:0x24    global KartItem_AdvanceAnim3c
 * [ 22] 0x8004EFFC size:0x44    global CarObject_CalcSpeedRatio
 * [ 23] 0x8004F040 size:0xB8    global KartItem_GetMaxSpeedWithBonus
 * [ 24] 0x8004F0F8 size:0x28    global KartItem_GetCurrentSpeedWithBonus
 * [ 25] 0x8004F120 size:0xC     global CarObject_GetTransformMatrix
 * [ 26] 0x8004F12C size:0x8     global CarObject_GetKartMovementPtr
 * [ 27] 0x8004F134 size:0x8     global KartItem_GetCarObjectSoundCh
 * [ 28] 0x8004F13C size:0x8     global CarObject_GetRenderObj
 * [ 29] 0x8004F144 size:0x8     global KartItem_GetByte_f4
 * [ 30] 0x8004F14C size:0x10    global KartItem_GetBoostArmedAndTimer
 * [ 31] 0x8004F15C size:0xC     global CarObject_IsAirborne
 * [ 32] 0x8004F168 size:0xC     global KartItem_GetCarObjectState_2bc
 * [ 33] 0x8004F174 size:0x58    global KartItem_ResetStrPcbToIdle
 * [ 34] 0x8004F1CC size:0x6C    global KartItem_SetStrPcbIntensityFromSpeed
 * [ 35] 0x8004F238 size:0x58    global KartItem_SetStrPcbCmd2fFromFloat
 * [ 36] 0x8004F290 size:0x58    global KartItem_SetStrPcbCmd2eFromFloat
 * [ 37] 0x8004F2E8 size:0x58    global KartItem_SetStrPcbCmd2dFromFloat
 * [ 38] 0x8004F340 size:0x110   global KartItem_CancelActiveEffect
 * [ 39] 0x8004F450 size:0xA4    global CarObject_ApplyDriftBoost
 * [ 40] 0x8004F4F4 size:0xC     global KartMovement_SetMueScale
 * [ 41] 0x8004F500 size:0xC     global KartMovement_SetSpeedScale
 * [ 42] 0x8004F50C size:0x34    global KartItem_GetCarVelocityVec3
 * [ 43] 0x8004F540 size:0x20    global KartItem_SetCarVelocityVec3
 * [ 44] 0x8004F560 size:0x24    global KartItem_StopCarObjectSE
 * [ 45] 0x8004F584 size:0xA4    global KartItem_TryArmBoostOnLanding
 * [ 46] 0x8004F628 size:0xC     global KartItem_SetCarObjectField2d4Float
 * [ 47] 0x8004F634 size:0xC     global KartItem_SetCarObjectField1c8Float
 * [ 48] 0x8004F640 size:0x28    global CarObject_SetPosition
 * [ 49] 0x8004F668 size:0x24    global CarObject_SetMatrix
 * [ 50] 0x8004F68C size:0x24    global CarObject_SetRotation
 * [ 51] 0x8004F6B0 size:0x1A8   global KartItem_OnFallOffOrDeath
 * [ 52] 0x8004F858 size:0x7B8   global CarObject_HandleItemEffect
 * [ 53] 0x80050010 size:0x20    global ItemEffect_SelectAndDispatch_Wrap
 * [ 54] 0x80050030 size:0x180   global ItemEffect_SelectAndDispatch
 * [ 55] 0x800501B0 size:0x140   global ItemEffect_GenericHandler
 * [ 56] 0x800502F0 size:0x120   global ItemEffect_OnHit
 * [ 57] 0x80050410 size:0x53C   global ItemEffect_Dispatch
 * [ 58] 0x8005094C size:0x3A4   global KartItem_TickActiveEffectsTwoLane
 * [ 59] 0x80050CF0 size:0x410   global KartItem_TickStatusEffectsByFlag
 * [ 60] 0x80051100 size:0x84    global ItemEffectDesc_OnApply_BoostLandingSE
 * [ 61] 0x80051184 size:0xD8    global ItemEffectDesc_OnApply_FreezeKartOrSlowdown
 * [ 62] 0x8005125C size:0x88    global ItemEffectDesc_OnApply_MushroomBoost
 * [ 63] 0x800512E4 size:0x20    global ItemEffect_TryStartByCategory_Wrap
 * [ 64] 0x80051304 size:0x344   global ItemEffect_TryStartByCategory
 * [ 65] 0x80051648 size:0x1EC   global ItemEffect_Explosion
 * [ 66] 0x80051834 size:0x23C   global ItemEffect_Trap
 * [ 67] 0x80051A70 size:0x248   global ItemEffect_Projectile
 * [ 68] 0x80051CB8 size:0x38    global ItemTable_FindEntryByIdStride16
 * [ 69] 0x80051CF0 size:0x38    global ItemTable_FindEntryByIdStride12_v1
 * [ 70] 0x80051D28 size:0x38    global ItemTable_FindEntryByIdStride12_v2
 * [ 71] 0x80051D60 size:0x38    global ItemTable_FindEntryByIdStride24
 * [ 72] 0x80051D98 size:0x38    global ItemTable_FindEntryByIdStride20
 * [ 73] 0x80051DD0 size:0x1C    global CarObject_GetField304Vec3
 * [ 74] 0x80051DEC size:0x36C   global CarObjectManager_RunKartKartCollisionSweep
 * [ 75] 0x80052158 size:0xA8    global CarObjectManager_Dtor (clCollPlayer::~clCollPlayer)
 * [ 76] 0x80052200 size:0x5C    global dtor_80052200
 * [ 77] 0x8005225C size:0x2C    global Bitset_TestBit
 * [ 78] 0x80052288 size:0x48    global Bitset_SetBit
 * [ 79] 0x800522D0 size:0x1C4   global Bitset_Init
 * [ 80] 0x80052494 size:0x8     global Bitset_MaxSize
 * [ 81] 0x8005249C size:0x8     global clCarObject_dtor (81..86: clCarObject's this -= 12 thunks, generated)
 * [ 82] 0x800524A4 size:0x8     global KartItem_TryDropCoinsAndPlaySE_AdjThunk
 * [ 83] 0x800524AC size:0x8     global clCarObject_CancelItem
 * [ 84] 0x800524B4 size:0x8     global clCarObject_Collide
 * [ 85] 0x800524BC size:0x8     global KartItem_PlayHitSE_DifferentVictim_AdjThunk
 * [ 86] 0x800524C4 size:0x8     global KartItem_ApplyEffectToVictim_AdjThunk
 * [ 87] 0x800524CC size:0x3C    global dtor_800524CC
 * [ 88] 0x80052508 size:0xCC    global StlList_RemoveByValueField
 * [ 89] 0x800525D4 size:0xB0    global StlList_EraseRange
 * [ 90] 0x80052684 size:0xA8    global StlList_InsertBefore
 * [ 91] 0x8005272C size:0x18    global StlList_InitEmpty
 * [ 92] 0x80052744 size:0x48    global dtor_80052744 (weak teSingleton<clCollPlayer>::~teSingleton)
 * [ 93] 0x8005278C size:0x7C    global dtor_8005278C
 * [ 94] 0x80052808 size:0x54    global dtor_80052808
 * [ 95] 0x8005285C size:0x54    global dtor_8005285C
 * [ 96] 0x800528B0 size:0x7C    global dtor_800528B0
 * [ 97] 0x8005292C size:0x7C    global dtor_8005292C
 * [ 98] 0x800529A8 size:0xB0    global dtor_800529A8
 * [ 99] 0x80052A58 size:0x7C    global dtor_80052A58
 * [100] 0x80052AD4 size:0x7C    global dtor_80052AD4
 * [101] 0x80052B50 size:0x7C    global dtor_80052B50
 * [102] 0x80052BCC size:0x7C    global dtor_80052BCC
 * [103] 0x80052C48 size:0x7C    global dtor_80052C48
 * [104] 0x80052CC4 size:0x7C    global dtor_80052CC4
 * [105] 0x80052D40 size:0x7C    global dtor_80052D40
 * [106] 0x80052DBC size:0x164   global KartMovement_UpdateBoostVisualBlend
 */

/* --- struct views for promoted fns --- */
typedef struct KartItemHitSEView {
    char pad_0x0[0x24];
    void *soundCtrl;     /* 0x24 */
    char pad_0x28[0x4];
    void *ownerDriver;   /* 0x2c */
} KartItemHitSEView;

typedef struct KartItemDropView {
    char pad_0x0[0x24];
    void *soundCtrl;     /* 0x24 */
    char pad_0x28[0x4];
    void *ownerDriver;   /* 0x2c */
    char pad_0x30[0xd4];
    void *itemSelect;    /* 0x104 */
} KartItemDropView;

typedef struct KartItemRenderView {
    char pad_0x0[0x10];
    int eventType;                  /* 0x10 */
    char pad_0x14[0x8];
    int effectStrength;             /* 0x1c */
    unsigned char renderGate20;     /* 0x20 */
    char pad_0x21[0xb];
    void *ownerDriver;              /* 0x2c */
    char pad_0x30[0x4];
    void *effectObj;                /* 0x34 */
    void *billboard;                /* 0x38 */
    char pad_0x3c[0xc3];
    unsigned char renderGateFF;     /* 0xff */
    char pad_0x100[0x10];
    float postFxParamU;             /* 0x110 */
    float postFxParamV;             /* 0x114 */
} KartItemRenderView;

typedef struct KartMovementProgView {
    char pad_0x0[0xc];
    float progress;                 /* 0xc */
} KartMovementProgView;

typedef struct CarObjInputAIView {
    char pad_0x0[0x24];
    void *soundCtrl;                /* 0x24 */
    KartMovementProgView *movement; /* 0x28 */
    char pad_0x2c[0x8];
    void *kartBody;                 /* 0x34 */
    char pad_0x38[0x4];
    void *boostObj;                 /* 0x3c */
    char pad_0x40[0x5c];
    float spd0;                     /* 0x9c */
    float spd1;                     /* 0xa0 */
    float spd2;                     /* 0xa4 */
    unsigned char gateA8;           /* 0xa8 */
    char pad_0xa9[0x3];
    float progressSnap;             /* 0xac */
    char pad_0xb0[0x25];
    unsigned char flagD5;           /* 0xd5 */
    char pad_0xd6[0x2];
    int aiTimer;                    /* 0xd8 */
    char pad_0xdc[0xc];
    float inputE8;                  /* 0xe8 */
} CarObjInputAIView;

/* views for the 0x8004EFD8 small getter cluster */
typedef struct SpeedKeyPair {
    float key;                       /* 0x0 */
    float value;                     /* 0x4 */
} SpeedKeyPair;

typedef struct SpeedTableEntry {
    SpeedKeyPair *pairs;             /* 0x0 */
    int count;                       /* 0x4 */
    float refSpeed;                  /* 0x8 */
    char pad_0xc[0xc];               /* stride 0x18 */
} SpeedTableEntry;

typedef struct KartMovementSpeedView {
    char pad_0x0[0x8];
    int tableIdx;                    /* 0x8 */
    float speed;                     /* 0xc */
    char pad_0x10[0x12];
    unsigned char capFlag;           /* 0x22 */
    char pad_0x23[0x1];
    SpeedTableEntry *table;          /* 0x24 */
    char pad_0x28[0x4];
    float accelFactor2c;             /* 0x2c */
    char pad_0x30[0x28];
    float transform[16];             /* 0x58 */
    char pad_0x98[0x20];
    float restVelX;                  /* 0xb8 */
    float restVelY;                  /* 0xbc */
    float restVelZ;                  /* 0xc0 */
    char pad_0xc4[0xb8];
    float velX;                      /* 0x17c */
    float velY;                      /* 0x180 */
    float velZ;                      /* 0x184 */
    char pad_0x188[0xc];
    float impact194;                 /* 0x194 */
    float impact198;                 /* 0x198 */
    float impact19c;                 /* 0x19c */
    char pad_0x1a0[0xc];
    float impact1ac;                 /* 0x1ac */
    float impact1b0;                 /* 0x1b0 */
    float impact1b4;                 /* 0x1b4 */
    float impactCap1b8;              /* 0x1b8 */
    char pad_0x1bc[0xc];
    float accel1c8;                  /* 0x1c8 */
    char pad_0x1cc[0xf0];
    unsigned char state2bc;          /* 0x2bc */
    unsigned char airborne2bd;       /* 0x2bd */
    char pad_0x2be[0x16];
    float steer2d4;                  /* 0x2d4 */
    float speedScale2d8;             /* 0x2d8 */
    char pad_0x2dc[0x4];
    float coinBonus;                 /* 0x2e0 */
    float boostBlendR;               /* 0x2e4 */
    float boostBlendG;               /* 0x2e8 */
    float boostBlendB;               /* 0x2ec */
    char pad_0x2f0[0x8];
    float mueScale2f8;               /* 0x2f8 */
    char pad_0x2fc[0x4];
    float blend300;                  /* 0x300: set when item 0x19 hits */
    char pad_0x304[0xc];
    float rumbleX310;                /* 0x310 */
    float rumbleY314;                /* 0x314 */
    float rumbleZ318;                /* 0x318 */
} KartMovementSpeedView;

typedef struct CarObjGetterView {
    char pad_0x0[0x28];
    KartMovementSpeedView *movement; /* 0x28 */
    void *renderObj;                 /* 0x2c */
    char pad_0x30[0x4];
    void *soundCh;                   /* 0x34 */
    char pad_0x38[0x4];
    void *anim3c;                    /* 0x3c */
    char pad_0x40[0x71];
    unsigned char boostArmed;        /* 0xb1 */
    char pad_0xb2[0x2];
    float boostTimer;                /* 0xb4 */
    char pad_0xb8[0x3c];
    unsigned char byteF4;            /* 0xf4 */
} CarObjGetterView;

/* views for the 0x8004F174 StrPcb / item ops cluster */
#include "game/types/Vec3.h"

typedef struct ItemStateBlock {
    struct KartItemOpsView *owner;     /* 0x0 */
    void *guard;                       /* 0x4 */
    int curItemId;                     /* 0x8 */
    int activeId;                      /* 0xc */
    int activeFlag;                    /* 0x10 */
} ItemStateBlock;

/* driver-side state view consumed by ItemEffect_TryStartByCategory */
typedef struct DriverStateView {
    char pad_0x0[0x1f8];
    int state1f8;                      /* 0x1f8 */
} DriverStateView;

/* item category tables inside the lbl_802EBA18 rodata blob
 * (+0x1b9c stride 0x14 x26, +0x1da4 stride 0x18 x11, +0x1eac stride 0xc x9,
 *  +0x1f18 stride 0xc x1, +0x1f24 stride 0x10 x1) */
typedef struct ItemCatEntry12 {
    int id;                            /* 0x0 */
    int valA;                          /* 0x4 */
    int valB;                          /* 0x8 */
} ItemCatEntry12;

typedef struct ItemCatEntry16 {
    int id;                            /* 0x0 */
    int valA;                          /* 0x4 */
    int valB;                          /* 0x8 */
    int valC;                          /* 0xc */
} ItemCatEntry16;

typedef struct ItemCatEntry20 {
    int id;                            /* 0x0 */
    char pad_0x4[0x10];                /* stride 0x14 */
} ItemCatEntry20;

typedef struct ItemCatEntry24 {
    int id;                            /* 0x0 */
    char pad_0x4[0x14];                /* stride 0x18 */
} ItemCatEntry24;

/* item category sub-tables with their own labels (inside lbl_802EBA18 blob) */

/* 8-byte pair copied out of category tables into ItemStateBlock +0xc/+0x10 */
typedef struct IdFlagPair {
    int a;
    int b;
} IdFlagPair;

/* CarObject aux view: Vec3 copied out by CarObject_GetField304Vec3 */
typedef struct CarObjAux304View {
    char pad_0x0[0x304];
    Vec3 vec304;                       /* 0x304 */
} CarObjAux304View;

typedef struct ItemEffectLane {
    int itemId;                        /* +0x00 (table+0x28) */
    int itemKind;                      /* +0x04 */
    int state8;                        /* +0x08 */
    int stateC;                        /* +0x0c */
    int state10;                       /* +0x10 */
    float blend;                       /* +0x14 */
} ItemEffectLane;

/* lane cursor view: walks lanes with stride 0x18 while keeping the lane
 * fields at displacement +0x28 (matches the strength-reduced target form) */
typedef struct ItemLaneCursor {
    char pad_0x0[0x28];
    int itemId;                        /* 0x28 */
    int itemKind;                      /* 0x2c */
    int state8;                        /* 0x30 */
    int stateC;                        /* 0x34 */
    int state10;                       /* 0x38 */
    float blend;                       /* 0x3c */
} ItemLaneCursor;

struct KartItemOpsView;

typedef struct ItemEffectTable {
    struct KartItemOpsView *owner;     /* 0x0 */
    void *effectState;                 /* 0x4 */
    void *mediaReq;                    /* 0x8 */
    unsigned char laneKindC;           /* 0xc */
    char pad_0xd[0x3];
    float intensity10;                 /* 0x10 */
    int run14;                         /* 0x14 */
    int run18;                         /* 0x18 */
    int run1c;                         /* 0x1c */
    float runBlend20;                  /* 0x20 */
    float runBlend24;                  /* 0x24 */
    ItemEffectLane lanes[2];           /* 0x28 */
} ItemEffectTable;

/* item effect bus with the u64 flag word exposed (flags @ +0x10) */
typedef struct ItemBusFlagsView {
    char pad_0x0[0x10];
    unsigned long long flags;          /* 0x10 */
    char pad_0x18[0x10];
    float timer28;                     /* 0x28 (ItemEffectBus.timer28) */
} ItemBusFlagsView;

typedef struct KartDriverBusView {
    char pad_0x0[0x1b4];
    int boostTicks1b4;                 /* 0x1b4 */
    char pad_0x1b8[0x84];
    int syncTarget23c;                 /* 0x23c */
    char pad_0x240[0x78];
    unsigned char deathState2b8;       /* 0x2b8 */
    char pad_0x2b9[0x13];
    int coins2cc;                      /* 0x2cc */
    char pad_0x2d0[0x34];
    ItemBusFlagsView *itemBus;         /* 0x304 */
} KartDriverBusView;

typedef struct ItemSecondaryLane ItemSecondaryLane;

typedef struct KartItemOpsView {
    char pad_0x0[0x10];
    int raceScore10;                   /* 0x10 */
    char pad_0x14[0xc];
    unsigned char strPcbGate20;        /* 0x20 */
    char pad_0x21[0x3];
    void *soundCtrl;                   /* 0x24 */
    KartMovementSpeedView *movement;   /* 0x28 */
    KartDriverBusView *ownerDriver;    /* 0x2c */
    void *input30;                     /* 0x30 */
    void *effectObj;                   /* 0x34 */
    void *billboard;                   /* 0x38 */
    void *boostObj;                    /* 0x3c */
    ItemStateBlock *stateBlock;        /* 0x40 */
    void *effectState44;               /* 0x44 */
    char pad_0x48[0x4];
    ItemEffectTable *effectTable;      /* 0x4c */
    ItemSecondaryLane *secondary;      /* 0x50 */
    void *warpCtx54;                   /* 0x54 */
    char pad_0x58[0x58];
    unsigned char boostArmedB0;        /* 0xb0 */
    unsigned char perfectGateB1;       /* 0xb1 */
    char pad_0xb2[0x16];
    int coinCountC8;                   /* 0xc8 */
    float smoothBonusCC;               /* 0xcc */
    int aiTimerD0;                     /* 0xd0 */
    char pad_0xd4[0x8];
    unsigned char driftFlagDC;         /* 0xdc */
    char pad_0xdd[0x3];
    int boostCounterE0;                /* 0xe0 */
    char pad_0xe4[0xc];
    int prevSyncF0;                    /* 0xf0 */
    char pad_0xf4[0x8];
    unsigned char fellOffFC;           /* 0xfc */
    unsigned char coinPenaltyFD;       /* 0xfd */
    unsigned char coinBonusEnabledFE;  /* 0xfe */
    char pad_0xff[0x5];
    void *itemSelect104;               /* 0x104 */
    char pad_0x108[0x4];
    float driftTimer10C;               /* 0x10c */
} KartItemOpsView;

struct ItemSecondaryLane {
    KartItemOpsView *owner;            /* 0x0 */
    char pad_0x4[0x4];
    int itemId;                        /* 0x8 */
    float blend;                       /* 0xc */
};

/* 7-entry x 0x18 item remap descriptor table (.rodata ItemEffect_SelectAndDispatch_rodata_802EBE64) */
typedef struct ItemRemapEntry {
    int type;                          /* 0x0 */
    int itemId;                        /* 0x4 */
    int count;                         /* 0x8 */
    int values[3];                     /* 0xc */
} ItemRemapEntry;

/* vtable slot 13 (offset 0x34) dispatch fn used by ItemEffect_SelectAndDispatch */
typedef int (*EffectDispatchFn)(void *obj, void *args, int mode);

/* 58-entry x 0x64 item effect descriptor table (.rodata ItemEffect_GenericHandler_rodata_802EBF0C) */
struct ItemEffectDesc;

/* per-desc apply hook at +0x50, invoked indirectly by ItemEffect_Dispatch
 * (isPrimary=1) and KartItem_TickActiveEffectsTwoLane (isPrimary=0) */
typedef void (*ItemEffectApplyFn)(const struct ItemEffectDesc *desc, KartItemOpsView *owner,
                                  void *effectState, void *mediaReq, void *itemObj,
                                  unsigned char kind, int isPrimary);

typedef struct ItemEffectDesc {
    int laneIdx;                       /* 0x0 */
    int itemId;                        /* 0x4 */
    unsigned char strPcbKind8;         /* 0x8 */
    char pad_0x9[0x3];
    int priorityC;                     /* 0xc */
    int duration10;                    /* 0x10 */
    unsigned char kind14;              /* 0x14 */
    char pad_0x15[0x3];
    int steerKind18;                   /* 0x18 */
    float steerParam1c;                /* 0x1c */
    float steerScale20;                /* 0x20 */
    float steerParam24;                /* 0x24 */
    float steerParam28;                /* 0x28 */
    float steerParam2c;                /* 0x2c */
    float steerParam30;                /* 0x30 */
    int speedKind34;                   /* 0x34 */
    float speedParam38;                /* 0x38 */
    float speedParam3c;                /* 0x3c */
    int camKind40;                     /* 0x40 */
    float camParam44;                  /* 0x44 */
    int impactKind48;                  /* 0x48 */
    char pad_0x4c[0x4];
    ItemEffectApplyFn onApply50;       /* 0x50 */
    char pad_0x54[0x10];
} ItemEffectDesc;

/* run-view of one effect lane (ItemEffectTable lanes at +0x28, stride 0x18)
 * as consumed by ItemEffect_Dispatch (base-relative) */
typedef struct ItemEffectLaneRun {
    int itemId;                        /* +0x00 */
    int timer;                         /* +0x04 */
    const ItemEffectDesc *desc;        /* +0x08 */
    void *itemObj;                     /* +0x0c */
    int mode;                          /* +0x10 */
    float blend;                       /* +0x14 */
} ItemEffectLaneRun;

/* cursor view of the same lane fields at displacement +0x28 (table-base walk
 * form used by KartItem_TickActiveEffectsTwoLane) */
typedef struct ItemLaneRunCursor {
    char pad_0x0[0x28];
    int itemId;                        /* 0x28 */
    int timer;                         /* 0x2c */
    const ItemEffectDesc *desc;        /* 0x30 */
    void *itemObj;                     /* 0x34 */
    int mode;                          /* 0x38 */
    float blend;                       /* 0x3c */
} ItemLaneRunCursor;

/* item object position view (world pos at +0xa0) */
/* obstacle hit event, copied by value (0x1EC bytes) before dispatch */
typedef struct ObstacleHitEvent {
    char pad_0x0[0x8];
    int kind8;                         /* 0x8 */
    char pad_0xc[0x1e0];
} ObstacleHitEvent;

typedef struct ItemObjectPosView {
    char pad_0x0[0x8];
    int itemId8;                       /* 0x8 */
    char pad_0xc[0x94];
    float posX;                        /* 0xa0 */
    float posY;                        /* 0xa4 */
    float posZ;                        /* 0xa8 */
    char pad_0xac[0xc];
    float velX;                        /* 0xb8 */
    float velY;                        /* 0xbc */
    float velZ;                        /* 0xc0 */
} ItemObjectPosView;


/* dynamic bitset (vector<bool>-like): cap = bits rounded to word, size = requested bits */
typedef struct Bitset {
    unsigned long cap;      /* 0x0 */
    unsigned long size;     /* 0x4 */
    unsigned long *data;    /* 0x8 */
} Bitset;

typedef struct StlListNode StlListNode;

typedef struct StlList {
    unsigned long count;    /* +0x0 */
    StlListNode *head;      /* +0x4 */
    StlListNode *tail;      /* +0x8 */
} StlList;

/* inlined length_error exception object thrown by Bitset_Init */
typedef struct BitsetLengthErr {
    unsigned int *vt;   /* 0x0 */
    char *str;          /* 0x4 */
} BitsetLengthErr;

typedef struct CarObjectManager {
    void *vtable;           /* 0x0 */
    StlList list;           /* 0x4: count=carObject count, head/tail node ring */
    int frame;              /* 0x10: sweep cadence counter, signed cmp vs g_carObjectCount */
} CarObjectManager;

typedef struct SweepCarObj SweepCarObj;

typedef struct SweepCarObjVt {
    char pad_0x0[0x3c];
    void (*onKartCollide)(SweepCarObj *self, void *other);  /* 0x3c */
} SweepCarObjVt;

struct SweepCarObj {
    SweepCarObjVt *vt;      /* 0x0 */
    char pad_0x4[0x24];
    void *body28;           /* 0x28: transform holder, +0x58 = 4x4 mtx */
    void *coll2c;           /* 0x2c: collision payload passed to the vcall */
};

struct StlListNode {
    StlListNode *prev;      /* 0x0 */
    StlListNode *next;      /* 0x4 */
    SweepCarObj *obj;       /* 0x8 */
};

/* collision sweep scratch object inited by __ct__15CollisionObjectFii / destroyed by __dt__15CollisionObjectFv */
typedef struct CollProbe {
    double pad[11];         /* 0x58 bytes, 8-aligned */
} CollProbe;

/* KartItem+0xc embedded handle passed to StlList_RemoveByValueField;
 * +0x4 holds the listed obj pointer compared against node->obj
 * (consumed by the parked RemoveByValueField C, HANDOFF appendix A) */
typedef struct StlListValRef {
    char pad_0x0[0x4];
    SweepCarObj *val;       /* 0x4 */
} StlListValRef;

/* vector<bool>::reference-style proxy temp; the original keeps the dead ctor
 * stores, volatile fields reproduce them without disturbing the call args */
typedef struct BitsetRef {
    Bitset * volatile b;        /* 0x0 */
    volatile unsigned long i;   /* 0x4 */
} BitsetRef;

unsigned char Bitset_TestBit(Bitset *self, unsigned long idx);
void Bitset_SetBit(Bitset *self, unsigned long idx, unsigned char val);

/* --- views for ItemEffect_Trap / ItemEffect_Projectile --- */

/* trap effect table entry (stride 0x18, ItemEffect_Trap_rodata_802ED7BC) */
typedef struct TrapFxEntry {
    int id;             /* 0x0 */
    float scaleA;       /* 0x4: TryArm vector scale */
    float scaleB;       /* 0x8: bus scale factor */
    int mode;           /* 0xc */
    int valC;           /* 0x10 */
    int valD;           /* 0x14 */
} TrapFxEntry;


/* projectile effect table entry (stride 0x14, ItemEffect_Projectile_rodata_802ED5B4) */
typedef struct ProjFxEntry {
    int id;             /* 0x0 */
    float scaleA;       /* 0x4 */
    int mode8;          /* 0x8 */
    int valC;           /* 0xc */
    int valD;           /* 0x10 */
} ProjFxEntry;


/* item bus view exposing the trap scale slot at +0x28 */
typedef struct ItemBusTrapView {
    char pad_0x0[0x28];
    float trapScale28;  /* 0x28 */
} ItemBusTrapView;

/* --- views for KartItem_OnKartHit --- */

/* 0x1EC-byte hit event record built on the stack and dispatched virtually */
typedef struct OnHitEvent {
    char pad_0x0[0x8];
    int kind;               /* 0x8 */
    char pad_0xc[0x94];
    float posX;             /* 0xa0: impact midpoint */
    float posY;             /* 0xa4 */
    float posZ;             /* 0xa8 */
    char pad_0xac[0x140];   /* total 0x1ec */
} OnHitEvent;

typedef struct HitDispatcher HitDispatcher;
typedef struct HitDispatcherVt {
    char pad_0x0[0x8];
    void (*onHitEvent)(HitDispatcher *self, OnHitEvent *ev, int param); /* 0x8 */
} HitDispatcherVt;
struct HitDispatcher {
    HitDispatcherVt *vt;    /* 0x0 */
};

struct KartDriverHitView;

/* item bus view with the last-victim slot at +0x8 exposed */
typedef struct OnHitBusView {
    char pad_0x0[0x8];
    struct KartDriverHitView *lastVictim;   /* 0x8 */
    char pad_0xc[0x4];
    unsigned long long flags;               /* 0x10 */
} OnHitBusView;

typedef struct KartDriverHitView {
    char pad_0x0[0x1f4];
    int state1f4;               /* 0x1f4 */
    char pad_0x1f8[0xd4];
    int coins2cc;               /* 0x2cc */
    char pad_0x2d0[0x34];
    OnHitBusView *itemBus;      /* 0x304 */
    HitDispatcher *dispatcher;  /* 0x308 */
} KartDriverHitView;

typedef struct KartItemHit KartItemHit;
typedef struct KartItemHitVt {
    char pad_0x0[0x34];
    void (*applyEffect)(KartItemHit *self, OnHitEvent *ev, int param);  /* 0x34 */
} KartItemHitVt;
struct KartItemHit {
    KartItemHitVt *vt;                  /* 0x0 */
    char pad_0x4[0xc];
    int raceScore10;                    /* 0x10 */
    char pad_0x14[0x10];
    void *soundCtrl;                    /* 0x24 */
    KartMovementSpeedView *movement;    /* 0x28 */
    KartDriverHitView *ownerDriver;     /* 0x2c */
    char pad_0x30[0x94];
    int hitTimerC4;                     /* 0xc4 */
    int coinSnapC8;                     /* 0xc8 */
    char pad_0xcc[0x31];
    unsigned char coinPenaltyFD;        /* 0xfd */
    char pad_0xfe[0xb];
    unsigned char hitState109;          /* 0x109 */
};

/* --- views for KartItem_Tick --- */

typedef struct KartMovementTickView {
    char pad_0x0[0x8];
    int tableIdx;               /* 0x8 */
    float speed;                /* 0xc */
    char pad_0x10[0x10];
    unsigned char byte20;       /* 0x20 */
    char pad_0x21[0x1];
    unsigned char capFlag22;    /* 0x22 */
    char pad_0x23[0x1];
    SpeedTableEntry *table;     /* 0x24 */
    char pad_0x28[0x70];
    float mtx98[16];            /* 0x98: 3x4 transform + position row */
    char pad_0xd8[0xa4];
    float velX;                 /* 0x17c */
    float velY;                 /* 0x180 */
    float velZ;                 /* 0x184 */
    char pad_0x188[0x134];
    unsigned char state2bc;     /* 0x2bc */
    unsigned char airborne2bd;  /* 0x2bd */
    unsigned char flag2be;      /* 0x2be */
    char pad_0x2bf[0x5];
    int col2c4;                 /* 0x2c4 */
    int col2c8;                 /* 0x2c8 */
    char pad_0x2cc[0x8];
    float steer2d4;             /* 0x2d4 */
    char pad_0x2d8[0x4];
    unsigned char flag2dc;      /* 0x2dc */
} KartMovementTickView;

typedef struct KartItemTickView {
    char pad_0x0[0x10];
    int raceScore10;                /* 0x10 */
    char pad_0x14[0xc];
    unsigned char strPcbGate20;     /* 0x20 */
    char pad_0x21[0x3];
    void *soundCtrl;                /* 0x24 */
    KartMovementTickView *movement; /* 0x28 */
    KartDriverBusView *ownerDriver; /* 0x2c */
    char pad_0x30[0x4];
    void *effectObj;                /* 0x34 */
    char pad_0x38[0x4];
    void *boostObj;                 /* 0x3c */
    ItemStateBlock *stateBlock;     /* 0x40 */
    char pad_0x44[0x58];
    float spd9C;                    /* 0x9c */
    char pad_0xa0[0x8];
    unsigned char gateA8;           /* 0xa8 */
    char pad_0xa9[0xf];
    float airTimerB8;               /* 0xb8 */
    float airCapBC;                 /* 0xbc */
    char pad_0xc0[0x4c];
    float driftTimer10C;            /* 0x10c */
    float postFxU;                  /* 0x110 */
    float postFxV;                  /* 0x114 */
} KartItemTickView;

typedef struct TornadoStateView {
    char pad_0x0[0x148];
    int state148;                   /* 0x148 */
} TornadoStateView;

/* kart root matrix view (3x4 row-major, translation at column 3) */
typedef struct KartRootMtxView {
    char pad_0x0[0xc];
    float posX;             /* 0xc */
    char pad_0x10[0xc];
    float posY;             /* 0x1c */
    char pad_0x20[0xc];
    float posZ;             /* 0x2c */
} KartRootMtxView;

/* frame-update view of the car object (kart slot, player flag, movement, coins) */
typedef struct CarObjFrameView {
    char pad_0x0[0x10];
    int kartSlot;                   /* 0x10 */
    char pad_0x14[0xc];
    unsigned char isPlayer;         /* 0x20 */
    char pad_0x21[0x7];
    void *movement;                 /* 0x28 */
    char pad_0x2c[0x9c];
    int coinCount;                  /* 0xc8 */
} CarObjFrameView;


/* CarObject warp/dash-zone view (0x8004D1A8) */
typedef struct CarObjWarpView {
    char pad_0x0[0x20];
    unsigned char strPcbGate20;        /* 0x20 */
    char pad_0x21[0x3];
    void *soundCtrl;                   /* 0x24 */
    KartMovementSpeedView *movement;   /* 0x28 */
    void *renderObj;                   /* 0x2c */
    char pad_0x30[0x4];
    void *body;                        /* 0x34 */
    void *camera;                      /* 0x38 */
    char pad_0x3c[0x18];
    void *warpCtx;                     /* 0x54 */
    char pad_0x58[0x44];
    float upX;                         /* 0x9c */
    float upY;                         /* 0xa0 */
    float upZ;                         /* 0xa4 */
    char pad_0xa8[0x4c];
    unsigned char inWarpF4;            /* 0xf4 */
    char pad_0xf5[0x13];
    unsigned char courseId108;         /* 0x108 */
} CarObjWarpView;

static inline unsigned char Flags_Test(unsigned long long flags, unsigned long long mask) {
    unsigned char result;

    if ((flags & mask) == 0) {
        result = 0;
    } else {
        result = 1;
    }
    return result;
}

static inline unsigned char ItemBus_TestFlags(ItemBusFlagsView *bus, unsigned long long mask) {
    return Flags_Test(bus->flags, mask);
}

/* --- forward decls --- */
unsigned char KartItem_OnKartHit(KartItemHit *self, KartDriverHitView *victim);
int CarObject_HandleObstacleHit(KartItemOpsView *self, ObstacleHitEvent *evt);
void KartItem_PlaySE_0x09(KartItemHitSEView *self);
typedef struct KartItemOpsView KartItemOpsView;
int KartItem_ApplyImpactReflectAndDampVelocity(KartItemOpsView *self, float *ox, float *oy, float *oz);
unsigned char KartItem_TryDropCoinsAndPlaySE(KartItemDropView *self, int count, unsigned char force);
int KartItem_TryCancelIfDropAllowed(KartItemDropView *self);
void KartItem_ApplyImpactImpulseAndRumble(KartItemOpsView *self, int mode, float x, float y, float z);
void KartItem_RenderPipelinedWithEffects(KartItemRenderView *self);
void KartItem_Tick(KartItemTickView *self);
struct PfsKartView;
void KartItem_PerFrameStep(struct PfsKartView *self, void *arg);
void CarObject_UpdateCoinSpeedBonus(KartItemOpsView *self);
void CarObject_ProcessWarpAndDash(CarObjWarpView *self);
struct CarObjMainView;
void CarObject_MainUpdate(struct CarObjMainView *self, void *arg);
void CarObject_FrameUpdate(CarObjFrameView *self, void *arg);
void CarObject_ApplyInput_AI(CarObjInputAIView *self, unsigned char active, float in1, float in2, float in3, float in4);
void CarObject_ApplyInput(CarObjInputAIView *self, float in1, float in2, float in3, unsigned char active);
C_REGION_END
#pragma cplusplus on
struct KartItemObj;
extern "C" void *KartItem_Dtor(KartItemObj *self, short flag);
#pragma cplusplus off
C_REGION_BEGIN
void KartItem_UpdateShadowBillboardAndViewport(KartItemOpsView *self, int arg2, int arg3);
unsigned int KartItem_AdvanceAnim3c(const KartItemOpsView *self);
float CarObject_CalcSpeedRatio(KartItemOpsView *self);
float KartItem_GetMaxSpeedWithBonus(KartItemOpsView *self);
float KartItem_GetCurrentSpeedWithBonus(const KartItemOpsView *self);
float *CarObject_GetTransformMatrix(CarObjGetterView *self);
KartMovementSpeedView *CarObject_GetKartMovementPtr(CarObjGetterView *self);
void *KartItem_GetCarObjectSoundCh(CarObjGetterView *self);
void *CarObject_GetRenderObj(CarObjGetterView *self);
unsigned char KartItem_GetByte_f4(CarObjGetterView *self);
unsigned char KartItem_GetBoostArmedAndTimer(CarObjGetterView *self, float *outTimer);
unsigned char CarObject_IsAirborne(CarObjGetterView *self);
unsigned char KartItem_GetCarObjectState_2bc(CarObjGetterView *self);
void KartItem_ResetStrPcbToIdle(KartItemOpsView *self);
void KartItem_SetStrPcbIntensityFromSpeed(KartItemOpsView *self, float speed);
void KartItem_SetStrPcbCmd2fFromFloat(KartItemOpsView *self, float value);
void KartItem_SetStrPcbCmd2eFromFloat(KartItemOpsView *self, float value);
void KartItem_SetStrPcbCmd2dFromFloat(KartItemOpsView *self, float value);
int KartItem_CancelActiveEffect(KartItemOpsView *self);
unsigned char CarObject_ApplyDriftBoost(KartItemOpsView *self, int id, float amount);
void KartMovement_SetMueScale(KartItemOpsView *self, float v);
void KartMovement_SetSpeedScale(KartItemOpsView *self, float v);
void KartItem_GetCarVelocityVec3(KartItemOpsView *self, Vec3 *out);
void KartItem_SetCarVelocityVec3(KartItemOpsView *self, Vec3 *v);
void KartItem_StopCarObjectSE(KartItemOpsView *self, float y);
unsigned char KartItem_TryArmBoostOnLanding(KartItemOpsView *self, unsigned char spin);
void KartItem_SetCarObjectField2d4Float(KartItemOpsView *self, float v);
void KartItem_SetCarObjectField1c8Float(KartItemOpsView *self, float v);
void CarObject_SetPosition(KartItemOpsView *self, void *pos);
void CarObject_SetMatrix(const KartItemOpsView *self, float *mtx);
void CarObject_SetRotation(const KartItemOpsView *self, float *m);
void KartItem_OnFallOffOrDeath(KartItemOpsView *self);
int CarObject_HandleItemEffect(ItemSecondaryLane *self, int itemId);
int ItemEffect_SelectAndDispatch_Wrap(ItemEffectTable *self, int itemId, void *itemObj, int arg4);
int ItemEffect_SelectAndDispatch(ItemEffectTable *self, int itemId, void *itemObj, int arg4);
int ItemEffect_GenericHandler(ItemEffectTable *self, int itemId, void *itemObj, int arg4);
int ItemEffect_OnHit(ItemEffectTable *self, const ItemEffectDesc *desc, int itemId, void *itemObj, int arg4);
void ItemEffect_Dispatch(ItemEffectLane *lane, KartItemOpsView *owner, unsigned char kind, void *effectState, void *mediaReq, const ItemEffectDesc *desc, int itemId, void *itemObj, int arg4, float intensity);
void KartItem_TickActiveEffectsTwoLane(ItemEffectTable *self);
void KartItem_TickStatusEffectsByFlag(ItemEffectTable *self);
int ItemEffectDesc_OnApply_BoostLandingSE(const ItemEffectDesc *desc, KartItemOpsView *owner, void *effectState, void *mediaReq, void *itemObj, unsigned char kind, unsigned char isPrimary);
int ItemEffectDesc_OnApply_FreezeKartOrSlowdown(const ItemEffectDesc *desc, KartItemOpsView *owner, void *effectState, void *mediaReq, void *itemObj, unsigned char kind, unsigned char isPrimary);
int ItemEffectDesc_OnApply_MushroomBoost(const ItemEffectDesc *desc, KartItemOpsView *owner, void *effectState, void *mediaReq, void *itemObj, unsigned char kind, unsigned char isPrimary);

/* .rodata 0x802EBA18..0x802EDB20 is owned by this TU: the tables are
 * file-local, so functions that touch two or more of them address them off
 * one section anchor (lis/addi rBase, then addi rX, rBase, off), as
 * ItemEffect_TryStartByCategory does. */
/* element type read off the values (all floats), not from code */
static const float lbl_802EBA18[255] = {
    1.0f, 0.7f, 0.9f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f,
    83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f,
    83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f,
    83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f,
    0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f,
    83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f,
    83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
    83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f,
    83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f,
    83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f,
    83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f
};
static const float KartMovement_UpdateBoostVisualBlend_rodata_802EBE14[8] = {
    0.625f, 0.5555556f, 0.1f, 0.0325f, 1.25f, 0.5555556f, 0.2f, 0.065f
};
/* Initial values of the half-extent / centre vectors in
 * CarObjectManager_RunKartKartCollisionSweep (kart A, then kart B). They are four
 * separate objects: the function addresses them from the pooled .rodata base. */
static const Vec3 lbl_802EBE34 = { 0.0f, 0.0f, 0.0f };
static const Vec3 lbl_802EBE40 = { 0.0f, 0.0f, 0.0f };
static const Vec3 lbl_802EBE4C = { 0.0f, 0.0f, 0.0f };
static const Vec3 lbl_802EBE58 = { 0.0f, 0.0f, 0.0f };
static const ItemRemapEntry ItemEffect_SelectAndDispatch_rodata_802EBE64[7] = {
    {1, 119, 3, {23, 43, 62}},
    {0, 71, 2, {279, 23, -1}},
    {0, 3, 3, {285, 281, 282}},
    {0, 7, 3, {285, 281, 282}},
    {0, 102, 3, {285, 281, 23}},
    {0, 3, 3, {285, 281, 23}},
    {0, 88, 3, {285, 281, 23}},
};
static const ItemEffectDesc ItemEffect_GenericHandler_rodata_802EBF0C[58] = {
    {0, 43, 1, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 4, 8.0f, 0.8f, 0.8f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 48, 1, {0, 0, 0}, 30, 60, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 49, 1, {0, 0, 0}, 30, 60, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 70, 1, {0, 0, 0}, 30, 180, 1, {0, 0, 0}, 1, 3.0f, 0.33333334f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 45, 1, {0, 0, 0}, 30, 180, 1, {0, 0, 0}, 1, 3.0f, 0.33333334f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 57, 1, {0, 0, 0}, 10, 12, 0, {0, 0, 0}, 2, 1.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 3, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 58, 1, {0, 0, 0}, 10, 12, 0, {0, 0, 0}, 2, 1.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 3, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 72, 1, {0, 0, 0}, 30, 300, 0, {0, 0, 0}, 7, 5.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 1, 5.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 91, 1, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 6, 8.0f, 3.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 92, 1, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 5, 8.0f, 1.0f, 0.0f, 1.0f, 0.01f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 93, 1, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 2, 8.0f, 0.8f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 80, 1, {0, 0, 0}, 30, 21, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 89, 1, {0, 0, 0}, 30, 300, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 104, 1, {0, 0, 0}, 30, 180, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 2, 3.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 116, 1, {0, 0, 0}, 30, 300, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 101, 1, {0, 0, 0}, 30, 21, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 64, 1, {0, 0, 0}, 30, 21, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 105, 1, {0, 0, 0}, 30, 60, 1, {0, 0, 0}, 2, 1.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 74, 1, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 4, 8.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 75, 1, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 4, 8.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 90, 1, {0, 0, 0}, 30, 600, 0, {0, 0, 0}, 2, 10.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 1, 10.0f, 0.5f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 114, 1, {0, 0, 0}, 30, 300, 0, {0, 0, 0}, 9, 5.0f, 16.0f, 0.0f, 0.0f, 0.0f, 0.0f, 2, 5.0f, 0.5f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 115, 1, {0, 0, 0}, 30, 300, 0, {0, 0, 0}, 8, 5.0f, 0.75f, 0.0f, 0.0f, 0.0f, 0.0f, 2, 5.0f, 0.5f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 85, 1, {0, 0, 0}, 30, 1800, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 81, 1, {0, 0, 0}, 30, 600, 0, {0, 0, 0}, 2, 10.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 103, 1, {0, 0, 0}, 30, 600, 0, {0, 0, 0}, 2, 10.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 113, 1, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 2, 0.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 60, 1, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 117, 1, {0, 0, 0}, 30, 600, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 86, 1, {0, 0, 0}, 30, 300, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 5.0f, 0.8f, 0, 0.0f, 1, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 87, 1, {0, 0, 0}, 30, 300, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 5.0f, 0.8f, 0, 0.0f, 1, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 158, 1, {0, 0, 0}, 30, 300, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 5.0f, 0.8f, 0, 0.0f, 1, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 144, 1, {0, 0, 0}, 30, 300, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 5.0f, 0.8f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 146, 1, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 8.0f, 0.5f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 152, 1, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 5.0f, 0.8f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 142, 1, {0, 0, 0}, 10, 12, 0, {0, 0, 0}, 2, 1.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 3, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 151, 1, {0, 0, 0}, 30, 600, 0, {0, 0, 0}, 2, 10.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 141, 1, {0, 0, 0}, 30, 180, 1, {0, 0, 0}, 1, 3.0f, 0.33333334f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 136, 1, {0, 0, 0}, 30, 1800, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 143, 1, {0, 0, 0}, 30, 1800, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 147, 1, {0, 0, 0}, 30, 1800, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 148, 1, {0, 0, 0}, 30, 1800, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 149, 1, {0, 0, 0}, 30, 600, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 73, 0, {0, 0, 0}, 30, 0, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, (ItemEffectApplyFn)ItemEffectDesc_OnApply_MushroomBoost, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 59, 0, {0, 0, 0}, 30, 0, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, (ItemEffectApplyFn)ItemEffectDesc_OnApply_FreezeKartOrSlowdown, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {1, 44, 1, {0, 0, 0}, 30, 60, 0, {0, 0, 0}, 2, 1.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, (ItemEffectApplyFn)ItemEffectDesc_OnApply_BoostLandingSE, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {1, 42, 1, {0, 0, 0}, 30, 60, 1, {0, 0, 0}, 3, 0.2f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {1, 83, 0, {0, 0, 0}, 1, 120, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 2, 2.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {1, 280, 0, {0, 0, 0}, 24, 6, 1, {0, 0, 0}, 3, 0.1f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 278, 0, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 2, 8.0f, 1.0f, 0.01f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 281, 0, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 4, 8.0f, 1.0f, 0.5f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 279, 0, {0, 0, 0}, 30, 480, 0, {0, 0, 0}, 2, 8.0f, 1.0f, 0.02f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 289, 0, {0, 0, 0}, 30, 840, 0, {0, 0, 0}, 2, 14.0f, 1.0f, 0.02f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 285, 1, {0, 0, 0}, 30, 600, 0, {0, 0, 0}, 2, 10.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 286, 1, {0, 0, 0}, 30, 780, 0, {0, 0, 0}, 2, 13.0f, 1.0f, 0.05f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 287, 0, {0, 0, 0}, 30, 660, 0, {0, 0, 0}, 4, 11.0f, 1.0f, 0.5f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 0, 0.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 282, 0, {0, 0, 0}, 30, 300, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 1, 5.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {0, 288, 0, {0, 0, 0}, 30, 600, 0, {0, 0, 0}, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0.0f, 0.0f, 1, 10.0f, 0, {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
};
static const ProjFxEntry ItemEffect_Projectile_rodata_802ED5B4[26] = {
    {95, 0.3f, 1, -1, -1},
    {96, 0.3f, 1, -1, -1},
    {69, 0.5f, 1, -1, -1},
    {270, 0.5f, 2, -1, -1},
    {55, 0.3f, 1, -1, -1},
    {61, 0.5f, 1, -1, -1},
    {118, 0.3f, 1, -1, -1},
    {56, 0.3f, 1, -1, -1},
    {106, 0.3f, 1, -1, -1},
    {65, 0.3f, 2, -1, -1},
    {68, 0.7f, 2, -1, -1},
    {67, 0.7f, 2, -1, -1},
    {120, 0.3f, 2, -1, -1},
    {2, 0.7f, 3, -1, -1},
    {137, 0.7f, 3, -1, -1},
    {1, 0.7f, 3, -1, -1},
    {9, 0.7f, 3, -1, -1},
    {11, 0.7f, 3, -1, -1},
    {6, 0.7f, 3, -1, -1},
    {4, 0.7f, 3, -1, -1},
    {5, 0.7f, 3, -1, -1},
    {10, 0.7f, 3, -1, -1},
    {121, 0.7f, 3, -1, -1},
    {63, 0.7f, 2, 91, -1},
    {290, 0.9f, 2, -1, -1},
    {291, 0.9f, 1, -1, -1},
};
static const TrapFxEntry ItemEffect_Trap_rodata_802ED7BC[11] = {
    {50, 0.5f, 24.0f, 30, -1, -1},
    {156, 0.5f, 24.0f, 30, -1, -1},
    {98, 0.5f, 24.0f, 45, -1, -1},
    {53, 0.5f, 24.0f, 30, -1, -1},
    {108, 0.5f, 24.0f, 30, 74, 300},
    {52, 0.5f, 24.0f, 60, -1, -1},
    {54, 0.5f, 24.0f, 30, 93, 480},
    {8, 0.5f, 24.0f, 60, 278, 360},
    {51, 0.5f, 24.0f, 30, 74, -1},
    {284, 0.5f, 24.0f, 60, -1, -1},
    {97, 0.5f, 24.0f, 30, -1, -1},
};
static const ItemCatEntry12 ItemEffect_Explosion_rodata_802ED8C4[9] = {
    {112, -1, -1},
    {76, -1, -1},
    {99, -1, -1},
    {46, -1, -1},
    {150, -1, -1},
    {138, -1, -1},
    {47, -1, -1},
    {62, -1, -1},
    {77, -1, -1},
};
static const ItemCatEntry12 lbl_802ED930[1] = {
    {79, -1, -1},
};
static const ItemCatEntry16 lbl_802ED93C[1] = {
    {107, 60, -1, -1},
};
/* element type read off the values (all small integers), not from code */
static const int CarObject_HandleItemEffect_rodata_802ED94C[38] = {
    23, 36, 21, 31, 30, 32, 22, 16,
    14, 40, 38, 37, 12, 20, 13, 17,
    24, 19, 33, 39, 15, 25, 321, 27,
    26, 322, 28, 29, 35, 34, 82, 155,
    139, 145, 153, 140, 157, 154
};
static const unsigned int KartItem_ApplyImpactReflectAndDampVelocity_rodata_802ED9E4[4] = {
    0x0000009B, 0x0000008C, 0x0000009D, 0x0000009A,
};
static const unsigned int KartItem_PerFrameStep_rodata_802ED9F4[3] = {
    0x00000000, 0x00000000, 0x00000000,
};
static const char lbl_802EDA20[51] = "clCarObject::clBodyDamageEffector result is error\n";
static const char lbl_802EDA80[34] = "vector::construction length error";


int ItemEffect_TryStartByCategory_Wrap(ItemStateBlock *self, int itemId, void *arg);
int ItemEffect_TryStartByCategory(ItemStateBlock *self, int itemId, void *arg);
void ItemEffect_Explosion(ItemStateBlock *self, int idx, const void *arg);
void ItemEffect_Trap(ItemStateBlock *self, int idx, void *arg);
void ItemEffect_Projectile(ItemStateBlock *self, int idx, void *arg);
int ItemTable_FindEntryByIdStride16(ItemCatEntry16 *tbl, int count, int itemId);
int ItemTable_FindEntryByIdStride12_v1(ItemCatEntry12 *tbl, int count, int itemId);
int ItemTable_FindEntryByIdStride12_v2(ItemCatEntry12 *tbl, int count, int itemId);
int ItemTable_FindEntryByIdStride24(ItemCatEntry24 *tbl, int count, int itemId);
int ItemTable_FindEntryByIdStride20(ItemCatEntry20 *tbl, int count, int itemId);
void CarObject_GetField304Vec3(Vec3 *out, CarObjAux304View *car);
void CarObjectManager_RunKartKartCollisionSweep(CarObjectManager *self);
Bitset *dtor_80052200(Bitset *self, short flag);
unsigned char Bitset_TestBit(Bitset *self, unsigned long idx);
void Bitset_SetBit(Bitset *self, unsigned long idx, unsigned char val);
void Bitset_Init(Bitset *self, unsigned long n, const unsigned char *pval);
unsigned long Bitset_MaxSize(void);
void *dtor_800524CC(void *self, short flag);
void StlList_RemoveByValueField(StlList *l, StlListValRef key);
C_REGION_END
#pragma cplusplus on
struct StlEraseIter {
    StlListNode *node;
    StlEraseIter(StlListNode *n) : node(n) {}
    StlEraseIter(const StlEraseIter &o) : node(o.node) {}
};
extern "C" StlEraseIter StlList_EraseRange(StlList *l, StlEraseIter first, StlEraseIter last);
/* list<T>::insert node/value/iterator types (0x80052684) */
struct StlInsValue {
    void *obj;
    StlInsValue(const StlInsValue &v) : obj(v.obj) {}
};

struct StlInsNode {
    StlInsNode *prev;
    StlInsNode *next;
    StlInsValue value;
};

struct StlInsIter {
    StlInsNode *node;
    StlInsIter(StlInsNode *p) : node(p) {}
    StlInsIter(const StlInsIter &p) : node(p.node) {}
};

extern "C" StlInsIter StlList_InsertBefore(StlList *l, StlInsIter &pos, const StlInsValue &value);
#pragma cplusplus off
C_REGION_BEGIN
void StlList_InitEmpty(StlList *l);
void dtor_8005278C(void);
void *dtor_80052808(void *self, short flag);
void *dtor_8005285C(void *self, short flag);
void dtor_800528B0(void);
void dtor_8005292C(void);
C_REGION_END
#pragma cplusplus on
extern "C" void *dtor_800529A8(void *self, short flag) throw();
#pragma cplusplus off
C_REGION_BEGIN
void dtor_80052A58(void);
void dtor_80052AD4(void);
void dtor_80052B50(void);
void dtor_80052BCC(void);
void dtor_80052C48(void);
void dtor_80052CC4(void);
void dtor_80052D40(void);
void KartMovement_UpdateBoostVisualBlend(KartDriverBusView *drv, KartMovementSpeedView *mv, float *outA, float *outB, int *counter);

/* --- extern decls: extab symbolic refs (dtors / typeids) --- */
extern void __dt__11ScopedTimerFv();
extern void Vec3c_Dtor();
extern void __dt__Q23std9exceptionFv();
extern void dtor_80038E30();

/* --- extab (manual emit, .extab_user -> extab via objcopy) --- */
#pragma section R ".extab_user"
__declspec(section ".extab_user") static const struct { unsigned int f0; unsigned int f1; unsigned int f2; unsigned int f3; unsigned int f4; void *f5; } extab_KartItem_OnKartHit = { 0x380A0000, 0x000001E0, 0x00030010, 0x00000000, 0x82000008, (void *)&Vec3c_Dtor };
__declspec(section ".extab_user") static const struct { unsigned int f0; unsigned int f1; unsigned int f2; unsigned int f3; unsigned int f4; unsigned int f5; unsigned int f6; void *f7; unsigned int f8; void *f9; } extab_ItemEffect_TryStartByCategory = { 0x280A0000, 0x000001FC, 0x00000018, 0x000002B8, 0x00000020, 0x00000000, 0x82000014, (void *)&Vec3c_Dtor, 0x82000008, (void *)&Vec3c_Dtor };
__declspec(section ".extab_user") static const struct { unsigned int f0; unsigned int f1; unsigned int f2; unsigned int f3; unsigned int f4; unsigned int f5; unsigned int f6; void *f7; unsigned int f8; void *f9; unsigned int f10; void *f11; } extab_ItemEffect_Explosion = { 0x180A0000, 0x0000011C, 0x001A0020, 0x000001B0, 0x00000018, 0x00000000, 0x0200000C, (void *)&Vec3c_Dtor, 0x02000018, (void *)&Vec3c_Dtor, 0x82000024, (void *)&Vec3c_Dtor };
__declspec(section ".extab_user") static const struct { unsigned int f0; unsigned int f1; unsigned int f2; unsigned int f3; unsigned int f4; void *f5; } extab_ItemEffect_Trap = { 0x10CA0000, 0x000001E0, 0x00000010, 0x00000000, 0x82000014, (void *)&Vec3c_Dtor };
__declspec(section ".extab_user") static const struct { unsigned int f0; unsigned int f1; unsigned int f2; unsigned int f3; unsigned int f4; void *f5; unsigned int f6; void *f7; } extab_ItemEffect_Projectile = { 0x100A0000, 0x00000214, 0x00000010, 0x00000000, 0x0200001C, (void *)&Vec3c_Dtor, 0x82000028, (void *)&Vec3c_Dtor };
__declspec(section ".extab_user") static const struct { unsigned int f0; unsigned int f1; unsigned int f2; unsigned int f3; unsigned int f4; void *f5; } extab_KartItem_ApplyImpactImpulseAndRumble = { 0x108A0000, 0x00000148, 0x00180010, 0x00000000, 0x8200002C, (void *)&Vec3c_Dtor };
__declspec(section ".extab_user") static const struct { unsigned int f0; unsigned int f1; unsigned int f2; unsigned int f3; unsigned int f4; void *f5; } extab_KartItem_Tick = { 0x110A0000, 0x000003C4, 0x00000010, 0x00000000, 0x82000014, (void *)&Vec3c_Dtor };
__declspec(section ".extab_user") static const struct { unsigned int f0; unsigned int f1; unsigned int f2; unsigned int f3; unsigned int f4; unsigned int f5; unsigned int f6; void *f7; unsigned int f8; void *f9; } extab_KartItem_PerFrameStep = { 0x184A0000, 0x00000320, 0x00A30018, 0x00000878, 0x00A20020, 0x00000000, 0x82000048, (void *)&Vec3c_Dtor, 0x8200003C, (void *)&Vec3c_Dtor };
__declspec(section ".extab_user") static const struct { unsigned int f0; unsigned int f1; unsigned int f2; unsigned int f3; unsigned int f4; void *f5; unsigned int f6; void *f7; unsigned int f8; void *f9; unsigned int f10; void *f11; } extab_CarObject_MainUpdate = { 0x314A0000, 0x00000504, 0x00D50010, 0x00000000, 0x0200000C, (void *)&dtor_800524CC, 0x0200001C, (void *)&Vec3c_Dtor, 0x02000028, (void *)&Vec3c_Dtor, 0x82000034, (void *)&Vec3c_Dtor };
__declspec(section ".extab_user") static const struct { unsigned int f0; unsigned int f1; unsigned int f2; unsigned int f3; unsigned int f4; unsigned int f5; unsigned int f6; unsigned int f7; unsigned int f8; unsigned int f9; unsigned int f10; unsigned int f11; unsigned int f12; void *f13; unsigned int f14; void *f15; unsigned int f16; void *f17; } extab_CarObjectManager_RunKartKartCollisionSweep = { 0x480A0000, 0x00000080, 0x00170040, 0x000000F4, 0x00340038, 0x000001DC, 0x00490030, 0x0000030C, 0x00040038, 0x00000338, 0x00000040, 0x00000000, 0x020000F0, (void *)&__dt__15CollisionObjectFv, 0x02000148, (void *)&__dt__15CollisionObjectFv, 0x82000084, (void *)&dtor_80052200 };
__declspec(section ".extab_user") static const struct { unsigned int f0; unsigned int f1; unsigned int f2; unsigned int f3; unsigned int f4; void *f5; } extab_CarObject_FrameUpdate = { 0x104A0000, 0x00000040, 0x00170010, 0x00000000, 0x82000008, (void *)&__dt__11ScopedTimerFv };
/* extab_dtor_8005278C: auto-emitted (real C++ dtor, see body) */
/* extab_dtor_800528B0: auto-emitted (real C++ dtor, see body) */
/* extab_dtor_8005292C: auto-emitted (real C++ dtor, see body) */
/* extab_dtor_80052A58: auto-emitted (real C++ dtor, see body) */
/* extab_dtor_80052AD4: auto-emitted (real C++ dtor, see body) */
/* extab_dtor_80052B50: auto-emitted (real C++ dtor, see body) */
/* extab_dtor_80052BCC: auto-emitted (real C++ dtor, see body) */
/* extab_dtor_80052C48: auto-emitted (real C++ dtor, see body) */
/* extab_dtor_80052CC4: auto-emitted (real C++ dtor, see body) */
/* extab_dtor_80052D40: auto-emitted (real C++ dtor, see body) */

/* --- extabindex (manual emit, .extabindex_user -> extabindex via objcopy) --- */
#pragma section R ".extabindex_user"
__declspec(section ".extabindex_user") static const struct { void *fn; unsigned int fn_size; void *extab; } extabindex_KartItem_OnKartHit = {
    (void *)&KartItem_OnKartHit, 0x00000680, (void *)&extab_KartItem_OnKartHit
};
__declspec(section ".extabindex_user") static const struct { void *fn; unsigned int fn_size; void *extab; } extabindex_KartItem_ApplyImpactImpulseAndRumble = {
    (void *)&KartItem_ApplyImpactImpulseAndRumble, 0x00000520, (void *)&extab_KartItem_ApplyImpactImpulseAndRumble
};
__declspec(section ".extabindex_user") static const struct { void *fn; unsigned int fn_size; void *extab; } extabindex_KartItem_Tick = {
    (void *)&KartItem_Tick, 0x00000874, (void *)&extab_KartItem_Tick
};
__declspec(section ".extabindex_user") static const struct { void *fn; unsigned int fn_size; void *extab; } extabindex_KartItem_PerFrameStep = {
    (void *)&KartItem_PerFrameStep, 0x00000C44, (void *)&extab_KartItem_PerFrameStep
};
__declspec(section ".extabindex_user") static const struct { void *fn; unsigned int fn_size; void *extab; } extabindex_CarObject_MainUpdate = {
    (void *)&CarObject_MainUpdate, 0x00000AC8, (void *)&extab_CarObject_MainUpdate
};
__declspec(section ".extabindex_user") static const struct { void *fn; unsigned int fn_size; void *extab; } extabindex_CarObject_FrameUpdate = {
    (void *)&CarObject_FrameUpdate, 0x00000114, (void *)&extab_CarObject_FrameUpdate
};
__declspec(section ".extabindex_user") static const struct { void *fn; unsigned int fn_size; void *extab; } extabindex_ItemEffect_TryStartByCategory = {
    (void *)&ItemEffect_TryStartByCategory, 0x00000344, (void *)&extab_ItemEffect_TryStartByCategory
};
__declspec(section ".extabindex_user") static const struct { void *fn; unsigned int fn_size; void *extab; } extabindex_ItemEffect_Explosion = {
    (void *)&ItemEffect_Explosion, 0x000001EC, (void *)&extab_ItemEffect_Explosion
};
__declspec(section ".extabindex_user") static const struct { void *fn; unsigned int fn_size; void *extab; } extabindex_ItemEffect_Trap = {
    (void *)&ItemEffect_Trap, 0x0000023C, (void *)&extab_ItemEffect_Trap
};
__declspec(section ".extabindex_user") static const struct { void *fn; unsigned int fn_size; void *extab; } extabindex_ItemEffect_Projectile = {
    (void *)&ItemEffect_Projectile, 0x00000248, (void *)&extab_ItemEffect_Projectile
};
__declspec(section ".extabindex_user") static const struct { void *fn; unsigned int fn_size; void *extab; } extabindex_CarObjectManager_RunKartKartCollisionSweep = {
    (void *)&CarObjectManager_RunKartKartCollisionSweep, 0x0000036C, (void *)&extab_CarObjectManager_RunKartKartCollisionSweep
};
/* --- asm function bodies (.text order = fn address order) --- */
C_REGION_END
#pragma cplusplus on
struct OnHitDispatcherCpp {
    virtual void onHitEvent(OnHitEvent *ev, int param);     /* vtable +0x8 */
};
struct OnHitSelfCpp {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void applyEffect(OnHitEvent *ev, int param);    /* vtable +0x34 */
};
static inline void OnHit_Sub3(float *o, float x, float y, float z, const float *q) { o[0] = x - q[12]; o[1] = y - q[13]; o[2] = z - q[14]; }
static inline unsigned char OnHit_Test(OnHitBusView *bus, unsigned long long mask) {
    return Flags_Test(bus->flags, mask);
}
#pragma exceptions off
extern "C" unsigned char KartItem_OnKartHit(KartItemHit *self, KartDriverHitView *victim) { /* 0x8004A238 size:0x680 */
    /* The three float blocks are separate locals written through pointer
     * locals: a local whose address is only held by a pointer keeps its
     * stores (as plain arrays the unread copy slots disappear) and those
     * stores do not alias loads through other pointers
     * (docs/regalloc_patterns.md section 131). */
    float mA[16];               /* sp+0x54 */
    float mB[16];               /* sp+0x14 */
    float d[3];                 /* sp+0x8 */
    float *pA = mA;
    float *pB = mB;
    float *pd = d;
    OnHitEvent ev;              /* sp+0x94 */
    OnHitBusView *bus;          /* r25 */
    unsigned char fresh;        /* r26 */
    KartRootMtxView *rm;        /* r29 */
    unsigned char b28;          /* r28 */
    unsigned char b27;          /* r27 */
    unsigned char b26;          /* r26 (reuse) */
    unsigned char b25;          /* r25 (reuse) */
    unsigned char ok;
    KartDriverHitView *drv;
    KartDriverHitView *drv2;
    unsigned long long vf;
    float mx;
    float my;
    float mz;

    bus = self->ownerDriver->itemBus;
    ok = IsRaceStarted();
    if (ok != 0) {
        if (self->hitState109 == 0) {
            if (OnHit_Test(bus, 0x80ULL) == 1) {
                return 0;
            }
            if (OnHit_Test(victim->itemBus, 0x80ULL) == 1) {
                return 0;
            }
        }
        rm = (KartRootMtxView *)KartDriver_GetKartRootMtx(victim);
        drv = self->ownerDriver;
        if ((drv->itemBus->flags & 0x30000000ULL) == 0) {
            float *t;
            int i;

            t = self->movement->transform;
            for (i = 0; i < 16; i++) {
                pA[i] = t[i];
            }
            {
                float dot;
                OnHit_Sub3(pd, rm->posX, rm->posY, rm->posZ, pA);
                dot = pd[0] * pA[0] + pd[1] * pA[1] + pd[2] * pA[2];
                if (dot > 0.0f) {
                    KartReaction_Side(drv);
                } else {
                    KartReaction_Front(drv);
                }
            }
        }
        fresh = 0;
        if (bus->lastVictim == 0) {
            if ((self->ownerDriver->itemBus->flags & 0x30000000ULL) == 0) {
                SoundObj_PlaySE_Direct(self->soundCtrl, 0x58);
                SoundObj_PlaySE(self->soundCtrl, 0x11);
                RaceVoice_SetRivalPair(self->ownerDriver, victim);
                if (self->hitTimerC4 <= 0) {
                    void *rank;

                    fresh = 1;
                    rank = SINGLETON_INSTANCE(g_rankLog);
                    if (rank != 0) {
                        RankLog_OnMatchEnd(rank, self->raceScore10, self->ownerDriver, victim);
                    }
                }
            }
            if (OnHit_Test(self->ownerDriver->itemBus, 0x10000000ULL) == 1) {
                SoundObj_PlaySE_Direct(self->soundCtrl, 0xc6);
            }
            self->hitTimerC4 = 0x3c;
        }
        bus->lastVictim = victim;
        if (fresh == 1) {
            if (self->coinPenaltyFD != 0) {
                if (self->raceScore10 != 4) {
                    CoinSystem_RemoveCoins(self->ownerDriver, 1);
                } else {
                    KartDriverHitView *d2 = self->ownerDriver;
                    int n = d2->coins2cc - 1;
                    if (n < 0) {
                        n = 0;
                    }
                    d2->coins2cc = n;
                }
                self->coinSnapC8 = self->ownerDriver->coins2cc;
            }
        }
        KartItem_ApplyImpactImpulseAndRumble((KartItemOpsView *)self, 1, rm->posX, rm->posY, rm->posZ);
        if (self->hitState109 == 1) {
            return 1;
        }
        /* fakematch (hand): the volatile read in the second owner test makes
         * the owner's bus pointer and flags load twice, as in the target (the
         * first test can be plain); the victim's flags load once (vf).
         * natural: unknown, four plain tests share both loads. */
        drv2 = self->ownerDriver;
        b28 = Flags_Test(drv2->itemBus->flags, 0x20000000ULL);
        vf = victim->itemBus->flags;
        b27 = Flags_Test(vf, 0x20000000ULL);
        b26 = Flags_Test((*(OnHitBusView * volatile *)&drv2->itemBus)->flags, 0x10000000ULL);
        b25 = Flags_Test(vf, 0x10000000ULL);
        memset(&ev, 0, 0x1ec);
        {
            float *t2;
            int j;

            t2 = self->movement->transform;
            for (j = 0; j < 16; j++) {
                pB[j] = t2[j];
            }
            /* fakematch (hand): y is summed before x and z, each sum in its own
             * local. natural: one vector expression, (root + trans) * 0.5f. */
            {
                float mb12 = pB[12];
                float mb13 = pB[13];
                float mb14 = pB[14];
                float sy = rm->posY + mb13;
                float sx = rm->posX + mb12;
                float sz = rm->posZ + mb14;
                my = 0.5f * sy;
                mx = 0.5f * sx;
                mz = 0.5f * sz;
            }
            ev.posX = mx;
            ev.posY = my;
            ev.posZ = mz;
        }
        if (b28 == 1 && b27 == 0) {
            if (victim->state1f4 >= 0 && victim->state1f4 <= 3) {
                ev.kind = 2;
                ((OnHitDispatcherCpp *)victim->dispatcher)->onHitEvent(&ev, 0x122);
            } else {
                ev.kind = 0x3d;
                ((OnHitDispatcherCpp *)victim->dispatcher)->onHitEvent(&ev, -1);
            }
        } else if (b28 == 0 && b27 == 1) {
            ev.kind = 2;
            ((OnHitSelfCpp *)self)->applyEffect(&ev, -1);
        } else if (b26 == 1 && b25 == 0) {
            if (victim->state1f4 >= 0 && victim->state1f4 <= 3) {
                ev.kind = 2;
                ((OnHitDispatcherCpp *)victim->dispatcher)->onHitEvent(&ev, 0x123);
            } else {
                ev.kind = 0x3d;
                ((OnHitDispatcherCpp *)victim->dispatcher)->onHitEvent(&ev, -1);
            }
        } else if (b26 == 0 && b25 == 1) {
            ev.kind = 2;
            ((OnHitSelfCpp *)self)->applyEffect(&ev, 0x123);
        }
        return 1;
    }
    return ok;
}
#pragma exceptions reset
C_REGION_BEGIN

C_REGION_END
/* ---- clCarObject and its parts ---- */
#include "game/types/KartDriver.h"
#include "game/types/TornadoEffect.h"
#include "game/types/KartAudioChannel.h"
class clCarObject;
class clHitReaction;
#include "game/types/Vec3c.h"
struct Owned8005278C {
    char opaque[0x24];
    Owned8005278C(bool);
    ~Owned8005278C();
};
struct Owned800528B0 {
    char opaque[0x28];
    Owned800528B0(clCarObject *);
    ~Owned800528B0();
};
struct Owned8005292C {
    char opaque[0x4c];
    Owned8005292C(clCarObject *, unsigned char);
    ~Owned8005292C();
};
struct Owned80052A58 {
    char opaque[0x1c];
    Owned80052A58(struct Owned80052CC4 *, TornadoEffect *, struct Owned80052AD4 *, unsigned char);
    ~Owned80052A58();
};
struct Owned80052AD4 {
    char opaque[0xd4];
    Owned80052AD4(int, int, int, struct Owned80052CC4 *, unsigned char, int, int, float);
    ~Owned80052AD4();
};
struct Owned80052BCC {
    char opaque[0x30];
    Owned80052BCC(int);
    ~Owned80052BCC();
};
struct Owned80052CC4 {
    char opaque[0x324];
    Owned80052CC4(int, void *, KartAudioChannel *, float, float, float);
    ~Owned80052CC4();
};
void *operator new(size_t);
void operator delete(void *) throw();
void *operator new(size_t, const char *, int);
struct Holder8005278C {
    Owned8005278C *p; /* 0x0 */
    Holder8005278C(Owned8005278C *q) : p(q) {}
    Owned8005278C *get() const { return p; }
    ~Holder8005278C() throw();
};
struct Holder800528B0 {
    Owned800528B0 *p; /* 0x0 */
    Holder800528B0(Owned800528B0 *q) : p(q) {}
    Owned800528B0 *get() const { return p; }
    ~Holder800528B0() throw();
};
struct Holder8005292C {
    Owned8005292C *p; /* 0x0 */
    Holder8005292C(Owned8005292C *q) : p(q) {}
    Owned8005292C *get() const { return p; }
    ~Holder8005292C() throw();
};
struct Holder80052A58 {
    Owned80052A58 *p; /* 0x0 */
    Holder80052A58(Owned80052A58 *q) : p(q) {}
    Owned80052A58 *get() const { return p; }
    ~Holder80052A58() throw();
};
struct Holder80052AD4 {
    Owned80052AD4 *p; /* 0x0 */
    Holder80052AD4(Owned80052AD4 *q) : p(q) {}
    Owned80052AD4 *get() const { return p; }
    /* getter with a local: the camera argument of the fade ctor is then evaluated (loaded)
     * before the plain .p arguments, as in the target (regalloc_patterns 91). */
    Owned80052AD4 *getV() const { Owned80052AD4 *r = p; return r; }
    ~Holder80052AD4() throw();
};
struct Holder80052B50 {
    TornadoEffect *p; /* 0x0 */
    Holder80052B50(TornadoEffect *q) : p(q) {}
    TornadoEffect *get() const { return p; }
    ~Holder80052B50() throw();
};
struct Holder80052BCC {
    Owned80052BCC *p; /* 0x0 */
    Holder80052BCC(Owned80052BCC *q) : p(q) {}
    Owned80052BCC *get() const { return p; }
    ~Holder80052BCC() throw();
};
struct Holder80052C48 {
    KartDriver *p; /* 0x0 */
    Holder80052C48(KartDriver *q) : p(q) {}
    KartDriver *get() const { return p; }
    ~Holder80052C48() throw();
};
struct Holder80052CC4 {
    Owned80052CC4 *p; /* 0x0 */
    Holder80052CC4(Owned80052CC4 *q) : p(q) {}
    Owned80052CC4 *get() const { return p; }
    ~Holder80052CC4() throw();
};
struct Holder80052D40 {
    KartAudioChannel *p; /* 0x0 */
    Holder80052D40(KartAudioChannel *q) : p(q) {}
    KartAudioChannel *get() const { return p; }
    ~Holder80052D40() throw();
};
struct CarSubObject {
    char opaque[0x1c];
    CarSubObject(clCarObject *);
};
struct CarSubObjectHolder {
    CarSubObject *p;
    CarSubObjectHolder(CarSubObject *q) : p(q) {}
};
struct CarSubOwned {
    clCarObject *owner;
    CarSubObjectHolder sub;
    int a8;
    int ac;
    int a10;
    CarSubOwned(clCarObject *o) : owner(o), sub(new CarSubObject(o)), a8(-1), ac(-1), a10(0) {}
};
struct CarSubHolder {
    CarSubOwned *p;
    CarSubHolder(CarSubOwned *q) : p(q) {}
    ~CarSubHolder() throw();
};
struct CarBlend4c {
    clCarObject *owner;
    Owned8005292C *steering;
    Owned800528B0 *speed;
    unsigned char active;
    float f10;
    int f14;
    int f18;
    int f1c;
    float f20;
    float f24;
    int f28;
    int f2c;
    int f30;
    int f34;
    int f38;
    float f3c;
    int f40;
    int f44;
    int f48;
    int f4c;
    int f50;
    float f54;
    inline CarBlend4c(clCarObject *o);
};
struct CarBlend4cHolder {
    CarBlend4c *p;
    CarBlend4cHolder(CarBlend4c *q) : p(q) {}
    ~CarBlend4cHolder() throw();
};
struct CarState50 {
    clCarObject *owner;
    unsigned char active;
    int f8;
    float fc;
    CarState50(clCarObject *o, unsigned char act) : owner(o), active(act), f8(-1), fc(lbl_806D26EC) {}
};
struct CarState50Holder {
    CarState50 *p;
    CarState50Holder(CarState50 *q) : p(q) {}
    ~CarState50Holder() throw();
};
#include "game/types/CollisionObject.h"
/* The two interfaces of a kart (keyed in dtor_80060024.cpp and
 * WarpZone_Dtor.cpp; slot names as in clEnemyThink.cpp). */
#include "game/types/clItemBoxResponder.h"
#include "game/types/clHitReaction.h"
/* std::list of the karts: three destructor levels, each re-guarding `this`. */
struct CollPlayerListStorage {
    StlList l;
    CollPlayerListStorage() { StlList_InitEmpty(&l); }
    ~CollPlayerListStorage() {
        StlListNode *e = (StlListNode *)&l.head;
        StlList_EraseRange(&l, StlEraseIter(e->next), StlEraseIter(e));
    }
};
struct CollPlayerListBase : CollPlayerListStorage {
    ~CollPlayerListBase() {}
};
struct CollPlayerList : CollPlayerListBase {
    ~CollPlayerList() {}
};
/* One instance, registered by the constructor (g_carObjectList). */
template <class T> class teSingleton {
public:
    teSingleton() { *(teSingleton **)&g_carObjectList = this; }
    virtual ~teSingleton() {}
};
/* The karts of a race, for the kart-kart collision sweep. */
class clCollPlayer : public teSingleton<clCollPlayer> {
public:
    clCollPlayer() : f10(0) {}
    virtual ~clCollPlayer();
    CollPlayerList list;    /* 0x4 */
    int f10;                /* 0x10 */
};
#define SCOPEDTIMER_DIVISOR lbl_806D27C8
#include "game/types/ScopedTimer.h"
class clCarObject : public clItemBoxResponder, clHitReaction {
public:
    int slot10;                         /* 0x10 */
    int character14;                    /* 0x14 */
    int arg18;                          /* 0x18 */
    int arg1c;                          /* 0x1c */
    unsigned char isPlayer20;           /* 0x20 */
    unsigned char flag21;               /* 0x21 */
    Holder80052D40 audio;               /* 0x24 */
    Holder80052CC4 movement;            /* 0x28 */
    Holder80052C48 driver;              /* 0x2c */
    Holder80052BCC input;               /* 0x30 */
    Holder80052B50 tornado;             /* 0x34 */
    Holder80052AD4 camera;              /* 0x38 */
    Holder80052A58 fade;                /* 0x3c */
    CarSubHolder sub;                   /* 0x40 */
    Holder8005292C steering;            /* 0x44 */
    Holder800528B0 speed;               /* 0x48 */
    CarBlend4cHolder blend;             /* 0x4c */
    CarState50Holder state;             /* 0x50 */
    Holder8005278C autoRun;             /* 0x54 */
    CollisionObject *probe58;                  /* 0x58 */
    CollisionObject *probe5c;                  /* 0x5c */
    float matrix[12];                   /* 0x60 */
    Vec3c position;                     /* 0x90 */
    float f9c, fa0, fa4;                /* 0x9c */
    unsigned char fa8;                  /* 0xa8 */
    float fac;                          /* 0xac */
    unsigned char fb0, fb1;             /* 0xb0 */
    float fb4, fb8, fbc;                /* 0xb4 */
    int fc0, fc4, coinCountC8;          /* 0xc0 */
    float fcc;                          /* 0xcc */
    int fd0;                            /* 0xd0 */
    unsigned char fd4, fd5;             /* 0xd4 */
    int fd8;                            /* 0xd8 */
    unsigned char fdc;                  /* 0xdc */
    int fe0;                            /* 0xe0 */
    float fe4, fe8;                     /* 0xe4 */
    int fec, ff0;                       /* 0xec */
    unsigned char ff4;                  /* 0xf4 */
    int ff8;                            /* 0xf8 */
    unsigned char ffc, ffd, ffe, fff;   /* 0xfc */
    int f100;                           /* 0x100 */
    int f104;                           /* 0x104 */
    bool autoRun108;
    unsigned char f109;     /* 0x108 */
    float f10c, f110, f114;             /* 0x10c */
    unsigned char autoRunMode(int pathId) const {
        return pathId == -1 && slot10 == 4 && (int)g_gameMode == 1;
    }
    clCarObject(int slot, int character, float x, float y, float z, int a18, int a1c, unsigned char isPlayer, int pathId, int camArg, unsigned char flag21);
    /* ApplyIncomingItem is the key function (first declared, defined here
     * as a member, so the vtable, the RTTI and the `this -= 12` thunks are
     * generated in this unit). The declaration order also gives the order of
     * the overriders appended to the primary table. PlayHitSE is a member
     * too; the others are the C view functions below, renamed in
     * tools/extab_user_renames.json. */
    virtual unsigned char ApplyIncomingItem(ItemObject *item, int id);
    virtual void PlayHitSE(KartDriver *victim, int channel);
    virtual int Respond(float *x, float *y, float *z);
    virtual ~clCarObject();
    virtual unsigned char Collide(KartDriver *other);
    virtual int CancelItem();
    virtual unsigned char GrantItem(int count, unsigned char force);
};
/* The payload reads its three values from the owner. Declaration order (act, sp, st) sets the
 * colouring (last declared first: st r5, sp r6, act r7), the assignment order sets the load
 * order (regalloc_patterns 91). */
inline CarBlend4c::CarBlend4c(clCarObject *o) {
    unsigned char act; Owned800528B0 *sp; Owned8005292C *st;
    st = o->steering.p; sp = o->speed.p; act = o->isPlayer20;
    owner = o; steering = st; speed = sp; active = act;
    f10 = lbl_806D26FC; f14 = 0; f1c = 0; f20 = lbl_806D26EC; f24 = lbl_806D26EC; f28 = -1; f2c = -1; f30 = 0; f34 = 0; f38 = 0;
    f3c = lbl_806D26FC; f40 = -1; f44 = -1; f48 = 0; f4c = 0; f50 = 0; f54 = lbl_806D26FC;
}
C_REGION_BEGIN

C_REGION_END
#define self ((KartItemHitSEView *)this)
void clCarObject::PlayHitSE(KartDriver *victim, int channel) { /* 0x8004A8B8 size:0x60 KartItem_PlayHitSE_DifferentVictim */
    if (IsAudioMutedItem(self->soundCtrl, channel) && victim != self->ownerDriver) {
        SoundObj_PlaySE(self->soundCtrl, 0xb);
    }
}
#undef self

#define self ((KartItemOpsView *)this)
unsigned char clCarObject::ApplyIncomingItem(ItemObject *itemObj, int itemIdArg) { /* 0x8004A918 size:0x510 CarObject_OnItemHit */
    int id;
    ItemBusFlagsView *bus;
    unsigned int i;
    KartItemOpsView *owner;
    void *effectState;
    void *mediaReq;
    ItemSecondaryLane *sec2;
    ItemEffectTable *tbl;
    int id2;
    ItemSecondaryLane *sec;
    ItemLaneCursor *cursor;
    void *stats;
    int itemId;
    unsigned char blocked;
    ItemEffectTable *tbl2;
    KartDriverBusView *drv;
    KartMovementSpeedView *mv;
    float spd;
    float ref;
    int t;
    int arg5;
    unsigned char b;

    blocked = 0;
    if (Field4NotMinusOne(self->warpCtx54) == 1) {
        blocked = 1;
    } else if (ItemStateGuard_IsActive(self->stateBlock->guard) == 1) {
        blocked = 1;
    } else if ((unsigned char)(self->effectTable->run14 > 0) == 1) {
        blocked = 1;
    } else if (self->aiTimerD0 > 0) {
        blocked = 1;
    }
    if (itemIdArg < 0) {
        id = ((ItemObjectPosView *)itemObj)->itemId8;
    } else {
        id = itemIdArg;
    }
    if (blocked == 1) {
        if (id == 0x6b) {
            ItemEffectBus_ClearMask(self->ownerDriver->itemBus, 0x6bULL);
        }
        return 0;
    }
    bus = self->ownerDriver->itemBus;
    if (!ItemEffectBus_ArmTornadoAndQuery(bus, id)) {
        if (self->perfectGateB1 == 1) {
            /* class-1 recipe: explicit ==0 compare, then=0 / else=1 arm order */
            if ((bus->flags & 0x40ULL) == 0) {
                b = 0;
            } else {
                b = 1;
            }
            if (b == 1) {
                if ((stats = g_rankLog) == 0) {
                    stats = 0;
                }
                if (stats != 0 && id < 0x115) {
                    TitleStats_IncPerfectCount(stats, self->raceScore10, (signed char)ItemClass_GetFlagByte1(id));
                }
            }
        }
        return 0;
    }
    if ((stats = g_rankLog) == 0) {
        stats = 0;
    }
    if (stats) {
        RankLog_OnHit(stats, self->raceScore10);
    }
    switch (ItemEffect_TryStartByCategory_Wrap(self->stateBlock, id, itemObj)) {
    case 2:
        return 0;
    case 0:
        tbl = self->effectTable;
        cursor = (ItemLaneCursor *)tbl;
        for (i = 0; i < 2; i++) {
            itemId = cursor->itemId;
            mediaReq = tbl->mediaReq;
            effectState = tbl->effectState;
            owner = tbl->owner;
            if (itemId >= 0) {
                TornadoEffect_ApplyItemVisual_Primary(owner->effectObj, itemId);
                KartItemAudio_StopSEByItemId(owner->soundCtrl, itemId);
                ItemEffectBus_ApplyItemEventClear(owner->ownerDriver->itemBus, itemId);
                EffectState_ReleaseAndClear(effectState);
                MediaBoard_SendAndCheck(mediaReq);
                ShadowBillboard_SetField0xA4(owner->billboard, lbl_806D26EC);
                cursor->itemId = -1;
                cursor->itemKind = -1;
                cursor->state8 = 0;
                cursor->stateC = 0;
                cursor->state10 = 0;
                cursor->blend = lbl_806D26FC;
            }
            cursor = (ItemLaneCursor *)((char *)cursor + 0x18);
        }
        tbl->run14 = 0;
        tbl->run1c = 0;
        tbl->runBlend20 = lbl_806D26EC;
        tbl->runBlend24 = lbl_806D26EC;
        self->boostArmedB0 = 0;
        sec = self->secondary;
        if (sec->itemId >= 0) {
            TornadoEffect_ApplyItemVisual_Primary(sec->owner->effectObj, sec->itemId);
            KartItemAudio_StopSEByItemId(sec->owner->soundCtrl, sec->itemId);
            ItemEffectBus_ApplyItemEventClear(sec->owner->ownerDriver->itemBus, sec->itemId);
            sec->itemId = -1;
            sec->blend = lbl_806D26EC;
        }
        ItemEffectBus_ApplyItemEventSet(bus, id, 0);
        TornadoEffect_ApplyItemVisual_Secondary(self->effectObj, id, 1);
        KartItemAudio_PlayHitConfirmSE(self->soundCtrl, id);
        if (self->coinPenaltyFD != 0) {
            if (self->raceScore10 != 4) {
                CoinSystem_RemoveCoins(self->ownerDriver, 1);
            } else {
                drv = self->ownerDriver;
                t = drv->coins2cc - 1;
                if (t < 0) {
                    t = 0;
                }
                drv->coins2cc = t;
            }
            self->coinCountC8 = self->ownerDriver->coins2cc;
        }
        self->aiTimerD0 = 0x2d;
        mv = self->movement;
        mv->velX = mv->velX * lbl_806D26EC;
        mv->velY = mv->velY * lbl_806D26EC;
        mv->velZ = mv->velZ * lbl_806D26EC;
        spd = lbl_806D26EC * mv->speed;
        ref = mv->table[mv->tableIdx].refSpeed;
        if (spd > ref) {
            spd = ref;
        }
        mv->speed = spd;
        return 1;
    default:
        break;
    }
    switch (ItemEffect_SelectAndDispatch_Wrap(self->effectTable, id, itemObj, -1)) {
    case 2:
        return 0;
    case 0:
        self->boostArmedB0 = 0;
        sec2 = self->secondary;
        id2 = self->effectTable->run18;
        if (sec2->itemId >= 0) {
            TornadoEffect_ApplyItemVisual_Primary(sec2->owner->effectObj, sec2->itemId);
            KartItemAudio_StopSEByItemId(sec2->owner->soundCtrl, sec2->itemId);
            ItemEffectBus_ApplyItemEventClear(sec2->owner->ownerDriver->itemBus, sec2->itemId);
            sec2->itemId = -1;
            sec2->blend = lbl_806D26EC;
        }
        tbl2 = self->effectTable;
        if ((unsigned char)(tbl2->lanes[0].itemId >= 0) == 1) {
            arg5 = tbl2->lanes[0].state10;
        } else {
            arg5 = 0;
        }
        ItemEffectBus_ApplyItemEventSet(bus, id2, arg5);
        TornadoEffect_ApplyItemVisual_Secondary(self->effectObj, id2, 1);
        KartItemAudio_PlayHitConfirmSE(self->soundCtrl, id2);
        if (self->coinPenaltyFD != 0) {
            if (self->raceScore10 != 4) {
                CoinSystem_RemoveCoins(self->ownerDriver, 1);
            } else {
                drv = self->ownerDriver;
                t = drv->coins2cc - 1;
                if (t < 0) {
                    t = 0;
                }
                drv->coins2cc = t;
            }
            self->coinCountC8 = self->ownerDriver->coins2cc;
        }
        return 1;
    default:
        return 0;
    }
}
#undef self
#pragma cplusplus off
C_REGION_BEGIN

int CarObject_HandleObstacleHit(KartItemOpsView *self, ObstacleHitEvent *evt) { /* 0x8004AE28 size:0x2F0 */
    unsigned int i;
    KartItemOpsView *owner;
    void *effectState;
    void *mediaReq;
    ItemBusFlagsView *bus;
    ItemEffectTable *tbl;
    ItemSecondaryLane *sec;
    ItemLaneCursor *cursor;
    int itemId;
    ItemEffectTable *tbl2;
    KartDriverBusView *drv;
    int t;
    int arg5;
    ObstacleHitEvent copy;
    int id;

    if (Field4NotMinusOne(self->warpCtx54) == 1) {
        return 0;
    }
    if (ItemStateGuard_IsActive(self->stateBlock->guard) == 1) {
        return 0;
    }
    if ((unsigned char)(self->effectTable->run14 > 0) == 1) {
        return 0;
    }
    copy = *evt;
    if (evt->kind8 == 0x32) {
        id = 0x32;
    } else if (evt->kind8 == 8) {
        id = 0x11c;
    } else {
        return 0;
    }
    bus = self->ownerDriver->itemBus;
    if (!ItemEffectBus_ArmTornadoAndQuery(bus, id)) {
        return 0;
    }
    switch (ItemEffect_TryStartByCategory_Wrap(self->stateBlock, id, &copy)) {
    case 2:
        return 0;
    case 0:
        tbl = self->effectTable;
        cursor = (ItemLaneCursor *)tbl;
        for (i = 0; i < 2; i++) {
            itemId = cursor->itemId;
            mediaReq = tbl->mediaReq;
            effectState = tbl->effectState;
            owner = tbl->owner;
            if (itemId >= 0) {
                TornadoEffect_ApplyItemVisual_Primary(owner->effectObj, itemId);
                KartItemAudio_StopSEByItemId(owner->soundCtrl, itemId);
                ItemEffectBus_ApplyItemEventClear(owner->ownerDriver->itemBus, itemId);
                EffectState_ReleaseAndClear(effectState);
                MediaBoard_SendAndCheck(mediaReq);
                ShadowBillboard_SetField0xA4(owner->billboard, lbl_806D26EC);
                cursor->itemId = -1;
                cursor->itemKind = -1;
                cursor->state8 = 0;
                cursor->stateC = 0;
                cursor->state10 = 0;
                cursor->blend = lbl_806D26FC;
            }
            cursor = (ItemLaneCursor *)((char *)cursor + 0x18);
        }
        tbl->run14 = 0;
        tbl->run1c = 0;
        tbl->runBlend20 = lbl_806D26EC;
        tbl->runBlend24 = lbl_806D26EC;
        self->boostArmedB0 = 0;
        tbl2 = self->effectTable;
        if ((unsigned char)(tbl2->lanes[0].itemId >= 0) == 1) {
            arg5 = tbl2->lanes[0].state10;
        } else {
            arg5 = 0;
        }
        ItemEffectBus_ApplyItemEventSet(bus, id, arg5);
        TornadoEffect_ApplyItemVisual_Secondary(self->effectObj, id, 1);
        KartItemAudio_PlayHitConfirmSE(self->soundCtrl, id);
        sec = self->secondary;
        if (sec->itemId >= 0) {
            TornadoEffect_ApplyItemVisual_Primary(sec->owner->effectObj, sec->itemId);
            KartItemAudio_StopSEByItemId(sec->owner->soundCtrl, sec->itemId);
            ItemEffectBus_ApplyItemEventClear(sec->owner->ownerDriver->itemBus, sec->itemId);
            sec->itemId = -1;
            sec->blend = lbl_806D26EC;
        }
        if (self->coinPenaltyFD != 0) {
            if (self->raceScore10 != 4) {
                CoinSystem_RemoveCoins(self->ownerDriver, 1);
            } else {
                drv = self->ownerDriver;
                t = drv->coins2cc - 1;
                if (t < 0) {
                    t = 0;
                }
                drv->coins2cc = t;
            }
            self->coinCountC8 = self->ownerDriver->coins2cc;
        }
        return 1;
    default:
        return 1;
    }
}

void KartItem_PlaySE_0x09(KartItemHitSEView *self) { /* 0x8004B118 size:0x28 */
    SoundObj_PlaySE(self->soundCtrl, 0x9);
}

/* The lane pointer has to be a later temp than the inlined result flag (lane r5,
 * flag r6): it comes from a getter inside a wrapper inline. Passing
 * self->secondary directly swaps the two registers (regalloc_patterns 56). */
static inline ItemSecondaryLane *KartItem_GetSecondary(KartItemOpsView *self) {
    return self->secondary;
}
static inline unsigned char KartItem_IsReflectLane(ItemSecondaryLane *sec) {
    const unsigned int *t = KartItem_ApplyImpactReflectAndDampVelocity_rodata_802ED9E4;
    int i;
    for (i = 0; i < 4; i++) {
        if (sec->itemId == (int)t[i]) return 0;
    }
    return 1;
}
static inline unsigned char KartItem_IsReflectItem(KartItemOpsView *self) {
    return KartItem_IsReflectLane(KartItem_GetSecondary(self));
}

int KartItem_ApplyImpactReflectAndDampVelocity(KartItemOpsView *self, float *ox, float *oy, float *oz) { /* 0x8004B140 size:0x254 */
    KartMovementSpeedView *mv;
    void *stats;
    float sq;
    if (self->ownerDriver->deathState2b8 == 1) {
        return 0;
    }
    if ((unsigned char)KartItem_IsReflectItem(self) == 0) {
        return 0;
    }
    if (self->strPcbGate20 != 0) {
        SoundObj_PlaySE_Direct(self->soundCtrl, 0x4c);
    }
    mv = self->movement;
    sq = mv->velX * mv->velX + mv->velY * mv->velY + mv->velZ * mv->velZ;
    if (sq > lbl_806D26EC) {
        volatile float y;
        double guess = __frsqrte(sq);
        guess = lbl_806D2720 * guess * (lbl_806D2728 - sq * (guess * guess));
        guess = lbl_806D2720 * guess * (lbl_806D2728 - sq * (guess * guess));
        guess = lbl_806D2720 * guess * (lbl_806D2728 - sq * (guess * guess));
        y = (float)(sq * guess);
        sq = y;
    }
    if (sq > lbl_806D26EC) {
        float k = lbl_806D2714;
        *ox = k * (lbl_806D2730 * mv->velX);
        *oy = k * (lbl_806D2730 * mv->velY);
        *oz = k * (lbl_806D2730 * mv->velZ);
    } else {
        KartMovementSpeedView *rest = self->movement;
        *ox = rest->restVelX;
        *oy = rest->restVelY;
        *oz = rest->restVelZ;
    }
    if ((stats = g_rankLog) == 0) {
        stats = 0;
    }
    if (stats != 0) {
        TitleStats_OnItemBoxHit(stats, self->raceScore10);
    }
    if (KartMovement_GetCurrentItemId(self->ownerDriver) >= 0) {
        return 1;
    }
    if (self->itemSelect104 != 0 && ItemSelect_StartRouletteSpin(self->itemSelect104, self->ownerDriver, 1, 0) >= 0) {
        if ((stats = g_rankLog) == 0) {
            stats = 0;
        }
        if (stats != 0) {
            TitleStats_IncCurrentRaceScore(stats, self->raceScore10, 0);
        }
    }
    RaceVoice_SilenceEntry(GetKartStartSlot(self->raceScore10));
    return 1;
}

unsigned char KartItem_TryDropCoinsAndPlaySE(KartItemDropView *self, int count, unsigned char force) { /* 0x8004B394 size:0x9C */
    if (count <= 0) {
        return 0;
    }
    if (!force) {
        if (KartMovement_GetCurrentItemId(self->ownerDriver) >= 0) {
            return 0;
        }
    }
    if (self->itemSelect) {
        if (!ItemSelect_GiveItemOrQueueDrop(self->itemSelect, self->ownerDriver, count, 1)) {
            return 0;
        }
    }
    SoundObj_PlaySE(self->soundCtrl, 0x9);
    return 1;
}

int KartItem_TryCancelIfDropAllowed(KartItemDropView *self) { /* 0x8004B430 size:0x6C */
    int ret = KartItem_CancelIfNotForced(self->ownerDriver);
    if (ret != -1 && self->itemSelect) {
        if (!ItemSelect_OnDropAllCancel(self->itemSelect, self->ownerDriver)) {
            return -1;
        }
    }
    return ret;
}

/* 0.5 / 3.0 are literals on purpose: with the extern doubles the sum is coloured before
 * the two constants (f2 instead of f4), regalloc_patterns 83. */
static inline float KartItem_sqrtf(float x) {
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        y = (float)(x * guess);
        x = y;
    }
    return x;
}
static inline void KartItem_AddImpactClamped(KartMovementSpeedView *mv, const float *v) {
    float len;
    mv->impact1ac += v[0];
    mv->impact1b0 += v[1];
    mv->impact1b4 += v[2];
    len = KartItem_sqrtf(mv->impact1ac * mv->impact1ac + mv->impact1b0 * mv->impact1b0 + mv->impact1b4 * mv->impact1b4);
    if (len > mv->impactCap1b8) {
        float k = mv->impactCap1b8 / len;
        mv->impact1ac *= k;
        mv->impact1b0 *= k;
        mv->impact1b4 *= k;
    }
}

#pragma exceptions off
static inline void KI_sub3(float *o, float x, float y, float z, const float *q) { o[0] = x - q[12]; o[1] = y - q[13]; o[2] = z - q[14]; }
static inline float KI_len3(const float *p) { return KartItem_sqrtf(p[2] * p[2] + (p[0] * p[0] + p[1] * p[1])); }
void KartItem_ApplyImpactImpulseAndRumble(KartItemOpsView *self, int mode, float x, float y, float z) { /* 0x8004B49C size:0x520 */
    float mtx[16];
    float d[3];
    float r[3];
    float w[3];
    float len;
    float *t = self->movement->transform;
    int i;
    for (i = 0; i < 16; i++) mtx[i] = t[i];
    {
        float *q = mtx;
        float *pd = d;
        KI_sub3(pd, x, y, z, q); len = KI_len3(pd);
    }
    if (!EffectState_HasContent(self->effectState44)) {
        float dot = d[0] * mtx[0] + d[1] * mtx[1] + d[2] * mtx[2];
        if (self->strPcbGate20 == 1) {
            float tm;
            if (dot > lbl_806D26EC) {
                tm = lbl_806D2734;
            } else {
                tm = lbl_806D2738;
            }
            StrPcb_SetTimer3c40(StrPcb_GetInstance(), tm, 0xc);
        }
    }
    {
        float inv = -(lbl_806D26FC / len);
        d[0] *= inv;
        d[1] *= inv;
        d[2] *= inv;
    }
    if (!(self->ownerDriver->itemBus->flags & 0x10000000ULL) || !(unsigned char)mode) {
        float s = lbl_806D273C * len;
        d[0] *= s;
        d[1] *= s;
        d[2] *= s;
        KartItem_AddImpactClamped(self->movement, d);
        len = lbl_806D2740 - len;
        if (len < lbl_806D26EC) len = 1.0f;
        len *= lbl_806D273C;
    } else if (ItemBus_TestFlags((ItemBusFlagsView *)self->ownerDriver->itemBus, 0x10000000ULL) == 1) {
        len = lbl_806D2740 - len;
        if (len < lbl_806D26EC) len = 1.0f;
        len *= lbl_806D273C;
    }
    {
        float proj;
        float k;
        float *pr = r;
        float *pw = w;
        pr[0] = d[0] * len;
        pr[1] = d[1] * len;
        pr[2] = d[2] * len;
        { float *rp = &self->movement->rumbleX310; rp[0] = pr[0]; rp[1] = pr[1]; rp[2] = pr[2]; }
        pw[0] = mtx[8];
        pw[1] = mtx[9];
        pw[2] = mtx[10];
        {
            /* fakematch (hand): natural code reads `d` here. The target loads d a second
             * time for this dot product (separate from the loads used for r and d += w),
             * which MWCC only does when the access goes through another object. */
            float *pd = &mtx[-3];
            float *q = &mtx[8];
            float t0 = q[0] * pd[0];
            float t1 = q[1] * pd[1];
            float sum = t0 + t1;
            float t2 = q[2] * pd[2];
            proj = -(t2 + sum);
        }
        k = lbl_806D2744 * proj;
        pw[0] *= k;
        pw[1] *= k;
        pw[2] *= k;
        d[0] += pw[0];
        d[1] += pw[1];
        d[2] += pw[2];
        KartItem_AddImpactClamped(self->movement, d);
    }
}
#pragma exceptions reset

void KartItem_RenderPipelinedWithEffects(KartItemRenderView *self) { /* 0x8004B9BC size:0xF0 */
    if (self->renderGateFF == 0 || self->renderGate20 == 0 ||
        ShadowBillboard_IsRenderReady(self->billboard) == 1) {
        if (self->eventType == 4) {
            TornadoEffect_SetField128AndMaybeClear134(self->effectObj, 10, 0);
        }
        KartItem_DispatchEffectRenderByState(self->effectObj);
        KartDriver_RenderTimed(self->ownerDriver, 3, 1);
        if (self->effectStrength > 1) {
            HSD_TObjSetReflectionOffset(self->postFxParamU, self->postFxParamV);
        }
        KartDriver_RenderTimed(self->ownerDriver, 4, 1);
        KartItem_FlushPendingRender_v2(self->effectObj);
        if (self->effectStrength > 1) {
            HSD_TObjClearReflectionOffset();
        }
        KartItem_FlushRenderIfReady(self->effectObj);
        KartDriver_RenderTimed(self->ownerDriver, 2, 1);
        KartItem_FlushPendingRender(self->effectObj);
    }
    TornadoEffect_SubmitRender(self->effectObj);
}

/* fakematch (hand): `e` is a local of KartItem_Tick that this inline writes through a
 * pointer. The index has to be a local of an inline (a front-end temporary, so that the
 * strength-reduced `i * 8` starts as `mr` from it, see docs/regalloc_patterns.md section 113, item 5)
 * while the entry pointer has to be numbered below `mv5`.
 * natural: one inline (or the function itself) owning both `i` and the entry pointer. */
static inline void TickFindSpeed(KartMovementTickView *mv5, float *best, SpeedTableEntry **pe) {
    int i2;
    *best = 0.0f;
    for (i2 = 0; i2 < (*pe = &mv5->table[mv5->tableIdx])->count; i2++) {
        if ((float)__fabs((*pe)->pairs[i2].key - (*pe)->refSpeed) < 1.0f) {
            *best = mv5->table[mv5->tableIdx].pairs[i2].value;
            break;
        }
    }
}
static inline void TickVecSet(float *v, float x, float y, float z) { v[0] = x; v[1] = y; v[2] = z; }
/* fakematch (hand): VF() marks the sqrtf result slot (s.sqD), which the target
 * reloads straight after writing. natural: sqrtf() from the SDK header; as an
 * inline call the result takes an extra register (+0x14) or a second return
 * path (+8), and a block-local volatile moves the TU's constants. */
#define VF(x) (*(volatile float *)&(x))
#pragma exceptions off
void KartItem_Tick(KartItemTickView *self) { /* 0x8004BAAC size:0x874 */
    struct {
        float sqD;          /* sp+0x8: sqrtf slot */
        int col2c8;         /* sp+0xc */
        int col2c4;         /* sp+0x10 */
        float row[3];       /* sp+0x14 */
        float vel[3];       /* sp+0x20 */
        float m[16];        /* sp+0x2c */
    } s;
    float *mtx;             /* r30: movement->mtx98 */
    double guess;
    float vx;
    float vy;
    float vz;
    float spd;
    float spdJ;
    float ratio;
    float ty;
    float tx;
    float tz;
    float py;
    float px;
    float sum;
    float pz;
    float u2;
    float u1;
    float u0;
    float o2;
    float o1;
    float o0;
    float drift;            /* f31 */
    float best;             /* f28 */
    float vol;
    unsigned char gate;
    unsigned char cond;
    unsigned char b;
    int mode;
    int st;

    mtx = self->movement->mtx98;
    if (GetCourseScene3D() != 0 && CObj_GetViewMatrix_Cached(GetCourseScene3D()) != 0) {
        float *vm;
        KartMovementTickView *mv2;
        int i;

        vm = CObj_GetViewMatrix_Cached(GetCourseScene3D());
        mv2 = self->movement;
        TickVecSet(s.vel, mv2->velX, mv2->velY, mv2->velZ);
        for (i = 0; i < 16; i++) {
            s.m[i] = 0.0f;
        }
        ty = (float)(double)s.vel[1];
        tx = (float)(double)s.vel[0];
        tz = (float)(double)s.vel[2];
        py = ty * ty;
        px = tx * tx;
        sum = px + py;
        pz = tz * tz;
        spd = pz + sum;
        s.m[0] = s.m[5] = s.m[10] = s.m[15] = 1.0f;
        s.m[0] = vm[0];
        s.m[4] = vm[1];
        s.m[8] = vm[2];
        s.m[12] = vm[3];
        s.m[1] = vm[4];
        s.m[5] = vm[5];
        s.m[9] = vm[6];
        s.m[13] = vm[7];
        s.m[2] = vm[8];
        s.m[6] = vm[9];
        s.m[10] = vm[10];
        s.m[14] = vm[11];
        if (spd > 0.0f) {
            guess = __frsqrte(spd);
            guess = 0.5 * guess * (3.0 - spd * (guess * guess));
            guess = 0.5 * guess * (3.0 - spd * (guess * guess));
            guess = 0.5 * guess * (3.0 - spd * (guess * guess));
            VF(s.sqD) = (float)(spd * guess);
            spd = VF(s.sqD);
        }
        spdJ = 0.0f;
        if (spd <= spdJ) {
            s.vel[2] = spdJ;
            s.vel[1] = spdJ;
            s.vel[0] = spdJ;
        } else {
            float inv;
            spdJ = spd;
            inv = 1.0f / spd;
            s.vel[0] = s.vel[0] * inv;
            s.vel[1] = s.vel[1] * inv;
            s.vel[2] = s.vel[2] * inv;
        }
        ratio = spdJ / 220.0f;
        vx = s.vel[0];
        vy = s.vel[1];
        vz = s.vel[2];
        o0 = s.m[0] * vx + vy * s.m[4] + vz * s.m[8];
        o1 = s.m[1] * vx + vy * s.m[5] + vz * s.m[9];
        o2 = vx * s.m[2] + vy * s.m[6] + vz * s.m[10];
        s.vel[0] = o0;
        s.vel[1] = o1;
        s.vel[2] = o2;
        u0 = o0 * ratio;
        u1 = o1 * ratio;
        u2 = o2 * ratio;
        self->postFxU = self->postFxU + u0;
        s.vel[0] = u0;
        s.vel[1] = u1;
        s.vel[2] = u2;
        self->postFxV = self->postFxV - u1;
        while (self->postFxU > 1.0f) {
            self->postFxU -= 1.0f;
        }
        while (self->postFxU < 0.0f) {
            self->postFxU = 1.0f + self->postFxU;
        }
        while (self->postFxV > 1.0f) {
            self->postFxV -= 1.0f;
        }
        while (self->postFxV < 0.0f) {
            self->postFxV = 1.0f + self->postFxV;
        }
    }
    if (ShadowAreaMgr_QueryPoint(g_shadowAreaMgr, mtx[12], mtx[13], mtx[14]) == 1) {
        TornadoEffect_TriggerField140(self->effectObj);
    }
    {
        float vy = 10.0f;
        float k0 = 0.0f;
        float rx, ry, rz;

        s.row[0] = k0;
        s.row[1] = vy;
        s.row[2] = k0;
        rx = mtx[0] * k0 + vy * mtx[4] + k0 * mtx[8] + mtx[12];
        ry = mtx[1] * k0 + vy * mtx[5] + k0 * mtx[9] + mtx[13];
        rz = k0 * mtx[2] + vy * mtx[6] + k0 * mtx[10] + mtx[14];
        s.row[0] = rx;
        s.row[1] = ry;
        s.row[2] = rz;
        TornadoEffect_SetMatrixRow0_5c(self->effectObj, rx, ry, rz);
    }
    TornadoEffect_SetMatrix1c(self->effectObj, mtx);
    TornadoEffect_SetFieldAc(self->effectObj, self->spd9C);
    {
        KartMovementTickView *mv3;

        mv3 = self->movement;
        s.col2c4 = mv3->col2c4;
        s.col2c8 = mv3->col2c8;
        if (mv3->state2bc == 0 && mv3->airborne2bd == 0) {
            KartMovementTickView *mv4;

            if (ItemStateGuard_IsActive(self->stateBlock->guard) == 0) {
                TornadoEffect_SetColorPairC8CC(self->effectObj, s.col2c4, s.col2c8);
            }
            {
                void *snd = self->soundCtrl;
                KartAudioChannel_PlayColorMatchSE(snd, s.col2c4, s.col2c8,
                                                  KartMovement_CalcSpeedWithCoinBonus(self->movement, 0));
            }
            if (self->movement->flag2be == 1) {
                TornadoEffect_ClearFlagC0AndSetC4(self->effectObj, 2.3f * self->airTimerB8);
                if (self->strPcbGate20 != 0) {
                    StrPcb_SetTimer3034_38(StrPcb_GetInstance(), 0xc, 2, -1.0f);
                }
            }
            mv4 = self->movement;
            cond = (mv4->airborne2bd == 1) ? 0 : mv4->flag2dc;
            if (cond == 1) {
                MediaBoard_PollCompletion(self->soundCtrl, 1.0f);
                TornadoEffect_SetScalePairB0BC(self->effectObj, 1.0f, 0.0f);
            } else {
                MediaBoard_PollCompletion(self->soundCtrl, 0.0f);
                TornadoEffect_SetScalePairB0BC(self->effectObj, 0.0f, 1.0f);
            }
        } else {
            if (ItemStateGuard_IsActive(self->stateBlock->guard) == 1) {
                TornadoEffect_SetColorPairC8CC(self->effectObj, 0, 0);
            }
            MediaBoard_PollCompletion(self->soundCtrl, 0.0f);
            KartAudioChannel_PlayColorMatchSE(self->soundCtrl, 0, 0, 0.0f);
            TireEffect_ResetSpin(self->effectObj, 0.0f, 0.0f);
            TornadoEffect_SetFlagC0(self->effectObj);
        }
    }
    if (self->movement->airborne2bd == 1) {
        self->airTimerB8 += 0.016666668f;
        if (self->airCapBC > 0.0f && self->airTimerB8 > self->airCapBC) {
            self->movement->steer2d4 = 80.0f;
        }
    } else {
        self->airTimerB8 = 0.0f;
        self->movement->steer2d4 = 35.0f;
    }
    if (KartEffectFadeTransit_IsActive(self->boostObj) == 0) {
        if (self->driftTimer10C > 0.78f) {
            self->driftTimer10C = self->driftTimer10C - 0.002f;
            if (self->driftTimer10C < 0.78f) {
                self->driftTimer10C = 0.78f;
            }
        }
    }
    {
        KartMovementTickView *mv5;

        gate = self->gateA8;
        drift = self->driftTimer10C;
        mv5 = self->movement;
        if (gate == 1) {
            if (mv5->airborne2bd == 1 && self->airTimerB8 > 0.06666667f) {
                drift *= 1.1f;
                vol = Saturate_Double(drift * (mv5->speed / mv5->table[mv5->tableIdx].refSpeed),
                                      0.0f, drift);
            } else if (mv5->byte20 == 1) {
                SpeedTableEntry *e;

                TickFindSpeed(mv5, &best, &e);
                if (mv5->capFlag22 == 1) {
                    if (best >= 55.555557f) {
                        best = 55.555557f;
                    }
                }
                vol = Saturate_Double(drift * (KartMovement_CalcSpeedWithCoinBonus(self->movement, 0) / (3.6f * best)),
                                      0.0f, drift);
            } else {
                float rr2 = mv5->speed / mv5->table[mv5->tableIdx].refSpeed - 0.1f;
                vol = Saturate_Double(rr2 * drift, 0.0f, drift);
            }
        } else {
            float rr = mv5->speed / mv5->table[mv5->tableIdx].refSpeed;
            vol = Saturate_Double(rr * drift, 0.0f, drift);
        }
        SoundCtrl_SetVolume(self->soundCtrl, vol);
    }
    st = ((TornadoStateView *)self->effectObj)->state148;
    mode = -1;
    if (st != 0) {
        if (st == 1) {
            mode = 0;
        } else {
            mode = 1;
        }
    }
    b = 0;
    if ((self->ownerDriver->itemBus->flags & 0x30ULL) == 0) {
        b = 0;
    } else {
        b = 1;
    }
    if (b == 1) {
        mode = 2;
    }
    if (mode == -1) {
        KartAudioChannel_StopSE8a(self->soundCtrl, 1);
    } else {
        KartAudioChannel_PlayJumpSE(self->soundCtrl, mode);
    }
    TornadoEffect_Tick(self->effectObj, self->raceScore10);
    SoundVolumePan_Update(self->soundCtrl);
}
#undef VF

/* --- views for KartItem_PerFrameStep (0x8004C320) --- */
typedef struct PfsMovementView {
    char pad_0x0[0x58];
    float mtx[16];              /* 0x58: transform matrix */
    float mtx98[16];            /* 0x98: render-source matrix */
    char pad_0xd8[0xa4];
    float velX;                 /* 0x17c */
    float velY;                 /* 0x180 */
    float velZ;                 /* 0x184 */
    char pad_0x188[0x50];
    float spin1d8;              /* 0x1d8 */
    char pad_0x1dc[0xc];
    float driveWheelSpin;             /* 0x1e8 */
    char pad_0x1ec[0x58];
    unsigned char gate244;      /* 0x244 */
    char pad_0x245[0x79];
    unsigned char gate2be;      /* 0x2be */
    char pad_0x2bf[0x5];
    unsigned int mode2c4;       /* 0x2c4 */
    unsigned int mode2c8;       /* 0x2c8 */
    char pad_0x2cc[0x4];
    unsigned char flag2d0;      /* 0x2d0 */
    char pad_0x2d1[0x2b];
    unsigned char flag2fc;      /* 0x2fc */
} PfsMovementView;

typedef struct PfsKartView {
    char pad_0x0[0x10];
    int raceScore10;            /* 0x10 */
    char pad_0x14[0xc];
    unsigned char strPcbGate20; /* 0x20 */
    char pad_0x21[0x3];
    void *soundCtrl;            /* 0x24 */
    PfsMovementView *movement;  /* 0x28 */
    KartDriverBusView *ownerDriver; /* 0x2c */
    char pad_0x30[0x4];
    void *effectObj;            /* 0x34 */
    char pad_0x38[0x4];
    void *boostObj;             /* 0x3c */
    char pad_0x40[0x10];
    ItemSecondaryLane *secondary; /* 0x50 */
    char pad_0x54[0xc];
    float xfrm60[12];           /* 0x60: transposed 4x3 out */
    float velSnapX;             /* 0x90 */
    float velSnapY;             /* 0x94 */
    float velSnapZ;             /* 0x98 */
    float spd0;                 /* 0x9c */
    float spd1;                 /* 0xa0 */
    float spd2;                 /* 0xa4 */
    unsigned char gateA8;       /* 0xa8 */
    char pad_0xa9[0x7];
    unsigned char boostArmedB0; /* 0xb0 */
    unsigned char perfectGateB1;/* 0xb1 */
    char pad_0xb2[0x2];
    float timerB4;              /* 0xb4 */
    char pad_0xb8[0x8];
    int timerC0;                /* 0xc0 */
    char pad_0xc4[0x4];
    int coinCountC8;            /* 0xc8 */
    char pad_0xcc[0x8];
    unsigned char physModeD4;   /* 0xd4 */
    char pad_0xd5[0xf];
    float decayE4;              /* 0xe4 */
    float depthE8;              /* 0xe8 */
    char pad_0xec[0xc];
    int slowTimerF8;            /* 0xf8 */
    char pad_0xfc[0x1];
    unsigned char coinPenaltyFD;/* 0xfd */
} PfsKartView;

C_REGION_END
#pragma cplusplus on
/* The game's vector class: its empty destructor is Vec3c_Dtor (the two
 * extab entries of this function, v_pos and v_vb). The destructor is what
 * keeps the objects in memory; plain structs are turned into registers
 * (docs/regalloc_patterns.md section 115). */
struct PfsVec {
    float x, y, z;
    PfsVec() {}
    ~PfsVec() {}
};
static inline void PfsVecSet(PfsVec *v, float x, float y, float z) { v->x = x; v->y = y; v->z = z; }
static inline void PfsVecCross(PfsVec *o, const PfsVec *a, const PfsVec *b) { float x = a->y * b->z - a->z * b->y; float y = a->z * b->x - a->x * b->z; float z = a->x * b->y - a->y * b->x; PfsVecSet(o, x, y, z); }
static inline void PfsVecNormalize(PfsVec *v) {
    float len = KartItem_sqrtf(v->z * v->z + (v->x * v->x + v->y * v->y));
    if (len <= 0.0f) {
        v->x = v->y = v->z = 0.0f;
    } else {
        float inv = 1.0f / len;
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}
extern "C" void KartItem_PerFrameStep(PfsKartView *self, void *arg) { /* 0x8004C320 size:0xC44 */
    float mtxPrev[16];          /* sp+0xa0 */
    float mtxC[16];             /* sp+0x60 */
    Vec3 v_scaled;
    PfsVec v_pos;
    PfsVec v_vb;
    PfsVec v_na;
    PfsVec v_nb;
    Vec3 v304;                  /* sp+0x18 */
    /* fakematch (hand): the two mode snapshots are written and read through
     * pointer locals, which keeps them in stack slots across the call
     * (lwz r5 / lwz r0, stw 0x14 / stw 0x10; docs/regalloc_patterns.md
     * section 131). natural: unknown; plain locals take r29, struct members
     * go through r0. */
    unsigned int modeA;         /* sp+0x14: mov->mode2c4 snapshot */
    unsigned int modeB;         /* sp+0x10: mov->mode2c8 snapshot */
    unsigned int *pmA = &modeA;
    unsigned int *pmB = &modeB;
    KartDriverBusView *drv;
    ItemSecondaryLane *sl;
    void *t;
    float fwdSpeed;

    v_scaled = *(Vec3 *)KartItem_PerFrameStep_rodata_802ED9F4;
    v_scaled.x = 0.016666668f * self->movement->velX;
    v_scaled.y = 0.016666668f * self->movement->velY;
    v_scaled.z = 0.016666668f * self->movement->velZ;
    KartItem_SetVec3At338(self->ownerDriver, &v_scaled);

    {
        PfsMovementView *mv = self->movement;
        unsigned char mode;
        /* The previous matrix is its own local, written through a pointer
         * local: its stores then have an object alias and the sixteen loads
         * through `mv` do not wait for them (eight loads, then loads and
         * stores in turn; docs/regalloc_patterns.md section 131). As a member
         * of a struct whose other half is passed to a function, every store
         * is a worst-case one and the copy needs fifteen hand-ordered
         * temporaries. */
        mode = self->physModeD4;
        float *mp = mtxPrev;
        int ci;
        for (ci = 0; ci < 16; ci++) {
            mp[ci] = mv->mtx[ci];
        }
        if (mode == 1) {
            KartMovement_PhysicsStep(mv, self->spd0, self->spd1, self->spd2, self->gateA8);
        } else {
            KartMovement_SyncPrevMatrices(mv);
        }
    }
    fwdSpeed = mtxPrev[4] * self->movement->mtx[4] + mtxPrev[5] * self->movement->mtx[5] + mtxPrev[6] * self->movement->mtx[6];
    if (self->slowTimerF8 > 0) {
        self->slowTimerF8--;
    }
    *pmA = self->movement->mode2c4;
    *pmB = self->movement->mode2c8;
    if (KartMovement_CalcSpeedWithCoinBonus(self->movement, 0) > 0.0f) {
        if (fwdSpeed < 0.999f || *pmA == 4 || *pmB == 4) {
            if (self->slowTimerF8 <= 0) {
                self->decayE4 *= -1.0f;
                fwdSpeed = 0.7f * self->decayE4;
                if (self->strPcbGate20 != 0) {
                    StrPcb_SetTimer3034_38(StrPcb_GetInstance(), 3, 3, fwdSpeed);
                }
                self->slowTimerF8 = 3;
            }
        }
    }
    if (self->movement->gate2be == 1) {
        if (self->boostArmedB0 == 1) {
            SoundObj_PlaySE_Direct(self->soundCtrl, 0x57);
            self->perfectGateB1 = 1;
            self->timerB4 = 0.0f;
            self->movement->flag2fc = 1;
            KartAudioChannel_Set24WithSeStop(self->soundCtrl, 1);
            TornadoEffect_SetFlagB4(self->effectObj, 1);
            TornadoEffect_SetField11c(self->effectObj, (self->spd0 < 0.0f) ? 7.0f : -7.0f);
        } else if (IsRaceStarted() == 1) {
            SoundObj_PlaySE_Direct(self->soundCtrl, 0x57);
        }
        self->boostArmedB0 = 0;
    }
    if (self->movement->gate244 == 1) {
        if (self->timerC0 <= 0) {
            if ((self->ownerDriver->itemBus->flags & 0x30000000ULL) == 0) {
                CarObject_GetField304Vec3(&v304, (CarObjAux304View *)self->movement);
                *(Vec3 *)&v_pos = v304;
                SoundObj_PlaySE(self->soundCtrl, 0x11);
                SoundObj_PlaySE_Direct(self->soundCtrl, 0x59);
                if (self->perfectGateB1 != 0) {
                    if (self->timerB4 >= 5.0f) {
                        if ((t = g_rankLog) == 0) {
                            t = 0;
                        }
                        if (t != 0) {
                            TitleStats_MarkAllCoursesClearedIfDistance(t, self->raceScore10, self->timerB4);
                        }
                    }
                }
                self->perfectGateB1 = 0;
                self->timerB4 = 0.0f;
                self->movement->flag2d0 = 0;
                self->movement->flag2fc = 0;
                TornadoEffect_SetFlagB4(self->effectObj, 0);
                TornadoEffect_SetField11c(self->effectObj, 0.0f);
                ItemEffectBus_ClearMask(self->ownerDriver->itemBus, 0x40ULL);
                KartAudioChannel_Set24WithSeStop(self->soundCtrl, 0);
                sl = self->secondary;
                if (sl->itemId >= 0) {
                    switch (sl->itemId) {
                    case 0x22:
                        TornadoEffect_ApplyItemVisual_Compact(sl->owner->effectObj, sl->itemId, 1);
                        KartItemAudio_PlayThrowConfirmSE(sl->owner->soundCtrl, sl->itemId);
                        ItemEffectBus_ApplyItemConfirm(sl->owner->ownerDriver->itemBus, sl->itemId);
                        break;
                    case 0xc: case 0xd: case 0xe: case 0xf: case 0x10: case 0x11:
                    case 0x13: case 0x14: case 0x15: case 0x16:
                    case 0x18:
                    case 0x1e: case 0x1f: case 0x20:
                    case 0x24: case 0x25: case 0x26: case 0x27: case 0x28:
                    case 0xd5: case 0xd6:
                    case 0xdc:
                    case 0xe2:
                    case 0xe8:
                    case 0xee:
                    case 0xf4:
                    case 0xfa:
                    case 0x101:
                    case 0x107:
                        TornadoEffect_ApplyItemVisual_Compact(sl->owner->effectObj, sl->itemId, 1);
                        KartItemAudio_PlayThrowConfirmSE(sl->owner->soundCtrl, sl->itemId);
                        ItemEffectBus_ApplyItemConfirm(sl->owner->ownerDriver->itemBus, sl->itemId);
                        ItemEffectBus_SnapshotAndClearSpawnFlags(sl->owner->ownerDriver->itemBus);
                        break;
                    }
                }
                if (self->coinPenaltyFD != 0) {
                    if (self->raceScore10 != 4) {
                        CoinSystem_RemoveCoins(self->ownerDriver, 1);
                    } else {
                        int n = self->ownerDriver->coins2cc - 1;
                        if (n < 0) {
                            n = 0;
                        }
                        self->ownerDriver->coins2cc = n;
                    }
                    self->coinCountC8 = self->ownerDriver->coins2cc;
                }
                RaceVoice_MarkAnnounced(self->ownerDriver);
                if ((t = g_rankLog) == 0) {
                    t = 0;
                }
                if (t != 0) {
                    RankLog_OnPlayerDefeated(t, self->raceScore10);
                }
                ItemEffectBus_RegisterBonkPosition(self->ownerDriver->itemBus, v_pos.x, v_pos.y, v_pos.z);
            }
            {
                unsigned char b;
                if ((self->ownerDriver->itemBus->flags & 0x10000000ULL) == 0) {
                    b = 0;
                } else {
                    b = 1;
                }
                if (b == 1) {
                    SoundObj_PlaySE_Direct(self->soundCtrl, 0xc6);
                }
            }
        }
        self->timerC0 = 0x1e;
    }
    if (self->perfectGateB1 == 1) {
        unsigned char flag;
        flag = 0;
        self->timerB4 += 0.016666668f;
        {
            PfsMovementView *mv2 = self->movement;
            PfsVecSet(&v_vb, mv2->mtx[8], mv2->mtx[9], mv2->mtx[10]);
            if (mv2->spin1d8 >= 0.2f) {
                flag = 1;
            } else {
                PfsVecSet(&v_na, mv2->velX, mv2->velY, mv2->velZ);
                v_na.y = 0.0f;
                PfsVecNormalize(&v_na);
                /* fakematch (hand): v_vb read through a float pointer, so the
                 * three loads are not forwarded across the stores into v_nb
                 * and keep the parameter registers of PfsVecSet.
                 * natural: v_nb = v_vb through the class's own copy. */
                PfsVecSet(&v_nb, ((float *)&v_vb)[0], ((float *)&v_vb)[1], ((float *)&v_vb)[2]);
                v_nb.y = 0.0f;
                PfsVecNormalize(&v_nb);
                PfsVecCross(&v_na, &v_nb, &v_na);
                if ((float)__fabs(v_na.z + (v_na.x + v_na.y)) < 0.17453292f) {
                    flag = 1;
                }
            }
        }
        if (flag == 1) {
            if (KartItem_Stub_Returns0(self->boostObj, self->timerB4) == 1) {
                int t2 = (int)(12.0f * self->timerB4 + 8.0f);
                if (self->strPcbGate20 != 0) {
                    StrPcb_SetTimer3034_38(StrPcb_GetInstance(), t2, 3, -1.0f);
                }
            }
            if (self->perfectGateB1 != 0) {
                if (self->timerB4 >= 5.0f) {
                    if ((t = g_rankLog) == 0) {
                        t = 0;
                    }
                    if (t != 0) {
                        TitleStats_MarkAllCoursesClearedIfDistance(t, self->raceScore10, self->timerB4);
                    }
                }
            }
            self->perfectGateB1 = 0;
            self->timerB4 = 0.0f;
            self->movement->flag2d0 = 0;
            self->movement->flag2fc = 0;
            TornadoEffect_SetFlagB4(self->effectObj, 0);
            TornadoEffect_SetField11c(self->effectObj, 0.0f);
            ItemEffectBus_ClearMask(self->ownerDriver->itemBus, 0x40ULL);
            KartAudioChannel_Set24WithSeStop(self->soundCtrl, 0);
            sl = self->secondary;
            if (sl->itemId >= 0) {
                switch (sl->itemId) {
                case 0x22:
                    TornadoEffect_ApplyItemVisual_Compact(sl->owner->effectObj, sl->itemId, 1);
                    KartItemAudio_PlayThrowConfirmSE(sl->owner->soundCtrl, sl->itemId);
                    ItemEffectBus_ApplyItemConfirm(sl->owner->ownerDriver->itemBus, sl->itemId);
                    break;
                case 0xc: case 0xd: case 0xe: case 0xf: case 0x10: case 0x11:
                case 0x13: case 0x14: case 0x15: case 0x16:
                case 0x18:
                case 0x1e: case 0x1f: case 0x20:
                case 0x24: case 0x25: case 0x26: case 0x27: case 0x28:
                case 0xd5: case 0xd6:
                case 0xdc:
                case 0xe2:
                case 0xe8:
                case 0xee:
                case 0xf4:
                case 0xfa:
                case 0x101:
                case 0x107:
                    TornadoEffect_ApplyItemVisual_Compact(sl->owner->effectObj, sl->itemId, 1);
                    KartItemAudio_PlayThrowConfirmSE(sl->owner->soundCtrl, sl->itemId);
                    ItemEffectBus_ApplyItemConfirm(sl->owner->ownerDriver->itemBus, sl->itemId);
                    ItemEffectBus_SnapshotAndClearSpawnFlags(sl->owner->ownerDriver->itemBus);
                    break;
                }
            }
        } else {
            if ((self->ownerDriver->itemBus->flags & 0x40ULL) == 0) {
                ItemEffectBus_OrMask(self->ownerDriver->itemBus, 0x40ULL);
                SoundObj_PlaySE(self->soundCtrl, 2);
            }
        }
    }
    {
        float px;
        float py;
        float pz;
        pz = self->movement->mtx[14];
        py = self->movement->mtx[13];
        px = self->movement->mtx[12];
        self->velSnapX = px;
        self->velSnapY = py;
        self->velSnapZ = pz;
    }
    TornadoEffect_SetField114(self->effectObj, self->movement->driveWheelSpin);
    TornadoEffect_ComposeRenderMatrix(self->effectObj, self->movement->mtx98, mtxC);
    Mtx4x4_TransposeTo4x3(mtxC, self->xfrm60);
    drv = self->ownerDriver;
    KartDriver_SetJointPosY_Slot3a(drv, -KartMovement_GetWheelDrop(self->movement, 0));
    drv = self->ownerDriver;
    KartDriver_SetJointPosY_Slot3b(drv, -KartMovement_GetWheelDrop(self->movement, 1));
    drv = self->ownerDriver;
    KartDriver_SetJointPosY_Slot3c(drv, -KartMovement_GetWheelDrop(self->movement, 2));
    drv = self->ownerDriver;
    KartDriver_SetJointPosY_Slot3d(drv, -KartMovement_GetWheelDrop(self->movement, 3));
    drv = self->ownerDriver;
    KartDriver_TickAction_79268_AndSetSlot5aEulerZ(drv, TornadoEffect_GetField114(self->effectObj));
    drv = self->ownerDriver;
    KartDriver_TickAction_79260(drv, TornadoEffect_GetField114(self->effectObj));
    if (self->strPcbGate20 == 1) {
        HSD_FObjForceLinearInterp(0);
    }
    RenderObj_ItemStateMachine_Timed(self->ownerDriver, arg, -self->depthE8, 0.0f);
    HSD_FObjForceLinearInterp(1);
    KartEffectFadeTransit_Tick(self->boostObj);
}
#pragma exceptions reset
C_REGION_BEGIN

void CarObject_UpdateCoinSpeedBonus(KartItemOpsView *self) { /* 0x8004CF64 size:0x244 */
    ItemBusFlagsView *bus;
    float outA;
    float outB;
    float bonus;
    float cur;
    unsigned char b;

    bus = self->ownerDriver->itemBus;
    if (self->fellOffFC == 1) {
        ItemEffectBus_OrMask(bus, 0x80ULL);
        if (self->strPcbGate20) {
            StrPcb_SetCmdByte2d(StrPcb_GetInstance(), 0x28);
            StrPcb_SetCmdByte2e(StrPcb_GetInstance(), 0x1e);
            StrPcb_SetCounterField14(StrPcb_GetInstance(), 0);
            StrPcb_SetCmdByte2f(StrPcb_GetInstance(), 0);
        }
    }
    self->movement->accelFactor2c = lbl_806D2778;
    bonus = Saturate_Double(lbl_806D2784 * (float)self->coinCountC8, lbl_806D26EC, lbl_806D2788);
    if ((int)g_gameMode == 2) {
        KartMovement_UpdateBoostVisualBlend(self->ownerDriver, self->movement, &outA, &outB, &self->boostCounterE0);
        bonus += outA;
    }
    cur = self->smoothBonusCC;
    if (cur > bonus) {
        self->smoothBonusCC = cur - lbl_806D26E8;
        if (self->smoothBonusCC < bonus) {
            self->smoothBonusCC = bonus;
        }
    } else {
        self->smoothBonusCC = cur + lbl_806D26E8;
        if (self->smoothBonusCC > bonus) {
            self->smoothBonusCC = bonus;
        }
    }
    if (self->coinBonusEnabledFE == 1) {
        self->movement->coinBonus = self->smoothBonusCC;
    }
    if (self->prevSyncF0 != self->ownerDriver->syncTarget23c) {
        if (self->prevSyncF0 < self->ownerDriver->syncTarget23c) {
            ItemEffectBus_OrMask(bus, 0x80000000ULL);
        } else {
            ItemEffectBus_ClearMask(bus, 0x80000000ULL);
        }
        self->prevSyncF0 = self->ownerDriver->syncTarget23c;
    } else {
        ItemEffectBus_ClearMask(bus, 0x80000000ULL);
    }
    /* class-1 recipe: explicit ==0 compare, then=0 / else=1 arm order */
    if ((bus->flags & 0x800000ULL) == 0) {
        b = 0;
    } else {
        b = 1;
    }
    if (b == 1) {
        InputCmd_SetCooldown(self->input30, 2);
    }
    if (KartEffectFadeTransit_IsActive(self->boostObj) == 0) {
        if (self->driftFlagDC == 1) {
            ItemEffectBus_ClearByTable8(bus, 0x40);
            self->driftFlagDC = 0;
        }
    }
}

C_REGION_END

static inline void CarObject_SetWarpVelocity(KartMovementSpeedView *m, const Vec3c &v) {
    m->velX = v.x;
    m->velY = v.y;
    m->velZ = v.z;
}

extern "C" void CarObject_ProcessWarpAndDash(CarObjWarpView *self) { /* 0x8004D1A8 size:0x25C */
    KartMovementSpeedView *mv = self->movement;
    void *mgr;
    int zone;
    int dash;

    if (WarpZone_CheckEntry(self->warpCtx, mv->transform[12], mv->transform[13], mv->transform[14]) == 1) {
        WarpAutoRun_OnEnter(self->warpCtx, mv->transform[12], mv->transform[13], mv->transform[14],
                            self->movement->accel1c8, self->movement->velX, self->movement->velY,
                            self->movement->velZ);
        if (self->strPcbGate20 == 1) {
            CameraEffect_Apply(SINGLETON_INSTANCE(g_screenEffect), 1.2f, 6);
        }
        if (self->inWarpF4 == 0 && self->strPcbGate20 == 1) {
            SoundObj_PlaySE(self->soundCtrl, 0x12);
            SoundObj_PlaySE_Direct(self->soundCtrl, 0x55);
            SoundObj_PlaySE_Direct(self->soundCtrl, 0x30);
        }
        SoundCtrl_SetVolume(self->soundCtrl, 1.0f);
        self->inWarpF4 = 1;
    } else {
        self->inWarpF4 = 0;
    }
    dash = DashZone_ProcessAutoRun(self->warpCtx, mv->transform[12], mv->transform[13], mv->transform[14],
                                   self->movement->accel1c8);
    if (dash == 1) {
        float vx, vy, vz, yaw;
        KartMovementSpeedView *m = self->movement;
        m->velX = 0.0f;
        m->velY = 0.0f;
        m->velZ = 0.0f;
        m->impact194 = 0.0f;
        m->impact198 = 0.0f;
        m->impact19c = 0.0f;
        m->impact1ac = 0.0f;
        m->impact1b0 = 0.0f;
        m->impact1b4 = 0.0f;
        WarpAutoRun_GetParam(self->warpCtx, &vx, &vy, &vz, &yaw);
        Vec3c vel(vx, vy, vz);
        CarObject_SetWarpVelocity(self->movement, vel);
        self->movement->accel1c8 = yaw;
        self->upX = 0.0f;
        self->upY = 1.0f;
        self->upZ = 0.0f;
        KartBody_SetWarpTransitFlag(self->body, 1);
    } else if (dash == 2) {
        KartBody_SetWarpTransitFlag(self->body, 0);
    }
    mgr = WarpDashMgr_GetInstance(self->courseId108);
    zone = WarpZone_FindContaining(mgr, mv->transform[12], mv->transform[13], mv->transform[14]);
    if (zone != -1) {
        Vec3c pos;
        float yaw;
        WarpZone_CalcExitPosition(mgr, zone, &pos.x, &pos.y, &pos.z, &yaw, mv->transform[12], mv->transform[13], mv->transform[14]);
        KartMovement_SetPosition(self->movement, &pos, 1);
        KartMovement_RotateByYaw(self->movement, yaw);
        Camera_RotateByYaw(self->camera, yaw);
        RenderObj_ToggleLapSegment(self->renderObj, -1);
    }
}
#pragma cplusplus off
C_REGION_BEGIN

/* --- struct views for CarObject_MainUpdate --- */
#include "game/types/ItemEffectBusView.h"

typedef struct KartDriverAuxView {
    char pad_0x0[0x2cc];
    int coinCount;                   /* 0x2cc */
    char pad_0x2d0[0x34];
    ItemEffectBusView *bus;          /* 0x304 */
} KartDriverAuxView;

typedef struct KartItemObjView {
    char pad_0x0[0x24];
    void *soundCtrl;                 /* 0x24 */
    char pad_0x28[0x4];
    KartDriverAuxView *driver;       /* 0x2c */
    char pad_0x30[0x4];
    void *kartBody;                  /* 0x34 */
    void *billboard;                 /* 0x38 */
} KartItemObjView;

typedef struct CarObjGuardView {
    KartItemObjView *obj;            /* 0x0 */
    void *composite;                 /* 0x4 */
    int itemId;                      /* 0x8 */
    int param0c;                     /* 0xc */
    void *param10;                   /* 0x10 */
} CarObjGuardView;

typedef struct CarObjSlotView {
    KartItemObjView *obj;            /* 0x0 */
    char pad_0x4[0x4];
    int itemId;                      /* 0x8 */
    float timer;                     /* 0xc */
} CarObjSlotView;

typedef struct KartItemEventView {
    char pad_0x0[0x18];
    int eventId;                     /* 0x18 */
    char pad_0x1c[0xc];
    int hasObjField;                 /* 0x28 */
    char pad_0x2c[0xc];
    void *eventObj;                  /* 0x38 */
} KartItemEventView;

typedef struct KartMovementMtxView {
    char pad_0x0[0x98];
    float mtx[16];                   /* 0x98 */
} KartMovementMtxView;

typedef struct CarObjMainView {
    char pad_0x0[0x10];
    int kartSlot;                    /* 0x10 */
    char pad_0x14[0xc];
    unsigned char isPlayer;          /* 0x20 */
    char pad_0x21[0x3];
    void *soundCtrl;                 /* 0x24 */
    KartMovementMtxView *movement;   /* 0x28 */
    KartDriverAuxView *renderObj;    /* 0x2c */
    void *inputCmd;                  /* 0x30 */
    void *kartBody;                  /* 0x34 */
    char pad_0x38[0x8];
    CarObjGuardView *guard;          /* 0x40 */
    void *effSpeedA;                 /* 0x44 */
    void *effSpeedB;                 /* 0x48 */
    KartItemEventView *kartItem;     /* 0x4c */
    CarObjSlotView *slot;            /* 0x50 */
    char pad_0x54[0x48];
    float spd0;                      /* 0x9c */
    float spd1;                      /* 0xa0 */
    float spd2;                      /* 0xa4 */
    unsigned char gateA8;            /* 0xa8 */
    char pad_0xa9[0x7];
    unsigned char flagB0;            /* 0xb0 */
    char pad_0xb1[0xf];
    int timerC0;                     /* 0xc0 */
    int timerC4;                     /* 0xc4 */
    int coinCount;                   /* 0xc8 */
    char pad_0xcc[0x4];
    int timerD0;                     /* 0xd0 */
} CarObjMainView;

/* CarObject_MainUpdate: the function is C++ (the quaternion has a constructor
 * and an empty destructor, which is why its four zero stores and its stack
 * slot survive). What each helper below pins down is in
 * docs/regalloc_patterns.md sections 118, 124 and 129. */
C_REGION_END
#pragma cplusplus on
struct CmuMtx { float f[16]; };
struct CmuQuat {
    float x, y, z, w;
    CmuQuat() { x = y = z = w = 0.0f; }
    ~CmuQuat() {}
};
static inline void CmuSlotTick(CarObjSlotView *slot) {
    if (slot->itemId >= 0) {
        unsigned char expired = 0;
        int id;
        slot->timer = slot->timer - 0.016666668f;
        id = slot->itemId;
        switch (id) {
        case 0x9b: {
            unsigned char hit;
            if ((slot->obj->driver->bus->flags & 0x0400000000000000ULL) == 0) {
                hit = expired;
            } else {
                hit = 1;
            }
            if (hit == 1) {
                expired = 1;
            }
            break;
        }
        }
        if (slot->timer < 0.0f || expired == 1) {
            if (id >= 0) {
                TornadoEffect_ApplyItemVisual_Primary(slot->obj->kartBody, id);
                KartItemAudio_StopSEByItemId(slot->obj->soundCtrl, slot->itemId);
                ItemEffectBus_ApplyItemEventClear(slot->obj->driver->bus, slot->itemId);
                slot->itemId = -1;
                slot->timer = 0.0f;
            }
        }
    }
}
/* fakematch (hand): `by` is assigned twice and every component goes through
 * (float)(double); the second web of `by` is a late temporary, which gives the
 * target's load order and registers.
 * natural: o = a x b written with three plain float locals. */
static inline void CmuVecCross(PfsVec *o, const PfsVec *a, const PfsVec *b) {
    float by = (float)(double)b->x;
    float bx = by;
    float bz = (float)(double)b->z;
    by = (float)(double)b->y;
    float x = a->y * bz - a->z * by;
    float y = a->z * bx - a->x * bz;
    float z = a->x * by - a->y * bx;
    PfsVecSet(o, x, y, z);
}
static inline float CmuCosf(float x) { return (float)cos(x); }
static inline float CmuSinf(float x) { return (float)sin(x); }
static inline void CmuQuatAxisAngle(CmuQuat *q, const PfsVec *axis, float angle) {
    float half = 0.5f * angle;
    float az = axis->z;
    float ay = axis->y;
    float ax = axis->x;
    float s = CmuSinf(half);
    q->x = ax * s;
    q->y = ay * s;
    q->z = az * s;
    q->w = CmuCosf(half);
}

/* Quaternion to matrix (docs/regalloc_patterns.md sections 124 and 129):
 * - the zero loop comes first: `q->w` is then read in another block than the
 *   one that stored it, and the forwarded load stays `frsp w, c`;
 * - nine products declared in the textbook order, then the diagonal as one
 *   chained assignment (stores 15, 10, 5, 0), then nine plain assignments.
 *   The seven sums are unnamed: their registers follow the statement order,
 *   and the order of the adds in the binary is the scheduler's second pass. */
static inline void CmuMtxFromQuat(CmuMtx *m, const CmuQuat *q) {
    int i;
    for (i = 0; i < 16; i++) {
        m->f[i] = 0.0f;
    }
    float xx = q->x * q->x;
    float yy = q->y * q->y;
    float zz = q->z * q->z;
    float xy = q->x * q->y;
    float xz = q->x * q->z;
    float yz = q->y * q->z;
    float wx = q->w * q->x;
    float wy = q->w * q->y;
    float wz = q->w * q->z;
    m->f[0] = m->f[5] = m->f[10] = m->f[15] = 1.0f;
    m->f[0] = 1.0f - 2.0f * (yy + zz);
    m->f[4] = 2.0f * (xy - wz);
    m->f[8] = 2.0f * (xz + wy);
    m->f[1] = 2.0f * (xy + wz);
    m->f[5] = 1.0f - 2.0f * (xx + zz);
    m->f[9] = 2.0f * (yz - wx);
    m->f[2] = 2.0f * (xz - wy);
    m->f[6] = 2.0f * (yz + wx);
    m->f[10] = 1.0f - 2.0f * (xx + yy);
}

static inline void CmuMtxMul(CmuMtx *a, const CmuMtx *b, float *t, const float *row) {
    const float *column;
    float *output = t;
    const float *right = b->f;
    int n = 0;
    int i;
    int j;
    for (i = 0; i < 4; i++) {
        column = right;
        for (j = 0; j < 4; j++, column++) {
            float value = row[0] * column[0];
            value += row[1] * column[4];
            value += row[2] * column[8];
            value += row[3] * column[12];
            output[n + j] = value;
        }
        row += 4;
        n += 4;
    }
    for (i = 0; i < 16; ++i) {
        a->f[i] = t[i];
    }
}
#pragma exceptions off
static inline void CmuRotateByAxis(CmuMtx *a, CmuMtx *b, float *t, const float *row, const PfsVec *axis) {
    CmuQuat q;
    CmuQuatAxisAngle(&q, axis, 0.08726646f);
    CmuMtxFromQuat(b, &q);
    CmuMtxMul(a, b, t, row);
}
/* fakematch (hand): the whole body is one always-inline function, its locals
 * are declared in reverse (bus last), the row pointer is created before the
 * matrix is filled and handed to the multiply by value, and the quaternion
 * lives in a nested inline. Every local is then a compiler temporary: they
 * get their registers in the target's order (guard r30, obj/ev/sl2 r27,
 * id r26, row r26), and the copy `row = row` between two temporaries is
 * coalesced away, which makes the compiler schedule that block a second
 * time after register allocation (the order of the seven adds).
 * natural: unknown; most likely the original is built from nested inline
 * member functions (guard update, item hit, matrix copy and operator*),
 * which yields the same temporaries. */
#pragma push
#pragma always_inline on
static inline void CmuMainBody(CarObjMainView *self, void *arg) {
    int id;
    CarObjSlotView *sl2;
    int ev;
    KartItemObjView *obj;
    int state;
    CarObjGuardView *guard;
    CarObjSlotView *slot;
    ItemEffectBusView *bus;

    bus = self->renderObj->bus;
    ItemEffectBus_SnapshotAndFullReset(bus);
    CarObject_ProcessWarpAndDash((CarObjWarpView *)self);
    if (self->coinCount < self->renderObj->coinCount) {
        TornadoEffect_TriggerFlagD2WithTimer(self->kartBody);
    }
    self->coinCount = self->renderObj->coinCount;
    self->spd0 = EffectSpeed_TickAndGet(self->effSpeedA);
    self->spd0 = Saturate_Double(self->spd0, -1.0f, 1.0f);
    EffectSpeed_TickTimer(self->effSpeedB);
    if (self->timerD0 > 0 || ItemStateGuard_IsActive(self->guard->composite) == 1) {
        if (self->timerD0 > 0) {
            self->timerD0--;
        }
        ItemEffectBus_OrMask(bus, 0x0080000000000000ULL);
    } else {
        ItemEffectBus_ClearMask(bus, 0x0080000000000000ULL);
    }
    if (self->timerC4 > 0) {
        self->timerC4--;
        ItemEffectBus_OrMask(bus, 0x0040000000000000ULL);
    } else {
        ItemEffectBus_ClearMask(bus, 0x0040000000000000ULL);
    }
    if (self->timerC0 > 0) {
        self->timerC0--;
    }
    guard = self->guard;
    if (guard->itemId < 0) {
        state = 0;
    } else if (ItemStateGuard_PruneIfDeadAndReport(guard->composite) == 0) {
        ShadowBillboard_SetField0x6CAndComputeAxis(guard->obj->billboard, 0);
        {
            id = guard->itemId;
            if (id >= 0) {
                obj = guard->obj;
                TornadoEffect_ApplyItemVisual_Primary(obj->kartBody, id);
                KartItemAudio_StopSEByItemId(obj->soundCtrl, id);
                ItemEffectBus_ApplyItemEventClear(obj->driver->bus, id);
                guard->itemId = -1;
            }
        }
        state = 2;
    } else {
        state = 1;
    }
    switch (state) {
    case 1:
        self->spd0 = 0.0f;
        self->spd1 = 0.0f;
        self->spd2 = 0.0f;
        MediaBoard_PollCompletion(self->soundCtrl, 0.0f);
        KartAudioChannel_PlayColorMatchSE(self->soundCtrl, 0, 0.0f, 0);
        TornadoEffect_SetColorPairC8CC(self->kartBody, 0, 0);
        TireEffect_ResetSpin(self->kartBody, 0.0f, 0.0f);
        self->timerD0 = 0x2d;
        break;
    case 2: {
        switch (ItemEffect_SelectAndDispatch_Wrap((ItemEffectTable *)self->kartItem, self->guard->param0c, 0, (int)self->guard->param10)) {
        case 0: {
            KartItemEventView *it;
            unsigned char hasObj;

            self->flagB0 = 0;
            it = self->kartItem;
            ev = it->eventId;
            hasObj = it->hasObjField >= 0;
            ItemEffectBus_ApplyItemEventSet(bus, ev, (int)((hasObj == 1) ? it->eventObj : 0));
            TornadoEffect_ApplyItemVisual_Secondary(self->kartBody, ev, 1);
            KartItemAudio_PlayHitConfirmSE(self->soundCtrl, ev);
            sl2 = self->slot;
            if (sl2->itemId >= 0) {
                TornadoEffect_ApplyItemVisual_Primary(sl2->obj->kartBody, sl2->itemId);
                KartItemAudio_StopSEByItemId(sl2->obj->soundCtrl, sl2->itemId);
                ItemEffectBus_ApplyItemEventClear(sl2->obj->driver->bus, sl2->itemId);
                sl2->itemId = -1;
                sl2->timer = 0.0f;
            }
            break;
        }
        case 1:
            break;
        case 2:
            break;
        }
        break;
    }
    case 0: {
        float t[16]; CmuMtx b; CmuMtx a2;
        KartMovementMtxView *mv = self->movement;
        const float *row = a2.f;
        a2.f[0] = mv->mtx[0];
        a2.f[1] = mv->mtx[1];
        a2.f[2] = mv->mtx[2];
        a2.f[3] = mv->mtx[3];
        a2.f[4] = mv->mtx[4];
        a2.f[5] = mv->mtx[5];
        a2.f[6] = mv->mtx[6];
        a2.f[7] = mv->mtx[7];
        a2.f[8] = mv->mtx[8];
        a2.f[9] = mv->mtx[9];
        a2.f[10] = mv->mtx[10];
        a2.f[11] = mv->mtx[11];
        a2.f[12] = mv->mtx[12];
        a2.f[13] = mv->mtx[13];
        a2.f[14] = mv->mtx[14];
        a2.f[15] = mv->mtx[15];
        if (a2.f[5] < (float)cos(0.7853981852531433)) {
            PfsVec axis;
            PfsVec colY;
            PfsVec up;
            PfsVecSet(&axis, 0.0f, 1.0f, 0.0f);
            PfsVecSet(&up, 0.0f, 1.0f, 0.0f);
            PfsVecSet(&colY, a2.f[4], a2.f[5], a2.f[6]);
            CmuVecCross(&axis, &colY, &up);
            PfsVecNormalize(&axis);
            CmuRotateByAxis(&a2, &b, t, row, &axis);

            KartMovement_SetRotation(self->movement, a2.f);

        }
        break;
    }
    default:
        ((void (*)(const char *, ...))DebugPrintf)((const char *)lbl_802EDA20);
        break;
    }
    KartItem_TickActiveEffectsTwoLane((ItemEffectTable *)self->kartItem);
    {
        slot = self->slot;
        CmuSlotTick(slot);
    }
    CarObject_UpdateCoinSpeedBonus((KartItemOpsView *)self);
    InputCmd_PushSample(self->inputCmd, 0, self->spd0, self->spd1, self->spd2);
    InputCmd_TickAndDetectAndClear(self->inputCmd);
    if (self->gateA8 == 1) {
        if (InputCmd_GetDetectedFlag(self->inputCmd) == 1) {
            if ((self->renderObj->bus->flags & 0x0000000000800000ULL) == 0) {
                SoundObj_PlaySE(self->soundCtrl, 1);
                if (KartMovement_TryJump(self->movement, 1.0f) != 0) {
                    void *t = SINGLETON_INSTANCE(g_rankLog); /* title stats singleton */
                    if (t != 0) {
                        TitleStats_IncTotalRaces(t, self->kartSlot);
                    }
                    SoundObj_PlaySE_Direct(self->soundCtrl, 0x56);
                    SetAnimSpin(self->renderObj);
                    TornadoEffect_SetFlagC0(self->kartBody);
                    self->flagB0 = 1;
                }
            } else if (self->isPlayer != 0) {
                SoundObj_PlaySE_Direct(self->soundCtrl, 0x9e);
            }
        }
    }
    KartItem_PerFrameStep((PfsKartView *)self, arg);
    KartItem_Tick((KartItemTickView *)self);
    InputMgr_GetPlayer(GetInputManager(), 0);
    {
        struct CarObjectManager *m;
        if (g_carObjectList == 0) { m = 0; } else { m = (struct CarObjectManager *)g_carObjectList; }
        CarObjectManager_RunKartKartCollisionSweep(m);
    }
    ItemEffectBus_TickTornadoCooldown(bus);
}
extern "C" void CarObject_MainUpdate(CarObjMainView *self, void *arg) { /* 0x8004D404 size:0xAC8 */
    CmuMainBody(self, arg);
}
#pragma pop
#pragma cplusplus off
C_REGION_BEGIN

/* inline-expanded ScopedTimer (id 0x28): ctor stores id + OSGetTick at
 * sp+0xc/0x8; dtor converts elapsed ticks to microseconds and reports ms.
 * The us->float conversion must stay nested in the Profiler_RecordFrame
 * argument (no unsigned temp): a `unsigned int us` temp flips the scheduler
 * to lwz-before-subi (docs/notes/cw132-scopedtimer-phase2d-research.md). */
void CarObject_FrameUpdate(CarObjFrameView *self, void *arg) { /* 0x8004DECC size:0x114 */
    struct {
        unsigned int start;        /* sp+0x8 */
        volatile unsigned int id;  /* sp+0xc */
    } tm;
    void *t;

    tm.id = 0x28;
    tm.start = OSGetTick();
    CarObject_MainUpdate((struct CarObjMainView *)self, arg);
    t = g_rankLog;
    if (t != g_rankLog) {
    } else if (t == 0) {
        t = 0;
    }
    if (t != 0) {
        TitleTracker_Empty_PreFinalizeHook((unsigned int)t, self->kartSlot);
    }
    if (self->isPlayer == 1) {
        void *mov;
        float maxSpd;
        mov = self->movement;
        maxSpd = KartMovement_CalcMaxSpeed(mov, 1);
        Tachometer_UpdateDisplaySpeed(KartMovement_CalcCurrentSpeed(mov, 1), maxSpd);
        Tachometer_SetCoinCount(self->coinCount);
    }
    Profiler_RecordFrame(
        tm.id,
        (float)(((OSGetTick() - tm.start) * 8) /
                ((*(unsigned int *)0x800000F8 / 4) / 125000)) /
            lbl_806D27C8);
}
#pragma exceptions reset

void CarObject_ApplyInput_AI(CarObjInputAIView *self, unsigned char active, float in1, float in2, float in3, float in4) { /* 0x8004DFE0 size:0x174 */
    self->inputE8 = in1;
    self->spd0 = in1;
    self->spd1 = in3;
    self->spd2 = in4;
    if (self->gateA8 != 1) {
        if (g_lakituDropStarted == 1) {
            self->aiTimer++;
        }
        if (self->aiTimer % 15 == 0) {
            self->progressSnap = self->movement->progress;
            self->flagD5 = 0;
        }
        if (self->aiTimer > 0xf0 && self->aiTimer < 0x14a) {
            if (self->movement->progress - self->progressSnap > lbl_806D26EC) {
                self->flagD5 = 1;
            }
        }
        if (self->gateA8 == 0 && active == 1) {
            if (self->flagD5 == 1) {
                KartMovement_SetTravelProgress(self->movement, lbl_806D27D8);
                SpeedBoost_Apply(self->boostObj, 4, lbl_806D26FC);
                SoundObj_PlaySE(self->soundCtrl, 6);
                SoundObj_PlaySE_Direct(self->soundCtrl, 0x54);
            } else {
                KartMovement_SetTravelProgress(self->movement, lbl_806D26EC);
            }
            TireEffect_ResetSpin(self->kartBody, lbl_806D26EC, lbl_806D26EC);
        }
        self->gateA8 = active;
    }
    self->inputE8 = in2;
}

void CarObject_ApplyInput(CarObjInputAIView *self, float in1, float in2, float in3, unsigned char active) { /* 0x8004E154 size:0x15C */
    self->inputE8 = in1;
    self->spd0 = in1;
    self->spd1 = in2;
    self->spd2 = in3;
    if (self->gateA8 != 1) {
        if (g_lakituDropStarted == 1) {
            self->aiTimer++;
        }
        if (self->aiTimer % 15 == 0) {
            self->progressSnap = self->movement->progress;
            self->flagD5 = 0;
        }
        if (self->aiTimer > 0xf0 && self->aiTimer < 0x14a) {
            if (self->movement->progress - self->progressSnap > lbl_806D26EC) {
                self->flagD5 = 1;
            }
        }
        if (self->gateA8 == 0 && active == 1) {
            if (self->flagD5 == 1) {
                KartMovement_SetTravelProgress(self->movement, lbl_806D27D8);
                SpeedBoost_Apply(self->boostObj, 4, lbl_806D26FC);
                SoundObj_PlaySE(self->soundCtrl, 6);
                SoundObj_PlaySE_Direct(self->soundCtrl, 0x54);
            } else {
                KartMovement_SetTravelProgress(self->movement, lbl_806D26EC);
            }
            TireEffect_ResetSpin(self->kartBody, lbl_806D26EC, lbl_806D26EC);
        }
        self->gateA8 = active;
    }
}

/* KartItem_Dtor: native C++ (exceptions on). Owned pointees whose deleting
 * dtors are renamed in tools/extab_user_renames.json (__dt__13OwnedXXXXFv).
 * The owned-pointer member holders are plain (non-template) structs on
 * purpose: a template instantiation makes MWCC defer KartItem_Dtor past the
 * following asm CarObject_Init, which breaks the link order. */
C_REGION_END
#pragma cplusplus on
struct KartItemSubHolder {
    void *sub; /* 0x0: KartItemSubObject */
    ~KartItemSubHolder() throw() {
        KartItemSubObject_Dtor(sub, 1);
    }
};
struct KartItemSubOwned {
    char pad_0x0[0x4];
    KartItemSubHolder subHolder; /* 0x4 */
};

struct KartItemPlain {
    char opaque;
};
/* owned-pointer members (auto_ptr-like, inline throw() dtor) */
struct KartItemOwn_Audio {
    KartAudioChannel *p;
    ~KartItemOwn_Audio() throw() { delete p; }
};
struct KartItemOwn_Owned80052CC4 {
    Owned80052CC4 *p;
    ~KartItemOwn_Owned80052CC4() throw() { delete p; }
};
struct KartItemOwn_Driver {
    KartDriver *p;
    ~KartItemOwn_Driver() throw() { delete p; }
};
struct KartItemOwn_Owned80052BCC {
    Owned80052BCC *p;
    ~KartItemOwn_Owned80052BCC() throw() { delete p; }
};
struct KartItemOwn_Tornado {
    TornadoEffect *p;
    ~KartItemOwn_Tornado() throw() { delete p; }
};
struct KartItemOwn_Owned80052AD4 {
    Owned80052AD4 *p;
    ~KartItemOwn_Owned80052AD4() throw() { delete p; }
};
struct KartItemOwn_Owned80052A58 {
    Owned80052A58 *p;
    ~KartItemOwn_Owned80052A58() throw() { delete p; }
};
struct KartItemOwn_KartItemSubOwned {
    KartItemSubOwned *p;
    ~KartItemOwn_KartItemSubOwned() throw() { delete p; }
};
struct KartItemOwn_Owned8005292C {
    Owned8005292C *p;
    ~KartItemOwn_Owned8005292C() throw() { delete p; }
};
struct KartItemOwn_Owned800528B0 {
    Owned800528B0 *p;
    ~KartItemOwn_Owned800528B0() throw() { delete p; }
};
struct KartItemOwn_KartItemPlain {
    KartItemPlain *p;
    ~KartItemOwn_KartItemPlain() throw() { delete p; }
};
struct KartItemOwn_Owned8005278C {
    Owned8005278C *p;
    ~KartItemOwn_Owned8005278C() throw() { delete p; }
};
struct KartItemListEq {
};
struct KartItemListKey {
    KartItemListEq op;
    void *val;
    KartItemListKey(const KartItemListEq &o, void *v) : op(o), val(v) {}
};
struct KartItemObj {
    void *vptr;                                 /* 0x0 */
    char responderState[8];                     /* 0x4 */
    void *warpVptr;                             /* 0xc */
    char pad_0x10[0x10];                        /* 0x10 */
    unsigned char f20;                          /* 0x20 */
    unsigned char f21;                          /* 0x21 */
    KartItemOwn_Audio audio;           /* 0x24 */
    KartItemOwn_Owned80052CC4 car;             /* 0x28 */
    KartItemOwn_Driver driver;          /* 0x2c */
    KartItemOwn_Owned80052BCC input;           /* 0x30 */
    KartItemOwn_Tornado visual;          /* 0x34 */
    KartItemOwn_Owned80052AD4 camera;          /* 0x38 */
    KartItemOwn_Owned80052A58 fade;            /* 0x3c */
    KartItemOwn_KartItemSubOwned sub;             /* 0x40 */
    KartItemOwn_Owned8005292C steering;        /* 0x44 */
    KartItemOwn_Owned800528B0 pending;         /* 0x48 */
    KartItemOwn_KartItemPlain plain4c;         /* 0x4c */
    KartItemOwn_KartItemPlain plain50;         /* 0x50 */
    KartItemOwn_Owned8005278C owned54;         /* 0x54 */
    void *probe58;                              /* 0x58 */
    void *probe5c;                              /* 0x5c */
};
struct KartItemCarList {
    virtual void Release(int);
    char list[0xc];
};
typedef void (*KartItemRemoveFn)(void *, KartItemListKey);
#define gCarList (*(KartItemCarList **)&g_carObjectList)
extern "C" void *KartItem_Dtor(KartItemObj *self, short flag) { /* 0x8004E2B0 size:0x368 */
    if (self) {
        self->vptr = (void *)__vt__11clCarObject;
        self->warpVptr = (char *)__vt__11clCarObject + 0x10;
        g_playerCarObject = 0;
        if (self->f20 == 1 && self->f21 == 0 && self->f20 != 0) {
            StrPcb_SetCmdByte2d(StrPcb_GetInstance(), 0x28);
            StrPcb_SetCmdByte2e(StrPcb_GetInstance(), 0x1e);
            StrPcb_SetCounterField14(StrPcb_GetInstance(), 0);
            StrPcb_SetCmdByte2f(StrPcb_GetInstance(), 0);
        }
        {
            void *me = self;
            char *l = (gCarList == 0 ? (KartItemCarList *)0 : gCarList)->list;
            KartItemListEq eq;
            KartItemListKey key(eq, me);
            ((KartItemRemoveFn)StlList_RemoveByValueField)(l, key);
        }
        {
            KartItemCarList *l = gCarList;
            if ((l == 0 ? (KartItemCarList *)0 : l) != 0) {
                if (--g_carObjectCount <= 0) {
                    if (l) {
                        l->Release(1);
                    }
                    gCarList = 0;
                }
            }
        }
        ((void (*)(void *, int))__dt__15CollisionObjectFv)(self->probe58, 1);
        ((void (*)(void *, int))__dt__15CollisionObjectFv)(self->probe5c, 1);
        self->owned54.~KartItemOwn_Owned8005278C();
        self->plain50.~KartItemOwn_KartItemPlain();
        self->plain4c.~KartItemOwn_KartItemPlain();
        self->pending.~KartItemOwn_Owned800528B0();
        self->steering.~KartItemOwn_Owned8005292C();
        self->sub.~KartItemOwn_KartItemSubOwned();
        self->fade.~KartItemOwn_Owned80052A58();
        self->camera.~KartItemOwn_Owned80052AD4();
        self->visual.~KartItemOwn_Tornado();
        self->input.~KartItemOwn_Owned80052BCC();
        self->driver.~KartItemOwn_Driver();
        self->car.~KartItemOwn_Owned80052CC4();
        self->audio.~KartItemOwn_Audio();
        ((void (*)(void *, int))__dt__13clHitReactionFv)(&self->warpVptr, 0);
        ((void (*)(void *, int))__dt__18clItemBoxResponderFv)(self, 0);
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}
#undef gCarList
C_REGION_BEGIN

/* CarObject_Init: native C++ constructor (exceptions on). Members are
 * owned-pointer holders built from tagged new-expressions; the compiler
 * extab destroys the built members/bases when a later ctor throws.
 * Mangled names are bridged in tools/extab_user_renames.json. */
C_REGION_END
#define gCarList (*(clCollPlayer **)&g_carObjectList)
clCarObject::clCarObject(int slot, int character, float x, float y, float z, int a18, int a1c, unsigned char isPlayer, int pathId, int camArg, unsigned char flag)
    : clItemBoxResponder(&position.x), clHitReaction(),
      slot10(slot), character14(character), arg18(a18), arg1c(a1c), isPlayer20(isPlayer), flag21(flag),
      audio(new ((const char *)lbl_806D27DC, 0x180) KartAudioChannel(character14, isPlayer, isPlayer,
            ((int (*)(int))GetKartStartSlot)(slot10), matrix)),
      movement(new ((const char *)lbl_806D27DC, 0x181) Owned80052CC4(slot10,
            ((void *(*)(int, int, int, int))GetKartParamBlock)(character14, arg18, arg1c, pathId), audio.get(), x, y, z)),
      driver(new ((const char *)lbl_806D27DC, 0x182) KartDriver(slot10, character14, matrix,
            ((int (*)(int))GetKartStartSlot)(slot10), 0, a1c)),
      input(new ((const char *)lbl_806D27DC, 0x183) Owned80052BCC(0x3c)),
      tornado(new ((const char *)lbl_806D27DC, 0x184) TornadoEffect(1, driver.get(), x, 0.0f, character14, isPlayer20, y)),
      camera(new ((const char *)lbl_806D27DC, 0x185) Owned80052AD4(character14, a1c,
            ((int (*)(int))GetKartStartSlot)(slot10), movement.get(), isPlayer, camArg, 0, z)),
      fade(new ((const char *)lbl_806D27DC, 0x186) Owned80052A58(movement.p, tornado.p, camera.getV(), isPlayer)),
      sub(new ((const char *)lbl_806D27DC, 0x187) CarSubOwned(this)),
      steering(new ((const char *)lbl_806D27DC, 0x188) Owned8005292C(this, isPlayer20)),
      speed(new ((const char *)lbl_806D27DC, 0x189) Owned800528B0(this)),
      blend(new ((const char *)lbl_806D27DC, 0x18a) CarBlend4c(this)),
      state(new ((const char *)lbl_806D27DC, 0x18c) CarState50(this, isPlayer20)),
      autoRun(new ((const char *)lbl_806D27DC, 0x18b) Owned8005278C(autoRunMode(pathId))),
      probe58(new ((const char *)lbl_806D27DC, 0x18d) CollisionObject(-1, 0)),
      probe5c(new ((const char *)lbl_806D27DC, 0x18e) CollisionObject(-1, 0)),
      f9c(lbl_806D26EC), fa0(lbl_806D26EC), fa4(lbl_806D26EC), fa8(0), fac(lbl_806D26EC),
      fb0(0), fb1(0), fb4(lbl_806D26EC), fb8(lbl_806D26EC), fbc(lbl_806D26FC),
      fc0(0x3c), fc4(0), coinCountC8(0), fcc(lbl_806D26EC), fd0(0), fd4(1), fd5(0), fd8(0), fdc(0),
      fe0(0), fe4(lbl_806D26FC), fe8(lbl_806D26EC), fec(0), ff0(-1), ff4(0), ff8(0),
      ffc(0), ffd(1), ffe(1), fff(0), f100(0),
      autoRun108(autoRunMode(pathId)), f109(0),
      f10c(lbl_806D275C), f110(lbl_806D26EC), f114(lbl_806D26EC)
{
    if (isPlayer20 == 1 && flag21 == 0) {
        if (*(unsigned char *)&g_ezTopUseMenuSystem == 0) {
            StrPcb_ForceRun_Neutral(StrPcb_GetInstance());
            StrPcb_ResetCommands_Neutral(StrPcb_GetInstance(), 1);
        }
        if (isPlayer20 != 0) {
            StrPcb_SetCmdByte2d(StrPcb_GetInstance(), 0x28);
            StrPcb_SetCmdByte2e(StrPcb_GetInstance(), 0x1e);
            StrPcb_SetCounterField14(StrPcb_GetInstance(), 0);
            StrPcb_SetCmdByte2f(StrPcb_GetInstance(), 0);
        }
    }
    driver.p->hitReaction = this;
    if ((gCarList == 0 ? (clCollPlayer *)0 : gCarList) == 0) {
        new clCollPlayer();
    }
    g_carObjectCount++;
    if ((int)g_gameMode != 1) {
        clCarObject *me = this;
        clCollPlayer *l = gCarList == 0 ? (clCollPlayer *)0 : gCarList;
        StlInsIter end((StlInsNode *)&l->list.l.head);
        StlList_InsertBefore(&l->list.l, end, *(StlInsValue *)&me);
    }
    {
        ScopedTimer timer(0x28);
        CarObject_MainUpdate((struct CarObjMainView *)this, 0);
        void *tracker = g_rankLog == 0 ? (void *)0 : g_rankLog;
        if (tracker) {
            TitleTracker_Empty_PreFinalizeHook((unsigned int)tracker, slot10);
        }
        if (isPlayer20 == 1) {
            void *mv = movement.p;
            float max = KartMovement_CalcMaxSpeed(mv, 1);
            Tachometer_UpdateDisplaySpeed(KartMovement_CalcCurrentSpeed(mv, 1), max);
            Tachometer_SetCoinCount(coinCountC8);
        }
    }
    if ((int)g_gameMode != 1) {
        (gCarList == 0 ? (clCollPlayer *)0 : gCarList)->f10 = 0;
    }
    g_playerCarObject = (unsigned int)this;
}
#undef gCarList
C_REGION_BEGIN

static inline float KartItem_CalcKeySpeedFromTable(KartMovementSpeedView *mv) {
    SpeedTableEntry *e;
    int off;
    int i;
    float keySpeed;

    keySpeed = lbl_806D26EC;
    for (i = 0, off = i; i < (e = &mv->table[mv->tableIdx])->count; off += 8, i++) {
        if ((float)__fabs(*(const float *)((const char *)e->pairs + off) - e->refSpeed) < lbl_806D26FC) {
            keySpeed = mv->table[mv->tableIdx].pairs[i].value;
            break;
        }
    }
    if (mv->capFlag == 1) {
        if (keySpeed >= lbl_806D276C) {
            keySpeed = lbl_806D276C;
        }
    }
    return keySpeed;
}

void KartItem_UpdateShadowBillboardAndViewport(KartItemOpsView *self, int arg2, int arg3) { /* 0x8004EDD4 size:0x204 */
    KartMovementSpeedView *mv;
    ItemBusFlagsView *bus;
    void *bb;
    float keySpeed;
    float ratio;
    float sel;
    unsigned char b;

    if (ItemStateGuard_IsActive(self->stateBlock->guard) == 1) {
        ShadowBillboard_StepSimple(self->billboard, arg2, arg3);
    } else {
        mv = self->movement;
        keySpeed = KartItem_CalcKeySpeedFromTable(mv);
        ratio = Saturate_Double(KartMovement_CalcSpeedWithCoinBonus(mv, 0) / (lbl_806D2770 * keySpeed), lbl_806D26EC, lbl_806D26FC);
        bus = self->ownerDriver->itemBus;
        sel = *(volatile const float *)&lbl_806D26EC; /* volatile cast defeats the 26EC load CSE */
        if ((bus->flags & 0x0000200000000000ULL) == 0) {
            b = 0;
        } else {
            b = 1;
        }
        if (b == 1) {
            sel = lbl_806D2708;
        }
        bb = self->billboard;
        ShadowBillboard_SetTargetSaturation(bb, Saturate_Double(sel + (float)self->coinCountC8 / lbl_806D27B0, lbl_806D26EC, ratio + sel));
        ShadowBillboard_Tick(self->billboard, arg2, arg3);
        SceneRender_SetViewportRect(g_raceCamera,
            self->movement->transform[12], self->movement->transform[13], self->movement->transform[14],
            self->movement->transform[8], self->movement->transform[9], self->movement->transform[10]);
    }
}

/* Built with GC/2.6 (configure.py): with a const-qualified self its scheduler
 * hoists the field load above the LR save, as in the target. 1.3.2 never
 * does, and the rest of this TU compiles identically under both. */
unsigned int KartItem_AdvanceAnim3c(const KartItemOpsView *self) { /* 0x8004EFD8 size:0x24 */
    return KartEffectFadeTransit_GetActiveValue(self->boostObj);
}

float CarObject_CalcSpeedRatio(KartItemOpsView *self) { /* 0x8004EFFC size:0x44 */
    KartMovementSpeedView *mv = self->movement;
    float ratio;
    if (mv->speed <= 0.0f) {
        return 0.0f;
    }
    ratio = mv->speed / mv->table[mv->tableIdx].refSpeed;
    if (ratio > 1.0f) {
        ratio = 1.0f;
    }
    return ratio;
}

static inline float KartItem_CalcMaxSpeedWithBonus_inl(KartItemOpsView *self) {
    SpeedTableEntry *e;
    int off;
    KartMovementSpeedView *mv;
    int i;
    float keySpeed;
    float max;

    mv = self->movement;
    keySpeed = lbl_806D26EC;
    for (i = 0, off = i; i < (e = &mv->table[mv->tableIdx])->count; off += 8, i++) {
        if ((float)__fabs(*(const float *)((const char *)e->pairs + off) - e->refSpeed) < lbl_806D26FC) {
            keySpeed = mv->table[mv->tableIdx].pairs[i].value;
            break;
        }
    }
    if (mv->capFlag == 1) {
        if (keySpeed >= lbl_806D276C) {
            keySpeed = lbl_806D276C;
        }
    }
    max = lbl_806D2770 * keySpeed;
    max = max * (lbl_806D26FC + mv->coinBonus);
    return max;
}

float KartItem_GetMaxSpeedWithBonus(KartItemOpsView *self) { /* 0x8004F040 size:0xB8 */
    return KartItem_CalcMaxSpeedWithBonus_inl(self);
}

float KartItem_GetCurrentSpeedWithBonus(const KartItemOpsView *self) { /* 0x8004F0F8 size:0x28 */
    return KartMovement_CalcSpeedWithCoinBonus(self->movement, 0);
}

float *CarObject_GetTransformMatrix(CarObjGetterView *self) { /* 0x8004F120 size:0xC */
    return self->movement->transform;
}

KartMovementSpeedView *CarObject_GetKartMovementPtr(CarObjGetterView *self) { /* 0x8004F12C size:0x8 */
    return self->movement;
}

void *KartItem_GetCarObjectSoundCh(CarObjGetterView *self) { /* 0x8004F134 size:0x8 */
    return self->soundCh;
}

void *CarObject_GetRenderObj(CarObjGetterView *self) { /* 0x8004F13C size:0x8 */
    return self->renderObj;
}

unsigned char KartItem_GetByte_f4(CarObjGetterView *self) { /* 0x8004F144 size:0x8 */
    return self->byteF4;
}

unsigned char KartItem_GetBoostArmedAndTimer(CarObjGetterView *__restrict self, float *__restrict outTimer) { /* 0x8004F14C size:0x10 */
    *outTimer = self->boostTimer;
    return self->boostArmed;
}

unsigned char CarObject_IsAirborne(CarObjGetterView *self) { /* 0x8004F15C size:0xC */
    return self->movement->airborne2bd;
}

unsigned char KartItem_GetCarObjectState_2bc(CarObjGetterView *self) { /* 0x8004F168 size:0xC */
    return self->movement->state2bc;
}

void KartItem_ResetStrPcbToIdle(KartItemOpsView *self) { /* 0x8004F174 size:0x58 */
    if (self->strPcbGate20) {
        StrPcb_SetCmdByte2d(StrPcb_GetInstance(), 0x28);
        StrPcb_SetCmdByte2e(StrPcb_GetInstance(), 0x1e);
        StrPcb_SetCounterField14(StrPcb_GetInstance(), 0);
        StrPcb_SetCmdByte2f(StrPcb_GetInstance(), 0);
    }
}

void KartItem_SetStrPcbIntensityFromSpeed(KartItemOpsView *self, float speed) { /* 0x8004F1CC size:0x6C */
    if (self->strPcbGate20) {
        float s = Saturate_Double(speed, lbl_806D26E4, lbl_806D26FC);
        float scaled;
        void *pcb = StrPcb_GetInstance();
        scaled = lbl_806D27E4 * s;
        StrPcb_SetCounterField14(pcb, (int)(scaled * lbl_806D2700));
    }
}

void KartItem_SetStrPcbCmd2fFromFloat(KartItemOpsView *self, float value) { /* 0x8004F238 size:0x58 */
    if (self->strPcbGate20) {
        StrPcb_SetCmdByte2f(StrPcb_GetInstance(), (int)(lbl_806D27E8 * value));
    }
}

void KartItem_SetStrPcbCmd2eFromFloat(KartItemOpsView *self, float value) { /* 0x8004F290 size:0x58 */
    if (self->strPcbGate20) {
        StrPcb_SetCmdByte2e(StrPcb_GetInstance(), (int)(lbl_806D27E8 * value));
    }
}

void KartItem_SetStrPcbCmd2dFromFloat(KartItemOpsView *self, float value) { /* 0x8004F2E8 size:0x58 */
    if (self->strPcbGate20) {
        StrPcb_SetCmdByte2d(StrPcb_GetInstance(), (int)(lbl_806D27E8 * value));
    }
}

int KartItem_CancelActiveEffect(KartItemOpsView *self) { /* 0x8004F340 size:0x110 */
    unsigned int i;
    KartItemOpsView *owner;
    void *effectState;
    void *mediaReq;
    ItemEffectTable *tbl;
    ItemLaneCursor *cursor;
    int itemId;
    ItemStateBlock *q;

    q = self->stateBlock;
    q->activeId = -1;
    q->activeFlag = i = 0;
    tbl = self->effectTable;
    cursor = (ItemLaneCursor *)tbl;
    for (; i < 2; i++) {
        itemId = cursor->itemId;
        mediaReq = tbl->mediaReq;
        effectState = tbl->effectState;
        owner = tbl->owner;
        if (itemId >= 0) {
            TornadoEffect_ApplyItemVisual_Primary(owner->effectObj, itemId);
            KartItemAudio_StopSEByItemId(owner->soundCtrl, itemId);
            ItemEffectBus_ApplyItemEventClear(owner->ownerDriver->itemBus, itemId);
            EffectState_ReleaseAndClear(effectState);
            MediaBoard_SendAndCheck(mediaReq);
            ShadowBillboard_SetField0xA4(owner->billboard, lbl_806D26EC);
            cursor->itemId = -1;
            cursor->itemKind = -1;
            cursor->state8 = 0;
            cursor->stateC = 0;
            cursor->state10 = 0;
            cursor->blend = lbl_806D26FC;
        }
        cursor = (ItemLaneCursor *)((char *)cursor + 0x18);
    }
    tbl->run14 = 0;
    tbl->run1c = 0;
    tbl->runBlend20 = lbl_806D26EC;
    tbl->runBlend24 = lbl_806D26EC;
    ItemEffectBus_ClearMask(self->ownerDriver->itemBus, 0xFFFFFFFFFFFFFFFFULL);
    SoundObj_PlaySE_Direct(self->soundCtrl, 0x64);
    return 1;
}

unsigned char CarObject_ApplyDriftBoost(KartItemOpsView *self, int id, float amount) { /* 0x8004F450 size:0xA4 */
    if (ItemStateGuard_IsActive(self->stateBlock->guard) == 1) {
        return 0;
    }
    SoundObj_PlaySE(self->soundCtrl, 0x5);
    SoundObj_PlaySE_Direct(self->soundCtrl, 0x55);
    SpeedBoost_Apply(self->boostObj, id, amount);
    self->driftFlagDC = 1;
    self->driftTimer10C = lbl_806D26F4;
    return 1;
}

void KartMovement_SetMueScale(KartItemOpsView *self, float v) { /* 0x8004F4F4 size:0xC */
    self->movement->mueScale2f8 = v;
}

void KartMovement_SetSpeedScale(KartItemOpsView *self, float v) { /* 0x8004F500 size:0xC */
    self->movement->speedScale2d8 = v;
}

/* Volatile z read pins the target z,y,x load order; volatile spill retains
 * the original dead stack stores. */
void KartItem_GetCarVelocityVec3(KartItemOpsView *self, Vec3 *out) { /* 0x8004F50C size:0x34 */
    volatile Vec3 spill;
    KartMovementSpeedView *mv = self->movement;
    float x;
    float y;
    float z;

    z = *(volatile float *)&mv->velZ;
    y = mv->velY;
    x = mv->velX;
    spill.y = y;
    out->x = x;
    out->y = y;
    spill.x = x;
    spill.z = z;
    out->z = z;
}

void KartItem_SetCarVelocityVec3(KartItemOpsView *self, Vec3 *v) { /* 0x8004F540 size:0x20 */
    KartMovementSpeedView *mv = self->movement;
    mv->velX = v->x;
    mv->velY = v->y;
    mv->velZ = v->z;
}

void KartItem_StopCarObjectSE(KartItemOpsView *self, float y) { /* 0x8004F560 size:0x24 */
    TornadoEffect_SetColorY(self->effectObj, y);
}

unsigned char KartItem_TryArmBoostOnLanding(KartItemOpsView *self, unsigned char spin) { /* 0x8004F584 size:0xA4 */
    void *tracker;
    if (!KartMovement_TryJump(self->movement, lbl_806D26FC)) {
        return 0;
    }
    if ((tracker = g_rankLog) == 0) {
        tracker = 0;
    }
    if (tracker) {
        TitleStats_IncTotalRaces(tracker, self->raceScore10);
    }
    SoundObj_PlaySE_Direct(self->soundCtrl, 0x56);
    if (spin == 1) {
        SetAnimSpin(self->ownerDriver);
        TornadoEffect_SetFlagC0(self->effectObj);
        self->boostArmedB0 = 1;
    }
    return 1;
}

void KartItem_SetCarObjectField2d4Float(KartItemOpsView *self, float v) { /* 0x8004F628 size:0xC */
    self->movement->steer2d4 = v;
}

void KartItem_SetCarObjectField1c8Float(KartItemOpsView *self, float v) { /* 0x8004F634 size:0xC */
    self->movement->accel1c8 = v;
}

void CarObject_SetPosition(KartItemOpsView *self, void *pos) { /* 0x8004F640 size:0x28 */
    KartMovement_SetPosition(self->movement, pos, 0);
}

void CarObject_SetMatrix(const KartItemOpsView *self, float *mtx) { /* 0x8004F668 size:0x24 */
    KartMovement_SetMatrix(self->movement, mtx);
}

void CarObject_SetRotation(const KartItemOpsView *self, float *m) { /* 0x8004F68C size:0x24 */
    KartMovement_SetRotation(self->movement, m);
}

void KartItem_OnFallOffOrDeath(KartItemOpsView *self) { /* 0x8004F6B0 size:0x1A8 */
    unsigned int i;
    KartItemOpsView *owner;
    void *effectState;
    void *mediaReq;
    ItemEffectTable *tbl;
    ItemSecondaryLane *sec;
    ItemLaneCursor *cursor;
    int itemId;
    ItemStateBlock *q;

    self->fellOffFC = 1;
    q = self->stateBlock;
    q->activeId = -1;
    q->activeFlag = i = 0;
    tbl = self->effectTable;
    cursor = (ItemLaneCursor *)tbl;
    for (; i < 2; i++) {
        itemId = cursor->itemId;
        mediaReq = tbl->mediaReq;
        effectState = tbl->effectState;
        owner = tbl->owner;
        if (itemId >= 0) {
            TornadoEffect_ApplyItemVisual_Primary(owner->effectObj, itemId);
            KartItemAudio_StopSEByItemId(owner->soundCtrl, itemId);
            ItemEffectBus_ApplyItemEventClear(owner->ownerDriver->itemBus, itemId);
            EffectState_ReleaseAndClear(effectState);
            MediaBoard_SendAndCheck(mediaReq);
            ShadowBillboard_SetField0xA4(owner->billboard, lbl_806D26EC);
            cursor->itemId = -1;
            cursor->itemKind = -1;
            cursor->state8 = 0;
            cursor->stateC = 0;
            cursor->state10 = 0;
            cursor->blend = lbl_806D26FC;
        }
        cursor = (ItemLaneCursor *)((char *)cursor + 0x18);
    }
    tbl->run14 = 0;
    tbl->run1c = 0;
    tbl->runBlend20 = lbl_806D26EC;
    tbl->runBlend24 = lbl_806D26EC;
    sec = self->secondary;
    if (sec->itemId >= 0) {
        TornadoEffect_ApplyItemVisual_Primary(sec->owner->effectObj, sec->itemId);
        KartItemAudio_StopSEByItemId(sec->owner->soundCtrl, sec->itemId);
        ItemEffectBus_ApplyItemEventClear(sec->owner->ownerDriver->itemBus, sec->itemId);
        sec->itemId = -1;
        sec->blend = lbl_806D26EC;
    }
    ItemEffectBus_ClearMask(self->ownerDriver->itemBus, 0xFFFFFFFFFFFFFFFFULL);
    ItemEffectBus_OrMask(self->ownerDriver->itemBus, 0x80ULL);
    if (self->strPcbGate20) {
        StrPcb_SetCmdByte2d(StrPcb_GetInstance(), 0x28);
        StrPcb_SetCmdByte2e(StrPcb_GetInstance(), 0x1e);
        StrPcb_SetCounterField14(StrPcb_GetInstance(), 0);
        StrPcb_SetCmdByte2f(StrPcb_GetInstance(), 0);
    }
}

/* CarObject_HandleItemEffect inlines the cancel routine (same statements as
 * KartItem_CancelActiveEffect) three times through a one-line wrapper.
 * fakematch (hand): the three expansions only colour like the original when
 * each copy declares its locals in a different order (HIE_CancelBodyA/B/C).
 * The natural code is one inline with a single declaration order, called
 * from all three case groups; that gives 172 register-only diff lines.
 * See docs/regalloc_patterns.md (wrapper level puts the inline's `self`
 * temps ahead of every body local). */
static inline int HIE_CancelBodyA(KartItemOpsView *self) {
    int itemId;
    ItemLaneCursor *cursor;
    void *mediaReq;
    void *effectState;
    KartItemOpsView *owner;
    unsigned int i;
    ItemEffectTable *tbl;
    ItemStateBlock *q;

    q = self->stateBlock;
    q->activeId = -1;
    q->activeFlag = i = 0;
    tbl = self->effectTable;
    cursor = (ItemLaneCursor *)tbl;
    for (; i < 2; i++) {
        itemId = cursor->itemId;
        mediaReq = tbl->mediaReq;
        effectState = tbl->effectState;
        owner = tbl->owner;
        if (itemId >= 0) {
            TornadoEffect_ApplyItemVisual_Primary(owner->effectObj, itemId);
            KartItemAudio_StopSEByItemId(owner->soundCtrl, itemId);
            ItemEffectBus_ApplyItemEventClear(owner->ownerDriver->itemBus, itemId);
            EffectState_ReleaseAndClear(effectState);
            MediaBoard_SendAndCheck(mediaReq);
            ShadowBillboard_SetField0xA4(owner->billboard, lbl_806D26EC);
            cursor->itemId = -1;
            cursor->itemKind = -1;
            cursor->state8 = 0;
            cursor->stateC = 0;
            cursor->state10 = 0;
            cursor->blend = lbl_806D26FC;
        }
        cursor = (ItemLaneCursor *)((char *)cursor + 0x18);
    }
    tbl->run14 = 0;
    tbl->run1c = 0;
    tbl->runBlend20 = lbl_806D26EC;
    tbl->runBlend24 = lbl_806D26EC;
    ItemEffectBus_ClearMask(self->ownerDriver->itemBus, 0xFFFFFFFFFFFFFFFFULL);
    SoundObj_PlaySE_Direct(self->soundCtrl, 0x64);
    return 1;
}

static inline int HIE_CancelA(KartItemOpsView *self) {
    return HIE_CancelBodyA(self);
}
static inline int HIE_CancelBodyB(KartItemOpsView *self) {
    unsigned int i;
    ItemEffectTable *tbl;
    void *mediaReq;
    void *effectState;
    KartItemOpsView *owner;
    ItemLaneCursor *cursor;
    int itemId;
    ItemStateBlock *q;

    q = self->stateBlock;
    q->activeId = -1;
    q->activeFlag = i = 0;
    tbl = self->effectTable;
    cursor = (ItemLaneCursor *)tbl;
    for (; i < 2; i++) {
        itemId = cursor->itemId;
        mediaReq = tbl->mediaReq;
        effectState = tbl->effectState;
        owner = tbl->owner;
        if (itemId >= 0) {
            TornadoEffect_ApplyItemVisual_Primary(owner->effectObj, itemId);
            KartItemAudio_StopSEByItemId(owner->soundCtrl, itemId);
            ItemEffectBus_ApplyItemEventClear(owner->ownerDriver->itemBus, itemId);
            EffectState_ReleaseAndClear(effectState);
            MediaBoard_SendAndCheck(mediaReq);
            ShadowBillboard_SetField0xA4(owner->billboard, lbl_806D26EC);
            cursor->itemId = -1;
            cursor->itemKind = -1;
            cursor->state8 = 0;
            cursor->stateC = 0;
            cursor->state10 = 0;
            cursor->blend = lbl_806D26FC;
        }
        cursor = (ItemLaneCursor *)((char *)cursor + 0x18);
    }
    tbl->run14 = 0;
    tbl->run1c = 0;
    tbl->runBlend20 = lbl_806D26EC;
    tbl->runBlend24 = lbl_806D26EC;
    ItemEffectBus_ClearMask(self->ownerDriver->itemBus, 0xFFFFFFFFFFFFFFFFULL);
    SoundObj_PlaySE_Direct(self->soundCtrl, 0x64);
    return 1;
}

static inline int HIE_CancelB(KartItemOpsView *self) {
    return HIE_CancelBodyB(self);
}
static inline int HIE_CancelBodyC(KartItemOpsView *self) {
    ItemEffectTable *tbl;
    unsigned int i;
    void *mediaReq;
    void *effectState;
    KartItemOpsView *owner;
    ItemLaneCursor *cursor;
    int itemId;
    ItemStateBlock *q;

    q = self->stateBlock;
    q->activeId = -1;
    q->activeFlag = i = 0;
    tbl = self->effectTable;
    cursor = (ItemLaneCursor *)tbl;
    for (; i < 2; i++) {
        itemId = cursor->itemId;
        mediaReq = tbl->mediaReq;
        effectState = tbl->effectState;
        owner = tbl->owner;
        if (itemId >= 0) {
            TornadoEffect_ApplyItemVisual_Primary(owner->effectObj, itemId);
            KartItemAudio_StopSEByItemId(owner->soundCtrl, itemId);
            ItemEffectBus_ApplyItemEventClear(owner->ownerDriver->itemBus, itemId);
            EffectState_ReleaseAndClear(effectState);
            MediaBoard_SendAndCheck(mediaReq);
            ShadowBillboard_SetField0xA4(owner->billboard, lbl_806D26EC);
            cursor->itemId = -1;
            cursor->itemKind = -1;
            cursor->state8 = 0;
            cursor->stateC = 0;
            cursor->state10 = 0;
            cursor->blend = lbl_806D26FC;
        }
        cursor = (ItemLaneCursor *)((char *)cursor + 0x18);
    }
    tbl->run14 = 0;
    tbl->run1c = 0;
    tbl->runBlend20 = lbl_806D26EC;
    tbl->runBlend24 = lbl_806D26EC;
    ItemEffectBus_ClearMask(self->ownerDriver->itemBus, 0xFFFFFFFFFFFFFFFFULL);
    SoundObj_PlaySE_Direct(self->soundCtrl, 0x64);
    return 1;
}

static inline int HIE_CancelC(KartItemOpsView *self) {
    return HIE_CancelBodyC(self);
}
static inline unsigned char HIE_IsRunKind(ItemEffectTable *tbl) {
    if (tbl->run18 == 0x98) {
        return 1;
    }
    if (tbl->run18 == 0x92) {
        return 1;
    }
    return 0;
}

static inline void HIE_Clear(ItemSecondaryLane *self) {
    if (self->itemId >= 0) {
        TornadoEffect_ApplyItemVisual_Primary(self->owner->effectObj, self->itemId);
        KartItemAudio_StopSEByItemId(self->owner->soundCtrl, self->itemId);
        ItemEffectBus_ApplyItemEventClear(self->owner->ownerDriver->itemBus, self->itemId);
        self->itemId = -1;
        self->blend = lbl_806D26EC;
    }
}

int CarObject_HandleItemEffect(ItemSecondaryLane *self, int itemId) { /* 0x8004F858 size:0x7B8 */
    unsigned char found;
    unsigned int i;
    unsigned char found2;
    short *p;
    int j;
    unsigned char ok;

    found = 0;
    for (i = 0; i < 38; i++) {
        if (itemId == (int)CarObject_HandleItemEffect_rodata_802ED94C[i]) {
            found = 1;
            break;
        }
    }
    if (!found) {
        return 0;
    }
    if (ItemStateGuard_IsActive(self->owner->stateBlock->guard) == 1) {
        return 1;
    }
    found2 = 0;
    p = (short *)CarObject_HandleItemEffect_data_803F75D0;
    for (j = 0; j < 13; j++) {
        if (itemId == *p) {
            found2 = 1;
            break;
        }
        p++;
    }
    if (HIE_IsRunKind(self->owner->effectTable) == 1 && !found2) {
        return 1;
    }
    ok = 1;
    if (self->itemId >= 0) {
        HIE_Clear(self);
    }
    self->blend = lbl_806D26EC;
    switch (itemId) {
    case 0x17:
        ok = CarObject_ApplyDriftBoost(self->owner, 5, lbl_806D26F0);
        break;
    case 0x24: case 0x15: case 0x1F: case 0x1E: case 0x20: case 0x16: case 0x10: case 0x0E: case 0x28:
        self->blend = *(float *)&lbl_806D26F8;
        ok = HIE_CancelA(self->owner);
        break;
    case 0x26: case 0x25: case 0x0C: case 0x14: case 0x0D: case 0x11: case 0x18: case 0x13: case 0x27: case 0x0F: case 0x8B: case 0x91:
        self->blend = lbl_806D2700;
        ok = HIE_CancelB(self->owner);
        break;
    case 0x19:
        self->blend = lbl_806D2704;
        self->owner->movement->blend300 = lbl_806D2708;
        break;
    case 0x141:
        HIE_CancelC(self->owner);
        ok = CarObject_ApplyDriftBoost(self->owner, 6, lbl_806D26F0);
        break;
    case 0x1B:
        self->blend = lbl_806D2704;
        break;
    case 0x1A:
        self->blend = lbl_806D2704;
        break;
    case 0x142:
        ok = CarObject_ApplyDriftBoost(self->owner, 6, lbl_806D26F0);
        break;
    case 0x21:
        self->blend = *(float *)&lbl_806D270C;
        break;
    case 0x1C:
        self->blend = lbl_806D2704;
        break;
    case 0x1D:
        self->blend = *(float *)&lbl_806D270C;
        break;
    case 0x23:
        self->blend = *(float *)&lbl_806D270C;
        break;
    case 0x22:
        self->blend = *(float *)&lbl_806D2710;
        break;
    case 0x52:
        self->blend = lbl_806D2714;
        break;
    case 0x99:
        self->blend = lbl_806D2714;
        break;
    case 0x9A:
        self->blend = lbl_806D2714;
        break;
    case 0x8C:
        self->blend = *(float *)&lbl_806D270C;
        break;
    case 0x9D:
        self->blend = lbl_806D2714;
        break;
    case 0x9B:
        self->blend = lbl_806D2714;
        break;
    default:
        return 0;
    }
    if (!ok) {
        return 1;
    }
    self->itemId = itemId;
    TornadoEffect_ApplyItemVisual_Compact(self->owner->effectObj, self->itemId, 1);
    KartItemAudio_PlayThrowConfirmSE(self->owner->soundCtrl, self->itemId);
    ItemEffectBus_ApplyItemConfirm(self->owner->ownerDriver->itemBus, self->itemId);
    return 2;
}

int ItemEffect_SelectAndDispatch_Wrap(ItemEffectTable *self, int itemId, void *itemObj, int arg4) { /* 0x80050010 size:0x20 */
    return ItemEffect_SelectAndDispatch(self, itemId, itemObj, arg4);
}

/* Matched (GC/2.6, compiler-emitted extab): the remap scan is an inline
 * returning the pick (keeps the sel<0 branch pair), the ignore-list scan is
 * `while (p--, n-- > 0)` over a 1-entry table, and the owner message send
 * is a real virtual call (slot 0x34) so the vtable temp is r12/r12. */
C_REGION_END
struct ItemMsgTarget {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30();
    virtual int Dispatch(void *msg, int mode);
};
static inline int RemapPick(const ItemRemapEntry *e, int itemId, void *itemObj) {
    if (itemId != e->itemId) return -1;
    switch (e->type) {
    case 0:
        return e->values[HSD_Randi(e->count)];
    case 1:
        if (itemObj == 0) return e->values[0];
        {
            int b = (unsigned char)ItemObject_GetByteAt0xEC(itemObj, 0);
            if (b < 0 || b >= e->count) b = 0;
            return e->values[b];
        }
    default:
        return e->values[0];
    }
}
static inline int RemapItem(int itemId, void *itemObj) {
    const ItemRemapEntry *e = ItemEffect_SelectAndDispatch_rodata_802EBE64;
    int n = 7;
    do {
        int s = RemapPick(e, itemId, itemObj);
        if (s >= 0) return s;
        e++;
    } while (--n > 0);
    return itemId;
}
static inline int FindIgnored(int id) {
    const int *p = &lbl_806D26E0[1];
    int n = 1;
    while (p--, n-- > 0) {
        if (id == *p) return id;
    }
    return -1;
}
extern "C" int ItemEffect_SelectAndDispatch(ItemEffectTable *self, int itemId, void *itemObj, int arg4) { /* 0x80050030 size:0x180 */
    int sel = RemapItem(itemId, itemObj);
    int id = FindIgnored(sel);
    if (id != -1) {
        struct { char pad0[8]; int id; char pad_c[0x94]; Vec3 pos; char rest[0x1f0 - 0xac]; } msg;
        KartItemOpsView *o = self->owner;
        float *pos = (float *)((char *)o->movement + 0x88);
        msg.id = id;
        msg.pos.x = pos[0];
        msg.pos.y = pos[1];
        msg.pos.z = pos[2];
        ((ItemMsgTarget *)o)->Dispatch(&msg, -1);
        return 1;
    }
    return ItemEffect_GenericHandler(self, sel, itemObj, arg4);
}
#pragma cplusplus off
C_REGION_BEGIN

int ItemEffect_GenericHandler(ItemEffectTable *self, int itemId, void *itemObj, int arg4) { /* 0x800501B0 size:0x140 */
    unsigned int n;
    ItemEffectDesc *desc;

    if (ItemStateGuard_IsActive(self->owner->stateBlock->guard) == 0 &&
        self->run14 <= 0 && itemId == 0x17) {
        self = (ItemEffectTable *)self->owner;
        if (ItemStateGuard_IsActive(((KartItemOpsView *)self)->stateBlock->guard) != 1) {
            SoundObj_PlaySE(((KartItemOpsView *)self)->soundCtrl, 5);
            SoundObj_PlaySE_Direct(((KartItemOpsView *)self)->soundCtrl, 0x55);
            SpeedBoost_Apply(((KartItemOpsView *)self)->boostObj, 5, lbl_806D26F0);
            ((KartItemOpsView *)self)->driftFlagDC = 1;
            ((KartItemOpsView *)self)->driftTimer10C = lbl_806D26F4;
        }
        return 2;
    }
    desc = (ItemEffectDesc *)ItemEffect_GenericHandler_rodata_802EBF0C;
    for (n = 0; n < 0x3a; n++) {
        if ((unsigned char)(desc->itemId == itemId) == 1) {
            if (ItemStateGuard_IsActive(self->owner->stateBlock->guard) == 1 ||
                self->run14 > 0) {
                return 2;
            }
            return ItemEffect_OnHit(self, desc, itemId, itemObj, arg4);
        }
        desc++;
    }
    return 1;
}

/* GC/2.6 (TU setting) hoists the desc->laneIdx load into the prologue. */
int ItemEffect_OnHit(ItemEffectTable *self, const ItemEffectDesc *desc, int itemId, void *itemObj, int arg4) { /* 0x800502F0 size:0x120 */
    KartItemOpsView *owner;
    void *effectState;
    void *mediaReq;
    int id;
    ItemEffectLane *lane;
    mediaReq = self->mediaReq;
    lane = &self->lanes[desc->laneIdx];
    effectState = self->effectState;
    owner = self->owner;
    id = lane->itemId;
    if (id >= 0) {
        TornadoEffect_ApplyItemVisual_Primary(owner->effectObj, id);
        KartItemAudio_StopSEByItemId(owner->soundCtrl, id);
        ItemEffectBus_ApplyItemEventClear(owner->ownerDriver->itemBus, id);
        EffectState_ReleaseAndClear(effectState);
        MediaBoard_SendAndCheck(mediaReq);
        ShadowBillboard_SetField0xA4(owner->billboard, lbl_806D26EC);
        lane->itemId = -1;
        lane->itemKind = -1;
        lane->state8 = 0;
        lane->stateC = 0;
        lane->state10 = 0;
        lane->blend = lbl_806D26FC;
    }
    self->intensity10 *= lbl_806D26E4;
    ItemEffect_Dispatch(lane, self->owner, self->laneKindC, self->effectState, self->mediaReq, desc, itemId, itemObj, arg4, self->intensity10);
    if (self->run14 < desc->priorityC) {
        self->run14 = desc->priorityC;
    }
    self->run18 = itemId;
    return 0;
}


void ItemEffect_Dispatch(ItemEffectLane *lane_, KartItemOpsView *owner, unsigned char kind, void *effectState, void *mediaReq, const ItemEffectDesc *desc, int itemId, void *itemObj, int arg4, float intensity) { /* 0x80050410 size:0x53C */
    ItemEffectLaneRun *lane = (ItemEffectLaneRun *)lane_;

    lane->itemId = itemId;
    lane->itemObj = itemObj;
    lane->desc = desc;
    if (arg4 < 0) {
        lane->timer = lane->desc->duration10;
    } else {
        lane->timer = arg4;
    }
    if (lane->desc->kind14 == 1) {
        if (lane->itemObj != 0) {
            ItemObjectPosView *o = (ItemObjectPosView *)lane->itemObj;
            float mtx[16];
            float d[3];
            float dir[3];
            float *t = owner->movement->transform;
            int i;
            for (i = 0; i < 16; i++) mtx[i] = t[i];
            {
                float *q = mtx;
                float *pd = d;
                float *pr = dir;
                {
                    float dy = o->posY - q[13];
                    float dx = o->posX - q[12];
                    float dz = o->posZ - q[14];
                    pd[0] = dx; pd[1] = dy; pd[2] = dz;
                }
                pr[0] = q[0]; pr[1] = q[1]; pr[2] = q[2];
                {
                    float t0 = pd[0] * pr[0];
                    float t1 = pd[1] * pr[1];
                    float sum = t0 + t1;
                    float t2 = pd[2] * pr[2];
                    if (t2 + sum < lbl_806D26EC) {
                        lane->blend = lbl_806D26E4;
                    } else {
                        lane->blend = lbl_806D26FC;
                    }
                }
            }
        } else {
            lane->blend = intensity;
        }
        if (lane->blend > lbl_806D26EC) {
            lane->mode = 1;
        } else {
            lane->mode = 2;
        }
    } else {
        lane->mode = 0;
        lane->blend = lbl_806D26FC;
    }

    if (lane->desc->strPcbKind8 == 1) {
        KartMovementSpeedView *mov;
        float sp;

        if (owner->strPcbGate20 != 0) {
            StrPcb_SetTimer3034_38(StrPcb_GetInstance(), 0xc, 2, lbl_806D26E4);
        }
        mov = owner->movement;
        mov->velX = mov->velX * lbl_806D2718;
        mov->velY = mov->velY * lbl_806D2718;
        mov->velZ = mov->velZ * lbl_806D2718;
        {
            float ref;
            sp = lbl_806D2718 * mov->speed;
            ref = mov->table[mov->tableIdx].refSpeed;
            if (sp > ref) sp = ref;
            mov->speed = sp;
        }
        if (owner->aiTimerD0 <= 0) {
            KartMovement_PitchUpAndLift(owner->movement, lbl_806D26EC, lbl_806D26EC, lbl_806D26EC);
            owner->aiTimerD0 = 0x2d;
        }
    } else {
        if (owner->aiTimerD0 <= 0) {
            owner->aiTimerD0 = 0x2d;
        }
    }

    if (lane->timer >= 0 && lane->itemId >= 0) {
        const ItemEffectDesc *d2;
        float blendv;
        int steer;

        d2 = lane->desc;
        blendv = lane->blend;
        steer = d2->steerKind18;
        if (steer != 0 && kind != 0) {
            float sc20 = d2->steerScale20;
            float prod = sc20 * blendv;
            switch (steer) {
            case 1:
                EffectSteering_InitForLock(effectState, d2->steerParam1c, prod);
                break;
            case 2:
                EffectSteering_InitForVibrate(effectState, d2->steerParam1c, prod, d2->steerParam24);
                break;
            case 3:
                EffectSteering_InitForVibrate_Sub(effectState, d2->steerParam1c, prod);
                break;
            case 4:
                EffectSteering_InitForViscosity_Uniform(effectState, d2->steerParam1c, prod, d2->steerParam24);
                break;
            case 5:
                EffectSteering_InitForViscosity(effectState, d2->steerParam1c, prod, d2->steerParam24, d2->steerParam28, d2->steerParam2c, d2->steerParam30);
                break;
            case 6:
                EffectSteering_InitForSplit(effectState, (int)sc20, d2->steerParam1c);
                break;
            case 7:
                EffectSteering_InitForShake(effectState, d2->steerParam1c, prod, d2->steerParam24, d2->steerParam28);
                break;
            case 8:
                EffectSteering_InitForScale(effectState, d2->steerParam1c, sc20);
                break;
            case 9:
                EffectSteering_InitForDelay(effectState, (int)sc20, d2->steerParam1c);
                break;
            }
        }
        d2 = lane->desc;
        if (d2->speedKind34 != 0) {
            switch (d2->speedKind34) {
            case 1:
                EffectSpeed_ApplySpeedScale(mediaReq, d2->speedParam38, d2->speedParam3c);
                break;
            case 2:
                InterpolationStep(mediaReq, d2->speedParam38, d2->speedParam3c);
                break;
            }
        }
        {
            const ItemEffectDesc *d4 = lane->desc;
            int camk = d4->camKind40;
            if (camk != 0 && kind != 0) {
                float f44 = d4->camParam44;
                switch (camk) {
                case 3:
                    ShadowBillboard_TriggerSpinFlash(owner->billboard);
                    TornadoEffect_SetColorY(owner->effectObj, lbl_806D2700);
                    break;
                case 1: {
                    void *cam;
                    if ((cam = (void *)g_screenEffect) == 0) {
                        cam = 0;
                    }
                    CameraEffect_Apply(cam, f44, 1);
                    break;
                }
                case 2: {
                    void *cam;
                    if ((cam = (void *)g_screenEffect) == 0) {
                        cam = 0;
                    }
                    CameraEffect_Apply(cam, f44, 3);
                    break;
                }
                }
            }
        }
        {
            const ItemEffectDesc *d5 = lane->desc;
            void *io = lane->itemObj;
            ItemEffectApplyFn fnp = d5->onApply50;
            if (fnp != 0) {
                fnp(d5, owner, effectState, mediaReq, io, kind, 1);
            }
        }
    }
    {
        const ItemEffectDesc *d6 = lane->desc;
        void *io2 = lane->itemObj;
        if (d6->impactKind48 != 0 && io2 != 0) {
            switch (d6->impactKind48) {
            case 1: {
                KartMovementSpeedView *mv2 = owner->movement;
                mv2->velX = lbl_806D26EC;
                mv2->velY = lbl_806D26EC;
                mv2->velZ = lbl_806D26EC;
                mv2->impact194 = lbl_806D26EC;
                mv2->impact198 = lbl_806D26EC;
                mv2->impact19c = lbl_806D26EC;
                mv2->impact1ac = lbl_806D26EC;
                mv2->impact1b0 = lbl_806D26EC;
                mv2->impact1b4 = lbl_806D26EC;
                KartItem_ApplyImpactImpulseAndRumble(owner, 1, ((ItemObjectPosView *)io2)->posX, ((ItemObjectPosView *)io2)->posY, ((ItemObjectPosView *)io2)->posZ);
                break;
            }
            }
        }
    }
}

void KartItem_TickActiveEffectsTwoLane(ItemEffectTable *self) { /* 0x8005094C size:0x3A4 */
    KartItemOpsView *own2;
    KartItemOpsView *own;
    void *est2;
    void *est;
    void *mreq2;
    void *mreq;
    unsigned char kc;
    ItemLaneRunCursor *cursor;
    int id;
    ItemLaneRunCursor *other;
    unsigned int expired;
    unsigned int i;

    if (self->run14 > 0) {
        self->run14 = self->run14 - 1;
    }
    KartItem_TickStatusEffectsByFlag(self);
    cursor = (ItemLaneRunCursor *)self;
    expired = 0;
    for (i = 0; i < 2; i++) {
        int state;

        if (cursor->itemId < 0) {
            state = 0;
        } else if (cursor->timer > 0 && (cursor->timer = cursor->timer - 1, cursor->timer <= 0)) {
            state = 2;
        } else {
            state = 1;
        }
        if (state != 1) {
            expired += 1;
        }
        if (state == 2) {
            id = cursor->itemId;
            mreq = self->mediaReq;
            est = self->effectState;
            own = self->owner;
            if (id >= 0) {
                TornadoEffect_ApplyItemVisual_Primary(own->effectObj, id);
                KartItemAudio_StopSEByItemId(own->soundCtrl, id);
                ItemEffectBus_ApplyItemEventClear(own->ownerDriver->itemBus, id);
                EffectState_ReleaseAndClear(est);
                MediaBoard_SendAndCheck(mreq);
                ShadowBillboard_SetField0xA4(own->billboard, lbl_806D26EC);
                cursor->itemId = -1;
                cursor->timer = -1;
                cursor->desc = 0;
                cursor->itemObj = 0;
                cursor->mode = 0;
                cursor->blend = lbl_806D26FC;
            }
            {
                int n = i - 1;
                if (n >= 0) {
                    kc = self->laneKindC;
                    mreq2 = self->mediaReq;
                    est2 = self->effectState;
                    other = (ItemLaneRunCursor *)((char *)self + n * 0x18);
                    own2 = self->owner;
                    if (other->itemId >= 0) {
                        if (other->timer >= 0 && other->itemId >= 0) {
                            const ItemEffectDesc *d2;
                            float blendv;
                            int steer;

                            d2 = other->desc;
                            blendv = other->blend;
                            steer = d2->steerKind18;
                            if (steer != 0 && kc != 0) {
                                float sc20 = d2->steerScale20;
                                float prod = sc20 * blendv;
                                switch (steer) {
                                case 1:
                                    EffectSteering_InitForLock(est2, d2->steerParam1c, prod);
                                    break;
                                case 2:
                                    EffectSteering_InitForVibrate(est2, d2->steerParam1c, prod, d2->steerParam24);
                                    break;
                                case 3:
                                    EffectSteering_InitForVibrate_Sub(est2, d2->steerParam1c, prod);
                                    break;
                                case 4:
                                    EffectSteering_InitForViscosity_Uniform(est2, d2->steerParam1c, prod, d2->steerParam24);
                                    break;
                                case 5:
                                    EffectSteering_InitForViscosity(est2, d2->steerParam1c, prod, d2->steerParam24, d2->steerParam28, d2->steerParam2c, d2->steerParam30);
                                    break;
                                case 6:
                                    EffectSteering_InitForSplit(est2, (int)sc20, d2->steerParam1c);
                                    break;
                                case 7:
                                    EffectSteering_InitForShake(est2, d2->steerParam1c, prod, d2->steerParam24, d2->steerParam28);
                                    break;
                                case 8:
                                    EffectSteering_InitForScale(est2, d2->steerParam1c, sc20);
                                    break;
                                case 9:
                                    EffectSteering_InitForDelay(est2, (int)sc20, d2->steerParam1c);
                                    break;
                                }
                            }
                            d2 = other->desc;
                            if (d2->speedKind34 != 0) {
                                switch (d2->speedKind34) {
                                case 1:
                                    EffectSpeed_ApplySpeedScale(mreq2, d2->speedParam38, d2->speedParam3c);
                                    break;
                                case 2:
                                    InterpolationStep(mreq2, d2->speedParam38, d2->speedParam3c);
                                    break;
                                }
                            }
                            {
                                const ItemEffectDesc *d4 = other->desc;
                                int camk = d4->camKind40;
                                if (camk != 0 && kc != 0) {
                                    float f44 = d4->camParam44;
                                    switch (camk) {
                                    case 3:
                                        ShadowBillboard_TriggerSpinFlash(own2->billboard);
                                        TornadoEffect_SetColorY(own2->effectObj, lbl_806D2700);
                                        break;
                                    case 1: {
                                        void *cam;
                                        if ((cam = (void *)g_screenEffect) == 0) {
                                            cam = 0;
                                        }
                                        CameraEffect_Apply(cam, f44, 1);
                                        break;
                                    }
                                    case 2: {
                                        void *cam;
                                        if ((cam = (void *)g_screenEffect) == 0) {
                                            cam = 0;
                                        }
                                        CameraEffect_Apply(cam, f44, 3);
                                        break;
                                    }
                                    }
                                }
                            }
                            {
                                const ItemEffectDesc *d5 = other->desc;
                                void *io = other->itemObj;
                                ItemEffectApplyFn fnp = d5->onApply50;
                                if (fnp != 0) {
                                    fnp(d5, own2, est2, mreq2, io, kc, 0);
                                }
                            }
                        }
                        TornadoEffect_ApplyItemVisual_Secondary(own2->effectObj, other->itemId, 1);
                    }
                }
            }
        }
        cursor = (ItemLaneRunCursor *)((char *)cursor + 0x18);
    }
    if (expired == 2) {
        self->run18 = -1;
    }
}

static inline unsigned char KartItem_PlayLandingBoostSE(KartItemOpsView *owner) {
    void *stats;

    if (!KartMovement_TryJump(owner->movement, 1.0f)) {
        return 0;
    }
    stats = SINGLETON_INSTANCE(g_rankLog);
    if (stats) {
        TitleStats_IncTotalRaces(stats, owner->raceScore10);
    }
    SoundObj_PlaySE_Direct(owner->soundCtrl, 0x56);
    return 1;
}

void KartItem_TickStatusEffectsByFlag(ItemEffectTable *self) { /* 0x80050CF0 size:0x410 */
    ItemBusFlagsView *bus;
    void *fx;
    unsigned char hit;
    float s;
    float c;

    bus = self->owner->ownerDriver->itemBus;
    fx = self->owner->effectObj;
    {
        unsigned long long fl = bus->flags;
        if (Flags_Test(fl, 0x200000ULL) == 1 && Flags_Test(fl, 0x4000000000000000ULL) == 1) {
            if (ItemEffect_SelectAndDispatch_Wrap(self, 0x118, 0, -1) == 0) {
                TornadoEffect_ApplyItemVisual_Secondary(fx, 0x118, 1);
            }
        }
    }
    if (ItemBus_TestFlags(bus, 0x8ULL) == 1) {
        hit = 1;
        self->run1c++;
        if (self->run1c > 20) {
            self->run1c = 0;
            if (HSD_Randf() < 0.5f) {
                hit = 0;
            }
            if (hit == 1) {
                TornadoEffect_TriggerWheelScaleAnim(fx, 1.5f);
                EffectSteering_InputViscosity_SetFieldC(self->effectState, 1.0f);
            } else {
                TornadoEffect_TriggerWheelScaleAnim(fx, 0.5f);
                EffectSteering_InputViscosity_SetFieldC(self->effectState, 0.0f);
            }
        }
    }
    if (ItemBus_TestFlags(bus, 0x100000000000ULL) == 1) {
        self->runBlend20 += 0.008333334f;
        if (self->runBlend20 > 1.0f) {
            self->runBlend20 -= 1.0f;
        }
        s = sin(3.1415927f * self->runBlend20);
        c = 1.0f - s;
        ShadowBillboard_SetField0xA4(self->owner->billboard, 4.0f - 4.0f * c);
        c = 1.1f * c + 0.1f;
        s = 1.1f * s + 0.1f;
        TornadoEffect_SetColorRGBLerp(fx, 1, s, c, 1.0f);
    }
    if (ItemBus_TestFlags(bus, 0x2000000000000ULL) == 1) {
        self->runBlend24 += 0.016666668f;
        if (self->runBlend24 > 0.5f) {
            if (KartItem_PlayLandingBoostSE(self->owner) == 1) {
                self->runBlend24 = 0.0f;
            }
        }
    }
    if (ItemBus_TestFlags(bus, 0x2000000000000000ULL) == 1) {
        if (!EffectState_HasContent(self->effectState)) {
            self->intensity10 *= -1.0f;
            EffectSteering_InitForVibrate(self->effectState, 1.0f, 0.8f * self->intensity10, 0.05f);
        }
    }
    if (ItemBus_TestFlags(bus, 0x1000000000000000ULL) == 1) {
        if (self->laneKindC == 1) {
            CameraEffect_Apply(SINGLETON_INSTANCE(g_screenEffect), 1.0f, 1);
        }
    }
}

int ItemEffectDesc_OnApply_BoostLandingSE(const ItemEffectDesc *desc, KartItemOpsView *owner, void *effectState, void *mediaReq, void *itemObj, unsigned char kind, unsigned char isPrimary) { /* 0x80051100 size:0x84 */
    if (isPrimary == 1) {
        if (KartMovement_TryJump(owner->movement, lbl_806D26FC) != 0) {
            void *stats;

            if ((stats = g_rankLog) == 0) {
                stats = 0;
            }
            if (stats != 0) {
                TitleStats_IncTotalRaces(stats, owner->raceScore10);
            }
            SoundObj_PlaySE_Direct(owner->soundCtrl, 0x56);
        }
    }
    return desc->itemId;
}

int ItemEffectDesc_OnApply_FreezeKartOrSlowdown(const ItemEffectDesc *desc, KartItemOpsView *owner, void *effectState, void *mediaReq, void *itemObj, unsigned char kind, unsigned char isPrimary) { /* 0x80051184 size:0xD8 */
    if (isPrimary == 0) {
        return desc->itemId;
    }
    if ((unsigned char)ItemObject_GetByteAt0xEC(itemObj, 0) == 0) {
        TornadoEffect_SetColorY(owner->effectObj, lbl_806D27EC);
        EffectSpeed_ApplySpeedScale(mediaReq, lbl_806D26E8, lbl_806D2738);
    } else {
        KartMovementSpeedView *mov;

        mov = owner->movement;
        mov->velX = lbl_806D26EC;
        mov->velY = lbl_806D26EC;
        mov->velZ = lbl_806D26EC;
        mov->impact194 = lbl_806D26EC;
        mov->impact198 = lbl_806D26EC;
        mov->impact19c = lbl_806D26EC;
        mov->impact1ac = lbl_806D26EC;
        mov->impact1b0 = lbl_806D26EC;
        mov->impact1b4 = lbl_806D26EC;
        KartItem_ApplyImpactImpulseAndRumble(owner, 1, ((ItemObjectPosView *)itemObj)->posX, ((ItemObjectPosView *)itemObj)->posY, ((ItemObjectPosView *)itemObj)->posZ);
    }
    return desc->itemId;
}

int ItemEffectDesc_OnApply_MushroomBoost(const ItemEffectDesc *desc, KartItemOpsView *owner, void *effectState, void *mediaReq, void *itemObj, unsigned char kind, unsigned char isPrimary) { /* 0x8005125C size:0x88 */
    if (isPrimary == 0) {
        return desc->itemId;
    }
    if (ItemStateGuard_IsActive(owner->stateBlock->guard) != 1) {
        SoundObj_PlaySE(owner->soundCtrl, 5);
        SoundObj_PlaySE_Direct(owner->soundCtrl, 0x55);
        SpeedBoost_Apply(owner->boostObj, 5, lbl_806D26F0);
        owner->driftFlagDC = 1;
        owner->driftTimer10C = lbl_806D26F4;
    }
    /* target falls off without a return value on this path (r3 garbage) */
}

int ItemEffect_TryStartByCategory_Wrap(ItemStateBlock *self, int itemId, void *arg) { /* 0x800512E4 size:0x20 */
    return ItemEffect_TryStartByCategory(self, itemId, arg);
}

/* The category tables are file-local .rodata (see the definitions near the
 * top), so the table walk is addressed off the section anchor
 * (addi r0,r31,K; add; lwz 4/8). The boss-grab branch is an inline: inlining
 * it makes MWCC give the idx<<4 offset r29 and the billboard r27. */
#pragma exceptions off
static inline void TryStartBossGrab(ItemStateBlock *self, void *arg, int idx) {
    void *bb2;
    Vec3 vg;
    ItemEffect_BossGrab(self->guard, self->owner->movement->transform, arg, lbl_802ED93C[idx].valA);
    bb2 = self->owner->billboard;
    ShadowBillboard_SetField0x6CAndComputeAxis(bb2, 4);
    {
        KartMovementSpeedView *m3 = self->owner->movement;
        float gz, gy, gx;
        gz = m3->transform[14];
        gy = m3->transform[13];
        gx = m3->transform[12];
        vg.x = gx;
        vg.y = gy;
        vg.z = gz;
    }
    ShadowBillboard_SetVec3At0x70(bb2, &vg);
    if (self->owner->strPcbGate20 != 0) {
        StrPcb_SetTimer3034_38(StrPcb_GetInstance(), 0xc, 2, lbl_806D26E4);
    }
    {
        KartMovementSpeedView *m4 = self->owner->movement;
        m4->velX = lbl_806D26EC;
        m4->velY = lbl_806D26EC;
        m4->velZ = lbl_806D26EC;
        m4->impact194 = lbl_806D26EC;
        m4->impact198 = lbl_806D26EC;
        m4->impact19c = lbl_806D26EC;
        m4->impact1ac = lbl_806D26EC;
        m4->impact1b0 = lbl_806D26EC;
        m4->impact1b4 = lbl_806D26EC;
    }
    self->activeId = lbl_802ED93C[idx].valB;
    self->activeFlag = lbl_802ED93C[idx].valC;
}
int ItemEffect_TryStartByCategory(ItemStateBlock *self, int itemId, void *arg) { /* 0x80051304 size:0x344 */
    int idx;
    Vec3 vt; /* sp+0x14, tornado branch */

    idx = ItemTable_FindEntryByIdStride20((ItemCatEntry20 *)ItemEffect_Projectile_rodata_802ED5B4, 0x1a, itemId);
    if (idx >= 0) {
        if (self->curItemId >= 0) {
            return 2;
        }
        if (itemId == 0x44 || itemId == 0x43) {
            int st = ((DriverStateView *)self->owner->ownerDriver)->state1f8;
            if (st == 0 || st == 1) {
                return 2;
            }
        }
        self->curItemId = itemId;
        ItemEffect_Projectile(self, idx, arg);
        return 0;
    }
    idx = ItemTable_FindEntryByIdStride24((ItemCatEntry24 *)ItemEffect_Trap_rodata_802ED7BC, 0xb, itemId);
    if (idx >= 0) {
        if (self->curItemId >= 0) {
            return 2;
        }
        self->curItemId = itemId;
        ItemEffect_Trap(self, idx, arg);
        return 0;
    }
    idx = ItemTable_FindEntryByIdStride12_v2((ItemCatEntry12 *)ItemEffect_Explosion_rodata_802ED8C4, 0x9, itemId);
    if (idx >= 0) {
        if (self->curItemId >= 0) {
            return 2;
        }
        self->curItemId = itemId;
        ItemEffect_Explosion(self, idx, arg);
        return 0;
    }
    idx = ItemTable_FindEntryByIdStride12_v1((ItemCatEntry12 *)lbl_802ED930, 0x1, itemId);
    if (idx >= 0) {
        void *bb;

        if (self->curItemId >= 0) {
            return 2;
        }
        self->curItemId = itemId;
        ItemEffect_TornadoLift(self->guard, self->owner->movement->transform);
        if (self->owner->strPcbGate20 != 0) {
            StrPcb_SetTimer3034_38(StrPcb_GetInstance(), 0xc, 2, lbl_806D26E4);
        }
        {
            KartMovementSpeedView *m = self->owner->movement;
            m->velX = lbl_806D26EC;
            m->velY = lbl_806D26EC;
            m->velZ = lbl_806D26EC;
            m->impact194 = lbl_806D26EC;
            m->impact198 = lbl_806D26EC;
            m->impact19c = lbl_806D26EC;
            m->impact1ac = lbl_806D26EC;
            m->impact1b0 = lbl_806D26EC;
            m->impact1b4 = lbl_806D26EC;
        }
        bb = self->owner->billboard;
        ShadowBillboard_SetField0x6CAndComputeAxis(bb, 2);
        {
            KartMovementSpeedView *m2 = self->owner->movement;
            float fx, fy, fz;
            fz = m2->transform[14];
            fy = m2->transform[13];
            fx = m2->transform[12];
            vt.x = fx;
            vt.y = fy;
            vt.z = fz;
        }
        ShadowBillboard_SetVec3At0x70(bb, &vt);
        self->activeId = lbl_802ED930[idx].valA;
        self->activeFlag = lbl_802ED930[idx].valB;
        return 0;
    }
    idx = ItemTable_FindEntryByIdStride16((ItemCatEntry16 *)lbl_802ED93C, 0x1, itemId);
    if (idx >= 0) {
        if (self->curItemId >= 0) {
            return 2;
        }
        self->curItemId = itemId;
        TryStartBossGrab(self, arg, idx);
        return 0;
    }
    return 1;
}

/* MSL-style inline sqrtf (frsqrte + 3 NR steps, volatile store-reload);
 * consts referenced via lbl externs so no local rodata is emitted. */
static inline float ItemEffect_sqrtf(float x) {
    volatile float y;
    if (x > lbl_806D26EC) {
        double guess = __frsqrte(x);
        guess = lbl_806D2720 * guess * (lbl_806D2728 - x * (guess * guess));
        guess = lbl_806D2720 * guess * (lbl_806D2728 - x * (guess * guess));
        guess = lbl_806D2720 * guess * (lbl_806D2728 - x * (guess * guess));
        y = (float)(x * guess);
        return y;
    }
    return x;
}

/* const arg: GC/2.6 then hoists the velocity loads into the prologue. */
void ItemEffect_Explosion(ItemStateBlock *self, int idx, const void *arg) { /* 0x80051648 size:0x1EC */
    const ItemObjectPosView *obj = (const ItemObjectPosView *)arg;
    Vec3 a; /* sp+0x24 */
    Vec3 d; /* sp+0x18 */
    Vec3 p; /* sp+0xc */
    void *bb;
    float vx, mag, vy, vz;

    a.y = lbl_806D271C;
    a.x = lbl_806D26EC;
    a.z = lbl_806D26EC;
    vx = obj->velX;
    vy = obj->velY;
    vz = obj->velZ;
    d.x = vx;
    d.y = vy;
    d.z = vz;
    mag = ItemEffect_sqrtf(d.z * d.z + (d.x * d.x + d.y * d.y));
    if (mag <= lbl_806D26EC) {
        d.x = d.y = d.z = lbl_806D26EC;
    } else {
        float inv = lbl_806D26FC / mag;
        d.x = d.x * inv;
        d.y = d.y * inv;
        d.z = d.z * inv;
    }
    ItemStateSlotC_TryArm(self->guard, &a, &d, self->owner->movement->transform);
    if (self->owner->strPcbGate20 != 0) {
        StrPcb_SetTimer3034_38(StrPcb_GetInstance(), 0xc, 2, lbl_806D26E4);
    }
    {
        KartMovementSpeedView *m = self->owner->movement;
        m->velX = lbl_806D26EC;
        m->velY = lbl_806D26EC;
        m->velZ = lbl_806D26EC;
        m->impact194 = lbl_806D26EC;
        m->impact198 = lbl_806D26EC;
        m->impact19c = lbl_806D26EC;
        m->impact1ac = lbl_806D26EC;
        m->impact1b0 = lbl_806D26EC;
        m->impact1b4 = lbl_806D26EC;
    }
    bb = self->owner->billboard;
    ShadowBillboard_SetField0x6CAndComputeAxis(bb, 3);
    {
        KartMovementSpeedView *m2 = self->owner->movement;
        float fx, fy, fz;
        fz = m2->transform[14];
        fy = m2->transform[13];
        fx = m2->transform[12];
        p.x = fx;
        p.y = fy;
        p.z = fz;
    }
    ShadowBillboard_SetVec3At0x70(bb, &p);
    *(IdFlagPair *)&self->activeId = *(const IdFlagPair *)&ItemEffect_Explosion_rodata_802ED8C4[idx].valA;
}

/* ItemEffect_Trap / ItemEffect_Projectile: matched 2026-11-10, see regalloc_patterns §83
 * (literal 1/60, multiplier through Proj_scale, id/flag pair copied as a struct). */
static inline void Proj_scale(float *v, float k) { v[0] = v[0] * k; v[1] = v[1] * k; v[2] = v[2] * k; }
void ItemEffect_Trap(ItemStateBlock *self, int idx, void *arg) { /* 0x80051834 size:0x23C */
    float scale = lbl_806D26FC;
    int i;
    if (arg != 0) {
        ItemObjectPosView *o = (ItemObjectPosView *)arg;
        float mtx[16];
        float d[3];
        float dir[3];
        float *t = self->owner->movement->transform;
        for (i = 0; i < 16; i++) mtx[i] = t[i];
        {
            float *q = mtx;
            float *pd = d;
            float *pr = dir;
            {
                float dy = o->posY - q[13];
                float dx = o->posX - q[12];
                float dz = o->posZ - q[14];
                pd[0] = dx; pd[1] = dy; pd[2] = dz;
            }
            pr[0] = q[0]; pr[1] = q[1]; pr[2] = q[2];
            {
                float t0 = pr[0] * pd[0];
                float t1 = pr[1] * pd[1];
                float sum = t0 + t1;
                float t2 = pr[2] * pd[2];
                if (t2 + sum < lbl_806D26EC) scale = lbl_806D26E4;
            }
        }
        scale *= ItemEffect_Trap_rodata_802ED7BC[idx].scaleB;
    }
    {
        KartMovementSpeedView *mv = self->owner->movement;
        float v[3];
        float w[3];
        float *vel = &mv->velX;
        { float vx, vy, vz;
          vz = vel[2]; vx = vel[0]; vy = vel[1];
          w[0] = vx; w[1] = vy; w[2] = vz; }
        { float *q = w; v[0] = q[0]; v[1] = q[1]; v[2] = q[2]; }
        {
            float *p = v;
            Proj_scale(v, 1.0f / 60.0f);
        }
        {
            float *p = v;
            Proj_scale(v, ItemEffect_Trap_rodata_802ED7BC[idx].scaleA);
        }
        /* the declared sixth float (k) is not set up by this caller: f3 holds a leftover product */
        ((void (*)(void *, float *, int, float, float))ItemEffectDamp_TryArm)(self->guard, v, ItemEffect_Trap_rodata_802ED7BC[idx].mode, mv->accel1c8, scale);
    }
    {
        typedef struct { int a, b; } TrapPair;
        self->owner->ownerDriver->itemBus->timer28 = scale;
        *(TrapPair *)&self->activeId = *(const TrapPair *)&ItemEffect_Trap_rodata_802ED7BC[idx].valC;
    }
}

void ItemEffect_Projectile(ItemStateBlock *self, int idx, void *arg) { /* 0x80051A70 size:0x248 */
    const ItemObjectPosView *obj = (const ItemObjectPosView *)arg;
    float mag2;
    float mag;
    struct { float x, y, z, pad; } d;
    float w2[3];
    float w[3];
    float vx;
    float vy;
    KartMovementSpeedView *mv;
    float vz;
    float s;

    vy = obj->velY;
    vx = obj->velX;
    vz = obj->velZ;
    d.x = vx;
    d.y = vy;
    d.z = vz;
    vx = d.z * d.z + (d.x * d.x + d.y * d.y); mag = ItemEffect_sqrtf(vx);
    {
        float *dp = &d.x;
        if (mag <= lbl_806D26EC) {
            dp[0] = dp[1] = dp[2] = lbl_806D26EC;
        } else {
            float inv = lbl_806D26FC / mag;
            dp[0] = dp[0] * inv;
            dp[1] = dp[1] * inv;
            dp[2] = dp[2] * inv;
        }
    }
    mv = self->owner->movement;
    {
        float *vel = &mv->velX;
        float *p;
        /* fakematch (hand): the natural code is C++ `Vec3 v = mv->velocity; float len = v.length();`
         * (two Vec3 objects with destructors, see extab). The TU builds as C, so the copies are
         * spelled out; the three loads reuse s/vy/vx and the sum reuses vz so that the sum is
         * coloured after the y and z values (target f7), and 1/60 is a literal, not the extern,
         * so its load is a backend temp coloured before the products. */
        s = vel[0]; vy = vel[1]; vx = vel[2]; w[0] = s; w[1] = vy; w[2] = vx;
        { float *q = w; w2[0] = q[0]; w2[1] = q[1]; w2[2] = q[2]; }
        p = w2;
        vz = p[2] * p[2] + (p[0] * p[0] + p[1] * p[1]); mag2 = ItemEffect_sqrtf(vz);
    }
    d.x = d.x * mag2;
    d.y = d.y * mag2;
    d.z = d.z * mag2;
    Proj_scale(&d.x, 1.0f / 60.0f);
    Proj_scale(&d.x, ItemEffect_Projectile_rodata_802ED5B4[idx].scaleA);
    ItemEffectImpact_TryArm(self->guard, &d.x, self->owner->movement->transform, ItemEffect_Projectile_rodata_802ED5B4[idx].mode8);
    {
        typedef struct { int a, b; } ProjPair;
        *(ProjPair *)&self->activeId = *(const ProjPair *)&ItemEffect_Projectile_rodata_802ED5B4[idx].valC;
    }
}

int ItemTable_FindEntryByIdStride16(ItemCatEntry16 *tbl, int count, int itemId) { /* 0x80051CB8 size:0x38 */
    int i;
    for (i = 0; i < count; i++) {
        if (tbl->id == itemId) {
            return i;
        }
        tbl++;
    }
    return -1;
}

int ItemTable_FindEntryByIdStride12_v1(ItemCatEntry12 *tbl, int count, int itemId) { /* 0x80051CF0 size:0x38 */
    int i;
    for (i = 0; i < count; i++) {
        if (tbl->id == itemId) {
            return i;
        }
        tbl++;
    }
    return -1;
}

int ItemTable_FindEntryByIdStride12_v2(ItemCatEntry12 *tbl, int count, int itemId) { /* 0x80051D28 size:0x38 */
    int i;
    for (i = 0; i < count; i++) {
        if (tbl->id == itemId) {
            return i;
        }
        tbl++;
    }
    return -1;
}

int ItemTable_FindEntryByIdStride24(ItemCatEntry24 *tbl, int count, int itemId) { /* 0x80051D60 size:0x38 */
    int i;
    for (i = 0; i < count; i++) {
        if (tbl->id == itemId) {
            return i;
        }
        tbl++;
    }
    return -1;
}

int ItemTable_FindEntryByIdStride20(ItemCatEntry20 *tbl, int count, int itemId) { /* 0x80051D98 size:0x38 */
    int i;
    for (i = 0; i < count; i++) {
        if (tbl->id == itemId) {
            return i;
        }
        tbl++;
    }
    return -1;
}

void CarObject_GetField304Vec3(Vec3 *out, CarObjAux304View *car) { /* 0x80051DD0 size:0x1C */
    *out = car->vec304;
}

/* Matched 2026-11-10 (regalloc_patterns 90). Levers: the four start vectors are separate
 * .rodata objects addressed from the pooled base (an out-of-bounds view of lbl_802EBA18
 * changes the 12-byte copies), the collide callback is a real virtual call, the index
 * of the outer loop reaches the bitset calls as int so no shared (unsigned long)i temp
 * is coalesced with it, and &bs is written at each use instead of a pointer local. */
C_REGION_END
#pragma cplusplus on
struct SweepKartBase {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38();
    virtual void OnKartCollide(void *other);
};
void CarObjectManager_RunKartKartCollisionSweep(CarObjectManager *self) {
    CollProbe objA;
    CollProbe objB;
    float mtxA[12];
    float mtxB[12];
    Bitset bs;
    float scrA[4];
    Vec3 halfA;
    Vec3 centerA;
    float scrB[4];
    Vec3 halfB;
    Vec3 centerB;
    BitsetRef ref1;
    BitsetRef ref2;
    BitsetRef ref3;
    BitsetRef ref4;
    BitsetRef ref5;
    unsigned char flagFalse;
    StlListNode *na;
    StlListNode *nb;
    StlListNode *sent;
    int i;
    int j;
    float *mt;
    int k;
    Bitset *bp;
    unsigned long n;                /* count temp for Bitset_Init */

    self->frame = self->frame + 1;
    if (self->frame < g_carObjectCount) {
        return;
    }
    self->frame = 0;
    flagFalse = 0;
    n = self->list.count;
    bs.cap = 0;
    bs.size = 0;
    bs.data = 0;
    Bitset_Init(&bs, n, &flagFalse);
    bp = &bs;
    for (k = 0; k < self->list.count; k++) {
        unsigned long uk = k;
        ref1.b = bp;
        ref1.i = uk;
        Bitset_SetBit(bp, uk, 0);
    }
    {
    na = self->list.tail;
    sent = (StlListNode *)&self->list.head;
        i = 0;
    while (na != sent) {
        ref2.b = &bs;
        *(volatile int *)&ref2.i = i;
        nb = self->list.tail;
        if (!((unsigned char (*)(Bitset *, int))Bitset_TestBit)(&bs, i)) {
            j = 0;
            __ct__15CollisionObjectFii(&objA, -1, 0);
            mt = (float *)((char *)na->obj->body28 + 0x58);
            Mtx4x4_TransposeTo4x3(mt, mtxA);
            HSD_MtxGetRotation(mtxA, scrA);
            halfA = lbl_802EBE34;
            halfA.x = lbl_806D27AC * scrA[0];
            halfA.y = lbl_806D27AC * scrA[1];
            halfA.z = lbl_806D27AC * scrA[2];
            centerA = lbl_802EBE40;
            centerA.x = mt[12];
            centerA.y = mt[13];
            centerA.z = mt[14];
            CollisionObject_SetBox(&objA, &centerA, &halfA, lbl_806D2704, lbl_806D27B0, lbl_806D2714);
            while (nb != sent) {
                if (i != j) {
                    ref3.i = j;
                    ref3.b = &bs;
                    if (!Bitset_TestBit(&bs, j)) {
                        __ct__15CollisionObjectFii(&objB, -1, 0);
                        mt = (float *)((char *)nb->obj->body28 + 0x58);
                        Mtx4x4_TransposeTo4x3(mt, mtxB);
                        HSD_MtxGetRotation(mtxB, scrB);
                        halfB = lbl_802EBE4C;
                        halfB.x = lbl_806D27AC * scrB[0];
                        halfB.y = lbl_806D27AC * scrB[1];
                        halfB.z = lbl_806D27AC * scrB[2];
                        centerB = lbl_802EBE58;
                        centerB.x = mt[12];
                        centerB.y = mt[13];
                        centerB.z = mt[14];
                        CollisionObject_SetBox(&objB, &centerB, &halfB, lbl_806D2704, lbl_806D27B0, lbl_806D2714);
                        if (g_objCollChecker) {
                            if (CollisionTest_CalcPenetration(g_objCollChecker, &objA, &objB) > lbl_806D26EC) {
                                ((SweepKartBase *)na->obj)->OnKartCollide(nb->obj->coll2c);
                                ((SweepKartBase *)nb->obj)->OnKartCollide(na->obj->coll2c);
                                *(volatile int *)&ref4.i = i;
                                ref4.b = &bs;
                                ((void (*)(Bitset *, int, unsigned char))Bitset_SetBit)(&bs, i, 1);
                                ref5.i = j;
                                ref5.b = &bs;
                                Bitset_SetBit(&bs, j, 1);
                                __dt__15CollisionObjectFv(&objB, -1);
                                break;
                            }
                        }
                        __dt__15CollisionObjectFv(&objB, -1);
                    }
                }
                nb = nb->next;
                j++;
            }
            __dt__15CollisionObjectFv(&objA, -1);
        }
        na = na->next;
        i++;
    }
    }
    if (bs.data) {
        MemoryManager_TimedFree(bs.data);
    }
}
#pragma exceptions reset

/* The vtable, the base list and the RTTI of clCollPlayer and the weak
 * teSingleton<clCollPlayer> table and destructor are generated here. */
clCollPlayer::~clCollPlayer() {} /* 0x80052158 CarObjectManager_Dtor */
C_REGION_BEGIN

/* Bitset deleting dtor: free word buffer, then free self when flag > 0 */
Bitset *dtor_80052200(Bitset *self, short flag) { /* 0x80052200 size:0x5C */
    if (self) {
        if (self->data) {
            MemoryManager_TimedFree(self->data);
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

unsigned char Bitset_TestBit(Bitset *self, unsigned long idx) { /* 0x8005225C size:0x2C */
    return ((1 << (idx & 0x1f)) & self->data[idx >> 5]) != 0;
}

void Bitset_SetBit(Bitset *self, unsigned long idx, unsigned char val) { /* 0x80052288 size:0x48 */
    unsigned long w = idx >> 5;
    unsigned long mask = 1 << (idx & 0x1f);
    if (val) {
        self->data[w] |= mask;
    } else {
        self->data[w] &= ~mask;
    }
}

/* The exception hierarchy and string member generate Bitset_Init's cleanup
 * actions. Read-only exception names replace the corresponding raw pool data. */
C_REGION_END
#include "game/types/StdLengthError.h"

/* A boolean bitset initializes every storage word to the same bit value. */
static inline unsigned long Bitset_FillWord(unsigned char value) {
    return value ? 0xFFFFFFFF : 0;
}

extern "C" void Bitset_Init(Bitset *self, unsigned long n, const unsigned char *pval) {
    if (n > Bitset_MaxSize()) throw std::length_error((const char *)lbl_802EDA80);
    if (n != 0) {
        self->size = n;
        self->cap = n + 32 - (((n - 1) & 31) + 1);
        unsigned long words = (self->cap - 1) / 32 + 1;
        self->data = (unsigned long *)Alloc(words * sizeof(unsigned long));
        unsigned long fill = Bitset_FillWord(*pval);
        for (unsigned long i = 0; i < words; i++) self->data[i] = fill;
    }
}
C_REGION_BEGIN
static const char lbl_802EDADC[18] = "std::length_error";
static const char lbl_802EDAF0[15] = "std::exception";
static const char lbl_802EDB00[17] = "std::logic_error";
static const char lbl_802EDB14[10] = "exception";



unsigned long Bitset_MaxSize(void) { /* 0x80052494 size:0x8 */
    return 0xFFFFFFFF;
}

/* The `this -= 12` thunks of clCarObject's clHitReaction slots
 * (0x8005249C..0x800524CC) are generated by the compiler at the end of the
 * unit; tools/text_order.json moves them here (FAKEMATCH). */

/* std::list<T> written as C++ with a by-value iterator class: erase(first,last)
 * inlined into remove(); begin is end()->next of the head/tail sentinel.
 * Defined ahead of dtor_800524CC on purpose: the erase() return temporary makes
 * CW emit this function one slot late, so this source position yields the
 * target .text order (dtor_800524CC, remove, StlList_EraseRange); here it also
 * gets no auto extab, so the manual entry above stays. */
C_REGION_END
static inline StlEraseIter StlList_EraseInl(StlList *l, StlEraseIter first, StlEraseIter last) {
    if (first.node == last.node) {
        return last;
    }
    StlListNode *lastNode = last.node->prev;
    first.node->prev->next = lastNode->next;
    lastNode->next->prev = first.node->prev;
    while (first.node != last.node) {
        StlListNode *n = first.node;
        first.node = n->next;
        MemoryManager_TimedFree(n);
        l->count -= 1;
    }
    return last;
}
/* std::list::remove(value): erase every run of nodes whose obj equals key.val.
 * The key is passed by value, as its caller in KartItem_Dtor passes it. */
extern "C" void StlList_RemoveByValueField(StlList *l, StlListValRef key) { /* 0x80052508 size:0xCC */
    StlEraseIter last((StlListNode *)&l->head);
    StlEraseIter first(last.node->next);
    while (first.node != last.node) {
        if (first.node->obj == key.val) {
            StlEraseIter next(first);
            next.node = next.node->next;
            while (next.node != last.node) {
                if (next.node->obj != key.val) {
                    break;
                }
                next.node = next.node->next;
            }
            first = StlList_EraseInl(l, first, next);
            if (first.node == last.node) {
                break;
            }
        }
        first.node = first.node->next;
    }
}
C_REGION_BEGIN
void *dtor_800524CC(void *self, short flag) { /* 0x800524CC size:0x3C */
    if (self) {
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}


C_REGION_END
/* std::list::erase(first, last): unlink the whole range, then free node by node.
 * The iterators are by-value class params (hidden pointers), which lets the
 * first->node load schedule into the prologue as in the target. */
extern "C" StlEraseIter StlList_EraseRange(StlList *l, StlEraseIter first, StlEraseIter last) { /* 0x800525D4 size:0xB0 */
    if (first.node == last.node) {
        return last;
    }
    StlListNode *lastNode = last.node->prev;
    first.node->prev->next = lastNode->next;
    lastNode->next->prev = first.node->prev;
    while (first.node != last.node) {
        StlListNode *n = first.node;
        first.node = n->next;
        MemoryManager_TimedFree(n);
        l->count -= 1;
    }
    return last;
}
C_REGION_BEGIN

/* skipped (0 probes): -Cpp_exceptions on EH scaffolding class - FP prologue
 * `mr r31,r1`, back-chain epilogue, EH state store `stw r1,0x24(r31)` and dead
 * cleanup island `bl MemoryManager_TimedFree` after the `b` (frees the Alloc'd
 * node if the obj copy throws). Approach B cannot emit any of this; approach A
 * excluded by the 14.1 mix rule (manual-extab asm fns precede). Same class as
 * dtor_8005278C/800528B0 (exceptions-on-eh-scaffolding-unpromotable). */
C_REGION_END
inline void *operator new(size_t, void *p) { return p; }
inline void operator delete(void *, void *) {}

struct StlInsNodeGuard {
    StlInsNode **allocator;
    StlInsNode *node;
    StlInsNodeGuard(StlInsNode **a, StlInsNode *n) : allocator(a), node(n) {}
    ~StlInsNodeGuard() { if (node) MemoryManager_TimedFree(node); }
    StlInsNode *Release() {
        StlInsNode *p = node;
        node = 0;
        return p;
    }
};

static inline StlInsIter StlList_LinkNode(StlList *l, StlInsNode *at, StlInsNode *node) {
    at->prev->next = node;
    node->prev = at->prev;
    at->prev = node;
    node->next = at;
    ++l->count;
    return StlInsIter(node);
}

extern "C" StlInsIter StlList_InsertBefore(StlList *l, StlInsIter &pos, const StlInsValue &value) { /* 0x80052684 size:0xA8 */
    StlInsNodeGuard guard((StlInsNode **)&l->head, (StlInsNode *)Alloc(sizeof(StlInsNode)));
    new (&guard.node->value) StlInsValue(value);
    return StlList_LinkNode(l, pos.node, guard.Release());
}
#pragma cplusplus off
C_REGION_BEGIN

#pragma exceptions off
void StlList_InitEmpty(StlList *l) { /* 0x8005272C size:0x18 */
    StlListNode *h = (StlListNode *)&l->head;
    l->count = 0;
    h->next = h;
    h->prev = h;
}
#pragma exceptions reset

/* 0x80052744: the weak teSingleton<clCollPlayer> destructor (dtor_80052744),
 * generated with clCollPlayer's tables and placed by tools/text_order.json. */

/* dtor_8005278C: owned-pointer holder deleting dtor - real C++ retrofit
 * (2026-07-19, pragma cplusplus island). `delete p` calls the member's
 * deleting dtor (Free_IfOwnedShort) with flag 1; the DELETE-self tail and
 * the SPECIFICATION island (__unexpected) are CW dtor codegen under
 * #pragma exceptions on. Mangled names bridged via extab_user_renames:
 *   __dt__15Holder8005278CFv -> dtor_8005278C
 *   __dt__14Owned8005278CFv  -> Free_IfOwnedShort
 */
C_REGION_END
#pragma cplusplus on
Holder8005278C::~Holder8005278C() throw() {
    delete p;
}
C_REGION_BEGIN

/* owned-pointer holder deleting dtor: free the payload at +0x0 unconditionally */
void *dtor_80052808(void *self, short flag) { /* 0x80052808 size:0x54 */
    if (self) {
        MemoryManager_TimedFree(*(void **)self);
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

/* same shape as dtor_80052808 (sibling owned-pointer holder dtor) */
void *dtor_8005285C(void *self, short flag) { /* 0x8005285C size:0x54 */
    if (self) {
        MemoryManager_TimedFree(*(void **)self);
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

C_REGION_END
Holder800528B0::~Holder800528B0() throw() {
    delete p;
}
C_REGION_BEGIN

/* dtor_8005292C: EffectSteering owned-pointer holder deleting dtor. */
C_REGION_END
Holder8005292C::~Holder8005292C() throw() {
    delete p;
}

struct SubHolder800529A8 {
    void *sub; /* 0x0: KartItemSubObject */
    ~SubHolder800529A8() throw() {
        KartItemSubObject_Dtor(sub, 1);
    }
};
struct Owned800529A8 {
    char pad_0x0[0x4];
    SubHolder800529A8 subHolder; /* 0x4 */
};
struct Holder800529A8 {
    Owned800529A8 *p; /* 0x0 */
};
/* dtor_800529A8 */
CarSubHolder::~CarSubHolder() throw() {
    delete (Owned800529A8 *)p;
}

Holder80052A58::~Holder80052A58() throw() {
    delete p;
}
C_REGION_BEGIN

/* dtor_80052AD4: PlayCamera owned-pointer holder deleting dtor. */
C_REGION_END
Holder80052AD4::~Holder80052AD4() throw() {
    delete p;
}

Holder80052B50::~Holder80052B50() throw() {
    delete p;
}

Holder80052BCC::~Holder80052BCC() throw() {
    delete p;
}
C_REGION_BEGIN

/* dtor_80052C48: KartDriver owned-pointer holder deleting dtor. */
C_REGION_END
Holder80052C48::~Holder80052C48() throw() {
    delete p;
}

Holder80052CC4::~Holder80052CC4() throw() {
    delete p;
}

Holder80052D40::~Holder80052D40() throw() {
    delete p;
}
C_REGION_BEGIN

void KartMovement_UpdateBoostVisualBlend(KartDriverBusView *drv, KartMovementSpeedView *mv, float *outA, float *outB, int *counter) { /* 0x80052DBC size:0x164 */
    int ticks = drv->boostTicks1b4;
    if (ticks <= 0) {
        KartMovement_UpdateBoostVisualBlend_bss_806D1080 = 0.0f;
        KartMovement_UpdateBoostVisualBlend_bss_806D1084 = 0.0f;
        if (*counter > 0) {
            (*counter)--;
            mv->boostBlendR = KartMovement_UpdateBoostVisualBlend_rodata_802EBE14[1];
            mv->boostBlendG = KartMovement_UpdateBoostVisualBlend_rodata_802EBE14[2];
            mv->boostBlendB = KartMovement_UpdateBoostVisualBlend_rodata_802EBE14[3];
            mv->accelFactor2c = 1.0f;
            *outA = KartMovement_UpdateBoostVisualBlend_rodata_802EBE14[0];
        } else {
            mv->boostBlendR = 0.0f;
            mv->boostBlendG = 0.0f;
            mv->boostBlendB = -0.0015f;
            mv->accelFactor2c = 0.7f;
            *outA = -0.05f;
        }
    } else {
        float sat, s, inv, r, g, b, a;
        *counter = 120;
        sat = Saturate_Double((float)ticks - 1.0f, 0.0f, 2.0f);
        s = sat * lbl_806D2700;
        inv = 1.0f - s;
        a = inv * KartMovement_UpdateBoostVisualBlend_rodata_802EBE14[0] + s * KartMovement_UpdateBoostVisualBlend_rodata_802EBE14[4];
        r = inv * KartMovement_UpdateBoostVisualBlend_rodata_802EBE14[1] + s * KartMovement_UpdateBoostVisualBlend_rodata_802EBE14[5];
        g = inv * KartMovement_UpdateBoostVisualBlend_rodata_802EBE14[2] + s * KartMovement_UpdateBoostVisualBlend_rodata_802EBE14[6];
        b = inv * KartMovement_UpdateBoostVisualBlend_rodata_802EBE14[3] + s * KartMovement_UpdateBoostVisualBlend_rodata_802EBE14[7];
        mv->boostBlendR = r;
        mv->boostBlendG = g;
        mv->boostBlendB = b;
        mv->accelFactor2c = 1.0f;
        *outA = a;
        KartMovement_UpdateBoostVisualBlend_bss_806D1080 = sat;
        KartMovement_UpdateBoostVisualBlend_bss_806D1084 = s;
    }
}
C_REGION_END

