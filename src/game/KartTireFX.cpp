/* KartTireFX: per-kart tire model. Loads either the character's tire set
 * (sp_tire_set_*.dat) or the shared cart_tire.dat, resolves every tire,
 * grid and wheel-rotation joint by name, and switches the visible gear
 * stage (normal/kaku/oil/punk/snow) per side.
 *
 * The HSD JObj helpers below are this HSD version's jobj.h inlines (its
 * assert line numbers differ from melee's).
 *
 * Built with -inline deferred, so functions are written in reverse address
 * order: the compiler emits .text (and extab) reversed, while .rodata keeps
 * parse order. That is what puts the three local {1, 1, 1} scale
 * initializers first in .rodata (SetVisibleAll4Wheels, 84_8c, 88_90), then
 * the ResolveJoints strings, and the inline assert string last. */
#include "game/types/size_t.h"

typedef float Mtx[3][4];

#include "game/types/Vec3.h"

#include "game/types/HSD_JObj.h"

#include "game/types/clNormal3D.h"

void *operator new(size_t);
void operator delete(void *);

extern "C" {
void __assert(const char *file, int line, const char *cond);
void HSD_JObjSetMtxDirtySub(HSD_JObj *jobj);
void HSD_JObjSetupMatrixSub(HSD_JObj *jobj);
void HSD_JObjCheckDependAll(HSD_JObj *jobj);
void PSMTXCopy(const Mtx src, Mtx dst);
#include "game/clNormal3D.h"

float g_kartTireFxScaleByKind[13] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.75f
};
}

static inline bool HSD_JObjMtxIsDirty(HSD_JObj *jobj)
{
    bool result;
    if (!jobj) {
        __assert("jobj.h", 0x25d, "jobj");
    }
    result = false;
    if (!(jobj->flags & JOBJ_USER_DEFINED_MTX) && (jobj->flags & JOBJ_MTX_DIRTY)) {
        result = true;
    }
    return result;
}

#define HSD_JObjSetMtxDirty(jobj)                        \
    {                                                    \
        if (jobj != 0 && !HSD_JObjMtxIsDirty(jobj)) {    \
            HSD_JObjSetMtxDirtySub(jobj);                \
        }                                                \
    }

static inline void HSD_JObjSetMtxDirtyInline(HSD_JObj *jobj)
{
    HSD_JObjSetMtxDirty(jobj);
}

static inline void HSD_JObjSetupMatrix(HSD_JObj *jobj)
{
    if (!jobj || !HSD_JObjMtxIsDirty(jobj)) {
        return;
    }
    HSD_JObjSetupMatrixSub(jobj);
}

static inline void HSD_JObjSetRotationX(HSD_JObj *jobj, float x)
{
    if (!jobj) {
        __assert("jobj.h", 0x2a4, "jobj");
    }
    if (jobj->flags & JOBJ_USE_QUATERNION) {
        __assert("jobj.h", 0x2a5, "!(jobj->flags & JOBJ_USE_QUATERNION)");
    }
    jobj->rotate.x = x;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline void HSD_JObjSetScale(HSD_JObj *jobj, Vec3 *scale)
{
    if (!jobj) {
        __assert("jobj.h", 0x316, "jobj");
    }
    if (!scale) {
        __assert("jobj.h", 0x317, "scale");
    }
    jobj->scale = *scale;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        HSD_JObjSetMtxDirty(jobj);
    }
}

static inline float *HSD_JObjGetMtxPtr(HSD_JObj *jobj)
{
    if (!jobj) {
        __assert("jobj.h", 0x47c, "jobj");
    }
    HSD_JObjSetupMatrix(jobj);
    return jobj->mtx[0];
}

static inline void HSD_JObjCopyMtx(HSD_JObj *jobj, Mtx mtx)
{
    if (!jobj) {
        __assert("jobj.h", 0x495, "jobj");
    }
    if (!mtx) {
        __assert("jobj.h", 0x496, "mtx");
    }
    PSMTXCopy(mtx, jobj->mtx);
}

static inline void HSD_JObjSetUserMtx(HSD_JObj *jobj, Mtx mtx)
{
    HSD_JObjCopyMtx(jobj, mtx);
    jobj->flags |= (JOBJ_USER_DEFINED_MTX | JOBJ_MTX_INDEPEND_PARNT | JOBJ_MTX_INDEPEND_SRT);
    HSD_JObjSetMtxDirty(jobj);
}

static inline void HSD_JObjSetUserMtxP(HSD_JObj *jobj, float *mtx)
{
    HSD_JObjSetUserMtx(jobj, (float (*)[4])mtx);
}

