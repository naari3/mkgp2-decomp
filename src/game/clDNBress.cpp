#include "game/types/pmf.h"
/*
 * 0x80226954..0x802280F8: clDNBress (dnBress.cpp), the ice dinosaur's breath
 * on Dino Dino Jungle. When a kart comes close, the dinosaur animation plays,
 * a breath sound starts and fire/frost particles (two variants, picked by the
 * reverse-course flag) are spawned through pointer-to-member tables. Four
 * smoke puffs rise over the lake.
 *
 * One TU (docs/notes/rtti_classes.md, "clDNBress"): deferred code generation,
 * so the definitions are in reverse address order. Its .rodata starts with the
 * dinosaur and start gate animation data (clDNBress_anim.inc); the constructor
 * reaches its file names and strings off that section's base. The squared
 * radii, turn rates and the breath box sizes are dynamically initialized
 * (the static initializer at 0x80227FA4 is the compiler's).
 */

#include "game/types/size_t.h"
void *operator new(size_t size);
void operator delete(void *p) throw();

typedef float Mtx[3][4];

#include "game/types/Vec3f.h"

struct HSD_JObj {
    char pad00[0x14];
    unsigned int flags;
    char pad18[0x38 - 0x18];
    Vec3f translate;
    Mtx mtx;
};

#include "game/types/clNormal3D.h"

#include "game/types/AnimCtrl.h"

#include "game/types/KartDriver.h"

#include "game/types/GXChannel.h"

#include "game/types/Particle.h"

#include "game/types/clMapEffectParts.h"

struct clDNBress;
PMF_TYPE(SpawnFn, clDNBress, void, ());
PMF_TYPE(UpdFn, clDNBress, void, (Particle *p));

struct FireFuncs {
    SpawnFn spawn;
    UpdFn upd;
};

struct clDNBress : clMapEffectParts {
    clNormal3D *model;
    int type;
    unsigned char xc;
    AnimCtrl *anim;
    clNormal3D *x14;
    clNormal3D *fx;
    HSD_JObj *joint;
    float x20;
    Vec3f pos;
    Vec3f dir;
    int randIdx;
    unsigned char sePlaying;
    int cooldown;
    int state;
    int x4c;
    int timer;
    float x54;
    Vec3f x58;
    unsigned char hidden;
    int x68;
    Particle parts[20];
    Particle smoke[4];
    Particle *freeSlot;
    SpawnFn spawn;
    UpdFn upd;

    clDNBress();
    virtual ~clDNBress();
    virtual void Update();
    virtual void Draw();
    void Tick();
    void UpdFire1(Particle *p);
    void SpawnFire1();
    void UpdFire2(Particle *p);
    void SpawnFire2();
    void Breathe();
};

