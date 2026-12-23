#include <dolphin/gx.h>
#include <dolphin/mtx.h>
extern double tan(double);
extern void HSD_StateInvalidate(unsigned int);
#define PIPE (*(volatile float *)0xCC008000)

void DrawNamCamImage(void *dst, void *src, unsigned short width, unsigned short height,
                     int format, unsigned short left, unsigned short top, unsigned short right,
                     unsigned short bottom, unsigned short outWidth, unsigned short outHeight, int outFormat) {
    Mtx44 projection;
    Mtx model;
    GXTexObj texture;
    static const GXColor white = { 255, 255, 255, 255 };
    GXColor color;
    float y, x, s0, t0, s1, t1, aspect, halfFovy;
    unsigned int bytes = GXGetTexBufferSize(outWidth, outHeight, outFormat, 0, 0);
    if (!bytes) return;
    DCFlushRange(dst, bytes);
    aspect = (float)outWidth / (float)outHeight;
    color = white;
    GXSetViewport(0.0f, 0.0f, (float)outWidth, (float)outHeight, 0.0f, 1.0f);
    GXSetScissor(0, 0, outWidth, outHeight);
    C_MTXPerspective(projection, 90.0f, aspect, 0.1f, 65535.0f);
    GXSetProjection(projection, 0);
    /* as a literal argument the angle would be folded to a double */
    halfFovy = 0.7853982f;
    y = (float)tan(halfFovy);
    x = y * aspect;
    s0 = (float)left / (float)(width - 1);
    s1 = (float)right / (float)(width - 1);
    t0 = (float)top / (float)(height - 1);
    t1 = (float)bottom / (float)(height - 1);
    GXInitTexObj(&texture, src, width, height, format, 0, 0, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetChanMatColor(4, color);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXLoadTexObj(&texture, 0);
    GXSetTevOp(0, 1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetZMode(0, 7, 0);
    GXSetAlphaUpdate(0);
    GXSetBlendMode(1, 4, 5, 0);
    PSMTXScale(model, 1.0f, 1.0f, 1.0f);
    GXLoadPosMtxImm(model, 0);
    GXBegin(0x80, 0, 4);
    {
        float z, negX, negY;
        negX = -x;
        z = -1.0f;
        negY = -y;
        PIPE = negX;
        PIPE = y;
        PIPE = z;
        PIPE = s0;
        PIPE = t0;
        PIPE = x;
        PIPE = y;
        PIPE = z;
        PIPE = s1;
        PIPE = t0;
        PIPE = x;
        PIPE = negY;
        PIPE = z;
        PIPE = s1;
        PIPE = t1;
        PIPE = negX;
        PIPE = negY;
        PIPE = z;
        PIPE = s0;
        PIPE = t1;
    }
    GXDrawDone();
    GXSetTexCopySrc(0, 0, outWidth, outHeight);
    GXSetTexCopyDst(outWidth, outHeight, outFormat, 0);
    GXCopyTex(dst, 0);
    GXPixModeSync();
    GXClearBoundingBox();
    HSD_StateInvalidate(-1);
}
