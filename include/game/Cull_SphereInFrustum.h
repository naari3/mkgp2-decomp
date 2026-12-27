#ifndef GAME_CULL_SPHEREINFRUSTUM_H
#define GAME_CULL_SPHEREINFRUSTUM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Vec;
#include "game/types/Vec3f.h"

#ifdef __cplusplus
extern "C" {
#endif

void Cull_BeginFrame(float (*m)[4], float *frustum);
void Frustum_Build(float *frustum, float fovy, float aspect, float zfar, float znear);
unsigned char Cull_SphereInFrustum(Vec3f *p, float r);
unsigned char Cull_SphereVisible(Vec3f *p, float r);
unsigned char Cull_SphereVisibleEx(Vec3f *p, Vec3f *out, float r);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/HSD_JObj.h"

#ifdef __cplusplus
extern "C" {
#endif

void Occluder_CollectFromJObj(struct HSD_JObj *root);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif


#ifdef __cplusplus
}
#endif

#endif /* GAME_CULL_SPHEREINFRUSTUM_H */
