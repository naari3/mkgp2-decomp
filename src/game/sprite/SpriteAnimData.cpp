/* The sprite animation files (0x801A0BE0..0x801A1798): loading, relocating
 * and releasing them (SpriteAnimData_, SprFile_), the list of preloaded
 * resources (SpriteSystem_), and the immediate sprite that draws one resource
 * of a file (SprSlot_). The functions stand apart from sprite/Sprite.cpp's:
 * Sprite's members call SpriteAnimData_Free and SpriteAnimData_Preload where
 * a function of the same file would have been expanded. */
#include "game/sprite/Sprite.h"
#include "game/clRom.h"
#include "game/types/SpriteAnimData.h"
#include "game/SpriteHandle.h"
#include "game/types/ResCtrl.h"
#include <dolphin/gx/GXEnum.h>
#include "game/types/SprMgr.h"
#include "game/KeepWithin.h"

/* The resources that SprSlot_Create draws additively. */
int g_sprSlotSpecialIds[24] = {
    3182, 5440, 5484, 7350, 7379, 7704, 7705, 7706,
    7707, 7708, 7741, 11001, 7509, 6025, 6906, 6907,
    6419, 7659, 5254, 5255, 5256, 5257, 5258, 7660
};

/* Despite the name, the length of the preload list g_spritePreloadIds, or
 * -1 while no list is kept: SpriteSystem_EnsureInit starts one, and
 * SpriteSystem_ReleaseResources releases its resources and ends it. While
 * a list is kept, freeing sprite data leaves its resources loaded. */
int g_spriteSystemInited = -1;

int g_sprSlotCount;
int g_spriteAnimDataRefCount;
SprMgr g_sprSlotState; /* the sprite being built by the SprSlot_ calls */
int g_sprSlotHandles[200];
short g_spritePreloadIds[50];

void SprFile_RelocateNodes(SpriteAnimData *base, SpriteAnimFrame *n);
int SprFile_Relocate(SpriteAnimData *file, short *params);

/* Starts a preload list (g_spriteSystemInited counts its entries, -1 for
 * none), so that the sprites a screen loads keep their resources until
 * SpriteSystem_ReleaseResources (the character and class select flows).
 * Returns 1. */
int SpriteSystem_EnsureInit(void) {
    if (g_spriteSystemInited != -1) {
        return 1;
    }
    g_spriteSystemInited = 0;
    return 1;
}

/* Releases every resource on the preload list and ends it. Returns 0 without
 * one. */
int SpriteSystem_ReleaseResources(void) {
    if (g_spriteSystemInited == -1) {
        return 0;
    }
    for (int i = 0; i < g_spriteSystemInited; i++) {
        ReleaseResource(g_spritePreloadIds[i]);
    }
    g_spriteSystemInited = -1;
    return 1;
}

/* Reads sprite animation file name and relocates it (params, when given, in
 * place of its own parameter table), then preloads its resources when asked.
 * The first load also clears the SprSlot handles. */
SpriteAnimData *SpriteAnimData_Load(const char *name, unsigned char preload, short *params) {
    if (g_spriteAnimDataRefCount == 0) {
        for (int i = 0; i < 200; i++) g_sprSlotHandles[i] = -1;
        g_sprSlotCount = 0;
    }
    g_spriteAnimDataRefCount++;
    if (name == 0) return 0;
    SpriteAnimData *d = (SpriteAnimData *)DVDFile_LoadSync(name);
    SprFile_Relocate(d, params);
    if (preload) SpriteAnimData_Preload(d);
    return d;
}

/* Preloads d's resources; while a preload list is kept, each resource is
 * loaded once and added to the list (room for 50, not checked). 0 for no d. */
int SpriteAnimData_Preload(SpriteAnimData *d) {
    if (d == 0) {
        return 0;
    }
    for (int i = 0; d->params[i] != -1; i++) {
        unsigned char isNew = 1;
        if (g_spriteSystemInited != -1) {
            for (int j = 0; j < g_spriteSystemInited; j++) {
                if (g_spritePreloadIds[j] == d->params[i]) {
                    isNew = 0;
                    break;
                }
            }
        }
        if (isNew) {
            if (g_spriteSystemInited != -1) {
                g_spritePreloadIds[g_spriteSystemInited] = d->params[i];
                g_spriteSystemInited++;
            }
            PreloadResource(d->params[i]);
        }
    }
    return 1;
}

/* Releases d's resources, unless a preload list keeps them. */
static void ReleaseParams(SpriteAnimData *d) {
    if (d != 0 && g_spriteSystemInited == -1) {
        for (int i = 0; d->params[i] != -1; i++) {
            ReleaseResource(d->params[i]);
        }
    }
}

/* Frees d and, unless a preload list is kept, releases its resources; the
 * last free also destroys every SprSlot handle. 0 for no d. */
int SpriteAnimData_Free(SpriteAnimData *d) {
    if (d == 0) {
        return 0;
    }
    ReleaseParams(d);
    delete[] d;
    if (--g_spriteAnimDataRefCount == 0) {
        for (int i = 0; i < 200; i++) {
            if (g_sprSlotHandles[i] != -1) {
                SpriteHandle_Destroy(g_sprSlotHandles[i]);
            }
            g_sprSlotHandles[i] = -1;
        }
        g_sprSlotCount = 0;
    }
    return 1;
}

/* Destroys every SprSlot handle. */
void SprSlot_ClearAll(void) {
    for (int i = 0; i < 200; i++) {
        if (g_sprSlotHandles[i] != -1) {
            SpriteHandle_Destroy(g_sprSlotHandles[i]);
        }
        g_sprSlotHandles[i] = -1;
    }
    g_sprSlotCount = 0;
}

