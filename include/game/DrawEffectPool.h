#ifndef GAME_DRAWEFFECTPOOL_H
#define GAME_DRAWEFFECTPOOL_H

/* The DrawEffect pool: 0x200 entries of 0x1CC bytes at g_drawEffectSlots. */
#include "game/types/DrawEffect.h"

extern DrawEffect g_drawEffectSlots[0x200];
/* The camera the pool builds each frame (DrawEffectPool.cpp) and the effects
 * draw with. */
#include "game/types/CameraView.h"
extern CameraView g_drawEffectCamera;
#ifdef __MWERKS__
extern void *memset(void *, int, unsigned long);
#else
extern void *memset(void *, int, __SIZE_TYPE__);
#endif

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

#ifdef __cplusplus
extern "C" {
#endif
void DrawEffect_SetVariant(DrawEffect *self, unsigned char variant);
void DrawEffect_Free(DrawEffect *self);
void DrawEffect_NoopUpdate(DrawEffect *self);
DrawEffect *DrawEffect_SpawnWithMatrix(unsigned char type, const void *mtx);
DrawEffect *DrawEffect_SpawnWithDescriptor(unsigned char type, const Vec *pos);
DrawEffect *DrawEffect_SpawnByType(unsigned char type);
DrawEffect *DrawEffect_SpawnDirect(DrawEffectCallback callback);
void DrawEffect_TickAndCull(void);
void VfxSlotMgr_Shutdown();
#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/Vec3.h"

#ifdef __cplusplus
extern "C" {
#endif


#ifdef __cplusplus
}
#endif

#endif
