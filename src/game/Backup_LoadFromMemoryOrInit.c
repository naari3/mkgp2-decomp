/* Backup_LoadFromMemoryOrInit @ 0x80074190 (size 0x1E0).
 * Fills the backup working copy with the factory settings: game options,
 * calibration defaults and the coin/credit counters read back from the
 * coin unit, then stamps it with the current time.  Returns 0 when the
 * backup is unavailable or busy. */
#include "game/os_time.h"

#include "game/types/CoinCounters.h"


extern unsigned char lbl_806D1120; /* backup available */
extern int lbl_806D1128;           /* backup busy */
#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern void AmCoin_GetStats(CoinCounters *out);

int Backup_LoadFromMemoryOrInit(void)
{
    CoinCounters coins;

    if (lbl_806D1120 == 0) {
        return 0;
    }
    if (lbl_806D1128 != 0) {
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
