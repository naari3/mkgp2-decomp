/*
 * 0x8018D968..0x8018E37C: clRBBubble, the bubbles rising from the vents of
 * the Rainbow course road (joint "RB_road_rb_bubble_joint"): every child
 * joint is an emitter, particles of three sizes rise and sway, and the vent
 * nearest to the camera carries the bubble sound.
 *
 * One TU (was objview/fn_8018D968.cpp, fn_8018DAD0.c, misc3d/fn_8018DFC4.c,
 * objview/fn_8018E000.c and fn_8018E108.cpp), compiled with -inline deferred:
 * the definitions are in reverse address order. It owns .rodata
 * 0x80377F70..0x80378078, .data 0x80495E50..0x80495E80 and .sdata
 * 0x806CFC18..0x806CFC30; the compiler emits the class names, RTTI, base list
 * and vtable.
 */
#include "game/types/clMapEffectParts.h"
#include "game/types/clCamera.h"
#include "game/Scene3D.h"
#include "game/types/HSD_TObj.h"
#include "game/types/HSD_DObj.h"

#include "game/types/MtxTypes.h"

#include "game/types/Vec.h"
#include "game/mapeffect/WeatherSystem.h"
#include "game/miyazakishare/DListUtil.h"
struct HSD_JObj;
struct HSD_MObj;
struct HSD_CObj;

#include "game/types/HSD_JObj.h"

#include "game/types/GXChannel.h"

extern "C" {
#include "game/clNormal3D.h"
#include "sysdolphin/baselib/jobj.h"
/* SDK and sysdolphin prototypes on the game-side types this file uses:
 * baselib/dobj.h redefines types/HSD_DObj.h, and dolphin/mtx.h needs the
 * MSL C headers, which this unit builds without. */
struct FlagObj;
void MObj_SetRenderModeFlags(struct HSD_MObj *mobj, unsigned int flags);
#include "sysdolphin/baselib/mobj.h"
/* as above */
void HSD_DObjSetFlags(HSD_DObj *dobj, unsigned int flags);
void HSD_DObjClearFlags(HSD_DObj *dobj, unsigned int flags);
#include "game/types/mtx_fns.h"
#include "sysdolphin/baselib/cobj.h"
#include "game/Cull_SphereInFrustum.h"
/* as above */
#include "game/clGame.h"
/* as above */
void __assert(char *, int, char *);
#include "game/MemoryManager_Alloc.h"
#include "game/Debug.h"
}

/* Bubble resources, particle parameters, and shared nearest-position origin.
 * A particle's type is its size (the model and parameter row); a free
 * particle has type BUBBLE_FREE. */
enum BubbleSize {
    BUBBLE_SMALL = 0,
    BUBBLE_MIDDLE = 1,
    BUBBLE_LARGE = 2,
    BUBBLE_SIZES = 3,
    BUBBLE_FREE = BUBBLE_SIZES
};
#define BUBBLE_PARTICLES 60
static const char *sBubbleModels[BUBBLE_SIZES] = { "bubbles_small.dat", "bubbles_middle.dat", "bubbles_large.dat" };
static const float scale[BUBBLE_SIZES] = {5.0f, 5.0f, 5.0f};
static const float speed[BUBBLE_SIZES] = {1.6f, 1.3f, 1.0f};
static const float frequency[BUBBLE_SIZES] = {20.0f, 14.0f, 10.0f};
static const float amplitude[BUBBLE_SIZES] = {2.0f, 1.5f, 1.0f};
static const float fadeStart[BUBBLE_SIZES] = {60.0f, 90.0f, 120.0f};
static const float fadeEnd[BUBBLE_SIZES] = {90.0f, 120.0f, 150.0f};
static const char *sJointName = "RB_road_rb_bubble_joint";
static const Vec origin = {0.0f, 0.0f, 0.0f};

struct BubbleEmitter {
    HSD_JObj *joint;
    unsigned char delay, burst;
    char pad[2];
};

