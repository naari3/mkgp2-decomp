/* clPacnflower (0x8018A32C..0x8018A8D4): the Piranha Plant ("pakkun")
 * props by the road: two of MRA_pacnflower.dat on the Mario cup's long
 * round, five of DKA_pacn.dat on the DK cup's short round. A kart within
 * 300 units makes one snap, and another each time it ends while a kart is
 * still that near (its animation jumps to frame 45, and
 * SE_PACNFLOWER_BITE plays at the loudest of the props set off that frame);
 * SE_PACNFLOWER_LOOP loops at the nearest one. */
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/types/clPacnflower.h"
#include "game/GameIds.h"
#include "game/clGame.h"
#include "game/Debug.h"
#include "game/clNormal3D.h"
#include "game/types/operator_new.h"
#include "game/speed_curves.h"
#include "game/RaceSound.h"
#include "game/KartItem.h"
#include <dolphin/mtx.h>
#include "game/Cull_SphereInFrustum.h"
#include "game/SoundOnceInline.h"
#include "game/KartPosition.h"

/* This TU owns its rodata pool (0x803776C8..0x80377BC0); the ctor reaches
 * it through the section anchor, which is what puts the pool `lis` ahead of
 * the vtable stores. */

/* The two model files the ctor picks from by cup (.sdata). */
extern "C" const char *g_pacnflowerModelName = "MRA_pacnflower.dat";
extern "C" const Vec sPacnflowerPos[2] = {{1864.099f, -209.3f, -4210.87f}, {1405.807f, -209.3f, -3928.47f}};
extern "C" const char *g_pacnModelName = "DKA_pacn.dat";
extern "C" const float sPacnflowerRot[2] = {0.0f, MTXDegToRad(180.0f)};
extern "C" const Vec sPacnPos[5] = {
    {41.6475f, 125.9721f, -2110.49f},
    {342.0988f, 127.376f, -2234.55f},
    {794.1555f, 123.9445f, -2113.59f},
    {525.3463f, -0.3106f, -1843.51f},
    {205.2887f, 1.6334f, -1755.09f},
};
extern "C" const float sPacnRot[5] = {0.6200003f, 0.069999926f, -0.6099996f, 2.8231854f, -2.219989f};

/* The Piranha Plants by the road (MRA_pacnflower.dat on MR, DKA_pacn.dat on
 * DK), each with its own animation frame; none on other cups. */
clPacnflower::clPacnflower() {
    DebugPrintf(" CreateMapEffect : clPacnflower\n");
    model = 0;
    radius = 0.0f;
    yoff = 0.0f;
    frames = 0;
    count = 0;
    pos = 0;
    rot = 0;
    const char *resource = 0;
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
    case CUP_WC: /* none */
        break;
    }
    if (!resource || !pos || !rot || count == 0) {
        return;
    }
    model = new clNormal3D(resource, 0);
    model->SetAnimLoop();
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

/* Keeps SE_PACNFLOWER_LOOP looping at the nearest prop. Each prop loops
 * its idle frames 0-44; a kart within 300 units of an idle one starts its
 * snap at frame 45, which runs to 90 and returns to idle.
 * SE_PACNFLOWER_BITE plays once for the props that snapped this frame,
 * with the volume, pan and surround of the loudest of them. */
void clPacnflower::Update() {
    if (count == 0) {
        return;
    }
    SoundMgr_PlayIfStopped(SE_PACNFLOWER_LOOP);
    SoundMgr_SetPosNearest(SE_PACNFLOWER_LOOP, pos, count);
    unsigned int triggered = 0;
    for (int i = 0; i < count; i++) {
        ObjViewFrame *f = &frames[i];
        KartDriver *kart;
        if (f->active == 0) {
            float time = f->Advance(1.0f);
            if (time > 44.0f) {
                f->time = 0.0f;
            }
        } else {
            float time = f->Advance(1.0f);
            if (time > 90.0f) {
                f->time = 0.0f;
                f->active = 0;
            }
        }
        for (int j = 0; j < 8; j++) {
            kart = RaceSlot_GetDriverPtr(j);
            if (kart) {
                Vec p;
                KartDriver_ReadPosition(kart, &p);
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
    if (triggered && SoundMgr_IsReady(SE_PACNFLOWER_BITE)) {
        unsigned char best = 0, pan, surround;
        for (int k = 0; k < count; k++) {
            if (triggered & (1 << k)) {
                unsigned char volume, p, q;
                if (SoundMgr_Calc3DParams(SE_PACNFLOWER_BITE, &pos[k], &volume, &p, &q) && volume > best) {
                    pan = p;
                    best = volume;
                    surround = q;
                }
            }
        }
        if (best && SoundMgr_PlaySE(SE_PACNFLOWER_BITE)) {
            SoundMgr_SetVolume(SE_PACNFLOWER_BITE, best);
            SoundMgr_SetPan(SE_PACNFLOWER_BITE, pan);
            SoundMgr_SetSurround(SE_PACNFLOWER_BITE, surround);
        }
    }
}

struct clNormal3D;

/* Draws each flower in view (its sphere raised by yoff) on its own
 * animation frame, at its place and turn. */
void clPacnflower::Draw() {
    Vec p;
    if (count == 0) {
        return;
    }
    for (int i = 0; i < count; i++) {
        const Vec *src = &pos[i];
        p = *src;
        p.y += yoff;
        if (Cull_SphereVisible(&p, radius)) {
            model->SetAnimFrame(frames[i].time);
            model->Exec();
            model->SetJObjPositionVec(&pos[i]);
            model->SetJObjRotationY(rot[i]);
            model->RenderJObjTree(7);
        }
    }
}
