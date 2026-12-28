/*
 * 0x8016A654..0x8016ACD4: clDKOstrich, the two ostriches of DK Jungle that
 * run off in a straight line when a kart enters their zone and come back
 * to their start later (see Update).
 *
 * Compiled with -inline deferred:
 * the definitions are in reverse address order. It owns .rodata
 * 0x8036CA00..0x8036CF68, .data 0x80491048..0x80491070, .sdata
 * 0x806CFA00..0x806CFA18 and .sdata2 0x806D8A40..0x806D8A70; the compiler
 * emits the class names, RTTI, base list and vtable.
 */
#include "game/miyazakishare/DListUtil.h"
#include "game/types/clCamera.h"
#include "game/Scene3D.h"
#include "game/types/clMapEffectParts.h"
#include "game/types/clNormal3D.h"
#include "game/types/Vec.h"

/* The part of HSD_JObj this unit touches. */
#include "game/types/HSD_JObj.h"

#include "game/types/ZoneVolume.h"

extern "C" {
#include "game/mapobject/mapobject.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/Cull_SphereInFrustum.h"
#include "game/KartItem.h"
#include "game/clGame.h"
#include "game/types/mtx_fns.h"
#include "game/Debug.h"
#include "game/clNormal3D.h"
#include "game/types/operator_new.h"
}

/* jobj.h inlines */
#include "game/JObjInline.h"

static inline void JObjSetMtxDirty(HSD_JObj *j) {
    if (j && !HSD_JObjMtxIsDirty(j)) {
        HSD_JObjSetMtxDirtySub(j);
    }
}
static inline void JObjSetTranslate(HSD_JObj *j, const Vec *p) {
    if (!j) {
        __assert("jobj.h", 0x3a9, "jobj");
    }
    if (!p) {
        __assert("jobj.h", 0x3aa, "translate");
    }
    j->translate.x = p->x;
    j->translate.y = p->y;
    j->translate.z = p->z;
    if (!(j->flags & JOBJ_MTX_INDEPEND_SRT)) {
        JObjSetMtxDirty(j);
    }
}
/* One ostrich: its run from start to end. */
struct OstrichDesc {
    const char *joint;
    Vec start;
    float rot;
    Vec end;
    float unused;
};

struct Ostrich {
    enum State { STATE_WAIT = 0, STATE_RUN = 1, STATE_GONE = 2 };
    HSD_JObj *joint;
    int state; /* enum State: waits for a kart in its zone, runs, done until it may come back (Update) */
    float unused, frame;
    Vec pos;
    float rot;
};

#include "game/types/clDKOstrich.h"

#include "game/speed_curves.h"

static const char *sModel = "DKA_ostrich.dat";
/* The zone that starts the run: four corners. */
static const float sZone[15] = {
    399.75174f, 0.0f, -1432.4653f, 1296.6237f, 0.0f, -1432.4653f, 1296.6237f, 0.0f, 635.9445f, 399.75174f, 0.0f, 635.9445f, 0.0f, 0.0f, 0.0f
};
static const OstrichDesc sDescs[2] = {
    { "DKA_chara_DKA_ostrich_A_joint", { 817.0809f, 0.0f, -390.742f }, -0.7200006f, { 498.0452f, 0.0f, -307.23f }, -0.7200006f },
    { "DKA_chara_DKA_ostrich_B_joint", { 880.2452f, 0.0f, -417.63f }, 1.5899984f, { 1142.867f, 0.0f, -343.997f }, -0.7200006f },
};

/* Definitions in reverse address order: -inline deferred emits them backwards. */

