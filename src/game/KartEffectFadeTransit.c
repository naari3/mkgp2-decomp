#include "game/types/BoostKart.h"
#include "game/types/KartEffectFadeTransit.h"

typedef struct KartEffectFadeTransitOwner {
    unsigned char pad[8];
    unsigned int field8;
    float fieldC;
    unsigned char pad10[0x18];
    int field28;
} KartEffectFadeTransitOwner;

extern float lbl_806D2890;
extern float lbl_806D2894;
extern float lbl_806D2898;
extern float lbl_806D289C;
extern void KartBody_SetWarpTransitFlag(void *kartBody, int enabled);
extern void ShadowBillboard_BeginFadeCleanup(void *shadowBillboard);
extern void ShadowBillboard_SetField0xA4(void *shadowBillboard, float value);

void KartEffectFadeTransit_Tick(KartEffectFadeTransit *self)
{
    KartEffectFadeTransitOwner *owner;
    float limit;

    if ((self->timer != 0) && (self->target < self->value)) {
        limit = lbl_806D2898;
        self->target += lbl_806D2894;
        if (self->target <= limit) {
            ShadowBillboard_SetField0xA4(
                self->shadowBillboard,
                lbl_806D289C * ((limit - self->target) / limit));
        }
        if (self->target >= self->value) {
            float zero;

            ShadowBillboard_SetField0xA4(self->shadowBillboard, lbl_806D2890);
            zero = lbl_806D2890;
            self->value = zero;
            self->target = zero;
            self->timer = 0;

            owner = self->owner;
            if (owner->field28 > 0) {
                if (owner->fieldC < zero) {
                    owner->fieldC = zero;
                }
                owner->field8 = 0;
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
    float zero;

    self->active = active;
    zero = lbl_806D2890;
    self->owner = owner;
    self->kartBody = effect;
    self->shadowBillboard = camera;
    self->value = zero;
    self->target = zero;
    self->timer = 0;
    return self;
}

