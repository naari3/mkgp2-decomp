/* clGameBattle: the VS / battle game mode (.text 0x8009E0D4..0x800A06D0,
 * .rodata 0x80320960..0x80321178, .data 0x8040E728..0x8040E780,
 * .sdata 0x806CF150..0x806CF160).
 *
 * Original layout, read off the data: a keyed class (clGameBattle, key = the
 * destructor) and a keyless pure base (clGameWorld). The file is compiled in
 * deferred mode, so the definitions below are in REVERSE address order:
 * the class action of clGameBattle runs first (base list, vtable, names
 * "clGameBattle" then "clGameWorld"), then every function (their strings,
 * VSMode_Init's jump table), then clGameWorld's table and its inline
 * destructor (0x800A0688), queued by the constructor's base vtable store.
 * Draw is RaceScene_RenderFrame (src/game/RaceScene_RenderFrame.cpp, lower
 * address, still a separate unit).
 *
 * The parts keep their own declarations, renamed with `_pN`
 * (tools/extab_user_renames.json maps them back). */
#include "game/types/text_word.h"
#include "game/types/arg_order.h"
#include "game/types/reg_args.h"
#include "game/types/bitfields.h"
#include "game/types/size_t.h"

/* 0x80320960: per-cup / per-class race parameter rows and a few vectors */
extern "C" const unsigned int VSMode_FrameUpdate_rodata_80320960[255] = { 0x3F800000, 0x3F333333, 0x3F666666, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB };
struct VsVec {
    float x, y, z;
};
/* 0x80320D5C..0x80320D8C: the zero vectors of Update's debug camera */
extern "C" const VsVec VSMode_FrameUpdate_rodata_80320D5C = { 0.0f, 0.0f, 0.0f };
extern "C" const VsVec VSMode_FrameUpdate_rodata_80320D68 = { 0.0f, 0.0f, 0.0f };
extern "C" const VsVec VSMode_FrameUpdate_rodata_80320D74 = { 0.0f, 0.0f, 0.0f };
extern "C" const VsVec VSMode_FrameUpdate_rodata_80320D80 = { 0.0f, 0.0f, 0.0f };


class clGameWorld {
public:
    clGameWorld() {}
    virtual ~clGameWorld() {}
    virtual int Update() = 0;
    virtual void Draw() = 0;
};
class clGameBattle : public clGameWorld {
public:
    clGameBattle();
    virtual ~clGameBattle();
    virtual int Update();
    virtual void Draw();

    /* filled by VSMode_Init; the parts below still read them through
     * their own views (VSOwner, BtModeView) */
    void *lakitu;       /* 0x04 jyugemu_start countdown */
    void *goalFlag;     /* 0x08 Jyugemu flag */
    void *reverseFlag;  /* 0x0C Jyugemu reverse sign */
    void *lapBanner;    /* 0x10 final-lap banner */
    void *environment;  /* 0x14 course environment */
    void *scene;        /* 0x18 course scene (CObj) */
    int shadowMode;     /* 0x1C */
    void *camera;       /* 0x20 */
    void *hud;          /* 0x24 */
    void *unused28;     /* 0x28 never read or written */
    void *ai;           /* 0x2C AI system / ranking */
    void *collision;    /* 0x30 object collision checker */
    void *finalObject;  /* 0x34 */
};

/* the unit's .bss block at 0x805D2AA8 */
static long long s_vsIdleSince[4];
static VsVec s_vsProj;
static VsVec s_vsScissor;

/* ==== BtMode_Init ==== */
#define DebugPrintf DebugPrintf_p3
#define ItemUse_ResetAllKartUseSlots ItemUse_ResetAllKartUseSlots_p3
#define ProcessSystemTick ProcessSystemTick_p3
#define RaceScene_ClearPlayerSlotPointers RaceScene_ClearPlayerSlotPointers_p3
#define RaceSlot_ResetAll RaceSlot_ResetAll_p3
#define SetSyncTarget SetSyncTarget_p3
#define VoiceSystem_Init VoiceSystem_Init_p3
#define g_finalLapCoinJumpEnabled g_finalLapCoinJumpEnabled_p3
#define g_gameMode g_gameMode_p3
#define g_spawnedKartCount g_spawnedKartCount_p3
#define BtMode_Init_data_806CF14C lbl_806CF14C_p3
#define lbl_806D1050 lbl_806D1050_p3
#define BtMode_Init_bss_806D130C lbl_806D130C_p3
extern "C" {
void DebugPrintf(const char *fmt, ...);
void ItemUse_ResetAllKartUseSlots();
void ProcessSystemTick(const char *name);
void RaceScene_ClearPlayerSlotPointers();
void RaceSlot_ResetAll();
void SetSyncTarget(int);
void VoiceSystem_Init();
extern unsigned char g_finalLapCoinJumpEnabled;
extern unsigned int g_gameMode;
extern unsigned int g_spawnedKartCount;
extern int BtMode_Init_data_806CF14C;
extern unsigned int lbl_806D1050;
extern unsigned char BtMode_Init_bss_806D130C;
}

