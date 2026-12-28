/* clScreenEffect (screen transition effects), 0x8007E390..0x800806D4.
 *
 * The class and its base teSingleton<clScreenEffect> are real C++ here: the
 * compiler emits both vtables, the RTTI records and the class-name strings
 * (names from the game's RTTI, tools/rtti_classes.py). The unit is built with
 * `-inline deferred,auto -RTTI on`: the class data comes out before the jump
 * tables, and functions come out in reverse source order, so the file reads
 * from the last address to the first. The member types and most functions
 * still carry the working names of the earlier C-style version.
 * The member holders and teSingleton are templates from headers, so under
 * -sym on their out-of-line destructors follow the file's .text; the dead
 * out-of-line constructor at the end generates them where the target has
 * them (docs/notes/rtti_classes.md, "clScreenEffect"). */
#include "game/Clamp.h"
#include "game/TransitionEffect.h"
#include "game/types/clCamera.h"
#include "game/types/size_t.h"
#include "game/TransitionEffectPrivate.h"
#include "game/singleton.h"

#include "game/types/operator_new.h"
#include "game/types/clScreenEffect.h"
#include "game/types/ScopedTimer.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/types/TransitionTextureVertex.h"
#include "game/StrPcbDevice.h"

#include "game/types/operator_new.h"
#include "game/clTPLLoad.h"
#include "game/types/math_fns.h"
#include "game/clGame.h"
#include "game/clNormal3D.h"
#include "sysdolphin/baselib/state.h"

inline clScreenEffect *clScreenEffect::Create() {
    if (GetInstance() == 0) {
        new clScreenEffect;
    }
    return GetInstance();
}

/* GX setup shared by the screen-space effects. */
extern "C" {
GXTexObj *BackupBuffer_InitAsTexture(); /* BootDispatcher.cpp; its header stays free of the GX types */
}

static inline void ScreenProjection(Mtx44 projection) {
    C_MTXOrtho(projection, 240.0f, -240.0f, -320.0f, 320.0f, 100.0f, 1000.0f);
    GXSetProjection(projection, GX_ORTHOGRAPHIC);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    GXSetScissor(0, 0, 640, 480);
}
/* One look-at camera per effect. Each helper has its own eye, up and target
 * initializers: the compiler makes a function's initializer templates when
 * it reads the function, so the eighteen vectors at .rodata 0x80311CA0 stand
 * in the order of these definitions, not in the order of the calls, and
 * the flash and the quad pass share the three of FlashCamera. */
