#ifndef GAME_BACKUP_H
#define GAME_BACKUP_H

#include "game/types/TaEntry.h"

extern "C" {

void Backup_PublishShadowCopy(void);
int Backup_PublishShadowCopy_Inline(void);
extern int g_frameCounter;
extern struct OperationClockState g_operationClock;
void OperationClock_Commit(void);
unsigned int PcbIdToIp_GetCached(int id);
struct TaEntry *TaRecord_GetEntry_Current(int index);
struct TaEntry *TaRecord_GetEntry_Indexed(int index, int cc, int cup, int longRound, int reverse);
float TaRecord_GetTime_Current(int index);
void card_backup(void);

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

void Backup_Shutdown(void);
void FrameUpdate(void);
void GameBoot_Init();

}

/* Inserts a finished time into the current course's best-time list. */
int TaRecord_InsertResult(unsigned short *name, unsigned char title, unsigned char titleParam,
                          unsigned char titleName, int kart, float time);

#endif /* GAME_BACKUP_H */