extern "C" {
extern int g_gameMode;
extern int g_longRoundFlag;
extern int g_reverseRoundFlag;
extern KartDriver *g_playerRenderObj;
extern const char lbl_806DB3F0[7];
extern const char lbl_806DB3F8[5];
extern const int lbl_806DB3E8[2];
extern float lbl_80495A94[48];
extern const float lbl_806DB400;
extern const float lbl_806DB404;
extern const float lbl_806DB408;
extern const float lbl_806DB40C;
extern const float lbl_806DB410;
extern const float lbl_806DB414;
extern const float lbl_806DB418;
extern const float lbl_806DB41C;
extern const float lbl_806DB420;
extern const float lbl_806DB424;
extern const float lbl_806DB428;
extern const float lbl_806DB42C;
extern const float lbl_806DB430;
extern const float lbl_806DB434;
extern const float lbl_806DB438;
extern const float lbl_806DB43C;
extern const float lbl_806DB440;
extern const float lbl_806DB444;
extern const float lbl_806DB448;
extern const float lbl_806DB44C;
extern const float lbl_806DB450;
extern const float lbl_806DB454;
extern const float lbl_806DB458;
extern const float lbl_806DB45C;
extern const float lbl_806DB460;
extern const float lbl_806DB464;
extern const float lbl_806DB468;
extern const float lbl_806DB46C;
extern const float lbl_806DB470;
extern const float lbl_806DB474;
extern const float lbl_806DB478;
extern const float lbl_806DB47C;
extern const float lbl_806DB480;
extern const float lbl_806DB484;
void __assert(const char *file, int line, const char *cond);
HSD_JObj *LinkedNode_GetField10_OrFallback(clNormal3D *m, int idx);
void HSD_JObjSetupMatrixSub(HSD_JObj *jobj);
void Object_RenderJObjTree(clNormal3D *m, int mask);
HSD_JObj *Archive_GetRootJObj(clNormal3D *m);
void *HSD_JObjGetDObj(HSD_JObj *jobj);
void HSD_JObjSetFlags(HSD_JObj *jobj, int flags);
void PSMTXScale(Mtx m, float x, float y, float z);
void PSMTXMultVecSR(Mtx m, Vec3f *src, Vec3f *dst);
float PSVECSquareMag(Vec3f *v);
void Object_SetColorRGBA(clNormal3D *m, int idx, float r, float g, float b, float a);
void Object_DriveAnimMatrix(clNormal3D *m);
void clNormal3D_SetScale(clNormal3D *m, float x, int idx, float y, float z, float w);
KartDriver *GetKartSlotKartVariant(int slot);
void *GetPlayerCarObject(void);
KartDriver *CarObject_GetRenderObj(void *car);
const float *KartDriver_GetKartRootMtx(KartDriver *k);
void Update__8GateAnimFv(AnimCtrl *a);
void fn_8023FE74(AnimCtrl *a, int b, int frame);
void MapAnim_LoadGroup(AnimCtrl *a, const char *file, int b, clNormal3D *m, const char **names);
void SoundMgr_PlaySE(int id);
void SoundMgr_SetPos(int id, Vec3f *pos);
void SoundMgr_SetVolumeScale(int id, float vol);
void SoundMgr_Stop(int id);
float LUT_Cosine(float a);
float LUT_Sine(float a);
void DebugPrintf(const char *fmt, ...);
HSD_JObj *ResolveJointByName(clNormal3D *m, const char *name);
void JObj_Hide(clNormal3D *m, HSD_JObj *jobj, int flags);
void JObjTree_SetMObjBufferPreset(HSD_JObj *jobj, int on);
}

static inline HSD_JObj *GetJObj(clNormal3D *m) {
    HSD_JObj *jobj = LinkedNode_GetField10_OrFallback(m, 0);
    if (jobj == 0) {
        __assert(lbl_806DB3F0, 0x3E4, lbl_806DB3F8);
    }
    return jobj;
}

static inline void SetupJointMatrix(HSD_JObj *jobj) {
    if (jobj == 0) {
        __assert(lbl_806DB3F0, 0x47C, lbl_806DB3F8);
    }
    if (jobj != 0) {
        if (jobj == 0) {
            __assert(lbl_806DB3F0, 0x25D, lbl_806DB3F8);
        }
        unsigned int flags = jobj->flags;
        unsigned char dirty = 0;
        if (!(flags & 0x00800000) && (flags & 0x40)) {
            dirty = 1;
        }
        if (dirty) {
            HSD_JObjSetupMatrixSub(jobj);
        }
    }
}

static inline bool InRect(float x, float z, const float *r) {
    if (x < r[0]) {
        return 0;
    }
    if (x > r[2]) {
        return 0;
    }
    if (z < r[1]) {
        return 0;
    }
    if (z > r[3]) {
        return 0;
    }
    return 1;
}

#pragma explicit_zero_data on
#pragma force_active on
#include "src/game/clDNBress_anim.inc"

static const char lbl_803D01BC[] = "DNA_dino_e.dat";
static const char lbl_803D01CC[] = "DNA_dino_er.dat";
static void *const lbl_803D01DC[12] = {
    (void *)lbl_803D01BC, (void *)lbl_803CF9D4, 0, 0,
    (void *)lbl_803D01CC, (void *)lbl_803CFD64, 0, 0,
    0, 0, 0, 0
};
static const char lbl_803D020C[] = "DNA_startgate_a.dat";
static void *const lbl_803D0220[8] = {
    (void *)lbl_803D020C, (void *)lbl_803CFFF4, 0, 0,
    0, 0, 0, 0
};

