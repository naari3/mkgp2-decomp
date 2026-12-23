#include "game/objview/part_render_private.h"
extern "C" {
void Object_SetField8_AndDirty(clNormal3D *, float);
void Object_SetAnimBinding(clNormal3D *, Mtx, int);
void Object_DriveAnimMatrix(clNormal3D *);
}
#include "game/types/clMapEffectParts.h"

#include "game/types/clRBShootingStar.h"
extern "C" {
void MemoryManager_Free(void *);
void Object_DtorWithGXSync(void *, int);
void *AllocArray(unsigned long);
}
extern "C" { const char *g_shootingStarModelName = "shooting_star.dat"; const char *g_starDustModelName = "star_dust.dat"; }
const Vec3f kShootingStarPoints[12] = {
    { -112.0f, -112.0f, 0.0f },
    { -188.0f, -194.0f, 0.0f },
    { -258.0f, -268.0f, 0.0f },
    { -320.0f, -336.0f, 0.0f },
    { -380.0f, -400.0f, 0.0f },
    { -433.0f, -460.0f, 0.0f },
    { -484.0f, -520.0f, 0.0f },
    { -530.0f, -574.0f, 0.0f },
    { -570.0f, -622.0f, 0.0f },
    { -608.0f, -670.0f, 0.0f },
    { -632.0f, -704.0f, 0.0f },
    { -650.0f, -724.0f, 0.0f }
};