clDKOstrich::clDKOstrich() {
    DebugPrintf(" CreateMapEffect : clDKOstrich\n");
    model = new clNormal3D(sModel, 0);
    model->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    zone = new ZoneVolume((const ZoneSrc *)sZone, 1);
    birds = new Ostrich[2];
    const OstrichDesc *desc = sDescs;
    for (int i = 0; i < 2; ++i) {
        birds[i].joint = model->ResolveJointByName(desc[i].joint);
        birds[i].pos = desc[i].start;
        birds[i].rot = desc[i].rot;
        birds[i].state = Ostrich::STATE_WAIT;
        birds[i].unused = 0.0f;
        birds[i].frame = 0.0f;
    }
}

clDKOstrich::~clDKOstrich() {
    delete model;
    delete zone;
    delete[] birds;
    DebugPrintf(" DeleteMapEffect : clDKOstrich\n");
}

/* A kart inside the zone starts both waiting ostriches. A running one
 * stands 25 frames, then moves from its start to its end in 155 frames,
 * easing in (1 - cos), without turning. A finished one goes back to its
 * start once no kart is in the zone and the start, seen from the eye, has
 * a negative dot product with column 2 of the view matrix. Row 2 would be
 * the camera's backward axis, so the test is only exact for a camera
 * looking along the z axis, and there it means "in front of the camera". */
void clDKOstrich::Update() {
    const OstrichDesc *d;
    int i;
    unsigned char hit;
    hit = 0;
    for (i = 0; i < 8; ++i) {
        KartDriver *kart = RaceSlot_GetDriverPtr(i);
        if (kart) {
            Vec p;
            p.x = kart->GetKartRootMtx()[0][3];
            p.y = kart->GetKartRootMtx()[1][3];
            p.z = kart->GetKartRootMtx()[2][3];
            if (zone->Contains(&p)) {
                hit = 1;
            }
        }
    }
    for (i = 0; i < 2; ++i) {
        Ostrich *m = &birds[i];
        d = &sDescs[i];
        switch (m->state) {
        case Ostrich::STATE_WAIT:
            if (hit) {
                m->state = Ostrich::STATE_RUN;
            }
            break;
        case Ostrich::STATE_RUN:
            m->frame += 1.0f;
            if (m->frame > 25.0f) {
                float t = 1.0f - LUT_CosineDeg(90.0f * ((m->frame - 25.0f) / 155.0f));
                m->pos.x = t * (d->end.x - d->start.x) + d->start.x;
                m->pos.y = t * (d->end.y - d->start.y) + d->start.y;
                m->pos.z = t * (d->end.z - d->start.z) + d->start.z;
            }
            if (m->frame > 180.0f) {
                birds[i].state = Ostrich::STATE_GONE;
            }
            break;
        case Ostrich::STATE_GONE:
            if (!hit) {
                clCamera *cam = GetCourseScene3D();
                if (cam) {
                    Vec p, dir;
                    cam->GetEyePosition(&p);
                    PSVECSubtract(&d->start, &p, &p);
                    dir.x = cam->GetViewMatrix_Cached()[0][2];
                    dir.y = cam->GetViewMatrix_Cached()[1][2];
                    dir.z = cam->GetViewMatrix_Cached()[2][2];
                    if (PSVECDotProduct(&p, &dir) < 0.0f) {
                        birds[i].pos = d->start;
                        birds[i].rot = d->rot;
                        birds[i].state = Ostrich::STATE_WAIT;
                        birds[i].unused = 0.0f;
                        birds[i].frame = 0.0f;
                    }
                }
            }
            break;
        }
    }
}

void clDKOstrich::Draw() {
    Vec view;
    for (int i = 0; i < 2; ++i) {
        if (birds[i].state != Ostrich::STATE_GONE && Cull_SphereVisibleEx(&birds[i].pos, &view, 30.0f)) {
            HSD_JObjReqAnimAll(birds[i].joint, birds[i].frame);
            HSD_JObjAnimAll(birds[i].joint);
            JObjSetTranslate(birds[i].joint, &birds[i].pos);
            HSD_JObjSetRotationY(birds[i].joint, birds[i].rot);
            model->RenderJObjEx(birds[i].joint, 7);
        }
    }
}
