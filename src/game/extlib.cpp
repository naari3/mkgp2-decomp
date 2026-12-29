/*
 * extlib.cpp (the original name, from the __assert in
 * GXChannel_PushChannelColors): game-side copies of sysdolphin helpers
 * (HSD_TExpSetReg) and the GXChannel object, 0x8007D11C..0x8007DC08.
 */
#include "game/extlib.h"
#include "game/types/GXChannel.h"

#include "game/types/HSD_PObj.h"
#include "game/types/HSD_MObj.h"
#include "sysdolphin/baselib/dobj.h"
#include "game/types/HSD_JObj.h"
#include "game/types/HSD_CObj.h"
#include "sysdolphin/baselib/cobj.h"

/* For GXChannel, which binds an HSD JObj/DObj pair (with its MObj and first
 * PObj) as the current GX render state. The HSD objects are the shared
 * game/types views of the sysdolphin baselib ones; GX types are the SDK's. */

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

/* JOBJ_* flags: game/types/HSD_JObj.h */


#define POBJ_CULLFRONT (1 << 14)
#define POBJ_CULLBACK (1 << 15)

extern "C" {
void HSD_JObjSetCurrent(HSD_JObj *jobj);
void HSD_MObjSetCurrent(HSD_MObj *mobj);
void HSD_MObjSetup(HSD_MObj *mobj, u32 renderMode);
void HSD_StateSetCullMode(GXCullMode mode);
}
#include <dolphin/mtx.h>
#include "sysdolphin/baselib/displayfunc.h"
#include "sysdolphin/baselib/lobj.h"
#include <dolphin/gx/GXStruct.h>
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/state.h"
#include "game/DObjNav.h"
extern "C" {
/* Heap the texture palettes are loaded into (texPalette.cpp is its only
 * user), -1 = the current heap. Defined here: it lies in .sdata right behind
 * the unit in front of this file and ahead of every later unit's. */
int g_texPaletteHeap = -1;

enum PObjSetupFlag {
    SETUP_NONE = 0,
    SETUP_NORMAL = 1 << 0,
    SETUP_REFLECTION = 1 << 1,
    SETUP_HIGHLIGHT = 1 << 2,
    SETUP_NORMAL_PROJECTION = SETUP_REFLECTION | SETUP_HIGHLIGHT
};

#define TEX_COORD_REFLECTION 1
#define TEX_COORD_HILIGHT 2

/* 1 (SETUP_NORMAL), read from memory: texconfig.cpp defines it. */
extern const int g_lightingSetupFlags;

extern void *_HSD_TObjGetCurrentByType(struct HSD_TObj *tobj, u32 mapping); /* tobj.c; no header declares it */
struct HSD_TECnst;
/* Defined below. */
void GXChannel_PushChannelColors(HSD_TECnst *clist);

/* A TEV constant, as sysdolphin texp.h has it. `type` is HSD_TE_CNST, `comp`
 * says which components it sets and `ctype` how `val` is stored. */
enum { HSD_TE_CNST = 4 };
enum { HSD_TE_RGB = 1 };
enum HSD_TECnstType { HSD_TE_U8, HSD_TE_U16, HSD_TE_U32, HSD_TE_F32, HSD_TE_F64 };
struct HSD_TECnst {
    int type;         /* 0x00 */
    HSD_TECnst *next; /* 0x04 */
    void *val;        /* 0x08 */
    u8 comp;          /* 0x0C */
    u8 ctype;         /* 0x0D */
    u8 reg;           /* 0x0E */
    u8 idx;           /* 0x0F */
};

/* dolphin/gx/GXTev.h clashes with this unit's own u32 */
GXTevKColorID g_tevKColorIds[4] = { GX_KCOLOR0, GX_KCOLOR1, GX_KCOLOR2, GX_KCOLOR3 };

static const GXTevRegID kTevColorRegs[3] = { GX_TEVREG0, GX_TEVREG1, GX_TEVREG2 };
}

