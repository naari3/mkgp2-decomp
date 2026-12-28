/* ---- PlayStats.c ---- */
/* ---- counters added up after a race ---- */
#include "game/PlayStats.h"
#include "game/PCBCheck.h"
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
unsigned char g_playStatsEnabled = 1;
int g_playStatsFinishRank = -1;
void *g_playStatsClock; /* daily clock */
unsigned char g_playSessionActive; /* session active */
unsigned char g_allCups3rdCounted0;
unsigned char g_allCupsFinalCounted0;
unsigned char g_allCups3rdCounted1;
unsigned char g_allCupsFinalCounted1;
unsigned char g_allCups3rdCounted2;
unsigned char g_allCupsFinalCounted2;
int g_playStatsSinglePlayJoins;
int g_playSessionStartSeconds; /* session start seconds */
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

    if ((int)g_backupData.region == 2 || g_playerData.cardUse == 0) {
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
        PlayStats_Count6(&g_playStats.charMario.plays[rank]);
    } else if (g_characterId == CHARA_LUIGI) {
        PlayStats_Count6(&g_playStats.charLuigi.plays[rank]);
    } else if (g_characterId == CHARA_PEACH) {
        PlayStats_Count6(&g_playStats.charPeach.plays[rank]);
    } else if (g_characterId == CHARA_BOWSER) {
        PlayStats_Count6(&g_playStats.charBowser.plays[rank]);
    } else if (g_characterId == CHARA_TOAD) {
        PlayStats_Count6(&g_playStats.charToad.plays[rank]);
    } else if (g_characterId == CHARA_WARIO) {
        PlayStats_Count6(&g_playStats.charWario.plays[rank]);
    } else if (g_characterId == CHARA_DK) {
        PlayStats_Count6(&g_playStats.charDk.plays[rank]);
    } else if (g_characterId == CHARA_YOSHI) {
        PlayStats_Count6(&g_playStats.charYoshi.plays[rank]);
    } else if (g_characterId == CHARA_PACMAN) {
        PlayStats_Count6(&g_playStats.charPacman.plays[rank]);
    } else if (g_characterId == CHARA_MSPACMAN) {
        PlayStats_Count6(&g_playStats.charMsPacman.plays[rank]);
    } else if (g_characterId == CHARA_BLINKY) {
        PlayStats_Count6(&g_playStats.charBlinky.plays[rank]);
    } else if (g_characterId == CHARA_MAMETCH) {
        PlayStats_Count6(&g_playStats.charMametch.plays[rank]);
    } else if (g_characterId == CHARA_WALUIGI) {
        PlayStats_Count6(&g_playStats.charWaluigi.plays[rank]);
    }
}

extern "C" void PlayStats_IncTaBestRecord(void) {
    int course;

    if (g_playStatsEnabled == 0) {
        return;
    }
    course = g_longRoundFlag + g_reverseRoundFlag * 2;
    if (g_cupId == CUP_MR) {
        PlayStats_Count6(&g_playStats.taMr.course[course].best);
    } else if (g_cupId == CUP_DK) {
        PlayStats_Count6(&g_playStats.taDk.course[course].best);
    } else if (g_cupId == CUP_WC) {
        PlayStats_Count6(&g_playStats.taWc.course[course].best);
    } else if (g_cupId == CUP_PC) {
        PlayStats_Count6(&g_playStats.taPc.course[course].best);
    } else if (g_cupId == CUP_KP) {
        PlayStats_Count6(&g_playStats.taKp.course[course].best);
    } else if (g_cupId == CUP_RB) {
        PlayStats_Count6(&g_playStats.taRb.course[course].best);
    } else if (g_cupId == CUP_YI) {
        PlayStats_Count6(&g_playStats.taYi.course[course].best);
    } else if (g_cupId == CUP_DN) {
        PlayStats_Count6(&g_playStats.taDn.course[course].best);
    }
}

extern "C" void PlayStats_IncTaPlay(void) {
    int course;

    if (g_playStatsEnabled == 0) {
        return;
    }
    course = g_longRoundFlag + g_reverseRoundFlag * 2;
    if (g_cupId == CUP_MR) {
        PlayStats_Count6(&g_playStats.taMr.course[course].plays);
    } else if (g_cupId == CUP_DK) {
        PlayStats_Count6(&g_playStats.taDk.course[course].plays);
    } else if (g_cupId == CUP_WC) {
        PlayStats_Count6(&g_playStats.taWc.course[course].plays);
    } else if (g_cupId == CUP_PC) {
        PlayStats_Count6(&g_playStats.taPc.course[course].plays);
    } else if (g_cupId == CUP_KP) {
        PlayStats_Count6(&g_playStats.taKp.course[course].plays);
    } else if (g_cupId == CUP_RB) {
        PlayStats_Count6(&g_playStats.taRb.course[course].plays);
    } else if (g_cupId == CUP_YI) {
        PlayStats_Count6(&g_playStats.taYi.course[course].plays);
    } else if (g_cupId == CUP_DN) {
        PlayStats_Count6(&g_playStats.taDn.course[course].plays);
    }
}

void PlayStats_IncVsPlay(void) {
    int course;

    if (g_playStatsEnabled == 0) {
        return;
    }
    course = g_longRoundFlag + g_reverseRoundFlag * 2;
    if (g_cupId == CUP_MR) {
        PlayStats_Count6(&g_playStats.vsMr.course[course]);
    } else if (g_cupId == CUP_DK) {
        PlayStats_Count6(&g_playStats.vsDk.course[course]);
    } else if (g_cupId == CUP_WC) {
        PlayStats_Count6(&g_playStats.vsWc.course[course]);
    } else if (g_cupId == CUP_PC) {
        PlayStats_Count6(&g_playStats.vsPc.course[course]);
    } else if (g_cupId == CUP_KP) {
        PlayStats_Count6(&g_playStats.vsKp.course[course]);
    } else if (g_cupId == CUP_RB) {
        PlayStats_Count6(&g_playStats.vsRb.course[course]);
    } else if (g_cupId == CUP_YI) {
        PlayStats_Count6(&g_playStats.vsYi.course[course]);
    } else if (g_cupId == CUP_DN) {
        PlayStats_Count6(&g_playStats.vsDn.course[course]);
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

/* ---- milestone counters ---- */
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

/* ---- play session ---- */
/*
 * Play session bookkeeping for the operator statistics,
 * 0x8008DC70..0x8008DE60.
 */

#include "game/types/PlayStats.h"


#include "game/OperationClockState.h"
#include "game/Backup.h"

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
    g_backupData.stats = g_playStats;
    Backup_PublishShadowCopy_Inline();
    return 1;
}

/* ---- PlayStats_Clear ---- */
/* ---- PlayStats_Clear ---- */
#include "game/types/mem_fns.h"

#include "game/types/PlayStats.h"


void PlayStats_Clear(void) {
    memset(&g_playStats, 0, sizeof(PlayStats));
}

/* ---- PlayStats_ShutdownStub ---- */
void PlayStats_ShutdownStub(void) {
}

/* ---- PlayStats_LoadOrInitForBoot ---- */
#include "game/types/BackupData.h"
#include "game/BootDispatcher.h"

void PlayStats_LoadOrInitForBoot(void) {
    g_playStats = g_backupData.stats;
    if (ServiceMenuOpen_Get() == 1) {
        g_playStatsEnabled = 0;
    } else {
        g_playStatsEnabled = 1;
        g_playStatsClock = &g_operationClock;
        g_playSessionActive = 0;
        g_playSessionStartSeconds = 0;
    }
}
