#ifndef GAME_CULL_SPHEREINFRUSTUM_H
#define GAME_CULL_SPHEREINFRUSTUM_H

#include "game/types/Vec.h"
#include "game/types/HSD_JObj.h"

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Vec;
struct CameraFrustum;

extern "C" {

void Cull_BeginFrame(float (*viewMtx)[4], CameraFrustum *frustum);
unsigned char Cull_SphereInFrustum(Vec *p, float r);
unsigned char Cull_SphereVisible(Vec *center, float radius);
unsigned char Cull_SphereVisibleEx(Vec *center, Vec *out, float radius);

void Occluder_CollectFromJObj(HSD_JObj *root);
void Occluder_FreeAll();

}

#endif /* GAME_CULL_SPHEREINFRUSTUM_H */
