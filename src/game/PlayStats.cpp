/* Operator play statistics (types/PlayStats.h), 0x8008CB3C..0x8008E3E0: the
 * play session clock, the coin, card and play counters, the milestone counters
 * and the totals added up after each race. g_playStats is the working copy of
 * g_backupData.stats. A counter saturates at 99999999 (PLAYSTATS_MAX), the
 * per-course and per-character ones at 999999. The functions stand in the
 * reverse of their address order (-inline deferred). */
#include "game/PlayStats.h"
#include "game/PCBCheck.h"
#include "game/types/PlayerData.h"
#include "game/GameIds.h"

#define PLAYSTATS_MAX 99999999u
#define PLAYSTATS_MAX6 999999u

#include "game/types/PlayStats.h"
#include "game/types/BackupData.h"
#include "game/clGame.h"
#include "game/OperationClockState.h"
#include "game/Backup.h"
#include "game/types/mem_fns.h"
#include "game/BootDispatcher.h"

/* g_playStatsPlayKind, also the index of CharacterPlays::plays. */
enum { PLAYKIND_NONE = -1, PLAYKIND_CARD_BOUGHT = 0, PLAYKIND_NO_CARD = 1 };

PlayStats g_playStats;
unsigned char g_playStatsEnabled = 1;
int g_playStatsPlayKind = PLAYKIND_NONE; /* the play the session counts per character */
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

void PlayStats_CountCharacterPlay();

