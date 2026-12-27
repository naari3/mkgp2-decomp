/* G2DLoad.cpp: nsG2DLoad, the 2D sprite loader and its draw nodes
 * (.text 0x801F6BD0..0x801F8A34, .rodata 0x803BEDC0..0x803BF0A0,
 * .data 0x804E5518..0x804E5590, .sdata 0x806D00A0..0x806D00C0,
 * .sdata2 0x806DA710..0x806DA738, .bss 0x806796F0..0x80679748,
 * .sbss 0x806D1968..0x806D1978). The file name is the one in the
 * assertion text.
 *
 * Deferred mode: the definitions are in REVERSE address order. The class
 * actions run at the end of the file, last queued first: clSprite (key
 * Setup, defined last) emits its table, the names "nsG2DLoad::clSprite"
 * and "nsG2DLoad::clSprInterface" and then its inline destructor, which is
 * why 0x801F6BD0 comes first. clSprInterface (keyless) is queued by that
 * destructor and comes next; clLightSpr and clTile follow after all code.
 * The destructors of the three nodes that TPLHolder::Draw builds on the stack
 * are generated right after it.
 *
 * The sprite description is G2DSprite (game/types/G2DSprite.h); its
 * setters and the TPLHolder sprite functions are defined here.
 *
 * Compiler: GC/2.6. The rect/position setters (G2DSprite::SetRect,
 * G2DSprite::SetCenter, G2DSprite::SetPos) take a NON-const pointer: under 2.5+ a
 * pointer-to-const parameter gets its own alias set and its loads would be
 * hoisted above the stack stores before them. */
#include "game/G2DLoad.h"
#include "game/types/size_t.h"
#include "game/types/Vec2f.h"
#include "game/types/G2DSprite.h"
#include <dolphin/gx.h>

extern "C" {
#include "sysdolphin/baselib/debug.h"
#include "dolphin/mtx.h"
#include "game/types/math_fns.h"
#include "game/clTPLLoad.h"
#include "sysdolphin/baselib/state.h"
}

#include "game/types/clTPLLoad.h"
#include "game/types/TPLHolder.h"
#include "game/types/TEXDescriptor.h"
#include "game/texPalette.h"

/* ---- GX vertex descriptor and attribute format tables (0x803BEDC0) ---- */
/* Vertex descriptions and attribute formats: position and colour, position
 * and texture coordinates, or all three; xy (flat) or xyz (depth). The
 * terminators' count and type words are leftovers. mix*S56 hold the list
 * twice, read from an offset. */
extern "C" const GXVtxDescList kG2DPosColorVtxDesc[4] __attribute__((aligned(32))) = { { GX_VA_POS, GX_DIRECT }, { GX_VA_CLR0, GX_DIRECT }, { GX_VA_NULL, GX_DIRECT }, { (GXAttr)0, GX_NONE } };
static const GXVtxAttrFmtList colorFlatS56[4] = { { GX_VA_POS, GX_POS_XY, GX_F32, 0 }, { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0 }, { GX_VA_NULL, GX_POS_XYZ, GX_F32, 0 }, { (GXAttr)0, GX_POS_XY, GX_U8, 0 } };
static const GXVtxAttrFmtList colorDepthS56[4] = { { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 }, { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0 }, { GX_VA_NULL, GX_POS_XYZ, GX_F32, 0 }, { (GXAttr)0, GX_POS_XY, GX_U8, 0 } };
static const GXVtxDescList texDescS56[4] = { { GX_VA_POS, GX_DIRECT }, { GX_VA_TEX0, GX_DIRECT }, { GX_VA_NULL, GX_DIRECT }, { (GXAttr)0, GX_NONE } };
static const GXVtxAttrFmtList texFlatS56[4] = { { GX_VA_POS, GX_POS_XY, GX_F32, 0 }, { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 }, { GX_VA_NULL, GX_POS_XYZ, GX_RGBA8, 0 }, { (GXAttr)0, GX_POS_XY, GX_U8, 0 } };
static const GXVtxAttrFmtList texDepthS56[4] = { { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 }, { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 }, { GX_VA_NULL, GX_POS_XYZ, GX_RGBA8, 0 }, { (GXAttr)0, GX_POS_XY, GX_U8, 0 } };
static const GXVtxDescList mixDescS56[4] = { { GX_VA_POS, GX_DIRECT }, { GX_VA_CLR0, GX_DIRECT }, { GX_VA_TEX0, GX_DIRECT }, { GX_VA_NULL, GX_DIRECT } };
static const GXVtxAttrFmtList mixFlatS56[8] = {
    { GX_VA_POS, GX_POS_XY, GX_F32, 0 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, GX_POS_XYZ, GX_F32, 0 },
    { GX_VA_POS, GX_POS_XY, GX_F32, 0 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, GX_POS_XYZ, GX_F32, 0 }
};
static const GXVtxAttrFmtList mixDepthS56[8] = {
    { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, GX_POS_XYZ, GX_F32, 0 },
    { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, GX_POS_XYZ, GX_F32, 0 }
};