extern "C" {
/* fakematch (hand): the breath box sizes are read two points past each list
 * (probably meant `end[t] - start[t]`: the second row runs into the rectangle
 * and the next table). MWCC cannot move a read outside an object's known
 * bounds across the initializer's stores, and the original does move them:
 * it did not know the lists' sizes here. These block-scope declarations hide
 * the bounds; how the original was written is unknown. */
inline const Vec3f *BreathStart() { extern const Vec3f lbl_803D02A0[]; return lbl_803D02A0; }
inline const Vec3f *BreathEnd() { extern const float DNBressInit_rodata_803D02B8[]; return (const Vec3f *)DNBressInit_rodata_803D02B8; }

extern const int lbl_803D0240[4][2] = {
    { 130, 60 },
    { 150, 160 },
    { 60, 50 },
    { 120, 120 }
};
extern const float DNBress_tick_rodata_803D0260[3] = {
    1.0f, 0.3f, 0.3f
};
extern const float lbl_803D026C[3] = {
    1.0f, 1.0f, 1.0f
};
extern const float DNBress_breath_rodata_803D0278[10] = {
    2e+03f, -4.2e+03f, 5e+03f, -2e+03f, 0.6f, 0.75f, 0.6f, 7e+01f,
    7e+01f, 7e+01f
};
extern const Vec3f lbl_803D02A0[2] = {
    { 3670.0f, 150.0f, -3250.0f },
    { 3880.0f, 150.0f, -2846.0f }
};
extern const float DNBressInit_rodata_803D02B8[10] = {
    3.75e+03f, 2.3e+02f, -2971.0f, 4049.0f, 2.3e+02f, -2.8e+03f, 3122.0f, 4412.0f,
    -3.7e+03f, -2.39e+03f
};

float DNBressInit_data_806D0540 = 1e+03f;
float DNBressInit_data_806D0544 = 1e+03f;
float lbl_806D0548[2] = {
    DNBressInit_data_806D0540 * DNBressInit_data_806D0540,
    DNBressInit_data_806D0544 * DNBressInit_data_806D0544
};
float DNBressInit_data_806D0550 = 8e+02f;
float DNBressInit_data_806D0554 = 1.3e+03f;
float DNBressInit_data_806D0558[2] = {
    DNBressInit_data_806D0550 * DNBressInit_data_806D0550,
    DNBressInit_data_806D0554 * DNBressInit_data_806D0554
};
float DNBressInit_data_806D0560 = 45.0f;
float DNBressInit_data_806D0564 = 6e+01f;
float DNBressInit_data_806D0568[2] = {
    -(0.017453288659453392f * DNBressInit_data_806D0560),
    -(0.017453288659453392f * DNBressInit_data_806D0564)
};
float DNBressInit_data_806D0570 = 15.0f;
float DNBressInit_data_806D0574 = 135.0f;
float DNBressInit_data_806D0578[2] = {
    -(0.017453288659453392f * DNBressInit_data_806D0570),
    -(0.017453288659453392f * DNBressInit_data_806D0574)
};
float DNBress_breath_data_806D0580 = 0.0f;
float DNBress_breath_data_806D0584 = 0.0f;
float DNBress_breath_data_806D0588 = -1.0f;

float DNBress_nm3_data_804EDF80[2][3] = {
    { BreathEnd()[2].x - BreathStart()[2].x, BreathEnd()[2].y - BreathStart()[2].y, BreathEnd()[2].z - BreathStart()[2].z },
    { BreathEnd()[3].x - BreathStart()[3].x, BreathEnd()[3].y - BreathStart()[3].y, BreathEnd()[3].z - BreathStart()[3].z }
};
}
#pragma force_active reset
#pragma explicit_zero_data reset