static inline HSD_JObj *child(HSD_JObj *p) { if (p == 0) return 0; return p->child; }
static inline HSD_JObj *next(HSD_JObj *p) { if (p == 0) return 0; return p->next; }
clRBShootingStar::clRBShootingStar(clNormal3D *root) {
    DebugPrintf(" CreateMapEffect : clRBShootingStar\n");
    model = 0; billboard = 0; count = 0; matrices = 0; particles = 0;
    delay = 0; randomIndex = 0; variationIndex = 0;
    HSD_JObj *joint = (HSD_JObj *)ResolveJointByName(root, "RB_road_rb_star_joint");
    count = 0;
    HSD_JObj *j;
    for (j = child(joint); j; j = next(j)) count++;
    if (count == 0) return;
    model = new clNormal3D(g_shootingStarModelName, 0);
    clNormal3D_SetScale(model, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    billboard = new clNormal3D(g_starDustModelName, 1);
    matrices = (ShootingStar *)AllocArray(count * sizeof(ShootingStar));
    int i;
    for (i = 0, j = child(joint); i < count && j; i++, j = next(j)) {
        matrices[i].age = (-1.0f);
        matrices[i].joint = j;
    }
    for (i = 0; i < count; i++) matrices[i].age = (-1.0f);
    particles = (StarSparkle *)AllocArray(60 * sizeof(StarSparkle));
    for (i = 0; i < 60; i++) particles[i].age = (-1.0f);
}

clRBShootingStar::~clRBShootingStar() {
    if (model) delete model;
    if (billboard) delete billboard;
    if (matrices) MemoryManager_Free(matrices);
    if (particles) MemoryManager_Free(particles);
    DebugPrintf(" DeleteMapEffect : clRBShootingStar\n");
}

extern "C" {
extern float g_randTable64[], g_randTable48[];
extern const Vec3f kShootingStarPoints[12];
void HSD_JObjSetupMatrixSub(HSD_JObj *);
}
static inline float variation(clRBShootingStar *o) {
    if (o->variationIndex >= 48) o->variationIndex = 0;
    return g_randTable48[o->variationIndex++];
}
static inline void setup(HSD_JObj *j) {
    if (!j) __assert("jobj.h", 0x47c, "jobj");
    if (j) {
        if (!j) __assert("jobj.h", 0x25d, "jobj");
        unsigned char dirty = 0;
        if (!(j->flags & 0x800000) && (j->flags & 0x40)) dirty = 1;
        if (dirty) HSD_JObjSetupMatrixSub(j);
    }
}
static inline void freeParticle(clRBShootingStar *o, StarSparkle *&out) {
    for (int i = 0; i < 60; i++) {
        if (o->particles[i].age < 0.0f) { out = &o->particles[i]; return; }
    }
    out = 0;
}
static inline void updateParticle(StarSparkle *q) {
    if (q->age < 0.0f) return;
    q->scale += q->speed;
    if (q->age < 10.0f) q->alpha = q->maxAlpha * (q->age / 10.0f);
    else q->alpha = q->maxAlpha - q->maxAlpha * ((q->age - 10.0f) / 30.0f);
    if ((q->age += 1.0f) > 40.0f) q->age = -1.0f;
}
static inline void initializeMatrix(clRBShootingStar *o, void *scene, int index) {
    HSD_JObj *joint;
    o->matrices[index].age = 0.0f;
    joint = o->matrices[index].joint;
    setup(joint);
    PSMTXScale(o->matrices[index].matrix, 1.0f + variation(o), 1.0f, 1.0f);
    PSMTXConcat(o->matrices[index].matrix, *CObj_GetProjMatrix_Cached(scene), o->matrices[index].matrix);
    o->matrices[index].matrix[0][3] = joint->mtx[0][3];
    o->matrices[index].matrix[1][3] = joint->mtx[1][3];
    o->matrices[index].matrix[2][3] = joint->mtx[2][3];
    o->delay = (int)(30.0f + 30.0f * variation(o));
}
static inline void updateMatrices(clRBShootingStar *o, int &i, unsigned int &matrixOffset) {
    unsigned int point;
    ShootingStar *p;
    StarSparkle *q;
    for (i = 0, matrixOffset = 0; i < o->count; matrixOffset += sizeof(ShootingStar), i++) {
        p = (ShootingStar *)((char *)o->matrices + matrixOffset);
        if (p->age < 0.0f) continue;
        if ((p->age += 1.0f) >= 89.0f) { p->age = -1.0f; continue; }
        if (p->age >= 20.0f) {
            point = ((int)(p->age - 20.0f)) >> 1;
            if (point < 12) {
                freeParticle(o, q);
                if (q) {
                    q->age = 0.0f;
                    q->scale = 0.0f;
                    q->alpha = 0.0f;
                    q->speed = 0.025f + 0.05f * variation(o);
                    q->maxAlpha = 0.5f + 0.5f * variation(o);
                    PSMTXMultVec(p->matrix, &kShootingStarPoints[point], &q->pos);
                }
            }
        }
    }
}
static inline void updateBillboards(clRBShootingStar *o) {
    int k;
    StarSparkle *q;
    unsigned int particleOffset;
    for (k = 0, particleOffset = 0; k < 60; particleOffset += sizeof(StarSparkle), k++) {
        q = (StarSparkle *)((char *)o->particles + particleOffset);
        updateParticle(q);
    }
}
void clRBShootingStar::Update() {
    clRBShootingStar *o = this;
    int index;
    int matrixIndex;
    unsigned int matrixOffset;
    void *scene;
    if (o->count == 0) return;
    if (o->delay > 0) o->delay--;
    else {
        if (o->randomIndex >= 64) o->randomIndex = 0;
        float random = g_randTable64[o->randomIndex++];
        index = (int)(o->count * random);
        if (-1.0f == o->matrices[index].age) {
            scene = GetCourseScene3D();
            initializeMatrix(o, scene, index);
        }
    }
    updateMatrices(o, matrixIndex, matrixOffset);
    updateBillboards(o);
}

void clRBShootingStar::Draw() {
    clRBShootingStar *o = this;
    int i;
    ShootingStar *p;
    StarSparkle *q;
    Mtx *view;
    Vec3f pos;
    if (o->count == 0) return;
    view = CObj_GetProjMatrix_Cached(GetCourseScene3D());
    for (i = 0; i < o->count; i++) {
        p = &o->matrices[i];
        if (!(p->age < 0.0f)) {
            pos.x = p->matrix[0][3];
            pos.y = p->matrix[1][3];
            pos.z = p->matrix[2][3];
            if (Cull_SphereVisible(&pos, 50.0f)) {
                Object_SetField8_AndDirty(o->model, p->age);
                Object_SetAnimBinding(o->model, p->matrix, 0);
                clNormal3D_Exec(o->model);
                Object_DriveAnimMatrix(o->model);
                Object_RenderJObjTree(o->model, 7);
            }
        }
    }
    GXChannel ch(Archive_GetRootJObj(o->billboard), HSD_JObjGetDObj(Archive_GetRootJObj(o->billboard)), 0x40000000, 1);
    Mtx m;
    for (i = 0; i < 60; i++) {
        q = &o->particles[i];
        /* regalloc_patterns 73: the age test spells the element out again, so
         * the address becomes a CSE temp that is coloured before the split
         * temp of the shared counter (q r30, i r29). */
        if (!(o->particles[i].age < 0.0f) && Cull_SphereVisible(&q->pos, 10.0f)) {
            PSMTXScale(m, q->scale, q->scale, q->scale);
            PSMTXConcat(m, *view, m);
            m[0][3] = q->pos.x;
            m[1][3] = q->pos.y;
            m[2][3] = q->pos.z;
            Object_SetColorAlphaOnly(o->billboard, q->alpha, 0);
            GXChannel_PushTransform(&ch, m);
        }
    }
}

