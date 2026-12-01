#include "game/types/text_word.h"
#include "game/types/arg_order.h"
#include "game/types/reg_args.h"
#include "game/types/bitfields.h"
#include "game/types/c_region.h"
C_REGION_BEGIN
/* VS/Battle mode unit: .text 0x8009E0D4..0x800A0688, .rodata 0x80320960..0x80321178.
 * Merged from the per-function files (VSMode_FrameUpdate, BtMode_Dtor, VSMode_Init,
 * BtMode_Init) so the TU owns its .rodata pool. Each part keeps its own
 * declarations, renamed with `_pN` (tools/extab_user_renames.json maps them back). */
#include "game/types/size_t.h"
extern const unsigned int VSMode_FrameUpdate_rodata_80320960[];
extern const char lbl_80320D8C[];
extern const unsigned int sdata_806CEFE0_rodata_80320D9C[];

/* ==== VSMode_FrameUpdate ==== */
#define CObj_ApplyScissor CObj_ApplyScissor_p0
#define CObj_LoadProjMatrix CObj_LoadProjMatrix_p0
#define CalcSoundDirection CalcSoundDirection_p0
#define CarObject_ApplyInput_AI CarObject_ApplyInput_AI_p0
#define CarObject_CalcSpeedRatio CarObject_CalcSpeedRatio_p0
#define CarObject_FrameUpdate CarObject_FrameUpdate_p0
#define CarObject_GetRenderObj CarObject_GetRenderObj_p0
#define CarObject_GetTransformMatrix CarObject_GetTransformMatrix_p0
#define CarObject_SetPosition CarObject_SetPosition_p0
#define CoinEvent_PlayResultSE CoinEvent_PlayResultSE_p0
#define CoinJumpFlasher_SetArmed CoinJumpFlasher_SetArmed_p0
#define CoinJumpFlasher_Toggle CoinJumpFlasher_Toggle_p0
#define CommBroadcast_ClearTable CommBroadcast_ClearTable_p0
#define CommBroadcast_ScanForMySyncMatch CommBroadcast_ScanForMySyncMatch_p0
#define CountPeersWithRole CountPeersWithRole_p0
#define CourseEnvironment_UpdateAndCullZones_Timed CourseEnvironment_UpdateAndCullZones_Timed_p0
#define DebugPrintf DebugPrintf_p0
#define Fog_UpdateFromCourseScene3D Fog_UpdateFromCourseScene3D_p0
#define Frame_UpdatePerFrameState Frame_UpdatePerFrameState_p0
#define GetCoinMilage GetCoinMilage_p0
#define GetDisplayBufferIndex GetDisplayBufferIndex_p0
#define GetInputManager GetInputManager_p0
#define GetKartSlotCharId GetKartSlotCharId_p0
#define GetPlayerCarObject GetPlayerCarObject_p0
#define GetRaceContextPtr GetRaceContextPtr_p0
#define HSD_RandSeedPtr HSD_RandSeedPtr_p0
#define HUD_FrameUpdate HUD_FrameUpdate_p0
#define HUD_SetCurrentLap HUD_SetCurrentLap_p0
#define HUD_SetRacePosition HUD_SetRacePosition_p0
#define HitMessageOverlay_FrameUpdate HitMessageOverlay_FrameUpdate_p0
#define InputMgr_GetPlayer InputMgr_GetPlayer_p0
#define IsRaceStarted IsRaceStarted_p0
#define IsSyncReached IsSyncReached_p0
#define ItemBox_ProcessPickup ItemBox_ProcessPickup_p0
#define ItemObjectManager_PerFrameUpdate ItemObjectManager_PerFrameUpdate_p0
#define ItemObjectManager_Update ItemObjectManager_Update_p0
#define ItemSelect_Reset ItemSelect_Reset_p0
#define ItemSelect_StartRouletteSpin ItemSelect_StartRouletteSpin_p0
#define JObj_IsForwardDotBelowThreshold JObj_IsForwardDotBelowThreshold_p0
#define Jyugemu_Flag_SetKartDriver Jyugemu_Flag_SetKartDriver_p0
#define Jyugemu_Flag_Tick Jyugemu_Flag_Tick_p0
#define Jyugemu_ReverseFlag_SetState Jyugemu_ReverseFlag_SetState_p0
#define Jyugemu_ReverseFlag_Tick Jyugemu_ReverseFlag_Tick_p0
#define KartItem_GetCurrentSpeedWithBonus KartItem_GetCurrentSpeedWithBonus_p0
#define KartItem_OnFallOffOrDeath KartItem_OnFallOffOrDeath_p0
#define KartItem_SetCarObjectField1c8Float KartItem_SetCarObjectField1c8Float_p0
#define KartItem_UpdateShadowBillboardAndViewport KartItem_UpdateShadowBillboardAndViewport_p0
#define LakituStart_Dtor LakituStart_Dtor_p0
#define LakituStart_SetCountdownHoldFrames LakituStart_SetCountdownHoldFrames_p0
#define LakituStart_UpdateCountdown LakituStart_UpdateCountdown_p0
#define LapBannerScene_TriggerBannerAnim LapBannerScene_TriggerBannerAnim_p0
#define LapBannerScene_UpdateAndDriveAnim LapBannerScene_UpdateAndDriveAnim_p0
#define Live_IsConnectReady Live_IsConnectReady_p0
#define OSGetTime OSGetTime_p0
#define Object_SetByte10_Return1 Object_SetByte10_Return1_p0
#define PCBComm_Process PCBComm_Process_p0
#define PathManager_RefreshFinishPositions PathManager_RefreshFinishPositions_p0
#define PathManager_UpdateAll PathManager_UpdateAll_p0
#define Path_LookupCheckpointOffset Path_LookupCheckpointOffset_p0
#define PcbSlot_ResetScratchAreas PcbSlot_ResetScratchAreas_p0
#define PlayStats_IncVsPeerCount PlayStats_IncVsPeerCount_p0
#define PlayStats_IncVsPlay PlayStats_IncVsPlay_p0
#define RaceResult_InsertSortedRank RaceResult_InsertSortedRank_p0
#define RaceResult_StoreLatest RaceResult_StoreLatest_p0
#define RaceSlot_GetDriverId RaceSlot_GetDriverId_p0
#define Race_CompareKartProgress Race_CompareKartProgress_p0
#define Race_PerFrameTickAndAudio Race_PerFrameTickAndAudio_p0
#define Rand_SetSeedDebug Rand_SetSeedDebug_p0
#define RankLog_SetRaceResult RankLog_SetRaceResult_p0
#define RankingMgr_UpdatePositions RankingMgr_UpdatePositions_p0
#define ReplayRandCursor_Reset ReplayRandCursor_Reset_p0
#define RingBuffer_GetEntryHead RingBuffer_GetEntryHead_p0
#define RingBuffer_GetKartSlot RingBuffer_GetKartSlot_p0
#define RingBuffer_GetRankSlot RingBuffer_GetRankSlot_p0
#define SetRaceResultLatestPtr SetRaceResultLatestPtr_p0
#define SetSyncTarget SetSyncTarget_p0
#define SyncSlot_ApplyCourseChoice SyncSlot_ApplyCourseChoice_p0
#define SyncSlot_GetHostSend SyncSlot_GetHostSend_p0
#define SyncSlot_GetRecv SyncSlot_GetRecv_p0
#define Tachometer_RenderDigits Tachometer_RenderDigits_p0
#define Timer_Decrement Timer_Decrement_p0
#define TitleStats_AccumDistanceCounter TitleStats_AccumDistanceCounter_p0
#define TitleTracker_ResetPerRound TitleTracker_ResetPerRound_p0
#define TransitionEffect_Tick TransitionEffect_Tick_p0
#define VIWaitForRetrace VIWaitForRetrace_p0
#define VfxSlotMgr_Update VfxSlotMgr_Update_p0
#define VoiceQueue_Clear VoiceQueue_Clear_p0
#define __cvt_sll_flt __cvt_sll_flt_p0
#define __div2i __div2i_p0
#define clItemBoxManager_Update clItemBoxManager_Update_p0
#define fn_8013A534 fn_8013A534_p0
#define fn_8016B32C fn_8016B32C_p0
#define fn_8016C554 fn_8016C554_p0
#define fn_8016C598 fn_8016C598_p0
#define fn_8016C5CC fn_8016C5CC_p0
#define fn_8016C600 fn_8016C600_p0
#define fn_801B12A0 fn_801B12A0_p0
#define fn_801B3B7C fn_801B3B7C_p0
#define fn_801B3BC8 fn_801B3BC8_p0
#define fn_801B5C98 fn_801B5C98_p0
#define fn_801DC69C fn_801DC69C_p0
#define fn_801DC6B4 fn_801DC6B4_p0
#define fn_801DC6CC fn_801DC6CC_p0
#define fn_801DC6E4 fn_801DC6E4_p0
#define fn_801DC6FC fn_801DC6FC_p0
#define fn_801DC714 fn_801DC714_p0
#define fn_801DC72C fn_801DC72C_p0
#define fn_801DC740 fn_801DC740_p0
#define fn_80208E30 fn_80208E30_p0
#define fn_8020AF08 fn_8020AF08_p0
#define fn_8020B07C fn_8020B07C_p0
#define fn_80253BE4 fn_80253BE4_p0
#define fn_80253D00 fn_80253D00_p0
#define fn_80253DF0 fn_80253DF0_p0
#define fn_80253E18 fn_80253E18_p0
#define fn_80253EBC fn_80253EBC_p0
#define fn_80253EC0 fn_80253EC0_p0
#define fn_80253EC4 fn_80253EC4_p0
#define fn_80253F2C fn_80253F2C_p0
#define fn_80253FD8 fn_80253FD8_p0
#define g_bestLapTime g_bestLapTime_p0
#define g_carObjects g_carObjects_p0
#define g_ccClass g_ccClass_p0
#define g_currentLap g_currentLap_p0
#define g_currentLapTime g_currentLapTime_p0
#define g_currentSceneState g_currentSceneState_p0
#define g_finalLapBannerShown g_finalLapBannerShown_p0
#define g_finalLapCoinJumpEnabled g_finalLapCoinJumpEnabled_p0
#define g_finalRacePosition g_finalRacePosition_p0
#define g_isCommHost g_isCommHost_p0
#define g_itemSelects g_itemSelects_p0
#define g_lakituStartAnimDone g_lakituStartAnimDone_p0
#define g_lapChangePending g_lapChangePending_p0
#define g_playerData g_playerData_p0
#define g_playerRenderObj g_playerRenderObj_p0
#define g_raceEnded g_raceEnded_p0
#define g_raceResultCode g_raceResultCode_p0
#define g_raceTimeRemaining g_raceTimeRemaining_p0
#define g_rendererGateFlag g_rendererGateFlag_p0
#define g_sceneTransitionTimer g_sceneTransitionTimer_p0
#define g_totalLaps g_totalLaps_p0
#define g_totalRaceTime g_totalRaceTime_p0
#define g_weatherSystem g_weatherSystem_p0
#define RaceScene_PlayerSlots_bss_805D2B00 lbl_805D2B00_p0
#define lbl_806792D8 lbl_806792D8_p0
#define lbl_806CF140 lbl_806CF140_p0
#define VSMode_FrameUpdate_data_806CF148 lbl_806CF148_p0
#define lbl_806CF270 lbl_806CF270_p0
#define lbl_806D0051 lbl_806D0051_p0
#define lbl_806D109C lbl_806D109C_p0
#define lbl_806D10A0 lbl_806D10A0_p0
#define lbl_806D10D0 lbl_806D10D0_p0
#define lbl_806D1191 lbl_806D1191_p0
#define lbl_806D12E8 lbl_806D12E8_p0
#define VSMode_FrameUpdate_bss_806D12EC lbl_806D12EC_p0
#define VSMode_FrameUpdate_bss_806D12F0 lbl_806D12F0_p0
#define VSMode_FrameUpdate_bss_806D12F4 lbl_806D12F4_p0
#define VSMode_FrameUpdate_bss_806D12FC lbl_806D12FC_p0
#define VSMode_FrameUpdate_bss_806D1300 lbl_806D1300_p0
#define VSMode_FrameUpdate_bss_806D1310 lbl_806D1310_p0
#define lbl_806D1314 lbl_806D1314_p0
#define VSMode_FrameUpdate_bss_806D1318 lbl_806D1318_p0
#define VSMode_FrameUpdate_bss_806D1319 lbl_806D1319_p0
#define VSMode_FrameUpdate_bss_806D131C lbl_806D131C_p0
#define lbl_806D134C lbl_806D134C_p0
#define lbl_806D1350 lbl_806D1350_p0
#define lbl_806D47A0 lbl_806D47A0_p0
#define lbl_806D47A4 lbl_806D47A4_p0
#define lbl_806D47A8 lbl_806D47A8_p0
#define lbl_806D47AC lbl_806D47AC_p0
#define lbl_806D47B0 lbl_806D47B0_p0
#define lbl_806D47B4 lbl_806D47B4_p0
#define lbl_806D47B8 lbl_806D47B8_p0
#define lbl_806D47BC lbl_806D47BC_p0
#define lbl_806D47C0 lbl_806D47C0_p0
#define lbl_806D47C8 lbl_806D47C8_p0
#define memset memset_p0
#define race_result_handler race_result_handler_p0

/* sdata symbols referenced from asm */
extern unsigned char VSMode_FrameUpdate_bss_806D12F0[4];
extern unsigned char VSMode_FrameUpdate_bss_806D131C[1];
C_REGION_END
C_REGION_BEGIN
/*
 * Equivalent C++ for the PC port (docs/nonmatching_c.md). VS mode per-frame
 * update: the net-play version of RaceScene_FrameUpdate (same file layout as
 * src/game/RaceScene_FrameUpdate.cpp). The host simulates all karts from the
 * inputs in the ring buffer and publishes positions / ranks / time; clients
 * apply them. Returns the next scene id (0xD after the result sync, 4 on the
 * debug exit button) or -2 to stay.
 */
