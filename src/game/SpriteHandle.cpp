#include <list>
#include <dolphin/gx/GXEnum.h>
#include "game/types/c_region.h"
#include "game/clItemBoxManager.h"
#define SPRITEHANDLE_OWNER
#include "game/SpriteHandle.h"
#include "game/DisplayBuffer.h"
extern "C" {
/*
 * Sprite handle TU, 0x8011D890..0x801223E8: texture slot loading
 * (Resource_LoadTexUV, ResEntry_Release, ResourceSlot_Load,
 * ResourceSlot_Clear), the handle pool's draw functions and the handle API.
 * One float pool (0x806D6D88..) proves the four former units are one file.
 * Most of the file is C; the parts that need classes are C++ regions.
 */
/* ---- texture UV loading ---- */
/* --- owned .data 0x804221C8..0x80422208 (tools/own_data.py) --- */
/* element type read off the values (all small integers), not from code */
int g_tlutNameIds[16] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8, 9, 10, 11, 12, 13, 14, 15
};
#include "game/types/GXTexObj.h"
#include "game/types/GXTlutObj.h"
#include "game/types/TEXHeader.h"
#include "game/types/TEXDescriptor.h"

#include "game/types/ResourceSlot.h"

extern unsigned char IsValidResourceId(int id);
extern int ResourceTable_GetSlotIndex(int id); /* the definition returns short; with the definitions' types for these four the unit's code changes */
#include "game/ResourceTable_GetFlagsByte.h"
extern int ResourceTable_GetGroupKey(int id); /* the definition returns short; with the definitions' types for these four the unit's code changes */
extern int ResourceTable_GetChainNextId(int id); /* the definition returns short; with the definitions' types for these four the unit's code changes */
#include "game/texPalette.h"
extern void GXLoadTlut(GXTlutObj *obj, unsigned int name); /* SDK; dolphin headers need MSL C */
extern void GXLoadTexObj(GXTexObj *obj, int map); /* SDK; dolphin headers need MSL C */

extern ResourceSlot g_spriteResSlots[600];

static inline ResourceSlot *FindSlot(int group)
{
    int i;
    for (i = 0; i < 600; i++) {
        if (group == g_spriteResSlots[i].group) {
            return &g_spriteResSlots[i];
        }
    }
    return 0;
}

unsigned char Resource_LoadTexUV(int id, float *uv, float *uv2)
{
    float sx, sy;
    float w, h;
    float fx, fy;
    int idx;
    int next;
    ResourceSlot *slot;
    TEXDescriptor *d;

    if (!IsValidResourceId(id)) {
        return 0;
    }
    idx = ResourceTable_GetSlotIndex(id);
    ResourceTable_GetSizeXY(id, &sx, &sy);
    slot = FindSlot(ResourceTable_GetGroupKey(id));
    if (!slot) {
        return 0;
    }
    d = TEXGetPaletteEntry(slot->palette, idx);
    w = d->tex->width;
    h = d->tex->height;
    if (d->clut) {
        GXLoadTlut(&slot->tlutObjs[idx], g_tlutNameIds[(signed char)slot->tlutNames[idx]]);
    }
    GXLoadTexObj(&slot->texObjs[idx], GX_TEXMAP0);
    ResourceTable_GetOffsetXY(id, &uv[0], &uv[1]);
    uv[0] += 0.5f;
    uv[0] += 0.5f;
    fx = 1.0f / w;
    fy = 1.0f / h;
    uv[0] = fx * uv[0];
    uv[1] = fy * uv[1];
    uv[2] = fx * (sx - 1.0f) + uv[0];
    uv[3] = fy * (sy - 1.0f) + uv[1];

    next = ResourceTable_GetChainNextId(id);
    if (next != -1) {
        if (!IsValidResourceId(next)) {
            return 0;
        }
        idx = ResourceTable_GetSlotIndex(next);
        ResourceTable_GetSizeXY(next, &sx, &sy);
        slot = FindSlot(ResourceTable_GetGroupKey(next));
        if (!slot) {
            return 0;
        }
        d = TEXGetPaletteEntry(slot->palette, idx);
        w = d->tex->width;
        h = d->tex->height;
        if (d->clut) {
            GXLoadTlut(&slot->tlutObjs[idx], g_tlutNameIds[(signed char)slot->tlutNames[idx]]);
        }
        GXLoadTexObj(&slot->texObjs[idx], GX_TEXMAP1);
        if (uv2) {
            ResourceTable_GetOffsetXY(next, &uv2[0], &uv2[1]);
            uv2[0] += 0.5f;
            uv2[0] += 0.5f;
            fx = 1.0f / w;
            fy = 1.0f / h;
            uv2[0] = fx * uv2[0];
            uv2[1] = fy * uv2[1];
            uv2[2] = fx * (sx - 1.0f) + uv2[0];
            uv2[3] = fy * (sy - 1.0f) + uv2[1];
        }
    }
    return 1;
}

/* ---- resource slots ---- */
#pragma push
/*
 * 0x8011DC20..0x8011DF98: ResourceSlot, a loaded texture palette (TPL) with
 * one GXTexObj per texture, a GXTlutObj per CI texture and the TLUT slot it
 * was assigned. Ids from 0x2B00 up name display buffers instead of files.
 */
#include "game/types/GXTexObj.h"

#include "game/types/GXTlutObj.h"

extern void GXInitTlutObj(GXTlutObj *obj, void *lut, unsigned int fmt, unsigned short n); /* SDK; dolphin headers need MSL C */
extern void GXInitTexObj(GXTexObj *obj, void *image, unsigned short w, unsigned short h, unsigned int fmt,
                         unsigned int wrapS, unsigned int wrapT, unsigned char mipmap); /* SDK; dolphin headers need MSL C */
extern void GXInitTexObjCI(GXTexObj *obj, void *image, unsigned short w, unsigned short h, unsigned int fmt,
                           unsigned int wrapS, unsigned int wrapT, unsigned char mipmap, unsigned int tlut); /* SDK; dolphin headers need MSL C */
extern void GXInitTexObjLOD(GXTexObj *obj, unsigned int minFilt, unsigned int magFilt, float minLOD, float maxLOD,
                            float lodBias, unsigned char clamp, unsigned char edgeLOD, unsigned int aniso); /* SDK; dolphin headers need MSL C */

#include "game/types/TEXHeader.h"

#include "game/types/CLUTHeader.h"

#include "game/types/TEXDescriptor.h"

#include "game/types/TEXPalette.h"

#include "game/types/ResourceSlot.h"

#include "game/MemoryManager_Alloc.h"

extern unsigned char g_spriteCachedPosMode;
extern unsigned char g_spriteCachedTevMode;
extern unsigned int g_spriteCachedTexObj;
extern unsigned int g_spriteCachedTexObj2;
extern unsigned char g_spriteCachedUseTex2;
extern signed char g_nextTlutName;

