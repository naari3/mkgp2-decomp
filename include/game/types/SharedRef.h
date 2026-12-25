#ifndef GAME_TYPES_SHAREDREF_H
#define GAME_TYPES_SHAREDREF_H

#include "game/types/Vec3f.h"
#include "game/types/RefSub.h"

/* A homing marker's reference to the shared homing effect
 * (g_homingSharedEffect, counted by g_homingSharedEffectRefs): state id,
 * timer, active flag, target position and five sub-markers. The inline
 * members are defined in the units that use them (HomingMarker.cpp,
 * HomingTarget_Update.cpp). */
struct SharedRef {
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
    Vec3f pos;
    RefSub subs[5];

    inline void SetActive(unsigned char on);
    inline void SetPos(float x, float y, float z);
    inline void Arm();
    inline SharedRef();
    inline ~SharedRef();
    void Draw();
    void Update();
};

#endif /* GAME_TYPES_SHAREDREF_H */
