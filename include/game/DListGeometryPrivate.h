#ifndef GAME_DLIST_GEOMETRY_PRIVATE_H
#define GAME_DLIST_GEOMETRY_PRIVATE_H
/* miyazakishare.cpp's face walk: reads a vertex's position (attribute 9,
 * GX_VA_POS) through the vertex layout. */
#include "game/types/gx_data.h"
#include "sysdolphin/baselib/jobj.h"

#include "game/types/Vec.h"
#include "game/types/SpecialFaceSource.h"
#include "game/types/DListVtxDesc.h"
#include "game/types/VtxAttrEntry.h"
#include "game/types/DListPObj.h"

#include "game/DListBoundsPrivate.h"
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

#endif
