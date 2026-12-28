/* 0x80056150..0x80056388: KartBoost, a kart's dash boost. Apply raises the
 * speed class for `duration` seconds and turns on the dash effect and the
 * camera's boost zoom (the player's camera also dips and the screen shakes for
 * a quarter second); Tick counts it down and ends it. */
#include "game/types/KartVisual.h"
#include "game/KartMovement.h"
#include "game/types/KartBoost.h"
#include "game/types/clPlayCamera.h"
#include "game/TransitionEffect.h"
#include "game/types/operator_new.h"

#include "game/types/clScreenEffect.h"

KartBoost::KartBoost(KartMovement *kart, KartVisual *body, clPlayCamera *camera, unsigned char isPlayer) {
    this->isPlayer = isPlayer;
    this->kart = kart;
    this->body = body;
    this->camera = camera;
    Clear();
}

KartBoost::~KartBoost() {}

unsigned char KartBoost::IsActive() {
    return this->level != 0;
}

unsigned int KartBoost::GetLevel() {
    return this->level;
}

inline void KartMovement::SetLevel(int level, float minTimer) {
    if (level >= 0 && level < speedCurve.numSpeedCurves) {
        if (speedCurve.progress < minTimer) {
            speedCurve.progress = minTimer;
        }
        speedCurve.speedClass = level;
    }
}

/* Starts a boost of `level` (none for 0): the speed class, steering
 * response 0.6, the dash effect and the camera's boost zoom; for the
 * player also a 0.25 s screen shake and the camera dipped by 3. */
void KartBoost::Apply(int level, float duration) {
    if (level != 0) {
        this->level = level;
        this->duration = duration;
        this->elapsed = 0.0f;
        this->kart->response = 0.6f;
        this->kart->SetLevel(this->level, 0.0f);
        this->body->SetDashFx(1);
        this->camera->BeginBoostScale();
        if (this->isPlayer == 1) {
            teSingleton<clScreenEffect>::GetInstance()->Start(0.25f, SCREENFX_SHAKE);
            this->camera->SetHeightOffset(-3.0f);
        }
    }
}

unsigned char KartBoost_CheckDriftShake(KartBoost *boost, float driftTime)
{
    return 0;
}

/* Raises the camera back over the first 8 frames; when the duration is up,
 * ends the boost: speed class 0 (the speed curve kept from going below 0),
 * the dash effect off and the camera's zoom faded out. */
void KartBoost::Tick() {
    KartMovement *owner;
    float limit;

    if ((this->level != 0) && (this->elapsed < this->duration)) {
        limit = 8.0f / 60.0f;
        this->elapsed += 1.0f / 60.0f;
        if (this->elapsed <= limit) {
            this->camera->SetHeightOffset(-3.0f * ((limit - this->elapsed) / limit));
        }
        if (this->elapsed >= this->duration) {
            this->camera->SetHeightOffset(0.0f);
            Clear();

            owner = this->kart;
            if (owner->speedCurve.numSpeedCurves > 0) {
                if (owner->speedCurve.progress < 0.0f) {
                    owner->speedCurve.progress = 0.0f;
                }
                owner->speedCurve.speedClass = 0;
            }
            this->body->SetDashFx(0);
            this->camera->BeginFadeCleanup();
        }
    }
}

/* ASSUMED: a function the linker dropped. The unit's literal pool starts
 * with 0.0f although Tick, the first function in the text, meets 1/60,
 * 8/60 and -3 before it; so something that uses 0.0f was generated in
 * front of Tick. Its name and exact body are not known. */
void KartBoost::Reset() {
    Clear();
}