struct BubbleParticle {
    unsigned char type;
    char pad[3];
    Vec pos;
    float age, scale, speed, frequency, amplitude, offset, alpha;
};

#include "game/types/clRBBubble.h"

static inline HSD_JObj *child(HSD_JObj *p) {
    if (p == 0) {
        return 0;
    }
    return p->child;
}
static inline HSD_JObj *next(HSD_JObj *p) {
    if (p == 0) {
        return 0;
    }
    return p->next;
}

/* Definitions in reverse address order: -inline deferred emits them backwards. */

clRBBubble::clRBBubble(clNormal3D *root) {
    DebugPrintf(" CreateMapEffect : clRBBubble\n");
    emitters = 0;
    count = 0;
    models = 0;
    parts = 0;
    rand64 = 0;
    rand48 = 0;
    if (root == 0) {
        return;
    }
    HSD_JObj *joint = root->ResolveJointByName(sJointName);
    if (joint == 0) {
        return;
    }
    HSD_JObj *j;
    for (j = child(joint); j; j = next(j)) {
        count++;
    }
    if (count == 0) {
        return;
    }
    emitters = (BubbleEmitter *)AllocArray(count * sizeof(BubbleEmitter));
    int i;
    for (i = 0, j = child(joint); j && i < count; j = next(j), i++) {
        emitters[i].joint = j;
        emitters[i].delay = 0;
        emitters[i].burst = 0;
    }
    models = (clNormal3D **)AllocArray(BUBBLE_SIZES * sizeof(clNormal3D *));
    for (i = 0; i < BUBBLE_SIZES; i++) {
        models[i] = new clNormal3D(sBubbleModels[i], 1);
    }
    parts = (BubbleParticle *)AllocArray(BUBBLE_PARTICLES * sizeof(BubbleParticle));
    for (i = 0; i < BUBBLE_PARTICLES; i++) {
        parts[i].type = BUBBLE_FREE;
    }
}

clRBBubble::~clRBBubble() {
    int i;
    if (SoundMgr_IsActive(0x38)) {
        SoundMgr_Stop(0x38);
    }
    if (emitters != 0) {
        MemoryManager_Free(emitters);
    }
    if (models != 0) {
        for (i = 0; i < BUBBLE_SIZES; i++) {
            if (models[i] != 0) {
                delete models[i];
            }
        }
        MemoryManager_Free(models);
    }
    if (parts != 0) {
        MemoryManager_Free(parts);
    }
    DebugPrintf(" DeleteMapEffect : clRBBubble\n");
}

void clRBBubble::Enable(bool on) {
    if (!on && SoundMgr_IsActive(0x38)) {
        SoundMgr_Stop(0x38);
    }
}

static inline BubbleParticle *FreeParticle(clRBBubble *o) {
    int i;
    for (i = 0; i < BUBBLE_PARTICLES; i++) {
        if (o->parts[i].type == BUBBLE_FREE) {
            return &o->parts[i];
        }
    }
    return 0;
}
static inline void UpdateParticles(clRBBubble *o) {
    BubbleParticle *p;
    int i;
    for (i = 0; i < BUBBLE_PARTICLES; i++) {
        float start;
        p = &o->parts[i];
        if (p->type == BUBBLE_FREE) {
            continue;
        }
        p->pos.y += p->speed;
        p->offset = p->amplitude * LUT_Sin12Bit(p->age * p->frequency);
        start = fadeStart[p->type];
        if (p->age < start) {
            p->alpha = 1.0f;
        } else {
            p->alpha = 1.0f - (p->age - start) / (fadeEnd[p->type] - start);
        }
        {
            float age = (p->age += 1.0f);
            if (age >= fadeEnd[p->type]) {
                p->type = BUBBLE_FREE;
            }
        }
    }
}
static inline HSD_JObj *GetJoint(BubbleEmitter *e) {
    HSD_JObj *joint = e->joint;
    if (!joint) {
        __assert("jobj.h", 0x3e4, "jobj");
    }
    return joint;
}
/* The joint is read through two inline levels: its temp is then created
 * after UpdateParticles' locals (inlines expand level by level), so it is
 * coloured just before the final loop's offset IV and frees r26 for it. */
