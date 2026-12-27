#ifndef GAME_CULL_SPHEREINFRUSTUM_H
#define GAME_CULL_SPHEREINFRUSTUM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Vec;
struct CameraFrustum;
#include "game/types/Vec.h"

#ifdef __cplusplus
extern "C" {
#endif

void Cull_BeginFrame(float (*m)[4], struct CameraFrustum *frustum);
void Frustum_Build(struct CameraFrustum *frustum, float fovy, float aspect, float zfar, float znear);
unsigned char Cull_SphereInFrustum(Vec *p, float r);
unsigned char Cull_SphereVisible(Vec *p, float r);
unsigned char Cull_SphereVisibleEx(Vec *p, Vec *out, float r);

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
void Occluder_FreeAll(void);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#endif /* GAME_CULL_SPHEREINFRUSTUM_H */
