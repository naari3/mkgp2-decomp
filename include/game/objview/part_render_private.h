#ifndef OBJVIEW_PART_RENDER_PRIVATE_H
#define OBJVIEW_PART_RENDER_PRIVATE_H
#include "game/mapobject/mapobject.h"
#include "game/Scene3D.h"
struct HSD_DObj;
#include "game/types/GXChannel.h"
extern "C" {
struct clCamera *GetCourseScene3D(void);
HSD_DObj *HSD_JObjGetDObj(HSD_JObj *);
void PSMTXMultVec(const Mtx, const Vec3f *, Vec3f *);
void PSMTXScale(Mtx, float, float, float);
void Object_SetColorAlphaOnly(clNormal3D *, float, int);
void Object_GetJObjPositionVec(clNormal3D *, Vec3f *);
void clNormal3D_Exec(clNormal3D *);
void Object_RenderJObjTree(clNormal3D *, int);
unsigned char Cull_SphereVisible(Vec3f *, float);
double tan(double);
}
#endif
