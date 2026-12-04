/*
 * Sprite handle TU, 0x8011D890..0x801223E8: texture slot loading
 * (Resource_LoadTexUV, ResEntry_Release, ResourceSlot_Load,
 * ResourceSlot_Clear), the handle pool's draw functions and the handle API.
 * One float pool (0x806D6D88..) proves the four former units are one file.
 * Most of the file is C; the parts that need classes are C++ regions.
 */
/* ---- texture UV loading ---- */
#pragma push
#pragma use_lmw_stmw on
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
extern int ResourceTable_GetSlotIndex(int id);
extern void ResourceTable_GetSizeXY(int id, float *x, float *y);
extern int ResourceTable_GetGroupKey(int id);
extern void ResourceTable_GetOffsetXY(int id, float *x, float *y);
extern int ResourceTable_GetChainNextId(int id);
extern TEXDescriptor *TEXGetPaletteEntry(void *palette, unsigned int index);
extern void GXLoadTlut(GXTlutObj *obj, unsigned int name);
extern void GXLoadTexObj(GXTexObj *obj, int map);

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

int Resource_LoadTexUV(int id, float *uv, float *uv2)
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
    GXLoadTexObj(&slot->texObjs[idx], 0);
    ResourceTable_GetOffsetXY(id, &uv[0], &uv[1]);
    fx = 1.0f / w;
    fy = 1.0f / h;
    uv[0] += 0.5f;
    uv[0] += 0.5f;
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
        GXLoadTexObj(&slot->texObjs[idx], 1);
        if (uv2) {
            ResourceTable_GetOffsetXY(next, &uv2[0], &uv2[1]);
            fx = 1.0f / w;
            fy = 1.0f / h;
            uv2[0] += 0.5f;
            uv2[0] += 0.5f;
            uv2[0] = fx * uv2[0];
            uv2[1] = fy * uv2[1];
            uv2[2] = fx * (sx - 1.0f) + uv2[0];
            uv2[3] = fy * (sy - 1.0f) + uv2[1];
        }
    }
    return 1;
}
#pragma pop

/* ---- resource slots ---- */
#pragma push
#pragma use_lmw_stmw on
/*
 * 0x8011DC20..0x8011DF98: ResourceSlot, a loaded texture palette (TPL) with
 * one GXTexObj per texture, a GXTlutObj per CI texture and the TLUT slot it
 * was assigned. Ids from 0x2B00 up name display buffers instead of files.
 */
#include "game/types/GXTexObj.h"

#include "game/types/GXTlutObj.h"

extern void GXInitTlutObj(GXTlutObj *obj, void *lut, unsigned int fmt, unsigned short n);
extern void GXInitTexObj(GXTexObj *obj, void *image, unsigned short w, unsigned short h, unsigned int fmt,
                         unsigned int wrapS, unsigned int wrapT, unsigned char mipmap);
extern void GXInitTexObjCI(GXTexObj *obj, void *image, unsigned short w, unsigned short h, unsigned int fmt,
                           unsigned int wrapS, unsigned int wrapT, unsigned char mipmap, unsigned int tlut);
extern void GXInitTexObjLOD(GXTexObj *obj, unsigned int minFilt, unsigned int magFilt, float minLOD, float maxLOD,
                            float lodBias, unsigned char clamp, unsigned char edgeLOD, unsigned int aniso);

#include "game/types/TEXHeader.h"

typedef struct CLUTHeader {
    unsigned short numEntries;
    unsigned char pad[2];
    unsigned int format;
    void *data;
} CLUTHeader;

#include "game/types/TEXDescriptor.h"

#include "game/types/TEXPalette.h"

#include "game/types/ResourceSlot.h"

extern void TEXReleasePalette(TEXPalette **palette);
extern void TEXLoadPalette_Retry(TEXPalette **palette, const char *path);
extern const char *ResourceTable_GetFilePathPtr(int id);
extern TEXPalette *DisplayBuffer_GetByIndex(int index);
extern void *AllocArray(unsigned int size);
extern void MemoryManager_Free(void *p);

extern signed char g_nextTlutName;

/* Stub_NoOp_80121c34 is an identity inline; ReleaseResource (below) inlines
 * this function into itself's levels and calls the stub out of line where the
 * depth runs out. */
#pragma cplusplus on
extern "C" inline int Stub_NoOp_80121c34(int x) { return x; }
#pragma cplusplus reset

void ResEntry_Release(ResourceSlot *slot) {
    if (slot->palette && Stub_NoOp_80121c34(slot->id) < 0x2B00) {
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
                    tdp->tex->lodBias, 0, tdp->tex->edgeLODEnable, 0);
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
                    tdp->tex->lodBias, 0, tdp->tex->edgeLODEnable, 0);
}

/* ASSUMED: two compiled-out assertions. Nothing of them is left in the code,
 * but the inliner counts the empty statements, and with them this function is
 * too heavy for PreloadResource (below) to inline: the target calls it out of
 * line at all four of PreloadResource's self-inlined levels. Two or more
 * anywhere in the function give that; what was asserted is not recoverable
 * (docs/thread_tips.md, "Sprite handle TU"). */