static inline void IrisCamera(Mtx view, double angle) {
    Vec eye = { 0.0f, 0.0f, -300.0f };
    Vec up = { 0.0f, 0.0f, 0.0f };
    up.x = cosf(angle);
    up.y = -sinf(angle);
    Vec target = { 0.0f, 0.0f, 0.0f };
    C_MTXLookAt(view, &eye, &up, &target);
    GXLoadPosMtxImm(view, GX_PNMTX0);
}
static inline void FadeCamera(Mtx view) {
    Vec eye = { 0.0f, 0.0f, -300.0f };
    static float angle = 90.0f;
    Vec up = { 0.0f, 0.0f, 0.0f };
    up.x = cosf(0.017453292519943295 * angle);
    up.y = -sinf(0.017453292519943295 * angle);
    Vec target = { 0.0f, 0.0f, 0.0f };
    C_MTXLookAt(view, &eye, &up, &target);
    GXLoadPosMtxImm(view, GX_PNMTX0);
}
static inline void ShakeCamera(Mtx view) {
    Vec eye = { 0.0f, 0.0f, -300.0f };
    static float angle = 90.0f;
    Vec up = { 0.0f, 0.0f, 0.0f };
    up.x = cosf(0.017453292519943295 * angle);
    up.y = -sinf(0.017453292519943295 * angle);
    Vec target = { 0.0f, 0.0f, 0.0f };
    C_MTXLookAt(view, &eye, &up, &target);
    GXLoadPosMtxImm(view, GX_PNMTX0);
}
static inline void FlashCamera(Mtx view, double angle) {
    Vec eye = { 0.0f, 0.0f, -300.0f };
    Vec up = { 0.0f, 0.0f, 0.0f };
    up.x = cosf(angle);
    up.y = -sinf(angle);
    Vec target = { 0.0f, 0.0f, 0.0f };
    C_MTXLookAt(view, &eye, &up, &target);
    GXLoadPosMtxImm(view, GX_PNMTX0);
}
static inline void RouletteQuadCamera(Mtx view, double angle) {
    Vec eye = { 0.0f, 0.0f, -300.0f };
    Vec up = { 0.0f, 0.0f, 0.0f };
    up.x = cosf(angle);
    up.y = -sinf(angle);
    Vec target = { 0.0f, 0.0f, 0.0f };
    C_MTXLookAt(view, &eye, &up, &target);
    GXLoadPosMtxImm(view, GX_PNMTX0);
}
static inline void RouletteOverlayCamera(Mtx view) {
    Vec eye = { 0.0f, 0.0f, -300.0f };
    static float angle = 90.0f;
    Vec up = { 0.0f, 0.0f, 0.0f };
    up.x = cosf(0.017453292519943295 * angle);
    up.y = -sinf(0.017453292519943295 * angle);
    Vec target = { 0.0f, 0.0f, 0.0f };
    C_MTXLookAt(view, &eye, &up, &target);
    GXLoadPosMtxImm(view, GX_PNMTX0);
}
static inline void ScreenVertexFormat(bool textured) {
    GXClearVtxDesc();
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    if (textured) {
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    }
}
static inline void RestoreScreenChannel() {
    GXSetChanCtrl(GX_COLOR0A0, GX_ENABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT0, GX_DF_CLAMP, GX_AF_NONE);
}
extern "C" void TransitionEffect_DrawCarRouletteAndQuad(TransitionRouletteInit *self, float fade, float angle);

extern "C" void TransitionEffect_DrawCarRouletteOverlay(TransitionRouletteInit *);

static inline void ScreenFlatMaterial(GXBlendFactor dst) {
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, dst, GX_LO_SET);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
}
static inline void ScreenTexturedMaterial() {
    GXLoadTexObj(BackupBuffer_InitAsTexture(), GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
}
/* One 640x480 quad of colour (r, g, b, a) over the screen. */
static inline void ScreenFlatQuad(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    float y1, x1, y0, x0;
    x0 = -320.0f;
    y0 = -240.0f;
    x1 = 320.0f;
    y1 = 240.0f;
    GXPosition2f32(x0, y0);
    GXColor4u8(r, g, b, a);
    GXPosition2f32(x1, y0);
    GXColor4u8(r, g, b, a);
    GXPosition2f32(x1, y1);
    GXColor4u8(r, g, b, a);
    GXPosition2f32(x0, y1);
    GXColor4u8(r, g, b, a);
}
/* Four textured quads that frame a 140x60 hole in the middle of the screen
 * (bright at the edges, faint at the hole), shifted by (ox, oy). */
static inline void ScreenTableQuad(float ox, float oy) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 16);
    static TransitionTextureVertex verts[16] = {
        { -5.0f, -5.0f, 5.0f, 5.0f, 0xFFFFFFF0 },       { 645.0f, -5.0f, 635.0f, 5.0f, 0xFFFFFFF0 },
        { 390.0f, 210.0f, 390.0f, 210.0f, 0xFFFFFF40 }, { 250.0f, 210.0f, 250.0f, 210.0f, 0xFFFFFF40 },
        { 250.0f, 270.0f, 250.0f, 270.0f, 0xFFFFFF40 }, { 390.0f, 270.0f, 390.0f, 270.0f, 0xFFFFFF40 },
        { 645.0f, 485.0f, 635.0f, 475.0f, 0xFFFFFFF0 }, { -5.0f, 485.0f, 5.0f, 475.0f, 0xFFFFFFF0 },
        { 250.0f, 210.0f, 250.0f, 210.0f, 0xFFFFFF40 }, { 250.0f, 270.0f, 250.0f, 270.0f, 0xFFFFFF40 },
        { -5.0f, 485.0f, 5.0f, 475.0f, 0xFFFFFFF0 },    { -5.0f, -5.0f, 5.0f, 5.0f, 0xFFFFFFF0 },
        { 645.0f, -5.0f, 635.0f, 5.0f, 0xFFFFFFF0 },    { 645.0f, 485.0f, 635.0f, 475.0f, 0xFFFFFFF0 },
        { 390.0f, 270.0f, 390.0f, 270.0f, 0xFFFFFF40 }, { 390.0f, 210.0f, 390.0f, 210.0f, 0xFFFFFF40 }
    };
    TransitionTextureVertex *v = verts;
    for (int i = 0; i < 16; ++i) {
        GXPosition2f32((v[0].x - 320.0f) + ox, (v[0].y - 240.0f) + oy);
        GXColor1u32(v[0].color);
        GXTexCoord2f32(0.0015625f * v[0].u, 0.0020833334f * v[0].v);
        ++v;
    }
}
static inline void ScreenFlashSetup() {
    Mtx44 projection3;
    Mtx view3;
    ScreenProjection(projection3);
    FlashCamera(view3, 1.5707963705062866);
}

