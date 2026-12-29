#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "game/DegToRad.h"
#include "game/types/math_fns.h"
#include "sysdolphin/baselib/state.h"
#include "game/DrawNamCamImage.h"

/* Crops and scales a NamCam image: the (left, top)-(right, bottom) part of
 * src (width x height, format) is drawn over the whole of an outWidth x
 * outHeight viewport (a quad at z = -1 that just fills the 90-degree view)
 * and the frame is copied to dst in outFormat. clFlowNamcam and clEzNamCam2
 * call it for the photo. */
extern "C" void DrawNamCamImage(void *dst, void *src, unsigned short width, unsigned short height,
                                GXTexFmt format, unsigned short left, unsigned short top,
                                unsigned short right, unsigned short bottom, unsigned short outWidth,
                                unsigned short outHeight, GXTexFmt outFormat) {
    Mtx44 projection;
    Mtx model;
    GXTexObj texture;
    static const GXColor white = { 255, 255, 255, 255 };
    float t0, s1, t1;
    unsigned int bytes = GXGetTexBufferSize(outWidth, outHeight, outFormat, 0, 0);
    if (!bytes) return;
    DCFlushRange(dst, bytes);
    float aspect = (float)outWidth / (float)outHeight;
    GXColor color = white;
    GXSetViewport(0.0f, 0.0f, (float)outWidth, (float)outHeight, 0.0f, 1.0f);
    GXSetScissor(0, 0, outWidth, outHeight);
    C_MTXPerspective(projection, 90.0f, aspect, 0.1f, 65535.0f);
    GXSetProjection(projection, GX_PERSPECTIVE);
    /* as a literal argument the angle would be folded to a double */
    float halfFovy = MTXDegToRad(45.0f);
    float y = tanf(halfFovy);
    float x = y * aspect;
    float s0 = (float)left / (float)(width - 1);
    s1 = (float)right / (float)(width - 1);
    t0 = (float)top / (float)(height - 1);
    t1 = (float)bottom / (float)(height - 1);
    GXInitTexObj(&texture, src, width, height, format, GX_CLAMP, GX_CLAMP, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetChanMatColor(GX_COLOR0A0, color);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXLoadTexObj(&texture, GX_TEXMAP0);
    GXSetTevOp(GX_TEVSTAGE0, GX_DECAL);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    PSMTXScale(model, 1.0f, 1.0f, 1.0f);
    GXLoadPosMtxImm(model, GX_PNMTX0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    {
        float negX = -x;
        float z = -1.0f;
        float negY = -y;
        GXPosition3f32(negX, y, z);
        GXTexCoord2f32(s0, t0);
        GXPosition3f32(x, y, z);
        GXTexCoord2f32(s1, t0);
        GXPosition3f32(x, negY, z);
        GXTexCoord2f32(s1, t1);
        GXPosition3f32(negX, negY, z);
        GXTexCoord2f32(s0, t1);
    }
    GXDrawDone();
    GXSetTexCopySrc(0, 0, outWidth, outHeight);
    GXSetTexCopyDst(outWidth, outHeight, outFormat, 0);
    GXCopyTex(dst, 0);
    GXPixModeSync();
    GXClearBoundingBox();
    HSD_StateInvalidate(HSD_STATE_ALL);
}