/* SpriteResId_Resolve is an identity inline; ReleaseResource (below) inlines
 * this function into itself's levels and calls the stub out of line where the
 * depth runs out. */
}
extern "C" inline int SpriteResId_Resolve(int x) { return x; }
extern "C" {

void ResEntry_Release(ResourceSlot *slot) {
    if (slot->palette && SpriteResId_Resolve(slot->id) < 0x2B00) {
        TEXReleasePalette(&slot->palette);
    }
    MemoryManager_Free(slot->texObjs);
    MemoryManager_Free(slot->tlutObjs);
    MemoryManager_Free(slot->tlutNames);
    slot->id = 0;
    slot->group = -1;
    slot->palette = 0;
    slot->count = 0;
    slot->texObjs = 0;
    slot->tlutObjs = 0;
    slot->tlutNames = 0;
}

static void TEXGetGXTexObjFromPalette(TEXPalette *pal, GXTexObj *to, unsigned int id) {
    TEXDescriptor *tdp = TEXGetPaletteEntry(pal, id);
    unsigned char mipMap;

    if (tdp->tex->minLOD == tdp->tex->maxLOD) {
        mipMap = 0;
    } else {
        mipMap = 1;
    }
    GXInitTexObj(to, tdp->tex->data, tdp->tex->width, tdp->tex->height, tdp->tex->format, tdp->tex->wrapS,
                 tdp->tex->wrapT, mipMap);
    GXInitTexObjLOD(to, tdp->tex->minFilter, tdp->tex->magFilter, tdp->tex->minLOD, tdp->tex->maxLOD,
                    tdp->tex->lodBias, 0, tdp->tex->edgeLODEnable, GX_ANISO_1);
}

static void TEXGetGXTexObjFromPaletteCI(TEXPalette *pal, GXTexObj *to, GXTlutObj *tlo, unsigned int tlut,
                                        unsigned int id) {
    TEXDescriptor *tdp = TEXGetPaletteEntry(pal, id);
    unsigned char mipMap;

    if (tdp->tex->minLOD == tdp->tex->maxLOD) {
        mipMap = 0;
    } else {
        mipMap = 1;
    }
    GXInitTlutObj(tlo, tdp->clut->data, tdp->clut->format, tdp->clut->numEntries);
    GXInitTexObjCI(to, tdp->tex->data, tdp->tex->width, tdp->tex->height, tdp->tex->format, tdp->tex->wrapS,
                   tdp->tex->wrapT, mipMap, tlut);
    GXInitTexObjLOD(to, tdp->tex->minFilter, tdp->tex->magFilter, tdp->tex->minLOD, tdp->tex->maxLOD,
                    tdp->tex->lodBias, 0, tdp->tex->edgeLODEnable, GX_ANISO_1);
}

/* ASSUMED: two compiled-out assertions. Nothing of them is left in the code,
 * but the inliner counts the empty statements, and with them this function is
 * too heavy for PreloadResource (below) to inline: the target calls it out of
 * line at all four of PreloadResource's self-inlined levels. Two or more
 * anywhere in the function give that; what was asserted is not recoverable
 * (docs/thread_tips.md, "Sprite handle TU"). */
#define RESSLOT_ASSERT(cond) ((void)0)
unsigned char ResourceSlot_Load(ResourceSlot *slot, int id) {
    int group;
    int i;

    RESSLOT_ASSERT(slot);
    RESSLOT_ASSERT(id >= 0);
    group = ResourceTable_GetGroupKey(id);
    if (id < 0x2B00) {
        const char *path = ResourceTable_GetFilePathPtr(id);
        if (!path) {
            return 0;
        }
        TEXLoadPalette_Retry(&slot->palette, path);
    } else {
        slot->palette = DisplayBuffer_GetByIndex(id - 0x2B00);
    }
    if (!slot->palette) {
        return 0;
    }
    slot->group = group;
    slot->id = id;
    slot->count = slot->palette->numDescriptors;
    slot->texObjs = (struct GXTexObj *)AllocArray(slot->count << 5);
    slot->tlutObjs = (struct GXTlutObj *)AllocArray(slot->count * 0xC);
    slot->tlutNames = (unsigned char *)AllocArray(slot->count);
    for (i = 0; i < slot->count; i++) {
        if (TEXGetPaletteEntry(slot->palette, i)->clut) {
            slot->tlutNames[i] = g_nextTlutName;
            g_nextTlutName++;
            if (g_nextTlutName >= 0x10) {
                g_nextTlutName = 0;
            }
            TEXGetGXTexObjFromPaletteCI(slot->palette, &slot->texObjs[i], &slot->tlutObjs[i], 0, i);
        } else {
            TEXGetGXTexObjFromPalette(slot->palette, &slot->texObjs[i], i);
        }
    }
    return 1;
}

ResourceSlot::ResourceSlot() {
    id = -1;
    group = -1;
    palette = 0;
    count = 0;
    texObjs = 0;
    tlutObjs = 0;
    tlutNames = 0;
}
#pragma pop

/* ---- handle pool drawing ---- */
#include "game/types/c_region.h"
/*
 * 0x8011DF98..0x8011EB1C: sprite handle pool. Drawing a handle runs its draw
 * callback (or the default quad), frees a one-frame handle's pool slot and
 * walks the chain of linked handles (the self-recursion is inlined four
 * levels deep). SpriteHandle_DrawLayer draws every live handle of one type
 * under the frame profiler.
 */
}
extern "C" {
/* SDK prototypes: the dolphin headers need the MSL C headers, which this unit builds without. */
void GXBegin(int type, int vtxfmt, unsigned short nverts);
void GXClearVtxDesc(void);
void GXSetAlphaCompare(int comp0, unsigned char ref0, int op, int comp1, unsigned char ref1);
void GXSetBlendMode(int type, int src, int dst, int op);
void GXSetChanCtrl(int chan, unsigned char enable, int amb, int mat, unsigned int mask, int diff, int attn);
void GXSetCullMode(int mode);
void GXSetNumChans(unsigned char n);
void GXSetNumTevStages(unsigned char n);
void GXSetNumTexGens(unsigned char n);
#include "dolphin/gx/GXTransform.h"
/* SDK prototypes: the dolphin headers need the MSL C headers, which this unit builds without. */
void GXSetScissor(unsigned int left, unsigned int top, unsigned int wd, unsigned int ht);
void GXSetTevAlphaIn(int stage, int a, int b, int c, int d);
void GXSetTevAlphaOp(int stage, int op, int bias, int scale, unsigned char clamp, int reg);
void GXSetTevColorIn(int stage, int a, int b, int c, int d);
void GXSetTevColorOp(int stage, int op, int bias, int scale, unsigned char clamp, int reg);
void GXSetTevOp(int stage, int mode);
void GXSetTevOrder(int stage, int coord, int map, int color);
void GXSetTexCoordGen2(int dst, int func, int src, unsigned int mtx, unsigned char normalize, unsigned int ptmtx);
void GXSetVtxAttrFmt(int vtxfmt, int attr, int cnt, int type, unsigned char frac);
void GXSetVtxDesc(int attr, int type);
void GXSetZCompLoc(unsigned char before);
void GXSetZMode(unsigned char compare, int func, unsigned char update);
}


/* GXVert.h's write-gather inlines, spelled out here: the dolphin headers
 * would clash with the game's GXTexObj / GXTlutObj views used above. */
typedef union {
    unsigned char u8;
    unsigned short u16;
    unsigned int u32;
    float f32;
} SHWGPipe;
#ifdef __MWERKS__
volatile SHWGPipe GXWGFifo : 0xCC008000;
#else
#define GXWGFifo (*(volatile SHWGPipe *)0xCC008000)
#endif
static inline void GXPosition2f32(float x, float y) { GXWGFifo.f32 = x; GXWGFifo.f32 = y; }
static inline void GXPosition3f32(float x, float y, float z) { GXWGFifo.f32 = x; GXWGFifo.f32 = y; GXWGFifo.f32 = z; }
static inline void GXTexCoord2f32(float s, float t) { GXWGFifo.f32 = s; GXWGFifo.f32 = t; }
static inline void GXColor1u32(unsigned int c) { GXWGFifo.u32 = c; }

extern "C" {
/* .bss just ahead of this unit's section (docs/open_work.md, g_spriteProfileTimes) */
extern float g_spriteProfileTimes[];
}

#include "game/types/SpriteHandle.h"
extern "C" SpriteHandle g_SpriteHandlePool[]; /* defined further down in this file */
#define POOL_ENTRY(i) (&g_SpriteHandlePool[i])

extern "C" {
extern int g_spriteHandleTypeCounts[]; /* defined further down in this file */
}