/* Listed sprites are drawn additively, the others with a plain blend. */
static void SetSlotBlend(int id) {
    for (int i = 0; i < 24; i++) {
        if (id == g_sprSlotSpecialIds[i]) {
            g_sprSlotState.rc.blendMode = GX_BM_BLEND;
            g_sprSlotState.rc.blendSrc = GX_BL_SRCALPHA;
            g_sprSlotState.rc.blendDst = GX_BL_ONE;
            return;
        }
    }
    g_sprSlotState.rc.blendMode = GX_BM_BLEND;
    g_sprSlotState.rc.blendSrc = GX_BL_SRCALPHA;
    g_sprSlotState.rc.blendDst = GX_BL_INVSRCALPHA;
}

/* addR, addG, addB: any above 0 makes the slot additive (RESCTRL_TEV_ADD);
 * the values themselves are not kept. */
void SprSlot_Create(int id, int layer, short addR, short addG, short addB) {
    if (g_sprSlotCount < 199) {
        g_sprSlotState.id = id;
        ResCtrl *rc = &g_sprSlotState.rc;
        rc->Clear();
        rc->resId = id;
        if (addR > 0 || addG > 0 || addB > 0) {
            g_sprSlotState.rc.mode = RESCTRL_TEV_ADD;
        }
        SetSlotBlend(id);
        g_sprSlotHandles[g_sprSlotCount] = rc->CreateHandle(layer);
    }
}

void SprSlot_SetPos(float x, float y) {
    if (g_sprSlotHandles[g_sprSlotCount] != -1) {
        g_sprSlotState.x = x;
        g_sprSlotState.y = y;
        SpriteHandle_SetPos(g_sprSlotHandles[g_sprSlotCount], x, y);
    }
}

void SprSlot_SetScale(float x, float y) {
    if (g_sprSlotHandles[g_sprSlotCount] != -1) {
        g_sprSlotState.scaleX = x;
        g_sprSlotState.scaleY = y;
        SpriteHandle_SetScale(g_sprSlotHandles[g_sprSlotCount], x, y);
    }
}

void SprSlot_SetUV(float *uv) {
    if (g_sprSlotHandles[g_sprSlotCount] != -1) {
        SpriteHandle_SetUV(g_sprSlotHandles[g_sprSlotCount], uv);
    }
}

void SprSlot_SetColor(float r, float g, float b, float a) {
    if (g_sprSlotHandles[g_sprSlotCount] != -1) {
        g_sprSlotState.red = r;
        g_sprSlotState.green = g;
        g_sprSlotState.blue = b;
        g_sprSlotState.alpha = a;
        SpriteHandle_SetRGB(g_sprSlotHandles[g_sprSlotCount], 255.0f * r, 255.0f * g, 255.0f * b);
        SpriteHandle_SetCornerAlpha(g_sprSlotHandles[g_sprSlotCount], 255.0f * a);
    }
}

static void OffsetChannel(short &value, float base, short offset) {
    value = (int)(255.0f * base) + offset;
    if (value > 255) value -= 255;
    KeepAtLeast(value, 0);
}

/* The colour last set by SprSlot_SetColor plus an offset a channel (0-255;
 * past 255 it wraps). */
void SprSlot_SetColorOffset(short r, short g, short b, short a) {
    short red, green, blue, alpha;
    if (g_sprSlotHandles[g_sprSlotCount] != -1) {
        g_sprSlotState.redOffset = r;
        g_sprSlotState.greenOffset = g;
        g_sprSlotState.blueOffset = b;
        g_sprSlotState.alphaOffset = a;
        OffsetChannel(red, g_sprSlotState.red, r);
        OffsetChannel(green, g_sprSlotState.green, g);
        OffsetChannel(blue, g_sprSlotState.blue, b);
        OffsetChannel(alpha, g_sprSlotState.alpha, a);
        SpriteHandle_SetRGB(g_sprSlotHandles[g_sprSlotCount], red, green, blue);
        SpriteHandle_SetCornerAlpha(g_sprSlotHandles[g_sprSlotCount], alpha);
    }
}

/* Shows the slot's sprite and moves on to the next slot. */
void SprSlot_Commit(void) {
    if (g_sprSlotHandles[g_sprSlotCount] != -1) {
        SpriteHandle_SetVisible(g_sprSlotHandles[g_sprSlotCount], 1);
        SpriteHandle_RecomputeCull(g_sprSlotHandles[g_sprSlotCount]);
        g_sprSlotCount++;
    }
}

/* Turns the file's offsets into pointers; params, when given, replaces the
 * file's own parameter table. 0 without a file, else 1. */
int SprFile_Relocate(SpriteAnimData *file, short *params) {
    if (file == 0) {
        return 0;
    }
    file->frames = (SpriteAnimFrame *)((unsigned int)file->frames + (unsigned int)file);
    if (params != 0) {
        file->params = params;
    } else {
        file->params = (short *)((unsigned int)file->params + (unsigned int)file);
    }
    SprFile_RelocateNodes(file, file->frames);
    return 1;
}

/* Turn the file-relative child pointers of a frame list into addresses. */
void SprFile_RelocateNodes(SpriteAnimData *base, SpriteAnimFrame *n) {
    if (n == 0) return;
    for (int i = 0;; i++) {
        if (n[i].child != 0 && (unsigned int)n[i].child < 0x80000000) {
            n[i].child = (SpriteAnimFrame *)((char *)base + (unsigned int)n[i].child);
            SprFile_RelocateNodes(base, n[i].child);
        }
        if (n[i].flags & 1) break;
    }
}
