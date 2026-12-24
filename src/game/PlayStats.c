/* ---- PlayStats.c ---- */
/* ---- PlayStats_Accumulate.c ---- */
#define PLAYSTATS_OWNER
#include "game/PlayStats.h"
#include "game/types/PlayerData.h"
#include "game/GameIds.h"
/*
 * Operator play statistics accumulated per race, 0x8008CB3C..0x8008D87C.
 */

#define PLAYSTATS_MAX 99999999u
#define PLAYSTATS_MAX6 999999u

#include "game/types/PlayStats.h"


PlayStats g_playStats;
#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern PlayerData g_playerData;
unsigned char g_playStatsEnabled = 1;
int g_playStatsFinishRank = -1;
int g_playSessionStartSeconds; /* session start seconds */
int g_playStatsSinglePlayJoins;
unsigned char g_allCupsFinalCounted2;
unsigned char g_allCups3rdCounted2;
unsigned char g_allCupsFinalCounted1;
unsigned char g_allCups3rdCounted1;
unsigned char g_allCupsFinalCounted0;
unsigned char g_allCups3rdCounted0;
unsigned char g_playSessionActive; /* session active */
void *g_playStatsClock; /* daily clock */
#include "game/clGame.h"


static inline void PlayStats_Count(unsigned int *counter)
{
    if (++*counter > PLAYSTATS_MAX) {
        *counter = PLAYSTATS_MAX;
    }
}

static inline void PlayStats_Count6(unsigned int *counter)
{
    if (++*counter > PLAYSTATS_MAX6) {
        *counter = PLAYSTATS_MAX6;
    }
}

void PlayStats_AccumulatePlayTime(unsigned char catchUp) {
    int n;
    int i;

    if ((int)g_backupData.region == 2 || g_playerData.volumeFlag == 0) {
        g_playStatsFinishRank = 1;
        return;
    }
    n = 1;
    if (catchUp == 1) {
        n = g_playStatsSinglePlayJoins + 1;
    }
    for (i = 0; i < n; i++) {
        if (g_playStatsEnabled != 0) {
            PlayStats_Count(&g_playStats.cardPlays);
        }
        if (g_gameMode == GAMEMODE_GP) {
            if (g_playStatsEnabled != 0) {
                PlayStats_Count(&g_playStats.gpCardPlays);
            }
        } else if (g_gameMode == GAMEMODE_VS) {
            if (g_playStatsEnabled != 0) {
                PlayStats_Count(&g_playStats.vsCardPlays);
            }
        } else if (g_gameMode == GAMEMODE_TA) {
            if (g_playStatsEnabled != 0) {
                PlayStats_Count(&g_playStats.taCardPlays);
            }
        }
    }
}

void PlayStats_AccumulateCcClassPlay(void) {
    if (g_gameMode == GAMEMODE_GP) {
        if (g_playStatsEnabled == 0) {
            return;
        }
        if (g_ccClass == CCCLASS_50) {
            PlayStats_Count(&g_playStats.gpByCc[0]);
        } else if (g_ccClass == CCCLASS_100) {
            PlayStats_Count(&g_playStats.gpByCc[1]);
        } else if (g_ccClass == CCCLASS_150) {
            PlayStats_Count(&g_playStats.gpByCc[2]);
        }
    } else if (g_gameMode == GAMEMODE_TA) {
        if (g_playStatsEnabled == 0) {
            return;
        }
        if (g_ccClass == CCCLASS_100) {
            PlayStats_Count(&g_playStats.ta100cc);
        } else if (g_ccClass == CCCLASS_150) {
            PlayStats_Count(&g_playStats.ta150cc);
        }
    } else if (g_gameMode == GAMEMODE_VS) {
        if (g_playStatsEnabled == 0) {
            return;
        }
        if (g_ccClass == CCCLASS_50) {
            PlayStats_Count(&g_playStats.vsByCc[0]);
        } else if (g_ccClass == CCCLASS_100) {
            PlayStats_Count(&g_playStats.vsByCc[1]);
        } else if (g_ccClass == CCCLASS_150) {
            PlayStats_Count(&g_playStats.vsByCc[2]);
        }
    }
}

