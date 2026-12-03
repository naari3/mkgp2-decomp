extern void *memset(void *dst, int value, unsigned int size);

#include "game/types/PlayStats.h"

extern PlayStats g_playStats;

void PlayStats_Clear(void) {
    memset(&g_playStats, 0, sizeof(PlayStats));
}
