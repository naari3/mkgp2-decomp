/* The tire-sprite quad renderer: TireSprite_Load / _Release / _Queue /
 * _Draw, 0x8022ACE4..0x8022B39C, in front of clEnemyFace. Its own file: its
 * .sdata2 pool (0x806DB590..0x806DB5B0: the resource ids, then 0.0, 0.5,
 * 0.25, 255.0, 1.0, padded to 8) holds 0.0 and 1.0 a second time after
 * clEnemyFace's, which one file would have shared. Split from clEnemyFace.cpp
 * 12-22. Built with -inline deferred: the definitions are in the reverse of
 * their .text order. */
#include "game/types/clEnemyFace.h"
#include "game/types/clCamera.h"
#include "libc/stddef.h"
#include "game/speed_curves.h"
/* The two tire sprite resource ids: the first object of the .sdata2 pool. */
static const int lbl_806DB590[2] = { 7661, 7667 };
/* The tire-sprite textures, palettes and TLUTs LoadEffect loads (.sdata,
 * explicit zeros). */
void *g_tireSpriteTextures[2] = { 0, 0 };
TEXPalette *g_tireSpritePalettes[2] = { 0, 0 };
void *g_tireSpriteTluts[2] = { 0, 0 };
/* Three zero floats next to the table in .rodata. Nothing reads them
 * (ASSUMED: one more unused static constant of a shared header). */
static const float sUnusedZero[3] = { 0.0f, 0.0f, 0.0f };
extern const float kEnemyFaceUVs[8] = {0.0f, 0.01f, 0.5f, 0.01f, 0.5f, 0.24f, 0.0f, 0.24f};


void TireSprite_Load() {
    void **textures;
    TEXPalette **palettes;
    const int *resources;
    void **tluts;
    int i;
    unsigned int n;
    unsigned int k;

    DebugPrintf("Start LoadEffect - tire sprite\012");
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
        n = (*palettes)->numDescriptors;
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
    DebugPrintf("End LoadEffect - tire sprite\012");
}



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



void TireSprite_Draw__FP10TireSprite(TireSprite *s);

static inline void *TireDrawManager() {
    void *p = g_drawManager;
    if (p == 0) p = 0;
    return p;
}

void TireSprite_Queue(TireSprite *s) {
    if (s && s->visible && !(s->alpha <= 0.0f)) {
        void *man = TireDrawManager();
        clDrawMan_AddSorted_DepthRange(man, TireSprite_Draw__FP10TireSprite, s, s->px, s->py - 1.0f, s->pz, 0.0f);
    }
}


static inline void LoadTireSpriteResources() {
    DebugPrintf("Start LoadEffect - tire sprite\012");
    void **tluts;
    const int *resources;
    TEXPalette **palettes;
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
        unsigned int count = (*palettes)->numDescriptors;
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
    DebugPrintf("End LoadEffect - tire sprite\012");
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
    const float *uv = kEnemyFaceUVs;
    /* fakematch (permuter): one cursor keeps all three position arrays on
     * the same base register. Reversing the second V addition gives both
     * texture stages the same rounded result in f0.
     * natural: index vx/vy/vz and submit the same two coordinates twice.
     * Tried 12-24: the indexed loop (`s->vx[i]`, `uv[i][0]` over a
     * `const float (*)[2]` view of the table) already gives the target's
     * instructions in the target's order, one cursor per table included;
     * only float register numbers differ. Closest: `float tv = v +
     * uv[i][1]; float tu = u + uv[i][0];` after the colour, both passed
     * twice: 10 lines, the U offset in f0 and the summed V in f3 where the
     * target has f3 and f0. Named offsets, the operands the other way
     * round, the sums ahead of the position, a second pair of sums and a
     * two-step loop over the stages do not move them; the two V sums of
     * this form with indexing instead of the cursor give 14 lines.
     * 12-25 (lane 2, after the item/sprite declaration changes): the indexed
     * loop with tv then tu as locals is 24 lines; tu first 40, operands
     * swapped 24, both declared first and assigned 28 or 36, a row pointer
     * 40, the sums written into both calls 54.
     * 12-25 (fable thread): 2900 more forms (every declaration order of the
     * two offsets and two sums, compound sums, helpers by value, reference
     * and pointer, the table as a reference): 24 lines at best, all with
     * the V sum in f3 and the U offset in f0.
 * 12-25 (lane 3): the dead-instruction probe (`__fabs(0.0f)` or
 * `__cntlzw(0)` before, inside or after the indexed loop, 28 forms) does
 * not react: still 24 lines.
 * 12-25 17:10Z (lane 3): the offsets read through a cursor advanced by
 * hand (`*uv++`, `*off++`) with the indexed positions: 58 lines; `uv += 2`
 * after indexed tv/tu: 52. */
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

void TireSprite_Draw__FP10TireSprite(TireSprite *s) {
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