/* Start a timed effect (seconds): a fade after `duration`, an iris that
 * closes and opens again over `duration`, a flash, a shake, or the roulette
 * (restarting it only refreshes its time). The colour quad has no time: it
 * takes SetQuadColor, and Start returns 0 for it. */
int clScreenEffect::Start(float duration, int mode) {
    switch (mode) {
    case SCREENFX_NONE:
        break;
    case SCREENFX_FADE: {
        TransitionFade *p = fade.p;
        p->delay = duration;
        p->remaining = 1.0f;
        break;
    }
    case SCREENFX_IRIS: {
        TransitionIris *p = iris.p;
        p->closing = 0;
        p->remaining = 1.0f;
        p->step = 1.0f / (60.0f * duration);
        break;
    }
    case SCREENFX_FLASH:
        flash.p->remaining = duration;
        break;
    case SCREENFX_SHAKE:
        shake.p->remaining = duration;
        break;
    case SCREENFX_QUAD:
        return 0;
    case SCREENFX_ROULETTE: {
        TransitionRouletteInit *p = roulette.p;
        if (p->remaining > 0.0f) {
            p->remaining = duration;
        } else {
            p->remaining = duration;
            p->speed = -0.01f;
            p->fade = 0.0f;
            p->elapsed = 0.0f;
            p->phase = 0;
            p->active = 1;
        }
        break;
    }
    }
    this->mode = mode;
    this->duration = duration;
    active = 1;
    return 1;
}

/* Turn on the full-screen colour quad (SCREENFX_QUAD only; 0 for the timed
 * effects). */
int clScreenEffect::SetQuadColor(int mode, float r, float g, float b, float alpha) {
    switch (mode) {
    case SCREENFX_NONE:
        break;
    case SCREENFX_FADE:
    case SCREENFX_IRIS:
    case SCREENFX_FLASH:
    case SCREENFX_SHAKE:
    case SCREENFX_ROULETTE:
        return 0;
    case SCREENFX_QUAD: {
        TransitionQuad *p = quad.p;
        p->r = r;
        p->g = g;
        p->b = b;
        p->alpha = alpha;
        p->active = 1;
        break;
    }
    }
    this->mode = mode;
    duration = 0.0f;
    active = 1;
    return 1;
}

/* The roulette model in front of the course camera, coming from 1000 to
 * 500 units away and fading in with fade, turned by angle; then a cyan
 * quad over the screen. */
