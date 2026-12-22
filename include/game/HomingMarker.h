#ifndef GAME_HOMINGMARKER_H
#define GAME_HOMINGMARKER_H

/* game/HomingMarker.cpp: the lock-on marker a homing item shows over its
 * target, and the effect handles it is built from. The structs stay local
 * to HomingMarker.cpp, so callers pass them as void *. The C++ destructor
 * is reached by its mangled name. HomingMarker_IsLockedOn is declared the
 * way its callers read it, testing only the low byte. */

struct SharedRef;
struct Vec3;

#ifdef __cplusplus
extern "C" {
#endif

void HomingTargetRef_Draw(struct SharedRef *self);
void HomingTarget_Update(void *self);
void PosCache_SetPosition(void *self, struct Vec3 *pos);
void MarkerHandle_Reset(void *self);
void MarkerHandle_Arm(void *self);
void EffectHandle_Draw(void *self);

void HomingMarker_Update(void *self);
void HomingMarker_SetTarget(void *self, void *kart);
unsigned char HomingMarker_IsLockedOn(void *self);
void HomingMarker_Stop(void *self);
void HomingMarker_Start(void *self);
void __dt__12HomingMarkerFv(void *self, int flags);

#ifdef __cplusplus
}
#endif

#endif /* GAME_HOMINGMARKER_H */