#include "game/types/SpriteNode.h"

#include "game/types/size_t.h"
#include "game/types/operator_new.h"
void *operator new[](size_t size);

struct SpriteList {
    int capacity;
    int count;
    SpriteNode *nodes;
    SpriteNode *freeHead;
    SpriteNode *freeTail;
    SpriteNode *head;
    SpriteNode *tail;

    inline SpriteList(int n) {
        int i;
        capacity = n;
        nodes = new SpriteNode[n];
        for (i = 0; i < n; i++) {
            nodes[i].index = i;
        }
        count = 0;
        freeHead = nodes;
        freeTail = &nodes[capacity - 1];
        for (i = 0; i < capacity; i++) {
            if (i == 0) {
                nodes[i].prev = 0;
            } else {
                nodes[i].prev = &nodes[i - 1];
            }
            if (i == capacity - 1) {
                nodes[i].next = 0;
            } else {
                nodes[i].next = &nodes[i + 1];
            }
        }
        head = 0;
        tail = 0;
    }
    SpriteNode * Alloc();
    void Clear();
    void Release(SpriteNode *n);
};
extern "C" {
unsigned char g_spriteCachedPosMode;
unsigned char g_spriteCachedTevMode;
unsigned int g_spriteCachedTexObj;
unsigned int g_spriteCachedTexObj2;
unsigned char g_spriteCachedUseTex2;
signed char g_nextTlutName;
SpriteList *g_spriteList;
}


#include "game/types/ScopedTimer.h"

#define SH_LIST_PART 0
#include "src/game/SpriteHandle_lists.inc"
#undef SH_LIST_PART

struct SpriteUVTable {
    int idx[4][4][2];
};

#include "game/types/SavedGXState.h"

extern "C" {
void SpriteHandle_Begin2D(unsigned char posMode);
#include "sysdolphin/baselib/state.h"
extern SavedGXState g_spriteSavedGXState; /* defined further down in this file */
void SpriteHandle_DrawDefault(SpriteHandle *h);
}

void SpriteHandle::Draw() {
    if (this && this->active && !this->released) {
        if (this->hasCallback == 1 && this->callbackOn == 1) {
            if (this->callback) {
                this->callback(this->callbackArg);
            } else {
                SpriteHandle_DrawDefault(this);
            }
        }
        this->released = 1;
        if (!this->keep) {
            this->active = 0;
            g_spriteHandleTypeCounts[this->type]--;
        }
        if (this->next != -1) {
            (POOL_ENTRY(this->next))->Draw();
        }
    }
}

extern "C" void SpriteHandle_DrawDefault(SpriteHandle *h) {
    int is3D = 0;
    int useColor = 0;
    int useTex = 0;
    int useTex2 = 0;
    int modeChanged = 0;
    int tevChanged = 0;
    extern const SpriteUVTable g_spriteUVTable;
    SpriteUVTable tbl = g_spriteUVTable;
    int i;
    int coord;
    int map;

    if (g_spriteCachedPosMode != h->posMode) {
        modeChanged = 1;
    }
    g_spriteCachedPosMode = h->posMode;
    if (h->tevMode != (signed char)g_spriteCachedTevMode) {
        tevChanged = 1;
    }
    g_spriteCachedTevMode = h->tevMode;
    if (h->posMode == 1) {
        is3D = 1;
    }
    if (h->tevMode != 1) {
        useColor = 1;
    }
    if (h->tevMode != 2) {
        useTex = 1;
    }
    if (h->hasTex2 != 0) {
        useTex2 = 1;
    }
    if (useTex2 != (signed char)g_spriteCachedUseTex2) {
        tevChanged = 1;
    }
    g_spriteCachedUseTex2 = useTex2;

    if (modeChanged) {
        GXSetChanCtrl(GX_COLOR0A0, 1, GX_SRC_VTX, GX_SRC_VTX, 1, GX_DF_CLAMP, GX_AF_NONE);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
        GXSetZCompLoc(1);
        GXSetZMode(1, GX_LEQUAL, 1);
        GXSetScissor(g_spriteSavedGXState.scissor[0], g_spriteSavedGXState.scissor[1], g_spriteSavedGXState.scissor[2], g_spriteSavedGXState.scissor[3]);
        GXSetViewport(g_spriteSavedGXState.viewport[0], g_spriteSavedGXState.viewport[1], g_spriteSavedGXState.viewport[2],
            g_spriteSavedGXState.viewport[3], g_spriteSavedGXState.viewport[4], g_spriteSavedGXState.viewport[5]);
        GXSetProjectionv(g_spriteSavedGXState.proj);
        GXSetCullMode(g_spriteSavedGXState.cullMode);
        HSD_StateInvalidate(-1);
        SpriteHandle_Begin2D(h->posMode);
    }
    GXSetBlendMode(h->blendType, h->blendSrc, h->blendDst, h->blendOp);

    if (tevChanged) {
        if (useTex2) {
            GXSetNumTexGens(2);
            GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
            GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY, 0, GX_PTIDENTITY);
        } else if (useTex) {
            GXSetNumTexGens(1);
            GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
        } else {
            GXSetNumTexGens(0);
        }
    }
    if (tevChanged) {
        if (!useColor) {
            GXSetNumChans(0);
        } else {
            GXSetNumChans(1);
        }
    }
    if (tevChanged) {
        if (useTex2) {
            GXSetNumTevStages(2);
        } else {
            GXSetNumTevStages(1);
        }
        if (!useTex) {
            coord = 0xFF;
            map = 0xFF;
        } else {
            coord = 0;
            map = 0;
        }
        GXSetTevOrder(GX_TEVSTAGE0, coord, map, useColor ? 4 : 0xFF);
        if (useTex2) {
            GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
        }
        switch (h->tevMode) {
        case 1:
            GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
            break;
        case 2:
            GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
            break;
        case 3:
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_TEXA, GX_CC_RASA, GX_CC_RASC);
            GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
            break;
        case 4:
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
            GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
            break;
        default:
            GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
            break;
        }
        if (useTex2) {
            GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_CPREV, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
            GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
            GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_TEXA, GX_CA_APREV, GX_CA_ZERO);
            GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        }
    }

    if (tevChanged || modeChanged) {
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        if (!is3D) {
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);
        } else {
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        }
        if (useColor) {
            GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        }
    }
    if (useTex) {
        if (h->texObj != (void *)g_spriteCachedTexObj) {
            if (h->tlut != 0) {
                GXLoadTlut((GXTlutObj *)h->tlut, 0);
            }
            GXLoadTexObj((GXTexObj *)h->texObj, GX_TEXMAP0);
            g_spriteCachedTexObj = (unsigned int)h->texObj;
        }
        if (tevChanged || modeChanged) {
            GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        }
    }
    if (useTex2) {
        if (h->tlut2 != 0) {
            GXLoadTlut((GXTlutObj *)h->tlut2, 1);
        }
        GXLoadTexObj((GXTexObj *)h->texObj2, GX_TEXMAP1);
        g_spriteCachedTexObj2 = (unsigned int)h->texObj2;
        GXSetVtxDesc(GX_VA_TEX1, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX1, GX_TEX_ST, GX_F32, 0);
    }

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (i = 0; i < 4; i++) {
        if (!is3D) {
            GXPosition2f32(h->corner[i][0], h->corner[i][1]);
        } else {
            GXPosition3f32(h->corner[i][0], h->corner[i][1], h->z);
        }
        if (useColor) {
            GXColor1u32(h->color[i]);
        }
        if (useTex) {
            GXTexCoord2f32(h->texUV[tbl.idx[h->uvFlip][i][0]][0], h->texUV[tbl.idx[h->uvFlip][i][1]][1]);
        }
        if (useTex2) {
            GXTexCoord2f32(h->uv2[tbl.idx[h->uvFlip][i][0]][0], h->uv2[tbl.idx[h->uvFlip][i][1]][1]);
        }
    }
}