#include "game/types/KartTireFX.h"

extern "C" {
}

KartTireFX::KartTireFX(int kind, int mode, HSD_JObj *srcFL, HSD_JObj *srcFR, HSD_JObj *srcRL,
                       HSD_JObj *srcRR)
{
    this->loaded = this->ResolveJoints(kind, mode);
    this->leftStage = 0;
    this->rightStage = 0;
    this->frontSpin = 0.0f;
    this->rearSpin = 0.0f;
    this->src[0] = srcFL;
    this->src[1] = srcFR;
    this->src[2] = srcRL;
    this->src[3] = srcRR;
    /* Never true; the target keeps both compares. */
    if (kind < 0 && kind >= 13) {
        this->scale.x = 1.0f;
        this->scale.y = 1.0f;
        this->scale.z = 1.0f;
    } else if (mode == 2 || mode == 3) {
        this->scale.x = 1.0f;
        this->scale.y = 1.0f;
        this->scale.z = 1.0f;
    } else {
        this->scale.x = g_kartTireFxScaleByKind[kind];
        this->scale.y = g_kartTireFxScaleByKind[kind];
        this->scale.z = g_kartTireFxScaleByKind[kind];
    }
}

KartTireFX::~KartTireFX()
{
    if (this->loaded == 1) {
        if (this->model) {
            delete this->model;
        }
        this->model = 0;
    }
}

