/* 0x801F6574..0x801F6BD0, one TU (one float pool): the overlay view setup,
 * the GX state save/restore of the camera texture, and clTPLexp / clTPLLoad.
 * -inline deferred emits the functions in reverse source order, so the
 * source runs from clTPLLoad (the last address) back to OverlayView_Setup. */
/* clTPLexp: a counted handle on a loaded TPL palette. clTPLLoad: the same
 * plus one texture descriptor per palette entry, with half-texel UV bounds.
 * One unit (.text 0x801F6860..0x801F6BD0, .rodata 0x803BED98..0x803BEDB0,
 * .data 0x804E54F0..0x804E5518, .sdata 0x806D0090..0x806D00A0, .sdata2
 * 0x806DA700..0x806DA708), compiled with -inline deferred: the definitions
 * are in reverse address order. docs/notes/rtti_classes.md, "clTPLLoad". */
#define CLTPLLOAD_OWNER
#include "game/clTPLLoad.h"
#include "game/types/size_t.h"
#include "game/types/clTPLLoad.h"
#include "game/types/clEnemyFace.h"
void *operator new[](size_t);
#include "game/types/operator_new.h"
void operator delete[](void *);
#include "game/types/TEXHeader.h"
#include "game/types/TEXDescriptor.h"
extern "C" {
#include "game/texPalette.h"
#include "game/MemoryManager_Alloc.h"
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
clTPLLoad::clTPLLoad(const char *name) : clTPLexp(name) {
    textures = 0;
    int i;
    TEXPalette *pal = palette;
    int num = count;
    TPLTexture *out;
    textures = (TPLTexture *)AllocArray(num * sizeof(TPLTexture));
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

#pragma cplusplus off
#include "game/types/c_region.h"
C_REGION_BEGIN
#include "game/types/NamCamTexture.h"

/* SDK and C library functions: their headers need MSL's <stdarg.h>, which game units do not see (docs/open_work.md). */
void GXGetCullMode(int *mode);
void GXGetProjectionv(float *proj);
void GXGetViewportv(float *viewport);
void GXGetScissor(unsigned int *left, unsigned int *top, unsigned int *width, unsigned int *height);

void NamCamTexture_ctor(void *self_) {
    NamCamTexture *self = (NamCamTexture *)self_;
    self->saved = 1;
    GXGetCullMode(&self->gx.cullMode);
    GXGetProjectionv(self->gx.proj);
    GXGetViewportv(self->gx.viewport);
    GXGetScissor(&self->gx.scissor[0], &self->gx.scissor[1], &self->gx.scissor[2], &self->gx.scissor[3]);
}

/* Puts back the GX state NamCamTexture_ctor saved. */
void GXSetScissor(unsigned int x, unsigned int y, unsigned int w, unsigned int h);
void GXSetViewport(float x, float y, float w, float h, float nz, float fz);
void GXSetProjectionv(const float *p);

void NamCamTexture_Restore(NamCamTexture *s) {
    if (s->saved) {
        GXSetScissor(s->gx.scissor[0], s->gx.scissor[1], s->gx.scissor[2], s->gx.scissor[3]);
        GXSetViewport(s->gx.viewport[0], s->gx.viewport[1], s->gx.viewport[2], s->gx.viewport[3], s->gx.viewport[4],
                      s->gx.viewport[5]);
        GXSetProjectionv(s->gx.proj);
        GXSetCullMode(s->gx.cullMode);
    }
}
C_REGION_END
#pragma cplusplus reset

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
/* SDK and C library functions: their headers need MSL's <stdarg.h>, which game units do not see (docs/open_work.md). */
/* Hand-written SDK declarations kept: with <dolphin/mtx.h> instead the code changes (tried 2026-12-27). */
extern "C" void C_MTXOrtho(float [4][4],float,float,float,float,float,float);
extern "C" void GXSetProjection(float [4][4],int);
/* Hand-written SDK declarations kept: with <dolphin/mtx.h> instead the code changes (tried 2026-12-27). */
extern "C" void C_MTXLookAt(float [3][4],const float *,const float *,const float *);
extern "C" void GXLoadPosMtxImm(float [3][4],int);
extern "C" void GXSetCurrentMtx(int);
extern "C" void OverlayView_Setup(unsigned int mode) {
    float projection[4][4];
    GXSetCullMode(2);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    g_overlayView.left = 2048.0f;
    g_overlayView.right = 1024.0f;
    g_overlayView.bottom = g_overlayView.right;
    g_overlayView.top = 512.0f;
    if (!(mode & 255)) {
        C_MTXOrtho(projection, 240.0f, -240.0f, -320.0f, 320.0f, 100.0f, 1000.0f);
        GXSetProjection(projection, 1);
    } else {
        C_MTXOrtho(projection, 240.0f, -240.0f, -320.0f, 320.0f, 300.0f, 301.0f);
        GXSetProjection(projection, 1);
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
        float target[3];
        float up[3];
        float eye[3];
        g_overlayRotation = rotation;
        up[0] = 0.0f;
        up[1] = -1.0f;
        up[2] = 0.0f;
        sine = g_overlayRotation.values[2];
        cosine = g_overlayRotation.values[3];
        eye[0] = 320.0f - sine * dy - cosine * dx;
        eye[1] = 240.0f + sine * dx - cosine * dy;
        eye[2] = -300.0f;
        target[0] = eye[0];
        target[1] = eye[1];
        target[2] = 0.0f;
        C_MTXLookAt(g_overlayViewMtx, eye, up, target);
    }
    GXLoadPosMtxImm(g_overlayViewMtx, 0);
    GXSetCurrentMtx(0);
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
