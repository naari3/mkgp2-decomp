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
struct HSD_JObj *Object_GetRootJObj(struct clNormal3D *);
void JObjTree_TranslateAndMul(struct clNormal3D *object, float u, float v, struct HSD_JObj *jobj);
void JObj_Hide(struct clNormal3D *unused, struct HSD_JObj *jobj, unsigned int flags);
void JObj_SetRotationQuat(struct clNormal3D *model, float x, float y, float z);
void JObj_Show(struct clNormal3D *obj, struct HSD_JObj *jobj, unsigned int flags);
struct HSD_JObj *Object_GetFirstChildJObj(struct clNormal3D *o, struct HSD_JObj *target);
void ObjectTree_BlendOrCopy_Timed(struct clNormal3D *object, struct HSD_JObj *source, struct HSD_JObj *destination, float weight, struct HSD_JObj *blend);
int Object_BindMatrixSource(struct clNormal3D *self, float (*mtx)[4], struct HSD_JObj *jobj);
int Object_ClearAnimBinding(struct clNormal3D *self);
int Object_DriveAnimMatrix(struct clNormal3D *self);
int Object_GetJObjPositionVec(struct clNormal3D *object, Vec *position);
int Object_RenderJObjTree(struct clNormal3D *self, int mode);
void Object_SetColorAlphaOnly(struct clNormal3D *obj, float a, void *model);
void Object_SetColorRGBA(struct clNormal3D *obj, void *model, float r, float g, float b, float a);
int Object_StartAnim(struct clNormal3D *obj, float frame, float speed, float endFrame);
void Object_SetJObjPositionVec(struct clNormal3D *object, const Vec *position);
void Object_SetJObjPositionXYZ(struct clNormal3D *, float, float, float);
void Object_SetJObjRotationX(struct clNormal3D *obj, float v);
void Object_SetJObjRotationY(struct clNormal3D *, float);
void Object_SetJObjRotationZ(struct clNormal3D *, float);
void Object_SetJObjScaleXYZ(struct clNormal3D *, float, float, float);
struct HSD_JObj *ResolveJointByName(struct clNormal3D *, const char *);
int clNormal3D_Exec(struct clNormal3D *self);
int clNormal3D_SetAnimLoop(struct clNormal3D *self, float frame, struct clNormal3D *source, float speed, float loopFrame, float endFrame);
void JObj_SetScale(void *object, struct HSD_JObj *jobj, float x, float y, float z);
#ifdef __cplusplus
}
#endif

#endif /* GAME_CLNORMAL3D_H */