clDNBress::clDNBress() {
    type = 0;
    xc = 0;
    anim = 0;
    x14 = 0;
    fx = 0;
    joint = 0;
    x20 = lbl_806DB400;
    randIdx = 0;
    sePlaying = 0;
    cooldown = 0;
    state = 0;
    x4c = 0;
    timer = 0;
    x54 = lbl_806DB400;
    hidden = 0;
    x68 = 0;
    freeSlot = 0;
    DebugPrintf(" CreateMapEffect : clDNBress\n");
    model = 0;
    if (g_longRoundFlag == 0) {
        return;
    }
    if (g_reverseRoundFlag == 1) {
        type++;
    }
    anim = new AnimCtrl;
    if (type == 0) {
        model = new clNormal3D(lbl_803D01BC, 0);
        MapAnim_LoadGroup(anim, lbl_803D01BC, 0, model, (const char **)lbl_803D01DC);
    } else {
        model = new clNormal3D(lbl_803D01CC, 0);
        MapAnim_LoadGroup(anim, lbl_803D01CC, 0, model, (const char **)lbl_803D01DC);
    }
    if (model) {
        clNormal3D_SetScale(model, lbl_806DB400, 0, lbl_806DB404, lbl_806DB400, lbl_806DB400);
    }
    if (model) {
        if (type == 0) {
            joint = ResolveJointByName(model, "DNA_ef_ice_joint");
        } else {
            joint = ResolveJointByName(model, "DNA_ef_ice_joint");
        }
    }
    if (joint == 0) {
        DebugPrintf("getJointError!! - dnBress.cpp Line:222\n");
        return;
    }
    fx = new clNormal3D("ef_dino_bress.dat", 1);
    if (fx) {
        JObj_Hide(fx, Archive_GetRootJObj(fx), 4);
        JObjTree_SetMObjBufferPreset(Archive_GetRootJObj(fx), 1);
        HSD_JObjSetFlags(Archive_GetRootJObj(fx), 0x200);
    }
    for (int i = 0; i < 20; i++) {
        parts[i].active = 0;
        parts[i].c[0] = parts[i].c[1] = parts[i].c[2] = lbl_806DB404;
    }
    for (int i = 0; i < 4; i++) {
        smoke[i].active = 0;
        smoke[i].delay = i * 12 + 45;
        smoke[i].c[0] = lbl_806DB404;
        smoke[i].c[1] = smoke[i].c[2] = lbl_806DB484;
    }
    pos.x = pos.y = pos.z = lbl_806DB400;
    dir.x = dir.y = dir.z = lbl_806DB400;
    x58.x = x58.y = x58.z = lbl_806DB400;
    if (type == 1) {
        spawn = PMF_OF(&clDNBress::SpawnFire1);
        upd = PMF_OF(&clDNBress::UpdFire1);
    } else {
        spawn = PMF_OF(&clDNBress::SpawnFire2);
        upd = PMF_OF(&clDNBress::UpdFire2);
    }
}

clDNBress::~clDNBress() {
    SoundMgr_Stop(0x44);
    if (anim) {
        delete anim;
        anim = 0;
    }
    if (model) {
        delete model;
        model = 0;
    }
    if (x14) {
        delete x14;
        x14 = 0;
    }
    if (fx) {
        delete fx;
        fx = 0;
    }
    DebugPrintf(" DeleteMapEffect : clDNBress\n");
}

void clDNBress::Breathe() {
    Update__8GateAnimFv(anim);
    hidden = 1;
    KartDriver *k;
    if ((k = g_playerRenderObj) != 0) {
        float x = KartDriver_GetKartRootMtx(k)[3];
        float z = KartDriver_GetKartRootMtx(k)[11];
        if (InRect(x, z, DNBress_breath_rodata_803D0278) == 1) {
            hidden = 0;
            if (!sePlaying) {
                if (g_gameMode != 2) {
                    SoundMgr_PlaySE(0x44);
                }
                sePlaying = 1;
            }
        } else if (sePlaying) {
            SoundMgr_Stop(0x44);
            sePlaying = 0;
        }
    }
    if (x68 < 0) {
        SoundMgr_Stop(0x44);
        sePlaying = 0;
    }
    if (sePlaying == 1) {
        dir.x = DNBress_breath_data_806D0580;
        dir.y = DNBress_breath_data_806D0584;
        dir.z = DNBress_breath_data_806D0588;
        HSD_JObj *jobj = joint;
        SetupJointMatrix(jobj);
        float(*m)[4] = jobj->mtx;
        PSMTXMultVecSR(m, &dir, &dir);
        pos.x = m[0][3];
        pos.y = m[1][3];
        pos.z = m[2][3];
        SoundMgr_SetPos(0x44, &pos);
    }
    Tick();
    if (cooldown == 0 && sePlaying == 1) {
        PMF_CALL(this, spawn)();
    }
    if (cooldown != 0) {
        cooldown--;
    }
    if (++x68 >= lbl_803D0240[1][type]) {
        fn_8023FE74(anim, 0, lbl_803D0240[0][type]);
        x68 = 0;
    }
    if (++timer >= lbl_803D0240[1][type] * 4) {
        x20 = lbl_806DB400;
        x68 = 0;
        timer = 0;
        sePlaying = 0;
        state = 3;
        fn_8023FE74(anim, 0, lbl_803D0240[1][type] + lbl_803D0240[0][type]);
        SoundMgr_Stop(0x44);
    }
}


