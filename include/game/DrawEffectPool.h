#ifndef GAME_DRAWEFFECTPOOL_H
#define GAME_DRAWEFFECTPOOL_H

#include "game/types/DrawEffect.h"
#include "game/types/mem_fns.h"
#include "game/types/Vec.h"

/* The DrawEffect pool: 0x200 entries of 0x1CC bytes at g_drawEffectSlots. */

extern "C" DrawEffect g_drawEffectSlots[0x200];
extern "C" DrawEffectCallback g_drawEffectTypeCallbacks[18];
/* DrawEffect::type: the row of g_drawEffectTypeCallbacks that
 * DrawEffect_SpawnByType / SpawnWithDescriptor / SpawnWithMatrix start. */
enum DrawEffectType {
    DRAWFX_NONE = 0,
    DRAWFX_KART = 1,             /* KartFx_Master_Update: a kart's effect controller */
    DRAWFX_HIT_FLASH_GREEN = 2,  /* Effect_ItemHitFlash_Spawn, ef_green_hit.dat */
    DRAWFX_HIT_FLASH_RED = 3,    /* Effect_ItemHitFlash_Spawn, ef_red_hit.dat */
    DRAWFX_HIT_FLASH_BIO = 4,    /* Effect_ItemHitFlash_Spawn, ef_bio_hit.dat */
    DRAWFX_WATER_SPLASH = 5,
    DRAWFX_YELLOW_AURA = 6,
    DRAWFX_FOG = 7,
    DRAWFX_ISEKI_FIRE = 8,
    DRAWFX_FEATHER = 9,
    DRAWFX_SMOKE_SMALL = 10,     /* Effect_SmokeSpawner_Update variant 0 */
    DRAWFX_SMOKE_LARGE = 11,     /* Effect_SmokeSpawner_Update variant 1 */
    DRAWFX_CHARA_POP = 12,
    DRAWFX_TOON_SMOKE = 13,
    DRAWFX_FIRE_MOVIE = 14,
    DRAWFX_FADE_TO_BLACK_A = 15,
    DRAWFX_FADE_TO_BLACK_B = 16
};
/* The camera the pool builds each frame (DrawEffectPool.cpp) and the effects
 * draw with. */
#include "game/types/CameraView.h"
extern "C" CameraView g_drawEffectCamera;

static inline int DrawEffect_AllocSlot()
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

extern "C" {
struct DrawEffect;
void Effect_Noop_Update(DrawEffect *self);
DrawEffect *DrawEffect_SpawnWithMatrix(unsigned char type, float (*mtx)[4]);
DrawEffect *DrawEffect_SpawnWithDescriptor(unsigned char type, Vec pos);
DrawEffect *DrawEffect_SpawnByType(unsigned char type);
DrawEffect *DrawEffect_SpawnDirect(DrawEffectCallback callback);
void DrawEffect_TickAndCull();
void VfxSlotMgr_Init();
void VfxSlotMgr_Shutdown();
}

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#endif
