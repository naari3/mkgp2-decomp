/* ---- PlayStats_Accumulate.c ---- */
#include "game/types/PlayerData.h"
/*
 * Operator play statistics accumulated per race, 0x8008CB3C..0x8008D87C.
 */

#define PLAYSTATS_MAX 99999999u
#define PLAYSTATS_MAX6 999999u

#include "game/types/PlayStats.h"


extern PlayStats g_playStats;
#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern PlayerData g_playerData;
extern unsigned char g_playStatsEnabled; /* stats enabled */
extern int g_playStatsFinishRank; /* finish rank */
extern int g_playStatsSinglePlayJoins;
extern int g_gameMode;
extern int g_ccClass;
extern int g_cupId;
extern int g_characterId;
extern int g_reverseRoundFlag;
extern int g_longRoundFlag;
extern int g_localPcbRole;

int CountPeersWithRole(int role);

#define PLAYSTATS_INC(field)                       \
    do {                                           \
        if (++g_playStats.field > PLAYSTATS_MAX) { \
            g_playStats.field = PLAYSTATS_MAX;    \
        }                                          \
    } while (0)

#define PLAYSTATS_INC6(field)                       \
    do {                                            \
        if (++g_playStats.field > PLAYSTATS_MAX6) { \
            g_playStats.field = PLAYSTATS_MAX6;    \
        }                                           \
    } while (0)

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
            PLAYSTATS_INC(playFrames);
        }
        if (g_gameMode == 0) {
            if (g_playStatsEnabled != 0) {
                PLAYSTATS_INC(gpFrames);
            }
        } else if (g_gameMode == 2) {
            if (g_playStatsEnabled != 0) {
                PLAYSTATS_INC(mode2Frames);
            }
        } else if (g_gameMode == 1) {
            if (g_playStatsEnabled != 0) {
                PLAYSTATS_INC(mode1Frames);
            }
        }
    }
}

