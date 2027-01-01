#include <list>
#include "game/GameIds.h"
#include "game/Debug.h"
#include <dolphin/gx.h>
#include "game/clItemBoxManager.h"
#include "game/SpriteHandle.h"
#include "game/Swap.h"
#include "game/DisplayBuffer.h"
#include "game/TlutNames.h"
#include <dolphin/gx/GXStruct.h>
#include "game/texPalette.h"
#include "game/types/ResourceSlot.h"
#include "game/ResourceTable.h"
#include "game/types/operator_new.h"
#include "game/types/SpriteNode.h"
#include "game/types/ScopedTimer.h"
#include "game/types/AccumTimer.h"
#include "game/types/SavedGXState.h"
#include "sysdolphin/baselib/state.h"
#include "game/types/Vec.h"
#include "game/types/ResCtrl.h"
#include "game/types/G2DSprite.h"
#include "game/types/SpriteAnchor.h"
#include <dolphin/mtx.h>
#include "game/LUT_Trig.h"
#include "game/KeepWithin.h"
#include <dolphin/gx/GXGet.h>

/*
 * Sprite handles:
 *   - ResourceSlot, a loaded texture palette (TPL) with one GXTexObj per
 *     texture, a GXTlutObj per CI texture and the TLUT slot it was assigned.
 *     Ids from RES_NAMCAM_PHOTO_0 up name display buffers instead of files.
 *   - The handle pool. Drawing a handle runs its draw callback (or the
 *     default quad), frees a one-frame handle's pool slot and walks the
 *     chain of linked handles. SpriteHandle_DrawLayer draws every live
 *     handle of one type under the frame profiler.
 *   - The handle API (creation, per-handle setters, resource preload and
 *     pool GC) and the ResCtrl resource list.
 */

/* The ends of a chain of nodes. */
struct SpriteChain {
    SpriteNode *head;
    SpriteNode *tail;

    void Unlink(SpriteNode *n) {
        if (n->prev != 0) {
            n->prev->next = n->next;
        }
        if (n->next != 0) {
            n->next->prev = n->prev;
        }
        if (head == n) {
            head = n->next;
        }
        if (tail == n) {
            tail = n->prev;
        }
        n->prev = 0;
        n->next = 0;
    }
    void Append(SpriteNode *n) {
        if (tail != 0) {
            tail->next = n;
        }
        n->prev = tail;
        if (head == 0) {
            head = n;
        }
        tail = n;
    }
};

struct SpriteList {
    int capacity;
    int count;
    SpriteNode *nodes;
    SpriteChain unused;
    SpriteChain live;

    inline SpriteList(int n) {
        int i;
        capacity = n;
        nodes = new SpriteNode[n];
        for (i = 0; i < n; i++) {
            nodes[i].index = i;
        }
        count = 0;
        unused.head = nodes;
        unused.tail = &nodes[capacity - 1];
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
        live.head = 0;
        live.tail = 0;
    }
    SpriteNode * Alloc();
    void Clear();
    void Release(SpriteNode *n);
};
unsigned char g_spriteCachedDepthTest;
signed char g_spriteCachedTevMode;
GXTexObj *g_spriteCachedTexObj;
GXTexObj *g_spriteCachedTexObj2;
signed char g_spriteCachedUseTex2;
signed char g_nextTlutName;
SpriteList *g_spriteList;

void SpriteHandle_Begin2D(unsigned char depthTest);

void SpriteHandle_DrawLayer(int type);
signed char ResourceTable_GetAnchor(int id); /* sic: the definition returns unsigned char */
struct SpriteListHolder {
    std::list<void *> lists[16];
    ~SpriteListHolder() {}
};
std::list<int> g_spriteLists[8];
SpriteListHolder g_spriteListHolder;
void SpriteHandle_DrawAllLayers(void);
unsigned int g_spriteCachedTexSlots[0x10];
SavedGXState g_spriteSavedGXState;
ResourceSlot g_spriteResSlots[600];
int g_spriteResRefCounts[600];
SpriteHandle g_SpriteHandlePool[500];
int g_spriteHandleTypeCounts[8];

static void TEXGetGXTexObjFromPalette(TEXPalette *pal, GXTexObj *to, unsigned int id);
static void TEXGetGXTexObjFromPaletteCI(TEXPalette *pal, GXTexObj *to, GXTlutObj *tlo,
                                        unsigned int tlut, unsigned int id);

/* ---- handle pool drawing ---- */

/* ASSUMED: a debug print nothing calls (the linker drops it); only its two
 * format strings are left in the target, after the table. */
static void SpriteHandle_DebugReport(int id, float x, float y, float rot, int line, const char *file)
{
    OSReport("id:%d, pos:%f,%f rot:%f", id, x, y, rot);
    OSReport("File = %4d : %s", line, file);
}

void SpriteLists_Clear(void) {
    for (int i = 0; i < SPRITE_LAYERS; i++) {
        g_spriteLists[i].clear();
    }
    for (int i = 0; i < 16; i++) {
        g_spriteListHolder.lists[i].clear();
    }
}

void SpriteListHolder_Remove(int which, void *item) {
    std::list<void *> &l = g_spriteListHolder.lists[which];
    for (std::list<void *>::iterator it = l.begin(); it != l.end(); ++it) {
        if (*it == item) {
            l.erase(it);
            break;
        }
    }
}

