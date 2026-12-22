#include "game/types/BoostKart.h"
#include "game/types/KartEffectFadeTransit.h"

typedef struct KartEffectFadeTransitOwner {
    unsigned char pad[8];
    unsigned int speedClass;
    float progress;
    unsigned char pad10[0x18];
    int numSpeedCurves;
} KartEffectFadeTransitOwner;

extern void KartBody_SetWarpTransitFlag(void *kartBody, int enabled);
extern void ShadowBillboard_BeginFadeCleanup(void *shadowBillboard);
extern void ShadowBillboard_SetField0xA4(void *shadowBillboard, float value);

/* Back to the idle state. */
static inline void Clear(KartEffectFadeTransit *self)
{
    self->value = 0.0f;
    self->target = 0.0f;
    self->timer = 0;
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
    KartEffectFadeTransitOwner *owner;
    float limit;

    if ((self->timer != 0) && (self->target < self->value)) {
        limit = 8.0f / 60.0f;
        self->target += 1.0f / 60.0f;
        if (self->target <= limit) {
            ShadowBillboard_SetField0xA4(
                self->shadowBillboard,
                -3.0f * ((limit - self->target) / limit));
        }
        if (self->target >= self->value) {
            ShadowBillboard_SetField0xA4(self->shadowBillboard, 0.0f);
            Clear(self);

            owner = self->owner;
            if (owner->numSpeedCurves > 0) {
                if (owner->progress < 0.0f) {
                    owner->progress = 0.0f;
                }
                owner->speedClass = 0;
            }
            KartBody_SetWarpTransitFlag(self->kartBody, 0);
            ShadowBillboard_BeginFadeCleanup(self->shadowBillboard);
        }
    }
}

unsigned char KartItem_Stub_Returns0(void)
{
    return 0;
}

typedef struct SpeedBoost {
    unsigned char isPlayer;
    unsigned char pad_01[3];
    BoostKart *kart;
    void *body;
    void *shadow;
    float duration;
    float elapsed;
    int level;
} SpeedBoost;

extern void *g_screenEffect;
extern void KartBody_SetWarpTransitFlag(void *, int);
extern void ShadowBillboard_BeginBoostScale(void *);
extern void CameraEffect_Apply(void *, float, int);
extern void ShadowBillboard_SetField0xA4(void *, float);

static inline void kart_set_level(BoostKart *kart, int level, float minTimer) {
    if (level >= 0 && level < kart->levelCount) {
        if (kart->timer < minTimer) {
            kart->timer = minTimer;
        }
        kart->level = level;
    }
}

static inline void *camera_effect(void) {
    void *mgr = g_screenEffect;

    if (mgr == 0) {
        return 0;
    }
    return mgr;
}

void SpeedBoost_Apply(SpeedBoost *boost, int level, float duration) {
    if (level != 0) {
        boost->level = level;
        boost->duration = duration;
        boost->elapsed = 0.0f;
        boost->kart->accelScale = 0.6f;
        kart_set_level(boost->kart, boost->level, 0.0f);
        KartBody_SetWarpTransitFlag(boost->body, 1);
        ShadowBillboard_BeginBoostScale(boost->shadow);
        if (boost->isPlayer == 1) {
            CameraEffect_Apply(camera_effect(), 0.25f, 4);
            ShadowBillboard_SetField0xA4(boost->shadow, -3.0f);
        }
    }
}

unsigned int KartEffectFadeTransit_GetActiveValue(KartEffectFadeTransit *self)
{
    return self->timer;
}

unsigned char KartEffectFadeTransit_IsActive(KartEffectFadeTransit *self)
{
    return self->timer != 0;
}

extern void MemoryManager_TimedFree(void *ptr);

KartEffectFadeTransit *KartEffectFadeTransit_Dtor(
    KartEffectFadeTransit *self, short shouldFree)
{
    if (self != 0) {
        if (shouldFree > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

KartEffectFadeTransit *KartEffectFadeTransit_Init(
    KartEffectFadeTransit *self, void *owner, void *effect, void *camera,
    unsigned char active)
{
    self->active = active;
    self->owner = owner;
    self->kartBody = effect;
    self->shadowBillboard = camera;
    Clear(self);
    return self;
}

