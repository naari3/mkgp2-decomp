#ifndef GAME_TYPES_PLAYSTATS_H
#define GAME_TYPES_PLAYSTATS_H

/* Operator play statistics, 0x26C bytes (g_playStats; saved as
 * BackupData::stats through PlayStats_CopyStatsBlock). Members as the
 * PlayStats_Counters, PlayStats_Session and PlayStats_Accumulate units
 * update them; the gaps are not written by any of them. */
typedef struct TaCourseStats {
    unsigned int plays;
    unsigned int best;
} TaCourseStats;

typedef struct PlayStats {
    /* 0x000 */ unsigned int totalPlaySeconds;
    /* 0x004 */ unsigned int sessionSeconds;
    /* 0x008 */ unsigned int singlePlayJoins;
    /* 0x00C */ unsigned int coinsInserted;
    /* 0x010 */ unsigned int creditsAdded;
    /* 0x014 */ unsigned int wins;
    /* 0x018 */ unsigned int playFrames;
    /* 0x01C */ unsigned int vs2PJoins;
    /* 0x020 */ unsigned int vs2PlusJoins;
    /* 0x024 */ unsigned int vs3PlusJoins;
    /* 0x028 */ unsigned int vs4PJoins;
    /* 0x02C */ unsigned int gpByCc[3];
    /* 0x038 */ unsigned int mode2ByCc[3];
    /* 0x044 */ unsigned int mode1Cc1;
    /* 0x048 */ unsigned int mode1Cc2;
    /* 0x04C */ unsigned int grandPrixSeconds;
    /* 0x050 */ unsigned int gpFrames;
    /* 0x054 */ unsigned int allCups3rd[3];   /* per cc class */
    /* 0x060 */ unsigned int allCupsFinal[3]; /* per cc class */
    /* 0x06C */ unsigned int mode2Frames;
    /* 0x070 */ unsigned int vsPeers2;
    /* 0x074 */ unsigned int vsPeers3;
    /* 0x078 */ unsigned int vsPeers4;
    /* 0x07C */ unsigned char pad_07C[0x4];
    /* 0x080 */ unsigned int vsPlays[8][4];
    /* 0x100 */ unsigned int mode1Frames;
    /* 0x104 */ TaCourseStats ta[8][4];
    /* 0x204 */ unsigned int rankByChar[13][2];
} PlayStats;

#endif /* GAME_TYPES_PLAYSTATS_H */
