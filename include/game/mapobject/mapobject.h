#ifndef MAPOBJECT_H
#define MAPOBJECT_H

typedef float Mtx[3][4];

#include "game/types/Vec3f.h"

#include "game/types/ModelPath.h"

#include "game/types/ModelDef.h"

#include "game/types/ModelEntry.h"

#include "game/types/HSD_JObj.h"

#include "game/types/clNormal3D.h"

extern "C" {
void clNormal3D_SetScale(clNormal3D *, float, int, float, float, float);
HSD_JObj *Archive_GetRootJObj(clNormal3D *);
HSD_JObj *ResolveJointByName(void *, const char *);
void DebugPrintf(const char *fmt, ...);
void PSMTXRotRad(Mtx m, char axis, float rad);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
void Vec3_Subtract(const Vec3f *a, const Vec3f *b, Vec3f *out);
void Curve_QuadBezier(const Vec3f *p0, const Vec3f *p1, const Vec3f *p2, Vec3f *out, float t);
double atan2(double y, double x);
extern char lbl_806D8EA8[7];
extern char lbl_806D8EB0[5];
extern float g_modelCullScale;
void __assert(char *, int, char *);
void HSD_JObjReqAnimAll(HSD_JObj *, float);
void HSD_JObjAnimAll(HSD_JObj *);
void HSD_JObjDispAll(HSD_JObj *, int, int, int);
void HSD_JObjSetMtxDirtySub(HSD_JObj *);
void PSVECAdd(const Vec3f *, const Vec3f *, Vec3f *);
unsigned char Cull_SphereVisibleEx(Vec3f *pos, Vec3f *view, float radius);
}

#include "game/types/clModelGroup.h"

#endif
