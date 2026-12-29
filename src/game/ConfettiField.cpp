/*
 * 0x8014017C..0x8014095C: the confetti particle field drawn into the result
 * render targets: 72 quads
 * spawned from the 48/64-entry random tables, spun and dropped each frame.
 */
#include <dolphin/gx.h>

#include "game/DegToRad.h"
#include "game/types/HSD_RenderMode.h"
#include "game/types/Vec.h"
#include "game/types/text_word.h"
#include "game/types/math_fns.h"

extern "C" {
/* Piece colours, r, g, b, a (read as one word through ConfettiColor). */
const unsigned int kConfettiColors[6] = {
    TEXT_WORD(0xFF, 0xFF, 0xFF, 0xBF), TEXT_WORD(0xFF, 0, 0, 0xBF), TEXT_WORD(0, 0xFF, 0, 0xBF),
    TEXT_WORD(0, 0, 0xFF, 0xBF), TEXT_WORD(0xFF, 0xFF, 0, 0xBF), TEXT_WORD(0xFF, 0, 0xFF, 0xBF)
};
#include "game/miyazakishare/DListUtil.h"
#include "game/OrthoCam.h"
#include "game/PreviewLight.h"

#include <dolphin/gx/GXEnum.h>
/* sysdolphin/baselib/state.c; state.h does not declare it. */
extern "C" void HSD_StateSetCullMode(GXCullMode mode);
#include "sysdolphin/baselib/displayfunc.h"
#include "sysdolphin/baselib/cobj.h"
#include <dolphin/mtx.h>
#include "game/objview/PartRender.h"
#include "game/types/operator_new.h"
}

struct Confetti {
    unsigned char active;
    Mtx mtx;
    float rot[3];
    int color;
};

#include "game/types/ConfettiField.h"

#include <dolphin/gx/GXStruct.h>

union ConfettiColor {
    unsigned int rgba;
    GXColor c;
};

#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXEnum.h>

/* Pieces in the pieces array. */
enum { CONFETTI_PIECES = 72 };
ConfettiField::ConfettiField() {
    OrthoCam_Acquire();
    PreviewLight_Acquire();
    size = 0.18f;
    spawnInterval = 10;
    spinSpeed = MTXDegToRad(1.0f);
    swaySpeed = 0.1f;
    fallSpeed = 0.05f;
    pieces = new Confetti[CONFETTI_PIECES];
    for (int i = 0; i < CONFETTI_PIECES; i++) {
        pieces[i].active = 0;
    }
    timer = 0;
    rand64Idx = 0;
    rand48Idx = 0;
}

ConfettiField::~ConfettiField() {
    if (pieces) {
        delete[] pieces;
    }
    OrthoCam_Release();
    PreviewLight_Release();
}

/* Each live piece spins on its three axes and falls, fastest when it lies
 * edge-on and drifting sideways with its tilt; it dies below the bottom of
 * the view at its depth. Every spawnInterval frames one free piece starts
 * just above the top of the view, at a random depth 10 to 25 in front of
 * the camera and a random x across the view, in one of the six colours. */
