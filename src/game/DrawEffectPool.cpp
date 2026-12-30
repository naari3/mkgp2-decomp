/* The DrawEffect pool: spawning, freeing and the per-frame tick. */
#include "game/types/ScopedTimer.h"
#include "game/MathLib.h"
#include "game/types/clNormal3DNodeManager.h"
#include "game/TireSprite.h"
#include "game/DrawEffectPool.h"
#include "game/DrawEffectBurstFx.h"
#include "game/ItemHitFlash.h"
#include "game/DrawEffectKartFx.h"
#include "game/DrawEffectSpriteFx.h"
#include "game/types/SpriteSlot.h"
#include "game/types/VfxSlot.h"
#include "game/Cull_SphereInFrustum.h"

/* The update callback of each DrawEffect type, read by the spawn functions. */
CameraView g_drawEffectCamera;
DrawEffectCallback g_drawEffectTypeCallbacks[18] = {
    0,
    KartFx_Master_Update,
    Effect_ItemHitFlash_Spawn,
    Effect_ItemHitFlash_Spawn,
    Effect_ItemHitFlash_Spawn,
    Effect_WaterSplash_Update,
    Effect_YellowAura_Update,
    Effect_FogSpawner_Update,
    Effect_IsekiFire_Init,
    Effect_Feather_Update,
    Effect_SmokeSpawner_Update,
    Effect_SmokeSpawner_Update,
    Effect_CharaPop_SpawnParts,
    Effect_ToonSmoke_SpawnAll,
    Effect_FireMovie_Update,
    Effect_FadeToBlackA_Update,
    Effect_FadeToBlackB_Update,
    0
};

/* The model manager the slots take their models from. */
clNormal3DNodeManager *g_normal3DWrapMgr;

/* The pool. */
DrawEffect g_drawEffectSlots[DRAWEFFECT_SLOTS];

/* Pool start-up: every slot free, a new model manager. */
void VfxSlotMgr_Init() {
    for (int i = 0; i < DRAWEFFECT_SLOTS; i++) {
        g_drawEffectSlots[i].active = 0;
    }
    g_normal3DWrapMgr = new clNormal3DNodeManager;
    TireSprite_Load();
}

/* The effect camera: at `origin`, looking at `target`. */
static void BuildCamera(Vec origin, const Vec &target) {
    Vec rotation;
    Vec direction;
    Vec3_Subtract_DestFirst(&direction, &target, &origin);
    Vec3_ToYawPitch(&direction, &rotation.x, &rotation.y);
    rotation.z = 0.0f;
    Mtx44_FromEulerXYZTrans(g_drawEffectCamera.world, origin, rotation);
    Mtx44_Inverse_GaussJordan(g_drawEffectCamera.view, g_drawEffectCamera.world);
    Vec3_Copy(&g_drawEffectCamera.eye, &origin);
    Vec3_Copy(&g_drawEffectCamera.target, &target);
}

/* Runs each active effect's callback and sets its culling sphere (radius
 * 20 times its scale). */
static void UpdateSlots(DrawEffect *slot) {
    for (int i = 0; i < DRAWEFFECT_SLOTS; i++, slot++) {
        if (slot->active) {
            if (slot->callback) {
                slot->callback(slot);
            }
            Vec3_Copy(&slot->cullCenter, &slot->pos);
            slot->cullRadius = 20.0f * slot->scale;
            if (slot->cullRadius < 0.0f) {
                slot->cullRadius = 1.0f;
            }
        }
    }
}

/* The effect camera and the per-frame slot update. */
void VfxSlotMgr_Update(Vec position, Vec target) {
    ScopedTimer timer(METRIC_EFFECT_EXEC);
    Vec eye = position;
    Vec lookAt = target;
    BuildCamera(eye, lookAt);
    UpdateSlots(g_drawEffectSlots);
}

/* Pool shutdown: release every slot, then the model manager. */
void VfxSlotMgr_Shutdown() {
    for (int i = 0; i < DRAWEFFECT_SLOTS; ++i) {
        DrawEffect *slot = &g_drawEffectSlots[i];
        slot->slot.Release();
        slot->active = 0;
    }
    delete g_normal3DWrapMgr;
    g_normal3DWrapMgr = 0;
    TireSprite_Release();
}

