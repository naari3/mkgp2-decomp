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
extern BackupData lbl_80598A60;
extern void fn_80289A90(CoinCounters *out);

int Backup_LoadFromMemoryOrInit(void)
{
    CoinCounters coins;

    if (lbl_806D1120 == 0) {
        return 0;
    }
    if (lbl_806D1128 != 0) {
        return 0;
    }

    lbl_80598A60.region = 0;
    lbl_80598A60.cabinet = 1;
    lbl_80598A60.steeringPower = 2;
    lbl_80598A60.camera = 1;
    lbl_80598A60.debugDisplay = 0;
    lbl_80598A60.b28 = 0;
    lbl_80598A60.vsBonus = 0;
    if (lbl_80598A60.region == 0) {
        lbl_80598A60.cardRw = 1;
        lbl_80598A60.cardRwAvailable = 1;
        lbl_80598A60.coin = 1;
        lbl_80598A60.b26 = 1;
    } else if (lbl_80598A60.region == 1) {
        lbl_80598A60.cardRw = 1;
        lbl_80598A60.cardRwAvailable = 1;
        lbl_80598A60.coin = 0;
        lbl_80598A60.b26 = 1;
    } else {
        lbl_80598A60.cardRw = 0;
        lbl_80598A60.cardRwAvailable = 0;
        lbl_80598A60.coin = 0;
        lbl_80598A60.b28 = 1;
        lbl_80598A60.b26 = 0;
    }

    lbl_80598A60.b2B = 0x60;
    lbl_80598A60.volume = 0x0C;
    lbl_80598A60.effectsVolume = 0x08;
    lbl_80598A60.soundMode = 0x78;
    lbl_80598A60.b2F = 0x55;
    lbl_80598A60.soundOption = 0x3F;
    lbl_80598A60.streamVolume = 0x3F;
    lbl_80598A60.steerCalib = 0x7FFF;
    lbl_80598A60.posCalib = 0x1FF;
    lbl_80598A60.accelCalib = 0;
    lbl_80598A60.brakeCalib = 0;
    lbl_80598A60.itemButton2000 = 1;
    lbl_80598A60.itemButton400 = 1;
    lbl_80598A60.namCamOffsetY = 0x0C;
    lbl_80598A60.namCamOffsetX = -0x10;
    lbl_80598A60.freeVs2P = 0;
    lbl_80598A60.freeVs3P = 0;
    lbl_80598A60.freeVs4P = 0;
    lbl_80598A60.schedule[0].hour = 0;
    lbl_80598A60.schedule[0].minute = 0;
    lbl_80598A60.schedule[1].hour = 0;
    lbl_80598A60.schedule[1].minute = 0;
    lbl_80598A60.schedule[2].hour = 0;
    lbl_80598A60.schedule[2].minute = 0;
    lbl_80598A60.schedule[3].hour = 0;
    lbl_80598A60.schedule[3].minute = 0;
    lbl_80598A60.schedule[4].hour = 0;
    lbl_80598A60.schedule[4].minute = 0;
    lbl_80598A60.schedule[5].hour = 0;
    lbl_80598A60.schedule[5].minute = 0;
    lbl_80598A60.schedule[6].hour = 0;
    lbl_80598A60.schedule[6].minute = 0;
    lbl_80598A60.captured = 0;
    lbl_80598A60.printCount = 0;
    lbl_80598A60.b270 = 0;

    fn_80289A90(&coins);
    lbl_80598A60.coinsSeen = coins.totalCoins;
    lbl_80598A60.creditsSeen = coins.serviceCredits;
    lbl_80598A60.version = 0x0F;
    lbl_80598A60.w08 = 0;
    lbl_80598A60.id = -1;
    lbl_80598A60.time = OSGetTime();
    return 1;
}