void clDNBress::SpawnFire2() {
    Particle *p = freeSlot;
    if (p == 0) {
        return;
    }
    p->v.x = dir.x;
    freeSlot->v.y = 3.0f * dir.y;
    freeSlot->v.z = dir.z;
    freeSlot->pos.x = pos.x;
    freeSlot->pos.y = pos.y;
    freeSlot->pos.z = pos.z;
    freeSlot->scale = 3.0f;
    freeSlot->alpha = 1.0f;
    freeSlot->speed = 0.4f * lbl_80495A94[randIdx] + 1.2f;
    freeSlot->grow = 0.1f * lbl_80495A94[randIdx] + 0.1f;
    freeSlot->active = 1;
    *(Vec3f*)freeSlot->c = *(const Vec3f*)lbl_803D026C;
    float a = 3.141592025756836f * lbl_80495A94[randIdx] - 1.570796012878418f;
    freeSlot->dvx = dir.x * LUT_Cosine(a);
    freeSlot->dvz = dir.z * LUT_Sine(a);
    freeSlot->dvy = -0.015f;
    if (++randIdx >= 48) {
        randIdx = 0;
    }
    cooldown = 4;
    freeSlot = 0;
}

#define self this
void clDNBress::UpdFire2(Particle *p) {
    if (p == 0) {
        return;
    }
    p->pos.x = p->v.x * p->speed + p->pos.x;
    p->pos.y = p->v.y * p->speed + p->pos.y;
    p->pos.z = p->v.z * p->speed + p->pos.z;
    p->scale += p->grow;
    p->v.y += p->dvy;
    if (p->v.y > lbl_806DB448) {
        p->dvy = lbl_806DB400;
    } else if (p->v.y > lbl_806DB45C) {
        p->speed -= lbl_806DB460;
        p->v.x *= lbl_806DB464;
        p->v.z *= lbl_806DB464;
        p->c[1] = p->c[2] -= lbl_806DB430;
    } else if (p->v.y > lbl_806DB468) {
        p->v.x *= lbl_806DB464;
        p->v.z *= lbl_806DB464;
        p->c[1] = p->c[2] -= lbl_806DB43C;
    }
    p->v.x += p->dvx;
    p->v.z += p->dvz;
    p->c[1] = p->c[2] -= lbl_806DB46C;
    p->speed -= lbl_806DB470;
    if (p->speed <= 0.1f) {
        p->speed = 0.1f;
    }
    p->alpha -= lbl_806DB43C;
}
#undef self

