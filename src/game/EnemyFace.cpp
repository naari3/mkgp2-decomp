#include "game/EnemyFace_tire_private.h"
#include "libc/stddef.h"
#include "game/types/clCamera.h"
#include "game/EnemyFace_private.h"

/* ---- EnemyFace.cpp ---- */

extern const unsigned int EnemyFace_rodata_803DA278[258] = {0x3F800000, 0x3F333333, 0x3F666666, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x00000000};
extern const float lbl_803DA680[8] = {0.0f, 0.01f, 0.5f, 0.01f, 0.5f, 0.24f, 0.0f, 0.24f};
extern const char lbl_803DA6A0[0x20] = "Start LoadEffect - tire sprite\n";
extern const char lbl_803DA6C0[0x1E] = "End LoadEffect - tire sprite\n";
extern const char lbl_803DA6E0[0xC] = "clEnemyFace";
extern const char lbl_803DA6EC[0x11] = "clCDispInterface";
extern const char lbl_803DA700[0xA] = "clEFace3D";

static inline void LoadTireSpriteResources() {
    DebugPrintf(lbl_803DA6A0);
    void **tluts;
    const int *resources;
    TPLPalette **palettes;
    void **textures;
    int i;
    i = 0;
    textures = g_tireSpriteTextures;
    palettes = g_tireSpritePalettes;
    resources = lbl_806DB590;
    tluts = g_tireSpriteTluts;
    for (; i < 2; ++i) {
        if (*textures != 0 || *palettes != 0) return;
        const char *path = ResourceTable_GetFilePathPtr(*resources);
        if (path == 0) return;
        TEXLoadPalette_Retry(palettes, path);
        if (*palettes == 0) return;
        unsigned int count = (*palettes)->count;
        *textures = AllocArray(count << 5);
        *tluts = AllocArray(count * 0xC);
        for (unsigned int k = 0; k < count; ++k) {
            if (TEXGetPaletteEntry(*palettes, k)->clut) {
                TEXBindPaletteEntry_CI(*palettes, *textures, *tluts, 0, k);
            } else {
                TEXBindPaletteEntry_RGB(*palettes, *textures, k);
            }
        }
        ++textures;
        ++palettes;
        ++resources;
        ++tluts;
    }
    DebugPrintf(lbl_803DA6C0);
}

static inline void TirePosition(float x, float y, float z) {
    GXFIFO.f32 = x;
    GXFIFO.f32 = y;
    GXFIFO.f32 = z;
}

static inline void TireTexCoord(float u, float v) {
    GXFIFO.f32 = u;
    GXFIFO.f32 = v;
}

static inline void DrawTireVertices(TireSprite *s, unsigned int color, float u, float v) {
    const float *uv = lbl_803DA680;
    /* fakematch (permuter): one cursor keeps all three position arrays on
     * the same base register. Reversing the second V addition gives both
     * texture stages the same rounded result in f0.
     * natural: index vx/vy/vz and submit the same two coordinates twice. */
    const char *vertex = reinterpret_cast<const char *>(s);
    for (int i = 0; i < 4; ++i) {
        float uOffset = uv[0];
        TirePosition(*reinterpret_cast<const float *>(vertex + offsetof(TireSprite, vx)),
                     *reinterpret_cast<const float *>(vertex + offsetof(TireSprite, vy)),
                     *reinterpret_cast<const float *>(vertex + offsetof(TireSprite, vz)));
        GXFIFO.u32 = color;
        float vOffset = uv[1];
        float texU = u + uOffset;
        TireTexCoord(texU, v + vOffset);
        TireTexCoord(texU, vOffset + v);
        uv += 2;
        vertex += sizeof(float);
    }
}

