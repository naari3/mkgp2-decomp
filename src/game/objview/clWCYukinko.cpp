/* clWCYukinko (0x80197F24..0x80198ABC): the snow spirits ("yukinko") by
 * the Wario cup's course, two on the short course and four on the long one
 * (map_chara_yukinko_short/long_A/B/C.dat by variant), with particles
 * blown from their mouth joint. Deferred definitions follow reverse target
 * address order. The compiler owns the class vtable, base list, RTTI
 * and type names. */
#include "game/mapeffect/WeatherSystem.h"
#include "game/DemoKartScene.h"
#include "game/types/clCamera.h"
#include "game/Scene3D.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/types/size_t.h"
#include "game/types/HSD_JObj.h"
#include "game/types/Vec.h"
#include "game/types/clNormal3D.h"
#include "game/types/clMapEffectParts.h"
#include "game/types/operator_new.h"
#include "game/types/MtxTypes.h"
struct HSD_DObj;
#include "game/types/GXChannel.h"
struct YukinkoEntry {
    clNormal3D *model;
    HSD_JObj *scrollJoint, *sourceJoint;
    int delay;
};
struct YukinkoParticle {
    float scale, growth, alpha;
    Vec velocity, pos, xAxis, yAxis, zAxis;
};
struct Obj987Position { Vec pos; float yaw; };
#include "game/types/clWCYukinko.h"
typedef clWCYukinko Owner;
extern "C" {
#include "game/clGame.h"
#include "game/clNormal3D.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/types/mtx_fns.h"
#include "game/Cull_SphereInFrustum.h"
#include "game/Debug.h"
#include "game/types/operator_new.h"
/* An SDK or C library function that no game header declares. */
}
// Original shared pool: short/long placements, origin, type names and resources.
static const Obj987Position sShortPositions[2] = {
    {{973.456787109375f, 447.79998779296875f, -2931.159912109375f}, -0.5060005784034729f},
    {{1366.4639892578125f, 447.79998779296875f, -2712.1298828125f}, -0.5060005784034729f},
};
static const Obj987Position sLongPositions[4] = {
    {{928.9713134765625f, 463.651611328125f, -2973.179931640625f}, -0.5152333974838257f},
    {{2680.0f, 295.0f, -3675.0f}, -9.155996322631836f},
    {{3530.0f, 190.0f, -3650.0f}, -9.805992126464844f},
    {{3750.0f, 63.0f, -2830.179931640625f}, 0.9075711965560913f},
};
// Shared origin used by the nearest-particle calculation in Update__11clWCYukinkoFv.

clWCYukinko::clWCYukinko() {
    int i;
    const char *resource;
    const Obj987Position *positions;
    DebugPrintf(" CreateMapEffect : clWCYukinko\n");
    items = 0;
    count = 0;
    model = 0;
    particles = 0;
    delayIndex = 0;
    scaleIndex = 0;
    velocityIndex = 0;
    resource = 0;
    if (g_longRoundFlag == 0) {
        switch (g_courseVariantIdx) {
        case 0:
            resource = "map_chara_yukinko_short_A.dat";
            break;
        case 1:
            resource = "map_chara_yukinko_short_B.dat";
            break;
        case 2:
            resource = "map_chara_yukinko_short_C.dat";
            break;
        }
        positions = sShortPositions;
        count = 2;
    } else {
        switch (g_courseVariantIdx) {
        case 0:
            resource = "map_chara_yukinko_long_A.dat";
            break;
        case 1:
            resource = "map_chara_yukinko_long_B.dat";
            break;
        case 2:
            resource = "map_chara_yukinko_long_C.dat";
            break;
        }
        positions = sLongPositions;
        count = 4;
    }
    if (resource == 0 || positions == 0 || count <= 0) {
        return;
    }
    items = new YukinkoEntry[count];
    for (i = 0; i < count; i++) {
        items[i].model = new clNormal3D(resource, 0);
        items[i].model->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
        items[i].model->SetJObjPositionVec(&positions[i].pos);
        items[i].model->SetJObjRotationY(positions[i].yaw);
        items[i].scrollJoint = items[i].model->ResolveJointByName("map_chara_uv_effect_joint");
        items[i].sourceJoint = items[i].model->ResolveJointByName("map_chara_mouth_joint");
        items[i].delay = 0;
    }
    model = new clNormal3D("ef_snowmark.dat", 1);
    particles = new YukinkoParticle[60];
    for (i = 0; i < 60; i++) {
        particles[i].alpha = -1.0f;
    }
}

clWCYukinko::~clWCYukinko() {
    int i;
    if (count != 0) {
        for (i = 0; i < count; i++) {
            delete items[i].model;
        }
        delete[] items;
    }
    delete model;
    delete[] particles;
    SoundMgr_Stop(0x2d);
    DebugPrintf(" DeleteMapEffect : clWCYukinko\n");
}

static inline float NextScale(Owner *o) {
    if (o->scaleIndex >= 48) {
        o->scaleIndex = 0;
    }
    return g_randTable48[o->scaleIndex++];
}
static inline float NextVelocity(Owner *o) {
    if (o->velocityIndex >= 64) {
        o->velocityIndex = 0;
    }
    return g_randTable64[o->velocityIndex++];
}
static inline float NextDelay(Owner *o) {
    if (o->delayIndex >= 64) {
        o->delayIndex = 0;
    }
    return g_randTable64[o->delayIndex++];
}
static inline YukinkoParticle *FindFree(Owner *o) {
    int i;
    for (i = 0; i < 60; i++) {
        if (-1.0f == o->particles[i].alpha) {
            return &o->particles[i];
        }
    }
    return 0;
}
#include "game/JObjInline.h"

