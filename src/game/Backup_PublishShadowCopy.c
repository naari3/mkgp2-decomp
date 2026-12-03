/* Backup_PublishShadowCopy @ 0x80074370 (size 0x21C).
 * Stamps the backup working copy with OSGetTime() and, when backup is
 * available and idle, publishes it to g_backupShadowCopy. */
#pragma use_lmw_stmw on

#include "game/BackupShadowCopy.h"

void Backup_PublishShadowCopy(void) {
    g_backupData.time = OSGetTime();
    if (g_backupAvailable != 0 && g_backupBusy == 0) {
        BackupWriteSlot1(0, &g_backupData);
        Backup_CopyToPublished();
    }
}
