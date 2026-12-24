#ifndef GAME_DRAWEFFECTPOOL_H
#define GAME_DRAWEFFECTPOOL_H

/* The DrawEffect pool: 0x200 entries of 0x1CC bytes at g_drawEffectSlots. */
#include "game/types/DrawEffect.h"

extern DrawEffect g_drawEffectSlots[0x200];
extern void *memset(void *, int, unsigned long);

static inline int DrawEffect_AllocSlot(void)
{
    DrawEffect *e;
    int i;
    for (i = 0; i < 0x200; i++) {
        if (g_drawEffectSlots[i].active == 0) {
            e = &g_drawEffectSlots[i];
            memset(e, 0, sizeof(DrawEffect));
            e->active = 1;
            return i;
        }
    }
    return -1;
}

static inline DrawEffect *DrawEffect_SpawnInline(DrawEffectCallback callback)
{
    int i;
    DrawEffect *e;

    if (callback == 0) {
        return 0;
    }
    i = DrawEffect_AllocSlot();
    if (i < 0) {
        return 0;
    }
    e = &g_drawEffectSlots[i];
    e->callback = callback;
    return e;
}

#endif
