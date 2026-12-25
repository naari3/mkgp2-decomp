#ifndef MAPOBJECT_H
#define MAPOBJECT_H

#include "game/miyazakishare/DListUtil.h"

typedef float Mtx[3][4];

#include "game/types/Vec3f.h"

#include "game/types/ModelPath.h"

#include "game/types/ModelDef.h"

#include "game/types/ModelEntry.h"

#include "game/types/HSD_JObj.h"

#include "game/types/clNormal3D.h"

extern "C" {
int clNormal3D_SetAnimLoop(struct clNormal3D *self, float frame, struct clNormal3D *source, float speed, float loopFrame, float endFrame);
HSD_JObj *Archive_GetRootJObj(clNormal3D *);
HSD_JObj *ResolveJointByName(struct clNormal3D *, const char *);
void DebugPrintf(const char *fmt, ...);
#include "game/types/mtx_fns.h"
double atan2(double y, double x);
extern float g_modelCullScale;
void __assert(char *, int, char *);
void HSD_JObjReqAnimAll(HSD_JObj *, float);
void HSD_JObjAnimAll(HSD_JObj *);
void HSD_JObjDispAll(HSD_JObj *, float (*)[4], unsigned int, unsigned int);
void HSD_JObjSetMtxDirtySub(HSD_JObj *);
#include "game/Cull_SphereInFrustum.h"
}

#include "game/types/clModelGroup.h"

#endif
