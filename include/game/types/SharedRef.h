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
    int id;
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
