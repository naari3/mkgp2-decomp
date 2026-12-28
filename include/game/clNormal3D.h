#ifndef GAME_CLNORMAL3D_H
#define GAME_CLNORMAL3D_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct HSD_JObj;
struct clNormal3D;
#ifndef _DOLPHIN_MTX_H_
#include "game/types/Vec.h"
#endif

#ifdef __cplusplus
#include "game/types/clNormal3D.h"
extern "C" {
#endif
void Object_DtorWithGXSync(void *, int);
/* Methods of clNormal3D (C++ calls the members), by the C names their symbols
 * keep: the C units call these. */
struct HSD_JObj *Object_GetFirstChildJObj(struct clNormal3D *o, struct HSD_JObj *target);
void ObjectTree_BlendOrCopy_Timed(struct clNormal3D *object, struct HSD_JObj *source, struct HSD_JObj *destination, float weight, struct HSD_JObj *blend);
void Object_SetJObjPositionVec(struct clNormal3D *object, const Vec *position);
void Object_SetJObjRotationX(struct clNormal3D *obj, float v);
void Object_SetJObjRotationZ(struct clNormal3D *, float);
struct HSD_JObj *ResolveJointByName(struct clNormal3D *, const char *);
void JObj_SetScale(void *object, struct HSD_JObj *jobj, float x, float y, float z);
#ifdef __cplusplus
}
#endif

#endif /* GAME_CLNORMAL3D_H */
