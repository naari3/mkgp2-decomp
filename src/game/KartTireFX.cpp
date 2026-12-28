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
 * initializers first in .rodata (SetStage, 84_8c, 88_90), then
 * the ResolveJoints strings, and the inline assert string last. */
#include "game/types/size_t.h"
#include "game/GameIds.h"

#include "game/types/MtxTypes.h"

#include "game/types/Vec.h"

#include "game/types/HSD_JObj.h"

#include "game/types/clNormal3D.h"

#include "game/types/operator_new.h"
#include "game/types/KartTireFX.h"

#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/types/mtx_fns.h"
#include "game/clNormal3D.h"
extern "C" {

/* Wheel scale per CharacterId on the shared cart_tire.dat (Mametchi's are
 * smaller); a character's own tire set is not scaled. */
float g_kartTireScaleByCharacter[CHARA_COUNT] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.75f
};
}

static inline bool HSD_JObjMtxIsDirty(HSD_JObj *jobj) {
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

static inline void HSD_JObjSetMtxDirty(HSD_JObj *jobj) {
    if (jobj != 0 && !HSD_JObjMtxIsDirty(jobj)) {
        HSD_JObjSetMtxDirtySub(jobj);
    }
}

static inline void HSD_JObjSetupMatrix(HSD_JObj *jobj) {
    if (!jobj || !HSD_JObjMtxIsDirty(jobj)) {
        return;
    }
    HSD_JObjSetupMatrixSub(jobj);
}

static inline void HSD_JObjSetRotationX(HSD_JObj *jobj, float x) {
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

static inline void HSD_JObjSetScale(HSD_JObj *jobj, Vec *scale) {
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

static inline float *HSD_JObjGetMtxPtr(HSD_JObj *jobj) {
    if (!jobj) {
        __assert("jobj.h", 0x47c, "jobj");
    }
    HSD_JObjSetupMatrix(jobj);
    return jobj->mtx[0];
}

static inline void HSD_JObjCopyMtx(HSD_JObj *jobj, Mtx mtx) {
    if (!jobj) {
        __assert("jobj.h", 0x495, "jobj");
    }
    if (!mtx) {
        __assert("jobj.h", 0x496, "mtx");
    }
    PSMTXCopy(mtx, jobj->mtx);
}

static inline void HSD_JObjSetUserMtx(HSD_JObj *jobj, Mtx mtx) {
    HSD_JObjCopyMtx(jobj, mtx);
    jobj->flags |= (JOBJ_USER_DEFINED_MTX | JOBJ_MTX_INDEPEND_PARNT | JOBJ_MTX_INDEPEND_SRT);
    HSD_JObjSetMtxDirty(jobj);
}

static inline void HSD_JObjSetUserMtxP(HSD_JObj *jobj, float *mtx) {
    HSD_JObjSetUserMtx(jobj, (float(*)[4])mtx);
}

KartTireFX::KartTireFX(int characterId, int kartType, HSD_JObj *srcFL, HSD_JObj *srcFR, HSD_JObj *srcRL,
                       HSD_JObj *srcRR) {
    this->loaded = this->ResolveJoints(characterId, kartType);
    this->leftStage = 0;
    this->rightStage = 0;
    this->frontSpin = 0.0f;
    this->rearSpin = 0.0f;
    this->src[0] = srcFL;
    this->src[1] = srcFR;
    this->src[2] = srcRL;
    this->src[3] = srcRR;
    /* Never true; the target keeps both compares. */
    if (characterId < 0 && characterId >= CHARA_COUNT) {
        this->scale.x = 1.0f;
        this->scale.y = 1.0f;
        this->scale.z = 1.0f;
    } else if (kartType == KART_ORIGINAL || kartType == KART_ORIGINAL_ENHANCED) {
        this->scale.x = 1.0f;
        this->scale.y = 1.0f;
        this->scale.z = 1.0f;
    } else {
        this->scale.x = g_kartTireScaleByCharacter[characterId];
        this->scale.y = g_kartTireScaleByCharacter[characterId];
        this->scale.z = g_kartTireScaleByCharacter[characterId];
    }
}

KartTireFX::~KartTireFX() {
    if (this->loaded == 1) {
        if (this->model) {
            delete this->model;
        }
        this->model = 0;
    }
}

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
    HSD_JObjSetMtxDirty(this->model->GetRootJObj());
    HSD_JObjCheckDependAll(this->model->GetRootJObj());
    this->model->RenderJObjTree(7);
    return 1;
}
void KartTireFX::SetFrontSpin(float value) {
    this->frontSpin = value;
}
void KartTireFX::SetRearSpin(float value) {
    this->rearSpin = value;
}
void KartTireFX::AddSpin(float delta) {
    this->frontSpin += delta;
    this->rearSpin += delta;
}
void KartTireFX::AddFrontSpin(float delta) {
    this->frontSpin += delta;
}
void KartTireFX::AddRearSpin(float delta) {
    this->rearSpin += delta;
}
void KartTireFX::SetStage(int stage) {
    this->leftStage = stage;
    this->rightStage = stage;
    if (stage == TIRE_STAGE_NORMAL) {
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
        Vec one = { 1.0f, 1.0f, 1.0f };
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
    if (this->leftStage == TIRE_STAGE_NORMAL) {
        if (this->rotFL) {
            HSD_JObjSetScale(this->rotFL, &this->scale);
        }
        if (this->rotRL) {
            HSD_JObjSetScale(this->rotRL, &this->scale);
        }
    } else {
        Vec one = { 1.0f, 1.0f, 1.0f };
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
    if (this->rightStage == TIRE_STAGE_NORMAL) {
        if (this->rotFR) {
            HSD_JObjSetScale(this->rotFR, &this->scale);
        }
        if (this->rotRR) {
            HSD_JObjSetScale(this->rotRR, &this->scale);
        }
    } else {
        Vec one = { 1.0f, 1.0f, 1.0f };
        if (this->rotFR) {
            HSD_JObjSetScale(this->rotFR, &one);
        }
        if (this->rotRR) {
            HSD_JObjSetScale(this->rotRR, &one);
        }
    }
}
unsigned char KartTireFX::ResolveJoints(int characterId, int kartType) {
    const char *tireSets[CHARA_COUNT] = {
        "sp_tire_set_mario.dat",    "sp_tire_set_luigi.dat",   "sp_tire_set_wario.dat",
        "sp_tire_set_peach.dat",    "sp_tire_set_koopa.dat",   "sp_tire_set_kinopio.dat",
        "sp_tire_set_donkey.dat",   "sp_tire_set_yoshi.dat",   "sp_tire_set_pacman.dat",
        "sp_tire_set_mspacman.dat", "sp_tire_set_monster.dat", "sp_tire_set_waluigi.dat",
        "sp_tire_set_mametch.dat",
    };

    if (kartType == KART_ORIGINAL || kartType == KART_ORIGINAL_ENHANCED) {
        this->model = new clNormal3D(tireSets[characterId], 0);
    } else {
        this->model = new clNormal3D("cart_tire.dat", 0);
    }
    if (this->model == 0) {
        return 0;
    }
    this->kakuTireFL = this->model->ResolveJointByName("cart_kaku_tire_fl_joint");
    this->kakuTireFR = this->model->ResolveJointByName("cart_kaku_tire_fr_joint");
    this->kakuTireRL = this->model->ResolveJointByName("cart_kaku_tire_rl_joint");
    this->kakuTireRR = this->model->ResolveJointByName("cart_kaku_tire_rr_joint");
    this->oilTireFL = this->model->ResolveJointByName("cart_oil_tire_fl_joint");
    this->oilTireFR = this->model->ResolveJointByName("cart_oil_tire_fr_joint");
    this->oilTireRL = this->model->ResolveJointByName("cart_oil_tire_rl_joint");
    this->oilTireRR = this->model->ResolveJointByName("cart_oil_tire_rr_joint");
    this->oilGridFL = this->model->ResolveJointByName("cart_oil_grid_fl_joint");
    this->oilGridFR = this->model->ResolveJointByName("cart_oil_grid_fr_joint");
    this->oilGridRL = this->model->ResolveJointByName("cart_oil_grid_rl_joint");
    this->oilGridRR = this->model->ResolveJointByName("cart_oil_grid_rr_joint");
    this->nomalTireFL = this->model->ResolveJointByName("cart_nomal_tire_fl_joint");
    this->nomalTireFR = this->model->ResolveJointByName("cart_nomal_tire_fr_joint");
    this->nomalTireRL = this->model->ResolveJointByName("cart_nomal_tire_rl_joint");
    this->nomalTireRR = this->model->ResolveJointByName("cart_nomal_tire_rr_joint");
    this->tiresetFL = this->model->ResolveJointByName("cart_tireset_fl_joint");
    this->tiresetFR = this->model->ResolveJointByName("cart_tireset_fr_joint");
    this->tiresetRL = this->model->ResolveJointByName("cart_tireset_rl_joint");
    this->tiresetRR = this->model->ResolveJointByName("cart_tireset_rr_joint");
    this->rotFL = this->model->ResolveJointByName("cart_tire_fl_rot_joint");
    this->rotFR = this->model->ResolveJointByName("cart_tire_fr_rot_joint");
    this->rotRL = this->model->ResolveJointByName("cart_tire_rl_rot_joint");
    this->rotRR = this->model->ResolveJointByName("cart_tire_rr_rot_joint");
    this->punkTireFL = this->model->ResolveJointByName("cart_punk_tire_fl_joint");
    this->punkTireFR = this->model->ResolveJointByName("cart_punk_tire_fr_joint");
    this->punkTireRL = this->model->ResolveJointByName("cart_punk_tire_rl_joint");
    this->punkTireRR = this->model->ResolveJointByName("cart_punk_tire_rr_joint");
    this->punkGridFL = this->model->ResolveJointByName("cart_punk_grid_fl_joint");
    this->punkGridFR = this->model->ResolveJointByName("cart_punk_grid_fr_joint");
    this->punkGridRL = this->model->ResolveJointByName("cart_punk_grid_rl_joint");
    this->punkGridRR = this->model->ResolveJointByName("cart_punk_grid_rr_joint");
    this->snowTireFL = this->model->ResolveJointByName("cart_snow_tire_fl_joint");
    this->snowTireFR = this->model->ResolveJointByName("cart_snow_tire_fr_joint");
    this->snowTireRL = this->model->ResolveJointByName("cart_snow_tire_rl_joint");
    this->snowTireRR = this->model->ResolveJointByName("cart_snow_tire_rr_joint");
    return 1;
}
void KartTireFX::ShowGearStageJObjs() {
    if (this->leftStage == TIRE_STAGE_NORMAL) {
        if (this->nomalTireFL) {
            this->model->ShowJObj(this->nomalTireFL, JOBJ_HIDDEN);
        }
        if (this->nomalTireRL) {
            this->model->ShowJObj(this->nomalTireRL, JOBJ_HIDDEN);
        }
    } else {
        if (this->nomalTireFL) {
            this->model->HideJObj(this->nomalTireFL, JOBJ_HIDDEN);
        }
        if (this->nomalTireRL) {
            this->model->HideJObj(this->nomalTireRL, JOBJ_HIDDEN);
        }
    }
    if (this->rightStage == TIRE_STAGE_NORMAL) {
        if (this->nomalTireFR) {
            this->model->ShowJObj(this->nomalTireFR, JOBJ_HIDDEN);
        }
        if (this->nomalTireRR) {
            this->model->ShowJObj(this->nomalTireRR, JOBJ_HIDDEN);
        }
    } else {
        if (this->nomalTireRR) {
            this->model->HideJObj(this->nomalTireRR, JOBJ_HIDDEN);
        }
        if (this->nomalTireFR) {
            this->model->HideJObj(this->nomalTireFR, JOBJ_HIDDEN);
        }
    }
    if (this->leftStage == TIRE_STAGE_KAKU) {
        if (this->kakuTireFL) {
            this->model->ShowJObj(this->kakuTireFL, JOBJ_HIDDEN);
        }
        if (this->kakuTireRL) {
            this->model->ShowJObj(this->kakuTireRL, JOBJ_HIDDEN);
        }
    } else {
        if (this->kakuTireFL) {
            this->model->HideJObj(this->kakuTireFL, JOBJ_HIDDEN);
        }
        if (this->kakuTireRL) {
            this->model->HideJObj(this->kakuTireRL, JOBJ_HIDDEN);
        }
    }
    if (this->rightStage == TIRE_STAGE_KAKU) {
        if (this->kakuTireFR) {
            this->model->ShowJObj(this->kakuTireFR, JOBJ_HIDDEN);
        }
        if (this->kakuTireRR) {
            this->model->ShowJObj(this->kakuTireRR, JOBJ_HIDDEN);
        }
    } else {
        if (this->kakuTireFR) {
            this->model->HideJObj(this->kakuTireFR, JOBJ_HIDDEN);
        }
        if (this->kakuTireRR) {
            this->model->HideJObj(this->kakuTireRR, JOBJ_HIDDEN);
        }
    }
    if (this->leftStage == TIRE_STAGE_SNOW) {
        if (this->snowTireFL) {
            this->model->ShowJObj(this->snowTireFL, JOBJ_HIDDEN);
        }
        if (this->snowTireRL) {
            this->model->ShowJObj(this->snowTireRL, JOBJ_HIDDEN);
        }
    } else {
        if (this->snowTireFL) {
            this->model->HideJObj(this->snowTireFL, JOBJ_HIDDEN);
        }
        if (this->snowTireRL) {
            this->model->HideJObj(this->snowTireRL, JOBJ_HIDDEN);
        }
    }
    if (this->rightStage == TIRE_STAGE_SNOW) {
        if (this->snowTireFR) {
            this->model->ShowJObj(this->snowTireFR, JOBJ_HIDDEN);
        }
        if (this->snowTireRR) {
            this->model->ShowJObj(this->snowTireRR, JOBJ_HIDDEN);
        }
    } else {
        if (this->snowTireFR) {
            this->model->HideJObj(this->snowTireFR, JOBJ_HIDDEN);
        }
        if (this->snowTireRR) {
            this->model->HideJObj(this->snowTireRR, JOBJ_HIDDEN);
        }
    }
    if (this->leftStage == TIRE_STAGE_OIL) {
        if (this->oilTireFL) {
            this->model->ShowJObj(this->oilTireFL, JOBJ_HIDDEN);
        }
        if (this->oilTireRL) {
            this->model->ShowJObj(this->oilTireRL, JOBJ_HIDDEN);
        }
        if (this->oilGridFL) {
            this->model->ShowJObj(this->oilGridFL, JOBJ_HIDDEN);
        }
        if (this->oilGridRL) {
            this->model->ShowJObj(this->oilGridRL, JOBJ_HIDDEN);
        }
    } else {
        if (this->oilTireFL) {
            this->model->HideJObj(this->oilTireFL, JOBJ_HIDDEN);
        }
        if (this->oilTireRL) {
            this->model->HideJObj(this->oilTireRL, JOBJ_HIDDEN);
        }
        if (this->oilGridFL) {
            this->model->HideJObj(this->oilGridFL, JOBJ_HIDDEN);
        }
        if (this->oilGridRL) {
            this->model->HideJObj(this->oilGridRL, JOBJ_HIDDEN);
        }
    }
    if (this->rightStage == TIRE_STAGE_OIL) {
        if (this->oilTireFR) {
            this->model->ShowJObj(this->oilTireFR, JOBJ_HIDDEN);
        }
        if (this->oilTireRR) {
            this->model->ShowJObj(this->oilTireRR, JOBJ_HIDDEN);
        }
        if (this->oilGridFR) {
            this->model->ShowJObj(this->oilGridFR, JOBJ_HIDDEN);
        }
        if (this->oilGridRR) {
            this->model->ShowJObj(this->oilGridRR, JOBJ_HIDDEN);
        }
    } else {
        if (this->oilTireFR) {
            this->model->HideJObj(this->oilTireFR, JOBJ_HIDDEN);
        }
        if (this->oilTireRR) {
            this->model->HideJObj(this->oilTireRR, JOBJ_HIDDEN);
        }
        if (this->oilGridFR) {
            this->model->HideJObj(this->oilGridFR, JOBJ_HIDDEN);
        }
        if (this->oilGridRR) {
            this->model->HideJObj(this->oilGridRR, JOBJ_HIDDEN);
        }
    }
    if (this->leftStage == TIRE_STAGE_PUNK) {
        if (this->punkTireFL) {
            this->model->ShowJObj(this->punkTireFL, JOBJ_HIDDEN);
        }
        if (this->punkTireRL) {
            this->model->ShowJObj(this->punkTireRL, JOBJ_HIDDEN);
        }
        if (this->punkGridFL) {
            this->model->ShowJObj(this->punkGridFL, JOBJ_HIDDEN);
        }
        if (this->punkGridRL) {
            this->model->ShowJObj(this->punkGridRL, JOBJ_HIDDEN);
        }
    } else {
        if (this->punkTireFL) {
            this->model->HideJObj(this->punkTireFL, JOBJ_HIDDEN);
        }
        if (this->punkTireRL) {
            this->model->HideJObj(this->punkTireRL, JOBJ_HIDDEN);
        }
        if (this->punkGridFL) {
            this->model->HideJObj(this->punkGridFL, JOBJ_HIDDEN);
        }
        if (this->punkGridRL) {
            this->model->HideJObj(this->punkGridRL, JOBJ_HIDDEN);
        }
    }
    if (this->rightStage == TIRE_STAGE_PUNK) {
        if (this->punkGridFR) {
            this->model->ShowJObj(this->punkGridFR, JOBJ_HIDDEN);
        }
        if (this->punkGridRR) {
            this->model->ShowJObj(this->punkGridRR, JOBJ_HIDDEN);
        }
        if (this->punkTireFR) {
            this->model->ShowJObj(this->punkTireFR, JOBJ_HIDDEN);
        }
        if (this->punkTireRR) {
            this->model->ShowJObj(this->punkTireRR, JOBJ_HIDDEN);
        }
    } else {
        if (this->punkGridFR) {
            this->model->HideJObj(this->punkGridFR, JOBJ_HIDDEN);
        }
        if (this->punkGridRR) {
            this->model->HideJObj(this->punkGridRR, JOBJ_HIDDEN);
        }
        if (this->punkTireFR) {
            this->model->HideJObj(this->punkTireFR, JOBJ_HIDDEN);
        }
        if (this->punkTireRR) {
            this->model->HideJObj(this->punkTireRR, JOBJ_HIDDEN);
        }
    }
}