#define RESSLOT_ASSERT(cond) ((void)0)
#pragma push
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
    slot->texObjs = AllocArray(slot->count << 5);
    slot->tlutObjs = AllocArray(slot->count * 0xC);
    slot->tlutNames = AllocArray(slot->count);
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
#pragma pop

void ResourceSlot_Clear(ResourceSlot *slot) {
    slot->id = -1;
    slot->group = -1;
    slot->palette = 0;
    slot->count = 0;
    slot->texObjs = 0;
    slot->tlutObjs = 0;
    slot->tlutNames = 0;
}
#pragma pop

/* ---- handle pool drawing ---- */
#include "game/types/c_region.h"
C_REGION_BEGIN
/*
 * 0x8011DF98..0x8011EB1C: sprite handle pool. Drawing a handle runs its draw
 * callback (or the default quad), frees a one-frame handle's pool slot and
 * walks the chain of linked handles (the self-recursion is inlined four
 * levels deep). SpriteHandle_DrawLayer draws every live handle of one type
 * under the frame profiler.
 */
C_REGION_END
#pragma cplusplus on
extern "C" {
void GXBegin(int type, int vtxfmt, unsigned short nverts);
void GXClearVtxDesc(void);
void GXSetAlphaCompare(int comp0, unsigned char ref0, int op, int comp1, unsigned char ref1);
void GXSetBlendMode(int type, int src, int dst, int op);
void GXSetChanCtrl(int chan, unsigned char enable, int amb, int mat, unsigned int mask, int diff, int attn);
void GXSetCullMode(int mode);
void GXSetNumChans(unsigned char n);
void GXSetNumTevStages(unsigned char n);
void GXSetNumTexGens(unsigned char n);
void GXSetProjectionv(const float *p);
void GXSetScissor(unsigned int left, unsigned int top, unsigned int wd, unsigned int ht);
void GXSetTevAlphaIn(int stage, int a, int b, int c, int d);
void GXSetTevAlphaOp(int stage, int op, int bias, int scale, unsigned char clamp, int reg);
void GXSetTevColorIn(int stage, int a, int b, int c, int d);
void GXSetTevColorOp(int stage, int op, int bias, int scale, unsigned char clamp, int reg);
void GXSetTevOp(int stage, int mode);
void GXSetTevOrder(int stage, int coord, int map, int color);
void GXSetTexCoordGen2(int dst, int func, int src, unsigned int mtx, unsigned char normalize, unsigned int ptmtx);
void GXSetViewport(float x, float y, float w, float h, float nearz, float farz);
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
volatile SHWGPipe GXWGFifo : 0xCC008000;
static inline void GXPosition2f32(float x, float y) { GXWGFifo.f32 = x; GXWGFifo.f32 = y; }
static inline void GXPosition3f32(float x, float y, float z) { GXWGFifo.f32 = x; GXWGFifo.f32 = y; GXWGFifo.f32 = z; }
static inline void GXTexCoord2f32(float s, float t) { GXWGFifo.f32 = s; GXWGFifo.f32 = t; }
static inline void GXColor1u32(unsigned int c) { GXWGFifo.u32 = c; }

extern "C" {
extern const float lbl_806D6D98;
extern const float lbl_806D6D9C;
extern float g_spriteProfileTimes[];
}

/* This part keeps its own view of the pool entries (types/SpriteHandle.h
 * spells several fields differently). */
#include "game/types/SpriteHandle.h"
extern "C" SpriteHandle g_SpriteHandlePool[];
#define SpriteHandle SpriteHandlePoolView
#define POOL_ENTRY(i) (&((SpriteHandlePoolView *)g_SpriteHandlePool)[i])
typedef struct SpriteHandle {
    signed char active;
    char pad1[3];
    int type;
    int next;
    unsigned char keep;
    unsigned char released;
    char padE[0x14 - 0xE];
    void *texObj;
    void *tlut;
    char pad1C[0x24 - 0x1C];
    signed char tevMode;
    unsigned char posMode;
    char pad26[0x30 - 0x26];
    float z;
    char pad34[0x48 - 0x34];
    signed char uvFlip;
    char pad49[0x64 - 0x49];
    unsigned int color[4];
    char pad74[4];
    int blendType;
    int blendSrc;
    int blendDst;
    int blendOp;
    float corner[4][2];
    float uv[2][2];
    unsigned char hasTex2;
    char padB9[0xC0 - 0xB9];
    void *texObj2;
    void *tlut2;
    float uv2[2][2];
    unsigned char hasCallback;
    unsigned char callbackOn;
    char padDA[2];
    void (*callback)(void *arg);
    void *callbackArg;
} SpriteHandle;

extern "C" {
extern int g_spriteHandleTypeCounts[];
}

#include "game/types/SpriteNode.h"

#include "game/types/size_t.h"
#include "game/types/SpriteNode.h"
void *operator new(size_t size);
void *operator new[](size_t size);
void operator delete(void *p) throw();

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
};

extern "C" SpriteList *g_spriteList;

#include "game/types/ScopedTimer.h"

#define SH_LIST_PART 0
#include "src/game/SpriteHandle_lists.inc"
#undef SH_LIST_PART

struct SpriteUVTable {
    int idx[4][4][2];
};

#include "game/types/SavedGXState.h"

