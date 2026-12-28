#ifndef GAME_DLIST_GEOMETRY_PRIVATE_H
#define GAME_DLIST_GEOMETRY_PRIVATE_H
#include "game/types/gx_data.h"
#include "sysdolphin/baselib/jobj.h"

typedef struct DListJObjMatrix { char pad[0x44]; float mtx[3][4]; } DListJObjMatrix;

#include "game/types/Vec.h"
#include "game/types/SpecialFaceSource.h"
#include "game/types/DListVtxDesc.h"
#include "game/types/VtxAttrEntry.h"
typedef VtxAttrEntry DListAttrEntry;
#include "game/types/DListPObj.h"

extern DListAttrEntry g_dlistVtxAttrs[22];
extern unsigned int g_dlistVtxSize;
extern void DList_SetupVtxLayout(VtxDesc *verts);
extern const char g_miyazakishareFileName[], g_dlistUnknownCommandMsg[];
extern void OSPanic(const char *, int, const char *, ...);
extern void __assert(const char *, int, const char *);
#include "game/types/mtx_fns.h"

static inline void ReadPosition__Faces(unsigned char *p, Vec *out) {
    int i;
    for (i = 0; i < 22; ++i) {
        if (!g_dlistVtxAttrs[i].desc || g_dlistVtxAttrs[i].desc->attr == 255) break;
        if (g_dlistVtxAttrs[i].desc->attr == 9) {
            DListVtxDesc *desc;
            unsigned int index;
            float *v;
            if (g_dlistVtxAttrs[i].desc->type == 3) index = GXDATA_U16(p + g_dlistVtxAttrs[i].offset);
            else index = *(unsigned char *)(p + g_dlistVtxAttrs[i].offset);
            desc = g_dlistVtxAttrs[i].desc;
            v = desc->array + index * (desc->stride / 4);
            out->x = GXDATA_F32(v); out->y = GXDATA_F32(v + 1); out->z = GXDATA_F32(v + 2);
            break;
        }
    }
}

static inline unsigned char MatrixDirty__Faces(HSD_JObj *jobj) {
    unsigned int flags;
    unsigned char dirty;
    if (!jobj) __assert("jobj.h", 0x25d, "jobj");
    flags = jobj->flags;
    dirty = 0;
    if (!(flags & 0x800000) && (flags & 0x40)) dirty = 1;
    return dirty;
}
static inline void SetupMatrix__Faces(HSD_JObj *jobj) {
    if (jobj) {
        if (MatrixDirty__Faces(jobj)) HSD_JObjSetupMatrixSub(jobj);
    }
}
static inline float (*GetMatrix(HSD_JObj *jobj))[4] {
    if (!jobj) __assert("jobj.h", 0x47c, "jobj");
    SetupMatrix__Faces(jobj);
    /* The canonical partial HSD_JObj header leaves the matrix opaque. */
    return ((DListJObjMatrix *)jobj)->mtx;
}


#endif