void PlayStats_AccumulateCcClassPlay(void) {
    if (g_gameMode == 0) {
        if (g_playStatsEnabled == 0) {
            return;
        }
        if (g_ccClass == 0) {
            PLAYSTATS_INC(gpByCc[0]);
        } else if (g_ccClass == 1) {
            PLAYSTATS_INC(gpByCc[1]);
        } else if (g_ccClass == 2) {
            PLAYSTATS_INC(gpByCc[2]);
        }
    } else if (g_gameMode == 1) {
        if (g_playStatsEnabled == 0) {
            return;
        }
        if (g_ccClass == 1) {
            PLAYSTATS_INC(mode1Cc1);
        } else if (g_ccClass == 2) {
            PLAYSTATS_INC(mode1Cc2);
        }
    } else if (g_gameMode == 2) {
        if (g_playStatsEnabled == 0) {
            return;
        }
        if (g_ccClass == 0) {
            PLAYSTATS_INC(mode2ByCc[0]);
        } else if (g_ccClass == 1) {
            PLAYSTATS_INC(mode2ByCc[1]);
        } else if (g_ccClass == 2) {
            PLAYSTATS_INC(mode2ByCc[2]);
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
        PLAYSTATS_INC6(wins);
    }
    if (g_characterId == 0) {
        PLAYSTATS_INC6(rankByChar[0][rank]);
    } else if (g_characterId == 1) {
        PLAYSTATS_INC6(rankByChar[1][rank]);
    } else if (g_characterId == 3) {
        PLAYSTATS_INC6(rankByChar[2][rank]);
    } else if (g_characterId == 4) {
        PLAYSTATS_INC6(rankByChar[3][rank]);
    } else if (g_characterId == 5) {
        PLAYSTATS_INC6(rankByChar[4][rank]);
    } else if (g_characterId == 2) {
        PLAYSTATS_INC6(rankByChar[5][rank]);
    } else if (g_characterId == 6) {
        PLAYSTATS_INC6(rankByChar[6][rank]);
    } else if (g_characterId == 7) {
        PLAYSTATS_INC6(rankByChar[7][rank]);
    } else if (g_characterId == 8) {
        PLAYSTATS_INC6(rankByChar[8][rank]);
    } else if (g_characterId == 9) {
        PLAYSTATS_INC6(rankByChar[9][rank]);
    } else if (g_characterId == 10) {
        PLAYSTATS_INC6(rankByChar[10][rank]);
    } else if (g_characterId == 12) {
        PLAYSTATS_INC6(rankByChar[11][rank]);
    } else if (g_characterId == 11) {
        PLAYSTATS_INC6(rankByChar[12][rank]);
    }
}

void PlayStats_IncTaBestRecord(void) {
    int course;

    if (g_playStatsEnabled == 0) {
        return;
    }
    course = g_longRoundFlag + g_reverseRoundFlag * 2;
    if (g_cupId == 1) {
        PLAYSTATS_INC6(ta[0][course].best);
    } else if (g_cupId == 2) {
        PLAYSTATS_INC6(ta[1][course].best);
    } else if (g_cupId == 3) {
        PLAYSTATS_INC6(ta[2][course].best);
    } else if (g_cupId == 4) {
        PLAYSTATS_INC6(ta[3][course].best);
    } else if (g_cupId == 5) {
        PLAYSTATS_INC6(ta[4][course].best);
    } else if (g_cupId == 6) {
        PLAYSTATS_INC6(ta[5][course].best);
    } else if (g_cupId == 7) {
        PLAYSTATS_INC6(ta[6][course].best);
    } else if (g_cupId == 8) {
        PLAYSTATS_INC6(ta[7][course].best);
    }
}

void PlayStats_IncTaPlay(void) {
    int course;

    if (g_playStatsEnabled == 0) {
        return;
    }
    course = g_longRoundFlag + g_reverseRoundFlag * 2;
    if (g_cupId == 1) {
        PLAYSTATS_INC6(ta[0][course].plays);
    } else if (g_cupId == 2) {
        PLAYSTATS_INC6(ta[1][course].plays);
    } else if (g_cupId == 3) {
        PLAYSTATS_INC6(ta[2][course].plays);
    } else if (g_cupId == 4) {
        PLAYSTATS_INC6(ta[3][course].plays);
    } else if (g_cupId == 5) {
        PLAYSTATS_INC6(ta[4][course].plays);
    } else if (g_cupId == 6) {
        PLAYSTATS_INC6(ta[5][course].plays);
    } else if (g_cupId == 7) {
        PLAYSTATS_INC6(ta[6][course].plays);
    } else if (g_cupId == 8) {
        PLAYSTATS_INC6(ta[7][course].plays);
    }
}

void PlayStats_IncVsPlay(void) {
    int course;

    if (g_playStatsEnabled == 0) {
        return;
    }
    course = g_longRoundFlag + g_reverseRoundFlag * 2;
    if (g_cupId == 1) {
        PLAYSTATS_INC6(vsPlays[0][course]);
    } else if (g_cupId == 2) {
        PLAYSTATS_INC6(vsPlays[1][course]);
    } else if (g_cupId == 3) {
        PLAYSTATS_INC6(vsPlays[2][course]);
    } else if (g_cupId == 4) {
        PLAYSTATS_INC6(vsPlays[3][course]);
    } else if (g_cupId == 5) {
        PLAYSTATS_INC6(vsPlays[4][course]);
    } else if (g_cupId == 6) {
        PLAYSTATS_INC6(vsPlays[5][course]);
    } else if (g_cupId == 7) {
        PLAYSTATS_INC6(vsPlays[6][course]);
    } else if (g_cupId == 8) {
        PLAYSTATS_INC6(vsPlays[7][course]);
    }
}

#pragma exceptions on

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
        PLAYSTATS_INC(vsPeers2);
    }
    if (peers == 3) {
        PLAYSTATS_INC(vsPeers3);
    }
    if (peers == 4) {
        PLAYSTATS_INC(vsPeers4);
    }
}

/* ---- PlayStats_Counters.c ---- */
#pragma push
#pragma exceptions off
/*
 * Operator play statistics counters, 0x8008D87C..0x8008DC70.
 * Every counter saturates at 99999999.
 */

#define PLAYSTATS_MAX 99999999u

#include "game/types/PlayStats.h"

extern PlayStats g_playStats;
extern unsigned char g_playStatsEnabled; /* stats enabled */
extern int g_playStatsFinishRank;
extern int g_playStatsSinglePlayJoins;
extern unsigned char g_allCups3rdCounted0;
extern unsigned char g_allCupsFinalCounted0;
extern unsigned char g_allCups3rdCounted1;
extern unsigned char g_allCupsFinalCounted1;
extern unsigned char g_allCups3rdCounted2;
extern unsigned char g_allCupsFinalCounted2;
extern int g_ccClass;
extern int g_roundIndex;