extern "C" {
void SpriteHandle_Begin2D(unsigned char a);
void HSD_StateInvalidate(int state);
extern unsigned char g_spriteCachedPosMode;
extern unsigned char g_spriteCachedTevMode;
extern unsigned int g_spriteCachedTexObj;
extern unsigned int g_spriteCachedTexObj2;
extern unsigned char g_spriteCachedUseTex2;
extern const SpriteUVTable SpriteHandlePool_rodata_803325D0;
extern SavedGXState SpriteHandle_bss_806573A0;
void SpriteHandle_DrawDefault(SpriteHandle *h);
}

extern "C" void SpriteHandle_Draw(SpriteHandle *h) {
    if (h && h->active && !h->released) {
        if (h->hasCallback == 1 && h->callbackOn == 1) {
            if (h->callback) {
                h->callback(h->callbackArg);
            } else {
                SpriteHandle_DrawDefault(h);
            }
        }
        h->released = 1;
        if (!h->keep) {
            h->active = 0;
            g_spriteHandleTypeCounts[h->type]--;
        }
        if (h->next != -1) {
            SpriteHandle_Draw(POOL_ENTRY(h->next));
        }
    }
}

#pragma use_lmw_stmw on
extern "C" void SpriteHandle_DrawDefault(SpriteHandle *h) {
    int is3D = 0;
    int useColor = 0;
    int useTex = 0;
    int useTex2 = 0;
    int modeChanged = 0;
    int tevChanged = 0;
    SpriteUVTable tbl = SpriteHandlePool_rodata_803325D0;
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
        GXSetChanCtrl(4, 1, 1, 1, 1, 2, 2);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
        GXSetZCompLoc(1);
        GXSetZMode(1, 3, 1);
        GXSetScissor(SpriteHandle_bss_806573A0.scissor[0], SpriteHandle_bss_806573A0.scissor[1], SpriteHandle_bss_806573A0.scissor[2], SpriteHandle_bss_806573A0.scissor[3]);
        GXSetViewport(SpriteHandle_bss_806573A0.viewport[0], SpriteHandle_bss_806573A0.viewport[1], SpriteHandle_bss_806573A0.viewport[2],
            SpriteHandle_bss_806573A0.viewport[3], SpriteHandle_bss_806573A0.viewport[4], SpriteHandle_bss_806573A0.viewport[5]);
        GXSetProjectionv(SpriteHandle_bss_806573A0.proj);
        GXSetCullMode(SpriteHandle_bss_806573A0.cullMode);
        HSD_StateInvalidate(-1);
        SpriteHandle_Begin2D(h->posMode);
    }
    GXSetBlendMode(h->blendType, h->blendSrc, h->blendDst, h->blendOp);

    if (tevChanged) {
        if (useTex2) {
            GXSetNumTexGens(2);
            GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
            GXSetTexCoordGen2(1, 1, 5, 0x3C, 0, 0x7D);
        } else if (useTex) {
            GXSetNumTexGens(1);
            GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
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
        GXSetTevOrder(0, coord, map, useColor ? 4 : 0xFF);
        if (useTex2) {
            GXSetTevOrder(1, 1, 1, 0xFF);
        }
        switch (h->tevMode) {
        case 1:
            GXSetTevOp(0, 3);
            break;
        case 2:
            GXSetTevOp(0, 4);
            break;
        case 3:
            GXSetTevColorIn(0, 8, 9, 0xB, 0xA);
            GXSetTevColorOp(0, 0, 0, 0, 1, 0);
            break;
        case 4:
            GXSetTevColorIn(0, 8, 0xF, 0xF, 0xA);
            GXSetTevColorOp(0, 0, 0, 0, 1, 0);
            break;
        default:
            GXSetTevOp(0, 0);
            break;
        }
        if (useTex2) {
            GXSetTevColorIn(1, 0, 0xF, 0xF, 0xF);
            GXSetTevColorOp(1, 0, 0, 0, 1, 0);
            GXSetTevAlphaIn(1, 7, 4, 0, 7);
            GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
        }
    }

    if (tevChanged || modeChanged) {
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        if (!is3D) {
            GXSetVtxAttrFmt(0, 9, 0, 4, 0);
        } else {
            GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        }
        if (useColor) {
            GXSetVtxDesc(0xB, 1);
            GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
        }
    }
    if (useTex) {
        if (h->texObj != (void *)g_spriteCachedTexObj) {
            if (h->tlut != 0) {
                GXLoadTlut((GXTlutObj *)h->tlut, 0);
            }
            GXLoadTexObj((GXTexObj *)h->texObj, 0);
            g_spriteCachedTexObj = (unsigned int)h->texObj;
        }
        if (tevChanged || modeChanged) {
            GXSetVtxDesc(0xD, 1);
            GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
        }
    }
    if (useTex2) {
        if (h->tlut2 != 0) {
            GXLoadTlut((GXTlutObj *)h->tlut2, 1);
        }
        GXLoadTexObj((GXTexObj *)h->texObj2, 1);
        g_spriteCachedTexObj2 = (unsigned int)h->texObj2;
        GXSetVtxDesc(0xE, 1);
        GXSetVtxAttrFmt(0, 0xE, 1, 4, 0);
    }

    GXBegin(0x80, 0, 4);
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
            GXTexCoord2f32(h->uv[tbl.idx[h->uvFlip][i][0]][0], h->uv[tbl.idx[h->uvFlip][i][1]][1]);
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
            SpriteHandle_Draw(h);
        }
    }
}
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#undef SpriteHandle
#undef POOL_ENTRY

