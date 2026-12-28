/* 0x801F6574..0x801F6BD0, one TU (one float pool): the overlay view setup,
 * the GX state save/restore of the camera texture, and clTPLexp / clTPLLoad.
 * -inline deferred emits the functions in reverse source order, so the
 * source runs from clTPLLoad (the last address) back to OverlayView_Setup. */
/* clTPLexp: a counted handle on a loaded TPL palette. clTPLLoad: the same
 * plus one texture descriptor per palette entry, with half-texel UV bounds.
 * One unit (.text 0x801F6574..0x801F6BD0, .rodata 0x803BED98..0x803BEDB0,
 * .data 0x804E54F0..0x804E5518, .sdata 0x806D0090..0x806D00A0, .sdata2
 * 0x806DA6B0..0x806DA710, .bss 0x80679698..0x806796F0), compiled with -inline deferred: the definitions
 * are in reverse address order. docs/notes/rtti_classes.md, "clTPLLoad". */
#include "game/clTPLLoad.h"
#include "game/types/size_t.h"
#include "game/types/clTPLLoad.h"
#include "game/types/operator_new.h"
#include "game/types/TEXHeader.h"
#include "game/types/TEXDescriptor.h"
#include <dolphin/gx.h>
#include "game/types/GXStateSaver.h"
#include <dolphin/mtx.h>
extern "C" {
#include "game/texPalette.h"
#include "game/types/operator_new.h"
}
clTPLexp::~clTPLexp() {
    refs--;
    if (refs <= 0 && palette != 0) {
        TEXReleasePalette(&palette);
        palette = 0;
    }
}

/* Deferred code generation: the functions are in reverse address order. */
static float InvSize(unsigned short n);
/* Loads a TPL and binds a texture object for every texture in it (with its
 * palette for colour-index ones), keeping each one's size and the UVs of
 * its texel centres. */
clTPLLoad::clTPLLoad(const char *name) : clTPLexp(name) {
    textures = 0;
    int i;
    TEXPalette *pal = palette;
    int num = count;
    TPLTexture *out;
    textures = new TPLTexture[num];
    out = textures;
    for (i = 0; i < num; i++, out++) {
        TEXDescriptor *entry = TEXGetPaletteEntry(pal, i);
        if (entry->clut) {
            TEXBindPaletteEntry_CI(pal, &out->texObj, &out->tlutObj, 0, i);
        } else {
            TEXBindPaletteEntry_RGB(pal, &out->texObj, i);
        }
        out->x = 0;
        out->y = 0;
        out->width = entry->tex->width;
        out->height = entry->tex->height;
        float invH;
        float invW = 1.0f / (float)out->width;
        invH = InvSize(out->height);
        float u0 = 0.5f + out->x;
        u0 *= invW;
        out->u0 = u0;
        out->u1 = invW * ((float)out->x + out->width - 0.5f);
        float v0 = 0.5f + out->y;
        v0 *= invH;
        out->v0 = v0;
        out->v1 = invH * ((float)out->y + out->height - 0.5f);
    }
}

/* An ordinary helper: compiled before the constructor (deferred order), so the
 * unsigned conversion constant takes its pool slot ahead of the 0.5. The
 * constructor gets it inlined; the linker drops the copy. */
static float InvSize(unsigned short n) { return 1.0f / (float)n; }

clTPLLoad::~clTPLLoad() {
    if (textures != 0) {
        delete[] textures;
        textures = 0;
    }
}

void GXStateSaver::Save() {
    saved = 1;
    GXGetCullMode(&gx.cullMode);
    GXGetProjectionv(gx.proj);
    GXGetViewportv(gx.viewport);
    GXGetScissor(&gx.scissor[0], &gx.scissor[1], &gx.scissor[2], &gx.scissor[3]);
}

void GXStateSaver::Restore() {
    if (saved) {
        GXSetScissor(gx.scissor[0], gx.scissor[1], gx.scissor[2], gx.scissor[3]);
        GXSetViewport(gx.viewport[0], gx.viewport[1], gx.viewport[2], gx.viewport[3], gx.viewport[4],
                      gx.viewport[5]);
        GXSetProjectionv(gx.proj);
        GXSetCullMode(gx.cullMode);
    }
}

