/* The tire-sprite quad renderer: TireSprite_Load / _Release / _Queue /
 * _Draw, 0x8022ACE4..0x8022B39C, in front of clEnemyFace. Its own file: its
 * .sdata2 pool (0x806DB590..0x806DB5B0: the resource ids, then 0.0, 0.5,
 * 0.25, 255.0, 1.0, padded to 8) holds 0.0 and 1.0 a second time after
 * clEnemyFace's, which one file would have shared. Split from clEnemyFace.cpp
 * 12-22. Built with -inline deferred: the definitions are in the reverse of
 * their .text order. */
#include "game/GameIds.h"
#include "game/types/Vec2.h"
#include "game/TireSprite.h"
#include "game/types/clEnemyFace.h"
#include "game/clDrawManager.h"
#include "game/speed_curves.h"
#include "game/unused_zero.h"
/* The two tire sprite resource ids: the first object of the .sdata2 pool. */
static const int sTireSpriteResources[2] = { RES_TIRE_MARK, RES_TIRE_MARK_ALPHA };
/* The tire-sprite textures, palettes and TLUTs LoadEffect loads (.sdata,
 * explicit zeros). */
GXTexObj *g_tireSpriteTextures[2] = { 0, 0 };
TEXPalette *g_tireSpritePalettes[2] = { 0, 0 };
GXTlutObj *g_tireSpriteTluts[2] = { 0, 0 };
/* The first cell of the 2x4 atlas, a little inside its edges. */
extern const Vec2 kTireSpriteUVs[4] = {{0.0f, 0.01f}, {0.5f, 0.01f}, {0.5f, 0.24f}, {0.0f, 0.24f}};

/* Loads the two textures of the sprite (picture and alpha mask); stops at
 * the first one already loaded or missing. */
void TireSprite_Load() {
    GXTexObj **textures;
    TEXPalette **palettes;
    const int *resources;
    GXTlutObj **tluts;

    DebugPrintf("Start LoadEffect - tire sprite\012");
    int i = 0;
    textures = g_tireSpriteTextures;
    palettes = g_tireSpritePalettes;
    resources = sTireSpriteResources;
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
        unsigned int n = (*palettes)->numDescriptors;
        *textures = new GXTexObj[n];
        *tluts = new GXTlutObj[n];
        for (unsigned int k = 0; k < n; k++) {
            if (TEXGetPaletteEntry(*palettes, k)->clut) {
                TEXBindPaletteEntry_CI(*palettes, *textures, *tluts, 0, k);
            } else {
                TEXBindPaletteEntry_RGB(*palettes, *textures, k);
            }
        }
    }
    DebugPrintf("End LoadEffect - tire sprite\012");
}

/* Frees the two palettes and their textures and TLUTs. */
void TireSprite_Release() {
    for (int i = 0; i < 2; i++) {
        if (g_tireSpritePalettes[i]) {
            TEXReleasePalette(&g_tireSpritePalettes[i]);
            g_tireSpritePalettes[i] = 0;
        }
        if (g_tireSpriteTextures[i]) {
            delete[] g_tireSpriteTextures[i];
            g_tireSpriteTextures[i] = 0;
        }
        if (g_tireSpriteTluts[i]) {
            delete[] g_tireSpriteTluts[i];
            g_tireSpriteTluts[i] = 0;
        }
    }
}

void TireSprite_Draw(void *arg);

void TireSprite_Queue(void *arg) {
    TireSprite *s = (TireSprite *)arg;
    if (s && s->visible && !(s->alpha <= 0.0f)) {
        teSingleton<clDrawManager>::GetInstance()->AddSorted_DepthRange(TireSprite_Draw, s, s->px, s->py - 1.0f, s->pz, 0.0f);
    }
}

/* Loads the two tire-mark texture palettes and makes a texture (and a TLUT
 * for colour-indexed ones) for each picture in them; stops at the first one
 * already loaded or missing. */
static inline void LoadTireSpriteResources() {
    DebugPrintf("Start LoadEffect - tire sprite\012");
    GXTlutObj **tluts;
    const int *resources;
    TEXPalette **palettes;
    GXTexObj **textures;
    int i = 0;
    textures = g_tireSpriteTextures;
    palettes = g_tireSpritePalettes;
    resources = sTireSpriteResources;
    tluts = g_tireSpriteTluts;
    for (; i < 2; ++i) {
        if (*textures != 0 || *palettes != 0) return;
        const char *path = ResourceTable_GetFilePathPtr(*resources);
        if (path == 0) return;
        TEXLoadPalette_Retry(palettes, path);
        if (*palettes == 0) return;
        unsigned int count = (*palettes)->numDescriptors;
        *textures = new GXTexObj[count];
        *tluts = new GXTlutObj[count];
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

/* The quad's four corners in one colour, the texture moved by (u, v). */
inline void TireSprite::DrawVertices(unsigned int color, float u, float v) {
    for (int i = 0; i < 4; ++i) {
        GXPosition3f32(vx[i], vy[i], vz[i]);
        GXColor1u32(color);
        /* Both texture stages get the same coordinates. */
        GXTexCoord1f32(u + kTireSpriteUVs[i].x);
        GXTexCoord1f32(v + kTireSpriteUVs[i].y);
        GXTexCoord1f32(u + kTireSpriteUVs[i].x);
        GXTexCoord1f32(v + kTireSpriteUVs[i].y);
    }
}

/* Draws the quad vx/vy/vz (world space) with the
 * cell's part of the atlas, its alpha multiplied by the mask texture. Loads
 * the textures on first use. */
void TireSprite_Draw(void *arg) {
    TireSprite *s = (TireSprite *)arg;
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
    int cell = s->cell;
    float u = 0.0f;
    float v = u;
    if (cell & 1) {
        u = 0.5f;
    }
    if (cell & 2) {
        v = 0.25f;
    }
    if (cell & 4) {
        v = 0.5f;
    }
    HSD_CObjGetViewingMtx(GetCourseScene3D()->cobj, m);
    GXSetCurrentMtx(GX_PNMTX0);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    unsigned int color = 0xFFFFFF00;
    color = (color & ~0xFF) | ((int)(255.0f * s->alpha) & 0xFF);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    s->DrawVertices(color, u, v);
    HSD_StateInvalidate(HSD_STATE_ALL);
}