static inline void CopyPos(Vec *pos, HSD_JObj *joint) {
    pos->x = joint->translate.x;
    pos->y = joint->translate.y;
    pos->z = joint->translate.z;
}
void clRBBubble::Update() {
    clCamera *camera;
    Vec eye, pos, delta;
    float best, dist, r;
    int i;
    BubbleEmitter *e;
    BubbleParticle *p;
    if (!count) {
        return;
    }
    camera = GetCourseScene3D();
    if (!camera) {
        return;
    }
    camera->GetEyePosition(&eye);
    Vec nearest = origin;
    best = -1.0f;
    for (i = 0; i < count; i++) {
        e = &emitters[i];
        CopyPos(&pos, GetJoint(e));
        PSVECSubtract(&pos, &eye, &delta);
        dist = PSVECSquareMag(&delta);
        if (best < 0.0f || dist < best) {
            best = dist;
            nearest.x = pos.x;
            nearest.y = pos.y;
            nearest.z = pos.z;
        }
        if (e->delay) {
            e->delay--;
            continue;
        }
        if (!(dist < 2250000.0f)) {
            continue;
        }
        p = FreeParticle(this);
        if (!p) {
            continue;
        }
        if (++rand64 >= 64) {
            rand64 = 0;
        }
        r = 0.2f * g_randTable64[rand64] - 0.1f;
        p->pos.x = pos.x;
        p->pos.y = pos.y;
        p->pos.z = pos.z;
        if (++rand48 >= 48) {
            rand48 = 0;
        }
        p->type = (int)(3.0f * g_randTable48[rand48]);
        p->age = 0.0f;
        p->scale = r * scale[p->type] + scale[p->type];
        p->speed = r * speed[p->type] + speed[p->type];
        p->frequency = frequency[p->type] - r * frequency[p->type];
        p->amplitude = amplitude[p->type] - r * amplitude[p->type];
        p->offset = 0.0f;
        p->alpha = 1.0f;
        e->burst++;
        if (e->burst >= 15) {
            e->burst = 0;
            e->delay = 60;
        } else {
            e->delay = 10;
        }
    }
    if (!SoundMgr_IsActive(0x38)) {
        SoundMgr_PlaySE(0x38);
    }
    SoundMgr_SetPos(0x38, &nearest);
    UpdateParticles(this);
}

void clRBBubble::Draw() {
    HSD_CObj *cobj;
    Mtx inv;
    Mtx m;
    Mtx sc;
    int i;
    int j;
    BubbleParticle *p;

    if (count == 0) {
        return;
    }
    cobj = HSD_CObjGetCurrent();
    if (cobj == 0) {
        return;
    }
    PSMTXCopy(HSD_CObjGetInvViewingMtxPtr(cobj), inv);
    inv[0][3] = 0.0f;
    inv[1][3] = 0.0f;
    inv[2][3] = 0.0f;
    for (i = 0; i < BUBBLE_SIZES; i++) {
        GXChannel ch(models[i]->GetRootJObj(), HSD_JObjGetDObj(models[i]->GetRootJObj()), 0x40000000, 1);
        for (j = 0; j < BUBBLE_PARTICLES; j++) {
            p = &parts[j];
            if (p->type == i && Cull_SphereVisible(&p->pos, 10.0f)) {
                PSMTXScale(sc, p->scale, p->scale, p->scale);
                PSMTXConcat(sc, inv, m);
                m[0][3] = p->offset * inv[0][0] + p->pos.x;
                m[1][3] = p->pos.y;
                m[2][3] = p->offset * inv[2][0] + p->pos.z;
                models[i]->SetColorAlphaOnly(p->alpha, 0);
                ch.PushTransform(m);
            }
        }
    }
}
