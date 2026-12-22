/* clWCBlossom: deferred generation, definitions in reverse address order.
 * The compiler emits the vtable, base list, RTTI records and class names. */
#include "game/ObjViewParticles_private.h"
#include "game/types/clMapEffectParts.h"
#include "game/types/clWCBlossom.h"
extern "C" {
void Object_DtorWithGXSync(void *, int);
void MemoryManager_Free(void *);
}
#ifndef __MWERKS__ /* the names other units use (tools/alias_census.py) */
#define kEmitters kBlossomEmitters
#endif
#ifdef __MWERKS__
static const ParticleEmitter kEmitters[7] = {
#else /* ObjViewParticles_private.h declares it without const */
ParticleEmitter kEmitters[7] = {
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
extern int g_courseVariantIdx;
extern void clNormal3D_SetFlags(clNormal3D *, unsigned int, int);
extern void *AllocArray(unsigned long);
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
    clNormal3D_SetFlags(model, 0x40000000, 0);
    directions = (ParticleDirection *)AllocArray(0x70);
    particles = (ObjParticle *)AllocArray(0x13B0);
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
void *GetCourseScene3D();
void CObj_GetEyePosition(void *, Vec3f *);
float PSVECSquareMag(const Vec3f *);
float Vec3_Dot(const Vec3f *, const Vec3f *);
void PSMTXMultVec(const Mtx, const Vec3f *, Vec3f *);
float LUT_Sin12Bit(float);
float LUT_CosineDeg(float);
float Saturate_Double(float, float, float);
}

static inline ObjParticle *FindFreeParticle(clWCBlossom *self) {
    for (ObjParticle *p = self->particles; p < self->particles + 70; p++) {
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
    clWCBlossom *self = this;
    void *scene = GetCourseScene3D();
    if (scene == 0) return;
    Vec3f camera;
    Vec3f delta;
    Mtx rotation;
    CObj_GetEyePosition(scene, &camera);
    for (int i = 0; i < 7; i++) {
        if (self->directions[i].cooldown > 0) {
            self->directions[i].cooldown--;
            continue;
        }
        Vec3_Subtract(&camera, &kBlossomEmitters[i].start, &delta);
        float distance = PSVECSquareMag(&delta);
        float facing = Vec3_Dot(&delta, &self->directions[i].direction);
        if (distance < 9000000.0f && facing >= 0.0f) {
            ObjParticle *p = FindFreeParticle(self);
            if (p != 0) {
                p->age = 0.0f;
                p->position.x = PositionRandom(self, 50.0f, -25.0f) + kBlossomEmitters[i].start.x;
                p->position.y = PositionRandom(self, 40.0f, -20.0f) + kBlossomEmitters[i].start.y;
                p->position.z = PositionRandom(self, 50.0f, -25.0f) + kBlossomEmitters[i].start.z;
                p->rotation.x = 0.0f;
                p->rotation.y = 0.0f;
                p->rotation.z = 0.0f;
                p->alpha = 1.0f;
                p->ageStep = VelocityRandom(self, 1.5f, 1.5f);
                p->velocity.x = p->ageStep * self->directions[i].direction.x;
                p->velocity.y = p->ageStep * self->directions[i].direction.y;
                p->velocity.z = p->ageStep * self->directions[i].direction.z;
                PSMTXRotRad(rotation, 'Y', VelocityRandom(self, 1.0f, -0.5f));
                PSMTXMultVec(rotation, &p->velocity, &p->velocity);
                p->spin.x = SpinRandom(self, 0.2f, -0.1f);
                p->spin.y = SpinRandom(self, 0.2f, -0.1f);
                p->spin.z = SpinRandom(self, 0.2f, -0.1f);
                p->sway = PhaseRandom(self, 1.0f, 0.0f);
                p->phase = PhaseRandom(self, 360.0f, 0.0f);
                p->phaseStep = PhaseRandom(self, 5.0f, 3.0f);
            }
            if (self->cooldownRandom >= 64) self->cooldownRandom = 0;
            self->directions[i].cooldown = (int)(3.0f * g_randTable64[self->cooldownRandom++] + 7.0f);
        }
    }
    for (ObjParticle *p = self->particles; p < self->particles + 70; p++) {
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

struct BlossomPetal {
    float active;
    Vec3f pos;
    float rx;
    float ry;
    float rz;
    float x1c;
    float alpha;
    unsigned char pad24[0x48 - 0x24];
};

extern "C" {
extern HSD_DObj *HSD_JObjGetDObj(HSD_JObj *jobj);
extern unsigned char Cull_SphereVisible(Vec3f *pos, float radius);
extern void PSMTXScale(Mtx m, float x, float y, float z);
extern void Object_SetColorAlphaOnly(void *model, float alpha, int idx);
extern void GXChannel_PushTransform(GXChannel *ch, Mtx m);
}

void clWCBlossom::Draw() {
    clWCBlossom *o = this;
    GXChannel ch(Archive_GetRootJObj(o->model), HSD_JObjGetDObj(Archive_GetRootJObj(o->model)), 0x40000000, 1);
    BlossomPetal *e;
    Mtx tmp;
    Mtx m;

    for (e = (BlossomPetal *)o->particles; e < (BlossomPetal *)o->particles + 70; e++) {
        if (-1.0f != e->active && Cull_SphereVisible(&e->pos, 6.0f)) {
            PSMTXScale(m, 0.6f, 0.6f, 0.6f);
            PSMTXRotRad(tmp, 'Z', e->rz);
            PSMTXConcat(m, tmp, m);
            PSMTXRotRad(tmp, 'X', e->rx);
            PSMTXConcat(m, tmp, m);
            PSMTXRotRad(tmp, 'Y', e->ry);
            PSMTXConcat(m, tmp, m);
            m[0][3] = e->pos.x;
            m[1][3] = e->pos.y;
            m[2][3] = e->pos.z;
            Object_SetColorAlphaOnly(o->model, e->alpha, 0);
            GXChannel_PushTransform(&ch, m);
        }
    }
}
