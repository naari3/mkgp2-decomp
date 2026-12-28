#include "game/KartMovement.h"
#include "game/types/KartEffectFadeTransit.h"
#include "game/types/clPlayCamera.h"
#include "game/TornadoEffect.h"
#include "game/TransitionEffect.h"
#include "game/types/operator_new.h"

extern "C" {
#include "game/types/clScreenEffect.h"
}

/* ASSUMED: a function the linker dropped. The unit's literal pool starts
 * with 0.0f although Tick, the first function in the text, meets 1/60,
 * 8/60 and -3 before it; so something that uses 0.0f was generated in
 * front of Tick. Its name and exact body are not known. */
void KartEffectFadeTransit::Reset() {
    Clear();
}

void KartEffectFadeTransit::Tick() {
    KartMovement *owner;
    float limit;

    if ((this->level != 0) && (this->elapsed < this->duration)) {
        limit = 8.0f / 60.0f;
        this->elapsed += 1.0f / 60.0f;
        if (this->elapsed <= limit) {
            this->shadow->SetHeightOffset(-3.0f * ((limit - this->elapsed) / limit));
        }
        if (this->elapsed >= this->duration) {
            this->shadow->SetHeightOffset(0.0f);
            Clear();

            owner = this->kart;
            if (owner->speedCurve.numSpeedCurves > 0) {
                if (owner->speedCurve.progress < 0.0f) {
                    owner->speedCurve.progress = 0.0f;
                }
                owner->speedCurve.speedClass = 0;
            }
            TornadoEffect_SetWarpTransit(this->body, 0);
            this->shadow->BeginFadeCleanup();
        }
    }
}

/* car.cpp asks this whether a drift should shake the wheel, passing the
 * fade object and the drift time; in the shipped game it always says no. */
extern "C" unsigned char KartEffectFade_CheckDriftShake(void *obj, float t)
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
    struct clScreenEffect *mgr = teSingleton<clScreenEffect>::ms_instance;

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
        this->shadow->BeginBoostScale();
        if (this->isPlayer == 1) {
            camera_effect()->Start(0.25f, SCREENFX_SHAKE);
            this->shadow->SetHeightOffset(-3.0f);
        }
    }
}

unsigned int KartEffectFadeTransit::GetLevel() {
    return this->level;
}

unsigned char KartEffectFadeTransit::IsActive() {
    return this->level != 0;
}

KartEffectFadeTransit::~KartEffectFadeTransit() {}

KartEffectFadeTransit::KartEffectFadeTransit(KartMovement *kart, TornadoEffect *body, clPlayCamera *shadow,
                                             unsigned char isPlayer) {
    this->isPlayer = isPlayer;
    this->kart = kart;
    this->body = body;
    this->shadow = shadow;
    Clear();
}
