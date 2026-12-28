/* clMRAirShip (0x801869F8..0x80187754): the two airships (red and green)
 * over the Mario cup's course (MRA_airship_A/B/C.dat by course variant),
 * each flying a closed Bezier path through its own points with its lights
 * and propellers animated. Deferred generation emits these definitions in
 * reverse order. Class tables, RTTI records and name strings
 * are compiler-generated. */
#include "game/miyazakishare/DListUtil.h"
#include "game/types/clMRAirShip_inlines.h"
#include "game/types/clMapEffectParts.h"
extern "C" {
#include "game/clGame.h"
#include "game/Cull_SphereInFrustum.h"
#include "game/types/operator_new.h"
#include "game/clNormal3D.h"
}
#include "game/types/clMRAirShip.h"
struct AirShipPathDef {
    const char *joint[4];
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
    {{"MRA_red_joint", "MRA_nlight_red_joint", "MRA_npera_red_l_joint", "MRA_npera_red_r_joint"}, sRedShipPath, 12},
    {{"MRA_green_joint", "MRA_nlight_green_joint", "MRA_npera_green_l_joint", "MRA_npera_green_r_joint"}, sGreenShipPath, 9}
};
static inline const Vec *CyclicPoint(AirShipPathState *path, int count, int index) {
    if (index >= count) {
        index -= count;
    }
    return &path->points[index];
}
static inline void CopyPoint(Vec *dst, const Vec *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}
clMRAirShip::clMRAirShip() {
    int i;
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
    for (i = 0; i < AIRSHIPS; i++) {
        const AirShipPathDef *def = &sShipDefs[i];
        /* fakematch (unrolled): a loop over the four joints changes the code.
         * natural: `for (k = 0; k < 4; k++) paths[i].joint[k] = ResolveJointByName(object, def->joint[k]);` */
        paths[i].joint[0] = object->ResolveJointByName(def->joint[0]);
        paths[i].joint[1] = object->ResolveJointByName(def->joint[1]);
        paths[i].joint[2] = object->ResolveJointByName(def->joint[2]);
        paths[i].joint[3] = object->ResolveJointByName(def->joint[3]);
        paths[i].points = def->points;
        paths[i].count = def->count;
        paths[i].index = 0;
        paths[i].time = 0.0f;
        AirShipPathState *p = &paths[i];
        for (int control = 0; control < 3; control++) {
            const Vec *v = CyclicPoint(p, p->count, p->index + control);
            CopyPoint(&p->control[control], v);
        }
        p->control[0].x = 0.5f * (p->control[0].x + p->control[1].x);
        p->control[0].y = 0.5f * (p->control[0].y + p->control[1].y);
        p->control[0].z = 0.5f * (p->control[0].z + p->control[1].z);
        p->control[2].x = 0.5f * (p->control[1].x + p->control[2].x);
        p->control[2].y = 0.5f * (p->control[1].y + p->control[2].y);
        p->control[2].z = 0.5f * (p->control[1].z + p->control[2].z);
        CopyPoint(&paths[i].position, &paths[i].control[0]);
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
void clMRAirShip::Update() {
    int i;
    AirShipPathState *p;
    if (object == 0 || paths == 0) {
        return;
    }
    for (i = 0; i < AIRSHIPS; i++) {
        p = &paths[i];
        p->time += 0.0033333334140479565f;
        if (p->time > 1.0f) {
            p->time -= 1.0f;
            p->index++;
            if (p->index >= p->count) {
                p->index = 0;
            }
            {
                const Vec *v = CyclicPoint(p, p->count, p->index);
                p->control[0].x = v->x;
                p->control[0].y = v->y;
                p->control[0].z = v->z;
            }
            {
                const Vec *v = CyclicPoint(p, p->count, p->index + 1);
                p->control[1].x = v->x;
                p->control[1].y = v->y;
                p->control[1].z = v->z;
            }
            {
                const Vec *v = CyclicPoint(p, p->count, p->index + 2);
                p->control[2].x = v->x;
                p->control[2].y = v->y;
                p->control[2].z = v->z;
            }
            p->control[0].x = 0.5f * (p->control[0].x + p->control[1].x);
            p->control[0].y = 0.5f * (p->control[0].y + p->control[1].y);
            p->control[0].z = 0.5f * (p->control[0].z + p->control[1].z);
            p->control[2].x = 0.5f * (p->control[1].x + p->control[2].x);
            p->control[2].y = 0.5f * (p->control[1].y + p->control[2].y);
            p->control[2].z = 0.5f * (p->control[1].z + p->control[2].z);
        }
        Vec old = p->position;
        Vec delta;
        Curve_QuadBezier(&p->control[0], &p->control[1], &p->control[2], &p->position, p->time);
        PSVECSubtract(&p->position, &old, &delta);
        p->yaw = (float)atan2(delta.x, delta.z);
    }
    rotation += 0.2617993950843811f;
    if (rotation >= 6.2831854820251465f) {
        rotation -= 6.2831854820251465f;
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

static inline void SwingAirShipPathState(AirShipPathState *p, float swing, float turn) {
    HSD_JObj *joint = p->joint[1];
    if (joint) {
        HSD_JObjSetRotationX(joint, swing);
        HSD_JObjSetRotationY(p->joint[1], turn);
    }
}
/* Draws each airship whose 400-unit sphere (150 above its path point) is in
 * view: sets the swing and turn of joint 1 from the two phases and the
 * propeller spin (joints 2 and 3), then draws the ships' opaque parts
 * (pass mask 1) and after them the edged and translucent parts (6). */
void clMRAirShip::Draw() {
    unsigned char visible[AIRSHIPS];
    AirShipPathState *p;
    const AirShipPathState *renderPath;
    int i;
    HSD_JObj *joint;
    Vec probe;
    float swing, turn;
    if (object == 0 || paths == 0) {
        return;
    }
    swing = 1.0471975803375244f * LUT_Sin12Bit(360.0f * phase);
    turn = 6.2831854820251465f * phase2;
    for (i = 0; i < AIRSHIPS; i++) {
        p = &paths[i];
        probe.x = p->position.x;
        probe.y = 150.0f + p->position.y;
        probe.z = p->position.z;
        if (Cull_SphereVisible(&probe, 400.0f)) {
            SwingAirShipPathState(p, swing, turn);
            joint = p->joint[2];
            if (joint) {
                HSD_JObjSetRotationZ(joint, rotation);
            }
            joint = p->joint[3];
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
            joint = p->joint[0];
            if (joint) {
                HSD_JObjSetTranslate(joint, &p->position);
                HSD_JObjSetRotationY(p->joint[0], p->yaw);
                HSD_JObjDispAll(p->joint[0], 0, 1, 0);
            }
        }
    }
    for (i = 0; i < AIRSHIPS; i++) {
        if (visible[i]) {
            renderPath = &paths[i];
            joint = renderPath->joint[0];
            if (joint) {
                HSD_JObjSetTranslate(joint, &renderPath->position);
                HSD_JObjSetRotationY(renderPath->joint[0], renderPath->yaw);
                HSD_JObjDispAll(renderPath->joint[0], 0, 6, 0);
            }
        }
    }
}
