#ifndef GAME_GXCHANNEL_PRIVATE_H
#define GAME_GXCHANNEL_PRIVATE_H

/* GX channel: binds an HSD JObj/DObj pair (with its MObj and first PObj)
 * as the current GX render state.  Used by extlib.cpp
 * (0x8007D11C..0x8007DC08).  The HSD objects are the shared game/types
 * views of the sysdolphin baselib ones; GX types are the SDK's. */

#include <dolphin/gx.h>
#include <dolphin/mtx.h>

/* game/types/VtxDesc.h (HSD_PObj::verts) with the SDK's enum types, for the
 * GX calls. */
typedef struct HSD_VtxDescList {
    GXAttr attr;          /* 0x00 */
    GXAttrType attr_type; /* 0x04 */
    GXCompCnt comp_cnt;   /* 0x08 */
    GXCompType comp_type; /* 0x0C */
    u8 frac;              /* 0x10 */
    u16 stride;           /* 0x12 */
    void *vertex;         /* 0x14 */
} HSD_VtxDescList;

#include "game/types/HSD_PObj.h"

#include "game/types/HSD_MObj.h"

#include "sysdolphin/baselib/dobj.h"

#include "game/types/HSD_JObj.h"

#include "game/types/HSD_CObj.h"

/* JOBJ_* flags: game/types/HSD_JObj.h */


/* The channel object itself: class GXChannel, game/types/GXChannel.h. */

#define POBJ_CULLFRONT (1 << 14)
#define POBJ_CULLBACK (1 << 15)

#include "sysdolphin/baselib/cobj.h"
extern "C" {
void HSD_JObjSetCurrent(HSD_JObj *jobj);
void HSD_DObjSetCurrent(HSD_DObj *dobj);
void HSD_MObjSetCurrent(HSD_MObj *mobj);
void HSD_MObjSetup(HSD_MObj *mobj, u32 renderMode);
void HSD_StateSetCullMode(GXCullMode mode);
}


#endif