C_REGION_END
#pragma cplusplus on
#include "game/singleton.h"
struct VsVec {
    float x, y, z;
};
struct VsInputPlayer {
    virtual void v0();
    virtual void v1();
    virtual float Accel();
    virtual void v3();
    virtual float Steer();
    virtual float Brake();
    virtual unsigned char Pressed(int mask);
    virtual void v7();
    virtual unsigned int Held(int mask);
};
extern "C" {
extern int g_currentSceneState;
extern unsigned char g_isCommHost;
extern unsigned int *HSD_RandSeedPtr;
extern int lbl_806D134C;
extern int lbl_806D1350;
extern int VSMode_FrameUpdate_bss_806D1310;
extern int lbl_806D1314;
extern unsigned char g_raceEnded;
extern unsigned char g_playerData[];
extern void *g_carObjects[];
extern void *g_itemSelects[];
extern unsigned char lbl_806D1191;
extern unsigned char VSMode_FrameUpdate_bss_806D1318;
extern unsigned char VSMode_FrameUpdate_bss_806D1319;
extern void *lbl_806D10A0;
extern void *lbl_806D109C;
extern void *lbl_806D10D0;
extern int g_finalRacePosition;
extern int g_sceneTransitionTimer;
extern void *VSMode_FrameUpdate_bss_806D12F4;
extern unsigned char VSMode_FrameUpdate_data_806CF148;
extern float g_raceTimeRemaining;
extern int VSMode_FrameUpdate_bss_806D12FC;
extern char lbl_806792D8[];
extern int RaceScene_PlayerSlots_bss_805D2B00[];
extern int g_ccClass;
extern int lbl_806CF140;
extern char *g_playerRenderObj;
extern unsigned char lbl_806D12E8;
extern unsigned char g_rendererGateFlag;
extern int g_currentLap;
extern int g_totalLaps;
extern float g_currentLapTime;
extern float g_bestLapTime;
extern float g_totalRaceTime;
extern unsigned char g_finalLapBannerShown;
extern int g_raceResultCode;
extern unsigned char g_finalLapCoinJumpEnabled;
extern unsigned char lbl_806CF270;
extern int VSMode_FrameUpdate_bss_806D12EC;
extern int VSMode_FrameUpdate_bss_806D1300;
extern unsigned char g_lakituStartAnimDone;
extern unsigned char g_lapChangePending;
extern void *g_weatherSystem;
extern unsigned char lbl_806D0051;

unsigned char IsSyncReached(void);
void SyncSlot_ApplyCourseChoice(void);
void VSMode_Init(void *self);
void SetSyncTarget(int target);
void DebugPrintf(const char *fmt, ...);
void *memset(void *dst, int c, unsigned long n);
unsigned char *SyncSlot_GetRecv(void);
void Rand_SetSeedDebug(int seed);
void ReplayRandCursor_Reset(REG_ARGS1(void *self));
void PcbSlot_ResetScratchAreas(void);
void CommBroadcast_ClearTable(void);
void PlayStats_IncVsPlay(void);
void PlayStats_IncVsPeerCount(void);
void VoiceQueue_Clear(int a);
void *GetInputManager(void);
VsInputPlayer *InputMgr_GetPlayer(void *mgr, int index);
int GetCoinMilage(unsigned char *playerData);
void *GetPlayerCarObject(void);
void CoinJumpFlasher_Toggle(void *car);
char *RingBuffer_GetKartSlot(int kart);
void VIWaitForRetrace(void);
void Frame_UpdatePerFrameState(void);
void Timer_Decrement(void);
void PCBComm_Process(int a, int b);
unsigned char CommBroadcast_ScanForMySyncMatch(void);
void fn_801B5C98(void);
unsigned char *SyncSlot_GetHostSend(void);
void Race_PerFrameTickAndAudio(void);
unsigned char Live_IsConnectReady(void);
void LakituStart_SetCountdownHoldFrames(void *lakitu, int frames);
unsigned char fn_8020B07C(void *overlay);
void fn_8020AF08(void *overlay, int flag);
void race_result_handler(void *stats, int pos, int running);
void PathManager_RefreshFinishPositions(void *path);
int CountPeersWithRole(int role);
char *CarObject_GetRenderObj(void *car);
void fn_8016C600(void);
void fn_8016C598(void);
int RaceSlot_GetDriverId(int slot);
char *RingBuffer_GetRankSlot(int n);
void fn_801DC740(int slot, void *pos);
void fn_801DC714(int slot, int v);
void fn_801DC6E4(int slot, int v);
void fn_801DC6B4(int slot, int v);
float *fn_801DC72C(int slot);
short fn_801DC6FC(int slot);
signed char fn_801DC6CC(int slot);
signed char fn_801DC69C(int slot);
void *GetRaceContextPtr(void);
void ItemObjectManager_PerFrameUpdate(void *ctx);
void RankingMgr_UpdatePositions(void *ai);
void fn_80208E30(void *coll);
long long OSGetTime(void);
float CalcSoundDirection(void *render, void *path, float *steer, int pathSlot);
unsigned char IsRaceStarted(void);
float *CarObject_GetTransformMatrix(void *car);
void CarObject_SetPosition(void *car, void *pos);
void KartItem_SetCarObjectField1c8Float(void *car, float v);
void CarObject_ApplyInput_AI(void *car, unsigned char started, float accel, float padAccel, float steer, float brake);
void CarObject_FrameUpdate(void *car, unsigned int held);
void ItemBox_ProcessPickup(void *sel, void *car, int a, unsigned int held, int local, float steer);
int ItemSelect_StartRouletteSpin(void *sel, void *render, int unused, int forced);
float *Path_LookupCheckpointOffset(void *path, int slot, int which);
unsigned char JObj_IsForwardDotBelowThreshold(void *render, VsVec *a, VsVec *b);
void Jyugemu_ReverseFlag_SetState(void *flag, int state);
int GetDisplayBufferIndex(void);
void TitleStats_AccumDistanceCounter(void *stats, int display, int reverse);
void fn_801B3BC8(void *p);
void fn_801B3B7C(void *p);
void KartItem_UpdateShadowBillboardAndViewport(void *car, void *scene, int flag);
void Fog_UpdateFromCourseScene3D(void);
void PathManager_UpdateAll(void *path);
unsigned char LakituStart_UpdateCountdown(void *lakitu);
void LakituStart_Dtor(void *lakitu, int flag);
void Jyugemu_Flag_Tick(void *flag);
void Jyugemu_ReverseFlag_Tick(void *flag);
void LapBannerScene_UpdateAndDriveAnim(void *banner);
void CourseEnvironment_UpdateAndCullZones_Timed(void *env);
int Race_CompareKartProgress(void *path, int a, int b);
void CObj_LoadProjMatrix(void *scene, VsVec *v);
void CObj_ApplyScissor(void *scene, VsVec *v);
void ItemObjectManager_Update(void);
#ifdef __MWERKS__
void VfxSlotMgr_Update(VsVec a, VsVec b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void VfxSlotMgr_Update(VsVec *, VsVec *);
static inline void VfxSlotMgr_Update_ByValue(VsVec a, VsVec b) { VfxSlotMgr_Update(&a, &b); }
#undef VfxSlotMgr_Update
#define VfxSlotMgr_Update VfxSlotMgr_Update_ByValue
#endif
char *RingBuffer_GetEntryHead(void);
void fn_80253BE4(void *hud);
void fn_8016C554(int flag);
void fn_801B12A0(void);
void Tachometer_RenderDigits(void);
void HitMessageOverlay_FrameUpdate(void);
void HUD_SetCurrentLap(void *hud, int lap);
void fn_80253FD8(void *hud, float time);
float CarObject_CalcSpeedRatio(void *car);
void fn_80253EBC(void *hud, float v);
float KartItem_GetCurrentSpeedWithBonus(void *car);
void fn_80253EC0(void *hud, float v);
void fn_80253EC4(void *hud, float v);
void fn_80253F2C(void *hud, float v);
void HUD_SetRacePosition(void *hud, int pos);
void fn_80253E18(void *hud, int v);
void TransitionEffect_Tick(void *fx);
void fn_80253DF0(void *hud);
void KartItem_OnFallOffOrDeath(void *car);
void CoinJumpFlasher_SetArmed(void *car, int armed);
void ItemSelect_Reset(void *sel, int flag);
int GetKartSlotCharId(int slot);
void RaceResult_StoreLatest(int charId, int pos, float best, float total);
int RaceResult_InsertSortedRank(int charId, int pos, float best, float total);
void SetRaceResultLatestPtr(REG_ARGS1(void *p));
void fn_80253D00(void *hud);
void Object_SetByte10_Return1(void *scene, int v);
void Jyugemu_Flag_SetKartDriver(void *flag, void *render);
void CoinEvent_PlayResultSE(void *car, int pos);
void RankLog_SetRaceResult(void *stats, int display, int pos, int time);
void LapBannerScene_TriggerBannerAnim(void *banner);
void fn_8016C5CC(void);
void TitleTracker_ResetPerRound(void *stats, int display, int lap);
void HUD_FrameUpdate(void *hud);
void clItemBoxManager_Update(void *mgr);
void fn_8013A534(void);
void fn_8016B32C(void *weather);
int VSMode_FrameUpdate(char *self);
}

#define VS_PTR(p, o) (*(void **)((char *)(p) + (o)))
#define VS_INT(p, o) (*(int *)((char *)(p) + (o)))
#define VS_F32(p, o) (*(float *)((char *)(p) + (o)))
#define VS_U8(p, o) (*(unsigned char *)((char *)(p) + (o)))

static inline void *VsTitleStats(void)
{
    return SINGLETON_INSTANCE(lbl_806D10A0);
}

static inline float VsQuantizeInput(float v)
{
    return (float)(int)(10000.0f * v) / 10000.0f;
}

/* both sides seed their random streams from the byte the host sent */
static inline void VsSeedRandom(void)
{
    memset(VSMode_FrameUpdate_bss_806D12F0, 0, 4);
    HSD_RandSeedPtr = (unsigned int *)VSMode_FrameUpdate_bss_806D12F0;
    *HSD_RandSeedPtr = SyncSlot_GetRecv()[0x1b];
    Rand_SetSeedDebug(SyncSlot_GetRecv()[0x1b]);
    lbl_806D134C = SyncSlot_GetRecv()[0x1b];
    lbl_806D1350 = SyncSlot_GetRecv()[0x1b];
    ReplayRandCursor_Reset(REG_ARGS1(0)); /* the callee ignores its parameter */
}

#pragma use_lmw_stmw on
/* the unit's .bss block at 0x805D2AA8 */
static long long s_vsIdleSince[4];
static VsVec s_vsProj;
static VsVec s_vsScissor;

struct VsSyncBits {
    unsigned char phase : 5;
    unsigned char lo : 3;
    unsigned char b1;
    unsigned char ready : 1;
    unsigned char rest : 7;
};

static inline int VsRank(char *r) { return VS_INT(r, 0x1bc); }
extern "C" int VSMode_FrameUpdate(char *self)
{
    const char *pool = (const char *)VSMode_FrameUpdate_rodata_80320960;
    VsInputPlayer *pad;
    unsigned int held[4];
    unsigned char *send;
    long long now;
    void *stats;

    if (g_currentSceneState == 0x2A) {
        if (IsSyncReached()) {
            SyncSlot_ApplyCourseChoice();
            VSMode_Init(self);
            SetSyncTarget(0x2B);
            DebugPrintf(pool + 0x448);
        }
        return -2;
    }
    if (g_currentSceneState == 0x2B) {
        if (IsSyncReached()) {
            VsSeedRandom();
            PcbSlot_ResetScratchAreas();
            CommBroadcast_ClearTable();
            SetSyncTarget(0x2C);
            PlayStats_IncVsPlay();
            PlayStats_IncVsPeerCount();
            VoiceQueue_Clear(0);
            VSMode_FrameUpdate_bss_806D1310 = 7;
            lbl_806D1314 = g_isCommHost ? 0 : 2;
            DebugPrintf(pool + 0x47c);
        }
        return -2;
    }
    if (lbl_806D1314 != 0) {
        if (--lbl_806D1314 == 0) {
            VsSeedRandom();
        }
        return -2;
    }

    pad = InputMgr_GetPlayer(GetInputManager(), 0);
    if (!g_raceEnded && pad->Held(0x400) && GetCoinMilage(g_playerData) >= 4000) {
        CoinJumpFlasher_Toggle(GetPlayerCarObject());
    }

    for (int i = 0; i < 4; i++) {
        held[i] = 0;
    }
    if (g_isCommHost == 1) {
        /* host: wait (at most 4 frames) while a client is 2+ inputs behind */
        int waits = 0;
        for (;;) {
            unsigned char lag = 0;
            for (int i = 0; i < 4; i++) {
                if (g_carObjects[i] != 0) {
                    char *slot = RingBuffer_GetKartSlot(i);
                    held[i] |= *(unsigned int *)(slot + 0xc);
                    if (VS_U8(slot, 0x22) > lag) {
                        lag = VS_U8(slot, 0x22);
                    }
                }
            }
            if (lag < 2) {
                break;
            }
            if (++waits > 4) {
                break;
            }
            VIWaitForRetrace();
            Frame_UpdatePerFrameState();
            Timer_Decrement();
            PCBComm_Process(1, 0);
            if (lbl_806D1191 == 1) {
                return -2;
            }
        }
    } else if (!CommBroadcast_ScanForMySyncMatch()) {
        /* client: wait for the host's frame */
        unsigned char got;
        do {
            VIWaitForRetrace();
            Frame_UpdatePerFrameState();
            Timer_Decrement();
            PCBComm_Process(0, 1);
            got = CommBroadcast_ScanForMySyncMatch();
            if (lbl_806D1191 == 1) {
                return -2;
            }
        } while (got <= 1);
    }
    for (int i = 0; i < 4; i++) {
        if (g_carObjects[i] != 0) {
            held[i] |= *(unsigned int *)(RingBuffer_GetKartSlot(i) + 0xc);
        }
    }

    fn_801B5C98();
    if (SyncSlot_GetHostSend() != 0) {
        Race_PerFrameTickAndAudio();
    }
    if (!VSMode_FrameUpdate_bss_806D1318 && Live_IsConnectReady()) {
        VSMode_FrameUpdate_bss_806D1318 = 1;
        if (SyncSlot_GetHostSend() != 0) {
            ((VsSyncBits *)SyncSlot_GetHostSend())->ready = 1;
        }
    }
    if (VSMode_FrameUpdate_bss_806D1319 && ((VsSyncBits *)SyncSlot_GetRecv())->ready == 1) {
        if (VS_PTR(self, 0x4) != 0) {
            LakituStart_SetCountdownHoldFrames(VS_PTR(self, 0x4), -1);
        }
        VSMode_FrameUpdate_bss_806D1319 = 0;
    }
    if (VS_PTR(self, 0x34) != 0 && fn_8020B07C(VS_PTR(self, 0x34))) {
        fn_8020AF08(VS_PTR(self, 0x34), 1);
        VS_PTR(self, 0x34) = 0;
    }

    if (g_currentSceneState == 0x2D) {
        if (IsSyncReached()) {
            DebugPrintf(pool + 0x4b0);
            stats = VsTitleStats();
            if (stats != 0) {
                int pos = g_finalRacePosition;
                if (!g_raceEnded) {
                    race_result_handler(stats, pos, 1);
                } else {
                    race_result_handler(stats, pos, 0);
                }
            }
            return 0xD;
        }
    } else if (g_sceneTransitionTimer > 0) {
        if (Live_IsConnectReady()) {
            if (--g_sceneTransitionTimer == 0) {
                PathManager_RefreshFinishPositions(VSMode_FrameUpdate_bss_806D12F4);
                SetSyncTarget(0x2D);
            }
        } else {
            g_sceneTransitionTimer = 0xB4;
        }
    } else {
        int finished = 0;
        int peers = CountPeersWithRole(-1);
        for (int i = 0; i < 4; i++) {
            if (g_carObjects[i] != 0 && VS_U8(CarObject_GetRenderObj(g_carObjects[i]), 0x2b8) != 0) {
                finished++;
            }
        }
        if (peers != 0 && peers == finished) {
            g_sceneTransitionTimer = 0xB4;
        }
        if (finished != 0 && VSMode_FrameUpdate_data_806CF148 != 0) {
            VSMode_FrameUpdate_data_806CF148 = 0;
            if (g_raceTimeRemaining > 15.0f) {
                g_raceTimeRemaining = 15.0f;
            }
        }
    }

    int n = ((VsSyncBits *)SyncSlot_GetRecv())->phase;
    if (n != VSMode_FrameUpdate_bss_806D12FC) {
        VSMode_FrameUpdate_bss_806D12FC = n;
        if (n == 3) {
            fn_8016C600();
        }
        if (n == 4) {
            fn_8016C598();
        }
    }

    if (!g_isCommHost) {
        /* client: take the CPU karts from the host */
        int n = 0;
        for (int i = 0; i < 8; i++) {
            if (RaceSlot_GetDriverId(i) == 6) {
                char *rank = RingBuffer_GetRankSlot(n++);
                char *e = lbl_806792D8 + i * 0x20;
                fn_801DC740(i, rank);
                VS_F32(e, 0xc) = VS_F32(rank, 0xc);
                VS_F32(e, 0x10) = VS_F32(rank, 0x10);
                fn_801DC714(i, *(short *)(rank + 0x14));
                fn_801DC6E4(i, *(signed char *)(rank + 0x16));
                fn_801DC6B4(i, *(signed char *)(rank + 0x17));
            }
        }
    }
    ItemObjectManager_PerFrameUpdate(GetRaceContextPtr());
    RankingMgr_UpdatePositions(VS_PTR(self, 0x2c));
    fn_80208E30(VS_PTR(self, 0x30));
    if (g_isCommHost == 1) {
        /* host: publish the CPU karts */
        int n = 0;
        for (int i = 0; i < 8; i++) {
            if (RaceSlot_GetDriverId(i) == 6) {
                char *rank = RingBuffer_GetRankSlot(n++);
                char *e = lbl_806792D8 + i * 0x20;
                float *pos = fn_801DC72C(i);
                VS_F32(rank, 0x0) = pos[0];
                VS_F32(rank, 0x4) = pos[1];
                VS_F32(rank, 0x8) = pos[2];
                VS_F32(rank, 0xc) = VS_F32(e, 0xc);
                VS_F32(rank, 0x10) = VS_F32(e, 0x10);
                *(short *)(rank + 0x14) = fn_801DC6FC(i);
                *(signed char *)(rank + 0x16) = fn_801DC6CC(i);
                *(signed char *)(rank + 0x17) = fn_801DC69C(i);
            }
        }
    }

    send = SyncSlot_GetHostSend();
    now = OSGetTime();
    for (int i = 0; i < 4; i++) {
        char *slot = RingBuffer_GetKartSlot(i);
        float accel;
        float steer;
        float brake;
        unsigned char started;
        unsigned int h;

        if (g_carObjects[i] == 0) {
            continue;
        }
        if (VSMode_FrameUpdate_bss_806D1310 > 0) {
            /* first frames after the start sync: no input */
            VSMode_FrameUpdate_bss_806D1310--;
            accel = 0.0f;
            brake = 0.0f;
            started = 0;
            h = 0;
            VS_F32(slot, 0x0) = 0.0f;
            steer = 0.0f;
            VS_F32(slot, 0x4) = 0.0f;
            VS_F32(slot, 0x8) = 0.0f;
        } else if (VS_U8(CarObject_GetRenderObj(g_carObjects[i]), 0x2b8) == 1) {
            /* finished: drive automatically */
            accel = CalcSoundDirection(CarObject_GetRenderObj(g_carObjects[i]), VSMode_FrameUpdate_bss_806D12F4, &steer, RaceScene_PlayerSlots_bss_805D2B00[i]);
            brake = 0.0f;
            started = 1;
            h = 0;
        } else {
            accel = VS_F32(slot, 0x0);
            steer = VS_F32(slot, 0x4);
            brake = VS_F32(slot, 0x8);
            if (g_ccClass != 2) {
                if (!IsRaceStarted()) {
                    s_vsIdleSince[i] = now;
                } else if (steer < 0.1f && brake < 0.1f) {
                    if (!VSMode_FrameUpdate_bss_806D131C[i]) {
                        long long ms = (now - s_vsIdleSince[i]) / ((*(unsigned int *)0x800000F8 / 4) / 1000);
                        if ((float)ms / 1000.0f >= 4.0f) {
                            VSMode_FrameUpdate_bss_806D131C[i] = 1;
                        }
                    }
                    if (VSMode_FrameUpdate_bss_806D131C[i]) {
                        steer = 1.0f;
                    }
                } else {
                    VSMode_FrameUpdate_bss_806D131C[i] = 0;
                    s_vsIdleSince[i] = now;
                }
            }
            brake = VS_F32(slot, 0x8);
            started = IsRaceStarted();
            h = held[i];
            if (!g_isCommHost) {
                VS_INT(g_itemSelects[i], 0x5c) = *(short *)(slot + 0x24);
            }
        }

        if (g_isCommHost == 1) {
            float *m = CarObject_GetTransformMatrix(g_carObjects[i]);
            *(unsigned int *)(slot + 0xc) = h;
            VS_F32(slot, 0x10) = m[12];
            VS_F32(slot, 0x14) = m[13];
            VS_F32(slot, 0x18) = m[14];
            VS_F32(slot, 0x1c) = VS_F32(VS_PTR(g_carObjects[i], 0x28), 0x1c8);
        } else {
            CarObject_SetPosition(g_carObjects[i], slot + 0x10);
            KartItem_SetCarObjectField1c8Float(g_carObjects[i], VS_F32(slot, 0x1c));
        }

        if (i == lbl_806CF140) {
            CarObject_ApplyInput_AI(g_carObjects[i], started, accel, VsQuantizeInput(pad->Accel()), steer, brake);
        } else {
            CarObject_ApplyInput_AI(g_carObjects[i], started, accel, accel, steer, brake);
        }
        CarObject_FrameUpdate(g_carObjects[i], h);
        if (i == lbl_806CF140) {
            ItemBox_ProcessPickup(g_itemSelects[i], g_carObjects[i], 0, h, 1, steer);
        } else {
            ItemBox_ProcessPickup(g_itemSelects[i], g_carObjects[i], 0, h, 0, steer);
        }
        if (g_isCommHost == 1) {
            *(short *)(slot + 0x24) = VS_INT(g_itemSelects[i], 0x5c);
        }
        if (send != 0 && ((VsSyncBits *)send)->phase < 4 && VS_INT(CarObject_GetRenderObj(g_carObjects[i]), 0x240) == 1) {
            ((VsSyncBits *)send)->phase = 4;
        }
    }

    if (!g_isCommHost) {
        for (int i = 0; i < 4; i++) {
            if (g_carObjects[i] != 0 && VS_U8(CarObject_GetRenderObj(g_carObjects[i]), 0x2b8) == 0) {
                ItemSelect_StartRouletteSpin(g_itemSelects[i], CarObject_GetRenderObj(g_carObjects[i]), 0, *(unsigned short *)(RingBuffer_GetKartSlot(i) + 0x20));
            }
        }
    }

    if (IsRaceStarted() == 1) {
        float *cp0 = Path_LookupCheckpointOffset(VSMode_FrameUpdate_bss_806D12F4, RaceScene_PlayerSlots_bss_805D2B00[lbl_806CF140], 0);
        float *cp1 = Path_LookupCheckpointOffset(VSMode_FrameUpdate_bss_806D12F4, RaceScene_PlayerSlots_bss_805D2B00[lbl_806CF140], 1);
        VsVec a = *(const VsVec *)(pool + 0x3fc);
        a.x = cp0[1];
        a.z = cp0[3];
        VsVec b = *(const VsVec *)(pool + 0x408);
        b.x = cp1[1];
        b.z = cp1[3];
        if (JObj_IsForwardDotBelowThreshold(g_playerRenderObj, &a, &b) == 1) {
            Jyugemu_ReverseFlag_SetState(VS_PTR(self, 0xc), 1);
            stats = VsTitleStats();
            if (stats != 0) {
                TitleStats_AccumDistanceCounter(stats, GetDisplayBufferIndex(), 1);
            }
        } else {
            Jyugemu_ReverseFlag_SetState(VS_PTR(self, 0xc), 0);
            stats = VsTitleStats();
            if (stats != 0) {
                TitleStats_AccumDistanceCounter(stats, GetDisplayBufferIndex(), 0);
            }
        }
        if (g_isCommHost == 1) {
            for (int i = 0; i < 4; i++) {
                if (g_carObjects[i] != 0) {
                    char *render = CarObject_GetRenderObj(g_carObjects[i]);
                    float *c0 = Path_LookupCheckpointOffset(VSMode_FrameUpdate_bss_806D12F4, RaceScene_PlayerSlots_bss_805D2B00[i], 0);
                    float *c1 = Path_LookupCheckpointOffset(VSMode_FrameUpdate_bss_806D12F4, RaceScene_PlayerSlots_bss_805D2B00[i], 1);
                    VsVec p = *(const VsVec *)(pool + 0x414);
                    p.x = c0[1];
                    p.z = c0[3];
                    VsVec q = *(const VsVec *)(pool + 0x420);
                    q.x = c1[1];
                    q.z = c1[3];
                    if (JObj_IsForwardDotBelowThreshold(render, &p, &q) == 1) {
                        fn_801B3BC8(VS_PTR(render, 0x248));
                    } else {
                        fn_801B3B7C(VS_PTR(render, 0x248));
                    }
                }
            }
        }
    }

    VS_INT(self, 0x1c) = 0;
    KartItem_UpdateShadowBillboardAndViewport(GetPlayerCarObject(), VS_PTR(self, 0x18), VS_INT(self, 0x1c));
    if (!lbl_806D12E8) {
        lbl_806D12E8 = 1;
    }
    Fog_UpdateFromCourseScene3D();
    PathManager_UpdateAll(VSMode_FrameUpdate_bss_806D12F4);
    if (VS_PTR(self, 0x4) != 0 && !LakituStart_UpdateCountdown(VS_PTR(self, 0x4))) {
        LakituStart_Dtor(VS_PTR(self, 0x4), 1);
        VS_PTR(self, 0x4) = 0;
    }
    Jyugemu_Flag_Tick(VS_PTR(self, 0x8));
    Jyugemu_ReverseFlag_Tick(VS_PTR(self, 0xc));
    LapBannerScene_UpdateAndDriveAnim(VS_PTR(self, 0x10));
    CourseEnvironment_UpdateAndCullZones_Timed(VS_PTR(self, 0x14));

    /* rank among the humans, and the gap to the neighbours */
    for (int i = 0; i < 4; i++) {
        if (g_carObjects[i] != 0) {
            char *render = CarObject_GetRenderObj(g_carObjects[i]);
            int n = 0;
            for (int j = 0; j < 4; j++) {
                if (i != j && g_carObjects[j] != 0 &&
                    VS_INT(CarObject_GetRenderObj(g_carObjects[j]), 0x23c) < VS_INT(render, 0x23c)) {
                    n++;
                }
            }
            VS_INT(render, 0x1bc) = n;
        }
    }
    for (int i = 0; i < 4; i++) {
        if (g_carObjects[i] != 0) {
            char *render = CarObject_GetRenderObj(g_carObjects[i]);
            if (VS_INT(render, 0x1bc) == 0) {
                VS_INT(render, 0x1b4) = -1;
                VS_INT(render, 0x1b0) = -1;
                for (int j = 0; j < 4; j++) {
                    if (g_carObjects[j] != 0) {
                        int gap = Race_CompareKartProgress(VSMode_FrameUpdate_bss_806D12F4, RaceScene_PlayerSlots_bss_805D2B00[i], RaceScene_PlayerSlots_bss_805D2B00[j]);
                        VS_INT(CarObject_GetRenderObj(g_carObjects[j]), 0x1b4) = gap;
                    }
                }
            } else {
                for (int j = 0; j < 4; j++) {
                    if (g_carObjects[j] != 0) {
                        if (VsRank(CarObject_GetRenderObj(g_carObjects[j])) == VsRank(render) - 1) {
                            VS_INT(render, 0x1b0) =
                                Race_CompareKartProgress(VSMode_FrameUpdate_bss_806D12F4, RaceScene_PlayerSlots_bss_805D2B00[j], RaceScene_PlayerSlots_bss_805D2B00[i]);
                        }
                    }
                }
            }
        }
    }

    CObj_LoadProjMatrix(VS_PTR(self, 0x18), &s_vsProj);
    CObj_ApplyScissor(VS_PTR(self, 0x18), &s_vsScissor);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(s_vsProj, s_vsScissor);

    if (g_rendererGateFlag == 1 && IsRaceStarted() == 1 && g_raceTimeRemaining > 0.0f) {
        float t;
        if (g_isCommHost == 1) {
            t = g_raceTimeRemaining - 0.016666668f;
        } else {
            t = VS_F32(RingBuffer_GetEntryHead(), 0xd0);
        }
        g_raceTimeRemaining = t;
        if ((float)(double)t <= 0.0f) {
            if (VS_U8(g_playerRenderObj, 0x2b8) == 0) {
                fn_80253BE4(VS_PTR(self, 0x24));
            }
            g_sceneTransitionTimer = 0xB4;
            g_raceTimeRemaining = 0.0f;
            fn_8016C554(0);
            fn_801B12A0();
        }
    }
    if (g_isCommHost == 1) {
        VS_F32(RingBuffer_GetEntryHead(), 0xd0) = g_raceTimeRemaining;
    }

    Tachometer_RenderDigits();
    HitMessageOverlay_FrameUpdate();
    HUD_SetCurrentLap(VS_PTR(self, 0x24), g_currentLap);
    fn_80253FD8(VS_PTR(self, 0x24), g_raceTimeRemaining);
    fn_80253EBC(VS_PTR(self, 0x24), 100.0f * CarObject_CalcSpeedRatio(GetPlayerCarObject()));
    fn_80253EC0(VS_PTR(self, 0x24), KartItem_GetCurrentSpeedWithBonus(GetPlayerCarObject()));
    fn_80253EC4(VS_PTR(self, 0x24), g_currentLapTime);
    fn_80253F2C(VS_PTR(self, 0x24), g_bestLapTime);
    HUD_SetRacePosition(VS_PTR(self, 0x24), g_finalRacePosition);
    fn_80253E18(VS_PTR(self, 0x24), VS_INT(g_playerRenderObj, 0x2cc));
    TransitionEffect_Tick(SINGLETON_INSTANCE(lbl_806D109C));
    if (!g_finalLapBannerShown && g_currentLap >= g_totalLaps) {
        g_finalLapBannerShown = 1;
        fn_80253DF0(VS_PTR(self, 0x24));
    }

    if (0.0f != g_raceTimeRemaining && g_raceResultCode == -2) {
        if (g_currentLap >= g_totalLaps + 1) {
            if (g_finalLapCoinJumpEnabled == 1) {
                CoinJumpFlasher_Toggle(GetPlayerCarObject());
            }
            lbl_806CF270 = 0;
            KartItem_OnFallOffOrDeath(g_carObjects[lbl_806CF140]);
            CoinJumpFlasher_SetArmed(g_carObjects[lbl_806CF140], 0);
            ItemSelect_Reset(g_itemSelects[lbl_806CF140], 0);
            g_finalRacePosition = VS_INT(g_playerRenderObj, 0x23c);
            RaceResult_StoreLatest(GetKartSlotCharId(VSMode_FrameUpdate_bss_806D12EC), g_finalRacePosition, g_bestLapTime,
                                   g_totalRaceTime);
            g_raceResultCode = RaceResult_InsertSortedRank(GetKartSlotCharId(VSMode_FrameUpdate_bss_806D12EC), g_finalRacePosition,
                                                           g_bestLapTime, g_totalRaceTime);
            SetRaceResultLatestPtr(REG_ARGS1((void *)g_raceResultCode)); /* r3 still holds the rank just stored */
            fn_80253D00(VS_PTR(self, 0x24));
            Object_SetByte10_Return1(VS_PTR(self, 0x18), 1);
            if (g_finalRacePosition == 0) {
                Jyugemu_Flag_SetKartDriver(VS_PTR(self, 0x8), g_playerRenderObj);
                fn_8016C554(1);
            } else {
                fn_8016C554(0);
            }
            CoinEvent_PlayResultSE(g_carObjects[lbl_806CF140], g_finalRacePosition);
            g_raceEnded = 1;
            g_lakituStartAnimDone = 0;
            VSMode_FrameUpdate_bss_806D1300++;
            stats = VsTitleStats();
            if (stats != 0) {
                RankLog_SetRaceResult(stats, GetDisplayBufferIndex(), g_finalRacePosition, (int)g_raceTimeRemaining);
            }
        } else if (g_lapChangePending) {
            if (g_finalLapBannerShown) {
                LapBannerScene_TriggerBannerAnim(VS_PTR(self, 0x10));
            } else {
                fn_8016C5CC();
            }
            stats = VsTitleStats();
            if (stats != 0) {
                TitleTracker_ResetPerRound(stats, GetDisplayBufferIndex(), g_currentLap - 1);
            }
            g_lapChangePending = 0;
        }
    } else if (VSMode_FrameUpdate_bss_806D1300 != 0) {
        VSMode_FrameUpdate_bss_806D1300++;
    }

    HUD_FrameUpdate(VS_PTR(self, 0x24));
    clItemBoxManager_Update(SINGLETON_INSTANCE(lbl_806D10D0));
    fn_8013A534();
    if (g_weatherSystem != 0) {
        fn_8016B32C(g_weatherSystem);
    }
    if (g_isCommHost) {
        /* host: publish each kart's next roulette value */
        for (int i = 0; i < 4; i++) {
            if (g_carObjects[i] != 0) {
                unsigned short next = VS_INT(g_itemSelects[i], 0x54) + 1;
                *(unsigned short *)(RingBuffer_GetKartSlot(i) + 0x20) = next;
            }
        }
    }
    if (!lbl_806D0051 && pad->Pressed(0x400) == 1) {
        return 4;
    }
    return -2;
}
#pragma use_lmw_stmw reset
#undef VS_PTR
#undef VS_INT
#undef VS_F32
#undef VS_U8
#pragma cplusplus off
C_REGION_BEGIN
#undef CObj_ApplyScissor
#undef CObj_LoadProjMatrix
#undef CalcSoundDirection
#undef CarObject_ApplyInput_AI
#undef CarObject_CalcSpeedRatio
#undef CarObject_FrameUpdate
#undef CarObject_GetRenderObj
#undef CarObject_GetTransformMatrix
#undef CarObject_SetPosition
#undef CoinEvent_PlayResultSE
#undef CoinJumpFlasher_SetArmed
#undef CoinJumpFlasher_Toggle
#undef CommBroadcast_ClearTable
#undef CommBroadcast_ScanForMySyncMatch
#undef CountPeersWithRole
#undef CourseEnvironment_UpdateAndCullZones_Timed
#undef DebugPrintf
#undef Fog_UpdateFromCourseScene3D
#undef Frame_UpdatePerFrameState
#undef GetCoinMilage
#undef GetDisplayBufferIndex
#undef GetInputManager
#undef GetKartSlotCharId
#undef GetPlayerCarObject
#undef GetRaceContextPtr
#undef HSD_RandSeedPtr
#undef HUD_FrameUpdate
#undef HUD_SetCurrentLap
#undef HUD_SetRacePosition
#undef HitMessageOverlay_FrameUpdate
#undef InputMgr_GetPlayer
#undef IsRaceStarted
#undef IsSyncReached
#undef ItemBox_ProcessPickup
#undef ItemObjectManager_PerFrameUpdate
#undef ItemObjectManager_Update
#undef ItemSelect_Reset
#undef ItemSelect_StartRouletteSpin
#undef JObj_IsForwardDotBelowThreshold
#undef Jyugemu_Flag_SetKartDriver
#undef Jyugemu_Flag_Tick
#undef Jyugemu_ReverseFlag_SetState
#undef Jyugemu_ReverseFlag_Tick
#undef KartItem_GetCurrentSpeedWithBonus
#undef KartItem_OnFallOffOrDeath
#undef KartItem_SetCarObjectField1c8Float
#undef KartItem_UpdateShadowBillboardAndViewport
#undef LakituStart_Dtor
#undef LakituStart_SetCountdownHoldFrames
#undef LakituStart_UpdateCountdown
#undef LapBannerScene_TriggerBannerAnim
#undef LapBannerScene_UpdateAndDriveAnim
#undef Live_IsConnectReady
#undef OSGetTime
#undef Object_SetByte10_Return1
#undef PCBComm_Process
#undef PathManager_RefreshFinishPositions
#undef PathManager_UpdateAll
#undef Path_LookupCheckpointOffset
#undef PcbSlot_ResetScratchAreas
#undef PlayStats_IncVsPeerCount
#undef PlayStats_IncVsPlay
#undef RaceResult_InsertSortedRank
#undef RaceResult_StoreLatest
#undef RaceSlot_GetDriverId
#undef Race_CompareKartProgress
#undef Race_PerFrameTickAndAudio
#undef Rand_SetSeedDebug
#undef RankLog_SetRaceResult
#undef RankingMgr_UpdatePositions
#undef ReplayRandCursor_Reset
#undef RingBuffer_GetEntryHead
#undef RingBuffer_GetKartSlot
#undef RingBuffer_GetRankSlot
#undef SetRaceResultLatestPtr
#undef SetSyncTarget
#undef SyncSlot_ApplyCourseChoice
#undef SyncSlot_GetHostSend
#undef SyncSlot_GetRecv
#undef Tachometer_RenderDigits
#undef Timer_Decrement
#undef TitleStats_AccumDistanceCounter
#undef TitleTracker_ResetPerRound
#undef TransitionEffect_Tick
#undef VIWaitForRetrace
#undef VfxSlotMgr_Update
#undef VoiceQueue_Clear
#undef __cvt_sll_flt
#undef __div2i
#undef clItemBoxManager_Update
#undef fn_8013A534
#undef fn_8016B32C
#undef fn_8016C554
#undef fn_8016C598
#undef fn_8016C5CC
#undef fn_8016C600
#undef fn_801B12A0
#undef fn_801B3B7C
#undef fn_801B3BC8
#undef fn_801B5C98
#undef fn_801DC69C
#undef fn_801DC6B4
#undef fn_801DC6CC
#undef fn_801DC6E4
#undef fn_801DC6FC
#undef fn_801DC714
#undef fn_801DC72C
#undef fn_801DC740
#undef fn_80208E30
#undef fn_8020AF08
#undef fn_8020B07C
#undef fn_80253BE4
#undef fn_80253D00
#undef fn_80253DF0
#undef fn_80253E18
#undef fn_80253EBC
#undef fn_80253EC0
#undef fn_80253EC4
#undef fn_80253F2C
#undef fn_80253FD8
#undef g_bestLapTime
#undef g_carObjects
#undef g_ccClass
#undef g_currentLap
#undef g_currentLapTime
#undef g_currentSceneState
#undef g_finalLapBannerShown
#undef g_finalLapCoinJumpEnabled
#undef g_finalRacePosition
#undef g_isCommHost
#undef g_itemSelects
#undef g_lakituStartAnimDone
#undef g_lapChangePending
#undef g_playerData
#undef g_playerRenderObj
#undef g_raceEnded
#undef g_raceResultCode
#undef g_raceTimeRemaining
#undef g_rendererGateFlag
#undef g_sceneTransitionTimer
#undef g_totalLaps
#undef g_totalRaceTime
#undef g_weatherSystem
#undef RaceScene_PlayerSlots_bss_805D2B00
#undef lbl_806792D8
#undef lbl_806CF140
#undef VSMode_FrameUpdate_data_806CF148
#undef lbl_806CF270
#undef lbl_806D0051
#undef lbl_806D109C
#undef lbl_806D10A0
#undef lbl_806D10D0
#undef lbl_806D1191
#undef lbl_806D12E8
#undef VSMode_FrameUpdate_bss_806D12EC
#undef VSMode_FrameUpdate_bss_806D12F0
#undef VSMode_FrameUpdate_bss_806D12F4
#undef VSMode_FrameUpdate_bss_806D12FC
#undef VSMode_FrameUpdate_bss_806D1300
#undef VSMode_FrameUpdate_bss_806D1310
#undef lbl_806D1314
#undef VSMode_FrameUpdate_bss_806D1318
#undef VSMode_FrameUpdate_bss_806D1319
#undef VSMode_FrameUpdate_bss_806D131C
#undef lbl_806D134C
#undef lbl_806D1350
#undef lbl_806D47A0
#undef lbl_806D47A4
#undef lbl_806D47A8
#undef lbl_806D47AC
#undef lbl_806D47B0
#undef lbl_806D47B4
#undef lbl_806D47B8
#undef lbl_806D47BC
#undef lbl_806D47C0
#undef lbl_806D47C8
#undef memset
#undef race_result_handler

/* ==== BtMode_Dtor ==== */
C_REGION_END
#pragma cplusplus on
#define AI_SystemDtor AI_SystemDtor_p1
#define ClRomTable_PurgeAll ClRomTable_PurgeAll_p1
#define CourseBgm_Free CourseBgm_Free_p1
#define CourseEnvironment_Dtor CourseEnvironment_Dtor_p1
#define HitMessageOverlay_Destroy HitMessageOverlay_Destroy_p1
#define ItemObjectManager_Reset ItemObjectManager_Reset_p1
#define Jyugemu_Flag_Dtor Jyugemu_Flag_Dtor_p1
#define Jyugemu_ReverseFlag_Dtor Jyugemu_ReverseFlag_Dtor_p1
#define LakituStart_Dtor LakituStart_Dtor_p1
#define LapBannerScene_Dtor LapBannerScene_Dtor_p1
#define PathParticipantArray_Dtor PathParticipantArray_Dtor_p1
#define Release Release_p1
#define SceneDrawList_Reset SceneDrawList_Reset_p1
#define SetActiveCamera SetActiveCamera_p1
#define SetCourseScene3D SetCourseScene3D_p1
#define SetPlayerCarObject SetPlayerCarObject_p1
#define SetResourceLoadingFlag SetResourceLoadingFlag_p1
#define Tachometer_Destroy Tachometer_Destroy_p1
#define VfxSlotMgr_Shutdown VfxSlotMgr_Shutdown_p1
#define clRom_PurgeAll clRom_PurgeAll_p1
#define fn_8013A6F8 fn_8013A6F8_p1
#define fn_8016C634 fn_8016C634_p1
#define fn_801B6B94 fn_801B6B94_p1
#define fn_80208FE4 fn_80208FE4_p1
#define fn_8020AF08 fn_8020AF08_p1
#define fn_80254134 fn_80254134_p1
#define g_currentSceneState g_currentSceneState_p1
#define g_weatherSystem g_weatherSystem_p1
#define VSMode_FrameUpdate_data_8040E734 lbl_8040E734_p1
#define GameModeBase_vtable_8040E76C lbl_8040E76C_p1
#define lbl_806D129C lbl_806D129C_p1
#define VSMode_FrameUpdate_bss_806D12F4 lbl_806D12F4_p1
#define VSMode_FrameUpdate_bss_806D12F8 lbl_806D12F8_p1
#define VSMode_FrameUpdate_rodata_80320960 ((const char *)VSMode_FrameUpdate_rodata_80320960)
#include "game/BtMode_DtorPrivate.h"
extern "C" {
extern void *g_weatherSystem;
extern int g_currentSceneState, lbl_806D129C;
extern void *VSMode_FrameUpdate_bss_806D12F4;
extern RefObject162 *VSMode_FrameUpdate_bss_806D12F8;

extern int VSMode_FrameUpdate_data_8040E734[], GameModeBase_vtable_8040E76C[];
void fn_801B6B94();
void fn_8016C634(void *, int);
void fn_8020AF08(void *, int);
void fn_80254134(void *, int);

void Tachometer_Destroy();
void HitMessageOverlay_Destroy();





}
static inline void baseDtor(BtModeView *p) {
    if (p) p->vt = GameModeBase_vtable_8040E76C;
}
#pragma use_lmw_stmw on
extern "C" BtModeView *BtMode_Dtor(BtModeView *self, short deleting) {
    const char *messages = VSMode_FrameUpdate_rodata_80320960;
    if (self) {
        self->vt = VSMode_FrameUpdate_data_8040E734;
        fn_801B6B94();
        lbl_806D129C = 0;
        if (g_currentSceneState != 0x2a) {
            if (g_weatherSystem) {
                fn_8016C634(g_weatherSystem, 1);
                g_weatherSystem = 0;
            }
            SetActiveCamera(0, 0);
            if (self->field34) {
                fn_8020AF08(self->field34, 1);
                self->field34 = 0;
            }
            ProcessSystemTick((int)messages + 0x4e4);
            AI_SystemDtor(self->ai, 1);
            fn_80208FE4(self->system, 1);
            ProcessSystemTick((int)messages + 0x4f4);
            for (int i=0; i<4; ++i) {
                if (g_itemSelects[i]) ItemSelect_Dtor(g_itemSelects[i], 1);
                g_itemSelects[i] = 0;
            }
            Tachometer_Destroy();
            HitMessageOverlay_Destroy();
            ProcessSystemTick((int)messages + 0x500);
            fn_80254134(self->field24, 1);
            delete self->child;
            LakituStart_Dtor(self->start, 1);
            Jyugemu_Flag_Dtor(self->flag, 1);
            Jyugemu_ReverseFlag_Dtor(self->reverseFlag, 1);
            LapBannerScene_Dtor(self->banner, 1);
            PathParticipantArray_Dtor(VSMode_FrameUpdate_bss_806D12F4, 1);
            ProcessSystemTick((int)messages + 0x524);
            for (int i=0; i<4; ++i) {
                if (g_carObjects[i]) delete g_carObjects[i];
                g_carObjects[i] = 0;
            }
            if (self->child20) delete self->child20;
            CourseEnvironment_Dtor(self->environment, 1);
            ProcessSystemTick((int)messages + 0x548);
            if (VSMode_FrameUpdate_bss_806D12F8) {
                Release(VSMode_FrameUpdate_bss_806D12F8);
                VSMode_FrameUpdate_bss_806D12F8 = 0;
            }
            ItemObjectManager_Reset();
            VfxSlotMgr_Shutdown();
            RankingTable_Init(GetRaceContextPtr());
            ClRomTable_PurgeAll();
            self->start = 0;
            self->flag = 0;
            self->reverseFlag = 0;
            self->banner = 0;
            VSMode_FrameUpdate_bss_806D12F4 = 0;
            self->child = 0;
            self->environment = 0;
            SetPlayerCarObject(0);
            delete lbl_806D10D0;
            lbl_806D10D0 = 0;
            fn_8013A6F8();
            g_raceCamera = 0;
            delete lbl_806D109C;
            lbl_806D109C = 0;
            CourseBgm_Free();
            SceneDrawList_Reset();
            ProcessSystemTick((int)messages + 0x55c);
            delete g_courseData[0];
            g_courseData[0] = 0;
            SetResourceLoadingFlag(0);
            clRom_PurgeAll();
            SetCourseScene3D(0);
            ProcessSystemTick((int)messages + 0x578);
        }
        baseDtor(self);
        if (deleting > 0) MemoryManager_TimedFree(self);
    }
    return self;
}
#pragma use_lmw_stmw reset
#undef AI_SystemDtor
#undef ClRomTable_PurgeAll
#undef CourseBgm_Free
#undef CourseEnvironment_Dtor
#undef HitMessageOverlay_Destroy
#undef ItemObjectManager_Reset
#undef Jyugemu_Flag_Dtor
#undef Jyugemu_ReverseFlag_Dtor
#undef LakituStart_Dtor
#undef LapBannerScene_Dtor
#undef PathParticipantArray_Dtor
#undef Release
#undef SceneDrawList_Reset
#undef SetActiveCamera
#undef SetCourseScene3D
#undef SetPlayerCarObject
#undef SetResourceLoadingFlag
#undef Tachometer_Destroy
#undef VfxSlotMgr_Shutdown
#undef clRom_PurgeAll
#undef fn_8013A6F8
#undef fn_8016C634
#undef fn_801B6B94
#undef fn_80208FE4
#undef fn_8020AF08
#undef fn_80254134
#undef g_currentSceneState
#undef g_weatherSystem
#undef VSMode_FrameUpdate_data_8040E734
#undef GameModeBase_vtable_8040E76C
#undef lbl_806D129C
#undef VSMode_FrameUpdate_bss_806D12F4
#undef VSMode_FrameUpdate_bss_806D12F8
#undef VSMode_FrameUpdate_rodata_80320960
#pragma cplusplus off
C_REGION_BEGIN

/* .data 0x8040E728..0x8040E748 (RTTI + VSMode vtable), then VSMode_Init's switch
 * table (compiler-generated), then the base vtable 0x8040E76C. */
extern char VSMode_FrameUpdate_data_806CF150[], VSMode_FrameUpdate_data_806CF158[];
extern void RaceScene_RenderFrame();
extern void dtor_800A0688();
void *sdata_806CEFE0_data_8040E728[3] = { (void *)&VSMode_FrameUpdate_data_806CF150, (void *)0x0, (void *)0x0 };
void *VSMode_FrameUpdate_data_8040E734[5] = {
    (void *)&VSMode_FrameUpdate_data_806CF158, (void *)0x0, (void *)&BtMode_Dtor,
    (void *)&VSMode_FrameUpdate, (void *)&RaceScene_RenderFrame
};

/* ==== VSMode_Init ==== */
#define AI_GetItemList AI_GetItemList_p2
#define AI_SystemInit AI_SystemInit_p2
#define Alloc Alloc_p2
#define CObj_UpdatePerspParam CObj_UpdatePerspParam_p2
#define Camera_Create Camera_Create_p2
#define CarObject_GetRenderObj CarObject_GetRenderObj_p2
#define CarObject_GetTransformMatrix CarObject_GetTransformMatrix_p2
#define CarObject_Init CarObject_Init_p2
#define CoinSystem_Init CoinSystem_Init_p2
#define CommBroadcast_SetKartRankNibble CommBroadcast_SetKartRankNibble_p2
#define CourseBgm_Load CourseBgm_Load_p2
#define CourseData_GetDefaultPathKey_Safe CourseData_GetDefaultPathKey_Safe_p2
#define CourseData_GetOrCreate CourseData_GetOrCreate_p2
#define CourseObjectManager_Init CourseObjectManager_Init_p2
#define DMAChannelManager_Init DMAChannelManager_Init_p2
#define DebugPrintf DebugPrintf_p2
#define FinalLapBanner_Init FinalLapBanner_Init_p2
#define GetCourseBgmEntry GetCourseBgmEntry_p2
#define GetCourseDataPtr GetCourseDataPtr_p2
#define GetCourseStartYaw GetCourseStartYaw_p2
#define GetEnemyParam GetEnemyParam_p2
#define GetKartModelNameEntry GetKartModelNameEntry_p2
#define GetKartSlotCharId GetKartSlotCharId_p2
#define GetRaceContextPtr GetRaceContextPtr_p2
#define GetStartPosition GetStartPosition_p2
#define HSD_LObjLoadDesc HSD_LObjLoadDesc_p2
#define HSD_RandSeedPtr HSD_RandSeedPtr_p2
#define HUD_Init HUD_Init_p2
#define HUD_RegisterOverlay HUD_RegisterOverlay_p2
#define HUD_SetTotalLaps HUD_SetTotalLaps_p2
#define HitMessageOverlay_Init HitMessageOverlay_Init_p2
#define InputManager_Init InputManager_Init_p2
#define IsTimerModeEnabled IsTimerModeEnabled_p2
#define ItemObjectManager_Init ItemObjectManager_Init_p2
#define ItemSelect_AddSlotItem ItemSelect_AddSlotItem_p2
#define ItemSelect_GetSlotItemId ItemSelect_GetSlotItemId_p2
#define ItemSelect_Init ItemSelect_Init_p2
#define Jyugemu_Flag_Ctor Jyugemu_Flag_Ctor_p2
#define Jyugemu_ReverseFlag_Ctor Jyugemu_ReverseFlag_Ctor_p2
#define KartItem_SetField358 KartItem_SetField358_p2
#define KartItem_SetShortArray34a KartItem_SetShortArray34a_p2
#define LakituStart_Init LakituStart_Init_p2
#define LakituStart_SetCountdownHoldFrames LakituStart_SetCountdownHoldFrames_p2
#define MemoryManager_TimedFree MemoryManager_TimedFree_p2
#define OSGetTime OSGetTime_p2
#define PathManager_Init PathManager_Init_p2
#define PathManager_RegisterCarObject PathManager_RegisterCarObject_p2
#define PreloadEffectResources PreloadEffectResources_p2
#define PreloadItemResources PreloadItemResources_p2
#define PreloadResource PreloadResource_p2
#define ProcessSystemTick ProcessSystemTick_p2
#define RaceScene_GetPerspFovyForCup RaceScene_GetPerspFovyForCup_p2
#define RaceSlot_InitSlot RaceSlot_InitSlot_p2
#define RankingTable_Init RankingTable_Init_p2
#define Scene3D_GetCameraPos Scene3D_GetCameraPos_p2
#define Scene3D_Init Scene3D_Init_p2
#define Scene3D_SetupProjection Scene3D_SetupProjection_p2
#define SetActiveCamera SetActiveCamera_p2
#define SetCourseScene3D SetCourseScene3D_p2
#define SetPlayerCarObject SetPlayerCarObject_p2
#define SetResourceLoadingFlag SetResourceLoadingFlag_p2
#define SoundChannels_ClearAll SoundChannels_ClearAll_p2
#define SoundDriver_GetOrCreate SoundDriver_GetOrCreate_p2
#define SyncSlot_GetHostSend SyncSlot_GetHostSend_p2
#define SyncSlot_GetRecv SyncSlot_GetRecv_p2
#define Tachometer_Init Tachometer_Init_p2
#define TitleTracker_OnRaceStart_Stub TitleTracker_OnRaceStart_Stub_p2
#define TransitionEffect_GetOrCreate TransitionEffect_GetOrCreate_p2
#define VSAI VSAI_p2
#define VSCamera VSCamera_p2
#define VSCar VSCar_p2
#define VSCollision VSCollision_p2
#define VSFinalLap VSFinalLap_p2
#define VSFinalObject VSFinalObject_p2
#define VSFlag VSFlag_p2
#define VSHud VSHud_p2
#define VSInput VSInput_p2
#define VSItems VSItems_p2
#define VSLakitu VSLakitu_p2
#define VSOwner VSOwner_p2
#define VSPath VSPath_p2
#define VSPeer VSPeer_p2
#define VSRaceRow VSRaceRow_p2
#define VSReverse VSReverse_p2
#define VSScene VSScene_p2
#define VSWeather VSWeather_p2
#define VS_MODE VS_MODE_p2
#define VoiceSystem_BindKartCarObject VoiceSystem_BindKartCarObject_p2
#define VoiceSystem_SetCheckpointsForTotalLaps VoiceSystem_SetCheckpointsForTotalLaps_p2
#define WeatherSystem_Init WeatherSystem_Init_p2
#define clEnemyParam_FillItemListIds clEnemyParam_FillItemListIds_p2
#define fn_802090A8 fn_802090A8_p2
#define fn_8020B234 fn_8020B234_p2
#define fn_8023DBEC fn_8023DBEC_p2
#define fn_80253EB8 fn_80253EB8_p2
#define g_bestLapTime g_bestLapTime_p2
#define g_carObjects g_carObjects_p2
#define g_ccClass g_ccClass_p2
#define g_cupId g_cupId_p2
#define g_currentLap g_currentLap_p2
#define g_currentLapTime g_currentLapTime_p2
#define g_finalLapBannerShown g_finalLapBannerShown_p2
#define g_finalRacePosition g_finalRacePosition_p2
#define g_gameMode g_gameMode_p2
#define g_humanPlayerCount g_humanPlayerCount_p2
#define g_isCommHost g_isCommHost_p2
#define g_itemSelects g_itemSelects_p2
#define g_kartStartSlot g_kartStartSlot_p2
#define g_lakituStartAnimDone g_lakituStartAnimDone_p2
#define g_lapBonusTimeDelta g_lapBonusTimeDelta_p2
#define g_lapChangePending g_lapChangePending_p2
#define g_localPcbRole g_localPcbRole_p2
#define g_longRoundFlag g_longRoundFlag_p2
#define g_namCamFlag g_namCamFlag_p2
#define g_objCollChecker g_objCollChecker_p2
#define g_playerRenderObj g_playerRenderObj_p2
#define g_raceCamera g_raceCamera_p2
#define g_raceEnded g_raceEnded_p2
#define g_raceFrameCounterLo2digits g_raceFrameCounterLo2digits_p2
#define g_raceHud g_raceHud_p2
#define g_raceRankingPathObject g_raceRankingPathObject_p2
#define g_raceResultCode g_raceResultCode_p2
#define g_raceTimeRemaining g_raceTimeRemaining_p2
#define g_reverseRoundFlag g_reverseRoundFlag_p2
#define g_roundIndex g_roundIndex_p2
#define g_sceneTransitionTimer g_sceneTransitionTimer_p2
#define g_totalLaps g_totalLaps_p2
#define g_totalRaceTime g_totalRaceTime_p2
#define g_weatherSystem g_weatherSystem_p2
#define jumptable_8040E748 jumptable_8040E748_p2
#define lbl_80598A60 lbl_80598A60_p2
#define PCBCheckRecv_bss_805A6154 lbl_805A6154_p2
#define RaceScene_PlayerSlots_bss_805D2B00 lbl_805D2B00_p2
#define lbl_806CF110 lbl_806CF110_p2
#define lbl_806CF140 lbl_806CF140_p2
#define VSMode_Init_data_806CF144 lbl_806CF144_p2
#define VSMode_FrameUpdate_data_806CF148 lbl_806CF148_p2
#define lbl_806D1050 lbl_806D1050_p2
#define lbl_806D10A0 lbl_806D10A0_p2
#define lbl_806D1264 lbl_806D1264_p2
#define lbl_806D129C lbl_806D129C_p2
#define lbl_806D12E8 lbl_806D12E8_p2
#define VSMode_FrameUpdate_bss_806D12EC lbl_806D12EC_p2
#define VSMode_FrameUpdate_bss_806D12F0 lbl_806D12F0_p2
#define VSMode_FrameUpdate_bss_806D12F4 lbl_806D12F4_p2
#define VSMode_FrameUpdate_bss_806D12F8 lbl_806D12F8_p2
#define VSMode_FrameUpdate_bss_806D12FC lbl_806D12FC_p2
#define VSMode_FrameUpdate_bss_806D1300 lbl_806D1300_p2
#define VSMode_Init_bss_806D1304 lbl_806D1304_p2
#define VSMode_Init_bss_806D1308 lbl_806D1308_p2
#define VSMode_FrameUpdate_bss_806D1318 lbl_806D1318_p2
#define VSMode_FrameUpdate_bss_806D1319 lbl_806D1319_p2
#define VSMode_FrameUpdate_bss_806D131C lbl_806D131C_p2
#define lbl_806D47A4 lbl_806D47A4_p2
#define lbl_806D47A8 lbl_806D47A8_p2
#define lbl_806D47AC lbl_806D47AC_p2
#define lbl_806D47C0 lbl_806D47C0_p2
#define lbl_806D47D0 lbl_806D47D0_p2
/* VSMode_Init in C++. Layouts describe only the bytes this caller touches. */
C_REGION_END
#pragma cplusplus on
void* operator new(size_t);
void operator delete(void*);

struct VSInput { unsigned char bytes[0x37C]; VSInput(); };
struct VSCamera { unsigned char bytes[0x2C]; VSCamera ARGS_ORDER((float, int, float, int, void*), (int, int, void*, float, float)); };
struct VSCar {
    unsigned char prefix[0x104]; void* itemSelect; unsigned char suffix[0x10];
    VSCar(int, int, int, int, unsigned char, int, int, unsigned char, float, float, float);
};
struct VSPath {
    unsigned char bytes[0x4E8];
    VSPath(void*, VSCar*, void*, float*, float*, float*);
};
struct VSLakitu {
    unsigned char bytes[0x58];
    VSLakitu(void*, int, float, float, float);
};
struct VSScene { unsigned char bytes[0x3084]; VSScene(void*); };
struct VSFlag { unsigned char bytes[0xC]; VSFlag(VSScene*); };
struct VSReverse { unsigned char bytes[0x14]; VSReverse(void*); };
struct VSFinalLap { unsigned char bytes[0x10]; VSFinalLap(void*); };
struct VSCollision { unsigned char bytes[0x18]; VSCollision(); };
struct VSAI { unsigned char bytes[4]; VSAI(VSPath*, VSCollision*, int); };
struct VSHud { unsigned char bytes[0x80]; VSHud(VSPath*); };
struct VSItems { unsigned char bytes[0x88]; VSItems(int, unsigned char); };
struct VSWeather { unsigned char bytes[0x1B4]; VSWeather(unsigned char); };
struct VSFinalObject { unsigned char bytes[0x24]; VSFinalObject(int); };
struct VSOwner {
    void* unseen0;
    VSLakitu* lakitu;
    VSFlag* flag;
    VSReverse* reverse;
    VSFinalLap* finalLap;
    VSInput* input;
    VSScene* scene;
    void* unseen1C;
    VSCamera* camera;
    VSHud* hud;
    void* unseen28;
    VSAI* ai;
    VSCollision* collision;
    VSFinalObject* finalObject;
};
struct VSPeer {
    BITFIELDS3(unsigned char teamTop:1, unsigned char teamId:3, unsigned char teamLow:4)
    unsigned char unknown1, unknown2, cameraFlags;
    BITFIELDS2(unsigned char charId:4, unsigned char charLow:4)
    unsigned char unknown5, tuning;
    unsigned char unknown7[9];
    unsigned short items[3];
    unsigned short shorts16[3];
    unsigned char remainder[0xA3C - 0x1C];
};
struct VSHostFlags { BITFIELDS2(unsigned char ready:1, unsigned char rest:7) };
struct VSRaceRow { signed char laps; unsigned char pad[3]; float remaining, bonus; };

extern "C" {

extern unsigned char lbl_80598A60[];
extern VSPeer PCBCheckRecv_bss_805A6154[];
extern VSCar* g_carObjects[];
extern VSItems* g_itemSelects[];
extern int RaceScene_PlayerSlots_bss_805D2B00[];
extern unsigned char VS_MODE[];
extern const float lbl_806D47A4, lbl_806D47A8, lbl_806D47AC, lbl_806D47C0, lbl_806D47D0;
extern int g_cupId, g_longRoundFlag, g_reverseRoundFlag, g_localPcbRole, g_ccClass;
extern int lbl_806CF110, lbl_806CF140, VSMode_Init_data_806CF144, lbl_806D129C, VSMode_FrameUpdate_bss_806D12F0;
extern int VSMode_FrameUpdate_bss_806D12EC, VSMode_FrameUpdate_bss_806D12FC, lbl_806D1050, g_kartStartSlot;
extern int g_sceneTransitionTimer, g_finalRacePosition, g_currentLap, g_raceResultCode;
extern int VSMode_Init_bss_806D1304, VSMode_Init_bss_806D1308, VSMode_FrameUpdate_bss_806D1300, g_totalLaps;
extern int g_raceFrameCounterLo2digits, g_roundIndex, g_gameMode, g_humanPlayerCount;
extern unsigned char g_isCommHost, g_namCamFlag, g_lakituStartAnimDone, g_raceEnded;
extern unsigned char g_finalLapBannerShown, g_lapChangePending, VSMode_FrameUpdate_data_806CF148, lbl_806D12E8;
extern unsigned char VSMode_FrameUpdate_bss_806D1318, VSMode_FrameUpdate_bss_806D1319, VSMode_FrameUpdate_bss_806D131C[4], lbl_806D1264[3];
extern float g_bestLapTime, g_currentLapTime, g_totalRaceTime, g_raceTimeRemaining, g_lapBonusTimeDelta;
extern int* HSD_RandSeedPtr;
extern void* lbl_806D10A0;
extern void* VSMode_FrameUpdate_bss_806D12F8;
extern void* g_playerRenderObj;
extern VSCamera* g_raceCamera;
extern VSCollision* g_objCollChecker;
extern VSHud* g_raceHud;
extern VSWeather* g_weatherSystem;
extern VSPath* VSMode_FrameUpdate_bss_806D12F4;
extern VSPath* g_raceRankingPathObject;

void ProcessSystemTick(const char*);
unsigned char* SyncSlot_GetRecv();
unsigned char* SyncSlot_GetHostSend();
void SetResourceLoadingFlag(int);
void DMAChannelManager_Init();
void TransitionEffect_GetOrCreate();
void CourseData_GetOrCreate(int, int, int);
void* GetCourseDataPtr();
void* HSD_LObjLoadDesc(void*);
void SetActiveCamera(int, VSCamera*);
void SoundChannels_ClearAll();
void ItemObjectManager_Init();
void CourseObjectManager_Init();
void* GetRaceContextPtr();
void RankingTable_Init(void*);
void* GetCourseBgmEntry();
void SoundDriver_GetOrCreate(void*);
void CoinSystem_Init(int, int);
void TitleTracker_OnRaceStart_Stub(void*);
void DebugPrintf(const char*, ...);
void RaceSlot_InitSlot(int, int, int, int, int);
int GetStartPosition(int, float*, float*, float*);
float GetCourseStartYaw();
int GetKartSlotCharId(int);
void* CarObject_GetRenderObj(VSCar*);
float* CarObject_GetTransformMatrix(VSCar*);
void KartItem_SetShortArray34a(void*, unsigned short*);
void KartItem_SetField358(void*, int);
void VoiceSystem_BindKartCarObject(int, VSCar*);
void SetPlayerCarObject(VSCar*);
void* CourseData_GetDefaultPathKey_Safe();
int PathManager_RegisterCarObject(VSPath*, float*, float*, float*, VSCar*, void*, int);
void LakituStart_SetCountdownHoldFrames(VSLakitu*, int);
void** GetKartModelNameEntry(int, int);
void Scene3D_GetCameraPos(VSScene*, float*, float*);
void Scene3D_SetupProjection(VSScene*, float, float);
float RaceScene_GetPerspFovyForCup();
void CObj_UpdatePerspParam(VSScene*, float);
void CommBroadcast_SetKartRankNibble(int, int);
void Tachometer_Init();
void HitMessageOverlay_Init();
void HUD_RegisterOverlay(VSHud*, int, int);
int IsTimerModeEnabled();
void fn_80253EB8(VSHud*, float);
void ItemSelect_AddSlotItem(VSItems*, int, int);
unsigned char ItemSelect_GetSlotItemId(VSItems*, int);
void SetCourseScene3D(VSScene*);
void HUD_SetTotalLaps(VSHud*, int);
void CourseBgm_Load();
void PreloadEffectResources(int);
void PreloadItemResources(int);
int fn_8023DBEC(int);
void PreloadResource(int);
void* GetEnemyParam();
void clEnemyParam_FillItemListIds(void*, int, int, int);
int* AI_GetItemList(void*, int, int, int, int);
unsigned long long OSGetTime();
void VoiceSystem_SetCheckpointsForTotalLaps(int);

#pragma use_lmw_stmw on
/* Small getters: their results are inline temps, numbered above every optimizer
 * temp, so they are coloured first (cc takes r20 in the car loop; row keeps r4). */
static inline int VS_cc() { return g_ccClass; }
static inline VSRaceRow (*VS_row(int cup))[3][2] { return (VSRaceRow (*)[3][2])VS_MODE + cup; }

void VSMode_Init(void* self_)
{
    VSOwner* self = (VSOwner*)self_;
    char* pool = (char*)VSMode_FrameUpdate_rodata_80320960;
    ProcessSystemTick(pool + 0x588);
    HSD_RandSeedPtr = &VSMode_FrameUpdate_bss_806D12F0;
    *HSD_RandSeedPtr = SyncSlot_GetRecv()[0x1B];
    lbl_806D129C = 0;
    SetResourceLoadingFlag(0);
    DMAChannelManager_Init();
    TransitionEffect_GetOrCreate();
    ProcessSystemTick(pool + 0x59C);
    self->input = new VSInput;
    ProcessSystemTick(pool + 0x5B8);
    CourseData_GetOrCreate(g_cupId, g_longRoundFlag, g_reverseRoundFlag);
    VSMode_FrameUpdate_bss_806D12F8 = HSD_LObjLoadDesc(GetCourseDataPtr());
    self->camera = new VSCamera ARGS_ORDER((lbl_806D47AC, 0x100, lbl_806D47A8, 0x100, VSMode_FrameUpdate_bss_806D12F8), (0x100, 0x100, VSMode_FrameUpdate_bss_806D12F8, lbl_806D47AC, lbl_806D47A8));
    SetActiveCamera(0, self->camera);
    g_raceCamera = self->camera;
    ProcessSystemTick(pool + 0x5C4);
    SoundChannels_ClearAll();
    ItemObjectManager_Init();
    CourseObjectManager_Init();
    ProcessSystemTick(pool + 0x5D0);
    RankingTable_Init(GetRaceContextPtr());
    SoundDriver_GetOrCreate(GetCourseBgmEntry());
    CoinSystem_Init(0, 2);

    VSPeer* table = PCBCheckRecv_bss_805A6154;
    VSMode_FrameUpdate_bss_806D12FC = 0;
    lbl_806CF140 = (signed char)lbl_80598A60[0x21] - 1;
    VSMode_Init_data_806CF144 = g_localPcbRole - 2;
    int i;
    int peers = 0;
    for (i = 0; i < 4; ++i)
        if (table[i].teamId ==
            table[lbl_806CF140].teamId)
            ++peers;
    if (peers == 4 && g_isCommHost == 1)
        TitleTracker_OnRaceStart_Stub(lbl_806D10A0 == 0 ? 0 : lbl_806D10A0);
    ProcessSystemTick(pool + 0x5F4);
    DebugPrintf(pool + 0x608, lbl_806CF140, VSMode_Init_data_806CF144, peers);
    signed char* packet = (signed char*)SyncSlot_GetRecv();
    peers = 4 - peers;
    for (i = 0; i < peers; ++i)
        RaceSlot_InitSlot(i, 6, packet[i + 0x15], 1, 0);
    for (i = 0; i < 4; ++i)
        if (table[i].teamId ==
            table[lbl_806CF140].teamId && i == lbl_806CF140)
            VSMode_FrameUpdate_bss_806D12EC = packet[i + 9];
    g_kartStartSlot = VSMode_FrameUpdate_bss_806D12EC;
    ProcessSystemTick(pool + 0x62C);

    for (i = 0; i < 4; ++i) {
        VSPeer* peer = &table[i];
        if (peer->teamId == table[lbl_806CF140].teamId) {
            unsigned char human;
            int cameraPeer;
            int slot;
            int lap;
            slot = packet[i + 9];
            human = 0;
            lap = packet[i + 0x11];
            cameraPeer = -1;
            if (i == lbl_806CF140) human = 1;
            if ((peer->cameraFlags >> 5) & 1) cameraPeer = i;
            lbl_806D1050 = lap;
            RaceSlot_InitSlot(slot, i, peer->charId, 1, 0);
            DebugPrintf(pool + 0x638, i, slot, i, peer->charId);
            float x, z;
            GetStartPosition(slot, &x, 0, &z);
            g_carObjects[i] = new VSCar(i, GetKartSlotCharId(slot), VS_cc(),
                (peer->tuning >> 1) & 3, human, -1, 1, 0, x, z, GetCourseStartYaw());
            KartItem_SetShortArray34a(CarObject_GetRenderObj(g_carObjects[i]), peer->shorts16);
            if (g_namCamFlag)
                KartItem_SetField358(CarObject_GetRenderObj(g_carObjects[i]), cameraPeer);
            VoiceSystem_BindKartCarObject(slot, g_carObjects[i]);
        } else {
            g_carObjects[i] = 0;
        }
    }
    ProcessSystemTick(pool + 0x65C);
    g_playerRenderObj = CarObject_GetRenderObj(g_carObjects[lbl_806CF140]);
    SetPlayerCarObject(g_carObjects[lbl_806CF140]);
    *(int*)((unsigned char*)g_playerRenderObj + 0x238) = 1;

    for (i = 0; i < 4; ++i) {
        if (g_carObjects[i]) {
            float* matrix = CarObject_GetTransformMatrix(g_carObjects[i]);
            if (!VSMode_FrameUpdate_bss_806D12F4) {
                VSMode_FrameUpdate_bss_806D12F4 = new VSPath(CourseData_GetDefaultPathKey_Safe(),
                    g_carObjects[i], CarObject_GetRenderObj(g_carObjects[i]),
                    matrix + 12, matrix + 13, matrix + 14);
                RaceScene_PlayerSlots_bss_805D2B00[i] = 0;
            } else {
                RaceScene_PlayerSlots_bss_805D2B00[i] = PathManager_RegisterCarObject(VSMode_FrameUpdate_bss_806D12F4,
                    matrix + 12, matrix + 13, matrix + 14, g_carObjects[i],
                    CarObject_GetRenderObj(g_carObjects[i]), -1);
            }
        }
    }
    ProcessSystemTick(pool + 0x66C);
    if (SyncSlot_GetHostSend())
        ((VSHostFlags*)(SyncSlot_GetHostSend() + 2))->ready = 0;
    self->lakitu = new VSLakitu(pool + 0x684, VSMode_FrameUpdate_bss_806D12EC,
        lbl_806D47A4, lbl_806D47A4, lbl_806D47A4);
    LakituStart_SetCountdownHoldFrames(self->lakitu, 0x4E20);
    self->scene = new VSScene(*GetKartModelNameEntry(GetKartSlotCharId(VSMode_FrameUpdate_bss_806D12EC), -1));
    self->flag = new VSFlag(self->scene);
    self->reverse = new VSReverse(g_playerRenderObj);
    self->finalLap = new VSFinalLap(g_playerRenderObj);
    float projectionX, projectionZ;
    Scene3D_GetCameraPos(self->scene, &projectionX, &projectionZ);
    projectionX += lbl_806D47D0;
    Scene3D_SetupProjection(self->scene, projectionX, projectionZ);
    CObj_UpdatePerspParam(self->scene, RaceScene_GetPerspFovyForCup());
    ProcessSystemTick(pool + 0x698);
    self->collision = new VSCollision;
    g_objCollChecker = self->collision;
    self->ai = new VSAI(VSMode_FrameUpdate_bss_806D12F4, self->collision, 0);
    ProcessSystemTick(pool + 0x6AC);
    g_sceneTransitionTimer = -1;
    if (g_isCommHost)
        for (int i = 0; i < 4; ++i) CommBroadcast_SetKartRankNibble(i, i);
    ProcessSystemTick(pool + 0x6C8);
    Tachometer_Init();
    HitMessageOverlay_Init();
    self->hud = new VSHud(VSMode_FrameUpdate_bss_806D12F4);
    g_raceHud = self->hud;
    HUD_RegisterOverlay(self->hud, 6, 0);
    HUD_RegisterOverlay(self->hud, 3, 0);
    HUD_RegisterOverlay(self->hud, 5, 0);
    HUD_RegisterOverlay(self->hud, 1, 0);
    HUD_RegisterOverlay(self->hud, 2, 0);
    HUD_RegisterOverlay(self->hud, 10, 0);
    HUD_RegisterOverlay(self->hud, 12, 0);
    HUD_RegisterOverlay(self->hud, 11, 0);
    HUD_RegisterOverlay(self->hud, 7, 0);
    HUD_RegisterOverlay(self->hud, 0, 0);
    HUD_RegisterOverlay(self->hud, 15, 0);
    HUD_RegisterOverlay(self->hud, 16, 0);
    HUD_RegisterOverlay(self->hud, 14, 0);
    if (IsTimerModeEnabled() == 1) HUD_RegisterOverlay(self->hud, 4, 0);
    HUD_RegisterOverlay(self->hud, 13, 0);
    fn_80253EB8(self->hud, lbl_806D47C0);
    HUD_RegisterOverlay(self->hud, 8, 0);
    HUD_RegisterOverlay(self->hud, 9, 0);
    HUD_RegisterOverlay(self->hud, 21, 0);
    HUD_RegisterOverlay(self->hud, 22, 0);
    ProcessSystemTick(pool + 0x6D4);

    for (int i = 0; i < 4; ++i) {
        VSPeer* peer = &table[i];
        if (i == lbl_806CF140 ||
            peer->teamId == table[lbl_806CF140].teamId) {
            int slot = packet[i + 9];
            if (i == lbl_806CF140) g_itemSelects[i] = new VSItems(slot, 1);
            else g_itemSelects[i] = new VSItems(slot, 0);
            g_carObjects[i]->itemSelect = g_itemSelects[i];
            VSItems* select = g_itemSelects[i];
            *(VSItems**)((unsigned char*)CarObject_GetRenderObj(g_carObjects[i]) + 0x364) = select;
            if (lbl_806CF110 == 1) {
                ItemSelect_AddSlotItem(g_itemSelects[i], peer->items[0], 1);
                ItemSelect_AddSlotItem(g_itemSelects[i], peer->items[1], 1);
                ItemSelect_AddSlotItem(g_itemSelects[i], peer->items[2], 1);
                if (i == lbl_806CF140) {
                    lbl_806D1264[0] = peer->items[0];
                    lbl_806D1264[1] = peer->items[1];
                    lbl_806D1264[2] = peer->items[2];
                }
            } else {
                ItemSelect_AddSlotItem(g_itemSelects[i], peer->items[0], 1);
                ItemSelect_AddSlotItem(g_itemSelects[i], 0x3D, 1);
                ItemSelect_AddSlotItem(g_itemSelects[i], 0x2B, 1);
                ItemSelect_AddSlotItem(g_itemSelects[i], 0x17, 1);
                ItemSelect_AddSlotItem(g_itemSelects[i], 0x32, 1);
            }
        } else {
            g_itemSelects[i] = 0;
        }
    }
    ProcessSystemTick(pool + 0x6E8);
    g_lakituStartAnimDone = 0;
    SetCourseScene3D(self->scene);
    VSRaceRow (*row)[3][2] = VS_row(g_cupId);
    g_raceEnded = 0;
    g_finalRacePosition = 0;
    g_bestLapTime = lbl_806D47A4;
    g_currentLapTime = lbl_806D47A4;
    g_totalRaceTime = lbl_806D47A4;
    g_currentLap = 1;
    g_raceResultCode = -2;
    g_finalLapBannerShown = 0;
    g_lapChangePending = 0;
    VSMode_Init_bss_806D1304 = 0;
    VSMode_Init_bss_806D1308 = 0;
    VSMode_FrameUpdate_data_806CF148 = 1;
    lbl_806D12E8 = 0;
    VSMode_FrameUpdate_bss_806D1300 = 0;
    g_totalLaps = row[-1][g_ccClass][g_longRoundFlag].laps;
    g_raceTimeRemaining = row[-1][g_ccClass][g_longRoundFlag].remaining;
    g_lapBonusTimeDelta = row[-1][g_ccClass][g_longRoundFlag].bonus;
    ProcessSystemTick(pool + 0x6F8);
    HUD_SetTotalLaps(self->hud, g_totalLaps);
    CourseBgm_Load();
    if (!g_weatherSystem) g_weatherSystem = new VSWeather(1);
    SetResourceLoadingFlag(1);
    lbl_806D129C = 1;
    g_raceFrameCounterLo2digits = 0;
    switch (g_cupId) {
    case 1: PreloadEffectResources(1); break;
    case 2: PreloadEffectResources(2); break;
    case 3: PreloadEffectResources(3); break;
    case 4: PreloadEffectResources(4); break;
    case 5: PreloadEffectResources(5); break;
    case 6: PreloadEffectResources(6); break;
    case 7: PreloadEffectResources(7); break;
    case 8: PreloadEffectResources(8); break;
    default: break;
    }
    ProcessSystemTick(pool + 0x70C);
    PreloadEffectResources(9);
    ProcessSystemTick(pool + 0x72C);
    PreloadEffectResources(10);
    ProcessSystemTick(pool + 0x74C);
    for (int i = 0; i < 4; ++i) {
        if (g_itemSelects[i])
            for (int slot = 0; slot < (lbl_806CF110 == 1 ? 3 : 5); ++slot) {
                unsigned int item = ItemSelect_GetSlotItemId(g_itemSelects[i], slot);
                if (item) {
                    PreloadItemResources(item);
                    PreloadResource(fn_8023DBEC(item));
                }
            }
    }
    ProcessSystemTick(pool + 0x76C);
    {
        int round = g_roundIndex, cup = g_cupId, mode = g_gameMode;
        clEnemyParam_FillItemListIds(GetEnemyParam(), mode, cup, round);
    for (int i = 0; i < 4; ++i) {
        round = g_roundIndex, cup = g_cupId, mode = g_gameMode;
        int* list = AI_GetItemList(GetEnemyParam(), mode, cup, round, i);
        while (*list != -1) {
            PreloadItemResources(*list);
            PreloadResource(fn_8023DBEC(*list));
            ++list;
        }
    }
    }
    ProcessSystemTick(pool + 0x788);
    VSMode_FrameUpdate_bss_806D1318 = 0;
    VSMode_FrameUpdate_bss_806D1319 = 1;
    unsigned long long time = OSGetTime();
    for (i = 0; i < 4; ++i) {
        VSMode_FrameUpdate_bss_806D131C[i] = 0;
        s_vsIdleSince[i] = time;
    }
    ProcessSystemTick(pool + 0x7A4);
    g_humanPlayerCount = *(int*)(SyncSlot_GetRecv() + 4);
    self->finalObject = new VSFinalObject(0x168);
    VoiceSystem_SetCheckpointsForTotalLaps(g_totalLaps);
    g_raceRankingPathObject = VSMode_FrameUpdate_bss_806D12F4;
}
#pragma use_lmw_stmw reset
}
#pragma cplusplus off
C_REGION_BEGIN
void *GameModeBase_vtable_8040E76C[5] = {
    (void *)&VSMode_FrameUpdate_data_806CF150, (void *)0x0, (void *)&dtor_800A0688, (void *)0x0, (void *)0x0
};
#undef AI_GetItemList
#undef AI_SystemInit
#undef Alloc
#undef CObj_UpdatePerspParam
#undef Camera_Create
#undef CarObject_GetRenderObj
#undef CarObject_GetTransformMatrix
#undef CarObject_Init
#undef CoinSystem_Init
#undef CommBroadcast_SetKartRankNibble
#undef CourseBgm_Load
#undef CourseData_GetDefaultPathKey_Safe
#undef CourseData_GetOrCreate
#undef CourseObjectManager_Init
#undef DMAChannelManager_Init
#undef DebugPrintf
#undef FinalLapBanner_Init
#undef GetCourseBgmEntry
#undef GetCourseDataPtr
#undef GetCourseStartYaw
#undef GetEnemyParam
#undef GetKartModelNameEntry
#undef GetKartSlotCharId
#undef GetRaceContextPtr
#undef GetStartPosition
#undef HSD_LObjLoadDesc
#undef HSD_RandSeedPtr
#undef HUD_Init
#undef HUD_RegisterOverlay
#undef HUD_SetTotalLaps
#undef HitMessageOverlay_Init
#undef InputManager_Init
#undef IsTimerModeEnabled
#undef ItemObjectManager_Init
#undef ItemSelect_AddSlotItem
#undef ItemSelect_GetSlotItemId
#undef ItemSelect_Init
#undef Jyugemu_Flag_Ctor
#undef Jyugemu_ReverseFlag_Ctor
#undef KartItem_SetField358
#undef KartItem_SetShortArray34a
#undef LakituStart_Init
#undef LakituStart_SetCountdownHoldFrames
#undef MemoryManager_TimedFree
#undef OSGetTime
#undef PathManager_Init
#undef PathManager_RegisterCarObject
#undef PreloadEffectResources
#undef PreloadItemResources
#undef PreloadResource
#undef ProcessSystemTick
#undef RaceScene_GetPerspFovyForCup
#undef RaceSlot_InitSlot
#undef RankingTable_Init
#undef Scene3D_GetCameraPos
#undef Scene3D_Init
#undef Scene3D_SetupProjection
#undef SetActiveCamera
#undef SetCourseScene3D
#undef SetPlayerCarObject
#undef SetResourceLoadingFlag
#undef SoundChannels_ClearAll
#undef SoundDriver_GetOrCreate
#undef SyncSlot_GetHostSend
#undef SyncSlot_GetRecv
#undef Tachometer_Init
#undef TitleTracker_OnRaceStart_Stub
#undef TransitionEffect_GetOrCreate
#undef VSAI
#undef VSCamera
#undef VSCar
#undef VSCollision
#undef VSFinalLap
#undef VSFinalObject
#undef VSFlag
#undef VSHud
#undef VSInput
#undef VSItems
#undef VSLakitu
#undef VSOwner
#undef VSPath
#undef VSPeer
#undef VSRaceRow
#undef VSReverse
#undef VSScene
#undef VSWeather
#undef VS_MODE
#undef VoiceSystem_BindKartCarObject
#undef VoiceSystem_SetCheckpointsForTotalLaps
#undef WeatherSystem_Init
#undef clEnemyParam_FillItemListIds
#undef delete
#undef fn_802090A8
#undef fn_8020B234
#undef fn_8023DBEC
#undef fn_80253EB8
#undef g_bestLapTime
#undef g_carObjects
#undef g_ccClass
#undef g_cupId
#undef g_currentLap
#undef g_currentLapTime
#undef g_finalLapBannerShown
#undef g_finalRacePosition
#undef g_gameMode
#undef g_humanPlayerCount
#undef g_isCommHost
#undef g_itemSelects
#undef g_kartStartSlot
#undef g_lakituStartAnimDone
#undef g_lapBonusTimeDelta
#undef g_lapChangePending
#undef g_localPcbRole
#undef g_longRoundFlag
#undef g_namCamFlag
#undef g_objCollChecker
#undef g_playerRenderObj
#undef g_raceCamera
#undef g_raceEnded
#undef g_raceFrameCounterLo2digits
#undef g_raceHud
#undef g_raceRankingPathObject
#undef g_raceResultCode
#undef g_raceTimeRemaining
#undef g_reverseRoundFlag
#undef g_roundIndex
#undef g_sceneTransitionTimer
#undef g_totalLaps
#undef g_totalRaceTime
#undef g_weatherSystem
#undef jumptable_8040E748
#undef lbl_80598A60
#undef PCBCheckRecv_bss_805A6154
#undef RaceScene_PlayerSlots_bss_805D2B00
#undef lbl_806CF110
#undef lbl_806CF140
#undef VSMode_Init_data_806CF144
#undef VSMode_FrameUpdate_data_806CF148
#undef lbl_806D1050
#undef lbl_806D10A0
#undef lbl_806D1264
#undef lbl_806D129C
#undef lbl_806D12E8
#undef VSMode_FrameUpdate_bss_806D12EC
#undef VSMode_FrameUpdate_bss_806D12F0
#undef VSMode_FrameUpdate_bss_806D12F4
#undef VSMode_FrameUpdate_bss_806D12F8
#undef VSMode_FrameUpdate_bss_806D12FC
#undef VSMode_FrameUpdate_bss_806D1300
#undef VSMode_Init_bss_806D1304
#undef VSMode_Init_bss_806D1308
#undef VSMode_FrameUpdate_bss_806D1318
#undef VSMode_FrameUpdate_bss_806D1319
#undef VSMode_FrameUpdate_bss_806D131C
#undef lbl_806D47A4
#undef lbl_806D47A8
#undef lbl_806D47AC
#undef lbl_806D47C0
#undef lbl_806D47D0
#undef new

/* ==== BtMode_Init ==== */
#pragma exceptions off
#define DebugPrintf DebugPrintf_p3
#define ItemUse_ResetAllKartUseSlots ItemUse_ResetAllKartUseSlots_p3
#define ProcessSystemTick ProcessSystemTick_p3
#define RaceScene_ClearPlayerSlotPointers RaceScene_ClearPlayerSlotPointers_p3
#define RaceSlot_ResetAll RaceSlot_ResetAll_p3
#define SetSyncTarget SetSyncTarget_p3
#define VoiceSystem_Init VoiceSystem_Init_p3
#define dtor_800A0688 dtor_800A0688_p3
#define g_finalLapCoinJumpEnabled g_finalLapCoinJumpEnabled_p3
#define g_gameMode g_gameMode_p3
#define g_spawnedKartCount g_spawnedKartCount_p3
#define VSMode_FrameUpdate_data_8040E734 lbl_8040E734_p3
#define GameModeBase_vtable_8040E76C lbl_8040E76C_p3
#define BtMode_Init_data_806CF14C lbl_806CF14C_p3
#define lbl_806D1050 lbl_806D1050_p3
#define BtMode_Init_bss_806D130C lbl_806D130C_p3
/* === extracted from auto_BtMode_Init_text === */
/* Copy into the TU between forward decls and function bodies; */
/* keep emit order = target section layout (do not sort). */

/* --- extern decls: branch callees (bl/b targets) --- */
/* Open prototype (`extern void Foo();`) accepts any call signature; */
/* refine if the real prototype matters for header consumers. */
extern void DebugPrintf(const char *fmt, ...);
extern void ItemUse_ResetAllKartUseSlots();
extern void ProcessSystemTick(const char *name);
extern void RaceScene_ClearPlayerSlotPointers();
extern void RaceSlot_ResetAll();
extern void SetSyncTarget(int);
extern void VoiceSystem_Init();

/* --- extern decls: sda21-referenced data --- */
extern unsigned char g_finalLapCoinJumpEnabled;
extern unsigned int g_gameMode;
extern unsigned int g_spawnedKartCount;
extern int BtMode_Init_data_806CF14C;
extern unsigned int lbl_806D1050;
extern unsigned char BtMode_Init_bss_806D130C;

/* --- extern decls: large-data refs (@ha/@l pairs) --- */
/* Open array (`[]`) avoids sda21 strict-mode link errors when a future */
/* promote rewrites the asm_fn to C and references the symbol as `arr[i]`. */

extern unsigned int VSMode_FrameUpdate_data_8040E734[];
extern unsigned int GameModeBase_vtable_8040E76C[];

/* --- function index (1 fns, .text 0x800A05D0..0x800A0688) ---
 * [  0] 0x800A05D0 size:0xB8    global BtMode_Init
 */

/* --- forward decls --- */
void *BtMode_Init(void **self);

/* --- extern decls: extab symbolic refs (dtors / typeids) --- */
extern void dtor_800A0688();

/* --- extab (manual emit, .extab_user -> extab via objcopy) --- */
#pragma section R ".extab_user"
__declspec(section ".extab_user") static const struct { unsigned int f0; unsigned int f1; unsigned int f2; unsigned int f3; unsigned int f4; unsigned int f5; void *f6; } extab_BtMode_Init = { 0x10080000, 0x00000048, 0x00110010, 0x00000000, 0x8680001E, 0x00000000, (void *)&dtor_800A0688 };

/* --- extabindex (manual emit, .extabindex_user -> extabindex via objcopy) --- */
#pragma section R ".extabindex_user"
__declspec(section ".extabindex_user") static const struct { void *fn; unsigned int fn_size; void *extab; } extabindex_BtMode_Init = {
    (void *)&BtMode_Init, 0x000000B8, (void *)&extab_BtMode_Init
};

/* BtMode_Init @ 0x800A05D0: battle-mode scene constructor. Sets game mode 2
 * (battle), resets the race slots for four karts and starts the voice
 * system, logging each step. Written in C with explicit vtable stores
 * (base GameModeBase_vtable_8040E76C, then derived VSMode_FrameUpdate_data_8040E734): the C++ ctor form loads
 * the string-pool base after the derived vtable store instead of between
 * the two. The extab (base dtor cleanup) stays a manual emit above. */
void *BtMode_Init(void **self)
{
    const char *log;

    *self = GameModeBase_vtable_8040E76C;
    log = (const char *)VSMode_FrameUpdate_rodata_80320960;
    *self = VSMode_FrameUpdate_data_8040E734;
    g_gameMode = 2;
    SetSyncTarget(0x2a);
    RaceSlot_ResetAll();
    g_spawnedKartCount = 4;
    ItemUse_ResetAllKartUseSlots();
    g_finalLapCoinJumpEnabled = 0;
    RaceScene_ClearPlayerSlotPointers();
    lbl_806D1050 = 0;
    ProcessSystemTick(log + 0x7b4);
    VoiceSystem_Init();
    ProcessSystemTick(log + 0x7cc);
    DebugPrintf(log + 0x7e0);
    BtMode_Init_data_806CF14C = -1;
    BtMode_Init_bss_806D130C = 0;
    return self;
}
#undef DebugPrintf
#undef ItemUse_ResetAllKartUseSlots
#undef ProcessSystemTick
#undef RaceScene_ClearPlayerSlotPointers
#undef RaceSlot_ResetAll
#undef SetSyncTarget
#undef VoiceSystem_Init
#undef dtor_800A0688
#undef g_finalLapCoinJumpEnabled
#undef g_gameMode
#undef g_spawnedKartCount
#undef VSMode_FrameUpdate_data_8040E734
#undef GameModeBase_vtable_8040E76C
#undef BtMode_Init_data_806CF14C
#undef lbl_806D1050
#undef BtMode_Init_bss_806D130C

#pragma exceptions reset
__declspec(section ".rodata") const unsigned int VSMode_FrameUpdate_rodata_80320960[267] = { 0x3F800000, 0x3F333333, 0x3F666666, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 };
__declspec(section ".rodata") const char lbl_80320D8C[] = "clGameBattle";
__declspec(section ".rodata") const unsigned int sdata_806CEFE0_rodata_80320D9C[247] = { TEXT_WORD('c', 'l', 'G', 'a'), TEXT_WORD('m', 'e', 'W', 'o'), TEXT_WORD('r', 'l', 'd', 0), TEXT_WORD('-', '-', '-', 'R'), TEXT_WORD('A', 'C', 'E', ' '), TEXT_WORD('W', 'A', 'I', 'T'), TEXT_WORD(' ', '-', '-', '-'), TEXT_WORD('-', '-', '-', '-'), TEXT_WORD('-', '-', '-', '-'), TEXT_WORD('-', '-', '-', '-'), TEXT_WORD('-', '-', '-', '-'), TEXT_WORD('-', '-', '-', '-'), TEXT_WORD('-', '-', '-', '-'), TEXT_WORD('-', '-', '-', '-'), TEXT_WORD('-', '-', '-', '-'), TEXT_WORD('\n', 0, 0, 0), 0x2D2D2D52, 0x41434520, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x0A000000, TEXT_WORD('-', '-', '-', 'R'), TEXT_WORD('A', 'N', 'K', 'I'), TEXT_WORD('N', 'G', ' ', '-'), TEXT_WORD('-', '-', '-', '-'), TEXT_WORD('-', '-', '-', '-'), TEXT_WORD('-', '-', '-', '-'), TEXT_WORD('-', '-', '-', '-'), TEXT_WORD('-', '-', '-', '-'), TEXT_WORD('-', '-', '-', '-'), TEXT_WORD('-', '-', '-', '-'), TEXT_WORD('-', '-', '-', '-'), TEXT_WORD('-', '-', '-', '-'), TEXT_WORD('\n', 0, 0, 0), TEXT_WORD('O', 'K', ' ', 'P'), TEXT_WORD('r', 'i', 'z', 'e'), TEXT_WORD(' ', 'f', 'r', 'e'), TEXT_WORD('e', '!', 0, 0), TEXT_WORD('c', 'o', 'l', 'l'), TEXT_WORD(' ', 'f', 'r', 'e'), TEXT_WORD('e', '!', 0, 0), TEXT_WORD('c', 'i', 't', 'e'), TEXT_WORD('m', 's', 'e', 'l'), TEXT_WORD(' ', 't', 'a', 'c'), TEXT_WORD('h', 'o', 'm', 'e'), TEXT_WORD('t', 'e', 'r', ' '), TEXT_WORD('h', 'i', 't', 'f'), TEXT_WORD('a', 'c', 'e', ' '), TEXT_WORD('f', 'r', 'e', 'e'), TEXT_WORD('!', 0, 0, 0), TEXT_WORD('c', 'd', 'i', 's'), TEXT_WORD('p', ' ', 'c', 'a'), TEXT_WORD('m', 'e', 'r', 'a'), TEXT_WORD(' ', 'j', 'u', 'g'), TEXT_WORD('e', 'm', 'u', ' '), TEXT_WORD('c', 'e', 'n', 't'), TEXT_WORD('e', 'r', ' ', 'f'), TEXT_WORD('r', 'e', 'e', '!'), 0x00000000, TEXT_WORD('c', 'a', 'r', ' '), TEXT_WORD('s', 'h', 'a', 'd'), TEXT_WORD('o', 'w', ' ', 'f'), TEXT_WORD('r', 'e', 'e', '!'), 0x00000000, TEXT_WORD('e', 'f', 'f', 'e'), TEXT_WORD('c', 't', ' ', 'a'), TEXT_WORD('u', 't', 'o', 'r'), TEXT_WORD('u', 'n', ' ', 'l'), TEXT_WORD('i', 'g', 'h', 't'), TEXT_WORD(' ', 'f', 'r', 'e'), TEXT_WORD('e', '!', 0, 0), TEXT_WORD('a', 'l', 'l', ' '), TEXT_WORD('r', 'o', 'm', ' '), TEXT_WORD('f', 'r', 'e', 'e'), TEXT_WORD('!', 0, 0, 0), TEXT_WORD('s', 't', 'a', 'r'), TEXT_WORD('t', ' ', 'b', 'a'), TEXT_WORD('t', 't', 'l', 'e'), TEXT_WORD(' ', 'l', 'o', 'a'), TEXT_WORD('d', '!', 0, 0), TEXT_WORD('c', 'l', 'S', 'c'), TEXT_WORD('r', 'e', 'e', 'n'), TEXT_WORD('E', 'f', 'f', 'e'), TEXT_WORD('c', 't', ':', ':'), TEXT_WORD('c', 'r', 'e', 'a'), TEXT_WORD('t', 'e', '(', ')'), 0x00000000, TEXT_WORD('O', 'K', ' ', 'c'), TEXT_WORD('l', 'M', 'a', 'p'), TEXT_WORD('(', ')', 0, 0), TEXT_WORD('O', 'K', ' ', 's'), TEXT_WORD('h', 'a', 'd', 'o'), TEXT_WORD('w', '!', 0, 0), TEXT_WORD('O', 'K', ' ', 'O'), TEXT_WORD('b', 'j', 'e', 'c'), TEXT_WORD('t', 'W', 'o', 'r'), TEXT_WORD('k', 'I', 'n', 'i'), TEXT_WORD('t', ' ', '&', ' '), TEXT_WORD('E', 'f', 'f', 'e'), TEXT_WORD('c', 't', 'W', 'o'), TEXT_WORD('r', 'k', 'I', 'n'), TEXT_WORD('i', 't', 0, 0), TEXT_WORD('O', 'K', ' ', 'm'), TEXT_WORD('a', 's', 't', 'e'), TEXT_WORD('r', ' ', 'o', 'r'), TEXT_WORD(' ', 's', 'l', 'a'), TEXT_WORD('v', 'e', 0, 0), TEXT_WORD('M', 'Y', '_', 'P'), TEXT_WORD('C', 'B', ' ', '%'), TEXT_WORD('d', ' ', 'm', 'a'), TEXT_WORD('s', 't', 'e', 'r'), TEXT_WORD(' ', '%', 'd', ' '), TEXT_WORD('E', 'N', 'E', 'M'), TEXT_WORD('Y', ' ', 'M', 'A'), TEXT_WORD('X', ' ', '%', 'd'), TEXT_WORD('\n', 0, 0, 0), TEXT_WORD('O', 'K', ' ', 's'), TEXT_WORD('e', 't', 't', 'i'), TEXT_WORD('n', 'g', '!', 0), TEXT_WORD('P', 'C', 'B', '%'), TEXT_WORD('d', ' ', ':', ' '), TEXT_WORD('g', 'r', 'i', 'd'), TEXT_WORD(' ', '%', 'd', ','), TEXT_WORD(' ', 'p', ' ', '%'), TEXT_WORD('d', ',', ' ', 'c'), TEXT_WORD('h', 'a', 'r', 'a'), TEXT_WORD(' ', '%', 'd', '\n'), 0x00000000, TEXT_WORD('O', 'K', ' ', 'P'), TEXT_WORD('l', 'a', 'y', 'e'), TEXT_WORD('r', ' ', 'c', 'a'), TEXT_WORD('r', 0, 0, 0), TEXT_WORD('O', 'K', ' ', 'P'), TEXT_WORD('l', 'a', 'y', 'e'), TEXT_WORD('r', ' ', 'c', 'a'), TEXT_WORD('r', ' ', 'c', 'e'), TEXT_WORD('n', 't', 'e', 'r'), TEXT_WORD('!', 0, 0, 0), TEXT_WORD('j', 'y', 'u', 'g'), TEXT_WORD('e', 'm', 'u', '_'), TEXT_WORD('s', 't', 'a', 'r'), TEXT_WORD('t', '.', 'd', 'a'), TEXT_WORD('t', 0, 0, 0), TEXT_WORD('O', 'K', ' ', 'j'), TEXT_WORD('u', 'g', 'e', 'm'), TEXT_WORD('u', ' ', '&', ' '), TEXT_WORD('e', 't', 'c', '!'), TEXT_WORD('!', 0, 0, 0), TEXT_WORD('O', 'K', ' ', 'c'), TEXT_WORD('l', 'E', 'n', 'e'), TEXT_WORD('m', 'y', 'T', 'h'), TEXT_WORD('i', 'n', 'k', 'M'), TEXT_WORD('a', 'n', 'a', 'g'), TEXT_WORD('e', 'r', '(', ')'), TEXT_WORD('!', 0, 0, 0), TEXT_WORD('O', 'K', ' ', 'R'), TEXT_WORD('a', 'n', 'k', 'i'), TEXT_WORD('n', 'g', '!', 0), TEXT_WORD('O', 'K', ' ', 's'), TEXT_WORD('p', 'r', 'i', 't'), TEXT_WORD('e', ' ', 'c', 'd'), TEXT_WORD('i', 's', 'p', '('), TEXT_WORD(')', 0, 0, 0), TEXT_WORD('O', 'K', ' ', 's'), TEXT_WORD('p', 'r', 'i', 't'), TEXT_WORD('e', ' ', 'i', 't'), TEXT_WORD('e', 'm', '!', 0), TEXT_WORD('O', 'K', ' ', 'T'), TEXT_WORD('I', 'M', 'E', ' '), TEXT_WORD('s', 'e', 't', 't'), TEXT_WORD('i', 'n', 'g', '!'), 0x00000000, TEXT_WORD('O', 'K', ' ', 'e'), TEXT_WORD('t', 'c', ' ', 'c'), TEXT_WORD('o', 'u', 'r', 's'), TEXT_WORD('e', ' ', 'e', 'f'), TEXT_WORD('f', 'e', 'c', 't'), TEXT_WORD(' ', 'f', 'i', 'l'), TEXT_WORD('e', ' ', 'l', 'o'), TEXT_WORD('a', 'd', '!', 0), TEXT_WORD('O', 'K', ' ', 'e'), TEXT_WORD('f', 'f', 'e', 'c'), TEXT_WORD('t', '_', 'L', 'o'), TEXT_WORD('a', 'd', 'D', 'a'), TEXT_WORD('t', 'a', '(', 'E'), TEXT_WORD('F', '_', 'K', 'A'), TEXT_WORD('R', 'T', ')', ';'), 0x00000000, TEXT_WORD('O', 'K', ' ', 'e'), TEXT_WORD('f', 'f', 'e', 'c'), TEXT_WORD('t', '_', 'L', 'o'), TEXT_WORD('a', 'd', 'D', 'a'), TEXT_WORD('t', 'a', '(', 'E'), TEXT_WORD('F', '_', 'I', 'T'), TEXT_WORD('E', 'M', ')', ';'), 0x00000000, TEXT_WORD('O', 'K', ' ', 'P'), TEXT_WORD('l', 'a', 'y', 'e'), TEXT_WORD('r', ' ', 'I', 't'), TEXT_WORD('e', 'm', ' ', 'M'), TEXT_WORD('o', 'd', 'e', 'l'), TEXT_WORD(' ', 'l', 'o', 'a'), TEXT_WORD('d', '!', 0, 0), TEXT_WORD('O', 'K', ' ', 'E'), TEXT_WORD('N', 'E', 'M', 'Y'), TEXT_WORD(' ', 'I', 't', 'e'), TEXT_WORD('m', ' ', 'M', 'o'), TEXT_WORD('d', 'e', 'l', ' '), TEXT_WORD('l', 'o', 'a', 'd'), TEXT_WORD('!', 0, 0, 0), TEXT_WORD('O', 'K', ' ', 'l'), TEXT_WORD('i', 'v', 'e', ' '), TEXT_WORD('s', 'e', 't', 't'), TEXT_WORD('i', 'n', 'g', 0), TEXT_WORD('O', 'K', ' ', 'c'), TEXT_WORD('l', 'G', 'a', 'm'), TEXT_WORD('e', ':', ':', 's'), TEXT_WORD('e', 't', 't', 'i'), TEXT_WORD('n', 'g', '(', ')'), 0x00000000, TEXT_WORD('O', 'K', ' ', 'c'), TEXT_WORD('l', 'G', 'a', 'm'), TEXT_WORD('e', ':', ':', 'c'), TEXT_WORD('l', 'L', 'i', 'v'), TEXT_WORD('e', '(', ')', 0), 0x2D2D2D4C, 0x4F414420, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x2D2D2D2D, 0x0A000000, 0x00000000 };
C_REGION_END

