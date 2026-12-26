#ifndef GAME_BACKUP_H
#define GAME_BACKUP_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

#ifndef BACKUP_OWNER /* the callers' view; Backup.cpp defines it differently */
void Backup_PublishShadowCopy(void);
#endif
int Backup_PublishShadowCopy_Inline(void);
extern int g_frameCounter;
extern struct OperationClockState g_operationClock;
void OperationClock_Commit(void);
unsigned int PcbIdToIp_GetCached(int id);
struct TaEntry *TaRecord_GetEntry_Current(int index);
struct TaEntry *TaRecord_GetEntry_Indexed(int index, int cc, int cup, int longRound, int reverse);
float TaRecord_GetTime_Current(int row);
void card_backup(void);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/TaEntry.h"

#ifdef __cplusplus
extern "C" {
#endif

int Backup_ClearBookkeeping(void);
int Backup_ClearHiScores(void);
void Backup_ClearAll(void);
int PcbIdToIpAndModify(int id);
unsigned int OperationClock_GetLifetimeSeconds(void);
const char *PcbIdToIpString(int id);
void ServiceMode_UpdateScheduleGate(void);
int TaRecord_GetLastInsertedRank(void);
float TaRecord_GetTime_Indexed(int index, int cc, int cup, int longRound, int reverse);

/* __TIME__ and __DATE__ of the build, set by the backup init */
extern const char *g_buildTime;
extern const char *g_buildDate;

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/TaEntry.h"

#ifdef __cplusplus
extern "C" {
#endif

void Backup_Shutdown(void);
void FrameUpdate(void);
void GameBoot_Init();

#ifdef __cplusplus
}
#endif

#endif /* GAME_BACKUP_H */
