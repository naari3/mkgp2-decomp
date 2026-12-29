#ifndef GAME_PLAYSTATS_H
#define GAME_PLAYSTATS_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

void PlayStats_CountCardPlay(unsigned char catchUp);
int PlayStats_BeginPlaySession();
void PlayStats_IncCardRewrite();
void PlayStats_IncPlayCount();

void PlayStats_AccumulateCcClassPlay();
void PlayStats_AddTotalPlaySeconds(unsigned int seconds);
void PlayStats_Clear();
int PlayStats_EndPlaySession();
int PlayStats_TickActiveSessionSeconds();
void PlayStats_IncAllCupsCleared3rdMilestone();
void PlayStats_IncAllCupsClearedFinalMilestone();
void PlayStats_IncCardBuy();
void PlayStats_IncCardOut();
void PlayStats_IncCoinInserted();
void PlayStats_IncFreeCardService();
void PlayStats_IncServiceCredit();
void PlayStats_IncVsPeerCount();
void PlayStats_IncVsPlay();
void PlayStats_OnAllItemsUnlocked_Stub();
void PlayStats_OnMissionResult_Stub();
void PlayStats_OnMissionSceneInit_Stub();
void PlayStats_OnRace1stPlace_Stub();
void PlayStats_OnRaceSceneInit_Stub();
void PlayStats_PublishCoinCreditShadow();
int PlayStats_PublishStatsBlockShadow();

void PlayStats_LoadOrInitForBoot();
void PlayStats_ShutdownStub();
void PlayStats_IncTaBestRecord();
void PlayStats_IncTaPlay();

}

/* Operator play statistics, 0x26C bytes (g_playStats; saved as
 * BackupData::stats). Members as the
 * PlayStats_Counters, PlayStats_Session and PlayStats_Accumulate units
 * update them; the names follow the test menu BOOKKEEPING pages that show
 * them (clTestMode.cpp) and the credit kinds CreditMgr_TryConfirmPlay
 * counts. The gaps are not written by any of them.
 *
 * The cups and characters are members of their own, not arrays: the copy
 * into BackupData is the operator= the compiler makes for the struct
 * (0x8008DE60), and it copies member by member, without a loop, only when
 * no member is an array of arrays or of structs. The code that counts tests
 * each cup and character on its own, too. */
struct TaCourseStats {
    unsigned int plays; /* BOOKKEEPING 5/7 course ratio */
    unsigned int best;  /* beat the course record; BOOKKEEPING 6/7 STAFF GHOST PLAY NUMBER */
};

/* Per cup: short, long, short reverse and long reverse course. */
struct TaCupStats { TaCourseStats course[4]; };
struct CupPlays { unsigned int course[4]; };

/* Per character: [0] card buying, [1] non card play. */
struct CharacterPlays { unsigned int plays[2]; };

struct PlayStats {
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
    /* 4/7 course ratio, per cup */
    /* 0x080 */ CupPlays vsMr;
    /* 0x090 */ CupPlays vsDk;
    /* 0x0A0 */ CupPlays vsWc;
    /* 0x0B0 */ CupPlays vsPc;
    /* 0x0C0 */ CupPlays vsKp;
    /* 0x0D0 */ CupPlays vsRb;
    /* 0x0E0 */ CupPlays vsYi;
    /* 0x0F0 */ CupPlays vsDn;
    /* 0x100 */ unsigned int taCardPlays;   /* BOOKKEEPING 5/7 CARD PLAY RATIO */
    /* 0x104 */ TaCupStats taMr;
    /* 0x124 */ TaCupStats taDk;
    /* 0x144 */ TaCupStats taWc;
    /* 0x164 */ TaCupStats taPc;
    /* 0x184 */ TaCupStats taKp;
    /* 0x1A4 */ TaCupStats taRb;
    /* 0x1C4 */ TaCupStats taYi;
    /* 0x1E4 */ TaCupStats taDn;
    /* 7/7 per character */
    /* 0x204 */ CharacterPlays charMario;
    /* 0x20C */ CharacterPlays charLuigi;
    /* 0x214 */ CharacterPlays charPeach;
    /* 0x21C */ CharacterPlays charBowser;
    /* 0x224 */ CharacterPlays charToad;
    /* 0x22C */ CharacterPlays charWario;
    /* 0x234 */ CharacterPlays charDk;
    /* 0x23C */ CharacterPlays charYoshi;
    /* 0x244 */ CharacterPlays charPacman;
    /* 0x24C */ CharacterPlays charMsPacman;
    /* 0x254 */ CharacterPlays charBlinky;
    /* 0x25C */ CharacterPlays charMametch;
    /* 0x264 */ CharacterPlays charWaluigi;
};

typedef char PlayStats_size_check[sizeof(PlayStats) == 0x26C ? 1 : -1];

#endif /* GAME_PLAYSTATS_H */