void PlayStats_LoadOrInitForBoot() {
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

void PlayStats_ShutdownStub() {}

void PlayStats_Clear() {
    memset(&g_playStats, 0, sizeof(PlayStats));
}

int PlayStats_PublishStatsBlockShadow() {
    g_backupData.stats = g_playStats;
    Backup_PublishShadowCopy_Inline();
    return 1;
}

void PlayStats_PublishCoinCreditShadow() {
    g_backupData.stats.coinsInserted = g_playStats.coinsInserted;
    g_backupData.stats.serviceCredits = g_playStats.serviceCredits;
    Backup_PublishShadowCopy_Inline();
}

/* A play starts (credit, figure flow): note the clock and reset the per-play
 * flags. */
int PlayStats_BeginPlaySession() {
    if (g_playSessionActive == 1) {
        return 0;
    }
    g_playSessionStartSeconds = DailyClock_GetCurrentSeconds(g_playStatsClock);
    g_playStatsSinglePlayJoins = 0;
    g_playSessionActive = 1;
    g_playStatsPlayKind = PLAYKIND_NONE;
    g_allCups3rdCounted0 = 0;
    g_allCupsFinalCounted0 = 0;
    g_allCups3rdCounted1 = 0;
    g_allCupsFinalCounted1 = 0;
    g_allCups3rdCounted2 = 0;
    g_allCupsFinalCounted2 = 0;
    return 1;
}

/* Game over: count the character play and add the session's seconds to the
 * play time (and to the GP time in GP). */
int PlayStats_EndPlaySession() {
    int delta;

    if (g_playSessionActive == 0) {
        return 0;
    }
    PlayStats_CountCharacterPlay();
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

/* After a race result: add the seconds since the last call and restart the
 * session clock from now. */
int PlayStats_TickActiveSessionSeconds() {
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

void PlayStats_AddTotalPlaySeconds(unsigned int seconds) {
    if ((g_playStats.totalPlaySeconds += seconds) > PLAYSTATS_MAX) {
        g_playStats.totalPlaySeconds = PLAYSTATS_MAX;
    }
}

static inline void PlayStats_Count(unsigned int *counter) {
    if (++*counter > PLAYSTATS_MAX) {
        *counter = PLAYSTATS_MAX;
    }
}

void PlayStats_IncCoinInserted() {
    if (g_playStatsEnabled == 0) {
        return;
    }
    PlayStats_Count(&g_playStats.coinsInserted);
}

void PlayStats_IncServiceCredit() {
    if (g_playStatsEnabled == 0) {
        return;
    }
    PlayStats_Count(&g_playStats.serviceCredits);
}

void PlayStats_IncPlayCount() {
    if (g_playStatsEnabled == 0) {
        return;
    }
    PlayStats_Count(&g_playStats.playCount);
    g_playStatsSinglePlayJoins++;
}

void PlayStats_IncCardBuy() {
    if (g_playStatsEnabled == 0) {
        return;
    }
    PlayStats_Count(&g_playStats.cardBuys);
    g_playStatsPlayKind = PLAYKIND_CARD_BOUGHT;
}

void PlayStats_IncCardOut() {
    if (g_playStatsEnabled == 0) {
        return;
    }
    PlayStats_Count(&g_playStats.cardOuts);
}

void PlayStats_IncCardRewrite() {
    if (g_playStatsEnabled == 0) {
        return;
    }
    PlayStats_Count(&g_playStats.cardRewrites);
}

void PlayStats_IncFreeCardService() {
    if (g_playStatsEnabled == 0) {
        return;
    }
    PlayStats_Count(&g_playStats.freeCardServices);
}

/* The *_Stub hooks (these four, PlayStats_OnAllItemsUnlocked_Stub and
 * PlayStats_ShutdownStub) keep only their guards: whatever they counted is not
 * in the shipped game. */
void PlayStats_OnRaceSceneInit_Stub() {
    if (g_playStatsEnabled == 0) {
        return;
    }
    if (g_roundIndex == 4) {
        return;
    }
}

void PlayStats_OnRace1stPlace_Stub() {
    if (g_playStatsEnabled == 0) {
        return;
    }
    if (g_roundIndex == 4) {
        return;
    }
}

void PlayStats_OnMissionSceneInit_Stub() {
    if (g_playStatsEnabled == 0) {
        return;
    }
    if (g_roundIndex == 4) {
        return;
    }
}

void PlayStats_OnMissionResult_Stub() {
    if (g_playStatsEnabled == 0) {
        return;
    }
    if (g_roundIndex == 4) {
        return;
    }
}

/* Count, once per play and per cc class, the first time every cup of the
 * class is cleared to round 3 (the NO cups complete). */
void PlayStats_IncAllCupsCleared3rdMilestone() {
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

/* The same for round 7 (the SP cups complete). */
void PlayStats_IncAllCupsClearedFinalMilestone() {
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

void PlayStats_OnAllItemsUnlocked_Stub() {
    if (g_playStatsEnabled == 0) {
        return;
    }
}

/* In a linked versus (role above 1), count the race by the number of
 * cabinets. */
void PlayStats_IncVsPeerCount() {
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

static inline void PlayStats_Count6(unsigned int *counter) {
    if (++*counter > PLAYSTATS_MAX6) {
        *counter = PLAYSTATS_MAX6;
    }
}

/* This and the next two count a race of the current course (short/long,
 * reverse) by cup: versus plays, time attack plays, time attack records. */
void PlayStats_IncVsPlay() {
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

/* Counts a time trial play of this course and round (short, long, reverse). */
extern "C" void PlayStats_IncTaPlay() {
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

/* Counts, for this course and round, a 150cc time trial without the ghost
 * that beat the course record (clGameTimeAttack; the bookkeeping shows it
 * as STAFF GHOST PLAY NUMBER). */
extern "C" void PlayStats_IncTaBestRecord() {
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

/* Count the play for the chosen character by g_playStatsPlayKind (card
 * bought or no card); a no-card play is also counted in nonCardPlays. */
void PlayStats_CountCharacterPlay() {
    int kind;

    if (g_playStatsEnabled == 0) {
        return;
    }
    kind = g_playStatsPlayKind;
    if (kind == PLAYKIND_NONE) {
        return;
    }
    if (kind == PLAYKIND_NO_CARD) {
        PlayStats_Count6(&g_playStats.nonCardPlays);
    }
    if (g_characterId == CHARA_MARIO) {
        PlayStats_Count6(&g_playStats.charMario.plays[kind]);
    } else if (g_characterId == CHARA_LUIGI) {
        PlayStats_Count6(&g_playStats.charLuigi.plays[kind]);
    } else if (g_characterId == CHARA_PEACH) {
        PlayStats_Count6(&g_playStats.charPeach.plays[kind]);
    } else if (g_characterId == CHARA_BOWSER) {
        PlayStats_Count6(&g_playStats.charBowser.plays[kind]);
    } else if (g_characterId == CHARA_TOAD) {
        PlayStats_Count6(&g_playStats.charToad.plays[kind]);
    } else if (g_characterId == CHARA_WARIO) {
        PlayStats_Count6(&g_playStats.charWario.plays[kind]);
    } else if (g_characterId == CHARA_DK) {
        PlayStats_Count6(&g_playStats.charDk.plays[kind]);
    } else if (g_characterId == CHARA_YOSHI) {
        PlayStats_Count6(&g_playStats.charYoshi.plays[kind]);
    } else if (g_characterId == CHARA_PACMAN) {
        PlayStats_Count6(&g_playStats.charPacman.plays[kind]);
    } else if (g_characterId == CHARA_MSPACMAN) {
        PlayStats_Count6(&g_playStats.charMsPacman.plays[kind]);
    } else if (g_characterId == CHARA_BLINKY) {
        PlayStats_Count6(&g_playStats.charBlinky.plays[kind]);
    } else if (g_characterId == CHARA_MAMETCH) {
        PlayStats_Count6(&g_playStats.charMametch.plays[kind]);
    } else if (g_characterId == CHARA_WALUIGI) {
        PlayStats_Count6(&g_playStats.charWaluigi.plays[kind]);
    }
}

/* Count the play by mode and cc class (MODE RATIO page). */
void PlayStats_AccumulateCcClassPlay() {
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

/* A race starts with a card (clGameMain) or a card is entered later
 * (clRsCard, catchUp: also count the plays joined before it): count card plays
 * in total and per mode. Without a card (or in region 2) only mark the play
 * as a no-card play. */
void PlayStats_CountCardPlay(unsigned char catchUp) {
    int n;
    int i;

    if (g_backupData.options.region == 2 || g_playerData.cardUse == 0) {
        g_playStatsPlayKind = PLAYKIND_NO_CARD;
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