/* ---- the draw nodes ---- */
namespace nsG2DLoad {

class clSprInterface {
public:
    clSprInterface(G2DSprite *d, unsigned char z) { desc = d; depth = z; }
    virtual ~clSprInterface() {}
    virtual void Setup() = 0;
    virtual void Draw() = 0;
    G2DSprite *desc;
    unsigned char depth;
};

/* textured and coloured quad; mode = blend mode of the description */
class clSprite : public clSprInterface {
public:
    clSprite(G2DSprite *d, unsigned char z) : clSprInterface(d, z) { mode = d->drawMode; }
    virtual ~clSprite() {}
    virtual void Setup();
    virtual void Draw();
    int mode;
};

/* textured quad */
class clLightSpr : public clSprInterface {
public:
    clLightSpr(G2DSprite *d, unsigned char z) : clSprInterface(d, z) {}
    virtual ~clLightSpr() {}
    virtual void Setup();
    virtual void Draw();
};

/* coloured quad */
class clTile : public clSprInterface {
public:
    clTile(G2DSprite *d, unsigned char z) : clSprInterface(d, z) {}
    virtual ~clTile() {}
    virtual void Setup();
    virtual void Draw();
};

}  // namespace nsG2DLoad

using namespace nsG2DLoad;

/* the GX state saved around the 2D pass (constructed by the static
 * initializer, 0x801F89F0) */
struct G2DGXState {
    unsigned char saved;
    char body[0x4B];
    G2DGXState() { NamCamTexture_ctor(this); }
    ~G2DGXState();
};
G2DGXState g_g2dSavedGXState;

struct G2DCachedDraw { int mode; TPLTexture *texture; };
extern "C" {
unsigned char g_g2dDrawMode;
G2DCachedDraw g_g2dCachedDraw;
}

/* Positions go through these two rather than GXPosition2f32 / GXPosition3f32:
 * with the dolphin/gx inlines clSprite::Draw takes its float registers in
 * another order (tried 2026-12-27). Colours and texture coordinates use the
 * GX inlines. */
