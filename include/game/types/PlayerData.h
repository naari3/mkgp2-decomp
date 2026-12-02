#ifndef GAME_TYPES_PLAYERDATA_H
#define GAME_TYPES_PLAYERDATA_H

/* The save record a card holds (0x1DC bytes).
 * Keep the member count at 42 or below and leave padding unnamed: a C++
 * copy of a struct with more than 42 members becomes an out-of-line
 * __as call, and named padding would be copied too. CardRW_DataRepair_Page
 * and the receipt and backup paths copy the whole record. */
typedef struct PlayerData PlayerData;
struct PlayerData {
    /* 0x000 */ unsigned short name[6]; /* six UTF-16 units */
    /* 0x00C */ unsigned char volume; /* 0..4, default 2; WeatherSystem_PickVariant maps it to 0x00..0x7F */
    /* 0x00D */ unsigned char item; /* last selected item index (fn_801D5F74) */
    /* 0x00E */ unsigned short wins;
    /* 0x010 */ unsigned short losses;
    /* 0x014 */ unsigned int raceTime;
    /* 0x018 */ unsigned char cup;
    /* 0x019 */ unsigned char longRound;
    /* 0x01A */ unsigned char reverse;
    /* 0x01C */ int ccClass;
    /* 0x020 */ int character;
    /* 0x024 */ int kart;
    /* 0x028 */ unsigned char completed[2][32]; /* [cc - 1][index] */
    /* 0x068 */ unsigned char visited[2][32];
    /* 0x0A8 */ unsigned char unlockFlags[0x79];
    /* 0x121 */ unsigned char extraFlags[0x69];
    /* 0x18C */ int selected[3];
    /* 0x198 */ signed char playsLeft; /* a written card starts with 50; shown on the card check page */
    /* 0x199 */ unsigned char update; /* set when a save starts (card tag UPDATE) */
    /* 0x19A */ unsigned char b19A;
    /* 0x19B */ unsigned char title; /* get_title_name(title, titleParam, titleName) */
    /* 0x19C */ unsigned char titleParam; /* default 0xFF */
    /* 0x19D */ unsigned char camera; /* NamCam photo on (card tag CAMERA-TAG), default 1 */
    /* 0x19E */ unsigned char voice; /* voice stream volume 255 or 0, default 1 */
    /* 0x19F */ unsigned char volumeFlag; /* SetCardVolumeFlagByte */
    /* 0x1A0 */ unsigned char b1A0;
    /* 0x1A4 */ unsigned int language; /* isJapanese() at reset */
    /* 0x1A8 */ unsigned char allItems; /* set when every item is unlocked */
    /* 0x1AC */ int raceCount;
    /* 0x1B0 */ unsigned char special; /* PlayerData_Construct `special` */
    /* 0x1B1 */ unsigned char titleName;
    /* 0x1B4 */ int coinMilage;
    /* 0x1B8 */ signed char variant;
    /* 0x1B9 */ unsigned char kartVariant;
    /* 0x1BA */ unsigned char cupRank[3][8];
    /* 0x1D4 */ unsigned int lastCupCc; /* cc of the last GP cup that raised cupRank */
    /* 0x1D8 */ unsigned char lastCupFinal; /* that cup was a round >= 4 */
    /* 0x1D9 */ signed char cardState;
    /* 0x1DA */ signed char streak;
};

typedef char PlayerData_size_check[sizeof(PlayerData) == 0x1DC ? 1 : -1];

#endif /* GAME_TYPES_PLAYERDATA_H */
