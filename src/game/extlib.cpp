/*
 * extlib.cpp (the original name, from the __assert in
 * GXChannel_PushChannelColors): game-side copies of sysdolphin helpers
 * (HSD_TExpSetReg) and the GXChannel object, 0x8007D11C..0x8007DC08.
 */
#include "game/types/GXChannel.h"

extern "C" {

/* Heap the texture palettes are loaded into (texPalette.cpp is its only
 * user), -1 = the current heap. Defined here: it lies in .sdata right behind
 * the unit in front of this file and ahead of every later unit's. */
int g_texPaletteHeap = -1;

/* ==== was GXChannel_PushTransform.c ==== */
/* GXChannel::PushTransform @ 0x8007D11C: draw a bound GX channel with a
 * new model matrix.
 *
 * Copies `mtx` into the channel's JObj, builds the position matrix against
 * the current camera view, loads position/normal(/texture) matrices the way
 * HSD pobj.c SetupRigidModelMtx does, pushes the material channel colours
 * and calls the display lists of every PObj of every DObj in the chain.
 * Returns 0 if the channel is not bound (no value otherwise).
 */
#include "game/GXChannelPrivate.h"

typedef enum PObjSetupFlag {
    SETUP_NONE = 0,
    SETUP_NORMAL = 1 << 0,
    SETUP_REFLECTION = 1 << 1,
    SETUP_HIGHLIGHT = 1 << 2,
    SETUP_NORMAL_PROJECTION = SETUP_REFLECTION | SETUP_HIGHLIGHT
} PObjSetupFlag;

#define TEX_COORD_REFLECTION 1
#define TEX_COORD_HILIGHT 2
#define GX_PNMTX0 0
#define GX_TEXMTX0 30
#define GX_MTX3x4 0

/* 1 (SETUP_NORMAL), read from memory: texconfig.cpp defines it. */
extern const PObjSetupFlag g_lightingSetupFlags;

#include "game/types/mtx_fns.h"
extern u32 PSMTXInvXpose(Mtx src, Mtx dst);
extern void HSD_JObjMakePositionMtx(HSD_JObj *jobj, MtxPtr vmtx, Mtx pmtx); /* sysdolphin/baselib/displayfunc.h with the definition's declaration did not replace this here (tried 12-25) */
extern void HSD_LObjSetupSpecularInit(Mtx pmtx); /* sysdolphin/baselib/lobj.h with the definition's declaration did not replace this here (tried 12-25) */
/* dolphin/gx/GXTransform.h clashes with this unit's own u32 */
extern void GXSetCurrentMtx(u32 id);
extern void GXLoadPosMtxImm(Mtx mtx, u32 id);
extern void GXLoadNrmMtxImm(Mtx mtx, u32 id);
extern void GXLoadTexMtxImm(Mtx mtx, u32 id, int type);
extern void *_HSD_TObjGetCurrentByType(struct HSD_TObj *tobj, u32 mapping);
struct TECnst;
void GXChannel_PushChannelColors(struct TECnst *clist);
extern void GXCallDisplayList(void *list, u32 nbytes);

static inline HSD_DObj *HSD_DObjGetNext(HSD_DObj *dobj)
{
    return dobj ? dobj->next : 0;
}

}

