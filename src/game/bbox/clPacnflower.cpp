/* clPacnflower (0x8018A32C..0x8018A8D4): the Piranha Plant ("pakkun")
 * props by the road: two of MRA_pacnflower.dat on the Mario cup's course,
 * five of DKA_pacn.dat on the DK cup's. A kart within 300 units makes one
 * snap (its animation jumps to frame 45, and sound 41 plays at the loudest
 * of the props set off that frame); sound 40 loops at the nearest one. */
#include "game/types/clPacnflower.h"
#include "game/GameIds.h"
extern "C" {
#include "game/clGame.h"
#include "game/Debug.h"
#include "game/clNormal3D.h"
#include "game/types/operator_new.h"
}
/* This TU owns its rodata pool (0x803776C8..0x80377BC0); the ctor reaches
 * it through the section anchor, which is what puts the pool `lis` ahead of
 * the vtable stores. */
extern "C" {
#include "game/speed_curves.h"
}
/* The two model files the ctor picks from by cup (.sdata). */
extern "C" const char *g_pacnflowerModelName = "MRA_pacnflower.dat";
extern "C" const Vec sPacnflowerPos[2] = {{1864.099f, -209.3f, -4210.87f}, {1405.807f, -209.3f, -3928.47f}};
extern "C" const char *g_pacnModelName = "DKA_pacn.dat";
extern "C" const float sPacnflowerRot[2] = {0.0f, 3.1415927f};
extern "C" const Vec sPacnPos[5] = {
    {41.6475f, 125.9721f, -2110.49f},
    {342.0988f, 127.376f, -2234.55f},
    {794.1555f, 123.9445f, -2113.59f},
    {525.3463f, -0.3106f, -1843.51f},
    {205.2887f, 1.6334f, -1755.09f},
};
extern "C" const float sPacnRot[5] = {0.6200003f, 0.069999926f, -0.6099996f, 2.8231854f, -2.219989f};

clPacnflower::clPacnflower() {
    const char *resource;
    DebugPrintf(" CreateMapEffect : clPacnflower\n");
    model = 0;
    radius = 0.0f;
    yoff = 0.0f;
    frames = 0;
    count = 0;
    pos = 0;
    rot = 0;
    resource = 0;
    switch (g_cupId) {
    case CUP_MR:
        resource = g_pacnflowerModelName;
        pos = sPacnflowerPos;
        rot = sPacnflowerRot;
        count = 2;
        radius = 90.0f;
        yoff = 45.0f;
        break;
    case CUP_DK:
        resource = g_pacnModelName;
        pos = sPacnPos;
        rot = sPacnRot;
        count = 5;
        radius = 90.0f;
        yoff = 45.0f;
        break;
    case CUP_WC: /* no sound props on this course */
        break;
    }
    if (!resource || !pos || !rot || count == 0) {
        return;
    }
    model = new clNormal3D(resource, 0);
    model->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    frames = new ObjViewFrame[count];
    for (int i = 0; i < count; i++) {
        frames[i].active = 0;
        frames[i].time = 0.0f;
    }
}

clPacnflower::~clPacnflower() {
    if (model != 0) {
        delete model;
    }
    if (frames != 0) {
        delete[] frames;
    }
    DebugPrintf(" DeleteMapEffect : clPacnflower\n");
}

extern "C" {

/* the vector helpers no shared header declares */
#include "game/mapeffect/WeatherSystem.h"
#include "game/KartItem.h"
/* as above */
#include "game/types/mtx_fns.h"
}
static inline float AdvanceFrameTime(ObjViewFrame *frame, float step) {
    step = frame->time + step;
    frame->time = step;
    return step;
}
/* Keeps sound 40 looping at the nearest prop. Each prop loops its idle
 * frames 0-44; a kart within 300 units of an idle one starts its snap at
 * frame 45, which runs to 90 and returns to idle. Sound 41 plays once for
 * the props that snapped this frame, with the volume, pan and surround of
 * the loudest of them. */
void clPacnflower::Update() {
    unsigned int triggered;
    int i;
    if (count == 0) {
        return;
    }
    if (!SoundMgr_IsActive(40)) {
        SoundMgr_PlaySE(40);
    }
    SoundMgr_SetPosNearest(40, pos, count);
    triggered = 0;
    for (i = 0; i < count; i++) {
        ObjViewFrame *f = &frames[i];
        KartDriver *kart;
        int j;
        if (f->active == 0) {
            float time = AdvanceFrameTime(f, 1.0f);
            if (time > 44.0f) {
                f->time = 0.0f;
            }
        } else {
            float time = AdvanceFrameTime(f, 1.0f);
            if (time > 90.0f) {
                f->time = 0.0f;
                f->active = 0;
            }
        }
        for (j = 0; j < 8; j++) {
            kart = RaceSlot_GetDriverPtr(j);
            if (kart) {
                Vec p;
                p.x = kart->GetKartRootMtx()[0][3];
                p.y = kart->GetKartRootMtx()[1][3];
                p.z = kart->GetKartRootMtx()[2][3];
                PSVECSubtract(&p, &pos[i], &p);
                if (PSVECSquareMag(&p) < 90000.0f) {
                    if (f->active == 0) {
                        f->active = 1;
                        triggered |= 1 << i;
                        f->time = 45.0f;
                    }
                    break;
                }
            }
        }
    }
    if (triggered && SoundMgr_IsReady(41)) {
        unsigned char best = 0, pan, surround;
        int k;
        for (k = 0; k < count; k++) {
            if (triggered & (1 << k)) {
                unsigned char volume, p, q;
                if (SoundMgr_Calc3DParams(41, &pos[k], &volume, &p, &q) && volume > best) {
                    pan = p;
                    best = volume;
                    surround = q;
                }
            }
        }
        if (best && SoundMgr_PlaySE(41)) {
            SoundMgr_SetVolume(41, best);
            SoundMgr_SetPan(41, pan);
            SoundMgr_SetSurround(41, surround);
        }
    }
}

extern "C" {
#include "game/Cull_SphereInFrustum.h"
struct clNormal3D;

}
void clPacnflower::Draw() {
    int i;
    Vec p;
    if (count == 0) {
        return;
    }
    for (i = 0; i < count; i++) {
        const Vec *src = &pos[i];
        p.x = src->x;
        p.y = src->y;
        p.z = src->z;
        p.y = p.y + yoff;
        if (Cull_SphereVisible(&p, radius)) {
            model->SetAnimFrame(frames[i].time);
            model->Exec();
            model->SetJObjPositionVec(&pos[i]);
            model->SetJObjRotationY(rot[i]);
            model->RenderJObjTree(7);
        }
    }
}
