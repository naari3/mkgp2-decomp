/*
 * extlib.cpp (the original name, from the __assert in
 * GXChannel_PushChannelColors): game-side copies of sysdolphin helpers
 * (HSD_TExpSetReg) and the GXChannel object, 0x8007D0D4..0x8007DC08.
 */
#define CLSCENEINTERFACE_WEAK_TABLE
#include "game/types/clSceneInterface.h"

/*
 * Assumed, not in the target: the original TU emitted the weak
 * clSceneInterface table (0x803FE0C8, the copy mwld kept for the whole game),
 * its record and name, and its destructor first in .text, so something here
 * used the class. The linker dead-stripped that user; this stands in for it.
 * The virtual (unqualified) destructor call makes the compiler emit the weak
 * destructor right after it, as in the target; without exceptions so that
 * it has no extab entry, which the target does not have either.
 */
#pragma exceptions off
void SceneInterfaceUser(clSceneInterface *p)
{
    p->~clSceneInterface();
}
#pragma exceptions reset

extern "C" {

/* ==== was GXChannel_PushTransform.c ==== */
/* GXChannel_PushTransform @ 0x8007D11C: draw a bound GX channel with a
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

/* SETUP_NORMAL, kept as a shared .sdata2 constant by the original build. */
extern const PObjSetupFlag lbl_806D2FB4;

extern void PSMTXCopy(Mtx src, Mtx dst);
extern u32 PSMTXInvXpose(Mtx src, Mtx dst);
extern void HSD_JObjMakePositionMtx(HSD_JObj *jobj, MtxPtr vmtx, Mtx pmtx);
extern void HSD_LObjSetupSpecularInit(Mtx pmtx);
extern void GXSetCurrentMtx(u32 id);
extern void GXLoadPosMtxImm(Mtx mtx, u32 id);
extern void GXLoadNrmMtxImm(Mtx mtx, u32 id);
extern void GXLoadTexMtxImm(Mtx mtx, u32 id, int type);
extern void *_HSD_TObjGetCurrentByType(void *tobj, u32 mapping);
struct TECnst;
void GXChannel_PushChannelColors(struct TECnst *clist);
extern void GXCallDisplayList(void *list, u32 nbytes);

static inline HSD_DObj *HSD_DObjGetNext(HSD_DObj *dobj)
{
    return dobj ? dobj->next : 0;
}

#pragma exceptions on
int GXChannel_PushTransform(GXChannel *self, Mtx mtx)
{
    HSD_JObj *jobj;
    HSD_PObj *pobj;
    HSD_DObj *dobj;
    PObjSetupFlag flags;
    Mtx pmtx;
    Mtx n;

    if (!self->bound) {
        return 0;
    }

    PSMTXCopy(mtx, self->jobj->mtx);
    HSD_JObjMakePositionMtx(self->jobj, self->view_mtx, pmtx);
    jobj = self->jobj;
    if (jobj->flags & JOBJ_SPECULAR) {
        HSD_LObjSetupSpecularInit(pmtx);
    }

    GXSetCurrentMtx(GX_PNMTX0);
    GXLoadPosMtxImm(pmtx, GX_PNMTX0);

    flags = SETUP_NONE;
    if (jobj->flags & JOBJ_LIGHTING) {
        flags = lbl_806D2FB4;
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

    GXChannel_PushChannelColors((struct TECnst *)self->dobj->mobj->colors);

    for (dobj = self->dobj; dobj != 0; dobj = HSD_DObjGetNext(dobj)) {
        for (pobj = dobj->pobj; pobj != 0; pobj = pobj->next) {
            GXCallDisplayList(pobj->display, pobj->n_display << 5);
        }
    }
}
#pragma exceptions reset

/* ==== was GXChannel_PushChannelColors.c ==== */
#pragma cplusplus off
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
typedef struct GXColor { u8 r, g, b, a; } GXColor;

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


extern void __assert(const char *file, int line, const char *cond);
extern void GXPixModeSync(void);
extern void GXSetTevColor(int id, GXColor color);
extern void GXSetTevKColor(int id, GXColor color);
extern void HSD_StateInvalidate(int state);
extern const float lbl_806D2FB8;   /* 255.0f */
extern const double lbl_806D2FC0;  /* 255.0 */
int GXChannel_PushChannelColors_data_803FE0E0[4] = { 0, 1, 2, 3 }; /* GX_KCOLOR0..3 */

/* --- function index (1 fns, .text 0x8007D2AC..0x8007D7BC) ---
 * [  0] 0x8007D2AC size:0x510   global GXChannel_PushChannelColors
 */


static const int id2[3] = { 1, 2, 3 }; /* GX_TEVREG0..2 */

#pragma use_lmw_stmw on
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
                        r = lbl_806D2FB8 * ptr[0];
                        g = lbl_806D2FB8 * ptr[1];
                        b = lbl_806D2FB8 * ptr[2];
                        break;
                    }
                    default: {
                        double *ptr = (double *)clist->val;
                        r = lbl_806D2FC0 * ptr[0];
                        g = lbl_806D2FC0 * ptr[1];
                        b = lbl_806D2FC0 * ptr[2];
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
                    x = lbl_806D2FB8 * *(float *)clist->val;
                    val = (x > 0xFF ? 0xFF : x < 0 ? 0 : x) & 0xFF;
                    break;
                default:
                    x = lbl_806D2FC0 * *(double *)clist->val;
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
                GXSetTevKColor(GXChannel_PushChannelColors_data_803FE0E0[i], reg[i]);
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
#pragma use_lmw_stmw reset

extern void HSD_ClearVtxDesc(void);
#pragma cplusplus reset
/* ==== was GXChannel_Unbind.c ==== */
/* Unbind a GX channel: let the bound object restore its state, then clear
 * the current HSD MObj/DObj, vertex descriptors and render state. */
typedef struct UnbindObjClass {
    unsigned char pad00[0x50];
    void (*unbind)(void *obj, void *arg);
} UnbindObjClass;

typedef struct UnbindObj {
    UnbindObjClass *klass;
} UnbindObj;

typedef struct UnbindOwner {
    unsigned char pad00[0x8];
    UnbindObj *obj; /* 0x08 */
} UnbindOwner;

typedef struct GXChannelUnbindView {
    unsigned char pad00[0x4];
    UnbindOwner *owner;      /* 0x04 */
    void *arg;           /* 0x08 */
    unsigned char bound; /* 0x0C */
} GXChannelUnbindView;


int GXChannel_Unbind(GXChannelUnbindView *self)
{
    if (self->bound == 1) {
        UnbindObj *obj = self->owner->obj;
        obj->klass->unbind(obj, self->arg);
        HSD_MObjSetCurrent(0);
        HSD_DObjSetCurrent(0);
        HSD_ClearVtxDesc();
        HSD_StateInvalidate(-1);
        self->bound = 0;
    }
    return 1;
}

/* ==== was GXChannel_Bind.c ==== */
/* GXChannel_Bind @ 0x8007D834: make a GX channel current.
 *
 * Selects the channel's HSD JObj/DObj/MObj, sets up the material, loads the
 * vertex arrays and descriptors of the DObj's first PObj (the HSD pobj.c
 * setupArrayDesc/setupVtxDesc loops without the "previous list" cache) and
 * applies its cull mode.  Returns 0 when the channel is already bound.
 */
#include "game/GXChannelPrivate.h"

#pragma exceptions on
int GXChannel_Bind(GXChannel *self)
{
    HSD_VtxDescList *desc;
    HSD_PObj *pobj;

    if (self->bound == 1) {
        return 0;
    }

    self->view_mtx = HSD_CObjGetCurrent()->view_mtx;
    HSD_JObjSetCurrent(self->jobj);
    HSD_DObjSetCurrent(self->dobj);
    HSD_MObjSetCurrent(self->dobj->mobj);
    HSD_MObjSetup(self->dobj->mobj, self->arg);

    for (desc = self->dobj->pobj->verts; desc->attr != GX_VA_NULL; desc++) {
        if (desc->attr_type != GX_DIRECT) {
            GXSetArray(desc->attr, desc->vertex, desc->stride);
        }
    }

    pobj = self->dobj->pobj;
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

    switch (self->dobj->pobj->flags & (POBJ_CULLFRONT | POBJ_CULLBACK)) {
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

    self->bound = 1;
    return 1;
}
#pragma exceptions reset

/* ==== was dtor_8007D9C4.c ==== */
typedef struct RenderTarget RenderTarget;

typedef struct RenderTargetVtbl {
    void *slots[20];
    void (*release)(RenderTarget *, int handle);
} RenderTargetVtbl;

struct RenderTarget {
    RenderTargetVtbl *vtbl;
};

typedef struct RenderOwner {
    unsigned char pad[8];
    RenderTarget *target;
} RenderOwner;

typedef struct RenderSession {
    unsigned char pad[4];
    RenderOwner *owner;
    int handle;
    unsigned char active;
} RenderSession;

extern void MemoryManager_TimedFree(void *);

RenderSession *dtor_8007D9C4(RenderSession *self, short flags) {
    if (self != 0) {
        if (self->active == 1) {
            RenderTarget *target = self->owner->target;

            target->vtbl->release(target, self->handle);
            HSD_MObjSetCurrent(0);
            HSD_DObjSetCurrent(0);
            HSD_ClearVtxDesc();
            HSD_StateInvalidate(-1);
            self->active = 0;
        }
        if (flags > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

/* ==== was GXChannel_Init.c ==== */
/* GXChannel_Init @ 0x8007DA5C: constructor-style init of a GX channel.
 *
 * Stores the JObj, DObj and MObj setup argument, clears the bound state and, when
 * `bind` is 1, binds the channel right away.  The bind step is the body of
 * GXChannel_Bind (0x8007D834, own TU), which the original source inlines
 * here; GXChannel_BindInline mirrors it.  Returns the channel.
 */
#include "game/GXChannelPrivate.h"

static inline int GXChannel_BindInline(GXChannel *self)
{
    HSD_VtxDescList *desc;
    HSD_PObj *pobj;

    if (self->bound == 1) {
        return 0;
    }

    self->view_mtx = HSD_CObjGetCurrent()->view_mtx;
    HSD_JObjSetCurrent(self->jobj);
    HSD_DObjSetCurrent(self->dobj);
    HSD_MObjSetCurrent(self->dobj->mobj);
    HSD_MObjSetup(self->dobj->mobj, self->arg);

    for (desc = self->dobj->pobj->verts; desc->attr != GX_VA_NULL; desc++) {
        if (desc->attr_type != GX_DIRECT) {
            GXSetArray(desc->attr, desc->vertex, desc->stride);
        }
    }

    pobj = self->dobj->pobj;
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

    switch (self->dobj->pobj->flags & (POBJ_CULLFRONT | POBJ_CULLBACK)) {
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

    self->bound = 1;
    return 1;
}

#pragma exceptions on
GXChannel *GXChannel_Init(GXChannel *self, HSD_JObj *jobj, HSD_DObj *dobj, void *arg, u8 bind)
{
    self->jobj = jobj;
    self->dobj = dobj;
    self->arg = arg;
    self->bound = 0;
    self->view_mtx = 0;
    if (bind == 1) {
        GXChannel_BindInline(self);
    }
    return self;
}
#pragma exceptions reset

}
