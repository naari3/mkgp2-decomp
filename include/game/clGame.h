#ifndef GAME_CLGAME_H
#define GAME_CLGAME_H

#include "game/GameIds.h"
#include "game/types/teSingleton.h"
#include "game/types/SpawnRow.h"
#include "game/types/RankEntry.h"
#include "game/types/CourseObject.h"
#include "game/types/Vec.h"

struct KartModelFiles;
struct CharacterData;
struct KartDriver;
struct RankSlot;

struct clCamera;

struct CharacterData *GetCharacterDataEntry(int i);
const char *GetCollisionFilename(void);
struct SpawnRow *GetCourseItemBoxes(void);
struct clCamera *GetCourseScene3D(void);
float GetCourseStartYaw(void);
int GetDisplayBufferIndex(void);
Vec *GetFinishLineSegment(void);
void *GetDisplayContext(int);
struct KartModelFiles *GetKartModelNameEntry(int chara, int kart = -1);
int GetKartSlotCharId(int i);
struct KartDriver *RaceSlot_GetDriverPtr(int i);
int RaceSlot_SetDriverPtr(int i, struct KartDriver *driver);
int GetKartStartSlot(int);
struct clCarObject *GetPlayerCarObject(void);
struct RaceContextArray *GetRaceContextPtr(void);
int GetStartPosition(int i, float *x, float *y, float *z);
unsigned char Input_IsItemButtonPressed(int buttons);
unsigned char IsRaceStarted(void);
int IsTimerModeEnabled(void);
void RankSlot_ResetAll(void);
unsigned char NameCheck_CardName(const unsigned short *name);
void PlayerData_ResetForFlow(void);
void ProcessSystemTick(const char *msg);
void RaceFlow_ResetState_FullColdInit(void);
int RaceResult_InsertSortedRank(int charId, int pos, float score, float time);
void RaceResult_StoreLatest(int charId, int pos, float score, float time);
float GetCourseFarPlane(void);
int RaceSlot_GetDriverId(int);
int RaceSlot_InitSlot(int, int, int, int, int);
void RaceSlot_ResetAll(void);
int RaceSlot_SetItemSlotByte(int i, int slot, unsigned char v);
struct RankSlotName;
int RankSlot_AppendOrUpdate(unsigned char localPlayer, int slotIndex, int character, struct RankSlotName *name,
                            unsigned char flag18, unsigned char flag19, int icon, unsigned char finished,
                            float value20, float value24, int index);
struct RankSlot *RankSlot_GetByIndex(int i);
void SetCardUse(unsigned char v);
int SetCourseParams(int cup, int longRound, int variant, int reverse);
void SetCourseScene3D(struct clCamera *p);
void SetKartVariant(int);
int PcbRole_PromoteToClientConfirmed(void);
void SetLocalPcbRole(int role);
void SetPlayerCarObject(struct clCarObject *p);
void SetRaceResultLatest(int result); /* a RACERESULT_* code or the rank in the result table */
void SetRaceStartFlag(unsigned char v);
void SetReverseRoundFlag(int v);
void SetSyncTarget(int);
int SetTimerModeEnabled(int v);
int RaceSlot_FillRandomCpus(int, int, int);

extern unsigned char g_allCupsComplete[3];
extern unsigned char g_autoAccelerate;
extern unsigned char g_cardHasUra;
extern enum CcClass g_ccClass;
extern enum CharacterId g_characterId;
extern int g_namCamFrameChoice;
/* The start countdown: 4 before it begins, then 3, 2, 1 as each light shows
 * (LakituStart), 0 from GO on. */
extern int g_countdownPhase;
extern int g_courseVariantIdx;
extern int g_cupId;
extern int g_currentSceneState;
extern unsigned char g_firstPersonView;
extern int g_gameMode;
extern unsigned char g_gameOverReturned;
extern int g_raceRewardItem;
extern unsigned char g_isCommHost;
/* g_itemChoiceMode: ITEMCHOICE_THREE (always, outside the debug menu)
 * gives three item choices, anything else five. */