void PlayStats_AccumulateFinishByRank(void) {
    int rank;

    if (g_playStatsEnabled == 0) {
        return;
    }
    rank = g_playStatsFinishRank;
    if (rank == -1) {
        return;
    }
    if (rank == 1) {
        PlayStats_Count6(&g_playStats.nonCardPlays);
    }
    if (g_characterId == CHARA_MARIO) {
        PlayStats_Count6(&g_playStats.charPlays[0][rank]);
    } else if (g_characterId == CHARA_LUIGI) {
        PlayStats_Count6(&g_playStats.charPlays[1][rank]);
    } else if (g_characterId == CHARA_PEACH) {
        PlayStats_Count6(&g_playStats.charPlays[2][rank]);
    } else if (g_characterId == CHARA_BOWSER) {
        PlayStats_Count6(&g_playStats.charPlays[3][rank]);
    } else if (g_characterId == CHARA_TOAD) {
        PlayStats_Count6(&g_playStats.charPlays[4][rank]);
    } else if (g_characterId == CHARA_WARIO) {
        PlayStats_Count6(&g_playStats.charPlays[5][rank]);
    } else if (g_characterId == CHARA_DK) {
        PlayStats_Count6(&g_playStats.charPlays[6][rank]);
    } else if (g_characterId == CHARA_YOSHI) {
        PlayStats_Count6(&g_playStats.charPlays[7][rank]);
    } else if (g_characterId == CHARA_PACMAN) {
        PlayStats_Count6(&g_playStats.charPlays[8][rank]);
    } else if (g_characterId == CHARA_MSPACMAN) {
        PlayStats_Count6(&g_playStats.charPlays[9][rank]);
    } else if (g_characterId == CHARA_BLINKY) {
        PlayStats_Count6(&g_playStats.charPlays[10][rank]);
    } else if (g_characterId == CHARA_MAMETCH) {
        PlayStats_Count6(&g_playStats.charPlays[11][rank]);
    } else if (g_characterId == CHARA_WALUIGI) {
        PlayStats_Count6(&g_playStats.charPlays[12][rank]);
    }
}

void PlayStats_IncTaBestRecord(void) {
    int course;

    if (g_playStatsEnabled == 0) {
        return;
    }
    course = g_longRoundFlag + g_reverseRoundFlag * 2;
    if (g_cupId == CUP_MR) {
        PlayStats_Count6(&g_playStats.ta[0][course].best);
    } else if (g_cupId == CUP_DK) {
        PlayStats_Count6(&g_playStats.ta[1][course].best);
    } else if (g_cupId == CUP_WC) {
        PlayStats_Count6(&g_playStats.ta[2][course].best);
    } else if (g_cupId == CUP_PC) {
        PlayStats_Count6(&g_playStats.ta[3][course].best);
    } else if (g_cupId == CUP_KP) {
        PlayStats_Count6(&g_playStats.ta[4][course].best);
    } else if (g_cupId == CUP_RB) {
        PlayStats_Count6(&g_playStats.ta[5][course].best);
    } else if (g_cupId == CUP_YI) {
        PlayStats_Count6(&g_playStats.ta[6][course].best);
    } else if (g_cupId == CUP_DN) {
        PlayStats_Count6(&g_playStats.ta[7][course].best);
    }
}

void PlayStats_IncTaPlay(void) {
    int course;

    if (g_playStatsEnabled == 0) {
        return;
    }
    course = g_longRoundFlag + g_reverseRoundFlag * 2;
    if (g_cupId == CUP_MR) {
        PlayStats_Count6(&g_playStats.ta[0][course].plays);
    } else if (g_cupId == CUP_DK) {
        PlayStats_Count6(&g_playStats.ta[1][course].plays);
    } else if (g_cupId == CUP_WC) {
        PlayStats_Count6(&g_playStats.ta[2][course].plays);
    } else if (g_cupId == CUP_PC) {
        PlayStats_Count6(&g_playStats.ta[3][course].plays);
    } else if (g_cupId == CUP_KP) {
        PlayStats_Count6(&g_playStats.ta[4][course].plays);
    } else if (g_cupId == CUP_RB) {
        PlayStats_Count6(&g_playStats.ta[5][course].plays);
    } else if (g_cupId == CUP_YI) {
        PlayStats_Count6(&g_playStats.ta[6][course].plays);
    } else if (g_cupId == CUP_DN) {
        PlayStats_Count6(&g_playStats.ta[7][course].plays);
    }
}