void TireSprite_Draw(TireSprite *s) {
    Mtx m;

    if (g_tireSpriteTextures[0] == 0) {
        LoadTireSpriteResources();
        if (g_tireSpriteTextures[0] == 0) {
            return;
        }
    }
    GXSetCullMode(2);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    GXSetVtxDesc(0xE, 1);
    GXSetVtxAttrFmt(0, 0xE, 1, 4, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetNumTevStages(2);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOrder(1, 1, 1, 0xFF);
    GXSetTevOp(0, 0);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(1, 1, 5, 0x3C, 0, 0x7D);
    GXSetTevColorIn(1, 0, 0xF, 0xF, 0xF);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(1, 7, 4, 0, 7);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    GXLoadTexObj(g_tireSpriteTextures[0], 0);
    GXLoadTlut(g_tireSpriteTluts[0], 0);
    GXLoadTexObj(g_tireSpriteTextures[1], 1);
    int flip = s->flip;
    float u = 0.0f;
    float v = u;
    if (flip & 1) {
        u = 0.5f;
    }
    if (flip & 2) {
        v = 0.25f;
    }
    if (flip & 4) {
        v = 0.5f;
    }
    HSD_CObjGetViewingMtx(GetCourseScene3D()->cobj, m);
    GXSetCurrentMtx(0);
    GXLoadPosMtxImm(m, 0);
    unsigned int color = 0xFFFFFF00;
    color = (color & ~0xFF) | ((int)(255.0f * s->alpha) & 0xFF);
    GXBegin(0x80, 0, 4);
    DrawTireVertices(s, color, u, v);
    HSD_StateInvalidate(-1);
}

/* ---- EnemyFace_queue.cpp ---- */

void TireSprite_Draw(TireSprite *s);

static inline void *TireDrawManager() {
    void *p = g_drawManager;
    if (p == 0) p = 0;
    return p;
}

void TireSprite_Queue(TireSprite *s) {
    if (s && s->visible && !(s->alpha <= 0.0f)) {
        void *man = TireDrawManager();
        clDrawMan_AddSorted_DepthRange(man, TireSprite_Draw, s, s->px, s->py - 1.0f, s->pz, 0.0f);
    }
}

/* ---- EnemyFace_exact1.cpp ---- */

void TireSprite_Release() {
    for (int i = 0; i < 2; i++) {
        if (g_tireSpritePalettes[i]) {
            TEXReleasePalette(&g_tireSpritePalettes[i]);
            g_tireSpritePalettes[i] = 0;
        }
        if (g_tireSpriteTextures[i]) {
            MemoryManager_Free(g_tireSpriteTextures[i]);
            g_tireSpriteTextures[i] = 0;
        }
        if (g_tireSpriteTluts[i]) {
            MemoryManager_Free(g_tireSpriteTluts[i]);
            g_tireSpriteTluts[i] = 0;
        }
    }
}

/* ---- EnemyFace_nm1.cpp ---- */

void TireSprite_Load() {
    void **textures;
    TPLPalette **palettes;
    const int *resources;
    void **tluts;
    int i;
    unsigned int n;
    unsigned int k;

    DebugPrintf(lbl_803DA6A0);
    i = 0;
    textures = g_tireSpriteTextures;
    palettes = g_tireSpritePalettes;
    resources = lbl_806DB590;
    tluts = g_tireSpriteTluts;
    for (; i < 2; i++, textures++, palettes++, resources++, tluts++) {
        if (*textures != 0) {
            return;
        }
        if (*palettes != 0) {
            return;
        }
        const char *path = ResourceTable_GetFilePathPtr(*resources);
        if (path == 0) {
            return;
        }
        TEXLoadPalette_Retry(palettes, path);
        if (*palettes == 0) {
            return;
        }
        n = (*palettes)->count;
        *textures = AllocArray(n << 5);
        *tluts = AllocArray(n * 0xC);
        for (k = 0; k < n; k++) {
            if (TEXGetPaletteEntry(*palettes, k)->clut) {
                TEXBindPaletteEntry_CI(*palettes, *textures, *tluts, 0, k);
            } else {
                TEXBindPaletteEntry_RGB(*palettes, *textures, k);
            }
        }
    }
    DebugPrintf(lbl_803DA6C0);
}
