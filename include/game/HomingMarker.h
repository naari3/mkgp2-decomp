#ifndef GAME_HOMINGMARKER_H
#define GAME_HOMINGMARKER_H

/* game/HomingMarker.cpp: the lock-on marker a homing item shows over its
 * target (KartDriver::homingMarker), and the effect handles it is built
 * from (EffectHandle, game/types/EffectHandle.h). */

struct SharedRef;
struct Vec3;

#ifdef __cplusplus
extern "C" {
#endif

void HomingTargetRef_Draw(struct SharedRef *self);

void __dt__12HomingMarkerFv(void *self, int flags);

#ifdef __cplusplus
}

#include "game/types/HomingMarker.h"
#endif

#endif /* GAME_HOMINGMARKER_H */
