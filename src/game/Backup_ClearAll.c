/* Reset the backup to defaults; on a cold start also clear the play stats
 * and restart the operation clock. */
#include "game/types/BackupData.h"

typedef struct OperationClockState OperationClockState;

extern unsigned char g_backupAvailable;
extern int g_backupBusy;
extern BackupData g_backupData;
extern OperationClockState g_operationClock;
extern void *memset(void *dst, int c, unsigned long n);
extern void Backup_LoadFromMemoryOrInit(void);
extern void Backup_ClearHiScores(void);
extern void PlayStats_Clear(void);
extern void OperationClockState_CommitDelta(OperationClockState *state);
extern void OperationClockState_Reset(OperationClockState *state);
extern void OperationClockState_StartTick(OperationClockState *state);

void Backup_ClearAll(void)
{
    Backup_LoadFromMemoryOrInit();
    Backup_ClearHiScores();
    if (g_backupAvailable != 0 && g_backupBusy == 0) {
        memset(g_backupData.stats, 0, sizeof(g_backupData.stats));
        PlayStats_Clear();
        OperationClockState_CommitDelta(&g_operationClock);
        OperationClockState_Reset(&g_operationClock);
        OperationClockState_StartTick(&g_operationClock);
    }
}
