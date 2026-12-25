/* clWCBlossom: deferred generation, definitions in reverse address order.
 * The compiler emits the vtable, base list, RTTI records and class names. */
#include "game/miyazakishare/DListUtil.h"
#include "game/Scene3D.h"
#include "game/mapobject/mapobject.h"
#include "game/types/clMapEffectParts.h"
#include "game/types/clWCBlossom.h"
extern "C" {
/* a .rodata table (symbols.txt) no source file defines yet */
extern struct BlossomEmitter kBlossomEmitters[7];
#include "game/clNormal3D.h"
#include "game/MemoryManager_Alloc.h"
}
#ifndef __MWERKS__ /* the names other units use (tools/alias_census.py) */
#define kEmitters kBlossomEmitters
#endif
#ifdef __MWERKS__
static const BlossomEmitter kEmitters[7] = {
#else /* declared above without const */
BlossomEmitter kEmitters[7] = {
#endif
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
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
extern void Vec3_Normalize(const Vec3f *, Vec3f *);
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
    case 0: model = new clNormal3D("ef_cherryblossom.dat", 1); break;
    case 1: model = new clNormal3D("ef_cherryblossom_night.dat", 1); break;
    case 2: model = new clNormal3D("ef_cherryblossom_dawn.dat", 1); break;
    default: model = new clNormal3D("ef_cherryblossom.dat", 1); break;
    }
    model->SetFlags(0x40000000, 0);
    directions = (BlossomWind *)AllocArray(0x70);
    particles = (BlossomPetal *)AllocArray(0x13B0);
    for (i = 0; i < 7; i++) {
        Vec3_Subtract(&kEmitters[i].end, &kEmitters[i].start, &directions[i].direction);
        Vec3_Normalize(&directions[i].direction, &directions[i].direction);
        directions[i].cooldown = 0;
    }
    for (i = 0; i < 70; i++) {
        particles[i].age = -1.0f;
    }
}

clWCBlossom::~clWCBlossom() {
    delete model;
    MemoryManager_Free(directions);
    MemoryManager_Free(particles);
    DebugPrintf(" DeleteMapEffect : clWCBlossom\n");
}

extern "C" {
/* SDK and C library prototypes; see the note above */
float PSVECSquareMag(const Vec3f *);
float Vec3_Dot(const Vec3f *, const Vec3f *);
void PSMTXMultVec(const Mtx, const Vec3f *, Vec3f *);
float Saturate_Double(float, float, float);
}

static inline BlossomPetal *FindFreeParticle(clWCBlossom *self) {
    for (BlossomPetal *p = self->particles; p < self->particles + 70; p++) {
        if (-1.0f == p->age) return p;
    }
    return 0;
}
static inline float PositionRandom(clWCBlossom *self, float scale, float base) {
    if (self->positionRandom >= 64) self->positionRandom = 0;
    return scale * g_randTable64[self->positionRandom++] + base;
}

static inline float VelocityRandom(clWCBlossom *self, float scale, float base) {
    if (self->velocityRandom >= 48) self->velocityRandom = 0;
    return scale * g_randTable48[self->velocityRandom++] + base;
}

static inline float SpinRandom(clWCBlossom *self, float scale, float base) {
    if (self->spinRandom >= 48) self->spinRandom = 0;
    return scale * g_randTable48[self->spinRandom++] + base;
}

static inline float PhaseRandom(clWCBlossom *self, float scale, float base) {
    if (self->phaseRandom >= 48) self->phaseRandom = 0;
    return scale * g_randTable48[self->phaseRandom++] + base;
}