void PlayStats_IncVsPlay(void) {
    int course;

    if (g_playStatsEnabled == 0) {
        return;
    }
    course = g_longRoundFlag + g_reverseRoundFlag * 2;
    if (g_cupId == CUP_MR) {
        PlayStats_Count6(&g_playStats.vsPlays[0][course]);
    } else if (g_cupId == CUP_DK) {
        PlayStats_Count6(&g_playStats.vsPlays[1][course]);
    } else if (g_cupId == CUP_WC) {
        PlayStats_Count6(&g_playStats.vsPlays[2][course]);
    } else if (g_cupId == CUP_PC) {
        PlayStats_Count6(&g_playStats.vsPlays[3][course]);
    } else if (g_cupId == CUP_KP) {
        PlayStats_Count6(&g_playStats.vsPlays[4][course]);
    } else if (g_cupId == CUP_RB) {
        PlayStats_Count6(&g_playStats.vsPlays[5][course]);
    } else if (g_cupId == CUP_YI) {
        PlayStats_Count6(&g_playStats.vsPlays[6][course]);
    } else if (g_cupId == CUP_DN) {
        PlayStats_Count6(&g_playStats.vsPlays[7][course]);
    }
}


void PlayStats_IncVsPeerCount(void) {
    int peers;

    if (g_playStatsEnabled == 0) {
        return;
    }
    if (g_localPcbRole <= 1) {
        return;
    }
    peers = CountPeersWithRole(-1);
    if (peers == 2) {
        PlayStats_Count(&g_playStats.vsPeers2);
    }
    if (peers == 3) {
        PlayStats_Count(&g_playStats.vsPeers3);
    }
    if (peers == 4) {
        PlayStats_Count(&g_playStats.vsPeers4);
    }
}

/* ---- PlayStats_Counters.c ---- */
/*
 * Operator play statistics counters, 0x8008D87C..0x8008DC70.
 * Every counter saturates at 99999999.
 */

#define PLAYSTATS_MAX 99999999u

#include "game/types/PlayStats.h"



void PlayStats_OnAllItemsUnlocked_Stub(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
}

void PlayStats_IncAllCupsClearedFinalMilestone(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
    if (g_ccClass == CCCLASS_50) {
        if (g_allCupsFinalCounted0 == 0) {
            g_allCupsFinalCounted0 = 1;
            PlayStats_Count(&g_playStats.allCupsFinal[0]);
        }
    } else if (g_ccClass == CCCLASS_100) {
        if (g_allCupsFinalCounted1 == 0) {
            g_allCupsFinalCounted1 = 1;
            PlayStats_Count(&g_playStats.allCupsFinal[1]);
        }
    } else {
        if (g_allCupsFinalCounted2 == 0) {
            g_allCupsFinalCounted2 = 1;
            PlayStats_Count(&g_playStats.allCupsFinal[2]);
        }
    }
}

void PlayStats_IncAllCupsCleared3rdMilestone(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
    if (g_ccClass == CCCLASS_50) {
        if (g_allCups3rdCounted0 == 0) {
            g_allCups3rdCounted0 = 1;
            PlayStats_Count(&g_playStats.allCups3rd[0]);
        }
    } else if (g_ccClass == CCCLASS_100) {
        if (g_allCups3rdCounted1 == 0) {
            g_allCups3rdCounted1 = 1;
            PlayStats_Count(&g_playStats.allCups3rd[1]);
        }
    } else {
        if (g_allCups3rdCounted2 == 0) {
            g_allCups3rdCounted2 = 1;
            PlayStats_Count(&g_playStats.allCups3rd[2]);
        }
    }
}

void PlayStats_OnMissionResult_Stub(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
    if (g_roundIndex == 4) {
        return;
    }
}

void PlayStats_OnMissionSceneInit_Stub(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
    if (g_roundIndex == 4) {
        return;
    }
}

void PlayStats_OnRace1stPlace_Stub(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
    if (g_roundIndex == 4) {
        return;
    }
}

void PlayStats_OnRaceSceneInit_Stub(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
    if (g_roundIndex == 4) {
        return;
    }
}

void PlayStats_IncFreeCardService(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
    PlayStats_Count(&g_playStats.freeCardServices);
}

void PlayStats_IncCardRewrite(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
    PlayStats_Count(&g_playStats.cardRewrites);
}

void PlayStats_IncCardOut(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
    PlayStats_Count(&g_playStats.cardOuts);
}

void PlayStats_IncCardBuy(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
    PlayStats_Count(&g_playStats.cardBuys);
    g_playStatsFinishRank = 0;
}

void PlayStats_IncPlayCount(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
    PlayStats_Count(&g_playStats.playCount);
    g_playStatsSinglePlayJoins++;
}

void PlayStats_IncServiceCredit(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
    PlayStats_Count(&g_playStats.serviceCredits);
}