static inline void FifoPosition2(float x, float y) {
    *(volatile float *)0xCC008000 = x;
    *(volatile float *)0xCC008000 = y;
}
static inline void FifoPosition3(float x, float y, float z) {
    *(volatile float *)0xCC008000 = x;
    *(volatile float *)0xCC008000 = y;
    *(volatile float *)0xCC008000 = z;
}
/* corners of a rotated, scaled quad */
struct RotatedQuad {
    float x0, y0, x1, y1, x2, y2, x3, y3;
    RotatedQuad(G2DDrawDesc *d) {
        float h, w, top, left, sinPart, wx, dx, right, bottom, cosPart, dy, centerX, centerY;
        double width = __fabs(d->width * d->scaleX);
        double height = __fabs(d->height * d->scaleY);
        w = width;
        h = height;
        if (0.0f == d->angle) {
            dx = 0.0f;
            sinPart = dx;
            cosPart = -0.5f;
        } else {
            float sine = 0.5f * d->rotSin;
            cosPart = 0.5f * d->rotCos;
            sinPart = w * sine;
            dx = h * sine;
        }
        dy = h * cosPart;
        wx = w * cosPart;
        centerX = d->x;
        centerY = d->y;
        left = centerX - dx;
        top = centerY - dy;
        right = centerX + dx;
        bottom = centerY + dy;
        x0 = wx + left;
        y0 = top - sinPart;
        x1 = wx + right;
        y1 = bottom - sinPart;
        x2 = right - wx;
        y2 = sinPart + bottom;
        x3 = left - wx;
        y3 = sinPart + top;
    }
    /* clLightSpr::Draw form (the tag only selects the overload). */
    RotatedQuad(G2DDrawDesc *d, int) {
        float h, w, top, left, sinPart, wx, dx, right, bottom, cosPart, dy, centerX, centerY;
        double width = __fabs(d->width * d->scaleX);
        double height = __fabs(d->height * d->scaleY);
        w = width;
        h = height;
        if (0.0f == d->angle) {
            dx = 0.0f;
            sinPart = dx;
            cosPart = -0.5f;
        } else {
            float sine = 0.5f * d->rotSin;
            cosPart = 0.5f * d->rotCos;
            sinPart = w * sine;
            dx = h * sine;
        }
        dy = h * cosPart;
        wx = w * cosPart;
        centerX = d->x;
        centerY = d->y;
        left = centerX - dx;
        top = centerY - dy;
        right = centerX + dx;
        bottom = centerY + dy;
        x0 = wx + left;
        y0 = top - sinPart;
        x1 = wx + right;
        y1 = bottom - sinPart;
        x2 = right - wx;
        y2 = sinPart + bottom;
        x3 = left - wx;
        y3 = sinPart + top;
    }
    ~RotatedQuad() {}
};

static inline void FifoPositionAtDepth(float x, float y, const G2DDrawDesc *description) {
    float z = description->z;
    FifoPosition3(x, y, z);
}

/* ==== definitions, highest address first ==== */

/* clTile::Setup @ 0x801F894C */
void clTile::Setup() {
    GXSetNumTexGens(0);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXClearVtxDesc();
    GXSetVtxDescv(kG2DPosColorVtxDesc);
    if (depth) {
        GXSetVtxAttrFmtv(GX_VTXFMT0, colorDepthS56);
    } else {
        GXSetVtxAttrFmtv(GX_VTXFMT0, colorFlatS56);
    }
}

/* clTile::Draw @ 0x801F8728 */
void clTile::Draw() {
    RotatedQuad quad(desc);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    if (!depth) {
        FifoPosition2(quad.x0, quad.y0);
        GXColor1u32(desc->colors[0]);
        FifoPosition2(quad.x1, quad.y1);
        GXColor1u32(desc->colors[1]);
        FifoPosition2(quad.x2, quad.y2);
        GXColor1u32(desc->colors[2]);
        FifoPosition2(quad.x3, quad.y3);
        GXColor1u32(desc->colors[3]);
    } else {
        FifoPositionAtDepth(quad.x0, quad.y0, desc);
        GXColor1u32(desc->colors[0]);
        FifoPositionAtDepth(quad.x1, quad.y1, desc);
        GXColor1u32(desc->colors[1]);
        FifoPositionAtDepth(quad.x2, quad.y2, desc);
        GXColor1u32(desc->colors[2]);
        FifoPositionAtDepth(quad.x3, quad.y3, desc);
        GXColor1u32(desc->colors[3]);
    }
}

/* clLightSpr::Setup @ 0x801F8668 */
void clLightSpr::Setup() {
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP7, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXClearVtxDesc();
    GXSetVtxDescv(texDescS56);
    if (depth) {
        GXSetVtxAttrFmtv(GX_VTXFMT0, texDepthS56);
    } else {
        GXSetVtxAttrFmtv(GX_VTXFMT0, texFlatS56);
    }
}

