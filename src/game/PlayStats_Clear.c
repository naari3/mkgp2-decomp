/* ---- PlayStats_Clear.c ---- */
extern void *memset(void *dst, int value, unsigned int size);

#include "game/types/PlayStats.h"

extern PlayStats g_playStats;

void PlayStats_Clear(void) {
    memset(&g_playStats, 0, sizeof(PlayStats));
}

/* ---- PlayStats_ShutdownStub.c ---- */
#pragma push
#pragma exceptions off
void PlayStats_ShutdownStub(void) {
}
#pragma pop

/* ---- PlayStats_LoadOrInitForBoot.c ---- */
#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern char g_operationClock[];
extern unsigned char g_playStatsEnabled;
extern void *g_playStatsClock;
extern unsigned char g_playSessionActive;
extern int g_playSessionStartSeconds;
extern void PlayStats_CopyStatsBlock(void *dst, void *src);
extern unsigned char ServiceButtonExtra_Get(void);

void PlayStats_LoadOrInitForBoot(void) {
    PlayStats_CopyStatsBlock(&g_playStats, g_backupData.stats);
    if (ServiceButtonExtra_Get() == 1) {
        g_playStatsEnabled = 0;
    } else {
        g_playStatsEnabled = 1;
        g_playStatsClock = g_operationClock;
        g_playSessionActive = 0;
        g_playSessionStartSeconds = 0;
    }
}