int GXChannel::PushTransform(Mtx mtx)
{
    HSD_JObj *jobj;
    HSD_PObj *pobj;
    HSD_DObj *dobj;
    PObjSetupFlag flags;
    Mtx pmtx;
    Mtx n;

    if (!this->bound) {
        return 0;
    }

    PSMTXCopy(mtx, this->jobj->mtx);
    HSD_JObjMakePositionMtx(this->jobj, this->viewMtx, pmtx);
    jobj = this->jobj;
    if (jobj->flags & JOBJ_SPECULAR) {
        HSD_LObjSetupSpecularInit(pmtx);
    }

    GXSetCurrentMtx(GX_PNMTX0);
    GXLoadPosMtxImm(pmtx, GX_PNMTX0);

    flags = SETUP_NONE;
    if (jobj->flags & JOBJ_LIGHTING) {
        flags = g_lightingSetupFlags;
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

    GXChannel_PushChannelColors((struct TECnst *)this->dobj->mobj->colors);

    for (dobj = this->dobj; dobj != 0; dobj = HSD_DObjGetNext(dobj)) {
        for (pobj = dobj->pobj; pobj != 0; pobj = pobj->next) {
            GXCallDisplayList(pobj->display, pobj->n_display << 5);
        }
    }
}

/* ==== was GXChannel_PushChannelColors.c ==== */
#pragma cplusplus off
#include "game/types/c_region.h"
C_REGION_BEGIN
/*
 * GXChannel_PushChannelColors @ 0x8007D2AC: the game's copy of sysdolphin's
 * HSD_TExpSetReg (texp.c), built in extlib.cpp. Collects the constant
 * colour registers of a TEV constant list and pushes the changed ones with
 * GXSetTevKColor / GXSetTevColor.
 *
 * Matching notes: the one-component clamps are written
 * `val = (clamp) & 0xFF` with an int `val` (the target clamps into a temp,
 * then clrlwi into val), and the r/g/b broadcast stores `g = r = val` so .r
 * uses the early-loaded register index. The TU owns its .rodata (string
 * pool at 0x80311C68, -rostr).
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#include "game/types/GXColor.h"

/* HSD_TECnst (sysdolphin texp.h) */
typedef struct TECnst {
    int type;         /* 0x00 */
    struct TECnst *next; /* 0x04 */
    void *val;        /* 0x08 */
    u8 comp;          /* 0x0C */
    u8 ctype;         /* 0x0D */
    u8 reg;           /* 0x0E */
    u8 idx;           /* 0x0F */
} TECnst;


#include "sysdolphin/baselib/debug.h"
extern void GXPixModeSync(void); /* dolphin/gx/GXManage.h needs MSL's stdarg.h, not on the game units' include path */
/* dolphin/gx/GXTev.h clashes with this unit's own u32 */
extern void GXSetTevColor(int id, GXColor color);
extern void GXSetTevKColor(int id, GXColor color);
#include "sysdolphin/baselib/state.h"
int g_tevKColorIds[4] = { 0, 1, 2, 3 }; /* GX_KCOLOR0..3 */

/* --- function index (1 fns, .text 0x8007D2AC..0x8007D7BC) ---
 * [  0] 0x8007D2AC size:0x510   global GXChannel_PushChannelColors
 */


static const int id2[3] = { 1, 2, 3 }; /* GX_TEVREG0..2 */

/* Game-side copy of sysdolphin's HSD_TExpSetReg (texp.c), built in extlib.cpp. */
void GXChannel_PushChannelColors(TECnst *clist)
{
    int i;
    GXColor reg[8];
    u32 changed;

    changed = 0;
    while (clist != 0) {
        if (!(clist->type == 4)) {
            __assert("extlib.cpp", 0x368, "clist->type == HSD_TE_CNST");
        }
        if (clist->reg < 8) {
            changed |= 1 << clist->reg;
            if (clist->comp == 1) {
                switch (clist->ctype) {
                case 0: {
                    GXColor col;
                    col = *(GXColor *)clist->val;
                    col.a = reg[clist->reg].a;
                    {
                        GXColor *dst = &reg[clist->reg];
                        dst->r = col.r;
                        dst->g = col.g;
                        dst->b = col.b;
                        dst->a = col.a;
                    }
                    break;
                }
                case 2: {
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
                    case 1: {
                        u16 *ptr = (u16 *)clist->val;
                        r = ptr[0];
                        g = ptr[1];
                        b = ptr[2];
                        break;
                    }
                    case 3: {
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
                case 0:
                    x = *(u8 *)clist->val;
                    val = x;
                    break;
                case 1:
                    x = *(u16 *)clist->val;
                    val = (x > 0xFF ? 0xFF : x < 0 ? 0 : x) & 0xFF;
                    break;
                case 2:
                    x = *(u32 *)clist->val;
                    val = (x > 0xFF ? 0xFF : x < 0 ? 0 : x) & 0xFF;
                    break;
                case 3:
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
                    reg[clist->reg].g = reg[clist->reg].r = val;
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
                GXSetTevColor(id2[i - 4], reg[i]);
            }
        }
        HSD_StateInvalidate(0x10);
        GXPixModeSync();
    }
}

C_REGION_END
#pragma cplusplus reset

extern "C" void HSD_ClearVtxDesc(void);
/* ==== was GXChannel_Unbind.c ==== */
/* Unbind a GX channel: let the bound object restore its state, then clear
 * the current HSD MObj/DObj, vertex descriptors and render state. */
int GXChannel::Unbind()
{
    if (this->bound == 1) {
        HSD_MObj *mobj = this->dobj->mobj;
        mobj->class_info->unset(mobj, this->renderMode);
        HSD_MObjSetCurrent(0);
        HSD_DObjSetCurrent(0);
        HSD_ClearVtxDesc();
        HSD_StateInvalidate(-1);
        this->bound = 0;
    }
    return 1;
}

/* ==== was GXChannel_Bind.c ==== */
/* GXChannel::Bind @ 0x8007D834: make a GX channel current.
 *
 * Selects the channel's HSD JObj/DObj/MObj, sets up the material, loads the
 * vertex arrays and descriptors of the DObj's first PObj (the HSD pobj.c
 * setupArrayDesc/setupVtxDesc loops without the "previous list" cache) and
 * applies its cull mode.  Returns 0 when the channel is already bound.
 */
#include "game/GXChannelPrivate.h"

/* ASSUMED function boundaries: the two loops are sysdolphin pobj.c's
 * setupArrayDesc and setupVtxDesc. With them as functions of their own Bind
 * has 30 statements or fewer, so the compiler inlines it into the
 * constructor by itself (with the loops written out it has 33 and the
 * constructor needed a hand copy). */
#pragma exceptions off
static void SetupArrayDesc(HSD_VtxDescList *list)
{
    HSD_VtxDescList *desc;

    for (desc = list; desc->attr != GX_VA_NULL; desc++) {
        if (desc->attr_type != GX_DIRECT) {
            GXSetArray(desc->attr, desc->vertex, desc->stride);
        }
    }
}

static void SetupVtxDesc(HSD_PObj *pobj)
{
    HSD_VtxDescList *desc;

    GXClearVtxDesc();
    for (desc = pobj->verts; desc->attr != GX_VA_NULL; desc++) {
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
            GXSetVtxAttrFmt(GX_VTXFMT0, desc->attr, desc->comp_cnt,
                            desc->comp_type, desc->frac);
        }
    }
}

int GXChannel::Bind()
{
#pragma exceptions reset
    if (this->bound == 1) {
        return 0;
    }

    this->viewMtx = HSD_CObjGetCurrent()->view_mtx;
    HSD_JObjSetCurrent(this->jobj);
    HSD_DObjSetCurrent(this->dobj);
    HSD_MObjSetCurrent(this->dobj->mobj);
    HSD_MObjSetup(this->dobj->mobj, this->renderMode);

    SetupArrayDesc(this->dobj->pobj->verts);
    SetupVtxDesc(this->dobj->pobj);

    switch (this->dobj->pobj->flags & (POBJ_CULLFRONT | POBJ_CULLBACK)) {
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

    this->bound = 1;
    return 1;
}

/* ==== was dtor_8007D9C4.c ==== */
/* GXChannel's destructor: unbinds the channel if it is still bound (the
 * deleting form frees with operator delete = MemoryManager_TimedFree). */

GXChannel::~GXChannel()
{
    Unbind();
}

/* ==== was GXChannel_Init.c ==== */
/* GXChannel::GXChannel @ 0x8007DA5C: the constructor.
 *
 * Stores the JObj, DObj and MObj setup argument, clears the bound state and,
 * when `bind` is 1, binds the channel right away (Bind is inlined by the
 * compiler). Returns the channel.
 */
#include "game/GXChannelPrivate.h"

GXChannel::GXChannel(HSD_JObj *jobj, HSD_DObj *dobj, unsigned int renderMode, unsigned char bind)
{
    this->jobj = jobj;
    this->dobj = dobj;
    this->renderMode = renderMode;
    this->bound = 0;
    this->viewMtx = 0;
    if (bind == 1) {
        Bind();
    }
}