extern "C" void TransitionEffect_DrawCarRouletteAndQuad(TransitionRouletteInit *self, float fade, float angle)
{
    MtxPtr matrix = GetCourseScene3D()->GetInvViewMatrix();
    Vec position;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = -500.0f * fade + (-1000.0f) * (1.0f - fade);
    PSMTXMultVec(matrix, &position, &position);
    self->holder.object->SetJObjPositionXYZ(position.x, position.y, position.z);
    self->holder.object->SetJObjScaleXYZ(40.0f, 40.0f, 40.0f);
    self->holder.object->SetColorRGBA(0, fade, fade, fade, fade);
    self->holder.object->TranslateAndMul(0.0f, angle, 0);
    self->holder.object->RenderJObjTree(7);
    float c;
    float alpha = 0.8f * self->fade;
    GXSetZMode(GX_DISABLE, GX_ALWAYS, GX_ENABLE);
    GXSetZCompLoc(GX_FALSE);
    GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetCullMode(GX_CULL_BACK);
    Mtx view;
    Mtx44 projection;
    ScreenProjection(projection);
    RouletteQuadCamera(view, 1.5707963705062866);
    ScreenFlatMaterial(GX_BL_ONE);
    unsigned int a, b, g, r;
    r = (int)Saturate<float>(0.0f, 0.0f, 255.0f);
    c = 255.0f * alpha;
    g = (int)Saturate<float>(c, 0.0f, 255.0f);
    b = (int)Saturate<float>(c, 0.0f, 255.0f);
    a = (int)Saturate<float>(255.0f * (0.7f * alpha), 0.0f, 255.0f);
    ScreenFlatQuad(r, g, b, a);
    RestoreScreenChannel();
}

/* The roulette transition: the turning model (DrawCarRouletteAndQuad)
 * and, while active, a frame of four quads over it, nearly opaque at the
 * screen's edges and fading towards a 140 x 60 hole in the middle. */
extern "C" void TransitionEffect_DrawCarRouletteOverlay(TransitionRouletteInit *self)
{
    if (self->remaining <= 0.0f) return;
    TransitionEffect_DrawCarRouletteAndQuad(self, self->fade, self->speed);
    if (self->active != 1) return;
    GXSetZMode(GX_DISABLE, GX_NEVER, GX_DISABLE);
    GXSetZCompLoc(GX_FALSE);
    GXSetCullMode(GX_CULL_BACK);
    Mtx view;
    Mtx44 projection;
    ScreenProjection(projection);
    RouletteOverlayCamera(view);
    ScreenTexturedMaterial();
    GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    ScreenVertexFormat(true);
    static TransitionTextureVertex verts[16] = {
        { -5.0f, -5.0f, 5.0f, 5.0f, 0xFFFFFFF0 },
        { 645.0f, -5.0f, 635.0f, 5.0f, 0xFFFFFFF0 },
        { 390.0f, 210.0f, 390.0f, 210.0f, 0xFFFFFF40 },
        { 250.0f, 210.0f, 250.0f, 210.0f, 0xFFFFFF40 },
        { 250.0f, 270.0f, 250.0f, 270.0f, 0xFFFFFF40 },
        { 390.0f, 270.0f, 390.0f, 270.0f, 0xFFFFFF40 },
        { 645.0f, 485.0f, 635.0f, 475.0f, 0xFFFFFFF0 },
        { -5.0f, 485.0f, 5.0f, 475.0f, 0xFFFFFFF0 },
        { 250.0f, 210.0f, 250.0f, 210.0f, 0xFFFFFF40 },
        { 250.0f, 270.0f, 250.0f, 270.0f, 0xFFFFFF40 },
        { -5.0f, 485.0f, 5.0f, 475.0f, 0xFFFFFFF0 },
        { -5.0f, -5.0f, 5.0f, 5.0f, 0xFFFFFFF0 },
        { 645.0f, -5.0f, 635.0f, 5.0f, 0xFFFFFFF0 },
        { 645.0f, 485.0f, 635.0f, 475.0f, 0xFFFFFFF0 },
        { 390.0f, 270.0f, 390.0f, 270.0f, 0xFFFFFF40 },
        { 390.0f, 210.0f, 390.0f, 210.0f, 0xFFFFFF40 }
    };
    GXBegin(GX_QUADS, GX_VTXFMT0, 16);
    float ox = 0.0f, oy = 0.0f;
    for (int i = 0; i < 16; ++i) {
        TransitionTextureVertex *v = &verts[i];
        GXPosition2f32((v->x - 320.0f) + ox, (v->y - 240.0f) + oy);
        GXColor1u32(v->color);
        GXTexCoord2f32(0.0015625f * v->u, 0.0020833334f * v->v);
    }
    RestoreScreenChannel();
}

