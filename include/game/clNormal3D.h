#ifndef GAME_CLNORMAL3D_H
#define GAME_CLNORMAL3D_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct HSD_JObj;
struct Vec3;
struct Vec3f;

#ifdef __cplusplus
extern "C" {
#endif

struct HSD_JObj *Archive_GetRootJObj(void *);
void JObjTree_TranslateAndMul(void *object, float u, float v, int joint);
void JObj_Hide(clNormal3D *, struct HSD_JObj *, int);
void JObj_SetRotationQuat(void *model, float x, float y, float z);
void JObj_Show(void *character, void *joint, unsigned int flags);
struct HSD_JObj *LinkedNode_GetField10_OrFallback(void *o, struct HSD_JObj *target);
void ObjectTree_BlendOrCopy_Timed(void *obj, void *a, void *b, float t, int);
void Object_BindMatrixSource(void *obj, float m[3][4], int flag);
void Object_ClearAnimBinding(void *);
void Object_DriveAnimAndSkin(void *, float, float, void *);
void Object_DriveAnimMatrix(void *obj);
void Object_DtorWithGXSync(void *, int);
float Object_GetField8(void *);
float *Object_GetJObjLocalMatrix(void *object);
void Object_GetJObjPositionVec(void *, struct Vec3 *);
void Object_JObjUpdate_870(void *o, int flags);
void Object_JObjUpdate_be4(void *model, int flags);
void Object_RenderJObjEx(void *, struct HSD_JObj *, int);
void Object_RenderJObjTree(void *, int);
void Object_SetAnimBinding(void *obj, void *anim, int);
void Object_SetColorAlphaOnly(clNormal3D *, float, int);
void Object_SetColorRGBA(void *obj, int, float r, float g, float b, float a);
void Object_SetField8_10_14(void *, float, float, float);
void Object_SetField8_AndDirty(clNormal3D *, float);
void Object_SetJObjField40(clNormal3D *, float);
void Object_SetJObjPositionVec(void *, struct Vec3f *);
void Object_SetJObjPositionX(clNormal3D *, float);
void Object_SetJObjPositionXYZ(void *, float, float, float);
void Object_SetJObjPositionY(clNormal3D *, float);
void Object_SetJObjRotationX(void *obj, float v);
void Object_SetJObjRotationY(void *, float);
void Object_SetJObjRotationZ(void *, float);
void Object_SetJObjScaleXYZ(void *, float, float, float);
struct HSD_JObj *ResolveJointByName(clNormal3D *, const char *);
void clNormal3D_Exec(void *);
void clNormal3D_SetFlags(void *o, unsigned int flags, int arg);
void clNormal3D_SetScale(clNormal3D *, float, int, float, float, float);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLNORMAL3D_H */