void SpriteListHolder_Add(int k, void *p) {
    g_spriteListHolder.lists[k].push_back(p);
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

ResCtrl::ResCtrl() {
    Clear();
}

/* Unlinks node n from the live list and puts it on the free list. */
inline void SpriteList::Release(SpriteNode *node) {
    live.Unlink(node);
    unused.Append(node);
    count--;
}

inline void SpriteList::Clear() {
    if (count != 0) {
        SpriteNode *node = live.head;
        while (node != 0) {
            SpriteNode *next = node->next;
            Release(node);
            node = next;
        }
    }
}

/* The defaults: no resource, at (0, 0) with scale 1, alpha blending and
 * white corners. */
void ResCtrl::Clear() {
    resId = -1;
    chainId = -1;
    mode = 0;
    depthTest = 0;
    centered = 1;
    z = 0.0f;
    y = 0.0f;
    x = 0.0f;
    height = 1.0f;
    width = 1.0f;
    rotation = 0.0f;
    scaleY = 1.0f;
    scaleX = 1.0f;
    flipY = 0;
    flipX = 0;
    blendMode = GX_BM_BLEND;
    blendSrc = GX_BL_SRCALPHA;
    blendDst = GX_BL_INVSRCALPHA;
    blendOp = GX_LO_SET;
    memset(colors, -1, sizeof(colors));
}

static void SortPair(float &a, float &b) {
    if (a > b) {
        Swap(a, b);
    }
}

/* Roughly whether the sprite's rotated box touches the 640x480 screen. A plain
 * rectangle is tested in the table's size of RES_PLAIN_QUAD (32 x 32), not its
 * own, and the turned box's half size subtracts where it should add
 * (docs/notes/original_bugs.md). */
unsigned char ResCtrl::IsOnScreen() {
    float halfH;

    int id = RES_PLAIN_QUAD;
    if (mode != RESCTRL_TEV_COLOR) {
        id = resId;
    }
    float sx = scaleX;
    float sy = scaleY;
    float drawW = width;
    float drawH = height;
    if (resId != RESCTRL_TEV_COLOR) { /* sic: resId, not mode */
        ResourceTable_GetSizeXY(id, &drawW, &drawH);
    }
    float x = this->x;
    float y = this->y;
    float minX = x;
    float maxX = x;
    float minY = y;
    float maxY = y;
    float sn = LUTTrig_SinRad(rotation);
    float cs = LUTTrig_CosRad(rotation);
    float halfW = drawW * sx;
    halfH = drawH * sy;
    float extentX = 0.5f * (cs * halfW - sn * halfH);
    float extentY = 0.5f * (sn * halfW + cs * halfH);
    if (!centered) {
        minX += 0.5f * halfW;
        minY += 0.5f * halfH;
        maxX += 0.5f * halfW;
        maxY += 0.5f * halfH;
    }
    minX -= extentX;
    maxX += extentX;
    minY -= extentY;
    maxY += extentY;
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

/* ASSUMED, not in the target: the unit holds the kept copy of ~G2DSprite, so
 * something in it that the linker dropped destroyed an array of them. */
void SpriteHandle_FreeSprites(G2DSprite *sprites) { delete[] sprites; }

/* The id a resource id stands for: itself. */
int SpriteResId_Resolve(int x) { return x; }

/* Computes the four screen corners (corner[]) from the size, scale,
 * rotation and the resource's anchor (enum SpriteAnchor), or from uv[] when
 * hasUV is set. */
void SpriteHandle::UpdateCorners() {
    float sx;
    float sy;
    ResourceTable_GetScaleXY(resId, &sx, &sy);
    signed char anchor = ResourceTable_GetAnchor(resId);
    uvFlip = 0;
    if (scaleX < 0.0f) {
        uvFlip |= SPRITE_FLIP_X;
    }
    if (scaleY < 0.0f) {
        uvFlip |= SPRITE_FLIP_Y;
    }
    float w = texW * (float)__fabs(scaleX) * sx;
    float h = texH * (float)__fabs(scaleY) * sy;
    float sn = LUTTrig_SinRad(rot);
    float cs = LUTTrig_CosRad(rot);
    if (anchor == SPRITE_ANCHOR_PIVOT) {
        float centeredCorners[4][2] = { { -0.5f, 0.5f }, { -0.5f, -0.5f }, { 0.5f, -0.5f }, { 0.5f, 0.5f } };
        for (int i = 0; i < 4; i++) {
            corner[i][0] = cs * (w * centeredCorners[i][0]) - sn * (h * centeredCorners[i][1]);
            corner[i][1] = sn * (w * centeredCorners[i][0]) + cs * (h * centeredCorners[i][1]);
            if (centered == 1) {
                corner[i][0] += x;
                corner[i][1] += y;
            } else {
                corner[i][0] += texW / 2.0f + x;
                corner[i][1] += texH / 2.0f + y;
            }
        }
    } else if (hasUV) {
        float cm[4][2] = { { -0.5f, 0.5f }, { -0.5f, -0.5f }, { 0.5f, -0.5f }, { 0.5f, 0.5f } };
        for (int i = 0; i < 4; i++) {
            float xx = w * cm[i][0];
            float yy = h * cm[i][1];
            corner[i][0] = xx * uv[0] + yy * uv[1] + uv[2];
            corner[i][1] = xx * uv[3] + yy * uv[4] + uv[5];
        }
    } else {
        float cb[4][2] = { { 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f } };
        float off[SPRITE_ANCHOR_PIVOT][2] = {
            { 0.0f, 0.0f }, { -0.5f, 0.0f }, { -1.0f, 0.0f },
            { 0.0f, -0.5f }, { -0.5f, -0.5f }, { -1.0f, -0.5f },
            { 0.0f, -1.0f }, { -0.5f, -1.0f }, { -1.0f, -1.0f },
        };
        float *shift = off[anchor];
        for (int i = 0; i < 4; i++) {
            float xx = w * cb[i][0];
            float yy = h * cb[i][1];
            xx += w * shift[0];
            yy += h * shift[1];
            corner[i][0] = xx * cs - yy * sn;
            corner[i][1] = xx * sn + yy * cs;
            corner[i][0] += x;
            corner[i][1] += y;
        }
    }
}

void SpriteHandle_InitSystem(void) {
    g_spriteList = new SpriteList(500);
    SpriteHandle_ResetAll();
    g_nextTlutName = 0;
    DisplayBuffers_Reset();
}

void SpriteHandle_ResetAll(void) {
    ScopedTimer timer(METRIC_SPRITE);
    ResEntry_ReleaseAll();
    g_spriteList->Clear();
}

/* After a frame: frees the handles that are not kept and marks the kept
 * ones drawable again. */
void SpriteHandlePool_GC(void) {
    SpriteNode *node = g_spriteList->live.head;
    while (node != 0) {
        SpriteNode *next = node->next;
        g_SpriteHandlePool[node->index].drawn = 0;
        SpriteHandle *sprite = &g_SpriteHandlePool[node->index];
        if (!sprite->keep) {
            sprite->active = 0;
            g_spriteList->Release(node);
        }
        node = next;
    }
}

/* Loads the texture file of resource id (and of its chain) into a free
 * slot of g_spriteResSlots, or counts one more user of the slot that has
 * it. Returns 0 when it cannot. */
unsigned char PreloadResource(int id) {
    int resolved = SpriteResId_Resolve(id);
    if (!IsValidResourceId(resolved)) {
        return 0;
    }
    int next = ResourceTable_GetChainNextId(resolved);
    if (next != -1) {
        PreloadResource(next);
    }
    int key = ResourceTable_GetGroupKey(resolved);
    int i;
    for (i = 0; i < 600; i++) {
        if (key == g_spriteResSlots[i].group) {
            g_spriteResRefCounts[i]++;
            return 1;
        }
    }
    for (i = 0; i < 600; i++) {
        if (g_spriteResSlots[i].group == -1) {
            unsigned char ok = g_spriteResSlots[i].Load(id);
            if (ok == 1) {
                g_spriteResRefCounts[i]++;
            }
            return ok;
        }
    }
    return 0;
}

/*
 * ReleaseResource is a self-recursive inline: MWCC expands it into itself
 * three levels deep and only calls itself at the fourth. SpriteResId_Resolve
 * (an identity) and ResourceSlot::Release (the slot release, defined above)
 * hit the depth limit in the inner levels and are called there.
 * PreloadResource is the same pattern. Both are ordinary functions that
 * -inline auto expands into themselves.
 */
int ReleaseResource(int id) {
    int resolved = SpriteResId_Resolve(id);
    int next = ResourceTable_GetChainNextId(resolved);
    if (next != -1) {
        ReleaseResource(next);
    }
    int key = ResourceTable_GetGroupKey(SpriteResId_Resolve(resolved));
    for (int i = 0; i < 600; i++) {
        if (key == g_spriteResSlots[i].group) {
            g_spriteResRefCounts[i]--;
            if (g_spriteResRefCounts[i] == 0) {
                g_spriteResSlots[i].Release();
            }
            return 1;
        }
    }
    return 0;
}

void ResEntry_ReleaseAll(void) {
    for (int i = 0; i < 600; i++) {
        g_spriteResSlots[i].Release();
        g_spriteResRefCounts[i] = 0;
    }
}

void SpriteHandle_GetResourceSize(int id, float *x, float *y) {
    if (!IsValidResourceId(id)) {
        *y = 0.0f;
        *x = 0.0f;
    } else {
        ResourceTable_GetSizeXY(id, x, y);
    }
}

static ResourceSlot *FindSlot(int group)
{
    for (int i = 0; i < 600; i++) {
        if (group == g_spriteResSlots[i].group) {
            return &g_spriteResSlots[i];
        }
    }
    return 0;
}

/* The texture object of entry `index`, and its palette's when it has one. */
static inline void GetTexture(ResourceSlot *slot, TEXDescriptor *texture, int index,
                              GXTexObj *&texObj, GXTlutObj *&tlut) {
    texObj = &slot->texObjs[index];
    if (texture->clut != 0) {
        tlut = &slot->tlutObjs[index];
    } else {
        tlut = 0;
    }
}

/* A texture rectangle (u0, v0, u1, v1) from its corner in texels, already in
 * uv, and its size: perU and perV are 1 / the texture's width and height. */
static inline void ScaleTexUV(float *uv, const float &perU, const float &perV, const float &width,
                              const float &height) {
    uv[0] = perU * uv[0];
    uv[1] = perV * uv[1];
    uv[2] = perU * (width - 1.0f) + uv[0];
    uv[3] = perV * (height - 1.0f) + uv[1];
}

/* Mirrors a texture rectangle by the flip bits (enum SpriteFlip). */
static inline void FlipTexUV(float *uv, const unsigned char &flip) {
    if (flip & SPRITE_FLIP_X) {
        Swap(uv[0], uv[2]);
    }
    if (flip & SPRITE_FLIP_Y) {
        Swap(uv[1], uv[3]);
    }
}

/* Moves a node from the free list to the end of the live list, or 0 when
 * all are in use. */
inline SpriteNode *SpriteList::Alloc() {
    if (capacity <= count) {
        return 0;
    }
    SpriteNode *node = unused.head;
    unused.Unlink(node);
    live.Append(node);
    count++;
    return node;
}

/* Makes a sprite handle on layer type from this description, loading the
 * resource if needed. A handle that is not kept lives one frame and is not
 * made when off screen. Returns the handle id (layer * 500 + index + 1)
 * or 0. */
int ResCtrl::CreateHandleEx(int type, unsigned char keep) {
    AccumTimer total(0);
    ScopedTimer timer(METRIC_SPRITE);
    if (g_spriteList->count >= g_spriteList->capacity) {
        return 0;
    }
    if (this == 0) {
        return 0;
    }
    if (!keep && !IsOnScreen()) {
        return 0;
    }
    int id = resId;
    int resId = id;
    int baseId = id;
    if (mode == RESCTRL_TEV_COLOR) {
        resId = RES_PLAIN_QUAD;
        baseId = RES_PLAIN_QUAD;
    }
    if (!IsValidResourceId(baseId)) {
        return 0;
    }
    ResourceTable_GetGroupKey(baseId);
    ResourceSlot *res = FindSlot(ResourceTable_GetGroupKey(resId));
    if (res == 0) {
        if (!PreloadResource(resId)) {
            return 0;
        }
        res = FindSlot(ResourceTable_GetGroupKey(resId));
    }
    int index = g_spriteList->Alloc()->index;
    SpriteHandle *sprite = &g_SpriteHandlePool[index];
    sprite->active = 1;
    sprite->type = type;
    sprite->next = -1;
    sprite->keep = keep;
    sprite->callback = 0;
    sprite->callbackArg = 0;
    sprite->baseResId = baseId;
    sprite->resId = resId;
    int slot = ResourceTable_GetSlotIndex(baseId);
    GetTexture(res, TEXGetPaletteEntry(res->palette, slot), slot, sprite->texObj, sprite->tlut);
    sprite->tlutName = res->tlutNames[slot];
    sprite->tevMode = mode;
    sprite->depthTest = depthTest != 0;
    sprite->centered = centered;
    sprite->x = x;
    sprite->y = y;
    sprite->z = z;
    sprite->rot = rotation;
    if (sprite->tevMode == RESCTRL_TEV_COLOR) {
        sprite->texW = width;
        sprite->texH = height;
    } else {
        ResourceTable_GetSizeXY(baseId, &sprite->texW, &sprite->texH);
    }
    sprite->scaleX = scaleX;
    sprite->scaleY = scaleY;
    for (int i = 0; i < 4; i++) {
        sprite->color[i] = colors[i];
    }
    sprite->flip = 0;
    if (flipX) {
        sprite->flip |= SPRITE_FLIP_X;
    }
    if (flipY) {
        sprite->flip |= SPRITE_FLIP_Y;
    }
    sprite->hasUV = 0;
    sprite->uv[0] = 1.0f;
    for (int i = 1; i < 4; i++) {
        sprite->uv[i] = 0.0f;
    }
    sprite->uv[4] = 1.0f;
    sprite->uv[5] = 0.0f;
    if (blendMode == GX_BM_BLEND) {
        sprite->blendType = GX_BM_BLEND;
        sprite->blendSrc = blendSrc;
        sprite->blendDst = blendDst;
    } else {
        sprite->blendType = GX_BM_LOGIC;
        sprite->blendOp = blendOp;
    }
    sprite->UpdateCorners();
    if (sprite->tevMode != RESCTRL_TEV_COLOR) {
        int slot0 = ResourceTable_GetSlotIndex(baseId);
        TEXDescriptor *desc = TEXGetPaletteEntry(res->palette, slot0);
        float texW = desc->tex->width;
        float texH = desc->tex->height;
        ResourceTable_GetOffsetXY(baseId, &sprite->texUV[0][0], &sprite->texUV[0][1]);
        sprite->texUV[0][0] += 0.5f;
        sprite->texUV[0][1] += 0.5f;
        float iw = 1.0f / texW;
        float ih = 1.0f / texH;
        ScaleTexUV(sprite->texUV[0], iw, ih, sprite->texW, sprite->texH);
        FlipTexUV(sprite->texUV[0], sprite->flip);
    }
    if (chainId == -1) {
        chainId = ResourceTable_GetChainNextId(baseId);
    }
    sprite->hasTex2 = 0;
    if (sprite->tevMode != RESCTRL_TEV_COLOR) {
        resId = chainId;
        if (resId != -1) {
            ResourceSlot *maskRes = FindSlot(ResourceTable_GetGroupKey(resId));
            if (maskRes == 0) {
                PreloadResource(resId);
                maskRes = FindSlot(ResourceTable_GetGroupKey(resId));
            }
            if (maskRes != 0) {
                float maskW;
                float maskH;
                float uv[2][2];
                sprite->hasTex2 = 1;
                sprite->resId2 = resId;
                int maskSlot = ResourceTable_GetSlotIndex(resId);
                TEXDescriptor *maskTex = TEXGetPaletteEntry(maskRes->palette, maskSlot);
                GetTexture(maskRes, maskTex, maskSlot, sprite->texObj2, sprite->tlut2);
                ResourceTable_GetSizeXY(resId, &maskW, &maskH);
                float maskTexW = maskTex->tex->width;
                float maskTexH = maskTex->tex->height;
                ResourceTable_GetOffsetXY(resId, &uv[0][0], &uv[0][1]);
                uv[0][0] += 0.5f;
                uv[0][1] += 0.5f;
                float maskInvW = 1.0f / maskTexW;
                float maskInvH = 1.0f / maskTexH;
                ScaleTexUV(uv[0], maskInvW, maskInvH, maskW, maskH);
                if (flipX) {
                    Swap(uv[0][0], uv[1][0]);
                }
                if (flipY) {
                    Swap(uv[0][1], uv[1][1]);
                }
                for (int i = 0; i < 2; i++) {
                    sprite->uv2[i][0] = uv[i][0];
                    sprite->uv2[i][1] = uv[i][1];
                }
            }
        }
    }
    sprite->visible = 1;
    if (!keep) {
        sprite->onScreen = 1;
    } else {
        sprite->UpdateCull();
    }
    sprite->dirty = 0;
    return type * 500 + index + 1;
}

unsigned char ResCtrl::DrawOnce(int layer) {
    return CreateHandleEx(layer, 0) != 0;
}

int ResCtrl::CreateHandle(int layer) {
    return CreateHandleEx(layer, 1);
}

/* Two identical wrappers of SpriteHandle_DrawAllLayers: the scenes call
 * this one, the viewers, the test mode and clFlow the next. */
void SpriteHandle_DrawAllLayersThunk2(void) {
    SpriteHandle_DrawAllLayers();
}

void SpriteHandle_DrawAllLayersThunk1(void) {
    SpriteHandle_DrawAllLayers();
}

/* Puts back the GX state the 2D pass changed and the one saved before it. */
static void SpriteHandle_End2D(void) {
    GXSetChanCtrl(GX_COLOR0A0, GX_TRUE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetScissor(g_spriteSavedGXState.scissor[0], g_spriteSavedGXState.scissor[1],
                 g_spriteSavedGXState.scissor[2], g_spriteSavedGXState.scissor[3]);
    GXSetViewport(g_spriteSavedGXState.viewport[0], g_spriteSavedGXState.viewport[1],
                  g_spriteSavedGXState.viewport[2], g_spriteSavedGXState.viewport[3],
                  g_spriteSavedGXState.viewport[4], g_spriteSavedGXState.viewport[5]);
    GXSetProjectionv(g_spriteSavedGXState.proj);
    GXSetCullMode(g_spriteSavedGXState.cullMode);
    HSD_StateInvalidate(HSD_STATE_ALL);
}

/* A layer out of range draws layer 0. */
void SpriteHandle_DrawSingleLayer(int type) {
    int t = type;
    if (type < 0 || type >= SPRITE_LAYERS) {
        t = 0;
    }
    SpriteHandle_Begin2D(g_spriteCachedDepthTest);
    SpriteHandle_DrawLayer(t);
    SpriteHandle_End2D();
}

/* Draws the layers whose bits are set in mask, in one 2D pass. */
void SpriteHandle_DrawLayerMask(unsigned int mask) {
    if (mask == 0) {
        return;
    }
    SpriteHandle_Begin2D(g_spriteCachedDepthTest);
    for (int i = 0; i < SPRITE_LAYERS; i++) {
        if (mask & (1 << i)) {
            SpriteHandle_DrawLayer(i);
        }
    }
    SpriteHandle_End2D();
}

/* Empty in the game; the scene destructors call it before they reset the
 * sprite handles. */
void SpriteHandle_TeardownHook(void) {
}

static SpriteHandle *GetHandle(int handle) {
    return &g_SpriteHandlePool[(handle - 1) % 500];
}

void SpriteHandle_SetPos(int handle, float x, float y) {
    if (handle != 0) {
        SpriteHandle *sprite = GetHandle(handle);
        if (sprite->x != x || sprite->y != y) {
            sprite->x = x;
            sprite->y = y;
            sprite->dirty = 1;
        }
    }
}

void SpriteHandle_SetRot(int handle, float angle) {
    if (handle != 0) {
        SpriteHandle *sprite = GetHandle(handle);
        if (sprite->rot != angle) {
            sprite->rot = angle;
            sprite->dirty = 1;
        }
    }
}

void SpriteHandle_SetScale(int handle, float x, float y) {
    if (handle != 0) {
        SpriteHandle *sprite = GetHandle(handle);
        if (sprite->scaleX != x || sprite->scaleY != y) {
            sprite->scaleX = x;
            sprite->scaleY = y;
            sprite->dirty = 1;
        }
    }
}

void SpriteHandle_SetUV(int handle, float *uv) {
    if (handle != 0) {
        SpriteHandle *sprite = GetHandle(handle);
        sprite->hasUV = 1;
        for (int i = 0; i < 6; i++) {
            sprite->uv[i] = uv[i];
        }
        sprite->dirty = 1;
    }
}

void SpriteHandle_SetRGB(int handle, unsigned char r, unsigned char g, unsigned char b) {
    if (handle != 0) {
        SpriteHandle *sprite = GetHandle(handle);
        for (int i = 0; i < 4; i++) {
            sprite->color[i] = (sprite->color[i] & 0xFF) | (r << 24) | (g << 16) | (b << 8);
        }
    }
}

void SpriteHandle_SetCornerAlpha(int handle, unsigned char alpha) {
    if (handle != 0) {
        SpriteHandle *sprite = GetHandle(handle);
        for (int i = 0; i < 4; i++) {
            sprite->color[i] = (sprite->color[i] & 0xFFFFFF00) | alpha;
        }
    }
}

/* Changes the sprite's texture to resource id, keeping its place, and
 * recomputes its corners and UVs. */
void SpriteLayer_SetResource(int handle, int id) {
    if (handle != 0) {
        SpriteHandle *sprite = &g_SpriteHandlePool[(handle - 1) % 500];
        if (sprite->tevMode != RESCTRL_TEV_COLOR && sprite->resId != id && IsValidResourceId(id)) {
            ResourceSlot *res = FindSlot(ResourceTable_GetGroupKey(id));
            if (res == 0) {
                if (!PreloadResource(id)) {
                    return;
                }
                res = FindSlot(ResourceTable_GetGroupKey(id));
            }
            sprite->baseResId = id;
            sprite->resId = id;
            unsigned int slot = ResourceTable_GetSlotIndex(id);
            TEXDescriptor *desc = TEXGetPaletteEntry(res->palette, slot);
            GetTexture(res, desc, slot, sprite->texObj, sprite->tlut);
            sprite->tlutName = res->tlutNames[slot];
            ResourceTable_GetSizeXY(id, &sprite->texW, &sprite->texH);
            unsigned int texSlot = ResourceTable_GetSlotIndex(id);
            desc = TEXGetPaletteEntry(res->palette, texSlot);
            float texW = desc->tex->width;
            float texH = desc->tex->height;
            ResourceTable_GetOffsetXY(id, &sprite->texUV[0][0], &sprite->texUV[0][1]);
            float iw = 1.0f / texW;
            float ih = 1.0f / texH;
            sprite->texUV[0][0] += 0.5f;
            sprite->texUV[0][1] += 0.5f;
            ScaleTexUV(sprite->texUV[0], iw, ih, sprite->texW, sprite->texH);
            FlipTexUV(sprite->texUV[0], sprite->flip);
            sprite->hasTex2 = 0;
            id = ResourceTable_GetChainNextId(id);
            if (id != -1) {
                ResourceSlot *maskRes = FindSlot(ResourceTable_GetGroupKey(id));
                if (maskRes == 0) {
                    PreloadResource(id);
                    maskRes = FindSlot(ResourceTable_GetGroupKey(id));
                }
                if (maskRes != 0) {
                    float maskW, maskH;
                    float uv[4];
                    sprite->hasTex2 = 1;
                    sprite->resId2 = id;
                    unsigned int maskSlot = ResourceTable_GetSlotIndex(id);
                    desc = TEXGetPaletteEntry(maskRes->palette, maskSlot);
                    GetTexture(maskRes, desc, maskSlot, sprite->texObj2, sprite->tlut2);
                    ResourceTable_GetSizeXY(id, &maskW, &maskH);
                    float texW = desc->tex->width;
                    float texH = desc->tex->height;
                    ResourceTable_GetOffsetXY(id, &uv[0], &uv[1]);
                    uv[0] += 0.5f;
                    uv[1] += 0.5f;
                    float maskInvW = 1.0f / texW;
                    float maskInvH = 1.0f / texH;
                    ScaleTexUV(uv, maskInvW, maskInvH, maskW, maskH);
                    FlipTexUV(uv, sprite->flip);
                    sprite->uv2[0][0] = uv[0];
                    sprite->uv2[0][1] = uv[1];
                    sprite->uv2[1][0] = uv[2];
                    sprite->uv2[1][1] = uv[3];
                }
            }
            sprite->dirty = 1;
        }
    }
}

void SpriteHandle_SetVisible(int handle, unsigned char on) {
    if (handle != 0) {
        GetHandle(handle)->visible = on;
    }
}

/* Works out the corners and the culling again after a change. */
void SpriteHandle_RecomputeCull(int handle) {
    if (handle != 0) {
        SpriteHandle *sprite = GetHandle(handle);
        if (sprite->dirty) {
            sprite->UpdateCorners();
            sprite->UpdateCull();
            sprite->dirty = 0;
        }
    }
}

/* Widens the range min to max so that it holds value. */
static inline void Extend(float &min, float &max, float value) {
    KeepAtMost(min, value);
    KeepAtLeast(max, value);
}

/* Clears onScreen, so that it is not drawn, when all four corners lie off one
 * side of the 640 x 480 screen. */
void SpriteHandle::UpdateCull() {
    float minX = corner[0][0];
    float maxX = corner[0][0];
    float minY = corner[0][1];
    float maxY = corner[0][1];
    for (int i = 0; i < 4; i++) {
        float x = corner[i][0];
        Extend(minX, maxX, x);
        float y = corner[i][1];
        Extend(minY, maxY, y);
    }
    onScreen = 1;
    if (640.0f < minX) {
        onScreen = 0;
    }
    if (maxX < 0.0f) {
        onScreen = 0;
    }
    if (480.0f < minY) {
        onScreen = 0;
    }
    if (maxY < 0.0f) {
        onScreen = 0;
    }
}

void SpriteHandle_Destroy(int handle) {
    if (handle != 0) {
        SpriteHandle *sprite = GetHandle(handle);
        sprite->keep = 0;
        sprite->visible = 0;
    }
}

/* Saves the GX state and sets up the 2D pass: a 640x480 orthographic
 * projection, no culling, alpha test; depthTest also depth-tests the
 * sprites' z. */
void SpriteHandle_Begin2D(unsigned char depthTest) {
    float proj[4][4];
    float view[3][4];
    Vec pos;
    Vec up;
    Vec at;
    float nearZ;
    float farZ;

    g_spriteCachedDepthTest = depthTest;
    GXSetZCompLoc(GX_FALSE);
    if (depthTest == 1) {
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    } else {
        GXSetZMode(GX_FALSE, GX_ALWAYS, GX_TRUE);
    }
    GXGetCullMode(&g_spriteSavedGXState.cullMode);
    GXGetProjectionv(g_spriteSavedGXState.proj);
    GXGetViewportv(g_spriteSavedGXState.viewport);
    GXGetScissor(&g_spriteSavedGXState.scissor[0], &g_spriteSavedGXState.scissor[1],
                 &g_spriteSavedGXState.scissor[2], &g_spriteSavedGXState.scissor[3]);
    GXSetCullMode(GX_CULL_NONE);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    if (!depthTest) {
        nearZ = 100.0f;
        farZ = 1000.0f;
    } else {
        nearZ = 300.0f;
        farZ = 301.0f;
    }
    C_MTXOrtho(proj, 240.0f, -240.0f, -320.0f, 320.0f, nearZ, farZ);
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
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    g_spriteCachedTevMode = RESCTRL_TEV_ADD + 1; /* none: the first sprite sets its own */
    for (int i = 0; i < 15; i++) {
        g_spriteCachedTexSlots[i] = 0;
    }
    g_spriteCachedTexObj = 0;
    g_spriteCachedTexObj2 = 0;
    g_spriteCachedUseTex2 = 0;
    g_spriteCachedTexSlots[15] = 0;
}

void SpriteHandle_DrawAllLayers(void) {
    SpriteHandle_Begin2D(g_spriteCachedDepthTest);
    for (int i = 0; i < SPRITE_LAYERS; i++) {
        SpriteHandle_DrawLayer(i);
    }
    SpriteHandle_End2D();
}

/* Draws every live handle on layer type. */
void SpriteHandle_DrawLayer(int type) {
    AccumTimer accum(1);
    ScopedTimer timer(METRIC_SPRITE);
    SpriteNode *next;

    for (SpriteNode *node = g_spriteList->live.head; node; node = next) {
        next = node->next;
        SpriteHandle *sprite = &g_SpriteHandlePool[node->index];
        if (type == sprite->type) {
            sprite->Draw();
        }
    }
}

/* Loads the second texture and its colour table. */
inline void SpriteHandle::LoadSecondTexture() {
    if (tlut2 != 0) {
        GXLoadTlut(tlut2, GX_TLUT1);
    }
}

/* Loads the texture unless it is the one loaded last. */
inline void SpriteHandle::LoadFirstTexture() {
    if (texObj != g_spriteCachedTexObj) {
        if (tlut != 0) {
            GXLoadTlut(tlut, GX_TLUT0);
        }
        GXLoadTexObj(texObj, GX_TEXMAP0);
        g_spriteCachedTexObj = texObj;
    }
}

/* The corner position and colour go into the vertices directly. */
inline void SpriteHandle::SetupVertexFormat(int tevChanged, int modeChanged, int useColor, int is3D) {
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
}

/* One colour channel for the corner colours, or none. */
inline void SpriteHandle::SetupChannels(int tevChanged, int useColor) {
    if (tevChanged) {
        if (!useColor) {
            GXSetNumChans(0);
        } else {
            GXSetNumChans(1);
        }
    }
}

/* A texture coordinate for each texture in use. */
inline void SpriteHandle::SetupTexGens(int tevChanged, int useTex2, int useTex) {
    if (tevChanged) {
        if (useTex2) {
            GXSetNumTexGens(2);
            GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
            GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        } else if (useTex) {
            GXSetNumTexGens(1);
            GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        } else {
            GXSetNumTexGens(0);
        }
    }
}

/* Draws the sprite as a textured (or plain colour, RESCTRL_TEV_COLOR) quad with
 * its corner colours, flip and blend mode, setting only the GX state that
 * changed since the last one. */
void SpriteHandle::DrawDefault() {
    int is3D = 0;
    int useColor = 0;
    int useTex = 0;
    int useTex2 = 0;
    int modeChanged = 0;
    int tevChanged = 0;
    int tbl[4][4][2] = { { {0, 1}, {0, 0}, {1, 0}, {1, 1} }, { {1, 0}, {1, 1}, {0, 1}, {0, 0} },
        { {0, 0}, {0, 1}, {1, 1}, {1, 0} }, { {1, 1}, {1, 0}, {0, 0}, {0, 1} } };

    if (g_spriteCachedDepthTest != depthTest) {
        modeChanged = 1;
    }
    g_spriteCachedDepthTest = depthTest;
    if (tevMode != g_spriteCachedTevMode) {
        tevChanged = 1;
    }
    g_spriteCachedTevMode = tevMode;
    if (depthTest == 1) {
        is3D = 1;
    }
    if (tevMode != RESCTRL_TEV_REPLACE) {
        useColor = 1;
    }
    if (tevMode != RESCTRL_TEV_COLOR) {
        useTex = 1;
    }
    if (hasTex2 != 0) {
        useTex2 = 1;
    }
    if (useTex2 != g_spriteCachedUseTex2) {
        tevChanged = 1;
    }
    g_spriteCachedUseTex2 = useTex2;

    if (modeChanged) {
        SpriteHandle_End2D();
        SpriteHandle_Begin2D(depthTest);
    }
    GXSetBlendMode((GXBlendMode)blendType, (GXBlendFactor)blendSrc, (GXBlendFactor)blendDst,
                   (GXLogicOp)blendOp);

    SetupTexGens(tevChanged, useTex2, useTex);
    SetupChannels(tevChanged, useColor);
    if (tevChanged) {
        GXTexCoordID coord;
        GXTexMapID map;
        if (useTex2) {
            GXSetNumTevStages(2);
        } else {
            GXSetNumTevStages(1);
        }
        if (!useTex) {
            coord = GX_TEXCOORD_NULL;
            map = GX_TEXMAP_NULL;
        } else {
            coord = GX_TEXCOORD0;
            map = GX_TEXMAP0;
        }
        GXSetTevOrder(GX_TEVSTAGE0, coord, map, useColor ? GX_COLOR0A0 : GX_COLOR_NULL);
        if (useTex2) {
            GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
        }
        switch (tevMode) {
        case RESCTRL_TEV_REPLACE:
            GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
            break;
        case RESCTRL_TEV_COLOR:
            GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
            break;
        case RESCTRL_TEV_TINT:
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_TEXA, GX_CC_RASA, GX_CC_RASC);
            GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            break;
        case RESCTRL_TEV_ADD:
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
            GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            break;
        default:
            GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
            break;
        }
        if (useTex2) {
            GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_CPREV, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
            GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_TEXA, GX_CA_APREV, GX_CA_ZERO);
            GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        }
    }

    SetupVertexFormat(tevChanged, modeChanged, useColor, is3D);
    if (useTex) {
        LoadFirstTexture();
        if (tevChanged || modeChanged) {
            GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        }
    }
    if (useTex2) {
        LoadSecondTexture();
        GXLoadTexObj(texObj2, GX_TEXMAP1);
        g_spriteCachedTexObj2 = texObj2;
        GXSetVtxDesc(GX_VA_TEX1, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX1, GX_TEX_ST, GX_F32, 0);
    }

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (int i = 0; i < 4; i++) {
        if (!is3D) {
            GXPosition2f32(corner[i][0], corner[i][1]);
        } else {
            GXPosition3f32(corner[i][0], corner[i][1], z);
        }
        if (useColor) {
            GXColor1u32(color[i]);
        }
        if (useTex) {
            GXTexCoord2f32(texUV[tbl[uvFlip][i][0]][0], texUV[tbl[uvFlip][i][1]][1]);
        }
        if (useTex2) {
            GXTexCoord2f32(uv2[tbl[uvFlip][i][0]][0], uv2[tbl[uvFlip][i][1]][1]);
        }
    }
}

/* Draws the handle once per frame (its callback or SpriteHandle::DrawDefault)
 * while it is on screen, then the handles chained after it. */
void SpriteHandle::Draw() {
    if (this && active && !drawn) {
        if (visible == 1 && onScreen == 1) {
            if (callback) {
                callback(callbackArg);
            } else {
                DrawDefault();
            }
        }
        drawn = 1;
        if (!keep) {
            active = 0;
            g_spriteHandleTypeCounts[type]--;
        }
        if (next != -1) {
            g_SpriteHandlePool[next].Draw();
        }
    }
}

/* ---- texture UV loading ---- */

ResourceSlot::ResourceSlot() {
    id = -1;
    group = -1;
    palette = 0;
    count = 0;
    texObjs = 0;
    tlutObjs = 0;
    tlutNames = 0;
}

/* Loads resource id's texture palette (ids from RES_NAMCAM_PHOTO_0 up are
 * display buffers) and makes a GXTexObj, and a TLUT for colour-indexed ones,
 * for each texture in it. The two locals (buffer, entry) count in the inliner's
 * estimate: without one of them PreloadResource inlines this function, which
 * the target calls (docs/thread_tips.md, "Sprite handle TU"). */
unsigned char ResourceSlot::Load(int id) {
    int group = ResourceTable_GetGroupKey(id);
    if (id < RES_NAMCAM_PHOTO_0) {
        const char *path = ResourceTable_GetFilePathPtr(id);
        if (!path) {
            return 0;
        }
        TEXLoadPalette_Retry(&palette, path);
    } else {
        int buffer = id - RES_NAMCAM_PHOTO_0;
        palette = DisplayBuffer_GetByIndex(buffer);
    }
    if (!palette) {
        return 0;
    }
    this->group = group;
    this->id = id;
    count = palette->numDescriptors;
    texObjs = new GXTexObj[count];
    tlutObjs = new GXTlutObj[count];
    tlutNames = new unsigned char[count];
    for (int i = 0; i < count; i++) {
        TEXDescriptor *entry = TEXGetPaletteEntry(palette, i);
        if (entry->clut) {
            tlutNames[i] = g_nextTlutName;
            g_nextTlutName++;
            if (g_nextTlutName >= 0x10) {
                g_nextTlutName = 0;
            }
            TEXGetGXTexObjFromPaletteCI(palette, &texObjs[i], &tlutObjs[i], GX_TLUT0, i);
        } else {
            TEXGetGXTexObjFromPalette(palette, &texObjs[i], i);
        }
    }
    return 1;
}

/* The SDK's texPalette helper: a CI texture object for entry `id` with its
 * TLUT bound to `tlut`, mipmapped when the entry has a LOD range. */
static void TEXGetGXTexObjFromPaletteCI(TEXPalette *pal, GXTexObj *to, GXTlutObj *tlo, unsigned int tlut,
                                        unsigned int id) {
    TEXDescriptor *desc = TEXGetPaletteEntry(pal, id);
    unsigned char mipMap;

    if (desc->tex->minLOD == desc->tex->maxLOD) {
        mipMap = 0;
    } else {
        mipMap = 1;
    }
    GXInitTlutObj(tlo, desc->clut->data, desc->clut->format, desc->clut->numEntries);
    GXInitTexObjCI(to, desc->tex->data, desc->tex->width, desc->tex->height,
                   (GXCITexFmt)desc->tex->format, desc->tex->wrapS,
                   desc->tex->wrapT, mipMap, tlut);
    GXInitTexObjLOD(to, desc->tex->minFilter, desc->tex->magFilter, desc->tex->minLOD, desc->tex->maxLOD,
                    desc->tex->lodBias, GX_FALSE, desc->tex->edgeLODEnable, GX_ANISO_1);
}

/* As TEXGetGXTexObjFromPaletteCI, for a texture without a palette. */
static void TEXGetGXTexObjFromPalette(TEXPalette *pal, GXTexObj *to, unsigned int id) {
    TEXDescriptor *desc = TEXGetPaletteEntry(pal, id);
    unsigned char mipMap;

    if (desc->tex->minLOD == desc->tex->maxLOD) {
        mipMap = 0;
    } else {
        mipMap = 1;
    }
    GXInitTexObj(to, desc->tex->data, desc->tex->width, desc->tex->height,
                 (GXTexFmt)desc->tex->format, desc->tex->wrapS,
                 desc->tex->wrapT, mipMap);
    GXInitTexObjLOD(to, desc->tex->minFilter, desc->tex->magFilter, desc->tex->minLOD, desc->tex->maxLOD,
                    desc->tex->lodBias, GX_FALSE, desc->tex->edgeLODEnable, GX_ANISO_1);
}

/* Releases the slot's palette (not a display buffer's) and its texture
 * objects and empties it. */
void ResourceSlot::Release() {
    if (palette && SpriteResId_Resolve(id) < RES_NAMCAM_PHOTO_0) {
        TEXReleasePalette(&palette);
    }
    delete[] texObjs;
    delete[] tlutObjs;
    delete[] tlutNames;
    id = 0;
    group = -1;
    palette = 0;
    count = 0;
    texObjs = 0;
    tlutObjs = 0;
    tlutNames = 0;
}

/* Loads the slot's texture, and its palette when it has one, into map. */
static inline void LoadTexture(ResourceSlot *slot, TEXDescriptor *desc, int idx, GXTexMapID map) {
    if (desc->clut) {
        GXLoadTlut(&slot->tlutObjs[idx], kTlutNames[(signed char)slot->tlutNames[idx]]);
    }
    GXLoadTexObj(&slot->texObjs[idx], map);
}

/* Loads sprite resource id's texture (and palette) into GX_TEXMAP0 and
 * gives its rectangle in texture coordinates in uv (u0, v0, u1, v1); a
 * chained second resource goes into GX_TEXMAP1 and uv2. The half texel is
 * added to u twice and never to v, as the original does. 0 for an unknown
 * id or a group not loaded. */
unsigned char Resource_LoadTexUV(int id, float *uv, float *uv2)
{
    float sx, sy;

    if (!IsValidResourceId(id)) {
        return 0;
    }
    int idx = ResourceTable_GetSlotIndex(id);
    ResourceTable_GetSizeXY(id, &sx, &sy);
    ResourceSlot *slot = FindSlot(ResourceTable_GetGroupKey(id));
    if (!slot) {
        return 0;
    }
    TEXDescriptor *desc = TEXGetPaletteEntry(slot->palette, idx);
    float w = desc->tex->width;
    float h = desc->tex->height;
    LoadTexture(slot, desc, idx, GX_TEXMAP0);
    ResourceTable_GetOffsetXY(id, &uv[0], &uv[1]);
    uv[0] += 0.5f;
    uv[0] += 0.5f;
    float fx = 1.0f / w;
    float fy = 1.0f / h;
    ScaleTexUV(uv, fx, fy, sx, sy);

    int next = ResourceTable_GetChainNextId(id);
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
        desc = TEXGetPaletteEntry(slot->palette, idx);
        w = desc->tex->width;
        h = desc->tex->height;
        LoadTexture(slot, desc, idx, GX_TEXMAP1);
        if (uv2) {
            ResourceTable_GetOffsetXY(next, &uv2[0], &uv2[1]);
            uv2[0] += 0.5f;
            uv2[0] += 0.5f;
            fx = 1.0f / w;
            fy = 1.0f / h;
            ScaleTexUV(uv2, fx, fy, sx, sy);
        }
    }
    return 1;
}
