#ifndef GAME_CLCSSCENEPLAYDEMOPRIVATE_H
#define GAME_CLCSSCENEPLAYDEMOPRIVATE_H
/* Declarations for clCSScenePlayDemo.cpp (the attract-mode demo race scene
 * and its DemoRace): the race globals and functions the unit uses. */
#include "game/GameIds.h"
#include "game/types/PlayerData.h"
#include "game/clGameMain.h"
#include "game/clEnemyParam.h"
#include "game/LakituStart.h"
#include "game/RaceContext.h"
#include "game/Scene3D.h"
#include "game/types/reg_args.h"
#include "game/clItemBoxManager.h"
#include "game/LapBanner.h"
#include "game/RaceContext.h"

#include "game/mapeffect/WeatherSystem.h"

#include "game/clsound/ClSound.h"


// This caller passes the full integer alpha, before the callee narrows it.
#define DebugDraw_ScreenFill fn_80181790_ByteAlphaDeclaration
#include "game/DemoKartScene.h"
#include "game/clItemBoxManager.h"
#include "game/types/clItemBoxManager.h"
#include "game/LakituStart.h"
#include "game/LapBanner.h"
#include "game/Scene3D.h"
#undef DebugDraw_ScreenFill

extern "C" {
extern class clCarObject *g_carObjects[4];
extern struct ItemSelect *g_itemSelects[4];
extern struct clScreenEffect *g_screenEffect;
extern int g_totalLaps;
extern int g_currentLap;
void Jyugemu_Flag_Render(void *);
void Jyugemu_ReverseFlag_Render(void *);
void AISystem_RenderAll(void *, int);
void CollisionMgr_Render(void *);
void AutoDrive_DebugDraw();
struct KartDriver *RaceSlot_GetDriverPtr(int);
void CoinRows_DrawTimed();
#include "game/TransitionEffect.h"
#include "game/ItemSelect.h"
#include "sysdolphin/baselib/lobj.h"
void DebugDraw_ScreenFill(clCamera *, int, int, int, int, int, float);
}

#include "game/singleton/ItemBoxManager.h"
#include "game/singleton/ScreenEffect.h"


struct Checkpoint163 { int pad0; float x, y, z; };

extern "C" {
extern int g_battleRouletteCounter, g_finalRacePosition, g_raceResultCode;
extern unsigned char g_raceEnded, g_raceTimerOn, g_finalLapBannerShown, g_lapChangePending;
extern float g_raceTimeRemaining, g_bestLapTime, g_totalRaceTime;
extern const float g_attractFadeFrames;
extern const Vec demoZero1, demoZero2;
extern Vec g_playDemoEye, g_playDemoInterest;
int BattleRoulette_TickAndGetCounter();
#include "game/clGame.h"
struct KartDriver;
float AutoDrive_CalcInput(struct KartDriver *, struct PathManager *, float *, int);
unsigned char IsRaceStarted();
#include "game/car.h"
#include "game/ItemSelect.h"
#include "game/ThinkBoxCreate.h"
Checkpoint163 *Path_LookupCheckpointOffset(struct PathManager *path, int, int);
void Jyugemu_ReverseFlag_SetState(void *, int);
void CollisionMgr_Update(void *);
void PathManager_UpdateAll(struct PathManager *);
void Jyugemu_Flag_Tick(void *);
void Jyugemu_ReverseFlag_Tick(void *);
#include "game/TransitionEffect.h"
#include "game/ISESlot.h"

int GetKartSlotCharId(int);
void RaceResult_StoreLatest(int, int, float, float);
int RaceResult_InsertSortedRank(int, int, float, float);
#include "game/CObjLineBuffer.h"
void Jyugemu_Flag_SetKartDriver(void *, void *);
void CoinSystem_TimedUpdate();
float Saturate_Double(float, float, float);
}
struct HSD_LObj;
#include "game/types/CourseEnvironment.h"
#include "game/types/PathManager.h"
#include "game/types/clCamera.h"
#include "game/types/LakituStart.h"
#include "game/types/JyugemuFlag.h"
#include "game/types/JyugemuReverseFlag.h"
#include "game/types/FinalLapBanner.h"
#include "game/types/clObjCollChecker.h"
#include "game/types/AISystem.h"
#include "game/types/ItemSelect.h"
struct DVDFile163 { char pad0[0x30]; unsigned int start, length; char pad38[4]; };
struct DemoEntry163 { int character, cup, round, variant, reverse; const char *file; };
struct DemoRodata163 {
    char pad0[0x44c];
    DemoEntry163 entries[4];
    char pad4ac[0xa4];
    char sizeFormat[0x18];
    char fileSizeFormat[0x1c];
    char readFormat[0x1c];
    char lakituName[1];
};
#include "game/types/RaceLimits163.h"
extern "C" {
extern const float Scene_80164614_rodata_80369798[255];
extern unsigned int *HSD_RandSeedPtr;
extern int g_gameMode, g_cupId, g_longRoundFlag, g_courseVariantIdx, g_roundIndex, g_reverseRoundFlag;
extern enum CcClass g_ccClass;
extern unsigned char g_roundItemChoices[3], g_isCommHost;
extern int __OSCurrHeap, g_itemChoiceMode, g_spawnedKartCount, g_vsPeerLap, g_kartStartSlot, g_sceneTransitionTimer;
extern RaceLimits163 DEMO[8][6];
extern float g_currentLapTime, g_lapBonusTimeDelta;
void SpriteHandle_ResetAll();
#include "game/types/reg_args.h"
void EnemyItemDegu_ResetItemCycle();
void ReplayRandCursor_Reset(REG_ARGS1(void *)); /* the callee ignores its parameter */
void srand(unsigned int seed);
void Rand_SetSeedDebug(int);
unsigned char RandSeedDebug_SetEnable(unsigned char);
#include "game/clGame.h"
void SetReverseRoundFlag(int);
void DebugPrintf(const char *, ...);
#include "game/MemoryManager_Alloc.h"
void *memset(void *, int, unsigned long);
void *memcpy(void *, const void *, unsigned long);
int DVDOpen(const char *, DVDFile163 *);
void *OSAllocFromHeap(int, unsigned long);
int DVDLoad_WaitIfSamePage(unsigned int);
int DVDReadPrio(DVDFile163 *, void *, int, int, int);
void DVDLoad_RecordOpStart(unsigned int);
void OSFreeToHeap(int, void *);
void DVDClose(DVDFile163 *);
void RaceSlot_ResetAll();
void HSD_FObjForceLinearInterp(int);
void SetLocalPcbRole(int);
void RankSlot_ResetAll();
void RaceScene_ClearPlayerSlotPointers();
#include "game/TransitionEffect.h"
void CourseData_GetOrCreate(int, int, int);
#include "sysdolphin/baselib/lobj.h"
void CoinSystem_Init(int, int);
float GetCourseStartYaw();
struct KartDriver;
void SceneFlow_SetPlayDemoActive(unsigned char);
void *CourseData_GetDefaultPathKey_Safe();
struct KartModelFiles *GetKartModelNameEntry(int, int);
float GetCourseFarPlane();

void AutoDrivePath_Load();
void PreloadEffectResources(int);

void PreloadItemResources(int);
}
#endif /* GAME_CLCSSCENEPLAYDEMOPRIVATE_H */
