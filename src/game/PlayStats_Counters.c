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
extern unsigned char PlayStats_bss_806D11E5;
extern unsigned char PlayStats_bss_806D11E6;
extern unsigned char PlayStats_bss_806D11E7;
extern unsigned char PlayStats_bss_806D11E8;
extern unsigned char PlayStats_bss_806D11E9;
extern unsigned char PlayStats_bss_806D11EA;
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
        if (PlayStats_bss_806D11E6 == 0) {
            PlayStats_bss_806D11E6 = 1;
            PLAYSTATS_INC(allCupsFinal[0]);
        }
    } else if (g_ccClass == 1) {
        if (PlayStats_bss_806D11E8 == 0) {
            PlayStats_bss_806D11E8 = 1;
            PLAYSTATS_INC(allCupsFinal[1]);
        }
    } else {
        if (PlayStats_bss_806D11EA == 0) {
            PlayStats_bss_806D11EA = 1;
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
        if (PlayStats_bss_806D11E5 == 0) {
            PlayStats_bss_806D11E5 = 1;
            PLAYSTATS_INC(allCups3rd[0]);
        }
    } else if (g_ccClass == 1) {
        if (PlayStats_bss_806D11E7 == 0) {
            PlayStats_bss_806D11E7 = 1;
            PLAYSTATS_INC(allCups3rd[1]);
        }
    } else {
        if (PlayStats_bss_806D11E9 == 0) {
            PlayStats_bss_806D11E9 = 1;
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
