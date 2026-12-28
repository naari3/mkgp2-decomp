/* clRBShootingStar (0x8018E538..0x8018F088): the shooting stars of the
 * Rainbow Road course. Every 30 to 60 frames a random child of
 * RB_road_rb_star_joint that is not already falling launches a star
 * (shooting_star.dat) that lives 89 frames. From frame 20 to 43 it drops a
 * star_dust sparkle each frame, two at each of the 12 kShootingStarPoints
 * (60 sparkles at most), and each sparkle fades in for 10 frames and out over
 * 30. */
#include "game/objview/part_render_private.h"
#include "game/types/clCamera.h"
#include "game/JObjTree.h"
#include "game/miyazakishare/DListUtil.h"
extern "C" {
#include "game/clNormal3D.h"
}
#include "game/types/clMapEffectParts.h"

#include "game/types/clRBShootingStar.h"
extern "C" {
#include "game/MemoryManager_Alloc.h"
}
extern "C" { const char *g_shootingStarModelName = "shooting_star.dat"; const char *g_starDustModelName = "star_dust.dat"; }
const Vec kShootingStarPoints[12] = {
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

clRBShootingStar::clRBShootingStar(clNormal3D *root) {
    DebugPrintf(" CreateMapEffect : clRBShootingStar\n");
    model = 0;
    billboard = 0;
    count = 0;
    matrices = 0;
    particles = 0;
    delay = 0;
    randomIndex = 0;
    variationIndex = 0;
    HSD_JObj *joint = root->ResolveJointByName("RB_road_rb_star_joint");
    count = 0;
    HSD_JObj *j;
    for (j = JObjChild(joint); j; j = JObjNext(j)) {
        count++;
    }
    if (count == 0) {
        return;
    }
    model = new clNormal3D(g_shootingStarModelName, 0);
    model->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    billboard = new clNormal3D(g_starDustModelName, 1);
    matrices = (ShootingStar *)AllocArray(count * sizeof(ShootingStar));
    int i;
    for (i = 0, j = JObjChild(joint); i < count && j; i++, j = JObjNext(j)) {
        matrices[i].age = -1.0f;
        matrices[i].joint = j;
    }
    for (i = 0; i < count; i++) {
        matrices[i].age = -1.0f;
    }
    particles = (StarSparkle *)AllocArray(60 * sizeof(StarSparkle));
    for (i = 0; i < 60; i++) {
        particles[i].age = -1.0f;
    }
}

clRBShootingStar::~clRBShootingStar() {
    if (model) {
        delete model;
    }
    if (billboard) {
        delete billboard;
    }
    if (matrices) {
        MemoryManager_Free(matrices);
    }
    if (particles) {
        MemoryManager_Free(particles);
    }
    DebugPrintf(" DeleteMapEffect : clRBShootingStar\n");
}

extern "C" {
extern const Vec kShootingStarPoints[12];
#include "sysdolphin/baselib/jobj.h"
}
static inline float variation(clRBShootingStar *o) {
    if (o->variationIndex >= 48) {
        o->variationIndex = 0;
    }
    return g_randTable48[o->variationIndex++];
}
#include "game/JObjInline.h"

static inline void freeParticle(clRBShootingStar *o, StarSparkle *&out) {
    for (int i = 0; i < 60; i++) {
        if (o->particles[i].age < 0.0f) {
            out = &o->particles[i];
            return;
        }
    }
    out = 0;
}
static inline void updateParticle(StarSparkle *q) {
    if (q->age < 0.0f) {
        return;
    }
    q->scale += q->speed;
    if (q->age < 10.0f) {
        q->alpha = q->maxAlpha * (q->age / 10.0f);
    } else {
        q->alpha = q->maxAlpha - q->maxAlpha * ((q->age - 10.0f) / 30.0f);
    }
    if ((q->age += 1.0f) > 40.0f) {
        q->age = -1.0f;
    }
}
static inline void initializeMatrix(clRBShootingStar *o, clCamera *scene, int index) {
    HSD_JObj *joint;
    o->matrices[index].age = 0.0f;
    joint = o->matrices[index].joint;
    HSD_JObjSetupMatrix(joint);
    PSMTXScale(o->matrices[index].matrix, 1.0f + variation(o), 1.0f, 1.0f);
    PSMTXConcat(o->matrices[index].matrix, scene->GetProjMatrix_Cached(), o->matrices[index].matrix);
    o->matrices[index].matrix[0][3] = joint->mtx[0][3];
    o->matrices[index].matrix[1][3] = joint->mtx[1][3];
    o->matrices[index].matrix[2][3] = joint->mtx[2][3];
    o->delay = (int)(30.0f + 30.0f * variation(o));
}
static inline void updateMatrices(clRBShootingStar *o, int &i) {
    unsigned int point;
    ShootingStar *p;
    StarSparkle *q;
    for (i = 0; i < o->count; i++) {
        p = &o->matrices[i];
        if (p->age < 0.0f) {
            continue;
        }
        if ((p->age += 1.0f) >= 89.0f) {
            p->age = -1.0f;
            continue;
        }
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
/* fakematch (byte offset): the sparkles are walked by a byte offset kept
 * beside the index.
 * natural: updateParticle(&o->particles[k]). 12-27, lane 2: that, and the
 * pointer taken in the loop, change Update by 14 lines. 12-27, lane 1:
 * updateParticle's body written in the loop with o->particles[k] at every
 * use is 87 lines off. */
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
    int index;
    int matrixIndex;
    clCamera *scene;
    if (count == 0) {
        return;
    }
    if (delay > 0) {
        delay--;
    } else {
        if (randomIndex >= 64) {
            randomIndex = 0;
        }
        float random = g_randTable64[randomIndex++];
        index = (int)(count * random);
        if (-1.0f == matrices[index].age) {
            scene = GetCourseScene3D();
            initializeMatrix(this, scene, index);
        }
    }
    updateMatrices(this, matrixIndex);
    updateBillboards(this);
}

void clRBShootingStar::Draw() {
    int i;
    ShootingStar *p;
    StarSparkle *q;
    float(*view)[4];
    Vec pos;
    if (count == 0) {
        return;
    }
    view = GetCourseScene3D()->GetProjMatrix_Cached();
    for (i = 0; i < count; i++) {
        p = &matrices[i];
        if (!(p->age < 0.0f)) {
            pos.x = p->matrix[0][3];
            pos.y = p->matrix[1][3];
            pos.z = p->matrix[2][3];
            if (Cull_SphereVisible(&pos, 50.0f)) {
                model->SetAnimFrame(p->age);
                model->SetAnimBinding(p->matrix, 0);
                model->Exec();
                model->DriveAnimMatrix();
                model->RenderJObjTree(7);
            }
        }
    }
    GXChannel ch(billboard->GetRootJObj(), HSD_JObjGetDObj(billboard->GetRootJObj()), 0x40000000, 1);
    Mtx m;
    for (i = 0; i < 60; i++) {
        q = &particles[i];
        /* regalloc_patterns 73: the age test spells the element out again, so
         * the address becomes a CSE temp that is coloured before the split
         * temp of the shared counter (q r30, i r29). */
        if (!(particles[i].age < 0.0f) && Cull_SphereVisible(&q->pos, 10.0f)) {
            PSMTXScale(m, q->scale, q->scale, q->scale);
            PSMTXConcat(m, view, m);
            m[0][3] = q->pos.x;
            m[1][3] = q->pos.y;
            m[2][3] = q->pos.z;
            billboard->SetColorAlphaOnly(q->alpha, 0);
            ch.PushTransform(m);
        }
    }
}
