/* clWCBlossom (0x80196028..0x80196AA0): the cherry blossom petals blowing
 * across the Wario cup's course (ef_cherryblossom.dat, or the night and dawn
 * versions by course variant), sent from seven emitters along their wind
 * directions. Deferred generation, definitions in reverse address order. The compiler emits the vtable, base list, RTTI
 * records and class names. */
#include "game/Clamp.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/types/clCamera.h"
#include "game/Scene3D.h"
#include "game/mapobject/mapobject.h"
#include "game/types/clMapEffectParts.h"
#include "game/types/clWCBlossom.h"
extern "C" {
#include "game/clNormal3D.h"
#include "game/types/operator_new.h"
}
/* Petals in the particles array. */
enum { BLOSSOM_PETALS = 70 };
/* Emitters (kBlossomEmitters) and their winds. */
enum { BLOSSOM_EMITTERS = 7 };
/* The lines petals start from. */
static const BlossomEmitter kBlossomEmitters[BLOSSOM_EMITTERS] = {
    {{222.0f, 130.0f, -1600.0f}, {100.0f, 70.0f, -1700.0f}},
    {{222.0f, 130.0f, -1300.0f}, {100.0f, 70.0f, -1300.0f}},
    {{222.0f, 130.0f, -998.0f}, {100.0f, 70.0f, -900.0f}},
    {{450.0f, 290.0f, -1482.0f}, {220.0f, 250.0f, -1480.0f}},
    {{450.0f, 290.0f, -1104.0f}, {220.0f, 250.0f, -1100.0f}},
    {{1136.0f, 290.0f, -1432.0f}, {1300.0f, 250.0f, -1380.0f}},
    {{1018.0f, 290.0f, -1074.0f}, {1200.0f, 200.0f, -1000.0f}}
};

extern "C" {
#include "game/clGame.h"
#include "game/types/mtx_fns.h"
}
clWCBlossom::clWCBlossom() {
    int i;
    DebugPrintf(" CreateMapEffect : clWCBlossom\n");
    model = 0;
    directions = 0;
    particles = 0;
    positionRandom = 0;
    spinRandom = 0;
    phaseRandom = 0;
    cooldownRandom = 0;
    velocityRandom = 0;
    switch (g_courseVariantIdx) {
    case 0:
        model = new clNormal3D("ef_cherryblossom.dat", 1);
        break;
    case 1:
        model = new clNormal3D("ef_cherryblossom_night.dat", 1);
        break;
    case 2:
        model = new clNormal3D("ef_cherryblossom_dawn.dat", 1);
        break;
    default:
        model = new clNormal3D("ef_cherryblossom.dat", 1);
        break;
    }
    model->SetFlags(0x40000000, 0);
    directions = new BlossomWind[BLOSSOM_EMITTERS];
    particles = new BlossomPetal[BLOSSOM_PETALS];
    for (i = 0; i < BLOSSOM_EMITTERS; i++) {
        PSVECSubtract(&kBlossomEmitters[i].end, &kBlossomEmitters[i].start, &directions[i].direction);
        PSVECNormalize(&directions[i].direction, &directions[i].direction);
        directions[i].cooldown = 0;
    }
    for (i = 0; i < BLOSSOM_PETALS; i++) {
        particles[i].age = -1.0f;
    }
}

clWCBlossom::~clWCBlossom() {
    delete model;
    delete[] directions;
    delete[] particles;
    DebugPrintf(" DeleteMapEffect : clWCBlossom\n");
}

inline BlossomPetal *clWCBlossom::FindFreeParticle() {
    for (BlossomPetal *p = this->particles; p < this->particles + BLOSSOM_PETALS; p++) {
        if (-1.0f == p->age) {
            return p;
        }
    }
    return 0;
}
inline float clWCBlossom::PositionRandom(float scale, float base) {
    if (this->positionRandom >= 64) {
        this->positionRandom = 0;
    }
    return scale * g_randTable64[this->positionRandom++] + base;
}

inline float clWCBlossom::VelocityRandom(float scale, float base) {
    if (this->velocityRandom >= 48) {
        this->velocityRandom = 0;
    }
    return scale * g_randTable48[this->velocityRandom++] + base;
}

inline float clWCBlossom::SpinRandom(float scale, float base) {
    if (this->spinRandom >= 48) {
        this->spinRandom = 0;
    }
    return scale * g_randTable48[this->spinRandom++] + base;
}

inline float clWCBlossom::PhaseRandom(float scale, float base) {
    if (this->phaseRandom >= 48) {
        this->phaseRandom = 0;
    }
    return scale * g_randTable48[this->phaseRandom++] + base;
}

/* Each emitter within 3000 units of the camera, with the camera on its
 * downwind side, releases a petal every 7 to 10 frames, sent along the
 * wind turned by up to half a radian. The 70 petals drift, spin and sway;
 * their age grows by their speed, they fade in to age 30 and out from age
 * 300 to 360, and then are free again. */