extern "C" {
int KartTireFX::ApplyAndRender() {
    if (this->loaded == 0) {
        return 0;
    }
    if (this->tiresetFL) {
        HSD_JObjSetUserMtxP(this->tiresetFL, HSD_JObjGetMtxPtr(this->src[0]));
    }
    if (this->tiresetFR) {
        HSD_JObjSetUserMtxP(this->tiresetFR, HSD_JObjGetMtxPtr(this->src[1]));
    }
    if (this->tiresetRL) {
        HSD_JObjSetUserMtxP(this->tiresetRL, HSD_JObjGetMtxPtr(this->src[2]));
    }
    if (this->tiresetRR) {
        HSD_JObjSetUserMtxP(this->tiresetRR, HSD_JObjGetMtxPtr(this->src[3]));
    }

    if (this->rotFL) {
        HSD_JObjSetRotationX(this->rotFL, this->frontSpin);
    }
    if (this->rotFR) {
        HSD_JObjSetRotationX(this->rotFR, this->frontSpin);
    }
    if (this->rotRL) {
        HSD_JObjSetRotationX(this->rotRL, this->rearSpin);
    }
    if (this->rotRR) {
        HSD_JObjSetRotationX(this->rotRR, this->rearSpin);
    }
    this->ShowGearStageJObjs();
    HSD_JObjSetMtxDirtyInline(Archive_GetRootJObj(this->model));
    HSD_JObjCheckDependAll(Archive_GetRootJObj(this->model));
    Object_RenderJObjTree(this->model, 7);
    return 1;
}
void KartTireFX::SetPitch(float value) {
    this->frontSpin = value;
}
void KartTireFX::SetYaw(float value) {
    this->rearSpin = value;
}
void KartTireFX::AddSpinBoth(float delta) {
    this->frontSpin += delta;
    this->rearSpin += delta;
}
void KartTireFX::AddPitch(float delta) {
    this->frontSpin += delta;
}
void KartTireFX::AddYaw(float delta) {
    this->rearSpin += delta;
}
void KartTireFX::SetVisibleAll4Wheels(int stage) {
    this->leftStage = stage;
    this->rightStage = stage;
    if (stage == 0) {
        if (this->rotFL) {
            HSD_JObjSetScale(this->rotFL, &this->scale);
        }
        if (this->rotRL) {
            HSD_JObjSetScale(this->rotRL, &this->scale);
        }
        if (this->rotFR) {
            HSD_JObjSetScale(this->rotFR, &this->scale);
        }
        if (this->rotRR) {
            HSD_JObjSetScale(this->rotRR, &this->scale);
        }
    } else {
        Vec3 one = {1.0f, 1.0f, 1.0f};
        if (this->rotFL) {
            HSD_JObjSetScale(this->rotFL, &one);
        }
        if (this->rotRL) {
            HSD_JObjSetScale(this->rotRL, &one);
        }
        if (this->rotFR) {
            HSD_JObjSetScale(this->rotFR, &one);
        }
        if (this->rotRR) {
            HSD_JObjSetScale(this->rotRR, &one);
        }
    }
}
void KartTireFX::SetLeftStage(int stage) {
    this->leftStage = stage;
    if (this->leftStage == 0) {
        if (this->rotFL) {
            HSD_JObjSetScale(this->rotFL, &this->scale);
        }
        if (this->rotRL) {
            HSD_JObjSetScale(this->rotRL, &this->scale);
        }
    } else {
        Vec3 one = {1.0f, 1.0f, 1.0f};
        if (this->rotFL) {
            HSD_JObjSetScale(this->rotFL, &one);
        }
        if (this->rotRL) {
            HSD_JObjSetScale(this->rotRL, &one);
        }
    }
}
void KartTireFX::SetRightStage(int stage) {
    this->rightStage = stage;
    if (this->rightStage == 0) {
        if (this->rotFR) {
            HSD_JObjSetScale(this->rotFR, &this->scale);
        }
        if (this->rotRR) {
            HSD_JObjSetScale(this->rotRR, &this->scale);
        }
    } else {
        Vec3 one = {1.0f, 1.0f, 1.0f};
        if (this->rotFR) {
            HSD_JObjSetScale(this->rotFR, &one);
        }
        if (this->rotRR) {
            HSD_JObjSetScale(this->rotRR, &one);
        }
    }
}
unsigned char KartTireFX::ResolveJoints(int kind, int mode) {
    const char *tireSets[13] = {
        "sp_tire_set_mario.dat",   "sp_tire_set_luigi.dat",    "sp_tire_set_wario.dat",
        "sp_tire_set_peach.dat",   "sp_tire_set_koopa.dat",    "sp_tire_set_kinopio.dat",
        "sp_tire_set_donkey.dat",  "sp_tire_set_yoshi.dat",    "sp_tire_set_pacman.dat",
        "sp_tire_set_mspacman.dat", "sp_tire_set_monster.dat", "sp_tire_set_waluigi.dat",
        "sp_tire_set_mametch.dat",
    };

    if (mode == 2 || mode == 3) {
        this->model = new clNormal3D(tireSets[kind], 0);
    } else {
        this->model = new clNormal3D("cart_tire.dat", 0);
    }
    if (this->model == 0) {
        return 0;
    }
    this->kakuTireFL = ResolveJointByName(this->model, "cart_kaku_tire_fl_joint");
    this->kakuTireFR = ResolveJointByName(this->model, "cart_kaku_tire_fr_joint");
    this->kakuTireRL = ResolveJointByName(this->model, "cart_kaku_tire_rl_joint");
    this->kakuTireRR = ResolveJointByName(this->model, "cart_kaku_tire_rr_joint");
    this->oilTireFL = ResolveJointByName(this->model, "cart_oil_tire_fl_joint");
    this->oilTireFR = ResolveJointByName(this->model, "cart_oil_tire_fr_joint");
    this->oilTireRL = ResolveJointByName(this->model, "cart_oil_tire_rl_joint");
    this->oilTireRR = ResolveJointByName(this->model, "cart_oil_tire_rr_joint");
    this->oilGridFL = ResolveJointByName(this->model, "cart_oil_grid_fl_joint");
    this->oilGridFR = ResolveJointByName(this->model, "cart_oil_grid_fr_joint");
    this->oilGridRL = ResolveJointByName(this->model, "cart_oil_grid_rl_joint");
    this->oilGridRR = ResolveJointByName(this->model, "cart_oil_grid_rr_joint");
    this->nomalTireFL = ResolveJointByName(this->model, "cart_nomal_tire_fl_joint");
    this->nomalTireFR = ResolveJointByName(this->model, "cart_nomal_tire_fr_joint");
    this->nomalTireRL = ResolveJointByName(this->model, "cart_nomal_tire_rl_joint");
    this->nomalTireRR = ResolveJointByName(this->model, "cart_nomal_tire_rr_joint");
    this->tiresetFL = ResolveJointByName(this->model, "cart_tireset_fl_joint");
    this->tiresetFR = ResolveJointByName(this->model, "cart_tireset_fr_joint");
    this->tiresetRL = ResolveJointByName(this->model, "cart_tireset_rl_joint");
    this->tiresetRR = ResolveJointByName(this->model, "cart_tireset_rr_joint");
    this->rotFL = ResolveJointByName(this->model, "cart_tire_fl_rot_joint");
    this->rotFR = ResolveJointByName(this->model, "cart_tire_fr_rot_joint");
    this->rotRL = ResolveJointByName(this->model, "cart_tire_rl_rot_joint");
    this->rotRR = ResolveJointByName(this->model, "cart_tire_rr_rot_joint");
    this->punkTireFL = ResolveJointByName(this->model, "cart_punk_tire_fl_joint");
    this->punkTireFR = ResolveJointByName(this->model, "cart_punk_tire_fr_joint");
    this->punkTireRL = ResolveJointByName(this->model, "cart_punk_tire_rl_joint");
    this->punkTireRR = ResolveJointByName(this->model, "cart_punk_tire_rr_joint");
    this->punkGridFL = ResolveJointByName(this->model, "cart_punk_grid_fl_joint");
    this->punkGridFR = ResolveJointByName(this->model, "cart_punk_grid_fr_joint");
    this->punkGridRL = ResolveJointByName(this->model, "cart_punk_grid_rl_joint");
    this->punkGridRR = ResolveJointByName(this->model, "cart_punk_grid_rr_joint");
    this->snowTireFL = ResolveJointByName(this->model, "cart_snow_tire_fl_joint");
    this->snowTireFR = ResolveJointByName(this->model, "cart_snow_tire_fr_joint");
    this->snowTireRL = ResolveJointByName(this->model, "cart_snow_tire_rl_joint");
    this->snowTireRR = ResolveJointByName(this->model, "cart_snow_tire_rr_joint");
    return 1;
}
void KartTireFX::ShowGearStageJObjs() {
    if (this->leftStage == 0) {
        if (this->nomalTireFL) {
            JObj_Show(this->model, this->nomalTireFL, JOBJ_HIDDEN);
        }
        if (this->nomalTireRL) {
            JObj_Show(this->model, this->nomalTireRL, JOBJ_HIDDEN);
        }
    } else {
        if (this->nomalTireFL) {
            JObj_Hide(this->model, this->nomalTireFL, JOBJ_HIDDEN);
        }
        if (this->nomalTireRL) {
            JObj_Hide(this->model, this->nomalTireRL, JOBJ_HIDDEN);
        }
    }
    if (this->rightStage == 0) {
        if (this->nomalTireFR) {
            JObj_Show(this->model, this->nomalTireFR, JOBJ_HIDDEN);
        }
        if (this->nomalTireRR) {
            JObj_Show(this->model, this->nomalTireRR, JOBJ_HIDDEN);
        }
    } else {
        if (this->nomalTireRR) {
            JObj_Hide(this->model, this->nomalTireRR, JOBJ_HIDDEN);
        }
        if (this->nomalTireFR) {
            JObj_Hide(this->model, this->nomalTireFR, JOBJ_HIDDEN);
        }
    }
    if (this->leftStage == 1) {
        if (this->kakuTireFL) {
            JObj_Show(this->model, this->kakuTireFL, JOBJ_HIDDEN);
        }
        if (this->kakuTireRL) {
            JObj_Show(this->model, this->kakuTireRL, JOBJ_HIDDEN);
        }
    } else {
        if (this->kakuTireFL) {
            JObj_Hide(this->model, this->kakuTireFL, JOBJ_HIDDEN);
        }
        if (this->kakuTireRL) {
            JObj_Hide(this->model, this->kakuTireRL, JOBJ_HIDDEN);
        }
    }
    if (this->rightStage == 1) {
        if (this->kakuTireFR) {
            JObj_Show(this->model, this->kakuTireFR, JOBJ_HIDDEN);
        }
        if (this->kakuTireRR) {
            JObj_Show(this->model, this->kakuTireRR, JOBJ_HIDDEN);
        }
    } else {
        if (this->kakuTireFR) {
            JObj_Hide(this->model, this->kakuTireFR, JOBJ_HIDDEN);
        }
        if (this->kakuTireRR) {
            JObj_Hide(this->model, this->kakuTireRR, JOBJ_HIDDEN);
        }
    }
    if (this->leftStage == 4) {
        if (this->snowTireFL) {
            JObj_Show(this->model, this->snowTireFL, JOBJ_HIDDEN);
        }
        if (this->snowTireRL) {
            JObj_Show(this->model, this->snowTireRL, JOBJ_HIDDEN);
        }
    } else {
        if (this->snowTireFL) {
            JObj_Hide(this->model, this->snowTireFL, JOBJ_HIDDEN);
        }
        if (this->snowTireRL) {
            JObj_Hide(this->model, this->snowTireRL, JOBJ_HIDDEN);
        }
    }
    if (this->rightStage == 4) {
        if (this->snowTireFR) {
            JObj_Show(this->model, this->snowTireFR, JOBJ_HIDDEN);
        }
        if (this->snowTireRR) {
            JObj_Show(this->model, this->snowTireRR, JOBJ_HIDDEN);
        }
    } else {
        if (this->snowTireFR) {
            JObj_Hide(this->model, this->snowTireFR, JOBJ_HIDDEN);
        }
        if (this->snowTireRR) {
            JObj_Hide(this->model, this->snowTireRR, JOBJ_HIDDEN);
        }
    }
    if (this->leftStage == 2) {
        if (this->oilTireFL) {
            JObj_Show(this->model, this->oilTireFL, JOBJ_HIDDEN);
        }
        if (this->oilTireRL) {
            JObj_Show(this->model, this->oilTireRL, JOBJ_HIDDEN);
        }
        if (this->oilGridFL) {
            JObj_Show(this->model, this->oilGridFL, JOBJ_HIDDEN);
        }
        if (this->oilGridRL) {
            JObj_Show(this->model, this->oilGridRL, JOBJ_HIDDEN);
        }
    } else {
        if (this->oilTireFL) {
            JObj_Hide(this->model, this->oilTireFL, JOBJ_HIDDEN);
        }
        if (this->oilTireRL) {
            JObj_Hide(this->model, this->oilTireRL, JOBJ_HIDDEN);
        }
        if (this->oilGridFL) {
            JObj_Hide(this->model, this->oilGridFL, JOBJ_HIDDEN);
        }
        if (this->oilGridRL) {
            JObj_Hide(this->model, this->oilGridRL, JOBJ_HIDDEN);
        }
    }
    if (this->rightStage == 2) {
        if (this->oilTireFR) {
            JObj_Show(this->model, this->oilTireFR, JOBJ_HIDDEN);
        }
        if (this->oilTireRR) {
            JObj_Show(this->model, this->oilTireRR, JOBJ_HIDDEN);
        }
        if (this->oilGridFR) {
            JObj_Show(this->model, this->oilGridFR, JOBJ_HIDDEN);
        }
        if (this->oilGridRR) {
            JObj_Show(this->model, this->oilGridRR, JOBJ_HIDDEN);
        }
    } else {
        if (this->oilTireFR) {
            JObj_Hide(this->model, this->oilTireFR, JOBJ_HIDDEN);
        }
        if (this->oilTireRR) {
            JObj_Hide(this->model, this->oilTireRR, JOBJ_HIDDEN);
        }
        if (this->oilGridFR) {
            JObj_Hide(this->model, this->oilGridFR, JOBJ_HIDDEN);
        }
        if (this->oilGridRR) {
            JObj_Hide(this->model, this->oilGridRR, JOBJ_HIDDEN);
        }
    }
    if (this->leftStage == 3) {
        if (this->punkTireFL) {
            JObj_Show(this->model, this->punkTireFL, JOBJ_HIDDEN);
        }
        if (this->punkTireRL) {
            JObj_Show(this->model, this->punkTireRL, JOBJ_HIDDEN);
        }
        if (this->punkGridFL) {
            JObj_Show(this->model, this->punkGridFL, JOBJ_HIDDEN);
        }
        if (this->punkGridRL) {
            JObj_Show(this->model, this->punkGridRL, JOBJ_HIDDEN);
        }
    } else {
        if (this->punkTireFL) {
            JObj_Hide(this->model, this->punkTireFL, JOBJ_HIDDEN);
        }
        if (this->punkTireRL) {
            JObj_Hide(this->model, this->punkTireRL, JOBJ_HIDDEN);
        }
        if (this->punkGridFL) {
            JObj_Hide(this->model, this->punkGridFL, JOBJ_HIDDEN);
        }
        if (this->punkGridRL) {
            JObj_Hide(this->model, this->punkGridRL, JOBJ_HIDDEN);
        }
    }
    if (this->rightStage == 3) {
        if (this->punkGridFR) {
            JObj_Show(this->model, this->punkGridFR, JOBJ_HIDDEN);
        }
        if (this->punkGridRR) {
            JObj_Show(this->model, this->punkGridRR, JOBJ_HIDDEN);
        }
        if (this->punkTireFR) {
            JObj_Show(this->model, this->punkTireFR, JOBJ_HIDDEN);
        }
        if (this->punkTireRR) {
            JObj_Show(this->model, this->punkTireRR, JOBJ_HIDDEN);
        }
    } else {
        if (this->punkGridFR) {
            JObj_Hide(this->model, this->punkGridFR, JOBJ_HIDDEN);
        }
        if (this->punkGridRR) {
            JObj_Hide(this->model, this->punkGridRR, JOBJ_HIDDEN);
        }
        if (this->punkTireFR) {
            JObj_Hide(this->model, this->punkTireFR, JOBJ_HIDDEN);
        }
        if (this->punkTireRR) {
            JObj_Hide(this->model, this->punkTireRR, JOBJ_HIDDEN);
        }
    }
}

}