/* ---- handle API ---- */
#pragma cplusplus on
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
extern "C" void MemoryManager_TimedFree(void *p);

#include "game/types/Vec3.h"

#include "game/types/LNode.h"

#include "game/types/LList.h"



#include "game/types/ResCtrl.h"

#include "game/types/SpriteHandle.h"

extern "C" {
void GXSetCullMode(int);
void GXSetProjectionv(const float *p);
void GXSetScissor(unsigned int, unsigned int, unsigned int, unsigned int);
void GXSetViewport(float, float, float, float, float, float);
void HSD_StateInvalidate(int);
void SpriteHandle_DrawLayer(int type);
extern unsigned char g_spriteCachedPosMode;
extern SavedGXState SpriteHandle_bss_806573A0;
void C_MTXLookAt(float (*)[4], const Vec3 *, const Vec3 *, const Vec3 *);
void C_MTXOrtho(float (*)[4], float, float, float, float, float, float);
void GXGetCullMode(int *);
void GXGetProjectionv(float *);
void GXGetScissor(unsigned int *, unsigned int *, unsigned int *, unsigned int *);
void GXGetViewportv(float *);
void GXLoadPosMtxImm(float (*)[4], unsigned int);
void GXSetCurrentMtx(unsigned int);
void GXSetProjection(float (*)[4], int);
extern float g_glyphClipMaxX;
extern float g_glyphClipMaxY;
extern const float g_glyphClipMinXY;
extern const float lbl_806D6D8C;
extern const float lbl_806D6DAC;
extern const float lbl_806D6DB0;
extern const float lbl_806D6DB4;
extern const float lbl_806D6DB8;
extern const float lbl_806D6DBC;
extern const float lbl_806D6DC0;
extern const float lbl_806D6DC4;
extern const float lbl_806D6DC8;
extern const float lbl_806D6DCC;
extern const float lbl_806D6DD0;
extern unsigned int SpriteHandle_bss_80657360[];
extern SpriteHandle g_SpriteHandlePool[];
unsigned char IsValidResourceId(int id);
int ResourceTable_GetChainNextId(int id);
int ResourceTable_GetGroupKey(int id);
void ResourceTable_GetOffsetXY(int id, float *x, float *y);
void ResourceTable_GetSizeXY(int id, float *x, float *y);
int ResourceTable_GetSlotIndex(int id);
TEXDescriptor *TEXGetPaletteEntry(void *pal, unsigned int idx);
extern const float lbl_806D6D88;
extern unsigned int lbl_806D6D90;
extern ResEntry g_spriteResSlots[600];
extern SpriteList *g_spriteList;
extern const float lbl_806D6D98;
extern const float lbl_806D6D9C;
extern float g_spriteProfileTimes[];
void MemoryManager_Free(void *p);
extern int g_spriteResRefCounts[600];
extern void Alloc();
void MemoryManager_TimedFree(void *p);
void DisplayBuffers_Reset(void);
float LUT_Cosine(float);
float LUT_Sine(float);
signed char ResourceTable_GetFlagsByte(int id);
void ResourceTable_GetScaleXY(int id, float *x, float *y);
extern unsigned int SpriteHandle_rodata_80332528[];
void *memset(void *p, int c, unsigned long n);
void __destroy_arr(void *, void *, unsigned long, unsigned long);
void DoublyLinkedList_Init(void *);
extern unsigned int SpriteHandle_bss_80657234[];
void __construct_array(void *, void *, void *, unsigned long, unsigned long);
void *__register_global_object(void *, void *, void *);
extern unsigned int SpriteHandle_bss_80657228[];
/* .bss 0x80657228..0x80677C38 is owned by this unit (definition order). */
unsigned int SpriteHandle_bss_80657228[3];
unsigned int SpriteHandle_bss_80657234[0x18];
unsigned int lbl_80657294[3];
unsigned int lbl_806572A0[0x30];
unsigned int SpriteHandle_bss_80657360[0x10];
SavedGXState SpriteHandle_bss_806573A0;
ResEntry g_spriteResSlots[600];
int g_spriteResRefCounts[600];
SpriteHandle g_SpriteHandlePool[500];
void SpriteHandle_DrawAllLayers(void);
void SpriteHandle_Begin2D(unsigned char a);
void SpriteHandle_RecomputeCull(int h);
void SpriteLayer_SetResource(int h, int id);
void SpriteHandle_DrawLayerMask(unsigned int mask);
void SpriteHandle_DrawSingleLayer(int type);
int SpriteHandle_CreateEx(ResCtrl *a, int b, unsigned char c);
void ResEntry_ReleaseAll(void);
int ReleaseResource(int id);
unsigned char PreloadResource(int id);
void SpriteHandlePool_GC(void);
void SpriteHandle_ResetAll(void);
void SpriteHandle_InitSystem(void);
void SpriteHandle_UpdateClipFlags(SpriteHandle *s);
int Stub_NoOp_80121c34(int x);
unsigned char ResCtrl_IsOnScreen(ResCtrl *r);
void ResCtrl_Clear(ResCtrl *r);
ResCtrl *ResCtrl_Init(ResCtrl *r);
void *LListImpArray16_Destroy(void *self, short flag);
LList *LListImp_Delete(LList *l, short flag);
struct LIter;
struct LListImp;
void LListImp_Erase(LIter *ret, LListImp *l, LIter *it);
LListImp *LListImp_Init(LListImp *l);
void LListArray8_Destroy(void);
LList *LList_Delete(LList *l, short flag);
LListImp *LList_Init(LListImp *l);
void LListImp_Reset(LListImp *l);
void __sinit_SpriteHandle_cpp(void);


}

