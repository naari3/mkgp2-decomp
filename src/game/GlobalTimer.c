/* ---- GlobalTimer.c ---- */
typedef unsigned int u32;
typedef signed int s32;

extern s32 g_globalTimer;

u32 IsGlobalTimerExpired(void) {
    return ((u32)(-g_globalTimer) & ~(u32)g_globalTimer) >> 31;
}

void Timer_Decrement(void) {
    if (g_globalTimer <= 0) {
        return;
    }
    g_globalTimer = g_globalTimer - 1;
}

/* ---- FreeMediaBuffers.c ---- */
#pragma push
#pragma exceptions on
/*
 * FreeMediaBuffers: walks the 6-entry g_mediaBuffers table (stride 8, flag at
 * +0 / ptr at +4) and frees each slot's pointer via MemoryManager_Free,
 * zeroing both fields.
 */

#include "game/types/MediaBuffer.h"

extern void MemoryManager_Free(void *p);
extern MediaBuffer g_mediaBuffers[6];

void FreeMediaBuffers(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        MemoryManager_Free(g_mediaBuffers[i].data);
        g_mediaBuffers[i].busy = 0;
        g_mediaBuffers[i].data = 0;
    }
}
#pragma pop

/* ---- InitGlobalTimer.c ---- */
#pragma push
#pragma exceptions on
#include "game/types/MediaBuffer.h"

typedef struct MediaRange {
    int start;
    int end;
} MediaRange;

extern MediaBuffer g_mediaBuffers[6];
extern MediaRange g_channelAddrRanges[4];

#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern int g_globalTimer;
extern void *AllocArray(int size);

void InitGlobalTimer(void) {
    int i;
    int addr;
    int skip;
    int j;

    for (i = 0; i < 6; i++) {
        g_mediaBuffers[i].busy = 0;
        g_mediaBuffers[i].data = AllocArray(0xA000);
    }
    addr = 0xE000;
    skip = g_backupData.cabinet - 1;
    for (j = 0; j < 4; j++) {
        if (j == skip) {
            g_channelAddrRanges[j].start = 0;
            g_channelAddrRanges[j].end = 0;
        } else {
            g_channelAddrRanges[j].start = addr;
            g_channelAddrRanges[j].end = addr + 0xE000;
            addr += 0x1C000;
        }
    }
    g_globalTimer = 1200;
}
#pragma pop