void ConfettiField::Update() {
    Mtx rot;
    Vec v;
    Vec up;
    float tx;
    float z;
    float y;
    float lo;

    if (OrthoCam_GetView() == 0) {
        return;
    }
    if (PreviewLight_Get() == 0) {
        return;
    }
    CamView *rt = OrthoCam_GetView();
    float aspect = rt->GetAspect();
    float t = tanf(0.5f * rt->GetFov());
    if (timer != 0) {
        timer--;
    }
    tx = t * aspect;
    for (int i = 0; i < CONFETTI_PIECES; i++) {
        if (pieces[i].active) {
            float bottom = t * pieces[i].mtx[2][3];
            PSMTXRotRad(rot, 'X', spinSpeed * pieces[i].rot[0]);
            PSMTXConcat(pieces[i].mtx, rot, pieces[i].mtx);
            PSMTXRotRad(rot, 'Y', spinSpeed * pieces[i].rot[1]);
            PSMTXConcat(pieces[i].mtx, rot, pieces[i].mtx);
            PSMTXRotRad(rot, 'Z', spinSpeed * pieces[i].rot[2]);
            PSMTXConcat(pieces[i].mtx, rot, pieces[i].mtx);
            up.x = 0.0f;
            up.y = -1.0f;
            up.z = 0.0f;
            v.x = pieces[i].mtx[0][2];
            v.y = pieces[i].mtx[1][2];
            v.z = pieces[i].mtx[2][2];
            float d = PSVECDotProduct(&v, &up);
            pieces[i].mtx[1][3] -= fallSpeed * (0.2f + (1.0f - (d < 0.0f ? -d : d)));
            v.x = pieces[i].mtx[0][0];
            v.y = pieces[i].mtx[1][0];
            v.z = pieces[i].mtx[2][0];
            d = PSVECDotProduct(&v, &up);
            v.x = pieces[i].mtx[0][1];
            v.y = pieces[i].mtx[1][1];
            v.z = pieces[i].mtx[2][1];
            pieces[i].mtx[0][3] -= swaySpeed * (d * PSVECDotProduct(&v, &up));
            if (pieces[i].mtx[1][3] < bottom - size) {
                pieces[i].active = 0;
            }
        } else if (timer == 0) {
            pieces[i].active = 1;
            PSMTXIdentity(pieces[i].mtx);
            pieces[i].mtx[2][3] = 15.0f * Rand48() + (-25.0f);
            z = -pieces[i].mtx[2][3];
            float x = z * tx;
            y = t * z;
            lo = -x;
            float range = x - lo;
            float r = Rand64();
            pieces[i].mtx[0][3] = range * r + lo;
            pieces[i].mtx[1][3] = y - size;
            pieces[i].color = (int)(100.0f * r) % 6;
            pieces[i].rot[0] = 2.0f * Rand48() - 1.0f;
            pieces[i].rot[1] = 2.0f * Rand48() - 1.0f;
            pieces[i].rot[2] = 2.0f * Rand48() - 1.0f;
            timer = spawnInterval;
        }
    }
}

/* Draws each live piece as a coloured square of size, in its own matrix,
 * with the preview light and the orthographic camera. */
void ConfettiField::Draw() {
    Mtx view;
    Mtx m;
    ConfettiColor c;
    float z = 0.0f;

    if (OrthoCam_GetView() == 0) {
        return;
    }
    if (PreviewLight_Get() == 0) {
        return;
    }
    if (!OrthoCam_GetView()->Begin()) {
        return;
    }
    PreviewLight_Get()->Apply();
    OrthoCam_GetView()->SetupLights();
    HSD_StateSetCullMode(GX_CULL_NONE);
    HSD_StateInitDirect(0, RENDER_XLU | RENDER_VERTEX);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), view);
    GXSetCurrentMtx(GX_PNMTX0);
    for (int i = 0; i < CONFETTI_PIECES; i++) {
        if (pieces[i].active) {
            PSMTXConcat(view, pieces[i].mtx, m);
            GXLoadPosMtxImm(m, GX_PNMTX0);
            c.rgba = kConfettiColors[pieces[i].color];
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(-size, -size, z);
            GXColor4u8(c.c.r, c.c.g, c.c.b, c.c.a);
            GXPosition3f32(size, -size, z);
            GXColor4u8(c.c.r, c.c.g, c.c.b, c.c.a);
            GXPosition3f32(size, size, z);
            GXColor4u8(c.c.r, c.c.g, c.c.b, c.c.a);
            GXPosition3f32(-size, size, z);
            GXColor4u8(c.c.r, c.c.g, c.c.b, c.c.a);
        }
    }
    PreviewLight_Get()->Deactivate();
    OrthoCam_GetView()->End();
}