#include "game/types/ScopedTimer.h"


inline void SpriteList_Release(SpriteList *l, SpriteNode *n) {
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

inline void SpriteList_Clear(SpriteList *l) {
    if (l->count != 0) {
        SpriteNode *n = l->head;
        while (n != 0) {
            SpriteNode *next = n->next;
            SpriteList_Release(l, n);
            n = next;
        }
    }
}

static inline void ResCtrl_Reset(ResCtrl *r) {
    r->resId = -1;
    r->chainId = -1;
    r->mode = 0;
    r->textMode = 0;
    r->flag = 1;
    r->z = 0.0f;
    r->y = 0.0f;
    r->x = 0.0f;
    r->height = 1.0f;
    r->width = 1.0f;
    r->rotation = 0.0f;
    r->scaleY = 1.0f;
    r->scaleX = 1.0f;
    r->flipY = 0;
    r->flipX = 0;
    r->blendMode = 1;
    r->blendSrc = 4;
    r->blendDst = 5;
    r->blendOp = 0xF;
    memset(r->colors, -1, 0x10);
}

static inline SpriteHandle *GetHandle(int h) {
    return &g_SpriteHandlePool[(h - 1) % 500];
}

#pragma auto_inline off
extern "C" void SpriteHandle_DrawAllLayers(void) {
    int i;
    SpriteHandle_Begin2D(g_spriteCachedPosMode);
    for (i = 0; i < 8; i++) {
        SpriteHandle_DrawLayer(i);
    }
    GXSetChanCtrl(4, 1, 1, 1, 1, 2, 2);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZCompLoc(1);
    GXSetZMode(1, 3, 1);
    GXSetScissor(SpriteHandle_bss_806573A0.scissor[0], SpriteHandle_bss_806573A0.scissor[1], SpriteHandle_bss_806573A0.scissor[2], SpriteHandle_bss_806573A0.scissor[3]);
    GXSetViewport(SpriteHandle_bss_806573A0.viewport[0], SpriteHandle_bss_806573A0.viewport[1], SpriteHandle_bss_806573A0.viewport[2], SpriteHandle_bss_806573A0.viewport[3], SpriteHandle_bss_806573A0.viewport[4], SpriteHandle_bss_806573A0.viewport[5]);
    GXSetProjectionv(SpriteHandle_bss_806573A0.proj);
    GXSetCullMode(SpriteHandle_bss_806573A0.cullMode);
    HSD_StateInvalidate(-1);
}
#pragma auto_inline reset

extern "C" void SpriteHandle_Begin2D(unsigned char a) {
    float proj[4][4];
    float view[3][4];
    Vec3 pos;
    Vec3 up;
    Vec3 at;
    float n;
    float f;
    int i;

    g_spriteCachedPosMode = a;
    GXSetZCompLoc(0);
    if (a == 1) {
        GXSetZMode(1, 3, 1);
    } else {
        GXSetZMode(0, 7, 1);
    }
    GXGetCullMode(&SpriteHandle_bss_806573A0.cullMode);
    GXGetProjectionv(SpriteHandle_bss_806573A0.proj);
    GXGetViewportv(SpriteHandle_bss_806573A0.viewport);
    GXGetScissor(&SpriteHandle_bss_806573A0.scissor[0], &SpriteHandle_bss_806573A0.scissor[1], &SpriteHandle_bss_806573A0.scissor[2], &SpriteHandle_bss_806573A0.scissor[3]);
    GXSetCullMode(0);
    GXSetViewport(g_glyphClipMinXY, g_glyphClipMinXY, g_glyphClipMaxX, g_glyphClipMaxY, g_glyphClipMinXY, lbl_806D6D8C);
    if (!a) {
        n = lbl_806D6DAC;
        f = lbl_806D6DB0;
    } else {
        n = lbl_806D6DB4;
        f = lbl_806D6DB8;
    }
    C_MTXOrtho(proj, lbl_806D6DBC, lbl_806D6DC0, lbl_806D6DC4, lbl_806D6DC8, n, f);
    GXSetProjection(proj, 1);
    GXSetScissor(0, 0, 640, 480);
    up.x = g_glyphClipMinXY;
    up.y = lbl_806D6DCC;
    up.z = g_glyphClipMinXY;
    pos.x = lbl_806D6DC8 - up.y * up.x;
    pos.y = lbl_806D6DBC - up.y * up.x;
    pos.z = lbl_806D6DD0;
    at.x = pos.x;
    at.y = pos.y;
    at.z = g_glyphClipMinXY;
    C_MTXLookAt(view, &pos, &up, &at);
    GXLoadPosMtxImm(view, 0);
    GXSetCurrentMtx(0);
    GXSetAlphaCompare(4, 0, 1, 4, 0);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    g_spriteCachedTevMode = 5;
    for (i = 0; i < 15; i++) {
        SpriteHandle_bss_80657360[i] = 0;
    }
    g_spriteCachedTexObj = 0;
    g_spriteCachedTexObj2 = 0;
    g_spriteCachedUseTex2 = 0;
    SpriteHandle_bss_80657360[15] = 0;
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
            SpriteHandle_UpdateClipFlags(s);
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
            if (g_glyphClipMaxX < minX) {
                s->callbackOn = 0;
            }
            if (maxX < g_glyphClipMinXY) {
                s->callbackOn = 0;
            }
            if (g_glyphClipMaxY < minY) {
                s->callbackOn = 0;
            }
            if (maxY < g_glyphClipMinXY) {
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

#pragma use_lmw_stmw on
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
                    s->uv2[0] = uv[0];
                    s->uv2[1] = uv[1];
                    s->uv2[2] = uv[2];
                    s->uv2[3] = uv[3];
                }
            }
            s->dirty = 1;
        }
    }
}
#pragma use_lmw_stmw reset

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

