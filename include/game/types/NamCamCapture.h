#ifndef GAME_TYPES_NAMCAMCAPTURE_H
#define GAME_TYPES_NAMCAMCAPTURE_H

/* The NamCam (cabinet camera) capture: a 0x4B000-byte image buffer and its
 * live/ready flags. All inline; used by the NamCam photo flow
 * (clFlowNamcam.cpp), the attract-mode camera pages (clCSSceneAttract.cpp)
 * and the test menu's camera page (CardCreate_Page.cpp).
 */
#include "game/BootDispatcher.h"
#include "game/MemoryManager_Alloc.h"
#include "game/NamCam.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "sysdolphin/baselib/state.h"
#include "game/types/math_fns.h"

/* MSL's inline cosf and sinf (<math.h> is not on the game units' include
 * path). */
static inline float NamCam_cosf(float x) { return (float)cos(x); }
static inline float NamCam_sinf(float x) { return (float)sin(x); }

struct NamCamCapture {
    unsigned char active; /* 0x00: the camera is running */
    unsigned char ready;  /* 0x01: tex holds a frame */
    void *tex;            /* 0x04 */

    NamCamCapture() : active(0), ready(0), tex(0) { tex = AllocArray(0x4B000); }
    ~NamCamCapture() {
        MemoryManager_Free(tex);
        if (CameraAvailable_Get()) {
            Stop();
            tex = 0;
        }
    }
    void Stop() {
        if (CameraAvailable_Get() && active) {
            active = 0;
            NamCam_End();
        }
    }
    void Start() {
        if (CameraAvailable_Get()) {
            if (active == 1) {
                Stop();
            }
            active = 1;
            ready = 0;
            NamCam_Init();
        }
    }
    /* Loads the newest camera frame into tex. */
    void Pump() {
        int out[3]; /* THPDecGetInfo writes a 12-byte descriptor. */
        void *handle;

        if (CameraAvailable_Get() != 0) {
            if (active != 0) {
                if (NamCam_PollImage(&handle, 0) == 1) {
                    NamCam_LoadImage(handle, tex, &out);
                    ready = 1;
                }
            }
        }
    }
    /* Draws the last frame into (x0, y0)..(x1, y1) of the 640x480 screen; u, v
     * shift the picture inside its margin (BackupData::namCamOffsetX/Y). The
     * linker keeps CardCreate_Page.cpp's copy (FlashFadeOverlay_Draw,
     * 0x80070EA8), and `angle` in the first unit that includes this
     * (BootDispatcher.cpp's .sbss). A unit that includes this header carries
     * the three vectors in its .rodata. */
    void Draw(float x0, float y0, float x1, float y1, float u, float v) {
        Mtx44 projection;
        Mtx view;
        GXTexObj texture;
        float u0, v0, u1, v1, pu, pv;
        if (CameraAvailable_Get() && ready) {
            GXSetZMode(0, GX_NEVER, 0);
            GXSetZCompLoc(0);
            GXSetCullMode(GX_CULL_BACK);
            C_MTXOrtho(projection, 240.0f, -240.0f, -320.0f, 320.0f, 100.0f, 1000.0f);
            GXSetProjection(projection, GX_ORTHOGRAPHIC);
            GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            GXSetScissor(0, 0, 640, 480);
            Vec eye = {0.0f, 0.0f, -300.0f};
            static float angle = 90.0f;
            Vec up = {0.0f, 0.0f, 0.0f};
            up.x = NamCam_cosf(0.017453292519943295 * angle);
            up.y = -NamCam_sinf(0.017453292519943295 * angle);
            Vec target = {0.0f, 0.0f, 0.0f};
            C_MTXLookAt(view, &eye, &up, &target);
            GXLoadPosMtxImm(view, GX_PNMTX0);
            GXInitTexObj(&texture, tex, 320, 240, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, 0);
            GXLoadTexObj(&texture, GX_TEXMAP0);
            GXSetNumTexGens(1);
            GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
            GXSetNumTevStages(1);
            GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
            GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
            GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
            GXSetNumChans(1);
            GXClearVtxDesc();
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);
            GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
            GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
            GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
            x0 -= 320.0f;
            y0 -= 240.0f;
            x1 -= 320.0f;
            y1 -= 240.0f;
            u0 = 0.003125f * (16.0f - u);
            v0 = (1.0f / 240.0f) * (12.0f - v);
            pu = 0.003125f * (16.0f + u);
            pv = (1.0f / 240.0f) * (12.0f + v);
            u1 = 1.0f - pu;
            v1 = 1.0f - pv;
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition2f32(x0, y0);
            GXColor1u32(0xFFFFFFFF);
            GXTexCoord2f32(u0, v0);
            GXPosition2f32(x1, y0);
            GXColor1u32(0xFFFFFFFF);
            GXTexCoord2f32(u1, v0);
            GXPosition2f32(x1, y1);
            GXColor1u32(0xFFFFFFFF);
            GXTexCoord2f32(u1, v1);
            GXPosition2f32(x0, y1);
            GXColor1u32(0xFFFFFFFF);
            GXTexCoord2f32(u0, v1);
            GXEnd();
            GXSetChanCtrl(GX_COLOR0A0, 1, GX_SRC_VTX, GX_SRC_VTX, 1, GX_DF_CLAMP, GX_AF_NONE);
            HSD_StateInvalidate(0x7F);
        }
    }
};

#endif /* GAME_TYPES_NAMCAMCAPTURE_H */
