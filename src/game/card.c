/* card_backup @ 0x800746A8: capture calendar time, then publish the backup. */
#pragma use_lmw_stmw on
#include "game/Backup_GetMinutesSinceBoot_private.h"

void card_backup(void)
{
    OSCalendarTime calendar;
    OSTicksToCalendarTime(OSGetTime(), &calendar);
    *(OSCalendarTime *)&g_backupData.blk064.w[1] = calendar;
    if (g_backupAvailable != 0 && g_backupBusy == 0) {
        BackupWriteSlot1(0, &g_backupData);
        Backup_CopyToPublished();
    }
}