/* Draw the current effect if it is `pass`; every effect but the flash draws
 * in the 2D overlay view and restores the render state afterwards. */
void clScreenEffect::RenderPass(int pass) {
    unsigned int fadeAlpha;
    unsigned int r, g, b, a;
    unsigned int quadR, quadG, quadB, quadA;
    /* Keep each pass's escaped matrices in the target stack order. */
    Mtx view1;
    Mtx44 projection1;
    Mtx view2;
    Mtx44 projection2;
    Mtx view4;
    Mtx44 projection4;
    Mtx view5;
    Mtx44 projection5;
    ScopedTimer timer(METRIC_SCREFF_DRAW);
    if (mode != pass) {
        return;
    }
    if (mode != SCREENFX_FLASH) {
        renderState.Save();
        OverlayView_Setup(0);
    }
    switch (pass) {
    case SCREENFX_NONE:
        break;
    case SCREENFX_FADE: {
        TransitionFade *payload;
        payload = fade.p;
        if (payload->delay <= 0.0f && payload->remaining <= 0.0f) {
            break;
        }
        GXSetZMode(GX_DISABLE, GX_ALWAYS, GX_ENABLE);
        GXSetZCompLoc(GX_FALSE);
        GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetCullMode(GX_CULL_BACK);
        ScreenProjection(projection1);
        FadeCamera(view1);
        GXLoadTexObj(BackupBuffer_InitAsTexture(), GX_TEXMAP0);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        GXSetNumChans(1);
        GXSetNumTevStages(1);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
        ScreenVertexFormat(true);
        fadeAlpha = (int)Saturate<float>(200.0f * payload->remaining, 0.0f, 200.0f);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        float y1, t1, x1, t0, y0, x0;
        x0 = -320.0f;
        y0 = -240.0f;
        t0 = 0.0f;
        x1 = 320.0f;
        t1 = 1.0f;
        y1 = 240.0f;
        GXPosition2f32(x0, y0);
        GXColor4u8(255, 255, 255, fadeAlpha);
        GXTexCoord2f32(t0, t0);
        GXPosition2f32(x1, y0);
        GXColor4u8(255, 255, 255, fadeAlpha);
        GXTexCoord2f32(t1, t0);
        GXPosition2f32(x1, y1);
        GXColor4u8(255, 255, 255, fadeAlpha);
        GXTexCoord2f32(t1, t1);
        GXPosition2f32(x0, y1);
        GXColor4u8(255, 255, 255, fadeAlpha);
        GXTexCoord2f32(t0, t1);
        RestoreScreenChannel();
        break;
    }
    case SCREENFX_IRIS: {
        TransitionIris *payload;
        payload = iris.p;
        if (payload->remaining <= 0.0f && payload->closing == 1) {
            break;
        }
        GXSetZMode(GX_DISABLE, GX_ALWAYS, GX_ENABLE);
        GXSetZCompLoc(GX_FALSE);
        GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetCullMode(GX_CULL_BACK);
        ScreenProjection(projection2);
        IrisCamera(view2, 1.5707963705062866);
        ScreenFlatMaterial(GX_BL_INVSRCALPHA);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        float y1, x1, y0, x0;
        x0 = -320.0f;
        y0 = -240.0f;
        x1 = 320.0f;
        y1 = 240.0f;
        GXPosition2f32(x0, y0);
        GXColor1u32(255);
        GXPosition2f32(x1, y0);
        GXColor1u32(255);
        GXPosition2f32(x1, y1 - payload->radius);
        GXColor1u32(0);
        GXPosition2f32(x0, y1 - payload->radius);
        GXColor1u32(0);
        RestoreScreenChannel();
        break;
    }
    case SCREENFX_FLASH: {
        TransitionFlash *payload;
        payload = flash.p;
        if (!payload->active) {
            break;
        }
        GXSetZMode(GX_DISABLE, GX_ALWAYS, GX_ENABLE);
        GXSetZCompLoc(GX_FALSE);
        GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetCullMode(GX_CULL_BACK);
        ScreenFlashSetup();
        ScreenFlatMaterial(GX_BL_INVSRCALPHA);
        r = (int)Saturate<float>(255.0f * payload->r, 0.0f, 255.0f);
        g = (int)Saturate<float>(255.0f * payload->g, 0.0f, 255.0f);
        b = (int)Saturate<float>(255.0f * payload->b, 0.0f, 255.0f);
        a = (int)Saturate<float>(255.0f * payload->alpha, 0.0f, 255.0f);
        ScreenFlatQuad(r, g, b, a);
        RestoreScreenChannel();
        break;
    }
    case SCREENFX_SHAKE: {
        if (shake.p->remaining <= 0.0f) {
            break;
        }
        GXSetZMode(GX_DISABLE, GX_NEVER, GX_DISABLE);
        GXSetZCompLoc(GX_FALSE);
        GXSetCullMode(GX_CULL_BACK);
        ScreenProjection(projection4);
        ShakeCamera(view4);
        ScreenTexturedMaterial();
        GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetNumChans(1);
        ScreenVertexFormat(true);
        ScreenTableQuad(0.0f, 0.0f);
        RestoreScreenChannel();
        break;
    }
    case SCREENFX_QUAD: {
        TransitionQuad *payload;
        payload = quad.p;
        if (!payload->active) {
            break;
        }
        GXSetZMode(GX_DISABLE, GX_ALWAYS, GX_ENABLE);
        GXSetZCompLoc(GX_FALSE);
        GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetCullMode(GX_CULL_BACK);
        ScreenProjection(projection5);
        FlashCamera(view5, 1.5707963705062866);
        ScreenFlatMaterial(GX_BL_INVSRCALPHA);
        quadR = (int)Saturate<float>(255.0f * payload->r, 0.0f, 255.0f);
        quadG = (int)Saturate<float>(255.0f * payload->g, 0.0f, 255.0f);
        quadB = (int)Saturate<float>(255.0f * payload->b, 0.0f, 255.0f);
        quadA = (int)Saturate<float>(255.0f * payload->alpha, 0.0f, 255.0f);
        ScreenFlatQuad(quadR, quadG, quadB, quadA);
        RestoreScreenChannel();
        break;
    }
    case SCREENFX_ROULETTE:
        TransitionEffect_DrawCarRouletteOverlay(roulette.p);
        break;
    }
    if (mode != SCREENFX_FLASH) {
        HSD_StateInvalidate(-1);
        GXSetZMode(GX_ENABLE, GX_LEQUAL, GX_ENABLE);
        renderState.Restore();
    }
}