extern "C" void fn_8011F86C(void) {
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
    GXSetChanCtrl(4, 1, 1, 1, 1, 2, 2);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZCompLoc(1);
    GXSetZMode(1, 3, 1);
    GXSetScissor(SpriteHandle_bss_806573A0.scissor[0], SpriteHandle_bss_806573A0.scissor[1], SpriteHandle_bss_806573A0.scissor[2], SpriteHandle_bss_806573A0.scissor[3]);
    GXSetViewport(SpriteHandle_bss_806573A0.viewport[0], SpriteHandle_bss_806573A0.viewport[1], SpriteHandle_bss_806573A0.viewport[2], SpriteHandle_bss_806573A0.viewport[3], SpriteHandle_bss_806573A0.viewport[4], SpriteHandle_bss_806573A0.viewport[5]);
    GXSetProjectionv(SpriteHandle_bss_806573A0.proj);
    GXSetCullMode(SpriteHandle_bss_806573A0.cullMode);
    HSD_StateInvalidate(-1);
}

extern "C" void SpriteHandle_DrawSingleLayer(int type) {
    int t = type;
    if (type < 0 || type >= 8) {
        t = 0;
    }
    SpriteHandle_Begin2D(g_spriteCachedPosMode);
    SpriteHandle_DrawLayer(t);
    GXSetChanCtrl(4, 1, 1, 1, 1, 2, 2);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZCompLoc(1);
    GXSetZMode(1, 3, 1);
    GXSetScissor(SpriteHandle_bss_806573A0.scissor[0], SpriteHandle_bss_806573A0.scissor[1], SpriteHandle_bss_806573A0.scissor[2], SpriteHandle_bss_806573A0.scissor[3]);
    GXSetViewport(SpriteHandle_bss_806573A0.viewport[0], SpriteHandle_bss_806573A0.viewport[1], SpriteHandle_bss_806573A0.viewport[2], SpriteHandle_bss_806573A0.viewport[3], SpriteHandle_bss_806573A0.viewport[4], SpriteHandle_bss_806573A0.viewport[5]);
    GXSetProjectionv(SpriteHandle_bss_806573A0.proj);
    GXSetCullMode(SpriteHandle_bss_806573A0.cullMode);
    HSD_StateInvalidate(-1);
}

extern "C" void SpriteHandle_DrawAllLayersThunk1(void) {
    SpriteHandle_DrawAllLayers();
}

extern "C" void SpriteHandle_DrawAllLayersThunk2(void) {
    SpriteHandle_DrawAllLayers();
}

extern "C" int SpriteHandle_CreateDefault(int a, int b) {
    return SpriteHandle_CreateEx((ResCtrl *)a, b, 1);
}

extern "C" unsigned char SpriteHandle_DrawOnce(int a, int b) {
    return SpriteHandle_CreateEx((ResCtrl *)a, b, 0) != 0;
}

inline SpriteNode *SpriteList_Alloc(SpriteList *l) {
    if (l->capacity <= l->count) {
        return 0;
    }
    SpriteNode *n = l->freeHead;
    if (n->prev != 0) {
        n->prev->next = n->next;
    }
    if (n->next != 0) {
        n->next->prev = n->prev;
    }
    if (l->freeHead == n) {
        l->freeHead = n->next;
    }
    if (l->freeTail == n) {
        l->freeTail = n->prev;
    }
    n->prev = 0;
    n->next = 0;
    if (l->tail != 0) {
        l->tail->next = n;
    }
    n->prev = l->tail;
    if (l->head == 0) {
        l->head = n;
    }
    l->tail = n;
    l->count++;
    return n;
}

static inline int MakeHandleId(int type, int idx) {
    return type * 500 + idx + 1;
}