void PlayStats_IncCoinInserted(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
    PlayStats_Count(&g_playStats.coinsInserted);
}

void PlayStats_AddTotalPlaySeconds(unsigned int seconds)
{
    if ((g_playStats.totalPlaySeconds += seconds) > PLAYSTATS_MAX) {
        g_playStats.totalPlaySeconds = PLAYSTATS_MAX;
    }
}

/* ---- PlayStats_Session.c ---- */
/*
 * Play session bookkeeping for the operator statistics,
 * 0x8008DC70..0x8008DE60.
 */

#include "game/types/PlayStats.h"


int DailyClock_GetCurrentSeconds(void *clock);
#include "game/Backup.h"
void PlayStats_AccumulateFinishByRank(void);

typedef struct PlayStatsPair {
    unsigned int a;
    unsigned int b;
} PlayStatsPair;

/* Four-word record that closes the middle run (0x194..0x1A4). */
typedef struct PlayStatsQuad {
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned int d;
} PlayStatsQuad;

typedef struct PlayStatsBlock {
    PlayStatsPair p0[26];
    unsigned int w1;
    PlayStatsPair p2[24];
    PlayStatsQuad tail;
    PlayStatsPair p5[25];
} PlayStatsBlock;

void PlayStats_CopyStatsBlock(PlayStatsBlock *dst, const PlayStatsBlock *src);


int PlayStats_TickActiveSessionSeconds(void)
{
    int delta;

    if (g_playSessionActive == 0) {
        return 0;
    }
    delta = DailyClock_GetCurrentSeconds(g_playStatsClock) - g_playSessionStartSeconds;
    g_playStats.playSeconds += delta;
    if (g_gameMode == GAMEMODE_GP) {
        g_playStats.grandPrixSeconds += delta;
    }
    OperationClock_Commit();
    return g_playSessionStartSeconds = DailyClock_GetCurrentSeconds(g_playStatsClock);
}

int PlayStats_EndPlaySession(void)
{
    int delta;

    if (g_playSessionActive == 0) {
        return 0;
    }
    PlayStats_AccumulateFinishByRank();
    delta = DailyClock_GetCurrentSeconds(g_playStatsClock) - g_playSessionStartSeconds;
    g_playStats.playSeconds += delta;
    if (g_gameMode == GAMEMODE_GP) {
        g_playStats.grandPrixSeconds += delta;
    }
    OperationClock_Commit();
    g_playStatsSinglePlayJoins = 0;
    g_playSessionActive = 0;
    g_playSessionStartSeconds = 0;
    return 1;
}

int PlayStats_BeginPlaySession(void)
{
    if (g_playSessionActive == 1) {
        return 0;
    }
    g_playSessionStartSeconds = DailyClock_GetCurrentSeconds(g_playStatsClock);
    g_playStatsSinglePlayJoins = 0;
    g_playSessionActive = 1;
    g_playStatsFinishRank = -1;
    g_allCups3rdCounted0 = 0;
    g_allCupsFinalCounted0 = 0;
    g_allCups3rdCounted1 = 0;
    g_allCupsFinalCounted1 = 0;
    g_allCups3rdCounted2 = 0;
    g_allCupsFinalCounted2 = 0;
    return 1;
}

void PlayStats_PublishCoinCreditShadow(void)
{
    g_backupData.stats.coinsInserted = g_playStats.coinsInserted;
    g_backupData.stats.serviceCredits = g_playStats.serviceCredits;
    Backup_PublishShadowCopy_Inline();
}

int PlayStats_PublishStatsBlockShadow(void)
{
    PlayStats_CopyStatsBlock((PlayStatsBlock *)&g_backupData.stats, (const PlayStatsBlock *)&g_playStats);
    Backup_PublishShadowCopy_Inline();
    return 1;
}

/* ---- PlayStats_CopyStatsBlock.c ---- */
/*
 * Statistics block copy, 0x8008DE60..0x8008E33C (GC/2.6).
 * The copy is three runs of struct copies. MWCC schedules each group of
 * 26 copy statements as one region, so the middle run ends with a single
 * 16-byte record copy (0x194..0x1A4) rather than a pair and two words.
 */