enum { ITEMCHOICE_THREE = 1 };
extern int g_itemChoiceMode;
/* The choices of one item roulette. */
static inline int ItemSelect_SlotCount(void) {
    return g_itemChoiceMode == ITEMCHOICE_THREE ? 3 : 5;
}
extern int g_kartStartSlot;
extern int g_kartVariant; /* enum KartType of the player's kart */
extern unsigned char g_lakituStartAnimDone;
/* g_localPcbRole and the roles of the sync table: which linked group a
 * cabinet belongs to. A cabinet waiting in the entry of a linked race has
 * one of the ENTRY roles until the host forms the group; then every member
 * gets PCBROLE_GROUP plus the index of the group's first cabinet, which
 * becomes its host. */
enum PcbRole {
    PCBROLE_NONE = 0,
    PCBROLE_ENTRY = 1,    /* waiting in FLOW_ENTRY */
    PCBROLE_GROUP = 2,
    PCBROLE_ENTRY_BT = 5  /* waiting in FLOW_ENTRY_BT, or for a rematch */
};
extern int g_localPcbRole; /* enum PcbRole */
extern int g_longRoundFlag;
extern unsigned char g_namCamPhotoTaken; /* set when the name camera has taken this player's photo */
/* 1 when the player's last race was not won (second or lower, or time up),
 * 0 after a win and at the start of a play; the computer karts of the next
 * race take their second set of course values then (clEnemyParam4Player). */
extern unsigned char g_nonFirstFinishFlag;
extern int g_pcbSlotMode;
/* 1 while this cabinet's role is PCBROLE_ENTRY (SetLocalPcbRole): it waits in
 * the entry of a linked race. Sent as the slot's status bit; the title screen
 * of another cabinet joins in when one it sees has it set. */
extern signed char g_pcbWaitingInEntry;
extern unsigned char g_playConfirmed;
extern struct KartDriver *g_playerRenderObj;
extern struct clShadow *g_raceShadow;
extern int g_raceCounter;
extern unsigned char g_raceEnded;
extern unsigned char g_raceTimerOn;
extern int g_reverseRoundFlag;
extern int g_roundIndex;
extern unsigned char g_roundItemChoices[3];
extern int g_spawnedKartCount;
/* The entry picked on the course select screen (GetCourseSelectEntry: two
 * to a cup, short and long), or the host's in versus; sent to the other
 * cabinets as the slot's round. Not a cup id. -1 until a course is picked. */
extern int g_courseSelection;

/* teSingleton<clGame>::ms_instance; the class is defined further down. */
extern "C++" { class clGame; }
class clGame;
clGame *clGame_GetOrCreate(void);

extern float g_pcbSendInfoValue;
extern unsigned char g_pcbSendHeadFlag2;
extern unsigned char g_pcbSendStatusFlag2;
extern unsigned char g_pcbSendStateFlag0;
/* Set once the attract loop has shown the BNG logo; later loops skip it. */
extern unsigned char g_attractBngLogoShown;
extern int g_battleLoadDone;
extern unsigned char g_cardUse;
extern int g_courseObjectLap;
extern struct clCamera *g_courseScene3D;
extern unsigned char g_lakituDropStarted;
/* The number the item roulette takes its slot from (ItemSelect::RollSlot,
 * % 3). Each mode's frame sets it: Grand Prix to rand() % 100, the attract
 * demo to the next value of its own sequence; in versus it only counts up
 * here, so the linked cabinets draw the same slots. */
extern int g_itemRouletteCounter;

int ItemRoulette_TickAndGetCounter(void);
const char *DebugOverlay_GetCupLabel(int i);
const char *DebugOverlay_GetDaytimeLabel(int i);
const char *DebugOverlay_GetLongRoundLabel(int i);
const char *GetCharacterName(int i);
struct SpawnRow *GetCoinSpawnTable(void);
const char *GetCourseAutoDrivePath(void);
void PlayerData_ApplyItemUnlockById(int id);
unsigned char PlayerData_GetUnlockedItemIdByIndex_U8(int index);
struct RankEntry *RaceResult_GetRankEntry(int i);

const char *CourseVariantTableLookup(void);
const char *GetCollisionBinFilename(void);
const char *GetCourseModelFilename(void);
CourseObject *GetCourseObjectTable(void);
const char **GetJointNameTable(void);

/* clGame: the race context singleton (teSingleton<clGame>, clGame.cpp). Its
 * instance is teSingleton<clGame>::ms_instance. */

extern "C++" {
class clGame : public teSingleton<clGame> {
public:
    clGame();
    virtual ~clGame();
};
}

#endif /* GAME_CLGAME_H */
