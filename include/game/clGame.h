#ifndef GAME_CLGAME_H
#define GAME_CLGAME_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct CharacterDataEntry;
struct KartDriver;

#ifdef __cplusplus
extern "C" {
#endif

struct CharacterDataEntry *GetCharacterDataEntry(int id);
const char *GetCollisionFilename(void);
void *GetCourseBgmEntry(void);
void *GetCourseScene3D(void);
float GetCourseStartYaw(void);
int GetDisplayBufferIndex(void);
void *GetDisplayContext(int);
const char **GetKartModelNameEntry(int chara, int arg);
int GetKartSlotCharId(int slot);
struct KartDriver *GetKartSlotKartVariant(int slot);
int GetKartStartSlot(int);
void *GetPlayerCarObject(void);
void *GetRaceContextPtr(void);
void GetStartPosition(int idx, float *x, float *y, float *z);
unsigned char Input_IsItemButtonPressed(void *input);
unsigned char IsRaceStarted(void);
void IsTimerModeEnabled(void);
void ItemUse_ResetAllKartUseSlots(void);
u8 NameCheck_CardName(u16 *);
void PlayerData_ResetForFlow(void);
void ProcessSystemTick(int arg);
void RaceFlow_ResetState_FullColdInit(void);
int RaceResult_InsertSortedRank(int charId, int pos, float best, float total);
void RaceResult_StoreLatest(int charId, int pos, float best, float total);
float RaceScene_GetPerspFovyForCup(void);
int RaceSlot_GetDriverId(int);
void RaceSlot_InitSlot(int, int, int, int, int);
void RaceSlot_ResetAll(void);
int RaceSlot_SetItemSlotByte(int, int, unsigned char);
unsigned char *RankSlot_GetByIndex(int i);
void SetCardVolumeFlagByte(u8);
void SetCourseParams(int course, int a, int b, int c);
void SetCourseScene3D(void *scene);
void SetKartVariant(int);
void SetLocalPcbRole(int role);
void SetPlayerCarObject(void *car);
void SetRaceResultLatestPtr(REG_ARGS1(void *p));
void SetReverseRoundFlag(int on);
void SetSyncTarget(int);
void SetTimerModeEnabled(int);
int VSMode_SeedRandomItemSequence(int, int, int);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLGAME_H */
