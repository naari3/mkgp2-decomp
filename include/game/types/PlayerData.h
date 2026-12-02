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
    /* 0x00C */ unsigned char byte00C;
    /* 0x00D */ unsigned char item;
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
    /* 0x199 */ unsigned char b199;
    /* 0x19A */ unsigned char b19A;
    /* 0x19B */ unsigned char b19B;
    /* 0x19C */ unsigned char b19C;
    /* 0x19D */ unsigned char b19D;
    /* 0x19E */ unsigned char b19E;
    /* 0x19F */ unsigned char b19F;
    /* 0x1A0 */ unsigned char b1A0;
    /* 0x1A4 */ unsigned int word1A4;
    /* 0x1A8 */ unsigned char byte1A8;
    /* 0x1AC */ int raceCount;
    /* 0x1B0 */ unsigned char byte1B0;
    /* 0x1B1 */ unsigned char byte1B1;
    /* 0x1B4 */ int coinMilage;
    /* 0x1B8 */ unsigned char variant;
    /* 0x1B9 */ unsigned char kartVariant;
    /* 0x1BA */ unsigned char cupRank[3][8];
    /* 0x1D4 */ unsigned int word1D4;
    /* 0x1D8 */ unsigned char byte1D8;
    /* 0x1D9 */ signed char cardState;
    /* 0x1DA */ signed char streak;
};

typedef char PlayerData_size_check[sizeof(PlayerData) == 0x1DC ? 1 : -1];

#endif /* GAME_TYPES_PLAYERDATA_H */
