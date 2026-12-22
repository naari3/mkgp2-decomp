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
 * The destructors of the three nodes that G2DSprite_Draw builds on the stack
 * are generated right after it.
 *
 * The functions that are not virtual keep their old names and views of the
 * sprite description (SpriteTex801F and friends).
 *
 * Compiler: GC/2.6. The rect/position helpers (TextureSprite_SetRect, SpriteTex_SetRect,
 * ScrollState_SetPosHalfVel, ScrollState_SetPos) take a NON-const pointer: under 2.5+ a
 * pointer-to-const parameter gets its own alias set and its loads would be
 * hoisted above the stack stores before them. */
#include "game/types/size_t.h"
#include "game/types/Vec2f.h"
#include "game/types/ScrollState.h"
#include <dolphin/gx/GXStruct.h>

extern "C" {
void GXBegin(int, int, unsigned short);
void __assert(const char *, int, const char *);
void PSMTXScale(float[3][4], float, float, float);
void PSMTXTransApply(const float[3][4], float[3][4], float, float, float);
void GXLoadTexMtxImm(const float[3][4], int, int);
void G2DSprite_GetWrapSize(float *, float *);
double sin(double);
double cos(double);
void *memcpy(void *dst, const void *src, unsigned long n);
void *memset(void *dst, int c, unsigned long n);
void PSMTXCopy(const float src[3][4], float dst[3][4]);
void PSMTXIdentity(float m[3][4]);
void GXSetBlendMode(int, int, int, int);
void GXSetNumTexGens(int);
void GXSetNumChans(int);
void GXSetNumTevStages(int);
void GXSetTevOrder(int, int, int, int);
void GXSetTevOp(int, int);
void GXClearVtxDesc();
void GXSetVtxDescv(const void *);
void GXSetVtxAttrFmtv(int, const void *);
void GXSetTexCoordGen2(int, int, int, int, int, int);
void GXLoadTexObj(void *, int);
void GXLoadTlut(void *, int);
void GXSetTevColorIn(int, int, int, int, int);
void GXSetTevColorOp(int, int, int, int, int, int);
void GXSetTevAlphaIn(int, int, int, int, int);
void GXSetTevAlphaOp(int, int, int, int, int, int);
void GXSetChanCtrl(int, int, int, int, int, int, int);
void GXSetAlphaCompare(int, int, int, int, int);
void GXSetZCompLoc(int);
void GXSetZMode(int, int, int);
void NamCamTexture_Restore(void *);
void NamCamTexture_ctor(void *);
void OverlayView_Setup(unsigned int);
void HSD_StateInvalidate(unsigned int);
}

/* ---- the sprite description the nodes draw ---- */
struct DrawDesc801F {
    float x, y, anchorX, anchorY, z;
    int i14;
    unsigned short h18, h1A;
    float u0, v1, u1, v0;
    int i2C;
    float width, height, angle, scaleX, scaleY;
    unsigned int colors[4];
};
struct SpriteTex801F : DrawDesc801F {
    int blend, src, dst, logic;
    float matrix[3][4];
};
struct TextureEntry801F { char pad[0x30]; unsigned short width, height; char tail[0x10]; };
struct TextureBank801F { void *p0, *palette, *p8; unsigned int count; TextureEntry801F *textures; };
struct TextureOwner801F { TextureBank801F *bank; };
struct TextureRect801F { float x, y, width, height; };
struct PaletteEntry801F { void *texture; void *tlut; };
extern "C" PaletteEntry801F *TEXGetPaletteEntry(void *, unsigned int);

/* ---- GX vertex descriptor and attribute format tables (0x803BEDC0) ---- */
/* Vertex descriptions and attribute formats: position and colour, position
 * and texture coordinates, or all three; xy (flat) or xyz (depth). The
 * terminators' count and type words are leftovers. mix*S56 hold the list
 * twice, read from an offset. */
extern "C" const GXVtxDescList kG2DPosColorVtxDesc[4] = { { GX_VA_POS, GX_DIRECT }, { GX_VA_CLR0, GX_DIRECT }, { GX_VA_NULL, GX_DIRECT }, { (GXAttr)0, GX_NONE } };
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
    clSprInterface(SpriteTex801F *d, unsigned char z) { desc = d; depth = z; }
    virtual ~clSprInterface() {}
    virtual void Setup() = 0;
    virtual void Draw() = 0;
    SpriteTex801F *desc;
    unsigned char depth;
};

