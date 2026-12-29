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
 * initializers first in .rodata (SetStage, SetLeftStage, SetRightStage),
 * then the ResolveJoints strings, and the inline assert string last. */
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
#include "game/JObjInline.h"
extern "C" {
/* Wheel scale per CharacterId on the shared cart_tire.dat (Mametchi's are
 * smaller); a character's own tire set is not scaled. */
float g_kartTireScaleByCharacter[CHARA_COUNT] = {
    1.0f, /* CHARA_MARIO */
    1.0f, /* CHARA_LUIGI */
    1.0f, /* CHARA_WARIO */
    1.0f, /* CHARA_PEACH */
    1.0f, /* CHARA_BOWSER */
    1.0f, /* CHARA_TOAD */
    1.0f, /* CHARA_DK */
    1.0f, /* CHARA_YOSHI */
    1.0f, /* CHARA_PACMAN */
    1.0f, /* CHARA_MSPACMAN */
    1.0f, /* CHARA_BLINKY */
    1.0f, /* CHARA_WALUIGI */
    0.75f /* CHARA_MAMETCH */
};
}

KartTireFX::KartTireFX(int characterId, int kartType, HSD_JObj *srcFL, HSD_JObj *srcFR, HSD_JObj *srcRL,
                       HSD_JObj *srcRR) {
    this->loaded = this->ResolveJoints(characterId, kartType);
    this->leftStage = 0;
    this->rightStage = 0;
    this->SetFrontSpin(0.0f);
    this->SetRearSpin(0.0f);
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

/* Puts each tire set on its kart wheel's matrix, turns the wheels by the
 * front and rear spin, shows the joints of each side's stage and draws the
 * model (0 when it did not load). */
int KartTireFX::ApplyAndRender() {
    if (loaded == 0) {
        return 0;
    }
    if (tiresetFL) {
        HSD_JObjSetUserMtx(tiresetFL, HSD_JObjGetMtxPtr(src[0]));
    }
    if (tiresetFR) {
        HSD_JObjSetUserMtx(tiresetFR, HSD_JObjGetMtxPtr(src[1]));
    }
    if (tiresetRL) {
        HSD_JObjSetUserMtx(tiresetRL, HSD_JObjGetMtxPtr(src[2]));
    }
    if (tiresetRR) {
        HSD_JObjSetUserMtx(tiresetRR, HSD_JObjGetMtxPtr(src[3]));
    }

    if (rotFL) {
        HSD_JObjSetRotationX(rotFL, frontSpin);
    }
    if (rotFR) {
        HSD_JObjSetRotationX(rotFR, frontSpin);
    }
    if (rotRL) {
        HSD_JObjSetRotationX(rotRL, rearSpin);
    }
    if (rotRR) {
        HSD_JObjSetRotationX(rotRR, rearSpin);
    }
    ShowGearStageJObjs();
    HSD_JObjSetMtxDirty(model->GetRootJObj());
    HSD_JObjCheckDependAll(model->GetRootJObj());
    model->RenderJObjTree(7);
    return 1;
}
void KartTireFX::SetFrontSpin(float value) {
    frontSpin = value;
}
void KartTireFX::SetRearSpin(float value) {
    rearSpin = value;
}
void KartTireFX::AddSpin(float delta) {
    AddFrontSpin(delta);
    AddRearSpin(delta);
}
void KartTireFX::AddFrontSpin(float delta) {
    frontSpin += delta;
}
void KartTireFX::AddRearSpin(float delta) {
    rearSpin += delta;
}
/* The tire stage of all four wheels (SetLeftStage / SetRightStage: one
 * side): the normal tires get the kart's tire scale, the others scale 1. */
void KartTireFX::SetStage(int stage) {
    leftStage = stage;
    rightStage = stage;
    if (stage == TIRE_STAGE_NORMAL) {
        if (rotFL) {
            HSD_JObjSetScale(rotFL, &scale);
        }
        if (rotRL) {
            HSD_JObjSetScale(rotRL, &scale);
        }
        if (rotFR) {
            HSD_JObjSetScale(rotFR, &scale);
        }
        if (rotRR) {
            HSD_JObjSetScale(rotRR, &scale);
        }
    } else {
        Vec one = { 1.0f, 1.0f, 1.0f };
        if (rotFL) {
            HSD_JObjSetScale(rotFL, &one);
        }
        if (rotRL) {
            HSD_JObjSetScale(rotRL, &one);
        }
        if (rotFR) {
            HSD_JObjSetScale(rotFR, &one);
        }
        if (rotRR) {
            HSD_JObjSetScale(rotRR, &one);
        }
    }
}
/* The stage of the left wheels only (a puncture; see SetStage). */
void KartTireFX::SetLeftStage(int stage) {
    leftStage = stage;
    if (leftStage == TIRE_STAGE_NORMAL) {
        if (rotFL) {
            HSD_JObjSetScale(rotFL, &scale);
        }
        if (rotRL) {
            HSD_JObjSetScale(rotRL, &scale);
        }
    } else {
        Vec one = { 1.0f, 1.0f, 1.0f };
        if (rotFL) {
            HSD_JObjSetScale(rotFL, &one);
        }
        if (rotRL) {
            HSD_JObjSetScale(rotRL, &one);
        }
    }
}
/* The stage of the right wheels only (see SetStage). */
void KartTireFX::SetRightStage(int stage) {
    rightStage = stage;
    if (rightStage == TIRE_STAGE_NORMAL) {
        if (rotFR) {
            HSD_JObjSetScale(rotFR, &scale);
        }
        if (rotRR) {
            HSD_JObjSetScale(rotRR, &scale);
        }
    } else {
        Vec one = { 1.0f, 1.0f, 1.0f };
        if (rotFR) {
            HSD_JObjSetScale(rotFR, &one);
        }
        if (rotRR) {
            HSD_JObjSetScale(rotRR, &one);
        }
    }
}
/* Loads the character's own tire set for an original kart, else
 * cart_tire.dat, and finds every stage's tire and grid joints, the tire
 * sets and the rotating joints (1; 0 when the model did not load). */
unsigned char KartTireFX::ResolveJoints(int characterId, int kartType) {
    const char *tireSets[CHARA_COUNT] = {
        "sp_tire_set_mario.dat",    "sp_tire_set_luigi.dat",   "sp_tire_set_wario.dat",
        "sp_tire_set_peach.dat",    "sp_tire_set_koopa.dat",   "sp_tire_set_kinopio.dat",
        "sp_tire_set_donkey.dat",   "sp_tire_set_yoshi.dat",   "sp_tire_set_pacman.dat",
        "sp_tire_set_mspacman.dat", "sp_tire_set_monster.dat", "sp_tire_set_waluigi.dat",
        "sp_tire_set_mametch.dat",
    };

    if (kartType == KART_ORIGINAL || kartType == KART_ORIGINAL_ENHANCED) {
        model = new clNormal3D(tireSets[characterId], 0);
    } else {
        model = new clNormal3D("cart_tire.dat", 0);
    }
    if (model == 0) {
        return 0;
    }
    kakuTireFL = model->ResolveJointByName("cart_kaku_tire_fl_joint");
    kakuTireFR = model->ResolveJointByName("cart_kaku_tire_fr_joint");
    kakuTireRL = model->ResolveJointByName("cart_kaku_tire_rl_joint");
    kakuTireRR = model->ResolveJointByName("cart_kaku_tire_rr_joint");
    oilTireFL = model->ResolveJointByName("cart_oil_tire_fl_joint");
    oilTireFR = model->ResolveJointByName("cart_oil_tire_fr_joint");
    oilTireRL = model->ResolveJointByName("cart_oil_tire_rl_joint");
    oilTireRR = model->ResolveJointByName("cart_oil_tire_rr_joint");
    oilGridFL = model->ResolveJointByName("cart_oil_grid_fl_joint");
    oilGridFR = model->ResolveJointByName("cart_oil_grid_fr_joint");
    oilGridRL = model->ResolveJointByName("cart_oil_grid_rl_joint");
    oilGridRR = model->ResolveJointByName("cart_oil_grid_rr_joint");
    nomalTireFL = model->ResolveJointByName("cart_nomal_tire_fl_joint");
    nomalTireFR = model->ResolveJointByName("cart_nomal_tire_fr_joint");
    nomalTireRL = model->ResolveJointByName("cart_nomal_tire_rl_joint");
    nomalTireRR = model->ResolveJointByName("cart_nomal_tire_rr_joint");
    tiresetFL = model->ResolveJointByName("cart_tireset_fl_joint");
    tiresetFR = model->ResolveJointByName("cart_tireset_fr_joint");
    tiresetRL = model->ResolveJointByName("cart_tireset_rl_joint");
    tiresetRR = model->ResolveJointByName("cart_tireset_rr_joint");
    rotFL = model->ResolveJointByName("cart_tire_fl_rot_joint");
    rotFR = model->ResolveJointByName("cart_tire_fr_rot_joint");
    rotRL = model->ResolveJointByName("cart_tire_rl_rot_joint");
    rotRR = model->ResolveJointByName("cart_tire_rr_rot_joint");
    punkTireFL = model->ResolveJointByName("cart_punk_tire_fl_joint");
    punkTireFR = model->ResolveJointByName("cart_punk_tire_fr_joint");
    punkTireRL = model->ResolveJointByName("cart_punk_tire_rl_joint");
    punkTireRR = model->ResolveJointByName("cart_punk_tire_rr_joint");
    punkGridFL = model->ResolveJointByName("cart_punk_grid_fl_joint");
    punkGridFR = model->ResolveJointByName("cart_punk_grid_fr_joint");
    punkGridRL = model->ResolveJointByName("cart_punk_grid_rl_joint");
    punkGridRR = model->ResolveJointByName("cart_punk_grid_rr_joint");
    snowTireFL = model->ResolveJointByName("cart_snow_tire_fl_joint");
    snowTireFR = model->ResolveJointByName("cart_snow_tire_fr_joint");
    snowTireRL = model->ResolveJointByName("cart_snow_tire_rl_joint");
    snowTireRR = model->ResolveJointByName("cart_snow_tire_rr_joint");
    return 1;
}
/* Shows the tires (and grids) of each side's stage and hides the others. */
void KartTireFX::ShowGearStageJObjs() {
    if (leftStage == TIRE_STAGE_NORMAL) {
        if (nomalTireFL) {
            model->ShowJObj(nomalTireFL, JOBJ_HIDDEN);
        }
        if (nomalTireRL) {
            model->ShowJObj(nomalTireRL, JOBJ_HIDDEN);
        }
    } else {
        if (nomalTireFL) {
            model->HideJObj(nomalTireFL, JOBJ_HIDDEN);
        }
        if (nomalTireRL) {
            model->HideJObj(nomalTireRL, JOBJ_HIDDEN);
        }
    }
    if (rightStage == TIRE_STAGE_NORMAL) {
        if (nomalTireFR) {
            model->ShowJObj(nomalTireFR, JOBJ_HIDDEN);
        }
        if (nomalTireRR) {
            model->ShowJObj(nomalTireRR, JOBJ_HIDDEN);
        }
    } else {
        if (nomalTireRR) {
            model->HideJObj(nomalTireRR, JOBJ_HIDDEN);
        }
        if (nomalTireFR) {
            model->HideJObj(nomalTireFR, JOBJ_HIDDEN);
        }
    }
    if (leftStage == TIRE_STAGE_KAKU) {
        if (kakuTireFL) {
            model->ShowJObj(kakuTireFL, JOBJ_HIDDEN);
        }
        if (kakuTireRL) {
            model->ShowJObj(kakuTireRL, JOBJ_HIDDEN);
        }
    } else {
        if (kakuTireFL) {
            model->HideJObj(kakuTireFL, JOBJ_HIDDEN);
        }
        if (kakuTireRL) {
            model->HideJObj(kakuTireRL, JOBJ_HIDDEN);
        }
    }
    if (rightStage == TIRE_STAGE_KAKU) {
        if (kakuTireFR) {
            model->ShowJObj(kakuTireFR, JOBJ_HIDDEN);
        }
        if (kakuTireRR) {
            model->ShowJObj(kakuTireRR, JOBJ_HIDDEN);
        }
    } else {
        if (kakuTireFR) {
            model->HideJObj(kakuTireFR, JOBJ_HIDDEN);
        }
        if (kakuTireRR) {
            model->HideJObj(kakuTireRR, JOBJ_HIDDEN);
        }
    }
    if (leftStage == TIRE_STAGE_SNOW) {
        if (snowTireFL) {
            model->ShowJObj(snowTireFL, JOBJ_HIDDEN);
        }
        if (snowTireRL) {
            model->ShowJObj(snowTireRL, JOBJ_HIDDEN);
        }
    } else {
        if (snowTireFL) {
            model->HideJObj(snowTireFL, JOBJ_HIDDEN);
        }
        if (snowTireRL) {
            model->HideJObj(snowTireRL, JOBJ_HIDDEN);
        }
    }
    if (rightStage == TIRE_STAGE_SNOW) {
        if (snowTireFR) {
            model->ShowJObj(snowTireFR, JOBJ_HIDDEN);
        }
        if (snowTireRR) {
            model->ShowJObj(snowTireRR, JOBJ_HIDDEN);
        }
    } else {
        if (snowTireFR) {
            model->HideJObj(snowTireFR, JOBJ_HIDDEN);
        }
        if (snowTireRR) {
            model->HideJObj(snowTireRR, JOBJ_HIDDEN);
        }
    }
    if (leftStage == TIRE_STAGE_OIL) {
        if (oilTireFL) {
            model->ShowJObj(oilTireFL, JOBJ_HIDDEN);
        }
        if (oilTireRL) {
            model->ShowJObj(oilTireRL, JOBJ_HIDDEN);
        }
        if (oilGridFL) {
            model->ShowJObj(oilGridFL, JOBJ_HIDDEN);
        }
        if (oilGridRL) {
            model->ShowJObj(oilGridRL, JOBJ_HIDDEN);
        }
    } else {
        if (oilTireFL) {
            model->HideJObj(oilTireFL, JOBJ_HIDDEN);
        }
        if (oilTireRL) {
            model->HideJObj(oilTireRL, JOBJ_HIDDEN);
        }
        if (oilGridFL) {
            model->HideJObj(oilGridFL, JOBJ_HIDDEN);
        }
        if (oilGridRL) {
            model->HideJObj(oilGridRL, JOBJ_HIDDEN);
        }
    }
    if (rightStage == TIRE_STAGE_OIL) {
        if (oilTireFR) {
            model->ShowJObj(oilTireFR, JOBJ_HIDDEN);
        }
        if (oilTireRR) {
            model->ShowJObj(oilTireRR, JOBJ_HIDDEN);
        }
        if (oilGridFR) {
            model->ShowJObj(oilGridFR, JOBJ_HIDDEN);
        }
        if (oilGridRR) {
            model->ShowJObj(oilGridRR, JOBJ_HIDDEN);
        }
    } else {
        if (oilTireFR) {
            model->HideJObj(oilTireFR, JOBJ_HIDDEN);
        }
        if (oilTireRR) {
            model->HideJObj(oilTireRR, JOBJ_HIDDEN);
        }
        if (oilGridFR) {
            model->HideJObj(oilGridFR, JOBJ_HIDDEN);
        }
        if (oilGridRR) {
            model->HideJObj(oilGridRR, JOBJ_HIDDEN);
        }
    }
    if (leftStage == TIRE_STAGE_PUNK) {
        if (punkTireFL) {
            model->ShowJObj(punkTireFL, JOBJ_HIDDEN);
        }
        if (punkTireRL) {
            model->ShowJObj(punkTireRL, JOBJ_HIDDEN);
        }
        if (punkGridFL) {
            model->ShowJObj(punkGridFL, JOBJ_HIDDEN);
        }
        if (punkGridRL) {
            model->ShowJObj(punkGridRL, JOBJ_HIDDEN);
        }
    } else {
        if (punkTireFL) {
            model->HideJObj(punkTireFL, JOBJ_HIDDEN);
        }
        if (punkTireRL) {
            model->HideJObj(punkTireRL, JOBJ_HIDDEN);
        }
        if (punkGridFL) {
            model->HideJObj(punkGridFL, JOBJ_HIDDEN);
        }
        if (punkGridRL) {
            model->HideJObj(punkGridRL, JOBJ_HIDDEN);
        }
    }
    if (rightStage == TIRE_STAGE_PUNK) {
        if (punkGridFR) {
            model->ShowJObj(punkGridFR, JOBJ_HIDDEN);
        }
        if (punkGridRR) {
            model->ShowJObj(punkGridRR, JOBJ_HIDDEN);
        }
        if (punkTireFR) {
            model->ShowJObj(punkTireFR, JOBJ_HIDDEN);
        }
        if (punkTireRR) {
            model->ShowJObj(punkTireRR, JOBJ_HIDDEN);
        }
    } else {
        if (punkGridFR) {
            model->HideJObj(punkGridFR, JOBJ_HIDDEN);
        }
        if (punkGridRR) {
            model->HideJObj(punkGridRR, JOBJ_HIDDEN);
        }
        if (punkTireFR) {
            model->HideJObj(punkTireFR, JOBJ_HIDDEN);
        }
        if (punkTireRR) {
            model->HideJObj(punkTireRR, JOBJ_HIDDEN);
        }
    }
}
