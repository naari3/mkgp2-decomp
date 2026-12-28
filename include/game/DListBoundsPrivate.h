#ifndef GAME_DLIST_BOUNDS_PRIVATE_H
#define GAME_DLIST_BOUNDS_PRIVATE_H
#include "game/types/gx_data.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/dobj.h"
#include "game/types/Vec.h"
#include "game/types/MtxTypes.h"
#include "game/types/VtxDesc.h"
#include "game/types/VtxAttrEntry.h"
#include "game/types/HSD_PObj.h"
extern VtxAttrEntry g_dlistVtxAttrs[22];
extern unsigned int g_dlistVtxSize;
extern void DList_SetupVtxLayout(VtxDesc *verts);
extern const char g_miyazakishareFileName[], g_dlistUnknownCommandMsg[];
extern void OSPanic(const char *, int, const char *, ...);
extern void __assert(const char *, int, const char *);
#include "game/types/mtx_fns.h"

static inline unsigned char MatrixDirty__Bounds(HSD_JObj *j) {
    unsigned char dirty;
    if (!j) __assert("jobj.h",0x25d,"jobj");
    dirty=0;
    if (!(j->flags & JOBJ_USER_DEFINED_MTX) && (j->flags & JOBJ_MTX_DIRTY)) dirty=1;
    return dirty;
}
static inline void SetupMatrix__Bounds(HSD_JObj *j) {
    if (!j) __assert("jobj.h",0x47c,"jobj");
    if (j && MatrixDirty__Bounds(j)) HSD_JObjSetupMatrixSub(j);
}
static inline void Extend__Bounds(Vec *lo, Vec *hi, Vec *v) {
    if (0.0f==lo->x && 0.0f==lo->y && 0.0f==lo->z &&
        0.0f==hi->x && 0.0f==hi->y && 0.0f==hi->z) {
        lo->x=v->x; lo->y=v->y; lo->z=v->z;
        hi->x=v->x; hi->y=v->y; hi->z=v->z;
    } else {
        if (v->x<lo->x) lo->x=v->x;
        if (v->y<lo->y) lo->y=v->y;
        if (v->z<lo->z) lo->z=v->z;
        if (v->x>hi->x) hi->x=v->x;
        if (v->y>hi->y) hi->y=v->y;
        if (v->z>hi->z) hi->z=v->z;
    }
}
#endif