/* textured and coloured quad; mode = blend mode of the description */
class clSprite : public clSprInterface {
public:
    clSprite(SpriteTex801F *d, unsigned char z) : clSprInterface(d, z) { mode = d->i2C; }
    virtual ~clSprite() {}
    virtual void Setup();
    virtual void Draw();
    int mode;
};

/* textured quad */
class clLightSpr : public clSprInterface {
public:
    clLightSpr(SpriteTex801F *d, unsigned char z) : clSprInterface(d, z) {}
    virtual ~clLightSpr() {}
    virtual void Setup();
    virtual void Draw();
};

/* coloured quad */
class clTile : public clSprInterface {
public:
    clTile(SpriteTex801F *d, unsigned char z) : clSprInterface(d, z) {}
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

struct CachedDraw801F { int mode; TextureEntry801F *texture; };
extern "C" {
unsigned char g_g2dDrawMode;
CachedDraw801F g_g2dCachedDraw;
}

static inline void DrawPosition801F(float x, float y) {
    *(volatile float *)0xCC008000 = x;
    *(volatile float *)0xCC008000 = y;
}
static inline void DrawPositionDepth801F(float x, float y, float z) {
    *(volatile float *)0xCC008000 = x;
    *(volatile float *)0xCC008000 = y;
    *(volatile float *)0xCC008000 = z;
}
static inline void DrawUV801F(float u, float v) {
    *(volatile float *)0xCC008000 = u;
    *(volatile float *)0xCC008000 = v;
}
static inline void DrawColor801F(unsigned int color) {
    *(volatile unsigned int *)0xCC008000 = color;
}

/* corners of a rotated, scaled quad */
struct DrawQuad7F50 {
    float x0, y0, x1, y1, x2, y2, x3, y3;
    DrawQuad7F50(DrawDesc801F *d) {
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
            float sine = 0.5f * d->anchorX;
            cosPart = 0.5f * d->anchorY;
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
    DrawQuad7F50(DrawDesc801F *d, int) {
        float h, w, top, left, sinPart, wx, dx, right, bottom, cosPart, dy, centerX, centerY;
        double width = __fabs(d->width * d->scaleX);
        double height = __fabs(d->height * d->scaleY);
        w = width;
        h = height;
        float zero = 0.0f;
        if (zero == d->angle) {
            dx = zero;
            sinPart = dx;
            cosPart = -0.5f;
        } else {
            float sine = 0.5f * d->anchorX;
            cosPart = 0.5f * d->anchorY;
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
    ~DrawQuad7F50() {}
};

static inline void DrawPositionDepth7F50(float x, float y, const DrawDesc801F *description) {
    float z = description->z;
    DrawPositionDepth801F(x, y, z);
}

/* ==== definitions, highest address first ==== */

/* clTile::Setup @ 0x801F894C */
void clTile::Setup() {
    GXSetNumTexGens(0);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 255, 255, 4);
    GXSetTevOp(0, 4);
    GXClearVtxDesc();
    GXSetVtxDescv(kG2DPosColorVtxDesc);
    if (depth) {
        GXSetVtxAttrFmtv(0, colorDepthS56);
    } else {
        GXSetVtxAttrFmtv(0, colorFlatS56);
    }
}

/* clTile::Draw @ 0x801F8728 */
void clTile::Draw() {
    DrawQuad7F50 quad(desc);
    GXBegin(128, 0, 4);
    if (!depth) {
        DrawPosition801F(quad.x0, quad.y0);
        DrawColor801F(desc->colors[0]);
        DrawPosition801F(quad.x1, quad.y1);
        DrawColor801F(desc->colors[1]);
        DrawPosition801F(quad.x2, quad.y2);
        DrawColor801F(desc->colors[2]);
        DrawPosition801F(quad.x3, quad.y3);
        DrawColor801F(desc->colors[3]);
    } else {
        DrawPositionDepth7F50(quad.x0, quad.y0, desc);
        DrawColor801F(desc->colors[0]);
        DrawPositionDepth7F50(quad.x1, quad.y1, desc);
        DrawColor801F(desc->colors[1]);
        DrawPositionDepth7F50(quad.x2, quad.y2, desc);
        DrawColor801F(desc->colors[2]);
        DrawPositionDepth7F50(quad.x3, quad.y3, desc);
        DrawColor801F(desc->colors[3]);
    }
}

/* clLightSpr::Setup @ 0x801F8668 */
void clLightSpr::Setup() {
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 7, 255);
    GXSetTevOp(0, 3);
    GXClearVtxDesc();
    GXSetVtxDescv(texDescS56);
    if (depth) {
        GXSetVtxAttrFmtv(0, texDepthS56);
    } else {
        GXSetVtxAttrFmtv(0, texFlatS56);
    }
}

/* clLightSpr::Draw @ 0x801F8404 */
void clLightSpr::Draw() {
    DrawQuad7F50 quad(desc, 0);
    GXBegin(128, 0, 4);
    if (!depth) {
        DrawPosition801F(quad.x0, quad.y0);
        DrawUV801F(desc->u0, desc->v0);
        DrawPosition801F(quad.x1, quad.y1);
        DrawUV801F(desc->u0, desc->v1);
        DrawPosition801F(quad.x2, quad.y2);
        DrawUV801F(desc->u1, desc->v1);
        DrawPosition801F(quad.x3, quad.y3);
        DrawUV801F(desc->u1, desc->v0);
    } else {
        DrawPositionDepth7F50(quad.x0, quad.y0, desc);
        DrawUV801F(desc->u0, desc->v0);
        DrawPositionDepth7F50(quad.x1, quad.y1, desc);
        DrawUV801F(desc->u0, desc->v1);
        DrawPositionDepth7F50(quad.x2, quad.y2, desc);
        DrawUV801F(desc->u1, desc->v1);
        DrawPositionDepth7F50(quad.x3, quad.y3, desc);
        DrawUV801F(desc->u1, desc->v0);
    }
}

/* clSprite::Setup @ 0x801F8250 */
void clSprite::Setup() {
    int offset;
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    switch (mode) {
    case 1:
        GXSetTevColorIn(0, 8, 9, 11, 10);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        break;
    case 2:
        GXSetTevColorIn(0, 15, 15, 11, 10);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(0, 7, 4, 5, 7);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        break;
    default:
        GXSetTevOp(0, 0);
        break;
    }
    GXSetTevOrder(0, 0, 7, 4);
    GXClearVtxDesc();
    offset = 0;
    if (mode == 1 || mode == 2) offset = 4;
    GXSetVtxDescv(mixDescS56);
    if (depth) {
        GXSetVtxAttrFmtv(0, &mixDepthS56[offset]);
    } else {
        GXSetVtxAttrFmtv(0, &mixFlatS56[offset]);
    }
}

/* clSprite::Draw @ 0x801F7F50 (~DrawQuad7F50 follows at 0x801F8214) */
void clSprite::Draw() {
    DrawQuad7F50 quad(desc);
    GXBegin(128, 0, 4);
    if (!depth) {
        DrawPosition801F(quad.x0, quad.y0);
        DrawColor801F(desc->colors[0]);
        DrawUV801F(desc->u0, desc->v0);
        DrawPosition801F(quad.x1, quad.y1);
        DrawColor801F(desc->colors[1]);
        DrawUV801F(desc->u0, desc->v1);
        DrawPosition801F(quad.x2, quad.y2);
        DrawColor801F(desc->colors[2]);
        DrawUV801F(desc->u1, desc->v1);
        DrawPosition801F(quad.x3, quad.y3);
        DrawColor801F(desc->colors[3]);
        DrawUV801F(desc->u1, desc->v0);
    } else {
        DrawPositionDepth7F50(quad.x0, quad.y0, desc);
        DrawColor801F(desc->colors[0]);
        DrawUV801F(desc->u0, desc->v0);
        DrawPositionDepth7F50(quad.x1, quad.y1, desc);
        DrawColor801F(desc->colors[1]);
        DrawUV801F(desc->u0, desc->v1);
        DrawPositionDepth7F50(quad.x2, quad.y2, desc);
        DrawColor801F(desc->colors[2]);
        DrawUV801F(desc->u1, desc->v1);
        DrawPositionDepth7F50(quad.x3, quad.y3, desc);
        DrawColor801F(desc->colors[3]);
        DrawUV801F(desc->u1, desc->v0);
    }
}

/* Default constructor for a draw-node description (0x801F7E98). */
struct NodeDescInit {
    float color[4];
    float f10;
    int i14;
    unsigned short h18;
    unsigned short h1A;
    float f1C;
    float f20;
    float f24;
    float f28;
    int i2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    float f40;
    char tag[16];
    int i54;
    int i58;
    int i5C;
    int i60;
    float mtx[3][4];