extern "C" void SpriteHandle_DrawLayer(int type) {
    AccumTimer accum(1);
    ScopedTimer timer(13);
    SpriteNode *node;
    SpriteNode *next;
    SpriteHandle *h;

    for (node = g_spriteList->head; node; node = next) {
        next = node->next;
        h = POOL_ENTRY(node->index);
        if (type == h->type) {
            h->Draw();
        }
    }
}

#undef POOL_ENTRY

/* ---- handle API ---- */
/*
 * 0x8011EB1C..0x801223E8: sprite handles (creation, per-handle setters,
 * resource preload and pool GC) and the ResCtrl resource list.
 */
#include "game/types/size_t.h"

struct TexObjData {
    unsigned int words[8];
};

struct TlutObjData {
    unsigned int words[3];
};

typedef ResourceSlot ResEntry;

#include "game/types/TEXHeader.h"

#include "game/types/TEXDescriptor.h"

#include "game/types/SavedGXState.h"

#include "game/types/Vec3.h"




#include "game/types/ResCtrl.h"

#include "game/types/SpriteHandle.h"

extern "C" {
void SpriteHandle_DrawLayer(int type);
#include "game/types/mtx_fns.h"
void GXGetCullMode(int *); /* SDK; dolphin headers need MSL C */
void GXGetProjectionv(float *); /* SDK; dolphin headers need MSL C */
void GXGetScissor(unsigned int *, unsigned int *, unsigned int *, unsigned int *); /* SDK; dolphin headers need MSL C */
void GXGetViewportv(float *); /* SDK; dolphin headers need MSL C */
extern unsigned int g_spriteCachedTexSlots[];
extern ResEntry g_spriteResSlots[600];
extern int g_spriteResRefCounts[600];
#include "game/LUT_Trig.h"
signed char ResourceTable_GetFlagsByte(int id); /* the definition returns unsigned char; with the definitions' types for the four ResourceTable_* the unit's code changes */
/* .bss 0x80657228..0x80677C58 is owned by this unit (definition order). */
}
struct SpriteListHolder {
    std::list<void *> lists[16];
    ~SpriteListHolder() {}
};
std::list<int> g_spriteLists[8];
SpriteListHolder g_spriteListHolder;
extern "C" {
unsigned int g_spriteCachedTexSlots[0x10];
SavedGXState g_spriteSavedGXState;
ResEntry g_spriteResSlots[600];
int g_spriteResRefCounts[600];
SpriteHandle g_SpriteHandlePool[500];
int g_spriteHandleTypeCounts[8];
void SpriteHandle_DrawAllLayers(void);
void SpriteHandle_DrawLayerMask(unsigned int mask);
int SpriteHandle_CreateEx(ResCtrl *res, int type, unsigned char keep);
void ResEntry_ReleaseAll(void);
void SpriteHandle_InitSystem(void);
int SpriteResId_Resolve(int x);
ResCtrl *ResCtrl_Init(ResCtrl *r);


}

#include "game/types/ScopedTimer.h"


inline void SpriteList::Release(SpriteNode *n) {
    if (n->prev != 0) {
        n->prev->next = n->next;
    }
    if (n->next != 0) {
        n->next->prev = n->prev;
    }
    if (this->head == n) {
        this->head = n->next;
    }
    if (this->tail == n) {
        this->tail = n->prev;
    }
    n->prev = 0;
    n->next = 0;
    if (this->freeTail != 0) {
        this->freeTail->next = n;
    }
    n->prev = this->freeTail;
    if (this->freeHead == 0) {
        this->freeHead = n;
    }
    this->freeTail = n;
    this->count--;
}

inline void SpriteList::Clear() {
    if (this->count != 0) {
        SpriteNode *n = this->head;
        while (n != 0) {
            SpriteNode *next = n->next;
            Release(n);
            n = next;
        }
    }
}

inline void ResCtrl::Reset() {
    this->resId = -1;
    this->chainId = -1;
    this->mode = 0;
    this->textMode = 0;
    this->flag = 1;
    this->z = 0.0f;
    this->y = 0.0f;
    this->x = 0.0f;
    this->height = 1.0f;
    this->width = 1.0f;
    this->rotation = 0.0f;
    this->scaleY = 1.0f;
    this->scaleX = 1.0f;
    this->flipY = 0;
    this->flipX = 0;
    this->blendMode = 1;
    this->blendSrc = 4;
    this->blendDst = 5;
    this->blendOp = 0xF;
    memset(this->colors, -1, 0x10);
}

static inline SpriteHandle *GetHandle(int h) {
    return &g_SpriteHandlePool[(h - 1) % 500];
}

