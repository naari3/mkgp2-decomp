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
#include "game/types/size_t.h"
#include "game/types/clTPLLoad.h"
void *operator new[](size_t);
void operator delete(void *);
void operator delete[](void *);
struct TextureHeader { unsigned short height,width; };
struct PaletteEntryView { TextureHeader *texture; void *clut; };
struct PaletteTextureView {
    char texture[0x20];
    char clut[0xC];
    unsigned short x,y,width,height;
    float u0,v0,u1,v1;
};
extern "C" {
void TEXReleasePalette(void **palette);
#include "game/MemoryManager_Alloc.h"
PaletteEntryView *TEXGetPaletteEntry(PaletteView *,int);
void TEXBindPaletteEntry_CI(PaletteView *,void *,void *,int,int);
void TEXBindPaletteEntry_RGB(PaletteView *,void *,int);
extern const float lbl_806DA6C4,lbl_806DA708;
}
clTPLexp::~clTPLexp() {
    refs--;
    if (refs <= 0 && palette != 0) {
        TEXReleasePalette((void **)&palette);
        palette = 0;
    }
}

/* Deferred code generation: the functions are in reverse address order. */
clTPLLoad::clTPLLoad(const char *name) : clTPLexp(name) {
    data=0;
    int i;
    PaletteView *pal=palette;
    int num=count;
    PaletteTextureView *out;
    data=(PaletteTextureView *)AllocArray(num*sizeof(PaletteTextureView));
    out=data;
    for(i=0;i<num;i++,out++) {
        PaletteEntryView *entry=TEXGetPaletteEntry(pal,i);
        if(entry->clut) TEXBindPaletteEntry_CI(pal,out,out->clut,0,i);
        else TEXBindPaletteEntry_RGB(pal,out,i);
        out->x=0; out->y=0;
        out->width=entry->texture->width;
        out->height=entry->texture->height;
        float invH;
        float invW=lbl_806DA6C4/(float)out->width;
        invH=lbl_806DA6C4/(float)out->height;
        float u0=lbl_806DA708+out->x;
        u0 *= invW;
        out->u0=u0;
        out->u1=invW*((float)out->x+out->width-lbl_806DA708);
        float v0=lbl_806DA708+out->y;
        v0 *= invH;
        out->v0=v0;
        out->v1=invH*((float)out->y+out->height-lbl_806DA708);
    }
}

clTPLLoad::~clTPLLoad() {
    if (data != 0) {
        delete[] data;
        data = 0;
    }
}

/* ---- NamCamTexture_ctor ---- */
#pragma cplusplus off
#include "game/types/NamCamTexture.h"

void GXGetCullMode(int *mode);
void GXGetProjectionv(float *proj);
void GXGetViewportv(float *viewport);
void GXGetScissor(unsigned int *left, unsigned int *top, unsigned int *width, unsigned int *height);

void NamCamTexture_ctor(NamCamTexture *self) {
    self->saved = 1;
    GXGetCullMode(&self->gx.cullMode);
    GXGetProjectionv(self->gx.proj);
    GXGetViewportv(self->gx.viewport);
    GXGetScissor(&self->gx.scissor[0], &self->gx.scissor[1], &self->gx.scissor[2], &self->gx.scissor[3]);
}

/* ---- NamCamTexture_Restore ---- */
/* Puts back the GX state NamCamTexture_ctor saved. */
void GXSetScissor(unsigned int x, unsigned int y, unsigned int w, unsigned int h);
void GXSetViewport(float x, float y, float w, float h, float nz, float fz);
void GXSetProjectionv(const float *p);
void GXSetCullMode(int mode);

void NamCamTexture_Restore(NamCamTexture *s) {
    if (s->saved) {
        GXSetScissor(s->gx.scissor[0], s->gx.scissor[1], s->gx.scissor[2], s->gx.scissor[3]);
        GXSetViewport(s->gx.viewport[0], s->gx.viewport[1], s->gx.viewport[2], s->gx.viewport[3], s->gx.viewport[4], s->gx.viewport[5]);
        GXSetProjectionv(s->gx.proj);
        GXSetCullMode(s->gx.cullMode);
    }
}
#pragma cplusplus reset

/* ---- OverlayView_Setup ---- */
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
extern "C" const float lbl_806DA6B0, lbl_806DA6B4, lbl_806DA6B8, lbl_806DA6BC;
extern "C" const float lbl_806DA6C0, lbl_806DA6C4, lbl_806DA6C8, lbl_806DA6CC, lbl_806DA6D0;
extern "C" const float lbl_806DA6D4, lbl_806DA6D8, lbl_806DA6DC, lbl_806DA6E0, lbl_806DA6E4, lbl_806DA6E8;
extern "C" const float lbl_806DA6EC, lbl_806DA6F0;
extern "C" void GXSetCullMode(int);
extern "C" void GXSetViewport(float,float,float,float,float,float);
extern "C" void C_MTXOrtho(float [4][4],float,float,float,float,float,float);
extern "C" void GXSetProjection(float [4][4],int);
extern "C" void GXSetScissor(unsigned int,unsigned int,unsigned int,unsigned int);
extern "C" void C_MTXLookAt(float [3][4],const float *,const float *,const float *);
extern "C" void GXLoadPosMtxImm(float [3][4],int);
extern "C" void GXSetCurrentMtx(int);
extern "C" void OverlayView_Setup(unsigned int mode) {
    float projection[4][4];
    GXSetCullMode(2);
    GXSetViewport(lbl_806DA6C0,lbl_806DA6C0,lbl_806DA6B0,lbl_806DA6B4,lbl_806DA6C0,lbl_806DA6C4);
    g_overlayView.left=lbl_806DA6B8; g_overlayView.right=lbl_806DA6BC; g_overlayView.bottom=g_overlayView.right; g_overlayView.top=lbl_806DA6C8;
    if (!(mode & 255)) {
        C_MTXOrtho(projection,lbl_806DA6CC,lbl_806DA6D0,lbl_806DA6D4,lbl_806DA6D8,lbl_806DA6DC,lbl_806DA6E0);
        GXSetProjection(projection,1);
    } else {
        C_MTXOrtho(projection,lbl_806DA6CC,lbl_806DA6D0,lbl_806DA6D4,lbl_806DA6D8,lbl_806DA6E4,lbl_806DA6E8);
        GXSetProjection(projection,1);
    }
    g_overlayView.x=0; g_overlayView.y=0; g_overlayView.width=640; g_overlayView.height=480;
    GXSetScissor(0,0,640,480);
    {
        float dy; float d; float c; float dx; float cosine; float sine; float a; float b;
        dx=((640-g_overlayView.width)>>1)-g_overlayView.x;
        dy=((480-g_overlayView.height)>>1)-g_overlayView.y;
        a=lbl_806DA6C0; b=lbl_806DA6EC; c=lbl_806DA6D8; d=lbl_806DA6CC;
        OverlayRotation rotation(c,d,a,b);
        float target[3]; float up[3]; float eye[3];
        g_overlayRotation=rotation;
        up[0]=a; up[1]=lbl_806DA6EC; up[2]=lbl_806DA6C0;
        sine=g_overlayRotation.values[2]; cosine=g_overlayRotation.values[3];
        eye[0]=c-sine*dy-cosine*dx;
        eye[1]=d+sine*dx-cosine*dy;
        eye[2]=lbl_806DA6F0;
        target[0]=eye[0]; target[1]=eye[1]; target[2]=a;
        C_MTXLookAt(g_overlayViewMtx,eye,up,target);
    }
    GXLoadPosMtxImm(g_overlayViewMtx,0);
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