/* clLightSpr::Draw @ 0x801F8404 */
void clLightSpr::Draw() {
    RotatedQuad quad(desc, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    if (!depth) {
        FifoPosition2(quad.x0, quad.y0);
        GXTexCoord2f32(desc->u0, desc->v0);
        FifoPosition2(quad.x1, quad.y1);
        GXTexCoord2f32(desc->u0, desc->v1);
        FifoPosition2(quad.x2, quad.y2);
        GXTexCoord2f32(desc->u1, desc->v1);
        FifoPosition2(quad.x3, quad.y3);
        GXTexCoord2f32(desc->u1, desc->v0);
    } else {
        FifoPositionAtDepth(quad.x0, quad.y0, desc);
        GXTexCoord2f32(desc->u0, desc->v0);
        FifoPositionAtDepth(quad.x1, quad.y1, desc);
        GXTexCoord2f32(desc->u0, desc->v1);
        FifoPositionAtDepth(quad.x2, quad.y2, desc);
        GXTexCoord2f32(desc->u1, desc->v1);
        FifoPositionAtDepth(quad.x3, quad.y3, desc);
        GXTexCoord2f32(desc->u1, desc->v0);
    }
}

/* clSprite::Setup @ 0x801F8250 */
void clSprite::Setup() {
    int offset;
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    switch (mode) {
    case G2D_DRAW_TINT:
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_TEXA, GX_CC_RASA, GX_CC_RASC);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        break;
    case G2D_DRAW_SILHOUETTE:
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASA, GX_CC_RASC);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        break;
    default:
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        break;
    }
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP7, GX_COLOR0A0);
    GXClearVtxDesc();
    offset = 0;
    if (mode == G2D_DRAW_TINT || mode == G2D_DRAW_SILHOUETTE) {
        offset = 4;
    }
    GXSetVtxDescv(mixDescS56);
    if (depth) {
        GXSetVtxAttrFmtv(GX_VTXFMT0, &mixDepthS56[offset]);
    } else {
        GXSetVtxAttrFmtv(GX_VTXFMT0, &mixFlatS56[offset]);
    }
}

/* clSprite::Draw @ 0x801F7F50 (~RotatedQuad follows at 0x801F8214) */
void clSprite::Draw() {
    RotatedQuad quad(desc);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    if (!depth) {
        FifoPosition2(quad.x0, quad.y0);
        GXColor1u32(desc->colors[0]);
        GXTexCoord2f32(desc->u0, desc->v0);
        FifoPosition2(quad.x1, quad.y1);
        GXColor1u32(desc->colors[1]);
        GXTexCoord2f32(desc->u0, desc->v1);
        FifoPosition2(quad.x2, quad.y2);
        GXColor1u32(desc->colors[2]);
        GXTexCoord2f32(desc->u1, desc->v1);
        FifoPosition2(quad.x3, quad.y3);
        GXColor1u32(desc->colors[3]);
        GXTexCoord2f32(desc->u1, desc->v0);
    } else {
        FifoPositionAtDepth(quad.x0, quad.y0, desc);
        GXColor1u32(desc->colors[0]);
        GXTexCoord2f32(desc->u0, desc->v0);
        FifoPositionAtDepth(quad.x1, quad.y1, desc);
        GXColor1u32(desc->colors[1]);
        GXTexCoord2f32(desc->u0, desc->v1);
        FifoPositionAtDepth(quad.x2, quad.y2, desc);
        GXColor1u32(desc->colors[2]);
        GXTexCoord2f32(desc->u1, desc->v1);
        FifoPositionAtDepth(quad.x3, quad.y3, desc);
        GXColor1u32(desc->colors[3]);
        GXTexCoord2f32(desc->u1, desc->v0);
    }
}

/* Default sprite description (0x801F7E98): at the origin, unit size and
 * scale, full UV, white, blend 1 with GX factors 4/5 and logic op 15. */
