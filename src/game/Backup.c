/* Backup record defaults, publishing and the card capture stamp
 * @ 0x80074190..0x80074910: Backup_LoadFromMemoryOrInit,
 * Backup_PublishShadowCopy, Backup_GetMinutesSinceBoot and card_backup. */
#pragma use_lmw_stmw on

#include "game/Backup_GetMinutesSinceBoot_private.h"
#include "game/types/CoinCounters.h"

extern void AmCoin_GetStats(CoinCounters *out);

/* Fills the backup working copy with the factory settings: game options,
 * calibration defaults and the coin/credit counters read back from the
 * coin unit, then stamps it with the current time.  Returns 0 when the
 * backup is unavailable or busy. */
int Backup_LoadFromMemoryOrInit(void)
{
    CoinCounters coins;

    if (g_backupAvailable == 0) {
        return 0;
    }
    if (g_backupBusy != 0) {
        return 0;
    }

    g_backupData.region = 0;
    g_backupData.cabinet = 1;
    g_backupData.steeringPower = 2;
    g_backupData.camera = 1;
    g_backupData.debugDisplay = 0;
    g_backupData.b28 = 0;
    g_backupData.vsBonus = 0;
    if (g_backupData.region == 0) {
        g_backupData.cardRw = 1;
        g_backupData.cardRwAvailable = 1;
        g_backupData.coin = 1;
        g_backupData.b26 = 1;
    } else if (g_backupData.region == 1) {
        g_backupData.cardRw = 1;
        g_backupData.cardRwAvailable = 1;
        g_backupData.coin = 0;
        g_backupData.b26 = 1;
    } else {
        g_backupData.cardRw = 0;
        g_backupData.cardRwAvailable = 0;
        g_backupData.coin = 0;
        g_backupData.b28 = 1;
        g_backupData.b26 = 0;
    }

    g_backupData.b2B = 0x60;
    g_backupData.volume = 0x0C;
    g_backupData.effectsVolume = 0x08;
    g_backupData.soundMode = 0x78;
    g_backupData.b2F = 0x55;
    g_backupData.soundOption = 0x3F;
    g_backupData.streamVolume = 0x3F;
    g_backupData.steerCalib = 0x7FFF;
    g_backupData.posCalib = 0x1FF;
    g_backupData.accelCalib = 0;
    g_backupData.brakeCalib = 0;
    g_backupData.itemButton2000 = 1;
    g_backupData.itemButton400 = 1;
    g_backupData.namCamOffsetY = 0x0C;
    g_backupData.namCamOffsetX = -0x10;
    g_backupData.freeVs2P = 0;
    g_backupData.freeVs3P = 0;
    g_backupData.freeVs4P = 0;
    g_backupData.schedule[0].hour = 0;
    g_backupData.schedule[0].minute = 0;
    g_backupData.schedule[1].hour = 0;
    g_backupData.schedule[1].minute = 0;
    g_backupData.schedule[2].hour = 0;
    g_backupData.schedule[2].minute = 0;
    g_backupData.schedule[3].hour = 0;
    g_backupData.schedule[3].minute = 0;
    g_backupData.schedule[4].hour = 0;
    g_backupData.schedule[4].minute = 0;
    g_backupData.schedule[5].hour = 0;
    g_backupData.schedule[5].minute = 0;
    g_backupData.schedule[6].hour = 0;
    g_backupData.schedule[6].minute = 0;
    g_backupData.captured = 0;
    g_backupData.printCount = 0;
    g_backupData.receiptTest = 0;

    AmCoin_GetStats(&coins);
    g_backupData.coinsSeen = coins.totalCoins;
    g_backupData.creditsSeen = coins.serviceCredits;
    g_backupData.version = 0x0F;
    g_backupData.w08 = 0;
    g_backupData.id = -1;
    g_backupData.time = OSGetTime();
    return 1;
}

/* Stamps the backup working copy with OSGetTime() and, when backup is
 * available and idle, publishes it to g_backupShadowCopy. */
void Backup_PublishShadowCopy(void) {
    BACKUP_WORDS(g_backupData).time = OSGetTime();
    if (g_backupAvailable != 0 && g_backupBusy == 0) {
        BackupWriteSlot1(0, &g_backupData);
        Backup_CopyToPublished();
    }
}

static inline unsigned int CalendarSeconds(const OSCalendarTime *time)
{
    return (time->year - 2000) * 32140800
        + time->mon * 2678400 + (time->mday - 1) * 86400
        + time->hour * 3600 + time->min * 60 + time->sec;
}

unsigned char Backup_GetMinutesSinceBoot(unsigned int threshold)
{
    OSCalendarTime boot;
    OSCalendarTime now;
    OSTicksToCalendarTime(g_backupData.time, &boot);
    OSTicksToCalendarTime(OSGetTime(), &now);
    return (CalendarSeconds(&now) - CalendarSeconds(&boot)) / 3600 >= threshold;
}

/* Captures the calendar time into the record, then publishes it. */
void card_backup(void)
{
    OSCalendarTime calendar;
    OSTicksToCalendarTime(OSGetTime(), &calendar);
    *(OSCalendarTime *)&g_backupData.savedAt = calendar;
    if (g_backupAvailable != 0 && g_backupBusy == 0) {
        BackupWriteSlot1(0, &g_backupData);
        Backup_CopyToPublished();
    }
}
