#include "game/KartMovement.h"
#include "game/types/KartEffectFadeTransit.h"
#include "game/TornadoEffect.h"
#include "game/TransitionEffect.h"
#include "game/MemoryManager_Alloc.h"

extern "C" {
/* game/ShadowBillboard.h declares these on another camera type than this unit's clPlayCamera ("illegal function overloading") */
void ShadowBillboard_SetHeightOffset(clPlayCamera *camera, float offset);
void ShadowBillboard_BeginFadeCleanup(clPlayCamera *camera);
void ShadowBillboard_BeginBoostScale(clPlayCamera *camera);
#include "game/types/clScreenEffect.h"
}

/* ASSUMED: a function the linker dropped. The unit's literal pool starts
 * with 0.0f although Tick, the first function in the text, meets 1/60,
 * 8/60 and -3 before it; so something that uses 0.0f was generated in
 * front of Tick. Its name and exact body are not known. */
void KartEffectFadeTransit::Reset()
{
    Clear();
}

void KartEffectFadeTransit::Tick()
{
    KartMovement *owner;
    float limit;

    if ((this->level != 0) && (this->elapsed < this->duration)) {
        limit = 8.0f / 60.0f;
        this->elapsed += 1.0f / 60.0f;
        if (this->elapsed <= limit) {
            ShadowBillboard_SetHeightOffset(
                this->shadow,
                -3.0f * ((limit - this->elapsed) / limit));
        }
        if (this->elapsed >= this->duration) {
            ShadowBillboard_SetHeightOffset(this->shadow, 0.0f);
            Clear();

            owner = this->kart;
            if (owner->speedCurve.numSpeedCurves > 0) {
                if (owner->speedCurve.progress < 0.0f) {
                    owner->speedCurve.progress = 0.0f;
                }
                owner->speedCurve.speedClass = 0;
            }
            TornadoEffect_SetWarpTransit(this->body, 0);
            ShadowBillboard_BeginFadeCleanup(this->shadow);
        }
    }
}

/* car.cpp asks this whether a drift should shake the wheel, passing the
 * fade object and the drift time; in the shipped game it always says no. */
extern "C" unsigned char KartEffectFade_CheckDriftShake(void)
{
    return 0;
}

static inline void kart_set_level(KartMovement *kart, int level, float minTimer) {
    if (level >= 0 && level < kart->speedCurve.numSpeedCurves) {
        if (kart->speedCurve.progress < minTimer) {
            kart->speedCurve.progress = minTimer;
        }
        kart->speedCurve.speedClass = level;
    }
}

static inline struct clScreenEffect *camera_effect(void) {
    struct clScreenEffect *mgr = g_screenEffect;

    if (mgr == 0) {
        return 0;
    }
    return mgr;
}

void KartEffectFadeTransit::Apply(int level, float duration) {
    if (level != 0) {
        this->level = level;
        this->duration = duration;
        this->elapsed = 0.0f;
        this->kart->response = 0.6f;
        kart_set_level(this->kart, this->level, 0.0f);
        TornadoEffect_SetWarpTransit(this->body, 1);
        ShadowBillboard_BeginBoostScale(this->shadow);
        if (this->isPlayer == 1) {
            TransitionEffect_Start(camera_effect(), 0.25f, SCREENFX_SHAKE);
            ShadowBillboard_SetHeightOffset(this->shadow, -3.0f);
        }
    }
}

unsigned int KartEffectFadeTransit::GetLevel()
{
    return this->level;
}

unsigned char KartEffectFadeTransit::IsActive()
{
    return this->level != 0;
}

KartEffectFadeTransit::~KartEffectFadeTransit() {}

KartEffectFadeTransit::KartEffectFadeTransit(KartMovement *kart, TornadoEffect *body, clPlayCamera *shadow,
                                             unsigned char isPlayer)
{
    this->isPlayer = isPlayer;
    this->kart = kart;
    this->body = body;
    this->shadow = shadow;
    Clear();
}