extern "C" void SpriteHandle_DrawAllLayers(void) {
    int i;
    SpriteHandle_Begin2D(g_spriteCachedPosMode);
    for (i = 0; i < 8; i++) {
        SpriteHandle_DrawLayer(i);
    }
    GXSetChanCtrl(GX_COLOR0A0, 1, GX_SRC_VTX, GX_SRC_VTX, 1, GX_DF_CLAMP, GX_AF_NONE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(1);
    GXSetZMode(1, GX_LEQUAL, 1);
    GXSetScissor(g_spriteSavedGXState.scissor[0], g_spriteSavedGXState.scissor[1], g_spriteSavedGXState.scissor[2], g_spriteSavedGXState.scissor[3]);
    GXSetViewport(g_spriteSavedGXState.viewport[0], g_spriteSavedGXState.viewport[1], g_spriteSavedGXState.viewport[2], g_spriteSavedGXState.viewport[3], g_spriteSavedGXState.viewport[4], g_spriteSavedGXState.viewport[5]);
    GXSetProjectionv(g_spriteSavedGXState.proj);
    GXSetCullMode(g_spriteSavedGXState.cullMode);
    HSD_StateInvalidate(-1);
}

extern "C" void SpriteHandle_Begin2D(unsigned char posMode) {
    float proj[4][4];
    float view[3][4];
    Vec3 pos;
    Vec3 up;
    Vec3 at;
    float n;
    float f;
    int i;

    g_spriteCachedPosMode = posMode;
    GXSetZCompLoc(0);
    if (posMode == 1) {
        GXSetZMode(1, GX_LEQUAL, 1);
    } else {
        GXSetZMode(0, GX_ALWAYS, 1);
    }
    GXGetCullMode(&g_spriteSavedGXState.cullMode);
    GXGetProjectionv(g_spriteSavedGXState.proj);
    GXGetViewportv(g_spriteSavedGXState.viewport);
    GXGetScissor(&g_spriteSavedGXState.scissor[0], &g_spriteSavedGXState.scissor[1], &g_spriteSavedGXState.scissor[2], &g_spriteSavedGXState.scissor[3]);
    GXSetCullMode(GX_CULL_NONE);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    if (!posMode) {
        n = 100.0f;
        f = 1000.0f;
    } else {
        n = 300.0f;
        f = 301.0f;
    }
    C_MTXOrtho(proj, 240.0f, -240.0f, -320.0f, 320.0f, n, f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    GXSetScissor(0, 0, 640, 480);
    up.x = 0.0f;
    up.y = -1.0f;
    up.z = 0.0f;
    pos.x = 320.0f - up.y * up.x;
    pos.y = 240.0f - up.y * up.x;
    pos.z = -300.0f;
    at.x = pos.x;
    at.y = pos.y;
    at.z = 0.0f;
    C_MTXLookAt(view, &pos, &up, &at);
    GXLoadPosMtxImm(view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_OR, GX_GREATER, 0);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    g_spriteCachedTevMode = 5;
    for (i = 0; i < 15; i++) {
        g_spriteCachedTexSlots[i] = 0;
    }
    g_spriteCachedTexObj = 0;
    g_spriteCachedTexObj2 = 0;
    g_spriteCachedUseTex2 = 0;
    g_spriteCachedTexSlots[15] = 0;
}

extern "C" void SpriteHandle_Destroy(int h) {
    if (h != 0) {
        SpriteHandle *s = GetHandle(h);
        s->keep = 0;
        s->hasCallback = 0;
    }
}

extern "C" void SpriteHandle_RecomputeCull(int h) {
    if (h != 0) {
        SpriteHandle *s = GetHandle(h);
        if (s->dirty) {
            int i;
            float maxY, maxX, minX, minY;
            s->UpdateClipFlags();
            minX = s->corner[0][0];
            minY = s->corner[0][1];
            maxX = minX;
            maxY = minY;
            for (i = 0; i < 4; i++) {
                float x = s->corner[i][0];
                float y;
                if (x < minX) {
                    minX = x;
                }
                if (maxX < x) {
                    maxX = x;
                }
                y = s->corner[i][1];
                if (y < minY) {
                    minY = y;
                }
                if (maxY < y) {
                    maxY = y;
                }
            }
            s->callbackOn = 1;
            if (640.0f < minX) {
                s->callbackOn = 0;
            }
            if (maxX < 0.0f) {
                s->callbackOn = 0;
            }
            if (480.0f < minY) {
                s->callbackOn = 0;
            }
            if (maxY < 0.0f) {
                s->callbackOn = 0;
            }
            s->dirty = 0;
        }
    }
}

extern "C" void SpriteHandle_SetActiveFlag(int h, unsigned char on) {
    if (h != 0) {
        GetHandle(h)->hasCallback = on;
    }
}

static inline ResEntry *FindResEntry(int id) {
    int key = ResourceTable_GetGroupKey(id);
    int i;
    for (i = 0; i < 600; i++) {
        if (key == g_spriteResSlots[i].group) {
            return &g_spriteResSlots[i];
        }
    }
    return 0;
}

extern "C" void SpriteLayer_SetResource(int h, int id) {
    if (h != 0) {
        SpriteHandle *s = &g_SpriteHandlePool[(h - 1) % 500];
        if (s->tevMode != 2 && s->resId != id && IsValidResourceId(id)) {
            ResEntry *e = FindResEntry(id);
            unsigned int slot;
            TEXDescriptor *d;
            float texW, texH;
            float iw, ih;
            if (e == 0) {
                if (!PreloadResource(id)) {
                    return;
                }
                e = FindResEntry(id);
            }
            s->baseResId = id;
            s->resId = id;
            slot = ResourceTable_GetSlotIndex(id);
            d = TEXGetPaletteEntry(e->palette, slot);
            s->texObj = &e->texObjs[slot];
            if (d->clut != 0) {
                s->tlut = &e->tlutObjs[slot];
            } else {
                s->tlut = 0;
            }
            s->texFmt = e->tlutNames[slot];
            ResourceTable_GetSizeXY(id, &s->texW, &s->texH);
            unsigned int texSlot = ResourceTable_GetSlotIndex(id);
            d = TEXGetPaletteEntry(e->palette, texSlot);
            texW = d->tex->width;
            texH = d->tex->height;
            ResourceTable_GetOffsetXY(id, &s->texUV[0][0], &s->texUV[0][1]);
            iw = 1.0f / texW;
            ih = 1.0f / texH;
            s->texUV[0][0] += 0.5f;
            s->texUV[0][1] += 0.5f;
            s->texUV[0][0] = iw * s->texUV[0][0];
            s->texUV[0][1] = ih * s->texUV[0][1];
            s->texUV[1][0] = iw * (s->texW - 1.0f) + s->texUV[0][0];
            s->texUV[1][1] = ih * (s->texH - 1.0f) + s->texUV[0][1];
            if (s->flip & 1) {
                float t = s->texUV[0][0];
                s->texUV[0][0] = s->texUV[1][0];
                s->texUV[1][0] = t;
            }
            if (s->flip & 2) {
                float t = s->texUV[0][1];
                s->texUV[0][1] = s->texUV[1][1];
                s->texUV[1][1] = t;
            }
            s->hasTex2 = 0;
            id = ResourceTable_GetChainNextId(id);
            if (id != -1) {
                ResEntry *e2 = FindResEntry(id);
                if (e2 == 0) {
                    PreloadResource(id);
                    e2 = FindResEntry(id);
                }
                if (e2 != 0) {
                    float w2, h2;
                    float uv[4];
                    float tw, th;
                    float iw2, ih2;
                    s->hasTex2 = 1;
                    s->resId2 = id;
                    unsigned int slot2 = ResourceTable_GetSlotIndex(id);
                    d = TEXGetPaletteEntry(e2->palette, slot2);
                    s->texObj2 = &e2->texObjs[slot2];
                    if (d->clut != 0) {
                        s->tlut2 = &e2->tlutObjs[slot2];
                    } else {
                        s->tlut2 = 0;
                    }
                    ResourceTable_GetSizeXY(id, &w2, &h2);
                    tw = d->tex->width;
                    th = d->tex->height;
                    ResourceTable_GetOffsetXY(id, &uv[0], &uv[1]);
                    uv[0] += 0.5f;
                    uv[1] += 0.5f;
                    iw2 = 1.0f / tw;
                    ih2 = 1.0f / th;
                    uv[0] = iw2 * uv[0];
                    uv[1] = ih2 * uv[1];
                    uv[2] = iw2 * (w2 - 1.0f) + uv[0];
                    uv[3] = ih2 * (h2 - 1.0f) + uv[1];
                    if (s->flip & 1) {
                        float t = uv[0];
                        uv[0] = uv[2];
                        uv[2] = t;
                    }
                    if (s->flip & 2) {
                        float t = uv[1];
                        uv[1] = uv[3];
                        uv[3] = t;
                    }
                    s->uv2[0][0] = uv[0];
                    s->uv2[0][1] = uv[1];
                    s->uv2[1][0] = uv[2];
                    s->uv2[1][1] = uv[3];
                }
            }
            s->dirty = 1;
        }
    }
}

extern "C" void SpriteHandle_SetCornerAlpha(int h, unsigned char a) {
    if (h != 0) {
        SpriteHandle *s = GetHandle(h);
        s->color[0] = (s->color[0] & 0xFFFFFF00) | a;
        s->color[1] = (s->color[1] & 0xFFFFFF00) | a;
        s->color[2] = (s->color[2] & 0xFFFFFF00) | a;
        s->color[3] = (s->color[3] & 0xFFFFFF00) | a;
    }
}

extern "C" void SpriteHandle_SetRGB(int h, unsigned char r, unsigned char g, unsigned char b) {
    if (h != 0) {
        SpriteHandle *s = GetHandle(h);
        s->color[0] = (s->color[0] & 0xFF) | (r << 24) | (g << 16) | (b << 8);
        s->color[1] = (s->color[1] & 0xFF) | (r << 24) | (g << 16) | (b << 8);
        s->color[2] = (s->color[2] & 0xFF) | (r << 24) | (g << 16) | (b << 8);
        s->color[3] = (s->color[3] & 0xFF) | (r << 24) | (g << 16) | (b << 8);
    }
}

extern "C" void SpriteHandle_SetUV(int h, float *uv) {
    if (h != 0) {
        SpriteHandle *s = GetHandle(h);
        s->hasUV = 1;
        s->uv[0] = uv[0];
        s->uv[1] = uv[1];
        s->uv[2] = uv[2];
        s->uv[3] = uv[3];
        s->uv[4] = uv[4];
        s->uv[5] = uv[5];
        s->dirty = 1;
    }
}

extern "C" void SpriteHandle_SetScale(int h, float x, float y) {
    if (h != 0) {
        SpriteHandle *s = GetHandle(h);
        if (s->scaleX != x || s->scaleY != y) {
            s->scaleX = x;
            s->scaleY = y;
            s->dirty = 1;
        }
    }
}

extern "C" void SpriteHandle_SetRot(int h, float r) {
    if (h != 0) {
        SpriteHandle *s = GetHandle(h);
        if (s->rot != r) {
            s->rot = r;
            s->dirty = 1;
        }
    }
}

extern "C" void SpriteHandle_SetPos(int h, float x, float y) {
    if (h != 0) {
        SpriteHandle *s = GetHandle(h);
        if (s->x != x || s->y != y) {
            s->x = x;
            s->y = y;
            s->dirty = 1;
        }
    }
}

/* Empty in the game; the scene destructors call it before they reset the
 * sprite handles. */
extern "C" void SpriteHandle_TeardownHook(void) {
}

extern "C" void SpriteHandle_DrawLayerMask(unsigned int mask) {
    int i;
    if (mask == 0) {
        return;
    }
    SpriteHandle_Begin2D(g_spriteCachedPosMode);
    for (i = 0; i < 8; i++) {
        if (mask & (1 << i)) {
            SpriteHandle_DrawLayer(i);
        }
    }
    GXSetChanCtrl(GX_COLOR0A0, 1, GX_SRC_VTX, GX_SRC_VTX, 1, GX_DF_CLAMP, GX_AF_NONE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(1);
    GXSetZMode(1, GX_LEQUAL, 1);
    GXSetScissor(g_spriteSavedGXState.scissor[0], g_spriteSavedGXState.scissor[1], g_spriteSavedGXState.scissor[2], g_spriteSavedGXState.scissor[3]);
    GXSetViewport(g_spriteSavedGXState.viewport[0], g_spriteSavedGXState.viewport[1], g_spriteSavedGXState.viewport[2], g_spriteSavedGXState.viewport[3], g_spriteSavedGXState.viewport[4], g_spriteSavedGXState.viewport[5]);
    GXSetProjectionv(g_spriteSavedGXState.proj);
    GXSetCullMode(g_spriteSavedGXState.cullMode);
    HSD_StateInvalidate(-1);
}

extern "C" void SpriteHandle_DrawSingleLayer(int type) {
    int t = type;
    if (type < 0 || type >= 8) {
        t = 0;
    }
    SpriteHandle_Begin2D(g_spriteCachedPosMode);
    SpriteHandle_DrawLayer(t);
    GXSetChanCtrl(GX_COLOR0A0, 1, GX_SRC_VTX, GX_SRC_VTX, 1, GX_DF_CLAMP, GX_AF_NONE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(1);
    GXSetZMode(1, GX_LEQUAL, 1);
    GXSetScissor(g_spriteSavedGXState.scissor[0], g_spriteSavedGXState.scissor[1], g_spriteSavedGXState.scissor[2], g_spriteSavedGXState.scissor[3]);
    GXSetViewport(g_spriteSavedGXState.viewport[0], g_spriteSavedGXState.viewport[1], g_spriteSavedGXState.viewport[2], g_spriteSavedGXState.viewport[3], g_spriteSavedGXState.viewport[4], g_spriteSavedGXState.viewport[5]);
    GXSetProjectionv(g_spriteSavedGXState.proj);
    GXSetCullMode(g_spriteSavedGXState.cullMode);
    HSD_StateInvalidate(-1);
}

extern "C" void SpriteHandle_DrawAllLayersThunk1(void) {
    SpriteHandle_DrawAllLayers();
}

extern "C" void SpriteHandle_DrawAllLayersThunk2(void) {
    SpriteHandle_DrawAllLayers();
}

extern "C" int SpriteHandle_CreateDefault(ResCtrl *ctrl, int layer) {
    return SpriteHandle_CreateEx(ctrl, layer, 1);
}

extern "C" unsigned char SpriteHandle_DrawOnce(ResCtrl *ctrl, int layer) {
    return SpriteHandle_CreateEx(ctrl, layer, 0) != 0;
}

inline SpriteNode *SpriteList::Alloc() {
    if (this->capacity <= this->count) {
        return 0;
    }
    SpriteNode *n = this->freeHead;
    if (n->prev != 0) {
        n->prev->next = n->next;
    }
    if (n->next != 0) {
        n->next->prev = n->prev;
    }
    if (this->freeHead == n) {
        this->freeHead = n->next;
    }
    if (this->freeTail == n) {
        this->freeTail = n->prev;
    }
    n->prev = 0;
    n->next = 0;
    if (this->tail != 0) {
        this->tail->next = n;
    }
    n->prev = this->tail;
    if (this->head == 0) {
        this->head = n;
    }
    this->tail = n;
    this->count++;
    return n;
}

static inline int MakeHandleId(int type, int idx) {
    return type * 500 + idx + 1;
}

extern "C" int SpriteHandle_CreateEx(ResCtrl *res, int type, unsigned char keep) {
    AccumTimer total(0);
    ScopedTimer timer(0xD);
    if (g_spriteList->count >= g_spriteList->capacity) {
        return 0;
    }
    if (res == 0) {
        return 0;
    }
    if (!keep && !res->IsOnScreen()) {
        return 0;
    }
    int id = res->resId;
    int resId = id;
    int baseId = id;
    if (res->mode == 2) {
        resId = 0x1B8C;
        baseId = 0x1B8C;
    }
    if (!IsValidResourceId(baseId)) {
        return 0;
    }
    ResourceTable_GetGroupKey(baseId);
    ResEntry *e = FindResEntry(resId);
    if (e == 0) {
        if (!PreloadResource(resId)) {
            return 0;
        }
        e = FindResEntry(resId);
    }
    SpriteNode *node = g_spriteList->Alloc();
    int index = node->index;
    SpriteHandle *h = &g_SpriteHandlePool[index];
    h->active = 1;
    h->type = type;
    h->next = -1;
    h->keep = keep;
    h->callback = 0;
    h->callbackArg = 0;
    h->baseResId = baseId;
    h->resId = resId;
    int slot = ResourceTable_GetSlotIndex(baseId);
    TEXDescriptor *d = TEXGetPaletteEntry(e->palette, slot);
    h->texObj = &e->texObjs[slot];
    if (d->clut != 0) {
        h->tlut = &e->tlutObjs[slot];
    } else {
        h->tlut = 0;
    }
    h->texFmt = e->tlutNames[slot];
    h->tevMode = res->mode;
    h->posMode = res->textMode != 0;
    h->posMode_026 = res->flag;
    h->x = res->x;
    h->y = res->y;
    h->z = res->z;
    h->rot = res->rotation;
    if (h->tevMode == 2) {
        h->texW = res->width;
        h->texH = res->height;
    } else {
        ResourceTable_GetSizeXY(baseId, &h->texW, &h->texH);
    }
    h->scaleX = res->scaleX;
    h->scaleY = res->scaleY;
    h->color[0] = res->colors[0];
    h->color[1] = res->colors[1];
    h->color[2] = res->colors[2];
    h->color[3] = res->colors[3];
    h->flip = 0;
    if (res->flipX) {
        h->flip |= 1;
    }
    if (res->flipY) {
        h->flip |= 2;
    }
    h->hasUV = 0;
    h->uv[0] = 1.0f;
    h->uv[1] = 0.0f;
    h->uv[2] = 0.0f;
    h->uv[3] = 0.0f;
    h->uv[4] = 1.0f;
    h->uv[5] = 0.0f;
    if (res->blendMode == 1) {
        h->blendType = 1;
        h->blendSrc = res->blendSrc;
        h->blendDst = res->blendDst;
    } else {
        h->blendType = 2;
        h->blendOp = res->blendOp;
    }
    h->UpdateClipFlags();
    if (h->tevMode != 2) {
        int slot0 = ResourceTable_GetSlotIndex(baseId);
        TEXDescriptor *d0 = TEXGetPaletteEntry(e->palette, slot0);
        float tw = d0->tex->width;
        float th = d0->tex->height;
        ResourceTable_GetOffsetXY(baseId, &h->texUV[0][0], &h->texUV[0][1]);
        float iw;
        float ih;
        h->texUV[0][0] += 0.5f;
        h->texUV[0][1] += 0.5f;
        iw = 1.0f / tw;
        ih = 1.0f / th;
        h->texUV[0][0] = iw * h->texUV[0][0];
        h->texUV[0][1] = ih * h->texUV[0][1];
        h->texUV[1][0] = iw * (h->texW - 1.0f) + h->texUV[0][0];
        h->texUV[1][1] = ih * (h->texH - 1.0f) + h->texUV[0][1];
        if (h->flip & 1) {
            float t = h->texUV[0][0];
            h->texUV[0][0] = h->texUV[1][0];
            h->texUV[1][0] = t;
        }
        if (h->flip & 2) {
            float t = h->texUV[0][1];
            h->texUV[0][1] = h->texUV[1][1];
            h->texUV[1][1] = t;
        }
    }
    if (res->chainId == -1) {
        res->chainId = ResourceTable_GetChainNextId(baseId);
    }
    h->hasTex2 = 0;
    if (h->tevMode != 2) {
        resId = res->chainId;
        if (resId != -1) {
            ResEntry *e2 = FindResEntry(resId);
            if (e2 == 0) {
                PreloadResource(resId);
                e2 = FindResEntry(resId);
            }
            if (e2 != 0) {
                float w2;
                float h2;
                float uv[2][2];
                h->hasTex2 = 1;
                h->resId2 = resId;
                int slot2 = ResourceTable_GetSlotIndex(resId);
                TEXDescriptor *d2 = TEXGetPaletteEntry(e2->palette, slot2);
                h->texObj2 = &e2->texObjs[slot2];
                if (d2->clut != 0) {
                    h->tlut2 = &e2->tlutObjs[slot2];
                } else {
                    h->tlut2 = 0;
                }
                ResourceTable_GetSizeXY(resId, &w2, &h2);
                float tw2 = d2->tex->width;
                float th2 = d2->tex->height;
                ResourceTable_GetOffsetXY(resId, &uv[0][0], &uv[0][1]);
                float iw2;
                float ih2;
                uv[0][0] += 0.5f;
                uv[0][1] += 0.5f;
                iw2 = 1.0f / tw2;
                ih2 = 1.0f / th2;
                uv[0][0] = iw2 * uv[0][0];
                uv[0][1] = ih2 * uv[0][1];
                uv[1][0] = iw2 * (w2 - 1.0f) + uv[0][0];
                uv[1][1] = ih2 * (h2 - 1.0f) + uv[0][1];
                if (res->flipX) {
                    float t = uv[0][0];
                    uv[0][0] = uv[1][0];
                    uv[1][0] = t;
                }
                if (res->flipY) {
                    float t = uv[0][1];
                    uv[0][1] = uv[1][1];
                    uv[1][1] = t;
                }
                h->uv2[0][0] = uv[0][0];
                h->uv2[0][1] = uv[0][1];
                h->uv2[1][0] = uv[1][0];
                h->uv2[1][1] = uv[1][1];
            }
        }
    }
    h->hasCallback = 1;
    if (!keep) {
        h->callbackOn = 1;
    } else {
        float maxY;
        float maxX;
        float minX = h->corner[0][0];
        float minY = h->corner[0][1];
        maxX = minX;
        maxY = minY;
        for (int i = 0; i < 4; i++) {
            float x = h->corner[i][0];
            if (x < minX) {
                minX = x;
            }
            if (maxX < x) {
                maxX = x;
            }
            float y = h->corner[i][1];
            if (y < minY) {
                minY = y;
            }
            if (maxY < y) {
                maxY = y;
            }
        }
        h->callbackOn = 1;
        if (640.0f < minX) {
            h->callbackOn = 0;
        }
        if (maxX < 0.0f) {
            h->callbackOn = 0;
        }
        if (480.0f < minY) {
            h->callbackOn = 0;
        }
        if (maxY < 0.0f) {
            h->callbackOn = 0;
        }
    }
    h->dirty = 0;
    return MakeHandleId(type, index);
}

extern "C" void SpriteHandle_GetResourceSize(int id, float *x, float *y) {
    if (!IsValidResourceId(id)) {
        float v = 0.0f;
        *y = v;
        *x = v;
    } else {
        ResourceTable_GetSizeXY(id, x, y);
    }
}

extern "C" void ResEntry_ReleaseAll(void) {
    int i;
    for (i = 0; i < 600; i++) {
        ResEntry *e = &g_spriteResSlots[i];
        if (e->palette != 0 && e->id < 0x2B00) {
            TEXReleasePalette(&e->palette);
        }
        MemoryManager_Free(e->texObjs);
        MemoryManager_Free(e->tlutObjs);
        MemoryManager_Free(e->tlutNames);
        e->id = 0;
        e->group = -1;
        e->palette = 0;
        e->count = 0;
        e->texObjs = 0;
        e->tlutObjs = 0;
        e->tlutNames = 0;
        g_spriteResRefCounts[i] = 0;
    }
}

/*
 * ReleaseResource is a self-recursive inline: MWCC expands it into itself three
 * levels deep and only calls itself at the fourth. SpriteResId_Resolve (an
 * identity) and ResEntry_Release (the slot release, defined above) hit the
 * depth limit in the inner levels and are called there.
 * PreloadResource (0x80120D80) is the same pattern. Both are ordinary
 * functions that -inline auto expands into themselves.
 */
extern "C" int ReleaseResource(int id) {
    int a = SpriteResId_Resolve(id);
    int n = ResourceTable_GetChainNextId(a);
    if (n != -1) {
        ReleaseResource(n);
    }
    int key = ResourceTable_GetGroupKey(SpriteResId_Resolve(a));
    ResEntry *e = g_spriteResSlots;
    for (int i = 0; i < 600; e++, i++) {
        if (key == e->group) {
            g_spriteResRefCounts[i]--;
            if (g_spriteResRefCounts[i] == 0) {
                ResEntry_Release(&g_spriteResSlots[i]);
            }
            return 1;
        }
    }
    return 0;
}

extern "C" unsigned char PreloadResource(int id) {
    int a = SpriteResId_Resolve(id);
    if (!IsValidResourceId(a)) {
        return 0;
    }
    int n = ResourceTable_GetChainNextId(a);
    if (n != -1) {
        PreloadResource(n);
    }
    int key = ResourceTable_GetGroupKey(a);
    int i;
    for (i = 0; i < 600; i++) {
        if (key == g_spriteResSlots[i].group) {
            g_spriteResRefCounts[i]++;
            return 1;
        }
    }
    for (i = 0; i < 600; i++) {
        if (g_spriteResSlots[i].group == -1) {
            unsigned char ok = ResourceSlot_Load(&g_spriteResSlots[i], id);
            if (ok == 1) {
                g_spriteResRefCounts[i]++;
            }
            return ok;
        }
    }
    return 0;
}

extern "C" void SpriteHandlePool_GC(void) {
    SpriteNode *n = g_spriteList->head;
    while (n != 0) {
        SpriteNode *next = n->next;
        g_SpriteHandlePool[n->index].released = 0;
        SpriteHandle *h = &g_SpriteHandlePool[n->index];
        if (!h->keep) {
            h->active = 0;
            SpriteList *l = g_spriteList;
            if (n->prev != 0) {
                n->prev->next = n->next;
            }
            if (n->next != 0) {
                n->next->prev = n->prev;
            }
            if (l->head == n) {
                l->head = n->next;
            }
            if (l->tail == n) {
                l->tail = n->prev;
            }
            n->prev = 0;
            n->next = 0;
            if (l->freeTail != 0) {
                l->freeTail->next = n;
            }
            n->prev = l->freeTail;
            if (l->freeHead == 0) {
                l->freeHead = n;
            }
            l->freeTail = n;
            l->count--;
        }
        n = next;
    }
}

extern "C" void SpriteHandle_ResetAll(void) {
    ScopedTimer timer(0xD);
    ResEntry_ReleaseAll();
    g_spriteList->Clear();
}

extern "C" void SpriteHandle_InitSystem(void) {
    g_spriteList = new SpriteList(500);
    SpriteHandle_ResetAll();
    g_nextTlutName = 0;
    DisplayBuffers_Reset();
}

void SpriteHandle::UpdateClipFlags() {
    float sx;
    float sy;
    int i;
    ResourceTable_GetScaleXY(this->resId, &sx, &sy);
    signed char kind = ResourceTable_GetFlagsByte(this->resId);
    this->uvFlip = 0;
    if (this->scaleX < 0.0f) {
        this->uvFlip |= 1;
    }
    if (this->scaleY < 0.0f) {
        this->uvFlip |= 2;
    }
    float w = sx * (this->texW * (float)__fabs(this->scaleX));
    float h = sy * (this->texH * (float)__fabs(this->scaleY));
    float cs = LUT_Cosine(this->rot);
    float sn = LUT_Sine(this->rot);
    if (kind == 9) {
        float c9[4][2] = { { -0.5f, 0.5f }, { -0.5f, -0.5f }, { 0.5f, -0.5f }, { 0.5f, 0.5f } };
        for (i = 0; i < 4; i++) {
            this->corner[i][0] = sn * (w * c9[i][0]) - cs * (h * c9[i][1]);
            this->corner[i][1] = cs * (w * c9[i][0]) + sn * (h * c9[i][1]);
            if (this->posMode_026 == 1) {
                this->corner[i][0] += this->x;
                this->corner[i][1] += this->y;
            } else {
                this->corner[i][0] += this->texW / 2.0f + this->x;
                this->corner[i][1] += this->texH / 2.0f + this->y;
            }
        }
    } else if (this->hasUV) {
        float cm[4][2] = { { -0.5f, 0.5f }, { -0.5f, -0.5f }, { 0.5f, -0.5f }, { 0.5f, 0.5f } };
        for (i = 0; i < 4; i++) {
            float xx = w * cm[i][0];
            float yy = h * cm[i][1];
            this->corner[i][0] = xx * this->uv[0] + yy * this->uv[1] + this->uv[2];
            this->corner[i][1] = xx * this->uv[3] + yy * this->uv[4] + this->uv[5];
        }
    } else {
        float cb[4][2] = { { 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f } };
        float off[9][2] = {
            { 0.0f, 0.0f }, { -0.5f, 0.0f }, { -1.0f, 0.0f },
            { 0.0f, -0.5f }, { -0.5f, -0.5f }, { -1.0f, -0.5f },
            { 0.0f, -1.0f }, { -0.5f, -1.0f }, { -1.0f, -1.0f },
        };
        float *o = off[kind];
        for (i = 0; i < 4; i++) {
            float xx = w * cb[i][0];
            float yy = h * cb[i][1];
            xx += w * o[0];
            yy += h * o[1];
            this->corner[i][0] = xx * sn - yy * cs;
            this->corner[i][1] = xx * cs + yy * sn;
            this->corner[i][0] += this->x;
            this->corner[i][1] += this->y;
        }
    }
}

static inline void SortPair(float &a, float &b) {
    if (a > b) {
        float t = a;
        a = b;
        b = t;
    }
}

#define SH_LIST_PART 1
#include "src/game/SpriteHandle_lists.inc"
#undef SH_LIST_PART

unsigned char ResCtrl::IsOnScreen() {
    int id;
    float sx;
    float sy;
    float w;
    float h;
    float minX;
    float maxX;
    float minY;
    float maxY;
    float c;
    float sn;
    float hh;
    float hw;
    float ex;
    float ey;
    float x;
    float y;

    id = 0x1B8C;
    if (this->mode != 2) {
        id = this->resId;
    }
    sx = this->scaleX;
    sy = this->scaleY;
    w = this->width;
    h = this->height;
    if (this->resId != 2) {
        ResourceTable_GetSizeXY(id, &w, &h);
    }
    x = this->x;
    y = this->y;
    minX = x;
    maxX = x;
    minY = y;
    maxY = y;
    c = LUT_Cosine(this->rotation);
    sn = LUT_Sine(this->rotation);
    hw = w * sx;
    hh = h * sy;
    ex = 0.5f * (sn * hw - c * hh);
    ey = 0.5f * (c * hw + sn * hh);
    if (!this->flag) {
        minX += 0.5f * hw;
        minY += 0.5f * hh;
        maxX += 0.5f * hw;
        maxY += 0.5f * hh;
    }
    minX -= ex;
    maxX += ex;
    minY -= ey;
    maxY += ey;
    SortPair(minX, maxX);
    SortPair(minY, maxY);
    if (minX >= 640.0f || maxX < 0.0f) {
        return 0;
    }
    if (minY >= 480.0f || maxY < 0.0f) {
        return 0;
    }
    return 1;
}

extern "C" void ResCtrl_Clear(ResCtrl *r) {
    r->Reset();
}

extern "C" ResCtrl *ResCtrl_Init(ResCtrl *r) {
    r->Reset();
    return r;
}

/* Assumed: the linker dropped the functions that used the two list arrays.
 * What is left of them in main.dol: the out-of-line erase(iterator) of a
 * pointer list, list destructors with the range erase expanded in place,
 * and a static initializer filed behind <list>'s functions (the last
 * template function generated came from another header, as an insert's
 * does). docs/thread_tips.md "SpriteHandle.cpp: C++ throughout". */
void SpriteLists_Add(int k, int v) {
    g_spriteLists[k].push_back(v);
}

void SpriteListHolder_Add(int k, void *p) {
    g_spriteListHolder.lists[k].push_back(p);
}

void SpriteListHolder_Remove(int k, void *p) {
    std::list<void *> &l = g_spriteListHolder.lists[k];
    for (std::list<void *>::iterator it = l.begin(); it != l.end(); ++it) {
        if (*it == p) {
            l.erase(it);
            break;
        }
    }
}

void SpriteLists_Clear(void) {
    int i;
    for (i = 0; i < 8; i++) {
        g_spriteLists[i].clear();
    }
    for (i = 0; i < 16; i++) {
        g_spriteListHolder.lists[i].clear();
    }
}

/* SpriteHandle_DrawDefault copies this table of texture coordinates (which
 * corner of the texture each vertex takes, per flip mode). Defined last: its
 * place in .rodata is after the clip tables of SpriteHandle::UpdateClipFlags. */
extern "C" const SpriteUVTable g_spriteUVTable = { { { {0, 1}, {0, 0}, {1, 0}, {1, 1} }, { {1, 0}, {1, 1}, {0, 1}, {0, 0} }, { {0, 0}, {0, 1}, {1, 1}, {1, 0} }, { {1, 1}, {1, 0}, {0, 0}, {0, 1} } } };
/* ASSUMED: a debug print nothing calls (the linker drops it); only its two
 * format strings are left in the target, after the table, kept by "active:"
 * renames in tools/extab_user_renames.json. */
extern "C" void OSReport(const char *fmt, ...);
static void SpriteHandle_DebugReport(int id, float x, float y, float rot, int line, const char *file)
{
    OSReport("id:%d, pos:%f,%f rot:%f", id, x, y, rot);
    OSReport("File = %4d : %s", line, file);
}
