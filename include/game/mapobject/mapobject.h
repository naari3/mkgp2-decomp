#ifndef MAPOBJECT_H
#define MAPOBJECT_H

#include "game/Debug.h"
#include "game/types/math_fns.h"

#include "sysdolphin/baselib/debug.h"
#include "game/miyazakishare/DListUtil.h"

#include "game/types/MtxTypes.h"

#include "game/types/Vec.h"

#include "game/types/ModelPath.h"

#include "game/types/ModelDef.h"

#include "game/types/ModelEntry.h"

#include "game/types/HSD_JObj.h"

#include "game/types/clNormal3D.h"

extern "C" {
#include "game/types/mtx_fns.h"
extern float g_modelCullScale;
void HSD_JObjReqAnimAll(HSD_JObj *, float);
void HSD_JObjAnimAll(HSD_JObj *);
void HSD_JObjDispAll(HSD_JObj *, float (*)[4], unsigned int, unsigned int);
void HSD_JObjSetMtxDirtySub(HSD_JObj *);
#include "game/Cull_SphereInFrustum.h"
}

#include "game/types/clModelGroup.h"

#endif