void clWCBlossom::Update() {
    clCamera *scene = GetCourseScene3D();
    if (scene == 0) {
        return;
    }
    Vec camera;
    Vec delta;
    Mtx rotation;
    scene->GetEyePosition(&camera);
    for (int i = 0; i < BLOSSOM_EMITTERS; i++) {
        if (this->directions[i].cooldown > 0) {
            this->directions[i].cooldown--;
            continue;
        }
        PSVECSubtract(&camera, &kBlossomEmitters[i].start, &delta);
        float distance = PSVECSquareMag(&delta);
        float facing = PSVECDotProduct(&delta, &this->directions[i].direction);
        if (distance < 9000000.0f && facing >= 0.0f) {
            BlossomPetal *p = FindFreeParticle();
            if (p != 0) {
                p->age = 0.0f;
                p->position.x = PositionRandom(50.0f, -25.0f) + kBlossomEmitters[i].start.x;
                p->position.y = PositionRandom(40.0f, -20.0f) + kBlossomEmitters[i].start.y;
                p->position.z = PositionRandom(50.0f, -25.0f) + kBlossomEmitters[i].start.z;
                p->rotation.x = 0.0f;
                p->rotation.y = 0.0f;
                p->rotation.z = 0.0f;
                p->alpha = 1.0f;
                p->ageStep = VelocityRandom(1.5f, 1.5f);
                p->velocity.x = p->ageStep * this->directions[i].direction.x;
                p->velocity.y = p->ageStep * this->directions[i].direction.y;
                p->velocity.z = p->ageStep * this->directions[i].direction.z;
                PSMTXRotRad(rotation, 'Y', VelocityRandom(1.0f, -0.5f));
                PSMTXMultVec(rotation, &p->velocity, &p->velocity);
                p->spin.x = SpinRandom(0.2f, -0.1f);
                p->spin.y = SpinRandom(0.2f, -0.1f);
                p->spin.z = SpinRandom(0.2f, -0.1f);
                p->sway = PhaseRandom(1.0f, 0.0f);
                p->phase = PhaseRandom(360.0f, 0.0f);
                p->phaseStep = PhaseRandom(5.0f, 3.0f);
            }
            if (this->cooldownRandom >= 64) {
                this->cooldownRandom = 0;
            }
            this->directions[i].cooldown = (int)(3.0f * g_randTable64[this->cooldownRandom++] + 7.0f);
        }
    }
    for (BlossomPetal *p = this->particles; p < this->particles + BLOSSOM_PETALS; p++) {
        if (-1.0f != p->age) {
            PSVECAdd(&p->position, &p->velocity, &p->position);
            PSVECAdd(&p->rotation, &p->spin, &p->rotation);
            p->position.x = p->sway * LUT_Sin12Bit(p->phase) + p->position.x;
            p->position.z = p->sway * LUT_CosineDeg(p->phase) + p->position.z;
            p->phase = p->phase + p->phaseStep;
            p->age = p->age + p->ageStep;
            if (p->age < 30.0f) {
                p->alpha = Saturate<float>(0.03f * p->age, 0.0f, 1.0f);
            } else {
                p->alpha = Saturate<float>(1.0f - 0.016666668f * (p->age - 300.0f), 0.0f, 1.0f);
            }
            if (p->alpha <= 0.0f) {
                p->age = -1.0f;
            }
        }
    }
}

typedef struct HSD_DObj HSD_DObj;

#include "game/types/GXChannel.h"

extern "C" {
#include "sysdolphin/baselib/jobj.h"
#include "game/Cull_SphereInFrustum.h"
struct clNormal3D;
}

void clWCBlossom::Draw() {
    GXChannel ch(model->GetRootJObj(), HSD_JObjGetDObj(model->GetRootJObj()), 0x40000000, 1);
    BlossomPetal *e;
    Mtx rot;
    Mtx m;

    for (e = particles; e < particles + BLOSSOM_PETALS; e++) {
        if (-1.0f != e->age && Cull_SphereVisible(&e->position, 6.0f)) {
            PSMTXScale(m, 0.6f, 0.6f, 0.6f);
            PSMTXRotRad(rot, 'Z', e->rotation.z);
            PSMTXConcat(m, rot, m);
            PSMTXRotRad(rot, 'X', e->rotation.x);
            PSMTXConcat(m, rot, m);
            PSMTXRotRad(rot, 'Y', e->rotation.y);
            PSMTXConcat(m, rot, m);
            m[0][3] = e->position.x;
            m[1][3] = e->position.y;
            m[2][3] = e->position.z;
            model->SetColorAlphaOnly(e->alpha, 0);
            ch.PushTransform(m);
        }
    }
}
