#ifndef GAME_TYPES_BACKUPDATA_H
#define GAME_TYPES_BACKUPDATA_H

#include "game/types/PlayerData.h"
#include "game/types/HiScoreName.h"
#include "game/types/OSCalendarTime.h"
#include "game/types/PlayStats.h"

/* BackupData::options.region, named as the test menu prints it. */
enum Region {
    REGION_JPN = 0,
    REGION_ENG_A = 1, /* "ENG(A)": English with the card reader */
    REGION_ENG = 2    /* English without the card */
};

/* Opening hours for one weekday (ServiceMode_UpdateScheduleGate). */
typedef struct BackupScheduleSlot {
    signed char hour, minute;
} BackupScheduleSlot;

typedef struct BackupSchedule {
    BackupScheduleSlot day[7];
} BackupSchedule;

/* What the backup keeps for the card reader and printer. One struct: the test
 * pages copy it whole (clTestMode::keptCard), and the capture code addresses
 * `player` from it (CardBackup_Capture). Padding stays unnamed so that a
 * copy leaves it out. */
typedef struct CardBackup {
    /* 0x000 */ unsigned char captured; /* the player record below is a capture */
    /* 0x004 */ OSCalendarTime savedAt; /* when the player record was captured (Backup.cpp) */
    /* 0x02C */ PlayerData player;
    /* 0x208 */ int printCount; /* cards written since the last cleaning, capped at 200; the boot printer check asks for cleaning at 100 */
    /* 0x20C */ unsigned char dispenserEmpty; /* the dispenser ran out of new cards; boot sets g_cardDispenserEmpty from it */
} CardBackup;

typedef char CardBackup_size_check[sizeof(CardBackup) == 0x210 ? 1 : -1];

/* The settings the test mode pages edit, one struct per group: the assignment
 * g_backupShadowCopy = g_backupData copies each group as one block. */
typedef struct BackupGameOptions {
    /* 0x020 */ signed char region; /* enum Region; REGION_ENG skips play time and card cups */
    /* 0x021 */ signed char cabinet; /* PCB ID 1..4 (GetDisplayBufferIndex is cabinet - 1) */
    /* 0x022 */ signed char steeringPower; /* STEERING POWER 0..2 (StrPcb::SetIntensityMode) */
    /* 0x023 */ unsigned char cardRwAvailable; /* PCB flag bit 4: the CARD R/W option can be set */
    /* 0x024 */ unsigned char cardRw; /* CARD R/W on */
    /* 0x025 */ unsigned char camera; /* CAMERA on (CameraOff is its inverse) */
    /* 0x026 */ unsigned char speedKmh; /* GAME OPTIONS speed unit: KM/H when set, MPH when 0 (Tachometer's unit index) */
    /* 0x027 */ unsigned char coin; /* COIN */
    /* 0x028 */ unsigned char b28; /* default 1 for region 2, else 0; only the backup copies read it */
    /* 0x029 */ unsigned char vsBonus; /* VS BONUS (PCB flag bit 0) */
    /* 0x02A */ unsigned char debugDisplay; /* *DEBUG DISPLAY; also skips the boot notice */
} BackupGameOptions;

typedef struct BackupSoundOptions {
    /* 0x02B */ unsigned char b2B; /* default 0x60; only the backup copies read it */
    /* 0x02C */ unsigned char volume; /* the test menu's GAME volume, 0..15, default 12 */
    /* 0x02D */ unsigned char attractVolume; /* the test menu's ATTRACT volume (clSound_setAttractVolume), 0..15, default 8 */
    /* 0x02E */ unsigned char soundMode;
    /* 0x02F */ unsigned char seGain; /* default 0x55: x/128 gain on the category 0 and 1 sound effects (ClSound) */
    /* 0x030 */ unsigned char soundOption; /* default 0x3F; VoiceSystem_Init doubles it */
    /* 0x031 */ unsigned char streamVolume; /* low 7 bits, doubled */
} BackupSoundOptions;

typedef struct BackupPanelOptions {
    /* 0x044 */ unsigned char itemButtonBlue; /* ITEM BUTTON setting: BLUE, RED or BLUE&RED (status bit 4, JVS 0x2000) */
    /* 0x045 */ unsigned char itemButtonRed;  /* status bit 8, JVS 0x400 */
    /* 0x048 */ int namCamOffsetY; /* NamCam picture offsets, default 12 and -16 */
    /* 0x04C */ int namCamOffsetX;
} BackupPanelOptions;

typedef struct BackupFreeCard {
    /* 0x050 */ unsigned char buy; /* CARD COST SETTING "BUY A CARD FREE"; credit slot 2 costs nothing */
    /* 0x051 */ unsigned char renew; /* "RENEW A CARD FREE"; credit slot 3 */
    /* 0x052 */ unsigned char rewrite; /* the same for a card rewrite (credit slot 4); no test menu line sets it */
} BackupFreeCard;

/* The backup record g_backupData (working copy; g_backupShadowCopy is the
 * published copy, 0x6A20 bytes). 0x20..0x64 are the test mode settings:
 * the names follow the GAME OPTIONS page (clTestMode.cpp,
 * GameSetting_Page) and the boot code that applies them. The publish
 * routines assign the whole record; the padding stays unnamed so that the copy
 * leaves it out. */
typedef struct BackupData {
    /* 0x000 */ unsigned char version;
    /* 0x004 */ int listenSocket; /* PcbListener's open socket, kept from its destructor to the next constructor; -1 for none */
    /* 0x008 */ int w08; /* set to 0 with the defaults; boot reinitialises the backup when it is not 0 */
    /* 0x00C */ unsigned int coinsSeen;
    /* 0x010 */ unsigned int creditsSeen;
    int : 32; /* unnamed, so not copied; keeps `time` at 0x18 where long long is 4-aligned */
    /* 0x018 */ long long time; /* OSGetTime() at the last publish */
    /* 0x020 */ BackupGameOptions options;
    /* 0x02B */ BackupSoundOptions sound;
    /* 0x034 */ int steerCalib;
    /* 0x038 */ int posCalib;
    /* 0x03C */ int brakeCalib;
    /* 0x040 */ int accelCalib;
    /* 0x044 */ BackupPanelOptions panel;
    /* 0x050 */ BackupFreeCard freeCard;
    /* 0x053 */ BackupSchedule schedule; /* per weekday (ServiceMode_UpdateScheduleGate) */
    /* 0x064 */ CardBackup card;
    /* 0x274 */ PlayStats stats; /* g_playStats as last saved */
    /* 0x4E0 */ HiScoreName names[2][9][2][2][10];
    /* 0x31E0 */ float times[2][9][2][2][50];
    void SaveWrittenPlayer(PlayerData *player);
} BackupData;

typedef char BackupData_size_check[sizeof(BackupData) == 0x6A20 ? 1 : -1];

extern "C" {
extern BackupData g_backupData;       /* working copy */
extern BackupData g_backupShadowCopy; /* published copy */
}

#endif /* GAME_TYPES_BACKUPDATA_H */
