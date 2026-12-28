/* clRBShootingStar (0x8018E538..0x8018F088): the shooting stars of the
 * Rainbow Road course. Every 30 to 60 frames a random child of
 * RB_road_rb_star_joint that is not already falling launches a star
 * (shooting_star.dat) that lives 89 frames. From frame 20 to 43 it drops a
 * star_dust sparkle each frame, two at each of the 12 kShootingStarPoints
 * (60 sparkles at most), and each sparkle fades in for 10 frames and out over
 * 30. */
#include "game/objview/part_render_private.h"
#include "game/types/clCamera.h"
#include "game/JObjNav.h"
#include "game/miyazakishare/DListUtil.h"
extern "C" {
#include "game/clNormal3D.h"
}
#include "game/types/clMapEffectParts.h"

#include "game/types/clRBShootingStar.h"
extern "C" {
#include "game/types/operator_new.h"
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

/* Sparkles in the particles array. */
enum { SHOOTINGSTAR_SPARKLES = 60 };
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
    for (j = HSD_JObjGetChild(joint); j; j = HSD_JObjGetNext(j)) {
        count++;
    }
    if (count == 0) {
        return;
    }
    model = new clNormal3D(g_shootingStarModelName, 0);
    model->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    billboard = new clNormal3D(g_starDustModelName, 1);
    matrices = new ShootingStar[count];
    int i;
    for (i = 0, j = HSD_JObjGetChild(joint); i < count && j; i++, j = HSD_JObjGetNext(j)) {
        matrices[i].age = -1.0f;
        matrices[i].joint = j;
    }
    for (i = 0; i < count; i++) {
        matrices[i].age = -1.0f;
    }
    particles = new StarSparkle[SHOOTINGSTAR_SPARKLES];
    for (i = 0; i < SHOOTINGSTAR_SPARKLES; i++) {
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
        delete[] matrices;
    }
    if (particles) {
        delete[] particles;
    }
    DebugPrintf(" DeleteMapEffect : clRBShootingStar\n");
}

extern "C" {
extern const Vec kShootingStarPoints[12];
#include "sysdolphin/baselib/jobj.h"
}
/* The next of the 48 table values (0 to 1), round and round. */
inline float clRBShootingStar::Variation() {
    if (variationIndex >= 48) {
        variationIndex = 0;
    }
    return g_randTable48[variationIndex++];
}
#include "game/JObjInline.h"
#include "game/MtxTranslationInline.h"

inline void clRBShootingStar::FreeParticle(StarSparkle *&out) {
    for (int i = 0; i < SHOOTINGSTAR_SPARKLES; i++) {
        if (particles[i].age < 0.0f) {
            out = &particles[i];
            return;
        }
    }
    out = 0;
}
/* A sparkle grows, fades in over 10 frames and out over 30, and is freed at
 * 40. */
inline void StarSparkle::UpdateParticle() {
    scale += speed;
    if (age < 10.0f) {
        alpha = maxAlpha * (age / 10.0f);
    } else {
        alpha = maxAlpha - maxAlpha * ((age - 10.0f) / 30.0f);
    }
    if ((age += 1.0f) > 40.0f) {
        age = -1.0f;
    }
}
/* Starts shooting star index at its joint, facing the camera and stretched at
 * random, and sets a delay of 30 to 60 frames before the next. */
inline void clRBShootingStar::InitializeMatrix(clCamera *scene, int index) {
    HSD_JObj *joint;
    matrices[index].age = 0.0f;
    joint = matrices[index].joint;
    HSD_JObjSetupMatrix(joint);
    PSMTXScale(matrices[index].matrix, 1.0f + Variation(), 1.0f, 1.0f);
    PSMTXConcat(matrices[index].matrix, scene->GetInvViewMatrix(), matrices[index].matrix);
    matrices[index].matrix[0][3] = joint->mtx[0][3];
    matrices[index].matrix[1][3] = joint->mtx[1][3];
    matrices[index].matrix[2][3] = joint->mtx[2][3];
    delay = (int)(30.0f + 30.0f * Variation());
}
/* Ages the shooting stars (89 frames each); from frame 20 each drops a
 * sparkle at the next of its 12 trail points every second frame. */
inline void clRBShootingStar::UpdateMatrices(int &i) {
    unsigned int point;
    ShootingStar *p;
    StarSparkle *q;
    for (i = 0; i < count; i++) {
        p = &matrices[i];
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
                FreeParticle(q);
                if (q) {
                    q->age = 0.0f;
                    q->scale = 0.0f;
                    q->alpha = 0.0f;
                    q->speed = 0.025f + 0.05f * Variation();
                    q->maxAlpha = 0.5f + 0.5f * Variation();
                    PSMTXMultVec(p->matrix, &kShootingStarPoints[point], &q->pos);
                }
            }
        }
    }
}
/* When the delay has run out, picks a random emitter each frame until it
 * finds one with no star falling, launches it and waits 30 to 60 frames
 * again. Then ages the stars (they drop their sparkles) and the sparkles. */
void clRBShootingStar::Update() {
    int index;
    int i;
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
            InitializeMatrix(scene, index);
        }
    }
    UpdateMatrices(i);
    for (i = 0; i < SHOOTINGSTAR_SPARKLES; i++) {
        if (!(particles[i].age < 0.0f)) {
            particles[i].UpdateParticle();
        }
    }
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
    view = GetCourseScene3D()->GetInvViewMatrix();
    for (i = 0; i < count; i++) {
        p = &matrices[i];
        if (!(p->age < 0.0f)) {
            Mtx_GetTranslation(&pos, p->matrix);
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
    for (i = 0; i < SHOOTINGSTAR_SPARKLES; i++) {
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