/* Overlay projection and camera setup (OverlayView_Setup).
 * Owns the view rectangle, rotation and matrix .bss pool at
 * 0x80679698..0x806796F0, addressed from one section base.
 * The indexed rotation assignment retains the local snapshot; subsequent
 * coefficient reads produce the target single-precision rounding.
 * Named rounded coefficients preserve the single-precision snapshot and
 * keep origin, offset and coefficient lifetimes distinct.
 * Primary text is 520 bytes; owned EH, EH index and .bss are exact. */
struct RotData {
    float values[4];
    RotData &operator=(const RotData &r) {
        for (int i=0; i<4; ++i) values[i]=r.values[i];
        return *this;
    }
};
struct OverlayRotation : RotData {
    OverlayRotation(float a_,float b_,float c_,float d_) {
        values[0]=a_; values[1]=b_; values[2]=c_; values[3]=d_;
    }
};
typedef struct OverlayView {
    unsigned short x,y,width,height;
    float left,right,bottom,top;
} OverlayView;
extern "C" {
OverlayView g_overlayView;
RotData g_overlayRotation;
float g_overlayViewMtx[3][4];
}
/* Sets up the 640x480 screen-space view for 2D overlays: an orthographic
 * projection (depth 100-1000, or the thin 300-301 when mode's low byte is
 * set) looking down +z from z = -300 with y going down the screen. */
extern "C" void OverlayView_Setup(unsigned int mode) {
    float projection[4][4];
    GXSetCullMode(GX_CULL_BACK);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    g_overlayView.left = 2048.0f;
    g_overlayView.right = 1024.0f;
    g_overlayView.bottom = g_overlayView.right;
    g_overlayView.top = 512.0f;
    if (!(mode & 255)) {
        C_MTXOrtho(projection, 240.0f, -240.0f, -320.0f, 320.0f, 100.0f, 1000.0f);
        GXSetProjection(projection, GX_ORTHOGRAPHIC);
    } else {
        C_MTXOrtho(projection, 240.0f, -240.0f, -320.0f, 320.0f, 300.0f, 301.0f);
        GXSetProjection(projection, GX_ORTHOGRAPHIC);
    }
    g_overlayView.x = 0;
    g_overlayView.y = 0;
    g_overlayView.width = 640;
    g_overlayView.height = 480;
    GXSetScissor(0, 0, 640, 480);
    {
        float dy;
        float dx;
        float cosine;
        float sine;
        OverlayRotation rotation(320.0f, 240.0f, 0.0f, -1.0f);
        dx = ((640 - g_overlayView.width) >> 1) - g_overlayView.x;
        dy = ((480 - g_overlayView.height) >> 1) - g_overlayView.y;
        Vec target;
        Vec up;
        Vec eye;
        g_overlayRotation = rotation;
        up.x = 0.0f;
        up.y = -1.0f;
        up.z = 0.0f;
        sine = g_overlayRotation.values[2];
        cosine = g_overlayRotation.values[3];
        eye.x = 320.0f - sine * dy - cosine * dx;
        eye.y = 240.0f + sine * dx - cosine * dy;
        eye.z = -300.0f;
        target.x = eye.x;
        target.y = eye.y;
        target.z = 0.0f;
        C_MTXLookAt(g_overlayViewMtx, &eye, &up, &target);
    }
    GXLoadPosMtxImm(g_overlayViewMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
}

/* The first function in .text, so the last definition. It reads the 2048 and
 * 1024 that OverlayView_Setup above put in the pool. The pool has 640 and
 * 480 in front of that pair, ahead of Setup's own first literal: a function
 * generated before both, most likely the screen-size twin of this one, which
 * the linker removed. (Also unexplained: the unsigned conversion constant
 * comes before the constructor's 0.5 in the pool, so the unit cannot own its
 * pool yet.) */
extern "C" void G2DSprite_GetWrapSize(float *w, float *h) {
    *w = 2048.0f;
    *h = 1024.0f;
}

/* The screen-size twin of G2DSprite_GetWrapSize: no caller, the linker drops it. */
extern "C" void G2DSprite_GetScreenSize(float *w, float *h) {
    *w = 640.0f;
    *h = 480.0f;
}
