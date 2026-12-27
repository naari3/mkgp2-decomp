#ifndef GAME_CLGAME_H
#define GAME_CLGAME_H

#include "game/types/reg_args.h"

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct KartModelFiles;
struct CharacterData;
struct KartDriver;
struct RaceContextSlot;
struct RankSlot;

struct clCamera;

#include "game/GameIds.h"
#ifdef __cplusplus
extern "C" {
#endif

struct CharacterData *GetCharacterDataEntry(int id);
const char *GetCollisionFilename(void);
void *GetCourseItemBoxes(void);
struct clCamera *GetCourseScene3D(void);
float GetCourseStartYaw(void);
int GetDisplayBufferIndex(void);
void *GetDisplayContext(int);
struct KartModelFiles *GetKartModelNameEntry(int chara, int variant);
int GetKartSlotCharId(int slot);
struct KartDriver *RaceSlot_GetDriverPtr(int slot);
int RaceSlot_SetDriverPtr(int slot, struct KartDriver *driver);
int GetKartStartSlot(int);
struct clCarObject *GetPlayerCarObject(void);
struct RaceContextSlot *GetRaceContextPtr(void);
int GetStartPosition(int idx, float *x, float *y, float *z);
unsigned char Input_IsItemButtonPressed(int buttons);
unsigned char IsRaceStarted(void);
int IsTimerModeEnabled(void);
void RankSlot_ResetAll(void);
unsigned char NameCheck_CardName(const unsigned short *name);
void PlayerData_ResetForFlow(void);
void ProcessSystemTick(const char *msg);
void RaceFlow_ResetState_FullColdInit(void);
int RaceResult_InsertSortedRank(int charId, int pos, float best, float total);
void RaceResult_StoreLatest(int charId, int pos, float best, float total);
float GetCourseFarPlane(void);
int RaceSlot_GetDriverId(int);
int RaceSlot_InitSlot(int, int, int, int, int);
void RaceSlot_ResetAll(void);
int RaceSlot_SetItemSlotByte(int, int, unsigned char);
struct RankSlotName;
int RankSlot_AppendOrUpdate(unsigned char localPlayer, int slotIndex, int character, struct RankSlotName *name,
                            unsigned char flag18, unsigned char flag19, int icon, unsigned char finished,
                            float value20, float value24, int index);
struct RankSlot *RankSlot_GetByIndex(int i);
void SetCardUse(unsigned char);
int SetCourseParams(int course, int longRound, int variant, int reverse);
void SetCourseScene3D(struct clCamera *scene);
void SetKartVariant(int);
void SetLocalPcbRole(int role);
void SetPlayerCarObject(struct clCarObject *car);
#ifndef CLGAME_OWNER /* clGame.cpp defines it with the parameter it reads */
void SetRaceResultLatestPtr(REG_ARGS1(void *p));
#endif
void SetReverseRoundFlag(int on);
void SetSyncTarget(int);
int SetTimerModeEnabled(int enable);
int RaceSlot_FillRandomCpus(int, int, int);

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
struct KartDriver;
struct RaceContextSlot;
extern unsigned char g_allCupsComplete[3];
extern unsigned char g_autoAccelerate;
extern unsigned char g_cardHasUra;
extern enum CcClass g_ccClass;
extern enum CharacterId g_characterId;
extern int g_consecutiveWinsTier;
extern int g_countdownPhase;
extern int g_courseVariantIdx;
extern int g_cupId;
extern int g_currentSceneState;
extern unsigned char g_finalLapCoinJumpEnabled;
extern int g_gameMode;
extern unsigned char g_gameOverReturned;
extern int g_raceRewardItem;
extern unsigned char g_isCommHost;
extern int g_itemChoiceMode;
extern int g_kartStartSlot;
extern int g_kartVariant;
extern unsigned char g_lakituStartAnimDone;
extern int g_localPcbRole;
extern int g_longRoundFlag;
extern unsigned char g_namCamFlag;
extern unsigned char g_nonFirstFinishFlag;
extern int g_pcbSlotMode;
extern signed char g_isPcbHost; /* 1 on the cabinet that hosts the PCB link */
extern unsigned char g_playConfirmed;
extern struct KartDriver *g_playerRenderObj;
extern struct clShadow *g_raceCamera;
extern int g_raceCounter;
extern unsigned char g_raceEnded;
extern unsigned char g_raceTimerOn;
extern int g_reverseRoundFlag;
extern int g_roundIndex;
extern unsigned char g_roundItemChoices[3];
extern int g_spawnedKartCount;
extern int g_syncCupId;
#ifdef __cplusplus
}
#endif

#if defined(__cplusplus) && !defined(CLGAME_OWNER)
/* teSingleton<clGame>::ms_instance; the class is in game/types/clGame.h */
extern "C++" { class clGame; }
extern "C" clGame *g_clGameInstance;
extern "C" clGame *clGame_GetOrCreate(void);
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
struct clCamera;
extern float PCBComm_BuildBroadcastSlot_bss_806D12A8;
extern unsigned char PCBComm_BuildBroadcastSlot_bss_806D12A0;
extern unsigned char PCBComm_BuildBroadcastSlot_bss_806D12C4;
extern unsigned char clGame_bss_806D12AE;
extern unsigned char g_attractKind13Seen;
extern int g_battleLoadDone;
extern unsigned char g_cardUse;
extern int g_courseObjectLap;
extern struct clCamera *g_courseScene3D;
extern unsigned char g_lakituDropStarted;
extern int g_battleRouletteCounter;
#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/CoinSpawn.h"
#include "game/types/RankEntry.h"

#ifdef __cplusplus
extern "C" {
#endif

int BattleRoulette_TickAndGetCounter(void);
const char *DebugOverlay_GetCupLabel(int i);
const char *DebugOverlay_GetDaytimeLabel(int i);
const char *DebugOverlay_GetLongRoundLabel(int i);
const char *GetCharacterName(int i);
struct CoinSpawn *GetCoinSpawnTable(void);
void *GetCourseAutoDrivePath(void);
void PlayerData_ApplyItemUnlockById(int id);
unsigned char PlayerData_GetUnlockedItemIdByIndex_U8(int index);
struct RankEntry *RaceResult_GetRankEntry(int i);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif


#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/CourseObject.h"

#ifdef __cplusplus
extern "C" {
#endif

void *CourseVariantTableLookup(void);
const char *GetCollisionBinFilename(void);
const char *GetCourseModelFilename(void);
CourseObject *GetCourseObjectTable(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLGAME_H */
