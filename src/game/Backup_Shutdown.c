/* Commit the operation clock and play-time stats on shutdown. */
#include "game/types/OperationClockState.h"

extern unsigned char g_backupAvailable;
extern OperationClockState g_operationClock;
extern void OperationClockState_CommitDelta(OperationClockState *state);
extern void PlayStats_AddTotalPlaySeconds(int seconds);
extern void PlayStats_PublishStatsBlockShadow(void);

void Backup_Shutdown(void)
{
    if (g_backupAvailable != 0) {
        OperationClockState_CommitDelta(&g_operationClock);
        PlayStats_AddTotalPlaySeconds(g_operationClock.deltaSeconds);
        PlayStats_PublishStatsBlockShadow();
        g_backupAvailable = 0;
    }
}