G2DSprite::G2DSprite() {
    drawMode = 0;
    angle = 0.0f;
    scaleX = 1.0f;
    scaleY = 1.0f;
    blend = 1;
    src = 4;
    dst = 5;
    logic = 15;
    height = 1.0f;
    width = 1.0f;
    rotCos = 0.0f;
    rotSin = 0.0f;
    y = 0.0f;
    x = 0.0f;
    z = 0.0f;
    texIndex = 0;
    texHeight = 1;
    texWidth = 1;
    v1 = 0.0f;
    u0 = 0.0f;
    v0 = 1.0f;
    u1 = 1.0f;
    memset(colors, -1, sizeof(colors));
    PSMTXIdentity(matrix);
}

/* Copy-assignment of a sprite description (0x801F7DAC). */
G2DSprite &G2DSprite::operator=(const G2DSprite &o) {
    drawMode = o.drawMode;
    angle = o.angle;
    scaleX = o.scaleX;
    scaleY = o.scaleY;
    width = o.width;
    height = o.height;
    memcpy(&x, &o.x, 4 * sizeof(float)); /* x, y, rotSin, rotCos */
    z = o.z;
    texIndex = o.texIndex;
    texWidth = o.texWidth;
    texHeight = o.texHeight;
    u0 = o.u0;
    v1 = o.v1;
    u1 = o.u1;
    v0 = o.v0;
    memcpy(colors, o.colors, sizeof(colors));
    blend = o.blend;
    src = o.src;
    dst = o.dst;
    logic = o.logic;
    PSMTXCopy(o.matrix, matrix);
    return *this;
}

#include "game/types/operator_new.h"

TPLHolder::TPLHolder(const char *name) { p = new clTPLLoad(name); }

TPLHolder::~TPLHolder() {
    if (p != 0) {
        delete p;
        p = 0;
    }
}

extern "C" {

/* G2D_Begin @ 0x801F7C18: enters the 2D pass (saves the GX state, sets the
 * depth test and the overlay view). Callers draw between it and G2D_End. */
void G2D_Begin(unsigned int mode) {
    g_g2dDrawMode = (unsigned char)mode;
    GXSetZCompLoc(0);
    if (mode & 0xFF) {
        GXSetZMode(1, GX_LEQUAL, 1);
    } else {
        GXSetZMode(0, GX_ALWAYS, 1);
    }
    NamCamTexture_ctor(&g_g2dSavedGXState);
    OverlayView_Setup(mode);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_OR, GX_GREATER, 0);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    g_g2dCachedDraw.mode = 5;
    g_g2dCachedDraw.texture = 0;
}

/* G2D_End @ 0x801F7B98: leaves the 2D pass and restores the saved GX state. */
void G2D_End(void) {
    GXSetChanCtrl(GX_COLOR0A0, 1, GX_SRC_VTX, GX_SRC_VTX, 1, GX_DF_CLAMP, GX_AF_NONE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(1);
    GXSetZMode(1, GX_LEQUAL, 1);
    NamCamTexture_Restore(&g_g2dSavedGXState);
    HSD_StateInvalidate(0xFFFFFFFF);
}

/* 0x801F7B74 */
void TPLHolder::DrawAtZ(G2DSprite *self, float z) {
    self->z = z;
    Draw(self);
}
}

static inline void SetMixFormatS56(clSprite *node) {
    int offset = 0;
    if (node->mode == G2D_DRAW_TINT || node->mode == G2D_DRAW_SILHOUETTE) {
        offset = 4;
    }
    GXSetVtxDescv(mixDescS56);
    if (node->depth) {
        const GXVtxAttrFmtList *table = mixDepthS56;
        GXSetVtxAttrFmtv(GX_VTXFMT0, &table[offset]);
    } else {
        const GXVtxAttrFmtList *table = mixFlatS56;
        GXSetVtxAttrFmtv(GX_VTXFMT0, &table[offset]);
    }
}
static inline TPLTexture *GetTextureEntriesS56(const clTPLLoad *bank) { return bank->textures; }
static inline void LoadTextureS56(TPLHolder *owner, G2DSprite *s) {
    clTPLLoad *bank = owner->p;
    TPLTexture *entries = GetTextureEntriesS56(bank);
    if (g_g2dCachedDraw.texture != &entries[s->texIndex]) {
        g_g2dCachedDraw.texture = &entries[s->texIndex];
        TEXDescriptor *entry = TEXGetPaletteEntry(bank->palette, s->texIndex);
        if (!entry->clut) {
            GXLoadTexObj(&entries[s->texIndex].texObj, GX_TEXMAP7);
        } else {
            GXLoadTlut(&entries[s->texIndex].tlutObj, GX_TLUT0);
            GXLoadTexObj(&entries[s->texIndex].texObj, GX_TEXMAP7);
        }
    }
}