#pragma use_lmw_stmw on
extern "C" int SpriteHandle_CreateEx(ResCtrl *a, int b, unsigned char c) {
    AccumTimer total(0);
    ScopedTimer timer(0xD);
    if (g_spriteList->count >= g_spriteList->capacity) {
        return 0;
    }
    if (a == 0) {
        return 0;
    }
    if (!c && !ResCtrl_IsOnScreen(a)) {
        return 0;
    }
    int id = a->resId;
    int resId = id;
    int baseId = id;
    if (a->mode == 2) {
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
    SpriteNode *node = SpriteList_Alloc(g_spriteList);
    int index = node->index;
    SpriteHandle *h = &g_SpriteHandlePool[index];
    h->active = 1;
    h->type = b;
    h->next = -1;
    h->keep = c;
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
    h->tevMode = a->mode;
    h->posMode = a->textMode != 0;
    h->posMode_026 = a->flag;
    h->x = a->x;
    h->y = a->y;
    *(float *)h->z = a->z;
    h->rot = a->rotation;
    if (h->tevMode == 2) {
        h->texW = a->width;
        h->texH = a->height;
    } else {
        ResourceTable_GetSizeXY(baseId, &h->texW, &h->texH);
    }
    h->scaleX = a->scaleX;
    h->scaleY = a->scaleY;
    h->color[0] = a->colors[0];
    h->color[1] = a->colors[1];
    h->color[2] = a->colors[2];
    h->color[3] = a->colors[3];
    h->flip = 0;
    if (a->flipX) {
        h->flip |= 1;
    }
    if (a->flipY) {
        h->flip |= 2;
    }
    h->hasUV = 0;
    h->uv[0] = lbl_806D6D8C;
    h->uv[1] = g_glyphClipMinXY;
    h->uv[2] = g_glyphClipMinXY;
    h->uv[3] = g_glyphClipMinXY;
    h->uv[4] = lbl_806D6D8C;
    h->uv[5] = g_glyphClipMinXY;
    if (a->blendMode == 1) {
        h->blendType = 1;
        h->blendSrc = a->blendSrc;
        h->blendDst = a->blendDst;
    } else {
        h->blendType = 2;
        h->blendOp = a->blendOp;
    }
    SpriteHandle_UpdateClipFlags(h);
    if (h->tevMode != 2) {
        int slot0 = ResourceTable_GetSlotIndex(baseId);
        TEXDescriptor *d0 = TEXGetPaletteEntry(e->palette, slot0);
        float tw = d0->tex->width;
        float th = d0->tex->height;
        ResourceTable_GetOffsetXY(baseId, &h->texUV[0][0], &h->texUV[0][1]);
        float iw = lbl_806D6D8C / tw;
        float ih = lbl_806D6D8C / th;
        h->texUV[0][0] += lbl_806D6D88;
        h->texUV[0][1] += lbl_806D6D88;
        h->texUV[0][0] = iw * h->texUV[0][0];
        h->texUV[0][1] = ih * h->texUV[0][1];
        h->texUV[1][0] = iw * (h->texW - lbl_806D6D8C) + h->texUV[0][0];
        h->texUV[1][1] = ih * (h->texH - lbl_806D6D8C) + h->texUV[0][1];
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
    if (a->chainId == -1) {
        a->chainId = ResourceTable_GetChainNextId(baseId);
    }
    h->hasTex2 = 0;
    if (h->tevMode != 2) {
        resId = a->chainId;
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
                float iw2 = lbl_806D6D8C / tw2;
                float ih2 = lbl_806D6D8C / th2;
                uv[0][0] += lbl_806D6D88;
                uv[0][1] += lbl_806D6D88;
                uv[0][0] = iw2 * uv[0][0];
                uv[0][1] = ih2 * uv[0][1];
                uv[1][0] = iw2 * (w2 - lbl_806D6D8C) + uv[0][0];
                uv[1][1] = ih2 * (h2 - lbl_806D6D8C) + uv[0][1];
                if (a->flipX) {
                    float t = uv[0][0];
                    uv[0][0] = uv[1][0];
                    uv[1][0] = t;
                }
                if (a->flipY) {
                    float t = uv[0][1];
                    uv[0][1] = uv[1][1];
                    uv[1][1] = t;
                }
                h->uv2[0] = uv[0][0];
                h->uv2[1] = uv[0][1];
                h->uv2[2] = uv[1][0];
                h->uv2[3] = uv[1][1];
            }
        }
    }
    h->hasCallback = 1;
    if (!c) {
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
        if (g_glyphClipMaxX < minX) {
            h->callbackOn = 0;
        }
        if (maxX < g_glyphClipMinXY) {
            h->callbackOn = 0;
        }
        if (g_glyphClipMaxY < minY) {
            h->callbackOn = 0;
        }
        if (maxY < g_glyphClipMinXY) {
            h->callbackOn = 0;
        }
    }
    h->dirty = 0;
    return MakeHandleId(b, index);
}
#pragma use_lmw_stmw reset

