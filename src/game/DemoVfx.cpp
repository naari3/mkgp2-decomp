/*
 * DemoVfx (0x8016EACC..0x8016F158): the embers (ef_hinokos.dat, hinoko =
 * flying sparks) in front of the camera in the Bowser castle race and its
 * demo (clCGameKP, clCGameDemoKP): three layers, 60 particles placed in view
 * space from normalized screen coordinates. Update also spawns them.
 */

#include "game/DegToRad.h"
#include "game/types/HSD_RenderMode.h"
#include "game/types/math_fns.h"

#include "game/miyazakishare/DListUtil.h"
#include "game/types/clCamera.h"
#include "game/Scene3D.h"
#include "game/types/Vec.h"

#include "game/types/clNormal3D.h"
#include "game/types/DemoVfx.h"

#include "game/types/operator_new.h"

#include "game/types/GXChannel.h"
#include "game/clGame.h"
#include <dolphin/mtx.h>
#include "game/clNormal3D.h"

extern "C" {
#include "sysdolphin/baselib/jobj.h"
}

/* TU-owned .rodata 0x8036D920: CW addresses it through one hoisted base. */
DemoVfx::DemoVfx() {
    model = new clNormal3D("ef_hinokos.dat", 1);
    JObjTree_SetMObjBufferPreset(model->GetRootJObj(), 1);
    roots[0] = model->ResolveJointByName("_hinoko_o_joint");
    roots[1] = model->ResolveJointByName("_hinoko_r_joint");
    roots[2] = model->ResolveJointByName("_hinoko_y_joint");
    for (int i = 0; i < 60; i++) {
        parts[i].active = 0;
        parts[i].scale = 0.01f;
    }
    spawnTimer = 0;
    randA = 0;
    randB = 0;
    randC = 0;
    randD = 0;
    randE = 0;
}

DemoVfx::~DemoVfx() {
    if (model) {
        delete model;
    }
    model = 0;
}

/* Moves the 60 screen particles: each drifts right and down on a wobble
 * (wrapping across, gone at the bottom), its alpha pulsing; a free one is
 * started at the top every 0..3 frames with a random place, depth, layer,
 * size and spin. */
void DemoVfx::Update() {
    if (model == 0) {
        return;
    }
    if (spawnTimer != 0) {
        spawnTimer--;
    }
    for (int i = 0; i < 60; i++) {
        ScreenParticle *p = &parts[i];

        if (p->active) {
            p->u += (1.0f / 180.0f) * LookupSin(p->phase) + (1.0f / 180.0f);
            p->v -= (1.0f / 120.0f) * LookupCos(p->phase) + (1.0f / 120.0f);
            p->alpha = 0.6f - 0.4f * LookupCos(2.0f * p->phase);
            if (p->u > 1.0f) {
                p->u -= 1.0f;
            }
            if (p->u < 0.0f) {
                p->u += 1.0f;
            }
            if (p->v <= 0.0f) {
                p->active = 0;
            } else {
                p->phase += p->dphase;
                if (p->phase < 0.0f) {
                    p->phase += MTXDegToRad(360.0f);
                }
                if (p->phase >= MTXDegToRad(360.0f)) {
                    p->phase -= MTXDegToRad(360.0f);
                }
            }
        } else if (spawnTimer == 0) {
            p->active = 1;
            p->u = NextRand64(randA);
            p->v = 1.0f;
            p->depth = -18.0f * NextRand48(randB) + -12.0f;
            p->layer = 3.0f * NextRand64(randC);
            p->scale = 0.02f * NextRand64(randC) + 0.01f;
            p->alpha = 1.0f;
            p->phase = 0.0f;
            p->dphase = (MTXDegToRad(720.0f) * NextRand48(randD) - MTXDegToRad(360.0f)) / 60.0f;
            spawnTimer = 4.0f * NextRand48(randE);
        }
    }
}

/* Draws the particles layer by layer: each one's screen place (u, v) and
 * depth give a point in the view frustum, drawn there facing the camera. */
void DemoVfx::Draw() {
    int layer;
    int i;
    clCamera *scene;
    float(*proj)[4];
    float fov;
    float aspect;

    if (model == 0) {
        return;
    }
    scene = GetCourseScene3D();
    proj = scene->GetInvViewMatrix();
    scene->GetPerspective(&fov, &aspect);
    float tanHalf = tanf(0.5f * (MTXDegToRad(fov)));
    float tanHalfX = tanHalf * aspect;
    for (layer = 0; layer < 3; layer++) {
        GXChannel ch(roots[layer], HSD_JObjGetDObj(roots[layer]), RENDER_XLU, 1);

        for (i = 0; i < 60; i++) {
            if (parts[i].active && parts[i].layer == layer) {
                Vec pos;
                Mtx m;
                float z = parts[i].depth;
                float hh;
                float hw = z * tanHalfX;
                hh = -z * tanHalf;

                pos.x = parts[i].u * (-hw - hw) + hw;
                pos.y = parts[i].v * (-hh - hh) + hh;
                pos.z = z;
                PSMTXMultVec(proj, &pos, &pos);
                PSMTXScale(m, parts[i].scale, parts[i].scale, parts[i].scale);
                PSMTXConcat(m, proj, m);
                m[0][3] = pos.x;
                m[1][3] = pos.y;
                m[2][3] = pos.z;
                model->SetColorAlphaOnly(parts[i].alpha);
                ch.PushTransform(m);
            }
        }
    }
}