/* TPLHolder::Draw: draws one sprite description with the node for its blend
 * mode (4 coloured, 3 textured, else mixed). ~clLightSpr (0x801F7A74),
 * ~clTile (0x801F7AD0) and ~clSprInterface (0x801F7B2C) follow it. */
void TPLHolder::Draw(G2DSprite *s) {
    unsigned char changed = 0;
    if (g_g2dCachedDraw.mode != s->drawMode) {
        g_g2dCachedDraw.mode = s->drawMode;
        changed = 1;
    }
    GXSetBlendMode((GXBlendMode)s->blend, (GXBlendFactor)s->src, (GXBlendFactor)s->dst, (GXLogicOp)s->logic);
    if (g_g2dCachedDraw.mode == G2D_DRAW_TILE) {
        clTile node(s, g_g2dDrawMode);
        if (changed) {
            GXSetNumTexGens(0);
            GXSetNumChans(1);
            GXSetNumTevStages(1);
            GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
            GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
            GXClearVtxDesc();
            GXSetVtxDescv(kG2DPosColorVtxDesc);
            if (node.depth) {
                GXSetVtxAttrFmtv(GX_VTXFMT0, colorDepthS56);
            } else {
                GXSetVtxAttrFmtv(GX_VTXFMT0, colorFlatS56);
            }
        }
        node.Draw();
    } else {
        LoadTextureS56(this, s);
        if (g_g2dCachedDraw.mode == G2D_DRAW_LIGHT) {
            clLightSpr node(s, g_g2dDrawMode);
            if (changed) {
                GXSetNumTexGens(1);
                GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
                GXSetNumChans(0);
                GXSetNumTevStages(1);
                GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP7, GX_COLOR_NULL);
                GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
                GXClearVtxDesc();
                GXSetVtxDescv(texDescS56);
                if (node.depth) {
                    GXSetVtxAttrFmtv(GX_VTXFMT0, texDepthS56);
                } else {
                    GXSetVtxAttrFmtv(GX_VTXFMT0, texFlatS56);
                }
            }
            node.Draw();
        } else {
            clSprite node(s, g_g2dDrawMode);
            if (changed) {
                GXSetNumTexGens(1);
                GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
                GXSetNumChans(1);
                GXSetNumTevStages(1);
                switch (node.mode) {
                case G2D_DRAW_TINT:
                    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_TEXA, GX_CC_RASA, GX_CC_RASC);
                    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    break;
                case G2D_DRAW_SILHOUETTE:
                    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASA, GX_CC_RASC);
                    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
                    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
                    break;
                default:
                    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
                    break;
                }
                GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP7, GX_COLOR0A0);
                GXClearVtxDesc();
                SetMixFormatS56(&node);
            }
            node.Draw();
        }
    }
}

static inline void LoadSpriteMatrix(G2DSprite *s) {
    PSMTXScale(s->matrix, s->u1 - s->u0, s->v0 - s->v1, 1.0f);
    PSMTXTransApply(s->matrix, s->matrix, s->u0, s->v1, 0.0f);
    GXLoadTexMtxImm(s->matrix, GX_TEXMTX0, GX_MTX2x4);
}

