/* clMRPukupuku (0x8018791C..0x80187D2C): the three Cheep Cheeps
 * ("pukupuku", MRA_puku.dat) that leap out of the water by the Mario cup's
 * course on the long round, each along its own arc (g_pukupukuArcs) for 90
 * frames, wiggling, then under water for 60 frames before the next leap. Deferred emission
 * reverses these out-of-line definitions. */
#include "game/DegToRad.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/types/clMRPukupuku.h"
#include "game/types/Path.h"
#include "game/types/operator_new.h"
#include "game/types/math_fns.h"
#include "game/Debug.h"
#include "game/clNormal3D.h"
#include "game/Cull_SphereInFrustum.h"
struct clNormal3D;

extern const Path g_pukupukuArcs[3] = {
    { { 340.1803f, -408.622f, -3607.14f }, { 105.9669f, 12.6597f, -4003.29f }, { -79.0158f, -389.73f, -4383.93f } },
    { { 354.5148f, -408.463f, -4526.88f }, { 403.1689f, -49.6883f, -4071.17f }, { 442.1717f, -392.301f, -3610.22f } },
    { { 620.166f, -408.762f, -4532.42f }, { 723.8622f, -74.7206f, -4075.58f }, { 808.1324f, -393.497f, -3685.97f } }
};

clMRPukupuku::clMRPukupuku() {
    DebugPrintf(" CreateMapEffect : clMRPukupuku\n");
    model = 0;
    slots = 0;
    model = new clNormal3D("MRA_puku.dat", 0);
    if (model == 0) {
        return;
    }
    slots = new PukupukuPlacement[3];
    if (slots == 0) {
        return;
    }
    for (int i = 0; i < 3; i++) {
        slots[i].pos.x = 0.0f;
        slots[i].pos.y = 0.0f;
        slots[i].pos.z = 0.0f;
        slots[i].pitch = 0.0f;
        slots[i].yaw = 0.0f;
        slots[i].roll = 0.0f;
        slots[i].t = 0.0f;
        slots[i].timer = 0;
    }
}

clMRPukupuku::~clMRPukupuku() {
    if (model != 0) {
        delete model;
    }
    if (slots != 0) {
        delete[] slots;
    }
    DebugPrintf(" DeleteMapEffect : clMRPukupuku\n");
}

/* Each of the three Cheep Cheeps jumps along its arc over 90 frames, its
 * pitch going from -90 to +90 degrees and its heading wiggling 30
 * degrees each way six times, then waits 60 frames. The first leap starts
 * at once, from the start of the arc. */
void clMRPukupuku::Update() {
    if (slots == 0) {
        return;
    }
    for (int i = 0; i < 3; i++) {
        PukupukuPlacement *s = &slots[i];
        if (s->timer > 0 && --s->timer == 0) {
            s->t = 0.0f;
            s->pos = g_pukupukuArcs[i].p0;
        }
        if (s->timer == 0) {
            s->t += 1.0f / 90.0f;
            float ox = s->pos.x;
            float oz = s->pos.z;
            Curve_SinArcPoint(&g_pukupukuArcs[i].p0, &g_pukupukuArcs[i].p1, &g_pukupukuArcs[i].p2, &s->pos,
                              s->t);
            s->yaw = atan2f(s->pos.x - ox, s->pos.z - oz);
            s->pitch = MTXDegToRad(180.0f) * LookupSin(MTXDegToRad(90.0f) * s->t) - MTXDegToRad(90.0f);
            s->yaw += MTXDegToRad(30.0f) * LookupSin(6.0f * (MTXDegToRad(360.0f) * s->t));
            if (s->t > 1.0f) {
                s->timer = 60;
            }
        }
    }
}

/* Draws each Cheep Cheep that is out of the water and in view (a 20-unit
 * sphere), with its pitch, heading and roll. */
void clMRPukupuku::Draw() {
    if (slots == 0) {
        return;
    }
    for (int i = 0; i < 3; i++) {
        PukupukuPlacement *p = &slots[i];
        if (p->timer == 0 && Cull_SphereVisible(&p->pos, 20.0f)) {
            model->SetJObjPositionVec(&p->pos);
            model->SetJObjRotationX(p->pitch);
            model->SetJObjRotationY(p->yaw);
            model->SetJObjRotationZ(p->roll);
            model->RenderJObjTree(7);
        }
    }
}
