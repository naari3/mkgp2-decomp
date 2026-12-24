#ifndef OBJECT_CHAIN_RENDER_PRIVATE_H
#define OBJECT_CHAIN_RENDER_PRIVATE_H
#include "sysdolphin/baselib/jobj.h"
typedef float ChainMtx[3][4];
#include "game/types/Vec.h"
typedef struct ChainCamera { char pad[0x74]; ChainMtx view; Vec eye; } ChainCamera;
extern void __assert(const char *, int, const char *);
extern void HSD_JObjSetupMatrixSub(HSD_JObj *);
extern int JObj_NeedsEval(HSD_JObj *);
extern void JObj_EvalIfDirty(HSD_JObj *);
extern void *JObj_EvalIfDirtyAndGetMtxPtr(HSD_JObj *);
extern void PSMTXMultVec(ChainMtx, Vec *, Vec *);
extern void Object_BindMatrixSource(void *, ChainMtx, int);
extern void Object_DriveAnimMatrix(struct clNormal3D *);
extern int Object_RenderJObjTree(struct clNormal3D *, int);
extern HSD_JObj *Object_GetFirstChildJObj(struct clNormal3D *, HSD_JObj *);
#endif
