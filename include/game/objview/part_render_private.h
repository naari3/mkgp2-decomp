#ifndef OBJVIEW_PART_RENDER_PRIVATE_H
#define OBJVIEW_PART_RENDER_PRIVATE_H
#include "game/mapobject/mapobject.h"
#include "game/Scene3D.h"
struct HSD_DObj;
#include "game/types/GXChannel.h"
extern "C" {
#include "game/clGame.h"
#include "sysdolphin/baselib/jobj.h"
void PSMTXMultVec(const Mtx, const Vec3f *, Vec3f *);
void PSMTXScale(Mtx, float, float, float);
void Object_SetColorAlphaOnly(struct clNormal3D *obj, float a, void *model);
int Object_GetJObjPositionVec(struct clNormal3D *object, struct Vec *position);
int clNormal3D_Exec(struct clNormal3D *self);
int Object_RenderJObjTree(struct clNormal3D *self, int mode);
#include "game/Cull_SphereInFrustum.h"
double tan(double);
}
#endif