extern "C" void HSD_ClearVtxDesc(); /* pobj.c; no header declares it */

static void SetupArrayDesc(HSD_VtxDescList *list);
static void SetupVtxDesc(HSD_PObj *pobj);

/* The constructor.
 *
 * Stores the JObj, DObj and MObj setup argument, clears the bound state and,
 * when `bind` is 1, binds the channel right away (Bind is inlined by the
 * compiler). Returns the channel.
 */
GXChannel::GXChannel(HSD_JObj *jobj, HSD_DObj *dobj, unsigned int renderMode, unsigned char bind) {
    this->jobj = jobj;
    this->dobj = dobj;
    this->renderMode = renderMode;
    bound = 0;
    viewMtx = 0;
    if (bind == 1) {
        Bind();
    }
}

/* GXChannel's destructor: unbinds the channel if it is still bound (the
 * deleting form frees with operator delete). */
GXChannel::~GXChannel() {
    Unbind();
}

/* Make a GX channel current.
 *
 * Selects the channel's HSD JObj/DObj/MObj, sets up the material, loads the
 * vertex arrays and descriptors of the DObj's first PObj (the HSD pobj.c
 * setupArrayDesc/setupVtxDesc loops without the "previous list" cache) and
 * applies its cull mode. Returns 0 when the channel is already bound.
 */
int GXChannel::Bind() {
    if (bound == 1) {
        return 0;
    }

    viewMtx = HSD_CObjGetCurrent()->view_mtx;
    HSD_JObjSetCurrent(jobj);
    HSD_DObjSetCurrent(dobj);
    HSD_MObjSetCurrent(dobj->mobj);
    HSD_MObjSetup(dobj->mobj, renderMode);

    SetupArrayDesc((HSD_VtxDescList *)dobj->pobj->verts);
    SetupVtxDesc(dobj->pobj);

    switch (dobj->pobj->flags & (POBJ_CULLFRONT | POBJ_CULLBACK)) {
    case 0:
        HSD_StateSetCullMode(GX_CULL_NONE);
        break;
    case POBJ_CULLFRONT:
        HSD_StateSetCullMode(GX_CULL_FRONT);
        break;
    case POBJ_CULLBACK:
        HSD_StateSetCullMode(GX_CULL_BACK);
        break;
    case POBJ_CULLFRONT | POBJ_CULLBACK:
        break;
    }

    bound = 1;
    return 1;
}

/* ASSUMED function boundaries: the two loops are sysdolphin pobj.c's
 * setupArrayDesc and setupVtxDesc. With them as functions of their own Bind
 * has 30 statements or fewer, so the compiler inlines it into the
 * constructor by itself (with the loops written out it has 33 and the
 * constructor needed a hand copy). */static void SetupVtxDesc(HSD_PObj *pobj) {
    GXClearVtxDesc();
    for (HSD_VtxDescList *desc = (HSD_VtxDescList *)pobj->verts; desc->attr != GX_VA_NULL; desc++) {
        GXSetVtxDesc(desc->attr, desc->attr_type);
        switch (desc->attr) {
        case GX_VA_PNMTXIDX:
        case GX_VA_TEX0MTXIDX:
        case GX_VA_TEX1MTXIDX:
        case GX_VA_TEX2MTXIDX:
        case GX_VA_TEX3MTXIDX:
        case GX_VA_TEX4MTXIDX:
        case GX_VA_TEX5MTXIDX:
        case GX_VA_TEX6MTXIDX:
        case GX_VA_TEX7MTXIDX:
            break;
        default:
            GXSetVtxAttrFmt(GX_VTXFMT0, desc->attr, desc->comp_cnt, desc->comp_type, desc->frac);
        }
    }
}

static void SetupArrayDesc(HSD_VtxDescList *list) {
    for (HSD_VtxDescList *desc = list; desc->attr != GX_VA_NULL; desc++) {
        if (desc->attr_type != GX_DIRECT) {
            GXSetArray(desc->attr, desc->vertex, desc->stride);
        }
    }
}