/* 0x801F7344: selects texture 0 and resets the description. */
static inline void SelectSpriteTextureU43(TPLHolder *owner, G2DSprite *s) {
    unsigned int count = owner->p->count;
    unsigned int index = 0;
    /* The bounds check is a byte-sized bool tested with a record-form
     * extrwi., the same as TPLHolder::SelectTexture's (index >= count) test. */
    if ((count == 0) & 0xFF) {
        __assert("G2DLoad.cpp", 0x476, "!(grp >= texmax)");
    }
    unsigned int last = count - 1;
    while (index >= count) {
        index = last;
    }
    s->texIndex = index;
    TPLTexture *entries = owner->p->textures;
    s->texWidth = entries[s->texIndex].width;
    s->texHeight = entries[s->texIndex].height;
    float h = s->texHeight;
    float w = s->texWidth;
    Vec2f origin;
    origin.x = 0.0f;
    origin.y = 0.0f;
    float invW = 1.0f / s->texWidth;
    float invH = 1.0f / s->texHeight;
    s->width = w;
    s->height = h;
    s->u0 = 0.5f * invW;
    s->u1 = invW * ((origin.x + w) - 0.5f);
    s->v1 = 0.5f * invH;
    s->v0 = invH * ((origin.y + h) - 0.5f);
    LoadSpriteMatrix(s);
}

void TPLHolder::InitSprite(G2DSprite *s) {
    SelectSpriteTextureU43(this, s);
    s->drawMode = 0;
    s->x = 320.0f;
    s->y = 240.0f;
    s->z = 1.0f;
    float h, w;
    G2DSprite_GetWrapSize(&w, &h);
    if (s->x >= w) {
        s->x -= w;
    } else if (s->x < -w) {
        s->x += w;
    }
    if (s->y >= h) {
        s->y -= h;
    } else if (s->y < -h) {
        s->y += h;
    }
    s->angle = 0.0f;
    while (s->angle > 6.283184f) {
        s->angle -= 6.283184f;
    }
    while (s->angle < 0.0f) {
        s->angle += 6.283184f;
    }
    s->rotSin = (float)sin(s->angle);
    s->rotCos = -(float)cos(s->angle);
    s->scaleX = 1.0f;
    s->scaleY = 1.0f;
    for (int i = 0; i < 4; i++) {
        s->colors[i] = -1;
    }
}

/* 0x801F7198: selects texture `index` of the owner's bank. */
static inline void SelectSpriteTexture(TPLHolder *owner, G2DSprite *s, unsigned int index) {
    unsigned int count = owner->p->count;
    if ((unsigned char)(index >= count) > 0) {
        __assert("G2DLoad.cpp", 0x476, "!(grp >= texmax)");
    }
    unsigned int last = count - 1;
    while (index >= count) {
        index = last;
    }
    s->texIndex = index;
    TPLTexture *entries = owner->p->textures;
    s->texWidth = entries[s->texIndex].width;
    s->texHeight = entries[s->texIndex].height;
    float h = s->texHeight;
    float w = s->texWidth;
    Vec2f origin;
    origin.x = 0.0f;
    origin.y = 0.0f;
    float invW = 1.0f / s->texWidth;
    float invH = 1.0f / s->texHeight;
    s->width = w;
    s->height = h;
    s->u0 = 0.5f * invW;
    s->u1 = invW * ((origin.x + w) - 0.5f);
    s->v1 = 0.5f * invH;
    s->v0 = invH * ((origin.y + h) - 0.5f);
    LoadSpriteMatrix(s);
}
void TPLHolder::SelectTexture(G2DSprite *s, unsigned int index) { SelectSpriteTexture(this, s, index); }

/* Scroll offsets, wrapped into the screen extent (0x801F6F7C..0x801F7198). */
static inline void Wrap(G2DSprite *s) {
    float w;
    float h;

    G2DSprite_GetWrapSize(&w, &h);
    if (s->x >= w) {
        s->x -= w;
    } else if (s->x < -w) {
        s->x += w;
    }
    if (s->y >= h) {
        s->y -= h;
    } else if (s->y < -h) {
        s->y += h;
    }
}

