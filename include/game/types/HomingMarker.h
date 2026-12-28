#ifndef GAME_TYPES_HOMINGMARKER_H
#define GAME_TYPES_HOMINGMARKER_H

/* The lock-on marker a homing item shows over its target,
 * KartDriver::homingMarker (HomingMarker.cpp). */

#include "game/types/Vec.h"

struct KartDriver;
struct SharedRef;

/* The lock-on marker a homing item shows over its target (HomingMarker.cpp). */
struct HomingMarker {
    SharedRef *ref;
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
    void SetTarget(void *kart);
    unsigned char IsLockedOn();
    void Stop();
    int Start();
};

#endif /* GAME_TYPES_HOMINGMARKER_H */
