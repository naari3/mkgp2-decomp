#ifndef GAME_DLISTUTIL_EXTRACT_PRIVATE_H
#define GAME_DLISTUTIL_EXTRACT_PRIVATE_H

#include "game/types/gx_data.h"
#include "game/types/mtx_fns.h"
#include "game/types/VtxAttrEntry.h"
#include "game/types/DListPObj.h"
#include "game/types/DListQuad.h"
#include "game/types/DListQuadInfo.h"
#include "game/DListBoundsPrivate.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/JObjInline.h"

#include <sysdolphin/baselib/jobj.h>

/* dolphin/mtx.h pulls in libc headers unavailable to this game flag recipe. */
#include "game/types/Vec.h"
typedef Vec Vec;

/* Private views of the display-list descriptors used by these extractors. */
#include "game/types/DListVtxDesc.h"

/* The size of the display list command at p, 0 for a primitive (whose
 * vertices follow its 3-byte header). An unknown command stops the game. */
static inline unsigned int DListCmdSize(unsigned char *p) {
    switch (*p) {
    case 0: return 1;
    case 0x61: return 5;
    case 8: return 6;
    case 0x10: return ((unsigned int)(GXDATA_U16(p + 1) + 1) * 32 + 40) / 8;
    case 0x20: return 5;
    case 0x28: return 5;
    case 0x30: return 5;
    case 0x38: return 5;
    }
    switch (*p & 0xf8) {
    case 0x80: case 0x90: case 0x98: case 0xa0:
    case 0xa8: case 0xb0: case 0xb8: return 0;
    }
    OSPanic(g_miyazakishareFileName, 0x103, g_dlistUnknownCommandMsg);
    return 0;
}

/* The position (GX_VA_POS) of the vertex at p, from its index into the
 * position array. 0 when the layout has none. */
static inline unsigned char DListGetPosition(unsigned char *p, Vec *out) {
    int i;
    for (i = 0; i < 22; ++i) {
        if (!g_dlistVtxAttrs[i].desc || g_dlistVtxAttrs[i].desc->attr == 0xff) {
            break;
        }
        if (g_dlistVtxAttrs[i].desc->attr == 9) {
            DListVtxDesc *desc;
            unsigned int index;
            float *src;
            if (g_dlistVtxAttrs[i].desc->type == 3) {
                index = GXDATA_U16(p + g_dlistVtxAttrs[i].offset);
            } else {
                index = p[g_dlistVtxAttrs[i].offset];
            }
            desc = g_dlistVtxAttrs[i].desc;
            src = desc->array;
            src += index * (desc->stride / 4);
            out->x = GXDATA_F32(src);
            out->y = GXDATA_F32(src + 1);
            out->z = GXDATA_F32(src + 2);
            return 1;
        }
    }
    return 0;
}

static inline MtxPtr DListGetMatrix(HSD_JObj *jobj) {
    return HSD_JObjGetMtxPtr(jobj);
}

#endif