extern "C" void SpriteHandle_GetResourceSize(int id, float *x, float *y) {
    if (!IsValidResourceId(id)) {
        float v = g_glyphClipMinXY;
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
 * levels deep and only calls itself at the fourth. Stub_NoOp_80121c34 (an
 * identity) and ResEntry_Release (the slot release, defined above) hit the
 * depth limit in the inner levels and are called there.
 * PreloadResource (0x80120D80) is the same pattern. Both are ordinary
 * functions that -inline auto expands into themselves.
 */
#pragma use_lmw_stmw on
extern "C" int ReleaseResource(int id) {
    int a = Stub_NoOp_80121c34(id);
    int n = ResourceTable_GetChainNextId(a);
    if (n != -1) {
        ReleaseResource(n);
    }
    int key = ResourceTable_GetGroupKey(Stub_NoOp_80121c34(a));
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
    int a = Stub_NoOp_80121c34(id);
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
#pragma use_lmw_stmw reset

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
    SpriteList_Clear(g_spriteList);
}

#pragma use_lmw_stmw on
extern "C" void SpriteHandle_InitSystem(void) {
    g_spriteList = new SpriteList(500);
    SpriteHandle_ResetAll();
    g_nextTlutName = 0;
    DisplayBuffers_Reset();
}
#pragma use_lmw_stmw reset

extern "C" void SpriteHandle_UpdateClipFlags(SpriteHandle *s) {
    float sx;
    float sy;
    int i;
    ResourceTable_GetScaleXY(s->resId, &sx, &sy);
    signed char kind = ResourceTable_GetFlagsByte(s->resId);
    s->clipFlags = 0;
    if (s->scaleX < g_glyphClipMinXY) {
        s->clipFlags |= 1;
    }
    if (s->scaleY < g_glyphClipMinXY) {
        s->clipFlags |= 2;
    }
    float w = sx * (s->texW * (float)__fabs(s->scaleX));
    float h = sy * (s->texH * (float)__fabs(s->scaleY));
    float cs = LUT_Cosine(s->rot);
    float sn = LUT_Sine(s->rot);
    if (kind == 9) {
        float c9[4][2] = { { -0.5f, 0.5f }, { -0.5f, -0.5f }, { 0.5f, -0.5f }, { 0.5f, 0.5f } };
        for (i = 0; i < 4; i++) {
            s->corner[i][0] = sn * (w * c9[i][0]) - cs * (h * c9[i][1]);
            s->corner[i][1] = cs * (w * c9[i][0]) + sn * (h * c9[i][1]);
            if (s->posMode_026 == 1) {
                s->corner[i][0] += s->x;
                s->corner[i][1] += s->y;
            } else {
                s->corner[i][0] += s->texW * lbl_806D6D88 + s->x;
                s->corner[i][1] += s->texH * lbl_806D6D88 + s->y;
            }
        }
    } else if (s->hasUV) {
        float cm[4][2] = { { -0.5f, 0.5f }, { -0.5f, -0.5f }, { 0.5f, -0.5f }, { 0.5f, 0.5f } };
        for (i = 0; i < 4; i++) {
            float xx = w * cm[i][0];
            float yy = h * cm[i][1];
            s->corner[i][0] = xx * s->uv[0] + yy * s->uv[1] + s->uv[2];
            s->corner[i][1] = xx * s->uv[3] + yy * s->uv[4] + s->uv[5];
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
            s->corner[i][0] = xx * sn - yy * cs;
            s->corner[i][1] = xx * cs + yy * sn;
            s->corner[i][0] += s->x;
            s->corner[i][1] += s->y;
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

extern "C" unsigned char ResCtrl_IsOnScreen(ResCtrl *r) {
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
    if (r->mode != 2) {
        id = r->resId;
    }
    sx = r->scaleX;
    sy = r->scaleY;
    w = r->width;
    h = r->height;
    if (r->resId != 2) {
        ResourceTable_GetSizeXY(id, &w, &h);
    }
    x = r->x;
    y = r->y;
    minX = x;
    maxX = x;
    minY = y;
    maxY = y;
    c = LUT_Cosine(r->rotation);
    sn = LUT_Sine(r->rotation);
    hw = w * sx;
    hh = h * sy;
    ex = 0.5f * (sn * hw - c * hh);
    ey = 0.5f * (c * hw + sn * hh);
    if (!r->flag) {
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
    if (minX >= g_glyphClipMaxX || maxX < g_glyphClipMinXY) {
        return 0;
    }
    if (minY >= g_glyphClipMaxY || maxY < g_glyphClipMinXY) {
        return 0;
    }
    return 1;
}

extern "C" void ResCtrl_Clear(ResCtrl *r) {
    ResCtrl_Reset(r);
}

extern "C" ResCtrl *ResCtrl_Init(ResCtrl *r) {
    ResCtrl_Reset(r);
    return r;
}

#include "game/types/LIter.h"

#define SH_LIST_PART 2
#include "src/game/SpriteHandle_lists.inc"
#undef SH_LIST_PART

#include "src/game/SpriteHandle_sinit.inc"

extern "C" void *LListImpArray16_Destroy(void *self, short flag) {
    if (self != 0) {
        __destroy_arr(self, (void *)LListImp_Delete, 0xC, 0x10);
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

extern "C" LList *LListImp_Delete(LList *l, short flag) {
    if (l != 0) {
        l->~LList();
        if (flag > 0) {
            MemoryManager_TimedFree(l);
        }
    }
    return l;
}

#define SH_LIST_PART 3
#include "src/game/SpriteHandle_lists.inc"
#undef SH_LIST_PART

__declspec(section ".ctors") static void *const __sinit_SpriteHandle_cpp_ref = (void *)__sinit_SpriteHandle_cpp;
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