#define self this
void clDNBress::SpawnFire1() {
    Particle *p = self->freeSlot;
    if (p == 0) {
        return;
    }
    p->v.x = self->dir.x;
    self->freeSlot->v.y = 3.6f * self->dir.y;
    self->freeSlot->v.z = self->dir.z;
    self->freeSlot->pos.x = self->pos.x;
    self->freeSlot->pos.y = self->pos.y;
    self->freeSlot->pos.z = self->pos.z;
    self->freeSlot->scale = 5.0f;
    self->freeSlot->alpha = 1.0f;
    self->freeSlot->speed = 0.4f * lbl_80495A94[self->randIdx] + 1.3f;
    self->freeSlot->grow = 0.1f * lbl_80495A94[self->randIdx] + 0.1f;
    self->freeSlot->active = 1;
    *(Vec3f*)self->freeSlot->c = *(const Vec3f*)lbl_803D026C;
    self->freeSlot->dvx = self->dir.x * lbl_80495A94[self->randIdx];
    if (++self->randIdx >= 48) {
        self->randIdx = 0;
    }
    self->freeSlot->dvz = self->dir.z * lbl_80495A94[self->randIdx];
    self->freeSlot->dvy = 0.15f;
    if (++self->randIdx >= 48) {
        self->randIdx = 0;
    }
    self->cooldown = 4;
    self->freeSlot = 0;
}
#undef self

#define self this
void clDNBress::UpdFire1(Particle *p) {
    if (p == 0) {
        return;
    }
    p->pos.x = p->v.x * p->speed + p->pos.x;
    p->pos.y = p->v.y * p->speed + p->pos.y;
    p->pos.z = p->v.z * p->speed + p->pos.z;
    p->scale += p->grow;
    p->v.y += p->dvy;
    if (p->v.y > lbl_806DB424) {
        p->v.x *= lbl_806DB428;
        p->v.z *= lbl_806DB428;
        p->v.y += lbl_806DB42C;
        p->c[1] = p->c[2] -= lbl_806DB430;
    } else if (p->v.y > lbl_806DB434) {
        p->v.x *= lbl_806DB438;
        p->v.z *= lbl_806DB438;
        p->c[1] = p->c[2] -= lbl_806DB43C;
        p->dvy *= lbl_806DB440;
    }
    p->v.x += p->dvx;
    p->v.z += p->dvz;
    p->c[1] = p->c[2] -= lbl_806DB444;
    p->speed -= lbl_806DB448;
    if (p->speed <= 0.1f) {
        p->speed = 0.1f;
    }
    p->alpha -= lbl_806DB43C;
}
#undef self

void clDNBress::Tick() {
    for (int i = 0; i < 20; i++) {
        if (!parts[i].active) {
            freeSlot = &parts[i];
        } else {
            PMF_CALL(this, upd)(&parts[i]);
            if (parts[i].alpha <= lbl_806DB400) {
                parts[i].active = 0;
            }
        }
    }
    if (g_gameMode == 2) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        Particle *p = &smoke[i];
        if (p->active == 1) {
            p->pos.y = p->v.y * p->speed + p->pos.y;
            p->scale += p->grow;
            p->speed -= lbl_806DB40C;
            p->alpha -= lbl_806DB40C;
            p->c[1] = p->c[2] += lbl_806DB40C;
            if (p->alpha < lbl_806DB400) {
                p->active = 0;
            }
        } else if (p->delay > 0) {
            p->delay--;
        } else {
            p->v.y = lbl_806DB414 * lbl_80495A94[randIdx] + lbl_806DB410;
            p->pos.x = DNBress_nm3_data_804EDF80[type][0] * lbl_80495A94[randIdx] + lbl_803D02A0[type].x;
            if (++randIdx >= 48) {
                randIdx = 0;
            }
            p->pos.y = lbl_803D02A0[type].y;
            p->pos.z = DNBress_nm3_data_804EDF80[type][2] * lbl_80495A94[randIdx] + lbl_803D02A0[type].z;
            p->scale = lbl_806DB418;
            p->alpha = lbl_806DB41C;
            p->speed = lbl_806DB41C * lbl_80495A94[randIdx] + lbl_806DB404;
            p->grow = lbl_806DB424 * lbl_80495A94[randIdx] + lbl_806DB420;
            p->active = 1;
            p->c[0] = DNBress_tick_rodata_803D0260[0];
            p->c[1] = DNBress_tick_rodata_803D0260[1];
            p->c[2] = DNBress_tick_rodata_803D0260[2];
            if (++randIdx >= 48) {
                randIdx = 0;
            }
        }
    }
}

static inline KartDriver *FindActiveKart() {
    KartDriver *kart = 0;
    for (int i = 0; i < 8; i++) {
        KartDriver *k = GetKartSlotKartVariant(i);
        if (k && k->airState == 0) {
            kart = k;
            break;
        }
    }
    return kart;
}