extern "C" clScreenEffect *TransitionEffect_GetOrCreate()
{
    return clScreenEffect::Create();
}

/* Advance every effect one frame (1/60 s): the fade waits out its delay and
 * then counts down, the iris shrinks and grows back, the white flash fades
 * from 0.9, the roulette fades in, speeds up and fades out over its last
 * second. Once nothing runs, mode goes back to SCREENFX_NONE. */
void clScreenEffect::Tick() {
    ScopedTimer timer(METRIC_SCREFF_EXEC);
    unsigned char fadeActive;
    TransitionFade *fade = this->fade.p;
    if (fade->delay <= 0.0f && fade->remaining <= 0.0f) {
        fadeActive = 0;
    } else {
        fade->delay -= 0.016666668f;
        if (fade->delay <= 0.0f) {
            fade->delay = 0.0f;
            fade->remaining -= 0.016666668f;
            if (fade->remaining <= 0.0f) {
                fade->remaining = 0.0f;
            }
        }
        fadeActive = 1;
    }
    TransitionIris *iris = this->iris.p;
    unsigned char irisActive;
    if (iris->remaining <= 0.0f) {
        irisActive = 0;
    } else {
        iris->remaining -= iris->step;
        if (iris->closing == 1) {
            iris->radius = 480.0f * (1.0f - iris->remaining);
            iris->alpha = (unsigned int)(255.0f * iris->remaining);
        } else {
            iris->radius = 480.0f * iris->remaining;
            iris->alpha = (unsigned int)(255.0f * (1.0f - iris->remaining));
            if (iris->remaining <= 0.0f) {
                iris->closing = 1;
                iris->remaining = 1.0f;
            }
        }
        irisActive = 1;
    }
    TransitionFlash *flash = this->flash.p;
    unsigned int flashActive;
    flash->remaining -= 0.016666668f;
    if (flash->remaining <= 0.0f) {
        flash->active = flashActive = 0;
        flash->remaining = 0.0f;
    } else {
        float alpha = 0.9f * flash->remaining;
        if (alpha > 0.9f) {
            alpha = 0.9f;
        }
        flash->r = 1.0f;
        flash->g = 1.0f;
        flash->b = 1.0f;
        flash->alpha = alpha;
        flash->active = flashActive = 1;
    }
    float *shake = &this->shake.p->remaining;
    unsigned char shakeActive;
    if (*shake <= 0.0f) {
        shakeActive = 0;
    } else {
        *shake -= 0.016666668f;
        shakeActive = 1;
    }
    TransitionRouletteInit *roulette = this->roulette.p;
    unsigned char quadActive = quad.p->active;
    unsigned char rouletteActive;
    if (roulette->remaining <= 0.0f) {
        rouletteActive = 0;
    } else {
        roulette->remaining -= 0.016666668f;
        if (roulette->remaining > 1.0f) {
            roulette->fade += 0.04f;
            if (roulette->fade > 1.0f) {
                roulette->fade = 1.0f;
            }
        } else {
            roulette->fade -= 0.04f;
            if (roulette->fade < 0.0f) {
                roulette->fade = 0.0f;
            }
        }
        if (roulette->fade >= 1.0f) {
            roulette->speed += 0.0005f;
        }
        if (roulette->speed > 0.04f) {
            roulette->speed = 0.04f;
        }
        roulette->elapsed += 0.016666668f;
        switch (roulette->phase) {
        case 0:
            if (roulette->elapsed > 1.0f) {
                ++roulette->phase;
                roulette->elapsed = 0.0f;
                roulette->active = 0;
            }
            break;
        case 1:
            if (roulette->elapsed > 0.1f) {
                ++roulette->phase;
                roulette->elapsed = 0.0f;
            }
            break;
        }
        rouletteActive = 1;
    }
    if (!fadeActive && !irisActive && !shakeActive && !(unsigned char)flashActive && !quadActive &&
        !rouletteActive) {
        mode = SCREENFX_NONE;
    }
}

/* An ordinary out-of-line constructor: deferred mode inlines it into
 * TransitionEffect_GetOrCreate and mwld strips this copy, but it is generated
 * right after the destructor, and its cleanup generates the member and base
 * destructors (in destruction order) there, as in the target. */
clScreenEffect::clScreenEffect() {
    mode = SCREENFX_NONE;
    duration = 0.0f;
}

clScreenEffect::~clScreenEffect() {}
