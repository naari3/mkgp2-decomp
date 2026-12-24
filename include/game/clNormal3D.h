#ifndef GAME_CLNORMAL3D_H
#define GAME_CLNORMAL3D_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct HSD_JObj;
struct clNormal3D;

#ifdef __cplusplus
extern "C" {
#endif

struct HSD_JObj *Archive_GetRootJObj(struct clNormal3D *);
void JObjTree_TranslateAndMul(void *object, float u, float v, struct HSD_JObj *jobj);
void JObj_Hide(struct clNormal3D *obj, struct HSD_JObj *jobj, unsigned int flags);
void JObj_SetRotationQuat(struct clNormal3D *model, float x, float y, float z);
void JObj_Show(struct clNormal3D *obj, struct HSD_JObj *jobj, unsigned int flags);
struct HSD_JObj *Object_GetFirstChildJObj(struct clNormal3D *o, struct HSD_JObj *target);
void ObjectTree_BlendOrCopy_Timed(struct clNormal3D *object, struct HSD_JObj *source, struct HSD_JObj *destination, float weight, struct HSD_JObj *blend);
void Object_BindMatrixSource(void *obj, float m[3][4], int flag);
void Object_ClearAnimBinding(struct clNormal3D *);
void Object_DriveAnimMatrix(void *obj);
void Object_DtorWithGXSync(void *, int);
void Object_GetJObjPositionVec(void *obj, void *pos);
int Object_RenderJObjTree(void *, int);
void Object_SetColorAlphaOnly(struct clNormal3D *, float, int);
void Object_SetColorRGBA(void *obj, int, float r, float g, float b, float a);
void Object_StartAnim(struct clNormal3D *, float, float, float);
void Object_SetJObjPositionVec(struct clNormal3D *obj, void *pos);
void Object_SetJObjPositionXYZ(void *, float, float, float);
void Object_SetJObjRotationX(struct clNormal3D *obj, float v);
void Object_SetJObjRotationY(struct clNormal3D *, float);
void Object_SetJObjRotationZ(struct clNormal3D *, float);
void Object_SetJObjScaleXYZ(void *, float, float, float);
struct HSD_JObj *ResolveJointByName(struct clNormal3D *, const char *);
void clNormal3D_Exec(void *);
void clNormal3D_SetAnimLoop(struct clNormal3D *, float, int, float, float, float);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLNORMAL3D_H */
