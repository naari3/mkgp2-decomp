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
