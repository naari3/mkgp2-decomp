#include "game/KartMovement.h"
#include "game/types/KartEffectFadeTransit.h"
#include "game/TornadoEffect.h"

extern void ShadowBillboard_BeginFadeCleanup(struct ShadowBillboard *shadowBillboard);
#include "game/ShadowBillboard.h"

/* Back to the idle state. */
static inline void Clear(KartEffectFadeTransit *self)
{
    self->duration = 0.0f;
    self->elapsed = 0.0f;
    self->level = 0;
}

/* ASSUMED: a function the linker dropped. The unit's literal pool starts
 * with 0.0f although KartEffectFadeTransit_Tick, the first function in the
 * text, meets 1/60, 8/60 and -3 before it; so something that uses 0.0f was
 * generated in front of Tick. Its name and exact body are not known. */
void KartEffectFadeTransit_Reset(KartEffectFadeTransit *self)
{
    Clear(self);
}

void KartEffectFadeTransit_Tick(KartEffectFadeTransit *self)
{
    KartMovement *owner;
    float limit;

    if ((self->level != 0) && (self->elapsed < self->duration)) {
        limit = 8.0f / 60.0f;
        self->elapsed += 1.0f / 60.0f;
        if (self->elapsed <= limit) {
            ShadowBillboard_SetHeightOffset(
                self->shadow,
                -3.0f * ((limit - self->elapsed) / limit));
        }
        if (self->elapsed >= self->duration) {
            ShadowBillboard_SetHeightOffset(self->shadow, 0.0f);
            Clear(self);

            owner = self->kart;
            if (owner->numSpeedCurves > 0) {
                if (owner->progress < 0.0f) {
                    owner->progress = 0.0f;
                }
                owner->speedClass = 0;
            }
            KartBody_SetWarpTransitFlag(self->body, 0);
            ShadowBillboard_BeginFadeCleanup(self->shadow);
        }
    }
}

unsigned char KartItem_Stub_Returns0(void)
{
    return 0;
}

extern struct clScreenEffect *g_screenEffect;
extern void ShadowBillboard_BeginBoostScale(struct ShadowBillboard *);
#include "game/TransitionEffect.h"

static inline void kart_set_level(KartMovement *kart, int level, float minTimer) {
    if (level >= 0 && level < kart->numSpeedCurves) {
        if (kart->progress < minTimer) {
            kart->progress = minTimer;
        }
        kart->speedClass = level;
    }
}

static inline struct clScreenEffect *camera_effect(void) {
    struct clScreenEffect *mgr = g_screenEffect;

    if (mgr == 0) {
        return 0;
    }
    return mgr;
}

void SpeedBoost_Apply(KartEffectFadeTransit *boost, int level, float duration) {
    if (level != 0) {
        boost->level = level;
        boost->duration = duration;
        boost->elapsed = 0.0f;
        boost->kart->response = 0.6f;
        kart_set_level(boost->kart, boost->level, 0.0f);
        KartBody_SetWarpTransitFlag(boost->body, 1);
        ShadowBillboard_BeginBoostScale(boost->shadow);
        if (boost->isPlayer == 1) {
            CameraEffect_Apply(camera_effect(), 0.25f, 4);
            ShadowBillboard_SetHeightOffset(boost->shadow, -3.0f);
        }
    }
}

unsigned int KartEffectFadeTransit_GetLevel(KartEffectFadeTransit *self)
{
    return self->level;
}

unsigned char KartEffectFadeTransit_IsActive(KartEffectFadeTransit *self)
{
    return self->level != 0;
}

#include "game/MemoryManager_Alloc.h"

KartEffectFadeTransit *__dt__21KartEffectFadeTransitFv(
    KartEffectFadeTransit *self, short shouldFree)
{
    if (self != 0) {
        if (shouldFree > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

KartEffectFadeTransit *__ct__21KartEffectFadeTransitFP12KartMovementP13TornadoEffectP12clPlayCameraUc(
    KartEffectFadeTransit *self, KartMovement *kart, void *body, void *shadow,
    unsigned char isPlayer)
{
    self->isPlayer = isPlayer;
    self->kart = kart;
    self->body = body;
    self->shadow = shadow;
    Clear(self);
    return self;
}