    NodeDescInit();
};

NodeDescInit::NodeDescInit() {
    i2C = 0;
    f38 = 0.0f;
    f3C = 1.0f;
    f40 = 1.0f;
    i54 = 1;
    i58 = 4;
    i5C = 5;
    i60 = 15;
    f34 = 1.0f;
    f30 = 1.0f;
    color[3] = 0.0f;
    color[2] = 0.0f;
    color[1] = 0.0f;
    color[0] = 0.0f;
    f10 = 0.0f;
    i14 = 0;
    h1A = 1;
    h18 = 1;
    f20 = 0.0f;
    f1C = 0.0f;
    f28 = 1.0f;
    f24 = 1.0f;
    memset(tag, -1, 16);
    PSMTXIdentity(mtx);
}

/* Copy-assignment for a draw-node description (0x801F7DAC). */
struct Rect4f {
    float a, b, c, d;
};

struct Pair16 {
    unsigned short a, b;
};

struct Quad32 {
    int a, b, c, d;
};

struct Vec3fG2D {
    float x, y, z;
};

struct NodeDesc {
    char name[16];
    float f10;
    int i14;
    Pair16 h18;
    Rect4f r1C;
    int i2C;
    Vec2f v30;
    Vec3fG2D v38;
    char tag[16];
    Quad32 q54;
    float mtx[3][4];

