/*
 * 0x8016EACC..0x8016F158: screen-space particle layer (three layers, 60
 * particles placed in view space from normalized screen coordinates):
 * draw, update/spawn, destructor, constructor.
 */

typedef float Mtx[3][4];

#include "game/miyazakishare/DListUtil.h"
#include "game/types/clCamera.h"
#include "game/Scene3D.h"
#include "game/types/Vec3f.h"
#include "game/types/HSD_JObj.h"

#include "game/types/clNormal3D.h"
#include "game/types/DemoVfx.h"

#include "game/types/operator_new.h"
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */

#include "game/types/GXChannel.h"

extern "C" {
#include "game/clGame.h"
/* SDK and C library prototypes; see the note above */
double tan(double);
#include "sysdolphin/baselib/jobj.h"
/* SDK and C library prototypes; see the note above */
void PSMTXMultVec(float *, Vec3f *, Vec3f *);
void PSMTXScale(Mtx, float, float, float);
void PSMTXConcat(Mtx, float *, Mtx);
#include "game/clNormal3D.h"
#include "game/MemoryManager_Alloc.h"
}

static inline float Rand64(int *idx) {
    if (*idx >= 64) {
        *idx = 0;
    }
    return g_randTable64[(*idx)++];
}

static inline float Rand48(int *idx) {
    if (*idx >= 48) {
        *idx = 0;
    }
    return g_randTable48[(*idx)++];
}

extern "C" {

void DemoVfx::Draw() {
    int layer;
    int i;
    clCamera *scene;
    float *proj;
    float fov;
    float aspect;
    float tanHalf;
    float tanHalfX;

    if (this->model == 0) {
        return;
    }
    scene = GetCourseScene3D();
    proj = scene->GetProjMatrix_Cached()[0];
    Scene3D_GetPerspective(scene, &fov, &aspect);
    tanHalf = tan(0.5f * (0.017453292f * fov));
    tanHalfX = tanHalf * aspect;
    for (layer = 0; layer < 3; layer++) {
        GXChannel ch(this->roots[layer], HSD_JObjGetDObj(this->roots[layer]), 0x40000000, 1);

        for (i = 0; i < 60; i++) {
            if (this->parts[i].active && this->parts[i].layer == layer) {
                Vec3f pos;
                Mtx m;
                float z = this->parts[i].depth;
                float hh;
                float hw;
                hw = z * tanHalfX;
                hh = -z * tanHalf;

                pos.x = this->parts[i].u * (-hw - hw) + hw;
                pos.y = this->parts[i].v * (-hh - hh) + hh;
                pos.z = z;
                PSMTXMultVec(proj, &pos, &pos);
                PSMTXScale(m, this->parts[i].scale, this->parts[i].scale, this->parts[i].scale);
                PSMTXConcat(m, proj, m);
                m[0][3] = pos.x;
                m[1][3] = pos.y;
                m[2][3] = pos.z;
                Object_SetColorAlphaOnly(this->model, this->parts[i].alpha, 0);
                ch.PushTransform(m);
            }
        }
    }
}

void DemoVfx::Update() {
    int i;

    if (this->model == 0) {
        return;
    }
    if (this->spawnTimer != 0) {
        this->spawnTimer--;
    }
    for (i = 0; i < 60; i++) {
        ScreenParticle *p = &this->parts[i];

        if (p->active) {
            p->u += 0.0055555557f * LookupSin(p->phase) + 0.0055555557f;
            p->v -= 0.008333334f * LookupCos(p->phase) + 0.008333334f;
            p->alpha = 0.6f - 0.4f * LookupCos(2.0f * p->phase);
            if (p->u > 1.0f) {
                p->u -= 1.0f;
            }
            if (p->u < 0.0f) {
                p->u += 1.0f;
            }
            if (p->v <= 0.0f) {
                p->active = 0;
            } else {
                p->phase += p->dphase;
                if (p->phase < 0.0f) {
                    p->phase += 6.2831855f;
                }
                if (p->phase >= 6.2831855f) {
                    p->phase -= 6.2831855f;
                }
            }
        } else if (this->spawnTimer == 0) {
            p->active = 1;
            p->u = Rand64(&this->randA);
            p->v = 1.0f;
            p->depth = -18.0f * Rand48(&this->randB) + -12.0f;
            p->layer = 3.0f * Rand64(&this->randC);
            p->scale = 0.02f * Rand64(&this->randC) + 0.01f;
            p->alpha = 1.0f;
            p->phase = 0.0f;
            p->dphase = (12.566371f * Rand48(&this->randD) - 6.2831855f) / 60.0f;
            this->spawnTimer = 4.0f * Rand48(&this->randE);
        }
    }
}

}

DemoVfx::~DemoVfx() {
    if (model) {
        delete model;
    }
    model = 0;
}

/* TU-owned .rodata 0x8036D920: CW addresses it through one hoisted base. */
static const char sHinokoModel[0x10] = "ef_hinokos.dat";

DemoVfx::DemoVfx() {
    int i;

    model = new clNormal3D(sHinokoModel, 1);
    JObjTree_SetMObjBufferPreset(Archive_GetRootJObj(model), 1);
    roots[0] = ResolveJointByName(model, "_hinoko_o_joint");
    roots[1] = ResolveJointByName(model, "_hinoko_r_joint");
    roots[2] = ResolveJointByName(model, "_hinoko_y_joint");
    for (i = 0; i < 60; i++) {
        parts[i].active = 0;
        parts[i].scale = 0.01f;
    }
    spawnTimer = 0;
    randA = 0;
    randB = 0;
    randC = 0;
    randD = 0;
    randE = 0;
}
