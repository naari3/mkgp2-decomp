#ifndef MAPOBJECT_H
#define MAPOBJECT_H

#include "game/Debug.h"
#include "game/JObjInline.h"
#include "game/types/math_fns.h"
#include "game/miyazakishare/DListUtil.h"
#include <dolphin/mtx.h>
#include "game/types/ModelPath.h"
#include "game/types/HSD_JObj.h"
#include "game/clNormal3D.h"
#include "game/Cull_SphereInFrustum.h"
#include "game/types/clModelGroup.h"

extern float g_modelCullScale;
extern "C" void HSD_JObjReqAnimAll(HSD_JObj *, float);
extern "C" void HSD_JObjAnimAll(HSD_JObj *);
extern "C" void HSD_JObjDispAll(HSD_JObj *, float (*)[4], unsigned int, unsigned int);

#endif