void clDNBress::Update() {
    if (model == 0 || fx == 0) {
        return;
    }
    switch (state) {
    case 0: {
        KartDriver *kart = FindActiveKart();
        if (kart == 0 && GetPlayerCarObject()) {
            kart = CarObject_GetRenderObj(GetPlayerCarObject());
        }
        if (kart) {
            HSD_JObj *jobj = GetJObj(model);
            Vec3f d;
            d.x = jobj->translate.x;
            d.y = jobj->translate.y;
            d.z = jobj->translate.z;
            d.x = KartDriver_GetKartRootMtx(kart)[3] - d.x;
            d.y = lbl_806DB400;
            d.z = KartDriver_GetKartRootMtx(kart)[11] - d.z;
            if (PSVECSquareMag(&d) < lbl_806D0548[type]) {
                state = 1;
            }
        }
        break;
    }
    case 1:
        Update__8GateAnimFv(anim);
        Tick();
        if (timer == 0) {
            timer = 0;
            x4c = 0;
            clNormal3D_SetScale(model, lbl_806DB400, 0, lbl_806DB404, lbl_806DB400, lbl_806DB400);
            fn_8023FE74(anim, 0, 0);
        } else if (timer == lbl_806DB3E8[type]) {
            HSD_JObj *jobj = joint;
            SetupJointMatrix(jobj);
            pos.x = jobj->mtx[0][3];
            pos.y = jobj->mtx[1][3];
            pos.z = jobj->mtx[2][3];
            if (g_gameMode != 2) {
                SoundMgr_PlaySE(0x3D);
                SoundMgr_SetPos(0x3D, &pos);
                SoundMgr_SetVolumeScale(0x3D, lbl_806DB408);
            }
        } else if (timer >= lbl_803D0240[0][type]) {
            state = 2;
            x4c = 1;
            timer = 0;
            fn_8023FE74(anim, 0, lbl_803D0240[0][type]);
            break;
        }
        timer++;
        break;
    case 2:
        Breathe();
        break;
    case 3:
        Update__8GateAnimFv(anim);
        Tick();
        if (timer == 0) {
            x4c = 2;
        } else if (timer >= lbl_803D0240[2][type]) {
            state = 4;
            timer = 0;
            break;
        }
        timer++;
        break;
    case 4:
        Tick();
        if (timer != 0 && timer >= lbl_803D0240[3][type]) {
            state = 1;
            timer = 0;
            break;
        }
        timer++;
        break;
    case 5:
        break;
    }
    Object_DriveAnimMatrix(model);
}

void clDNBress::Draw() {
    Mtx m;

    if (model == 0) {
        return;
    }
    if (hidden == 1) {
        return;
    }
    GetJObj(model);
    Object_RenderJObjTree(model, 7);
    if (fx == 0) {
        return;
    }
    GXChannel ch(Archive_GetRootJObj(fx), HSD_JObjGetDObj(Archive_GetRootJObj(fx)), 0x40000000, 1);
    for (int i = 0; i < 20; i++) {
        if (parts[i].active) {
            PSMTXScale(m, parts[i].scale, parts[i].scale, parts[i].scale);
            m[0][3] = parts[i].pos.x;
            m[1][3] = parts[i].pos.y;
            m[2][3] = parts[i].pos.z;
            Object_SetColorRGBA(fx, 0, parts[i].c[0], parts[i].c[1], parts[i].c[2], parts[i].alpha);
            ch.PushTransform(m);
        }
    }
    if (g_gameMode == 2) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        if (smoke[i].active == 1) {
            PSMTXScale(m, smoke[i].scale, smoke[i].scale, smoke[i].scale);
            m[0][3] = smoke[i].pos.x;
            m[1][3] = smoke[i].pos.y;
            m[2][3] = smoke[i].pos.z;
            Object_SetColorRGBA(fx, 0, smoke[i].c[0], smoke[i].c[1], smoke[i].c[2], smoke[i].alpha);
            ch.PushTransform(m);
        }
    }
}
