/* clMRAirShip (0x801869F8..0x80187754): the two airships (red and green)
 * over the Mario cup's course (MRA_airship_A/B/C.dat for the day, sunset (_tw) and night variants),
 * each flying a closed Bezier path through its own points with its lights
 * and propellers animated. Deferred generation emits these definitions in
 * reverse order. Class tables, RTTI records and name strings
 * are compiler-generated. */
#include "game/DegToRad.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/types/clMRAirShip_inlines.h"
#include "game/types/clMapEffectParts.h"
#include "game/types/math_fns.h"
#include "game/clGame.h"
#include "game/Cull_SphereInFrustum.h"
#include "game/types/operator_new.h"
#include "game/clNormal3D.h"
#include "game/types/clMRAirShip.h"

static inline void Midpoint(Vec &out, Vec &a, Vec &b) {
    out.x = 0.5f * (a.x + b.x);
    out.y = 0.5f * (a.y + b.y);
    out.z = 0.5f * (a.z + b.z);
}

inline void AirShipPathState::BlendEnds() {
    Midpoint(control[0], control[0], control[1]);
    Midpoint(control[2], control[1], control[2]);
}

struct AirShipPathDef {
    const char *ship, *nightLight, *propellerLeft, *propellerRight;
    const Vec *points;
    int count;
};
static const Vec sRedShipPath[12] = {
    {2690.0f, 210.0f, -845.0f},
    {2196.0f, 210.0f, -1750.0f},
    {1450.0f, 240.0f, -1915.0f},
    {675.0f, 240.0f, -1500.0f},
    {11.0f, 220.0f, -990.0f},
    {-348.0f, 220.0f, -264.0f},
    {-413.0f, 220.0f, 760.0f},
    {48.0f, 220.0f, 1672.0f},
    {877.0f, 220.0f, 1783.0f},
    {1578.0f, 220.0f, 1313.0f},
    {2100.0f, 210.0f, 760.0f},
    {2657.0f, 210.0f, 12.0f},
};
static const Vec sGreenShipPath[9] = {
    {-500.0f, 485.0f, -3600.0f},
    {-108.0f, 485.0f, -3100.0f},
    {540.0f, 485.0f, -3000.0f},
    {1280.0f, 485.0f, -2986.0f},
    {2120.0f, 485.0f, -3150.0f},
    {2470.0f, 485.0f, -3670.0f},
    {2110.0f, 485.0f, -4340.0f},
    {1297.0f, 485.0f, -4623.0f},
    {-440.0f, 485.0f, -4200.0f},
};

/* Airships, each on its own path. */
enum { AIRSHIPS = 2 };
static const AirShipPathDef sShipDefs[AIRSHIPS] = {
    {"MRA_red_joint", "MRA_nlight_red_joint", "MRA_npera_red_l_joint", "MRA_npera_red_r_joint", sRedShipPath, 12},
    {"MRA_green_joint", "MRA_nlight_green_joint", "MRA_npera_green_l_joint", "MRA_npera_green_r_joint", sGreenShipPath, 9}
};

inline const Vec *AirShipPathState::CyclicPoint(int count, int index) {
    if (index >= count) {
        index -= count;
    }
    return &points[index];
}
/* The MR airships: the model of the variant and the joints and path of
 * each ship. */
clMRAirShip::clMRAirShip() {
    DebugPrintf(" CreateMapEffect : clMRAirShip\n");
    object = 0;
    paths = 0;
    rotation = 0.0f;
    phase = 0.0f;
    phase2 = 0.0f;
    const char *name = 0;
    switch (g_courseVariantIdx) {
    case 0:
        name = "MRA_airship_A.dat";
        break;
    case 1:
        name = "MRA_airship_B.dat";
        break;
    case 2:
        name = "MRA_airship_C.dat";
        break;
    }
    if (!name) {
        return;
    }
    object = new clNormal3D(name, 0);
    paths = new AirShipPathState[AIRSHIPS];
    for (int i = 0; i < AIRSHIPS; i++) {
        const AirShipPathDef *def = &sShipDefs[i];
        paths[i].ship = object->ResolveJointByName(def->ship);
        paths[i].nightLight = object->ResolveJointByName(def->nightLight);
        paths[i].propellerLeft = object->ResolveJointByName(def->propellerLeft);
        paths[i].propellerRight = object->ResolveJointByName(def->propellerRight);
        paths[i].points = def->points;
        paths[i].count = def->count;
        paths[i].index = 0;
        paths[i].time = 0.0f;
        AirShipPathState *p = &paths[i];
        for (int control = 0; control < 3; control++) {
            p->control[control] = *p->CyclicPoint(p->count, p->index + control);
        }
        p->BlendEnds();
        paths[i].position = paths[i].control[0];
        paths[i].yaw = 0.0f;
    }
}