extern "C" {

void G2DSprite::SetPos(float x, float y, float z) {
    this->x = x;
    this->y = y;
    this->z = z;
    Wrap(this);
}

void G2DSprite::SetPos(Vec2f *pos, float z) {
    float y = pos->y;
    float x = pos->x;

    this->x = x;
    this->y = y;
    this->z = z;
    Wrap(this);
}

void G2DSprite::SetCenter(Vec2f *base, float z) {
    float x = base->x;
    float y = base->y;

    this->x = x + 0.5f * width;
    this->y = y + 0.5f * height;
    this->z = z;
    Wrap(this);
}

void G2DSprite::SetAngle(float angle) {
    this->angle = angle;
    while (this->angle > 6.283184f) {
        this->angle -= 6.283184f;
    }
    while (this->angle < 0.0f) {
        this->angle += 6.283184f;
    }
    rotSin = sin(this->angle);
    rotCos = -(float)cos(this->angle);
}

void G2DSprite::SetScale(float sx, float sy) {
    double ax = __fabs(sx);
    double ay = __fabs(sy);
    scaleX = ax;
    scaleY = ay;
}

void G2DSprite::SetRGBA(int r, int g, int b, int a) {
    unsigned int color =
        ((unsigned char)r << 24) | ((unsigned char)g << 16) | ((unsigned char)b << 8) | (unsigned char)a;
    for (int k = 0; k < 4; k++) {
        colors[k] = color;
    }
}

void G2DSprite::SetColor(unsigned int color) {
    for (int k = 0; k < 4; k++) {
        colors[k] = color;
    }
}

/* Blend mode 1 with the given GX source and destination factors (4, 1 is
 * additive). */
void G2DSprite::SetBlend(int src, int dst) {
    blend = 1;
    this->src = src;
    this->dst = dst;
}

/* Set a pixel-space texture rectangle, optionally reversing either axis (0x801F6D58). */
void G2DSprite::SetRect(G2DRect *rect, unsigned char flipX, unsigned char flipY) {
    float invW = 1.0f / texWidth;
    float invH = 1.0f / texHeight;
    float x, y, h;
    h = rect->height;
    y = rect->y;
    x = rect->x;
    float w = rect->width;
    width = w;
    height = h;
    float left = (0.5f + x) * invW;
    float right = invW * ((x + w) - 0.5f);
    float top = (0.5f + y) * invH;
    float bottom = invH * ((y + h) - 0.5f);
    if (flipX) {
        u0 = right;
        u1 = left;
    } else {
        u0 = left;
        u1 = right;
    }
    if (flipY) {
        v1 = bottom;
        v0 = top;
    } else {
        v1 = top;
        v0 = bottom;
    }
    LoadSpriteMatrix(this);
}
}

/* 0x801F6C2C: the same for a rectangle with two leading words. */
static inline float TextureScaleCoordinate(float coordinate, float inverseSize) { return coordinate * inverseSize; }
void G2DSprite::SetRect(G2DRectEntry *rect, unsigned char flipX, unsigned char flipY) {
    float invHeight;
    float invWidth;
    float y;
    float x;
    float height;
    float width;
    invWidth = 1.0f / texWidth;
    invHeight = 1.0f / texHeight;
    height = rect->height;
    y = rect->y;
    x = rect->x;
    width = rect->width;
    this->width = width;
    this->height = height;
    float left = TextureScaleCoordinate(0.5f + x, invWidth);
    float right = invWidth * ((x + width) - 0.5f);
    float top = TextureScaleCoordinate(0.5f + y, invHeight);
    float bottom = invHeight * ((y + height) - 0.5f);
    if (flipX) {
        u0 = right;
        u1 = left;
    } else {
        u0 = left;
        u1 = right;
    }
    if (flipY) {
        v1 = bottom;
        v0 = top;
    } else {
        v1 = top;
        v0 = bottom;
    }
    PSMTXScale(matrix, u1 - u0, v0 - v1, 1.0f);
    PSMTXTransApply(matrix, matrix, u0, v1, 0.0f);
    GXLoadTexMtxImm(matrix, GX_TEXMTX0, GX_MTX2x4);
}