/* Unbind a GX channel: let the bound object restore its state, then clear
 * the current HSD MObj/DObj, vertex descriptors and render state. */
int GXChannel::Unbind() {
    if (bound == 1) {
        HSD_MObj *mobj = dobj->mobj;
        mobj->class_info->unset(mobj, renderMode);
        HSD_MObjSetCurrent(0);
        HSD_DObjSetCurrent(0);
        HSD_ClearVtxDesc();
        HSD_StateInvalidate(HSD_STATE_ALL);
        bound = 0;
    }
    return 1;
}

/* The game's copy of sysdolphin's
 * HSD_TExpSetReg (texp.c), built in extlib.cpp. Collects the constant
 * colour registers of a TEV constant list and pushes the changed ones with
 * GXSetTevKColor / GXSetTevColor.
 *
 * Matching notes: the one-component clamps are written
 * `val = (clamp) & 0xFF` with an int `val` (the target clamps into a temp,
 * then clrlwi into val). The TU owns its .rodata (string
 * pool at 0x80311C68, -rostr).
 */
void GXChannel_PushChannelColors(HSD_TECnst *clist) {
    int i;
    GXColor reg[8];

    u32 changed = 0;
    while (clist != 0) {
        HSD_ASSERT(872, clist->type == HSD_TE_CNST);
        if (clist->reg < 8) {
            changed |= 1 << clist->reg;
            if (clist->comp == HSD_TE_RGB) {
                switch (clist->ctype) {
                case HSD_TE_U8: {
                    GXColor col = *(GXColor *)clist->val;
                    col.a = reg[clist->reg].a;
                    reg[clist->reg] = col;
                    break;
                }
                case HSD_TE_U32: {
                    u32 *ptr = (u32 *)clist->val;
                    reg[clist->reg].r = ptr[0] < 0x100 ? ptr[0] : 0xFF;
                    reg[clist->reg].g = ptr[1] < 0x100 ? ptr[1] : 0xFF;
                    reg[clist->reg].b = ptr[2] < 0x100 ? ptr[2] : 0xFF;
                    break;
                }
                default: {
                    int r;
                    int g;
                    int b;
                    switch (clist->ctype) {
                    case HSD_TE_U16: {
                        u16 *ptr = (u16 *)clist->val;
                        r = ptr[0];
                        g = ptr[1];
                        b = ptr[2];
                        break;
                    }
                    case HSD_TE_F32: {
                        float *ptr = (float *)clist->val;
                        r = 255.0f * ptr[0];
                        g = 255.0f * ptr[1];
                        b = 255.0f * ptr[2];
                        break;
                    }
                    default: {
                        double *ptr = (double *)clist->val;
                        r = 255.0 * ptr[0];
                        g = 255.0 * ptr[1];
                        b = 255.0 * ptr[2];
                        break;
                    }
                    }
                    reg[clist->reg].r = r > 0xFF ? 0xFF : r < 0 ? 0 : r;
                    reg[clist->reg].g = g > 0xFF ? 0xFF : g < 0 ? 0 : g;
                    reg[clist->reg].b = b > 0xFF ? 0xFF : b < 0 ? 0 : b;
                }
                }
            } else {
                int x;
                int val;
                switch (clist->ctype) {
                case HSD_TE_U8:
                    x = *(u8 *)clist->val;
                    val = x;
                    break;
                case HSD_TE_U16:
                    x = *(u16 *)clist->val;
                    val = (x > 0xFF ? 0xFF : x < 0 ? 0 : x) & 0xFF;
                    break;
                case HSD_TE_U32:
                    x = *(u32 *)clist->val;
                    val = (x > 0xFF ? 0xFF : x < 0 ? 0 : x) & 0xFF;
                    break;
                case HSD_TE_F32:
                    x = 255.0f * *(float *)clist->val;
                    val = (x > 0xFF ? 0xFF : x < 0 ? 0 : x) & 0xFF;
                    break;
                default:
                    x = 255.0 * *(double *)clist->val;
                    val = (x > 0xFF ? 0xFF : x < 0 ? 0 : x) & 0xFF;
                    break;
                }
                if (clist->reg < 4) {
                    switch (clist->idx) {
                    case 0:
                        reg[clist->reg].r = val;
                        break;
                    case 1:
                        reg[clist->reg].g = val;
                        break;
                    case 2:
                        reg[clist->reg].b = val;
                        break;
                    default:
                        reg[clist->reg].a = val;
                        break;
                    }
                } else if (clist->idx == 3) {
                    reg[clist->reg].a = val;
                } else {
                    reg[clist->reg].r = val;
                    reg[clist->reg].g = val;
                    reg[clist->reg].b = val;
                }
            }
        }
        clist = clist->next;
    }
    if (changed != 0) {
        GXPixModeSync();
        for (i = 0; i < 4; i++) {
            if (changed & (1 << i)) {
                GXSetTevKColor(g_tevKColorIds[i], reg[i]);
            }
        }
        for (i = 4; i < 7; i++) {
            if (changed & (1 << i)) {
                GXSetTevColor(kTevColorRegs[i - 4], reg[i]);
            }
        }
        HSD_StateInvalidate(HSD_STATE_TEV_REGISTER);
        GXPixModeSync();
    }
}

