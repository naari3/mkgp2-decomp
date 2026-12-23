#ifndef GAME_BACKUP_H
#define GAME_BACKUP_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void Backup_PublishShadowCopy(void *backup);
void Backup_PublishShadowCopy_Inline(void);
void OperationClock_Commit(void);
unsigned long PcbIdToIp_GetCached(int);
void *TaRecord_GetEntry_Indexed(int a, int b, int c, int d, int e);
float TaRecord_GetTime_Current(int row);
void card_backup(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_BACKUP_H */