#define PLAYSTATS_INC(field)                       \
    do {                                           \
        if (++g_playStats.field > PLAYSTATS_MAX) { \
            g_playStats.field = PLAYSTATS_MAX;    \
        }                                          \
    } while (0)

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
    if (g_ccClass == 0) {
        if (g_allCupsFinalCounted0 == 0) {
            g_allCupsFinalCounted0 = 1;
            PLAYSTATS_INC(allCupsFinal[0]);
        }
    } else if (g_ccClass == 1) {
        if (g_allCupsFinalCounted1 == 0) {
            g_allCupsFinalCounted1 = 1;
            PLAYSTATS_INC(allCupsFinal[1]);
        }
    } else {
        if (g_allCupsFinalCounted2 == 0) {
            g_allCupsFinalCounted2 = 1;
            PLAYSTATS_INC(allCupsFinal[2]);
        }
    }
}

void PlayStats_IncAllCupsCleared3rdMilestone(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
    if (g_ccClass == 0) {
        if (g_allCups3rdCounted0 == 0) {
            g_allCups3rdCounted0 = 1;
            PLAYSTATS_INC(allCups3rd[0]);
        }
    } else if (g_ccClass == 1) {
        if (g_allCups3rdCounted1 == 0) {
            g_allCups3rdCounted1 = 1;
            PLAYSTATS_INC(allCups3rd[1]);
        }
    } else {
        if (g_allCups3rdCounted2 == 0) {
            g_allCups3rdCounted2 = 1;
            PLAYSTATS_INC(allCups3rd[2]);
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

void PlayStats_IncVs3PlusJoin(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
    PLAYSTATS_INC(vs3PlusJoins);
}

void PlayStats_IncVs4PJoin(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
    PLAYSTATS_INC(vs4PJoins);
}

void PlayStats_IncVs2PlusJoin(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
    PLAYSTATS_INC(vs2PlusJoins);
}

void PlayStats_IncVs2PJoin(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
    PLAYSTATS_INC(vs2PJoins);
    g_playStatsFinishRank = 0;
}

void PlayStats_IncSinglePlayJoin(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
    PLAYSTATS_INC(singlePlayJoins);
    g_playStatsSinglePlayJoins++;
}

void PlayStats_IncCreditAdded(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
    PLAYSTATS_INC(creditsAdded);
}

void PlayStats_IncCoinInserted(void)
{
    if (g_playStatsEnabled == 0) {
        return;
    }
    PLAYSTATS_INC(coinsInserted);
}

void PlayStats_AddTotalPlaySeconds(unsigned int seconds)
{
    if ((g_playStats.totalPlaySeconds += seconds) > PLAYSTATS_MAX) {
        g_playStats.totalPlaySeconds = PLAYSTATS_MAX;
    }
}
#pragma pop

/* ---- PlayStats_Session.c ---- */
/*
 * Play session bookkeeping for the operator statistics,
 * 0x8008DC70..0x8008DE60.
 */

#include "game/types/PlayStats.h"


extern PlayStats g_playStats;
extern void *g_playStatsClock; /* daily clock */
extern unsigned char g_playSessionActive; /* session active */
extern unsigned char g_allCups3rdCounted0;
extern unsigned char g_allCupsFinalCounted0;
extern unsigned char g_allCups3rdCounted1;
extern unsigned char g_allCupsFinalCounted1;
extern unsigned char g_allCups3rdCounted2;
extern unsigned char g_allCupsFinalCounted2;
extern int g_playStatsSinglePlayJoins;
extern int g_playSessionStartSeconds; /* session start seconds */
extern int g_playStatsFinishRank;
extern int g_gameMode;

int DailyClock_GetCurrentSeconds(void *clock);
void OperationClock_Commit(void);
void Backup_PublishShadowCopy_Inline(void);
void PlayStats_AccumulateFinishByRank(void);

void PlayStats_CopyStatsBlock(void *dst, const void *src);

#pragma exceptions on

int PlayStats_TickActiveSessionSeconds(void)
{
    int delta;

    if (g_playSessionActive == 0) {
        return 0;
    }
    delta = DailyClock_GetCurrentSeconds(g_playStatsClock) - g_playSessionStartSeconds;
    g_playStats.sessionSeconds += delta;
    if (g_gameMode == 0) {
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
    g_playStats.sessionSeconds += delta;
    if (g_gameMode == 0) {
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
    ((PlayStats *)g_backupData.stats)->coinsInserted = g_playStats.coinsInserted;
    ((PlayStats *)g_backupData.stats)->creditsAdded = g_playStats.creditsAdded;
    Backup_PublishShadowCopy_Inline();
}

int PlayStats_PublishStatsBlockShadow(void)
{
    PlayStats_CopyStatsBlock(g_backupData.stats, &g_playStats);
    Backup_PublishShadowCopy_Inline();
    return 1;
}
