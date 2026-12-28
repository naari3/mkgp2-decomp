#ifndef GAME_CULL_SPHEREINFRUSTUM_H
#define GAME_CULL_SPHEREINFRUSTUM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Vec;
struct CameraFrustum;
#include "game/types/Vec.h"

extern "C" {

void Cull_BeginFrame(float (*m)[4], struct CameraFrustum *frustum);
void Frustum_Build(struct CameraFrustum *frustum, float fovy, float aspect, float zfar, float znear);
unsigned char Cull_SphereInFrustum(Vec *p, float r);
unsigned char Cull_SphereVisible(Vec *p, float r);
unsigned char Cull_SphereVisibleEx(Vec *p, Vec *out, float r);

}

#include "game/types/HSD_JObj.h"

extern "C" {

void Occluder_CollectFromJObj(struct HSD_JObj *root);
void Occluder_FreeAll(void);

}

#endif /* GAME_CULL_SPHEREINFRUSTUM_H */
