/* The tire-sprite quad renderer: TireSprite_Load / _Release / _Queue /
 * _Draw, 0x8022ACE4..0x8022B39C, in front of clEnemyFace. Its own file: its
 * .sdata2 pool (0x806DB590..0x806DB5B0: the resource ids, then 0.0, 0.5,
 * 0.25, 255.0, 1.0, padded to 8) holds 0.0 and 1.0 a second time after
 * clEnemyFace's, which one file would have shared. Split from clEnemyFace.cpp
 * 12-22. Built with -inline deferred: the definitions are in the reverse of
 * their .text order. */
#include "game/types/clEnemyFace.h"
#include "game/types/clDrawManager.h"
#include "game/types/clCamera.h"
#include "libc/stddef.h"
#include "game/speed_curves.h"
/* The two tire sprite resource ids: the first object of the .sdata2 pool. */
static const int lbl_806DB590[2] = { 7661, 7667 };
/* The tire-sprite textures, palettes and TLUTs LoadEffect loads (.sdata,
 * explicit zeros). */
GXTexObj *g_tireSpriteTextures[2] = { 0, 0 };
TEXPalette *g_tireSpritePalettes[2] = { 0, 0 };
GXTlutObj *g_tireSpriteTluts[2] = { 0, 0 };
/* Three zero floats next to the table in .rodata. Nothing reads them
 * (ASSUMED: one more unused static constant of a shared header). */
static const float sUnusedZero[3] = { 0.0f, 0.0f, 0.0f };
extern const float kEnemyFaceUVs[8] = {0.0f, 0.01f, 0.5f, 0.01f, 0.5f, 0.24f, 0.0f, 0.24f};


void TireSprite_Load() {
    GXTexObj **textures;
    TEXPalette **palettes;
    const int *resources;
    GXTlutObj **tluts;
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
        *textures = (GXTexObj *)AllocArray(n * sizeof(GXTexObj));
        *tluts = (GXTlutObj *)AllocArray(n * sizeof(GXTlutObj));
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

void TireSprite_Queue(TireSprite *s) {
    if (s && s->visible && !(s->alpha <= 0.0f)) {
        DrawManager_Get()->AddSorted_DepthRange((DrawCallback)TireSprite_Draw__FP10TireSprite, s, s->px, s->py - 1.0f, s->pz, 0.0f);
    }
}


static inline void LoadTireSpriteResources() {
    DebugPrintf("Start LoadEffect - tire sprite\012");
    GXTlutObj **tluts;
    const int *resources;
    TEXPalette **palettes;
    GXTexObj **textures;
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
        *textures = (GXTexObj *)AllocArray(count * sizeof(GXTexObj));
        *tluts = (GXTlutObj *)AllocArray(count * sizeof(GXTlutObj));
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

static inline void DrawTireVertices(TireSprite *s, unsigned int color, float u, float v) {
    const float *uv = kEnemyFaceUVs;
    for (int i = 0; i < 4; ++i) {
        TirePosition(s->vx[i], s->vy[i], s->vz[i]);
        GXFIFO.u32 = color;
        /* Both texture stages get the same coordinates. Written straight to
         * the FIFO: through a helper or a local the sums change registers. */
        GXFIFO.f32 = u + uv[i * 2];
        GXFIFO.f32 = v + uv[i * 2 + 1];
        GXFIFO.f32 = u + uv[i * 2];
        GXFIFO.f32 = v + uv[i * 2 + 1];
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
    GXSetCullMode(GX_CULL_BACK);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetVtxDesc(GX_VA_TEX1, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX1, GX_TEX_ST, GX_F32, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(2);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    /* Stage 0: the tire texture times the vertex colour; stage 1 keeps that
     * colour and multiplies its alpha by the second texture's. */
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_CPREV, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_TEXA, GX_CA_APREV, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXLoadTexObj(g_tireSpriteTextures[0], GX_TEXMAP0);
    GXLoadTlut(g_tireSpriteTluts[0], GX_TLUT0);
    GXLoadTexObj(g_tireSpriteTextures[1], GX_TEXMAP1);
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
    GXSetCurrentMtx(GX_PNMTX0);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    unsigned int color = 0xFFFFFF00;
    color = (color & ~0xFF) | ((int)(255.0f * s->alpha) & 0xFF);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    DrawTireVertices(s, color, u, v);
    HSD_StateInvalidate(-1);
}