void clWCBlossom::Update() {
    clCamera *scene = GetCourseScene3D();
    if (scene == 0) return;
    Vec3f camera;
    Vec3f delta;
    Mtx rotation;
    CObj_GetEyePosition(scene, &camera);
    for (int i = 0; i < 7; i++) {
        if (this->directions[i].cooldown > 0) {
            this->directions[i].cooldown--;
            continue;
        }
        Vec3_Subtract(&camera, &kBlossomEmitters[i].start, &delta);
        float distance = PSVECSquareMag(&delta);
        float facing = Vec3_Dot(&delta, &this->directions[i].direction);
        if (distance < 9000000.0f && facing >= 0.0f) {
            BlossomPetal *p = FindFreeParticle(this);
            if (p != 0) {
                p->age = 0.0f;
                p->position.x = PositionRandom(this, 50.0f, -25.0f) + kBlossomEmitters[i].start.x;
                p->position.y = PositionRandom(this, 40.0f, -20.0f) + kBlossomEmitters[i].start.y;
                p->position.z = PositionRandom(this, 50.0f, -25.0f) + kBlossomEmitters[i].start.z;
                p->rotation.x = 0.0f;
                p->rotation.y = 0.0f;
                p->rotation.z = 0.0f;
                p->alpha = 1.0f;
                p->ageStep = VelocityRandom(this, 1.5f, 1.5f);
                p->velocity.x = p->ageStep * this->directions[i].direction.x;
                p->velocity.y = p->ageStep * this->directions[i].direction.y;
                p->velocity.z = p->ageStep * this->directions[i].direction.z;
                PSMTXRotRad(rotation, 'Y', VelocityRandom(this, 1.0f, -0.5f));
                PSMTXMultVec(rotation, &p->velocity, &p->velocity);
                p->spin.x = SpinRandom(this, 0.2f, -0.1f);
                p->spin.y = SpinRandom(this, 0.2f, -0.1f);
                p->spin.z = SpinRandom(this, 0.2f, -0.1f);
                p->sway = PhaseRandom(this, 1.0f, 0.0f);
                p->phase = PhaseRandom(this, 360.0f, 0.0f);
                p->phaseStep = PhaseRandom(this, 5.0f, 3.0f);
            }
            if (this->cooldownRandom >= 64) this->cooldownRandom = 0;
            this->directions[i].cooldown = (int)(3.0f * g_randTable64[this->cooldownRandom++] + 7.0f);
        }
    }
    for (BlossomPetal *p = this->particles; p < this->particles + 70; p++) {
        if (-1.0f != p->age) {
            PSVECAdd(&p->position, &p->velocity, &p->position);
            PSVECAdd(&p->rotation, &p->spin, &p->rotation);
            p->position.x = p->sway * LUT_Sin12Bit(p->phase) + p->position.x;
            p->position.z = p->sway * LUT_CosineDeg(p->phase) + p->position.z;
            p->phase = p->phase + p->phaseStep;
            p->age = p->age + p->ageStep;
            if (p->age < 30.0f) {
                p->alpha = Saturate_Double(0.03f * p->age, 0.0f, 1.0f);
            } else {
                p->alpha = Saturate_Double(1.0f - 0.016666668f * (p->age - 300.0f), 0.0f, 1.0f);
            }
            if (p->alpha <= 0.0f) p->age = -1.0f;
        }
    }
}

typedef struct HSD_DObj HSD_DObj;

#include "game/types/GXChannel.h"

extern "C" {
#include "sysdolphin/baselib/jobj.h"
#include "game/Cull_SphereInFrustum.h"
/* SDK and C library prototypes; see the note above */
extern void PSMTXScale(Mtx m, float x, float y, float z);
struct clNormal3D;
}

void clWCBlossom::Draw() {
    clWCBlossom *o = this;
    GXChannel ch(Archive_GetRootJObj(o->model), HSD_JObjGetDObj(Archive_GetRootJObj(o->model)), 0x40000000, 1);
    BlossomPetal *e;
    Mtx tmp;
    Mtx m;

    for (e = o->particles; e < o->particles + 70; e++) {
        if (-1.0f != e->age && Cull_SphereVisible(&e->position, 6.0f)) {
            PSMTXScale(m, 0.6f, 0.6f, 0.6f);
            PSMTXRotRad(tmp, 'Z', e->rotation.z);
            PSMTXConcat(m, tmp, m);
            PSMTXRotRad(tmp, 'X', e->rotation.x);
            PSMTXConcat(m, tmp, m);
            PSMTXRotRad(tmp, 'Y', e->rotation.y);
            PSMTXConcat(m, tmp, m);
            m[0][3] = e->position.x;
            m[1][3] = e->position.y;
            m[2][3] = e->position.z;
            Object_SetColorAlphaOnly(o->model, e->alpha, 0);
            ch.PushTransform(m);
        }
    }
}
