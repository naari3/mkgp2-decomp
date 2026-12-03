/* Backup_PublishShadowCopy_Inline @ 0x80075470 (size 0x220).
 * Publishes the backup working copy (g_backupData) to g_backupShadowCopy when
 * backup is available and idle; returns 1 on publish, 0 otherwise. */
#pragma use_lmw_stmw on

#include "game/BackupShadowCopy.h"

int Backup_PublishShadowCopy_Inline(void) {
    if (g_backupAvailable == 0) {
        return 0;
    }
    if (g_backupBusy != 0) {
        return 0;
    }
    BackupWriteSlot1(0, &g_backupData);
    Backup_CopyToPublished();
    return 1;
}
