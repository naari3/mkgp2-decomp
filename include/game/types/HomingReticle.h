#ifndef GAME_TYPES_HOMINGRETICLE_H
#define GAME_TYPES_HOMINGRETICLE_H

#include "game/types/Vec.h"
#include "game/types/HomingReticleLayer.h"

/* One lock-on reticle (HomingMarker, EffectHandle): its phase, timer,
 * active flag, position and five drawn layers. Each one holds a count on the
 * shared reticle textures (g_homingSharedEffect, g_homingSharedEffectRefs),
 * freed with the last reticle. The inline members are defined in the unit
 * that uses them (HomingMarker.cpp). */
struct HomingReticle {
    /* id: the marker's phase. Update steps APPEAR to SEARCH; while active
     * (the marker reached its kart) SEARCH goes on to LOCKING and LOCKED;
     * losing the kart from either plays RELEASE, back to SEARCH. */
    enum Phase {
        PHASE_OFF = -1,
        PHASE_APPEAR = 0,
        PHASE_SEARCH = 1,
        PHASE_LOCKING = 2,
        PHASE_LOCKED = 3,
        PHASE_RELEASE = 4
    };
    int id; /* Phase */
    float t;
    unsigned char active;
    Vec pos;
    HomingReticleLayer subs[5]; /* the drawn layers */

    inline void SetActive(unsigned char on);
    inline void SetPos(float x, float y, float z);
    inline void Arm();
    inline HomingReticle();
    inline ~HomingReticle();
    void Draw();
    void Update();
};

#endif /* GAME_TYPES_HOMINGRETICLE_H */
