#ifndef GAME_HOMINGMARKER_H
#define GAME_HOMINGMARKER_H

/* game/HomingMarker.cpp: the lock-on marker a homing item shows over its
 * target (KartDriver::homingMarker), and the effect handles it is built
 * from (EffectHandle, game/types/EffectHandle.h). */

struct HomingReticle;

/* The lock-on marker a homing item shows over its target,
 * KartDriver::homingMarker (HomingMarker.cpp). */

#include "game/types/Vec.h"

struct KartDriver;
struct HomingReticle;

struct HomingMarker {
    HomingReticle *reticle;
    KartDriver *driver;
    KartDriver *kart; /* the locked kart, 0 for none */
    Vec target;
    Vec cur;
    float phase;
    unsigned int wobble;
    float blend;

    HomingMarker(KartDriver *driver);
    ~HomingMarker();
    void Update();
    void Draw();
    void SetTarget(struct KartDriver *kart);
    unsigned char IsLockedOn();
    void Stop();
    int Start();
};

#endif /* GAME_HOMINGMARKER_H */