/* Frustum-cull each live entry, advance its VfxSlot animation and run its
 * draw hook. */
static void TickDrawEffectPool() {

    for (int i = 0; i < DRAWEFFECT_SLOTS; i++) {
        if (g_drawEffectSlots[i].active) {
            if (g_drawEffectSlots[i].slot.flags & SPRITE_ALWAYS_VISIBLE) {
                g_drawEffectSlots[i].inView = 1;
            } else {
                Vec view;
                g_drawEffectSlots[i].inView = Cull_SphereVisibleEx(&g_drawEffectSlots[i].cullCenter,
                                                                   &view, g_drawEffectSlots[i].cullRadius);
                if (g_drawEffectSlots[i].inView && view.z < (-1000.0f)) {
                    g_drawEffectSlots[i].inView = 0;
                }
            }
            g_drawEffectSlots[i].slot.TickAnim(g_drawEffectSlots[i].inView);
            if (g_drawEffectSlots[i].inView && g_drawEffectSlots[i].slot.draw != 0) {
                if (g_drawEffectSlots[i].slot.drawArg != 0) {
                    g_drawEffectSlots[i].slot.draw(g_drawEffectSlots[i].slot.drawArg);
                } else {
                    g_drawEffectSlots[i].slot.draw(&g_drawEffectSlots[i].slot);
                }
            }
        }
    }
}

/* Timed into profiler slot 26. */
void DrawEffect_TickAndCull() {
    ScopedTimer timer(METRIC_EFFECT_DRAW);
    TickDrawEffectPool();
}

/* Takes a free entry of the pool and clears it: its index, or -1. */
static inline int DrawEffect_AllocSlot() {
    DrawEffect *effect;
    for (int i = 0; i < DRAWEFFECT_SLOTS; i++) {
        if (g_drawEffectSlots[i].active == 0) {
            effect = &g_drawEffectSlots[i];
            memset(effect, 0, sizeof(DrawEffect));
            effect->active = 1;
            return i;
        }
    }
    return -1;
}

/* A new effect run by callback, or 0. */
DrawEffect *DrawEffect_SpawnDirect(DrawEffectCallback callback) {
    if (callback == 0) {
        return 0;
    }
    int i = DrawEffect_AllocSlot();
    if (i < 0) {
        return 0;
    }
    DrawEffect *effect = &g_drawEffectSlots[i];
    effect->callback = callback;
    return effect;
}

DrawEffect *DrawEffect_SpawnByType(unsigned char type) {
    DrawEffect *effect = DrawEffect_SpawnDirect(g_drawEffectTypeCallbacks[type]);
    if (effect != 0) {
        effect->type = type;
    }
    return effect;
}

DrawEffect *DrawEffect_SpawnWithDescriptor(unsigned char type, Vec pos) {
    DrawEffect *effect = DrawEffect_SpawnByType(type);
    if (effect != 0) {
        Vec3_Copy(&effect->pos, &pos);
    }
    return effect;
}

/* Spawns an effect of `type` at the matrix's position, facing along its z
 * axis. */
DrawEffect *DrawEffect_SpawnWithMatrix(unsigned char type, float (*mtx)[4]) {
    DrawEffect *effect = DrawEffect_SpawnByType(type);
    if (effect != 0) {
        float m[4][4];
        Mtx_TransposeToMtx44(m, mtx);
        Mtx44_GetTranslation_ColMajor(&effect->pos, m);
        Mtx44_GetYawPitchOfPosZ(m, &effect->rot.x, &effect->rot.y);
    }
    return effect;
}

void DrawEffect::Free() {
    if (this != 0) {
        slot.Release();
        active = 0;
    }
}

void DrawEffect::SetVariant(unsigned char variant) {
    if (this != 0) {
        this->variant = variant;
    }
}

/* Callback of an effect that only holds a model for its owner. */
void Effect_Noop_Update(DrawEffect *self) {}
