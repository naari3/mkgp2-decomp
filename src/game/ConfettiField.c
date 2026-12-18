#include "game/types/c_region.h"
C_REGION_BEGIN
/*
 * Confetti particle field drawn into the result render targets: 72 quads
 * spawned from the 48/64-entry random tables, spun and dropped each frame.
 */
C_REGION_END
#pragma cplusplus on

typedef float Mtx[3][4];
#include "game/types/Vec3f.h"
#include "game/types/text_word.h"

extern "C" {
/* Piece colours, r, g, b, a (read as one word through ConfettiColor). */
const unsigned int ConfettiField_rodata_80360520[6] = {
    TEXT_WORD(0xFF, 0xFF, 0xFF, 0xBF), TEXT_WORD(0xFF, 0, 0, 0xBF), TEXT_WORD(0, 0xFF, 0, 0xBF),
    TEXT_WORD(0, 0, 0xFF, 0xBF), TEXT_WORD(0xFF, 0xFF, 0, 0xBF), TEXT_WORD(0xFF, 0, 0xFF, 0xBF)
};
extern float g_randTable64[];
extern float g_randTable48[];
extern void *OrthoCam_GetView(void);
extern void *PreviewLight_Get(void);
extern unsigned char CamView_Begin(void *rt);
extern void PreviewLight_Apply(void *rt);
extern void CamView_SetupLights(void *rt);
extern void PreviewLight_Deactivate(void *rt);
extern void CamView_End(void *rt);
extern void OrthoCam_Release(void);
extern void PreviewLight_Release(void);
extern int OrthoCam_Acquire(void);
extern int PreviewLight_Acquire(void);
extern float CamView_GetFov(void *rt);
extern float CamView_GetAspect(void *rt);
extern void HSD_StateSetCullMode(int mode);
extern void HSD_StateInitDirect(int a, int b);
extern void *HSD_CObjGetCurrent(void);
extern void HSD_CObjGetViewingMtx(void *cam, Mtx m);
extern void GXSetCurrentMtx(int id);
extern void GXLoadPosMtxImm(Mtx m, int id);
extern void GXBegin(int prim, int fmt, int n);
extern void PSMTXIdentity(Mtx m);
extern void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
extern void PSMTXRotRad(Mtx m, char axis, float rad);
extern float Vec3_Dot(const Vec3f *a, const Vec3f *b);
extern double tan(double x);
extern void *AllocArray(unsigned long size);
extern void MemoryManager_Free(void *p);
}

struct Confetti {
    unsigned char active;
    Mtx mtx;
    float rot[3];
    int color;
};

#define CONFETTIFIELD_RAND
#include "game/types/ConfettiField.h"

struct GXColorRGBA {
    unsigned char r, g, b, a;
};

union ConfettiColor {
    unsigned int rgba;
    GXColorRGBA c;
};

#include <dolphin/gx/GXVert.h>

void ConfettiField::Draw() {
    Mtx view;
    Mtx m;
    int i;
    ConfettiColor c;
    float z = 0.0f;

    if (OrthoCam_GetView() == 0) {
        return;
    }
    if (PreviewLight_Get() == 0) {
        return;
    }
    if (!CamView_Begin(OrthoCam_GetView())) {
        return;
    }
    PreviewLight_Apply(PreviewLight_Get());
    CamView_SetupLights(OrthoCam_GetView());
    HSD_StateSetCullMode(0);
    HSD_StateInitDirect(0, 0x40000002);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), view);
    GXSetCurrentMtx(0);
    for (i = 0; i < 72; i++) {
        if (pieces[i].active) {
            PSMTXConcat(view, pieces[i].mtx, m);
            GXLoadPosMtxImm(m, 0);
            c.rgba = ConfettiField_rodata_80360520[pieces[i].color];
            GXBegin(0x80, 0, 4);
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
    PreviewLight_Deactivate(PreviewLight_Get());
    CamView_End(OrthoCam_GetView());
}

void ConfettiField::Update() {
    Mtx rot;
    Vec3f v;
    Vec3f up;
    float aspect;
    float t;
    float tx;
    float bottom;
    float d;
    float z;
    float x;
    float y;
    float lo;
    float range;
    float r;
    int i;
    void *rt;

    if (OrthoCam_GetView() == 0) {
        return;
    }
    if (PreviewLight_Get() == 0) {
        return;
    }
    rt = OrthoCam_GetView();
    aspect = CamView_GetAspect(rt);
    t = tan(0.5f * CamView_GetFov(rt));
    if (timer != 0) {
        timer--;
    }
    tx = t * aspect;
    for (i = 0; i < 72; i++) {
        if (pieces[i].active) {
            bottom = t * pieces[i].mtx[2][3];
            PSMTXRotRad(rot, 'X', spinSpeed * pieces[i].rot[0]);
            PSMTXConcat(pieces[i].mtx, rot, pieces[i].mtx);
            PSMTXRotRad(rot, 'Y', spinSpeed * pieces[i].rot[1]);
            PSMTXConcat(pieces[i].mtx, rot, pieces[i].mtx);
            PSMTXRotRad(rot, 'Z', spinSpeed * pieces[i].rot[2]);
            PSMTXConcat(pieces[i].mtx, rot, pieces[i].mtx);
            up.x = 0.0f;
            up.y = (-1.0f);
            up.z = 0.0f;
            v.x = pieces[i].mtx[0][2];
            v.y = pieces[i].mtx[1][2];
            v.z = pieces[i].mtx[2][2];
            d = Vec3_Dot(&v, &up);
            pieces[i].mtx[1][3] -= fallSpeed * (0.2f + (1.0f - (d < 0.0f ? -d : d)));
            v.x = pieces[i].mtx[0][0];
            v.y = pieces[i].mtx[1][0];
            v.z = pieces[i].mtx[2][0];
            d = Vec3_Dot(&v, &up);
            v.x = pieces[i].mtx[0][1];
            v.y = pieces[i].mtx[1][1];
            v.z = pieces[i].mtx[2][1];
            pieces[i].mtx[0][3] -= swaySpeed * (d * Vec3_Dot(&v, &up));
            if (pieces[i].mtx[1][3] < bottom - size) {
                pieces[i].active = 0;
            }
        } else if (timer == 0) {
            pieces[i].active = 1;
            PSMTXIdentity(pieces[i].mtx);
            pieces[i].mtx[2][3] = 15.0f * Rand48() + (-25.0f);
            z = -pieces[i].mtx[2][3];
            x = z * tx;
            y = t * z;
            lo = -x;
            range = x - lo;
            r = Rand64();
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

ConfettiField::~ConfettiField() {
    if (pieces) {
        MemoryManager_Free(pieces);
    }
    OrthoCam_Release();
    PreviewLight_Release();
}

ConfettiField::ConfettiField() {
    int i;

    OrthoCam_Acquire();
    PreviewLight_Acquire();
    size = 0.18f;
    spawnInterval = 10;
    spinSpeed = 0.017453292f;
    swaySpeed = 0.1f;
    fallSpeed = 0.05f;
    pieces = (Confetti *)AllocArray(72 * sizeof(Confetti));
    for (i = 0; i < 72; i++) {
        pieces[i].active = 0;
    }
    timer = 0;
    rand64Idx = 0;
    rand48Idx = 0;
}
