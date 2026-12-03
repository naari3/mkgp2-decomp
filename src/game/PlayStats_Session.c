/*
 * Play session bookkeeping for the operator statistics,
 * 0x8008DC70..0x8008DE60.
 */

#include "game/types/PlayStats.h"

typedef struct BackupShadow {
    unsigned char pad000[0x280];
    unsigned int coinsInserted;
    unsigned int creditsAdded;
} BackupShadow;

extern PlayStats g_playStats;
extern BackupShadow g_backupData;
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
    g_backupData.coinsInserted = g_playStats.coinsInserted;
    g_backupData.creditsAdded = g_playStats.creditsAdded;
    Backup_PublishShadowCopy_Inline();
}

int PlayStats_PublishStatsBlockShadow(void)
{
    PlayStats_CopyStatsBlock((char *)&g_backupData + 0x274, &g_playStats);
    Backup_PublishShadowCopy_Inline();
    return 1;
}