/* A particle at joint j's position, moving in j's frame (z forward at 10
 * a frame at first, random x and y drift), at a random size that keeps
 * growing. */
static inline void Spawn(Owner *o, YukinkoParticle *p, HSD_JObj *j) {
    if (j == 0) {
        __assert("jobj.h", 0x47C, "jobj");
    }
    if (j != 0 && HSD_JObjMtxIsDirty(j)) {
        HSD_JObjSetupMatrixSub(j);
    }
    p->pos.x = j->mtx[0][3];
    p->pos.y = j->mtx[1][3];
    p->pos.z = j->mtx[2][3];
    p->xAxis.x = j->mtx[0][0];
    p->xAxis.y = j->mtx[1][0];
    p->xAxis.z = j->mtx[2][0];
    p->yAxis.x = j->mtx[0][1];
    p->yAxis.y = j->mtx[1][1];
    p->yAxis.z = j->mtx[2][1];
    p->zAxis.x = -j->mtx[0][2];
    p->zAxis.y = j->mtx[1][2];
    p->zAxis.z = -j->mtx[2][2];
    p->scale = 1.0f + NextScale(o);
    {
        float r = NextScale(o);
        p->growth = 0.05f * r + 0.05f;
    }
    p->alpha = 1.0f;
    p->velocity.x = 4.0f * NextVelocity(o) - 2.0f;
    p->velocity.y = 2.0f * NextVelocity(o) - 1.0f;
    p->velocity.z = 10.0f;
}
static inline void UpdateParticle(YukinkoParticle *p) {
    if (-1.0f != p->alpha) {
        p->pos.x += p->xAxis.x * p->velocity.x + p->yAxis.x * p->velocity.y + p->zAxis.x * p->velocity.z;
        p->pos.y += p->xAxis.y * p->velocity.x + p->yAxis.y * p->velocity.y + p->zAxis.y * p->velocity.z;
        p->pos.z += p->xAxis.z * p->velocity.x + p->yAxis.z * p->velocity.y + p->zAxis.z * p->velocity.z;
        p->scale += p->growth;
        p->velocity.z -= 0.2f;
        if (p->velocity.z < 5.0f) {
            p->alpha = 0.2f * p->velocity.z;
            if (p->velocity.z < 0.0f) {
                p->alpha = -1.0f;
            }
        }
    }
}
/* Scrolls each spirit's texture, and while the camera is within 1500 units
 * blows a particle from its mouth every 2-7 frames. Sound 0x2D loops at the
 * nearest spirit. Then the 60 particles move on. */
void clWCYukinko::Update() {
    YukinkoParticle *p;
    int i;
    YukinkoEntry *entry;
    Vec eye, pos, diff;
    float nearestDist, distance;
    if (count != 0) {
        GetCourseScene3D()->GetEyePosition(&eye);
        nearestDist = -1.0f;
        Vec nearest = { 0.0f, 0.0f, 0.0f };
        for (i = 0; i < count; i++) {
            entry = &items[i];
            entry->model->GetJObjPositionVec(&pos);
            PSVECSubtract(&eye, &pos, &diff);
            distance = PSVECSquareMag(&diff);
            if (nearestDist < 0.0f || distance < nearestDist) {
                nearestDist = distance;
                nearest.x = pos.x;
                nearest.y = pos.y;
                nearest.z = pos.z;
            }
            if (entry->scrollJoint != 0) {
                JObjTree_TranslateTObjs(entry->scrollJoint, 0.0f, 0.1f);
            }
            if (entry->delay != 0) {
                entry->delay--;
            } else {
                if (entry->sourceJoint != 0 && distance < 2250000.0f) {
                    p = FindFree(this);
                    if (p != 0) {
                        Spawn(this, p, entry->sourceJoint);
                    }
                }
                entry->delay = (int)(5.0f * NextDelay(this)) + 2;
            }
        }
        if (!SoundMgr_IsActive(0x2D)) {
            SoundMgr_PlaySE(0x2D);
        }
        SoundMgr_SetPos(0x2D, &nearest);
        for (i = 0; i < 60; i++) {
            UpdateParticle(&particles[i]);
        }
    }
}

static inline void DrawParticles(Owner *o, float (*view)[4], int &i) {
    YukinkoParticle *p;
    GXChannel ch(o->model->GetRootJObj(), HSD_JObjGetDObj(o->model->GetRootJObj()), 0x40000000, 1);
    Mtx m;
    for (i = 0; i < 60; i++) {
        p = &o->particles[i];
        if (-1.0f != p->alpha && Cull_SphereVisible(&p->pos, 5.0f)) {
            PSMTXScale(m, p->scale, p->scale, p->scale);
            PSMTXConcat(m, view, m);
            m[0][3] = p->pos.x;
            m[1][3] = p->pos.y;
            m[2][3] = p->pos.z;
            o->model->SetColorAlphaOnly(p->alpha, 0);
            ch.PushTransform(m);
        }
    }
}

/* Draws each spirit whose point 40 above it is in view (radius 100) and
 * advances its animation only within 1500 units of depth; then the live
 * particles, scaled and faded. */
void clWCYukinko::Draw() {
    int i;
    float(*view)[4];
    YukinkoEntry *items;
    Vec pos;
    Vec projected;
    if (count != 0) {
        view = GetCourseScene3D()->GetProjMatrix_Cached();
        for (i = 0; i < count; i++) {
            items = this->items;
            items[i].model->GetJObjPositionVec(&pos);
            pos.y += 40.0f;
            if (Cull_SphereVisibleEx(&pos, &projected, 100.0f)) {
                if (projected.z > (-1500.0f)) {
                    items[i].model->Exec();
                }
                items[i].model->RenderJObjTree(7);
            }
        }
        DrawParticles(this, view, i);
    }
}
