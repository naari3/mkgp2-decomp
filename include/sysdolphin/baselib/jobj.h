#ifndef SYSDOLPHIN_BASELIB_JOBJ_H
#define SYSDOLPHIN_BASELIB_JOBJ_H

typedef struct HSD_AObj HSD_AObj;
typedef struct HSD_DObj HSD_DObj;
typedef struct HSD_RObj HSD_RObj;

#include "game/types/HSD_JObj.h"

/* JOBJ_* flags: game/types/HSD_JObj.h */

#ifdef __cplusplus
extern "C" {
#endif

extern void HSD_AObjReqAnim(HSD_AObj* aobj, float frame);
extern void HSD_DObjReqAnimAllByFlags(HSD_DObj* dobj, float frame, unsigned int flags);
extern void HSD_RObjReqAnimAllByFlags(HSD_RObj* robj, float frame, unsigned int flags);

void HSD_JObjReqAnimByFlags(HSD_JObj* jobj, unsigned int flags, float frame);

/* The rest of jobj.c that game units call (src/sysdolphin/baselib/jobj.c;
 * u32 written as unsigned int, Mtx as float (*)[4]). */
struct HSD_AnimJoint;
struct HSD_MatAnimJoint;
struct HSD_ShapeAnimJoint;
struct HSD_Joint;
void HSD_JObjAddAnimAll(HSD_JObj* jobj, struct HSD_AnimJoint* ajoint, struct HSD_MatAnimJoint* matjoint, struct HSD_ShapeAnimJoint* sjoint);
void HSD_JObjCheckDepend(HSD_JObj* jobj);
void HSD_JObjCheckDependAll(HSD_JObj* jobj);
void HSD_JObjAddDObj(HSD_JObj* jobj, HSD_DObj* dobj);
HSD_JObj* HSD_JObjAlloc(void);
void HSD_JObjClearFlags(HSD_JObj* jobj, unsigned int mask);
void HSD_JObjClearFlagsAll(HSD_JObj* jobj, unsigned int flags);
void HSD_JObjDispAll(HSD_JObj* jobj, float (*vmtx)[4], unsigned int flags, unsigned int rendermode);
HSD_DObj* HSD_JObjGetDObj(HSD_JObj* jobj);
unsigned int HSD_JObjGetFlags(HSD_JObj* jobj);
HSD_JObj* HSD_JObjLoadJoint(struct HSD_Joint* joint);
void HSD_JObjSetFlags(HSD_JObj* jobj, unsigned int flags);
void HSD_JObjSetFlagsAll(HSD_JObj* jobj, unsigned int flags);
void HSD_JObjSetMtxDirtySub(HSD_JObj* jobj);
void HSD_JObjSetupMatrixSub(HSD_JObj* jobj);
void HSD_JObjUnref(HSD_JObj* jobj);

#ifdef __cplusplus
}
#endif

#endif