/* BtMode_Init @ 0x800A05D0: battle-mode constructor. Sets game mode 2
 * (battle), resets the race slots for four karts and starts the voice
 * system, logging each step. */
clGameBattle::clGameBattle()
{
    g_gameMode = 2;
    SetSyncTarget(0x2a);
    RaceSlot_ResetAll();
    g_spawnedKartCount = 4;
    ItemUse_ResetAllKartUseSlots();
    g_finalLapCoinJumpEnabled = 0;
    RaceScene_ClearPlayerSlotPointers();
    lbl_806D1050 = 0;
    ProcessSystemTick("OK clGame::setting()");
    VoiceSystem_Init();
    ProcessSystemTick("OK clGame::clLive()");
    DebugPrintf("---LOAD ----------------------------------------\n");
    BtMode_Init_data_806CF14C = -1;
    BtMode_Init_bss_806D130C = 0;
}
#undef DebugPrintf
#undef ItemUse_ResetAllKartUseSlots
#undef ProcessSystemTick
#undef RaceScene_ClearPlayerSlotPointers
#undef RaceSlot_ResetAll
#undef SetSyncTarget
#undef VoiceSystem_Init
#undef g_finalLapCoinJumpEnabled
#undef g_gameMode
#undef g_spawnedKartCount
#undef BtMode_Init_data_806CF14C
#undef lbl_806D1050
#undef BtMode_Init_bss_806D130C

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
    VSLakitu(const char*, int, float, float, float);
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
#include "game/types/KartDriver.h"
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
extern KartDriver* g_playerRenderObj;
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
KartDriver* CarObject_GetRenderObj(VSCar*);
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
    ProcessSystemTick("start battle load!");
    HSD_RandSeedPtr = &VSMode_FrameUpdate_bss_806D12F0;
    *HSD_RandSeedPtr = SyncSlot_GetRecv()[0x1B];
    lbl_806D129C = 0;
    SetResourceLoadingFlag(0);
    DMAChannelManager_Init();
    TransitionEffect_GetOrCreate();
    ProcessSystemTick("clScreenEffect::create()");
    self->input = new VSInput;
    ProcessSystemTick("OK clMap()");
    CourseData_GetOrCreate(g_cupId, g_longRoundFlag, g_reverseRoundFlag);
    VSMode_FrameUpdate_bss_806D12F8 = HSD_LObjLoadDesc(GetCourseDataPtr());
    self->camera = new VSCamera ARGS_ORDER((lbl_806D47AC, 0x100, lbl_806D47A8, 0x100, VSMode_FrameUpdate_bss_806D12F8), (0x100, 0x100, VSMode_FrameUpdate_bss_806D12F8, lbl_806D47AC, lbl_806D47A8));
    SetActiveCamera(0, self->camera);
    g_raceCamera = self->camera;
    ProcessSystemTick("OK shadow!");
    SoundChannels_ClearAll();
    ItemObjectManager_Init();
    CourseObjectManager_Init();
    ProcessSystemTick("OK ObjectWorkInit & EffectWorkInit");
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
    ProcessSystemTick("OK master or slave");
    DebugPrintf("MY_PCB %d master %d ENEMY MAX %d\n", lbl_806CF140, VSMode_Init_data_806CF144, peers);
    signed char* packet = (signed char*)SyncSlot_GetRecv();
    peers = 4 - peers;
    for (i = 0; i < peers; ++i)
        RaceSlot_InitSlot(i, 6, packet[i + 0x15], 1, 0);
    for (i = 0; i < 4; ++i)
        if (table[i].teamId ==
            table[lbl_806CF140].teamId && i == lbl_806CF140)
            VSMode_FrameUpdate_bss_806D12EC = packet[i + 9];
    g_kartStartSlot = VSMode_FrameUpdate_bss_806D12EC;
    ProcessSystemTick("OK setting!");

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
            DebugPrintf("PCB%d : grid %d, p %d, chara %d\n", i, slot, i, peer->charId);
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
    ProcessSystemTick("OK Player car");
    g_playerRenderObj = CarObject_GetRenderObj(g_carObjects[lbl_806CF140]);
    SetPlayerCarObject(g_carObjects[lbl_806CF140]);
    g_playerRenderObj->visible_238 = 1;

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
    ProcessSystemTick("OK Player car center!");
    if (SyncSlot_GetHostSend())
        ((VSHostFlags*)(SyncSlot_GetHostSend() + 2))->ready = 0;
    self->lakitu = new VSLakitu("jyugemu_start.dat", VSMode_FrameUpdate_bss_806D12EC,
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
    ProcessSystemTick("OK jugemu & etc!!");
    self->collision = new VSCollision;
    g_objCollChecker = self->collision;
    self->ai = new VSAI(VSMode_FrameUpdate_bss_806D12F4, self->collision, 0);
    ProcessSystemTick("OK clEnemyThinkManager()!");
    g_sceneTransitionTimer = -1;
    if (g_isCommHost)
        for (int i = 0; i < 4; ++i) CommBroadcast_SetKartRankNibble(i, i);
    ProcessSystemTick("OK Ranking!");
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
    ProcessSystemTick("OK sprite cdisp()");

    for (int i = 0; i < 4; ++i) {
        VSPeer* peer = &table[i];
        if (i == lbl_806CF140 ||
            peer->teamId == table[lbl_806CF140].teamId) {
            int slot = packet[i + 9];
            if (i == lbl_806CF140) g_itemSelects[i] = new VSItems(slot, 1);
            else g_itemSelects[i] = new VSItems(slot, 0);
            g_carObjects[i]->itemSelect = g_itemSelects[i];
            VSItems* select = g_itemSelects[i];
            CarObject_GetRenderObj(g_carObjects[i])->itemSelect = select;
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
    ProcessSystemTick("OK sprite item!");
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
    ProcessSystemTick("OK TIME setting!");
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
    ProcessSystemTick("OK etc course effect file load!");
    PreloadEffectResources(9);
    ProcessSystemTick("OK effect_LoadData(EF_KART);");
    PreloadEffectResources(10);
    ProcessSystemTick("OK effect_LoadData(EF_ITEM);");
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
    ProcessSystemTick("OK Player Item Model load!");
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
    ProcessSystemTick("OK ENEMY Item Model load!");
    VSMode_FrameUpdate_bss_806D1318 = 0;
    VSMode_FrameUpdate_bss_806D1319 = 1;
    unsigned long long time = OSGetTime();
    for (i = 0; i < 4; ++i) {
        VSMode_FrameUpdate_bss_806D131C[i] = 0;
        s_vsIdleSince[i] = time;
    }
    ProcessSystemTick("OK live setting");
    g_humanPlayerCount = *(int*)(SyncSlot_GetRecv() + 4);
    self->finalObject = new VSFinalObject(0x168);
    VoiceSystem_SetCheckpointsForTotalLaps(g_totalLaps);
    g_raceRankingPathObject = VSMode_FrameUpdate_bss_806D12F4;
}
#pragma use_lmw_stmw reset
}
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

/* ==== BtMode_Dtor ==== */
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
#define lbl_806D129C lbl_806D129C_p1
#define VSMode_FrameUpdate_bss_806D12F4 lbl_806D12F4_p1
#define VSMode_FrameUpdate_bss_806D12F8 lbl_806D12F8_p1
#include "game/BtMode_DtorPrivate.h"
extern "C" {
extern void *g_weatherSystem;
extern int g_currentSceneState, lbl_806D129C;
extern void *VSMode_FrameUpdate_bss_806D12F4;
extern RefObject162 *VSMode_FrameUpdate_bss_806D12F8;

void fn_801B6B94();
void fn_8016C634(void *, int);
void fn_8020AF08(void *, int);
void fn_80254134(void *, int);

void Tachometer_Destroy();
void HitMessageOverlay_Destroy();





}
#pragma use_lmw_stmw on
clGameBattle::~clGameBattle() {
    BtModeView *self = (BtModeView *)this;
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
        ProcessSystemTick((int)"OK Prize free!");
        AI_SystemDtor(self->ai, 1);
        fn_80208FE4(self->system, 1);
        ProcessSystemTick((int)"coll free!");
        for (int i=0; i<4; ++i) {
            if (g_itemSelects[i]) ItemSelect_Dtor(g_itemSelects[i], 1);
            g_itemSelects[i] = 0;
        }
        Tachometer_Destroy();
        HitMessageOverlay_Destroy();
        ProcessSystemTick((int)"citemsel tachometer hitface free!");
        fn_80254134(self->field24, 1);
        delete self->child;
        LakituStart_Dtor(self->start, 1);
        Jyugemu_Flag_Dtor(self->flag, 1);
        Jyugemu_ReverseFlag_Dtor(self->reverseFlag, 1);
        LapBannerScene_Dtor(self->banner, 1);
        PathParticipantArray_Dtor(VSMode_FrameUpdate_bss_806D12F4, 1);
        ProcessSystemTick((int)"cdisp camera jugemu center free!");
        for (int i=0; i<4; ++i) {
            if (g_carObjects[i]) delete g_carObjects[i];
            g_carObjects[i] = 0;
        }
        if (self->child20) delete self->child20;
        CourseEnvironment_Dtor(self->environment, 1);
        ProcessSystemTick((int)"car shadow free!");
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
        ProcessSystemTick((int)"effect autorun light free!");
        delete g_courseData[0];
        g_courseData[0] = 0;
        SetResourceLoadingFlag(0);
        clRom_PurgeAll();
        SetCourseScene3D(0);
        ProcessSystemTick((int)"all rom free!");
    }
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
#undef lbl_806D129C
#undef VSMode_FrameUpdate_bss_806D12F4
#undef VSMode_FrameUpdate_bss_806D12F8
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
/*
 * clGameBattle::Update (0x8009E0D4, vtable slot 3). VS mode per-frame
 * update: the net-play version of RaceScene_FrameUpdate (same file layout as
 * src/game/RaceScene_FrameUpdate.cpp). The host simulates all karts from the
 * inputs in the ring buffer and publishes positions / ranks / time; clients
 * apply them. Returns the next scene id (0xD after the result sync, 4 on the
 * debug exit button) or -2 to stay.
 */
#include "game/singleton.h"
#include "game/types/CommRing.h"
#include "game/types/Entry_806792D8.h"
#include "game/types/ItemSelectView.h"
#include "game/types/KartDriver.h"
#include "game/types/KartMove.h"
/* the car object as Update sees it */
struct VsCarObject {
    unsigned char pad00[0x28];
    KartMove *move;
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
extern VsCarObject *g_carObjects[];
extern ItemSelectView *g_itemSelects[];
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
extern Entry_806792D8 lbl_806792D8[];
extern int RaceScene_PlayerSlots_bss_805D2B00[];
extern int g_ccClass;
extern int lbl_806CF140;
extern KartDriver *g_playerRenderObj;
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
CommKartSlot *RingBuffer_GetKartSlot(int kart);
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
KartDriver *CarObject_GetRenderObj(void *car);
void fn_8016C600(void);
void fn_8016C598(void);
int RaceSlot_GetDriverId(int slot);
CommCpuSlot *RingBuffer_GetRankSlot(int n);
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
CommRingEntry *RingBuffer_GetEntryHead(void);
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
}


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

struct VsSyncBits {
    unsigned char phase : 5;
    unsigned char lo : 3;
    unsigned char b1;
    unsigned char ready : 1;
    unsigned char rest : 7;
};

static inline int VsRank(KartDriver *r) { return r->humanRank; }
int clGameBattle::Update()
{
    VsInputPlayer *pad;
    unsigned int held[4];
    unsigned char *send;
    long long now;
    void *stats;

    if (g_currentSceneState == 0x2A) {
        if (IsSyncReached()) {
            SyncSlot_ApplyCourseChoice();
            VSMode_Init(this);
            SetSyncTarget(0x2B);
            DebugPrintf("---RACE WAIT -----------------------------------\n");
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
            DebugPrintf("---RACE ----------------------------------------\n");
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
                    CommKartSlot *slot = RingBuffer_GetKartSlot(i);
                    held[i] |= slot->held;
                    if (slot->lag > lag) {
                        lag = slot->lag;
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
            held[i] |= RingBuffer_GetKartSlot(i)->held;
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
        if (lakitu != 0) {
            LakituStart_SetCountdownHoldFrames(lakitu, -1);
        }
        VSMode_FrameUpdate_bss_806D1319 = 0;
    }
    if (finalObject != 0 && fn_8020B07C(finalObject)) {
        fn_8020AF08(finalObject, 1);
        finalObject = 0;
    }

    if (g_currentSceneState == 0x2D) {
        if (IsSyncReached()) {
            DebugPrintf("---RANKING -------------------------------------\n");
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
            if (g_carObjects[i] != 0 && CarObject_GetRenderObj(g_carObjects[i])->goalReached != 0) {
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
                CommCpuSlot *rank = RingBuffer_GetRankSlot(n++);
                Entry_806792D8 *e = &lbl_806792D8[i];
                fn_801DC740(i, rank);
                e->speed = rank->speed;
                e->accel = rank->accel;
                fn_801DC714(i, rank->grantedItem);
                fn_801DC6E4(i, rank->itemTarget);
                fn_801DC6B4(i, rank->itemUse);
            }
        }
    }
    ItemObjectManager_PerFrameUpdate(GetRaceContextPtr());
    RankingMgr_UpdatePositions(ai);
    fn_80208E30(collision);
    if (g_isCommHost == 1) {
        /* host: publish the CPU karts */
        int n = 0;
        for (int i = 0; i < 8; i++) {
            if (RaceSlot_GetDriverId(i) == 6) {
                CommCpuSlot *rank = RingBuffer_GetRankSlot(n++);
                Entry_806792D8 *e = &lbl_806792D8[i];
                float *pos = fn_801DC72C(i);
                rank->pos[0] = pos[0];
                rank->pos[1] = pos[1];
                rank->pos[2] = pos[2];
                rank->speed = e->speed;
                rank->accel = e->accel;
                rank->grantedItem = fn_801DC6FC(i);
                rank->itemTarget = fn_801DC6CC(i);
                rank->itemUse = fn_801DC69C(i);
            }
        }
    }

    send = SyncSlot_GetHostSend();
    now = OSGetTime();
    for (int i = 0; i < 4; i++) {
        CommKartSlot *slot = RingBuffer_GetKartSlot(i);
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
            slot->accel = 0.0f;
            steer = 0.0f;
            slot->steer = 0.0f;
            slot->brake = 0.0f;
        } else if (CarObject_GetRenderObj(g_carObjects[i])->goalReached == 1) {
            /* finished: drive automatically */
            accel = CalcSoundDirection(CarObject_GetRenderObj(g_carObjects[i]), VSMode_FrameUpdate_bss_806D12F4, &steer, RaceScene_PlayerSlots_bss_805D2B00[i]);
            brake = 0.0f;
            started = 1;
            h = 0;
        } else {
            accel = slot->accel;
            steer = slot->steer;
            brake = slot->brake;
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
            brake = slot->brake;
            started = IsRaceStarted();
            h = held[i];
            if (!g_isCommHost) {
                g_itemSelects[i]->result = slot->rouletteResult;
            }
        }

        if (g_isCommHost == 1) {
            float *m = CarObject_GetTransformMatrix(g_carObjects[i]);
            slot->held = h;
            slot->pos[0] = m[12];
            slot->pos[1] = m[13];
            slot->pos[2] = m[14];
            slot->yaw = g_carObjects[i]->move->yaw;
        } else {
            CarObject_SetPosition(g_carObjects[i], slot->pos);
            KartItem_SetCarObjectField1c8Float(g_carObjects[i], slot->yaw);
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
            slot->rouletteResult = g_itemSelects[i]->result;
        }
        if (send != 0 && ((VsSyncBits *)send)->phase < 4 && CarObject_GetRenderObj(g_carObjects[i])->lap == 1) {
            ((VsSyncBits *)send)->phase = 4;
        }
    }

    if (!g_isCommHost) {
        for (int i = 0; i < 4; i++) {
            if (g_carObjects[i] != 0 && CarObject_GetRenderObj(g_carObjects[i])->goalReached == 0) {
                ItemSelect_StartRouletteSpin(g_itemSelects[i], CarObject_GetRenderObj(g_carObjects[i]), 0, RingBuffer_GetKartSlot(i)->rouletteSlot);
            }
        }
    }

    if (IsRaceStarted() == 1) {
        float *cp0 = Path_LookupCheckpointOffset(VSMode_FrameUpdate_bss_806D12F4, RaceScene_PlayerSlots_bss_805D2B00[lbl_806CF140], 0);
        float *cp1 = Path_LookupCheckpointOffset(VSMode_FrameUpdate_bss_806D12F4, RaceScene_PlayerSlots_bss_805D2B00[lbl_806CF140], 1);
        VsVec a = VSMode_FrameUpdate_rodata_80320D5C;
        a.x = cp0[1];
        a.z = cp0[3];
        VsVec b = VSMode_FrameUpdate_rodata_80320D68;
        b.x = cp1[1];
        b.z = cp1[3];
        if (JObj_IsForwardDotBelowThreshold(g_playerRenderObj, &a, &b) == 1) {
            Jyugemu_ReverseFlag_SetState(reverseFlag, 1);
            stats = VsTitleStats();
            if (stats != 0) {
                TitleStats_AccumDistanceCounter(stats, GetDisplayBufferIndex(), 1);
            }
        } else {
            Jyugemu_ReverseFlag_SetState(reverseFlag, 0);
            stats = VsTitleStats();
            if (stats != 0) {
                TitleStats_AccumDistanceCounter(stats, GetDisplayBufferIndex(), 0);
            }
        }
        if (g_isCommHost == 1) {
            for (int i = 0; i < 4; i++) {
                if (g_carObjects[i] != 0) {
                    KartDriver *render = CarObject_GetRenderObj(g_carObjects[i]);
                    float *c0 = Path_LookupCheckpointOffset(VSMode_FrameUpdate_bss_806D12F4, RaceScene_PlayerSlots_bss_805D2B00[i], 0);
                    float *c1 = Path_LookupCheckpointOffset(VSMode_FrameUpdate_bss_806D12F4, RaceScene_PlayerSlots_bss_805D2B00[i], 1);
                    VsVec p = VSMode_FrameUpdate_rodata_80320D74;
                    p.x = c0[1];
                    p.z = c0[3];
                    VsVec q = VSMode_FrameUpdate_rodata_80320D80;
                    q.x = c1[1];
                    q.z = c1[3];
                    if (JObj_IsForwardDotBelowThreshold(render, &p, &q) == 1) {
                        fn_801B3BC8(render->raceSlot);
                    } else {
                        fn_801B3B7C(render->raceSlot);
                    }
                }
            }
        }
    }

    shadowMode = 0;
    KartItem_UpdateShadowBillboardAndViewport(GetPlayerCarObject(), scene, shadowMode);
    if (!lbl_806D12E8) {
        lbl_806D12E8 = 1;
    }
    Fog_UpdateFromCourseScene3D();
    PathManager_UpdateAll(VSMode_FrameUpdate_bss_806D12F4);
    if (lakitu != 0 && !LakituStart_UpdateCountdown(lakitu)) {
        LakituStart_Dtor(lakitu, 1);
        lakitu = 0;
    }
    Jyugemu_Flag_Tick(goalFlag);
    Jyugemu_ReverseFlag_Tick(reverseFlag);
    LapBannerScene_UpdateAndDriveAnim(lapBanner);
    CourseEnvironment_UpdateAndCullZones_Timed(environment);

    /* rank among the humans, and the gap to the neighbours */
    for (int i = 0; i < 4; i++) {
        if (g_carObjects[i] != 0) {
            KartDriver *render = CarObject_GetRenderObj(g_carObjects[i]);
            int n = 0;
            for (int j = 0; j < 4; j++) {
                if (i != j && g_carObjects[j] != 0 &&
                    CarObject_GetRenderObj(g_carObjects[j])->airState < render->airState) {
                    n++;
                }
            }
            render->humanRank = n;
        }
    }
    for (int i = 0; i < 4; i++) {
        if (g_carObjects[i] != 0) {
            KartDriver *render = CarObject_GetRenderObj(g_carObjects[i]);
            if (render->humanRank == 0) {
                render->gapToLeader = -1;
                render->gapToNext = -1;
                for (int j = 0; j < 4; j++) {
                    if (g_carObjects[j] != 0) {
                        int gap = Race_CompareKartProgress(VSMode_FrameUpdate_bss_806D12F4, RaceScene_PlayerSlots_bss_805D2B00[i], RaceScene_PlayerSlots_bss_805D2B00[j]);
                        CarObject_GetRenderObj(g_carObjects[j])->gapToLeader = gap;
                    }
                }
            } else {
                for (int j = 0; j < 4; j++) {
                    if (g_carObjects[j] != 0) {
                        if (VsRank(CarObject_GetRenderObj(g_carObjects[j])) == VsRank(render) - 1) {
                            render->gapToNext =
                                Race_CompareKartProgress(VSMode_FrameUpdate_bss_806D12F4, RaceScene_PlayerSlots_bss_805D2B00[j], RaceScene_PlayerSlots_bss_805D2B00[i]);
                        }
                    }
                }
            }
        }
    }

    CObj_LoadProjMatrix(scene, &s_vsProj);
    CObj_ApplyScissor(scene, &s_vsScissor);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(s_vsProj, s_vsScissor);

    if (g_rendererGateFlag == 1 && IsRaceStarted() == 1 && g_raceTimeRemaining > 0.0f) {
        float t;
        if (g_isCommHost == 1) {
            t = g_raceTimeRemaining - 0.016666668f;
        } else {
            t = RingBuffer_GetEntryHead()->timeRemaining;
        }
        g_raceTimeRemaining = t;
        if ((float)(double)t <= 0.0f) {
            if (g_playerRenderObj->goalReached == 0) {
                fn_80253BE4(hud);
            }
            g_sceneTransitionTimer = 0xB4;
            g_raceTimeRemaining = 0.0f;
            fn_8016C554(0);
            fn_801B12A0();
        }
    }
    if (g_isCommHost == 1) {
        RingBuffer_GetEntryHead()->timeRemaining = g_raceTimeRemaining;
    }

    Tachometer_RenderDigits();
    HitMessageOverlay_FrameUpdate();
    HUD_SetCurrentLap(hud, g_currentLap);
    fn_80253FD8(hud, g_raceTimeRemaining);
    fn_80253EBC(hud, 100.0f * CarObject_CalcSpeedRatio(GetPlayerCarObject()));
    fn_80253EC0(hud, KartItem_GetCurrentSpeedWithBonus(GetPlayerCarObject()));
    fn_80253EC4(hud, g_currentLapTime);
    fn_80253F2C(hud, g_bestLapTime);
    HUD_SetRacePosition(hud, g_finalRacePosition);
    fn_80253E18(hud, g_playerRenderObj->coins);
    TransitionEffect_Tick(SINGLETON_INSTANCE(lbl_806D109C));
    if (!g_finalLapBannerShown && g_currentLap >= g_totalLaps) {
        g_finalLapBannerShown = 1;
        fn_80253DF0(hud);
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
            g_finalRacePosition = g_playerRenderObj->airState;
            RaceResult_StoreLatest(GetKartSlotCharId(VSMode_FrameUpdate_bss_806D12EC), g_finalRacePosition, g_bestLapTime,
                                   g_totalRaceTime);
            g_raceResultCode = RaceResult_InsertSortedRank(GetKartSlotCharId(VSMode_FrameUpdate_bss_806D12EC), g_finalRacePosition,
                                                           g_bestLapTime, g_totalRaceTime);
            SetRaceResultLatestPtr(REG_ARGS1((void *)g_raceResultCode)); /* r3 still holds the rank just stored */
            fn_80253D00(hud);
            Object_SetByte10_Return1(scene, 1);
            if (g_finalRacePosition == 0) {
                Jyugemu_Flag_SetKartDriver(goalFlag, g_playerRenderObj);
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
                LapBannerScene_TriggerBannerAnim(lapBanner);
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

    HUD_FrameUpdate(hud);
    clItemBoxManager_Update(SINGLETON_INSTANCE(lbl_806D10D0));
    fn_8013A534();
    if (g_weatherSystem != 0) {
        fn_8016B32C(g_weatherSystem);
    }
    if (g_isCommHost) {
        /* host: publish each kart's next roulette value */
        for (int i = 0; i < 4; i++) {
            if (g_carObjects[i] != 0) {
                unsigned short next = g_itemSelects[i]->slot + 1;
                RingBuffer_GetKartSlot(i)->rouletteSlot = next;
            }
        }
    }
    if (!lbl_806D0051 && pad->Pressed(0x400) == 1) {
        return 4;
    }
    return -2;
}
#undef self
#pragma use_lmw_stmw reset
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