void PlayStats_CopyStatsBlock(PlayStatsBlock *dst, const PlayStatsBlock *src)
{
    dst->p0[0] = src->p0[0];
    dst->p0[1] = src->p0[1];
    dst->p0[2] = src->p0[2];
    dst->p0[3] = src->p0[3];
    dst->p0[4] = src->p0[4];
    dst->p0[5] = src->p0[5];
    dst->p0[6] = src->p0[6];
    dst->p0[7] = src->p0[7];
    dst->p0[8] = src->p0[8];
    dst->p0[9] = src->p0[9];
    dst->p0[10] = src->p0[10];
    dst->p0[11] = src->p0[11];
    dst->p0[12] = src->p0[12];
    dst->p0[13] = src->p0[13];
    dst->p0[14] = src->p0[14];
    dst->p0[15] = src->p0[15];
    dst->p0[16] = src->p0[16];
    dst->p0[17] = src->p0[17];
    dst->p0[18] = src->p0[18];
    dst->p0[19] = src->p0[19];
    dst->p0[20] = src->p0[20];
    dst->p0[21] = src->p0[21];
    dst->p0[22] = src->p0[22];
    dst->p0[23] = src->p0[23];
    dst->p0[24] = src->p0[24];
    dst->p0[25] = src->p0[25];
    dst->w1 = src->w1;
    dst->p2[0] = src->p2[0];
    dst->p2[1] = src->p2[1];
    dst->p2[2] = src->p2[2];
    dst->p2[3] = src->p2[3];
    dst->p2[4] = src->p2[4];
    dst->p2[5] = src->p2[5];
    dst->p2[6] = src->p2[6];
    dst->p2[7] = src->p2[7];
    dst->p2[8] = src->p2[8];
    dst->p2[9] = src->p2[9];
    dst->p2[10] = src->p2[10];
    dst->p2[11] = src->p2[11];
    dst->p2[12] = src->p2[12];
    dst->p2[13] = src->p2[13];
    dst->p2[14] = src->p2[14];
    dst->p2[15] = src->p2[15];
    dst->p2[16] = src->p2[16];
    dst->p2[17] = src->p2[17];
    dst->p2[18] = src->p2[18];
    dst->p2[19] = src->p2[19];
    dst->p2[20] = src->p2[20];
    dst->p2[21] = src->p2[21];
    dst->p2[22] = src->p2[22];
    dst->p2[23] = src->p2[23];
    dst->tail = src->tail;
    dst->p5[0] = src->p5[0];
    dst->p5[1] = src->p5[1];
    dst->p5[2] = src->p5[2];
    dst->p5[3] = src->p5[3];
    dst->p5[4] = src->p5[4];
    dst->p5[5] = src->p5[5];
    dst->p5[6] = src->p5[6];
    dst->p5[7] = src->p5[7];
    dst->p5[8] = src->p5[8];
    dst->p5[9] = src->p5[9];
    dst->p5[10] = src->p5[10];
    dst->p5[11] = src->p5[11];
    dst->p5[12] = src->p5[12];
    dst->p5[13] = src->p5[13];
    dst->p5[14] = src->p5[14];
    dst->p5[15] = src->p5[15];
    dst->p5[16] = src->p5[16];
    dst->p5[17] = src->p5[17];
    dst->p5[18] = src->p5[18];
    dst->p5[19] = src->p5[19];
    dst->p5[20] = src->p5[20];
    dst->p5[21] = src->p5[21];
    dst->p5[22] = src->p5[22];
    dst->p5[23] = src->p5[23];
    dst->p5[24] = src->p5[24];
}

/* ---- PlayStats_Clear.c ---- */
/* ---- PlayStats_Clear.c ---- */
extern void *memset(void *dst, int value, unsigned int size);

#include "game/types/PlayStats.h"


void PlayStats_Clear(void) {
    memset(&g_playStats, 0, sizeof(PlayStats));
}

/* ---- PlayStats_ShutdownStub.c ---- */
void PlayStats_ShutdownStub(void) {
}

/* ---- PlayStats_LoadOrInitForBoot.c ---- */
#include "game/types/BackupData.h"
#include "game/PCBCheck.h"
extern char g_operationClock[];
extern unsigned char ServiceButtonExtra_Get(void);

void PlayStats_LoadOrInitForBoot(void) {
    PlayStats_CopyStatsBlock((PlayStatsBlock *)&g_playStats, (const PlayStatsBlock *)&g_backupData.stats);
    if (ServiceButtonExtra_Get() == 1) {
        g_playStatsEnabled = 0;
    } else {
        g_playStatsEnabled = 1;
        g_playStatsClock = g_operationClock;
        g_playSessionActive = 0;
        g_playSessionStartSeconds = 0;
    }
}