/* Draw a bound GX channel with a
 * new model matrix.
 *
 * Copies `mtx` into the channel's JObj, builds the position matrix against
 * the current camera view, loads position/normal(/texture) matrices the way
 * HSD pobj.c SetupRigidModelMtx does, pushes the material channel colours
 * and calls the display lists of every PObj of every DObj in the chain.
 * Returns 0 if the channel is not bound (no value otherwise).
 */
int GXChannel::PushTransform(Mtx mtx) {
    HSD_JObj *jobj;
    Mtx pmtx;
    Mtx n;

    if (!bound) {
        return 0;
    }

    PSMTXCopy(mtx, this->jobj->mtx);
    HSD_JObjMakePositionMtx(this->jobj, viewMtx, pmtx);
    jobj = this->jobj;
    if (jobj->flags & JOBJ_SPECULAR) {
        HSD_LObjSetupSpecularInit(pmtx);
    }

    GXSetCurrentMtx(GX_PNMTX0);
    GXLoadPosMtxImm(pmtx, GX_PNMTX0);

    PObjSetupFlag flags = SETUP_NONE;
    if (jobj->flags & JOBJ_LIGHTING) {
        flags = (PObjSetupFlag)g_lightingSetupFlags;
    }
    if (_HSD_TObjGetCurrentByType(0, TEX_COORD_REFLECTION)) {
        flags = (PObjSetupFlag)(flags | SETUP_NORMAL | SETUP_REFLECTION);
    }
    if (_HSD_TObjGetCurrentByType(0, TEX_COORD_HILIGHT)) {
        flags = (PObjSetupFlag)(flags | SETUP_NORMAL | SETUP_HIGHLIGHT);
    }

    if (flags & SETUP_NORMAL) {
        if (!PSMTXInvXpose(pmtx, n)) {
            PSMTXCopy(pmtx, n);
        }
        if (jobj->flags & JOBJ_LIGHTING) {
            GXLoadNrmMtxImm(n, GX_PNMTX0);
        }
        if (flags & SETUP_NORMAL_PROJECTION) {
            GXLoadTexMtxImm(n, GX_TEXMTX0, GX_MTX3x4);
        }
    }

    GXChannel_PushChannelColors((HSD_TECnst *)this->dobj->mobj->texp);

    for (HSD_DObj *dobj = this->dobj; dobj != 0; dobj = HSD_DObjGetNext(dobj)) {
        for (HSD_PObj *pobj = dobj->pobj; pobj != 0; pobj = pobj->next) {
            GXCallDisplayList(pobj->display, pobj->n_display << 5);
        }
    }
}
