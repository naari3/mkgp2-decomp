#ifndef GAME_CULL_SPHEREINFRUSTUM_H
#define GAME_CULL_SPHEREINFRUSTUM_H

#include "game/types/Vec.h"
#include "game/types/HSD_JObj.h"

struct Vec;
struct CameraFrustum;

void Cull_BeginFrame(float (*viewMtx)[4], CameraFrustum *frustum);
unsigned char Cull_SphereInFrustum(Vec *center, float radius);
unsigned char Cull_SphereVisible(Vec *center, float radius);
unsigned char Cull_SphereVisibleEx(Vec *center, Vec *out, float radius);
void Occluder_CollectFromJObj(HSD_JObj *root);
void Occluder_FreeAll();
extern "C" {



}

#endif /* GAME_CULL_SPHEREINFRUSTUM_H */