clMRAirShip::~clMRAirShip() {
    if (object) {
        delete object;
    }
    if (paths) {
        delete[] paths;
    }
    DebugPrintf(" DeleteMapEffect : clMRAirShip\n");
}

/* Flies each airship along its closed path, one segment every 300 frames:
 * a quadratic Bezier from the midpoint of points n and n+1 to the midpoint of
 * n+1 and n+2 with n+1 as its control point, so the segments join smoothly
 * and the ship never passes through the path points themselves. The ship
 * faces where it goes; the propellers turn 15 degrees a frame, and the night
 * light's two phases take 500 and 5000 frames. */
void clMRAirShip::Update() {
    if (object == 0 || paths == 0) {
        return;
    }
    for (int i = 0; i < AIRSHIPS; i++) {
        AirShipPathState *p = &paths[i];
        p->time += 1.0f / 300.0f;
        if (p->time > 1.0f) {
            p->time -= 1.0f;
            p->index++;
            if (p->index >= p->count) {
                p->index = 0;
            }
            p->control[0] = *p->CyclicPoint(p->count, p->index);
            p->control[1] = *p->CyclicPoint(p->count, p->index + 1);
            p->control[2] = *p->CyclicPoint(p->count, p->index + 2);
            p->BlendEnds();
        }
        Vec old = p->position;
        Vec delta;
        Curve_QuadBezier(&p->control[0], &p->control[1], &p->control[2], &p->position, p->time);
        PSVECSubtract(&p->position, &old, &delta);
        p->yaw = atan2f(delta.x, delta.z);
    }
    rotation += MTXDegToRad(15.0f);
    if (rotation >= MTXDegToRad(360.0f)) {
        rotation -= MTXDegToRad(360.0f);
    }
    phase += 0.002f;
    if (phase >= 1.0f) {
        phase -= 1.0f;
    }
    phase2 += 0.0002f;
    if (phase2 >= 1.0f) {
        phase2 -= 1.0f;
    }
}

inline void AirShipPathState::Swing(float swing, float turn) {
    HSD_JObj *joint = nightLight;
    if (joint) {
        HSD_JObjSetRotationX(joint, swing);
        HSD_JObjSetRotationY(nightLight, turn);
    }
}

/* Draws each airship whose 400-unit sphere (150 above the ship) is in view:
 * swings the night light up to 60 degrees each way and turns it once round
 * per 5000 frames, spins both propellers, then draws the ships' opaque parts
 * (pass mask 1) and after them the edged and translucent parts (6). */
void clMRAirShip::Draw() {
    unsigned char visible[AIRSHIPS];
    AirShipPathState *p;
    const AirShipPathState *renderPath;
    int i;
    HSD_JObj *joint;
    if (object == 0 || paths == 0) {
        return;
    }
    float swing = MTXDegToRad(60.0f) * LUT_SinDeg(360.0f * phase);
    float turn = MTXDegToRad(360.0f) * phase2;
    for (i = 0; i < AIRSHIPS; i++) {
        Vec probe;
        p = &paths[i];
        probe.x = p->position.x;
        probe.y = 150.0f + p->position.y;
        probe.z = p->position.z;
        if (Cull_SphereVisible(&probe, 400.0f)) {
            p->Swing(swing, turn);
            joint = p->propellerLeft;
            if (joint) {
                HSD_JObjSetRotationZ(joint, rotation);
            }
            joint = p->propellerRight;
            if (joint) {
                HSD_JObjSetRotationZ(joint, rotation);
            }
            visible[i] = 1;
        } else {
            visible[i] = 0;
        }
    }
    for (i = 0; i < AIRSHIPS; i++) {
        if (visible[i]) {
            p = &paths[i];
            joint = p->ship;
            if (joint) {
                HSD_JObjSetTranslate(joint, &p->position);
                HSD_JObjSetRotationY(p->ship, p->yaw);
                HSD_JObjDispAll(p->ship, 0, 1, 0);
            }
        }
    }
    for (i = 0; i < AIRSHIPS; i++) {
        if (visible[i]) {
            renderPath = &paths[i];
            joint = renderPath->ship;
            if (joint) {
                HSD_JObjSetTranslate(joint, &renderPath->position);
                HSD_JObjSetRotationY(renderPath->ship, renderPath->yaw);
                HSD_JObjDispAll(renderPath->ship, 0, 6, 0);
            }
        }
    }
}