    NodeDesc &operator=(const NodeDesc &o);
};

NodeDesc &NodeDesc::operator=(const NodeDesc &o) {
    i2C = o.i2C;
    v38 = o.v38;
    v30 = o.v30;
    memcpy(name, o.name, 16);
    f10 = o.f10;
    i14 = o.i14;
    h18 = o.h18;
    r1C = o.r1C;
    memcpy(tag, o.tag, 16);
    q54 = o.q54;
    PSMTXCopy(o.mtx, mtx);
    return *this;
}

void *operator new(size_t);
void operator delete(void *);

#include "game/types/clTPLLoad.h"

/* Owns one clTPLLoad: TPLHolder_ctor (0x801F7D50) loads it by name,
 * TPLHolder_dtor (0x801F7CD8) deletes it. */
struct TPLHolder {
    clTPLLoad *p;
    TPLHolder(const char *name);
    ~TPLHolder();
};

TPLHolder::TPLHolder(const char *name) {
    p = new clTPLLoad(name);
}

TPLHolder::~TPLHolder() {
    if (p != 0) {
        delete p;
        p = 0;
    }
}

extern "C" {

/* GX_EndDraw @ 0x801F7C18: leaves the 2D pass. */
void GX_EndDraw(unsigned int mode) {
    g_g2dDrawMode = (unsigned char)mode;
    GXSetZCompLoc(0);
    if (mode & 0xFF) {
        GXSetZMode(1, 3, 1);
    } else {
        GXSetZMode(0, 7, 1);
    }
    NamCamTexture_ctor(&g_g2dSavedGXState);
    OverlayView_Setup(mode);
    GXSetAlphaCompare(4, 0, 1, 4, 0);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    g_g2dCachedDraw.mode = 5;
    g_g2dCachedDraw.texture = 0;
}

/* GX_BeginDraw @ 0x801F7B98: enters the 2D pass. */
void GX_BeginDraw(void) {
    GXSetChanCtrl(4, 1, 1, 1, 1, 2, 2);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZCompLoc(1);
    GXSetZMode(1, 3, 1);
    NamCamTexture_Restore(&g_g2dSavedGXState);
    HSD_StateInvalidate(0xFFFFFFFF);
}

void G2DSprite_Draw(TextureOwner801F *owner, SpriteTex801F *s);

/* 0x801F7B74 */
void G2DSprite_DrawAtZ(void *owner, char *self, float value) {
    *(float *)(self + 0x10) = value;
    G2DSprite_Draw((TextureOwner801F *)owner, (SpriteTex801F *)self);
}

}

static inline void SetMixFormatS56(clSprite *node) {
    int offset = 0;
    if (node->mode == 1 || node->mode == 2) offset = 4;
    GXSetVtxDescv(mixDescS56);
    if (node->depth) { const GXVtxAttrFmtList *table = mixDepthS56; GXSetVtxAttrFmtv(0, &table[offset]); }
    else { const GXVtxAttrFmtList *table = mixFlatS56; GXSetVtxAttrFmtv(0, &table[offset]); }
}
static inline TextureEntry801F *GetTextureEntriesS56(const TextureBank801F *bank) { return bank->textures; }
static inline void LoadTextureS56(TextureOwner801F *owner, SpriteTex801F *s) {
    TextureBank801F *bank = owner->bank;
    TextureEntry801F *entries = GetTextureEntriesS56(bank);
    if (g_g2dCachedDraw.texture != &entries[s->i14]) {
        g_g2dCachedDraw.texture = &entries[s->i14];
        PaletteEntry801F *entry = TEXGetPaletteEntry(bank->palette, s->i14);
        if (!entry->tlut) GXLoadTexObj(&entries[s->i14], 7);
        else { GXLoadTlut((char *)&entries[s->i14] + 0x20, 0); GXLoadTexObj(&entries[s->i14], 7); }
    }
}

/* G2DSprite_Draw: draws one sprite description with the node for its blend
 * mode (4 coloured, 3 textured, else mixed). ~clLightSpr (0x801F7A74),
 * ~clTile (0x801F7AD0) and ~clSprInterface (0x801F7B2C) follow it. */
extern "C" void G2DSprite_Draw(TextureOwner801F *owner, SpriteTex801F *s) {
    unsigned char changed = 0;
    if (g_g2dCachedDraw.mode != s->i2C) { g_g2dCachedDraw.mode = s->i2C; changed = 1; }
    GXSetBlendMode(s->blend, s->src, s->dst, s->logic);
    if (g_g2dCachedDraw.mode == 4) {
        clTile node(s, g_g2dDrawMode);
        if (changed) {
            GXSetNumTexGens(0); GXSetNumChans(1); GXSetNumTevStages(1);
            GXSetTevOrder(0, 255, 255, 4); GXSetTevOp(0, 4);
            GXClearVtxDesc(); GXSetVtxDescv(kG2DPosColorVtxDesc);
            if (node.depth) GXSetVtxAttrFmtv(0, colorDepthS56); else GXSetVtxAttrFmtv(0, colorFlatS56);
        }
        node.Draw();
    } else {
        LoadTextureS56(owner, s);
        if (g_g2dCachedDraw.mode == 3) {
            clLightSpr node(s, g_g2dDrawMode);
            if (changed) {
                GXSetNumTexGens(1); GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
                GXSetNumChans(0); GXSetNumTevStages(1); GXSetTevOrder(0, 0, 7, 255); GXSetTevOp(0, 3);
                GXClearVtxDesc(); GXSetVtxDescv(texDescS56);
                if (node.depth) GXSetVtxAttrFmtv(0, texDepthS56); else GXSetVtxAttrFmtv(0, texFlatS56);
            }
            node.Draw();
        } else {
            clSprite node(s, g_g2dDrawMode);
            if (changed) {
                GXSetNumTexGens(1); GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
                GXSetNumChans(1); GXSetNumTevStages(1);
                switch (node.mode) {
                case 1: GXSetTevColorIn(0, 8, 9, 11, 10); GXSetTevColorOp(0, 0, 0, 0, 1, 0); break;
                case 2: GXSetTevColorIn(0, 15, 15, 11, 10); GXSetTevColorOp(0, 0, 0, 0, 1, 0);
                    GXSetTevAlphaIn(0, 7, 4, 5, 7); GXSetTevAlphaOp(0, 0, 0, 0, 1, 0); break;
                default: GXSetTevOp(0, 0); break;
                }
                GXSetTevOrder(0, 0, 7, 4); GXClearVtxDesc();
                SetMixFormatS56(&node);
            }
            node.Draw();
        }
    }
}

static inline void LoadSpriteMatrix801F(SpriteTex801F *s) {
    PSMTXScale(s->matrix, s->u1 - s->u0, s->v0 - s->v1, 1.0f);
    PSMTXTransApply(s->matrix, s->matrix, s->u0, s->v1, 0.0f);
    GXLoadTexMtxImm(s->matrix, 30, 1);
}

/* 0x801F7344: selects texture 0 and resets the description. */
static inline void SelectSpriteTextureU43(TextureOwner801F *owner, SpriteTex801F *s) {
    unsigned int count = owner->bank->count;
    unsigned int index = 0;
    /* The bounds check is a byte-sized bool tested with a record-form
     * extrwi., the same as G2DSprite_SelectTexture's (index >= count) test. */
    if ((count == 0) & 0xFF) __assert("G2DLoad.cpp", 0x476, "!(grp >= texmax)");
    unsigned int last = count - 1;
    while (index >= count) index = last;
    s->i14 = index;
    TextureEntry801F *entries = owner->bank->textures;
    s->h18 = entries[s->i14].width;
    s->h1A = entries[s->i14].height;
    float h = s->h1A;
    float w = s->h18;
    Vec2f origin;
    origin.x = 0.0f;
    origin.y = 0.0f;
    float invW = 1.0f / s->h18;
    float invH = 1.0f / s->h1A;
    s->width = w;
    s->height = h;
    s->u0 = 0.5f * invW;
    s->u1 = invW * ((origin.x + w) - 0.5f);
    s->v1 = 0.5f * invH;
    s->v0 = invH * ((origin.y + h) - 0.5f);
    LoadSpriteMatrix801F(s);
}

extern "C" void G2DSprite_Init(TextureOwner801F *owner, SpriteTex801F *s) {
    SelectSpriteTextureU43(owner, s);
    s->i2C = 0;
    s->x = 320.0f;
    s->y = 240.0f;
    s->z = 1.0f;
    float h, w;
    G2DSprite_GetWrapSize(&w, &h);
    if (s->x >= w) s->x -= w; else if (s->x < -w) s->x += w;
    if (s->y >= h) s->y -= h; else if (s->y < -h) s->y += h;
    s->angle = 0.0f;
    while (s->angle > 6.283184f) s->angle -= 6.283184f;
    while (s->angle < 0.0f) s->angle += 6.283184f;
    s->anchorX = (float)sin(s->angle);
    s->anchorY = -(float)cos(s->angle);
    s->scaleX = 1.0f;
    s->scaleY = 1.0f;
    s->colors[0] = -1; s->colors[1] = -1; s->colors[2] = -1; s->colors[3] = -1;
}

/* 0x801F7198: selects texture `index` of the owner's bank. */
static inline void SelectTexture(TextureOwner801F *owner, SpriteTex801F *s, unsigned int index) {
    unsigned int count = owner->bank->count;
    if ((unsigned char)(index >= count) > 0) __assert("G2DLoad.cpp", 0x476, "!(grp >= texmax)");
    unsigned int last = count - 1;
    while (index >= count) index = last;
    s->i14 = index;
    TextureEntry801F *entries = owner->bank->textures;
    s->h18 = entries[s->i14].width;
    s->h1A = entries[s->i14].height;
    float h = s->h1A;
    float w = s->h18;
    Vec2f origin;
    origin.x = 0.0f;
    origin.y = 0.0f;
    float invW = 1.0f / s->h18;
    float invH = 1.0f / s->h1A;
    s->width = w;
    s->height = h;
    s->u0 = 0.5f * invW;
    s->u1 = invW * ((origin.x + w) - 0.5f);
    s->v1 = 0.5f * invH;
    s->v0 = invH * ((origin.y + h) - 0.5f);
    LoadSpriteMatrix801F(s);
}
extern "C" void G2DSprite_SelectTexture(TextureOwner801F *owner, SpriteTex801F *s, unsigned int index) {
    SelectTexture(owner, s, index);
}

/* Scroll offsets, wrapped into the screen extent (0x801F6F7C..0x801F7198). */
static inline void Wrap(ScrollState *s) {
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

void ScrollState_SetXY(ScrollState *s, float x, float y, float speed) {
    s->x = x;
    s->y = y;
    s->speed = speed;
    Wrap(s);
}

void ScrollState_SetPos(ScrollState *s, Vec2f *pos, float speed) {
    float y = pos->y;
    float x = pos->x;

    s->x = x;
    s->y = y;
    s->speed = speed;
    Wrap(s);
}

void ScrollState_SetPosHalfVel(ScrollState *s, Vec2f *base, float speed) {
    float x = base->x;
    float y = base->y;

    s->x = x + 0.5f * s->velX;
    s->y = y + 0.5f * s->velY;
    s->speed = speed;
    Wrap(s);
}

typedef struct Spinner {
    char pad00[0x8];
    float sinA;
    float cosA;
    char pad10[0x38 - 0x10];
    float angle;
} Spinner;

void Spinner_SetAngle(Spinner *self, float angle)
{
    self->angle = angle;
    while (self->angle > 6.283184f) {
        self->angle -= 6.283184f;
    }
    while (self->angle < 0.0f) {
        self->angle += 6.283184f;
    }
    self->sinA = sin(self->angle);
    self->cosA = -(float)cos(self->angle);
}

typedef struct SpriteParams {
    char pad00[0x3C];
    float scaleX;
    float scaleY;
    unsigned int color[4];
    int hasPos;
    int x;
    int y;
} SpriteParams;

void SpriteParams_SetScale(SpriteParams *s, float sx, float sy) {
    double ax = __fabs(sx);
    double ay = __fabs(sy);
    s->scaleX = ax;
    s->scaleY = ay;
}

void SpriteParams_SetRGBA(SpriteParams *s, unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    unsigned int color = (r << 24) | (g << 16) | (b << 8) | a;
    s->color[0] = color;
    s->color[1] = color;
    s->color[2] = color;
    s->color[3] = color;
}

void SpriteParams_SetColor(SpriteParams *s, unsigned int color) {
    s->color[0] = color;
    s->color[1] = color;
    s->color[2] = color;
    s->color[3] = color;
}

void SpriteParams_SetPos(SpriteParams *s, int x, int y) {
    s->hasPos = 1;
    s->x = x;
    s->y = y;
}

/* Set a pixel-space texture rectangle, optionally reversing either axis (0x801F6D58). */
void SpriteTex_SetRect(SpriteTex801F *s, TextureRect801F *rect, unsigned char flipX, unsigned char flipY) {
    float invW = 1.0f / s->h18;
    float invH = 1.0f / s->h1A;
    float x, y, h;
    h = rect->height;
    y = rect->y;
    x = rect->x;
    float w = rect->width;
    s->width = w;
    s->height = h;
    float left = (0.5f + x) * invW;
    float right = invW * ((x + w) - 0.5f);
    float top = (0.5f + y) * invH;
    float bottom = invH * ((y + h) - 0.5f);
    if (flipX) { s->u0 = right; s->u1 = left; }
    else { s->u0 = left; s->u1 = right; }
    if (flipY) { s->v1 = bottom; s->v0 = top; }
    else { s->v1 = top; s->v0 = bottom; }
    LoadSpriteMatrix801F(s);
}

}

/* 0x801F6C2C: the same for a sprite whose rectangle has two leading words. */
struct TextureSprite801F {
    DrawDesc801F desc;
    char reserved54[0x10];
    float textureMatrix[3][4];
};
struct TextureRectB801F { float reserved[2]; float x, y, width, height; };
static inline float TextureScaleCoordinate(float coordinate, float inverseSize) {
    return coordinate * inverseSize;
}
extern "C" void TextureSprite_SetRect(TextureSprite801F *self, TextureRectB801F *rect,
                            unsigned char flipX, unsigned char flipY) {
    float half;
    float invHeight;
    float one;
    float invWidth;
    float y;
    float x;
    float height;
    float width;
    one = 1.0f;
    half = 0.5f;
    invWidth = one / self->desc.h18;
    invHeight = one / self->desc.h1A;
    height = rect->height;
    y = rect->y;
    x = rect->x;
    width = rect->width;
    self->desc.width = width;
    self->desc.height = height;
    float left = TextureScaleCoordinate(half + x, invWidth);
    float right = invWidth * ((x + width) - half);
    float top = TextureScaleCoordinate(half + y, invHeight);
    float bottom = invHeight * ((y + height) - half);
    if (flipX) { self->desc.u0 = right; self->desc.u1 = left; }
    else { self->desc.u0 = left; self->desc.u1 = right; }
    if (flipY) { self->desc.v1 = bottom; self->desc.v0 = top; }
    else { self->desc.v1 = top; self->desc.v0 = bottom; }
    PSMTXScale(self->textureMatrix, self->desc.u1 - self->desc.u0,
               self->desc.v0 - self->desc.v1, 1.0f);
    PSMTXTransApply(self->textureMatrix, self->textureMatrix,
                    self->desc.u0, self->desc.v1, 0.0f);
    GXLoadTexMtxImm(self->textureMatrix, 30, 1);
}
