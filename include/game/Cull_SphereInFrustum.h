#ifndef GAME_CULL_SPHEREINFRUSTUM_H
#define GAME_CULL_SPHEREINFRUSTUM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Vec;
#include "game/types/Vec3f.h"

#ifdef __cplusplus
extern "C" {
#endif

void Cull_BeginFrame(const float *, const void *);
unsigned char Cull_SphereInFrustum(struct Vec *pos, float radius);
unsigned char Cull_SphereVisible(Vec3f *, float);
unsigned char Cull_SphereVisibleEx(const struct Vec *p, struct Vec *out, float r);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CULL_SPHEREINFRUSTUM_H */
