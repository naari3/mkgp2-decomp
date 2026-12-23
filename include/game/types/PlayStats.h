#ifndef GAME_TYPES_PLAYSTATS_H
#define GAME_TYPES_PLAYSTATS_H

/* Operator play statistics, 0x26C bytes (g_playStats; saved as
 * BackupData::stats through PlayStats_CopyStatsBlock). Members as the
 * PlayStats_Counters, PlayStats_Session and PlayStats_Accumulate units
 * update them; the names follow the test menu BOOKKEEPING pages that show
 * them (CardCreate_Page.cpp) and the credit kinds CreditMgr_TryConfirmPlay
 * counts. The gaps are not written by any of them. */
typedef struct TaCourseStats {
    unsigned int plays; /* BOOKKEEPING 5/7 course ratio */
    unsigned int best;  /* beat the course record; BOOKKEEPING 6/7 STAFF GHOST PLAY NUMBER */
} TaCourseStats;

typedef struct PlayStats {
    /* 0x000 */ unsigned int totalPlaySeconds;
    /* 0x004 */ unsigned int playSeconds;   /* BOOKKEEPING 1/7 TOTAL PLAY TIME */
    /* 0x008 */ unsigned int playCount;     /* PLAY COUNT */
    /* 0x00C */ unsigned int coinsInserted; /* TOTAL COIN */
    /* 0x010 */ unsigned int serviceCredits; /* TOTAL SERVICE (AmCoin service credits) */
    /* 0x014 */ unsigned int nonCardPlays;  /* BOOKKEEPING 7/7 NON CARD PLAY total */
    /* 0x018 */ unsigned int cardPlays;     /* BOOKKEEPING 2/7 CARD PLAY COUNT */
    /* 0x01C */ unsigned int cardBuys;      /* buy-a-card credits; 7/7 CARD BUYING total */
    /* 0x020 */ unsigned int cardOuts;      /* CARD OUT COUNT: buy and renew credits */
    /* 0x024 */ unsigned int freeCardServices;  /* free card renews and rewrites; no page shows it */
    /* 0x028 */ unsigned int cardRewrites;  /* REWRITE CARD COUNT: slot 4 credits and clFlowCard's rewrite choice */
    /* 0x02C */ unsigned int gpByCc[3];     /* MODE RATIO, GRAND PRIX 50/100/150cc */
    /* 0x038 */ unsigned int vsByCc[3];     /* VERSUS 50/100/150cc (g_gameMode 2) */
    /* 0x044 */ unsigned int ta100cc;       /* TIME ATTACK 100cc (g_gameMode 1) */
    /* 0x048 */ unsigned int ta150cc;       /* TIME ATTACK 150cc */
    /* 0x04C */ unsigned int grandPrixSeconds;
    /* 0x050 */ unsigned int gpCardPlays;   /* BOOKKEEPING 3/7 CARD PLAY RATIO */
    /* 0x054 */ unsigned int allCups3rd[3];   /* per cc class; 3/7 NO cup complete count */
    /* 0x060 */ unsigned int allCupsFinal[3]; /* per cc class; 3/7 SP cup complete count */
    /* 0x06C */ unsigned int vsCardPlays;   /* BOOKKEEPING 4/7 CARD PLAY RATIO */
    /* 0x070 */ unsigned int vsPeers2;
    /* 0x074 */ unsigned int vsPeers3;
    /* 0x078 */ unsigned int vsPeers4;
    /* 0x07C */ unsigned char pad_07C[0x4];
    /* 0x080 */ unsigned int vsPlays[8][4]; /* 4/7 course ratio, per cup and S/L/SR/LR */
    /* 0x100 */ unsigned int taCardPlays;   /* BOOKKEEPING 5/7 CARD PLAY RATIO */
    /* 0x104 */ TaCourseStats ta[8][4];
    /* 0x204 */ unsigned int charPlays[13][2]; /* 7/7 per character: [0] card buying, [1] non card play */
} PlayStats;

typedef char PlayStats_size_check[sizeof(PlayStats) == 0x26C ? 1 : -1];

#endif /* GAME_TYPES_PLAYSTATS_H */
