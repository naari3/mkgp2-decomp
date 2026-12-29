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


#include "game/types/Vec.h"

#include "game/types/HSD_JObj.h"

#include "game/types/clNormal3D.h"

#include "game/types/operator_new.h"
#include "game/types/KartTireFX.h"

#include "sysdolphin/baselib/jobj.h"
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
    loaded = ResolveJoints(characterId, kartType);
    leftStage = 0;
    rightStage = 0;
    SetFrontSpin(0.0f);
    SetRearSpin(0.0f);
    src[0] = srcFL;
    src[1] = srcFR;
    src[2] = srcRL;
    src[3] = srcRR;
    /* Never true; the target keeps both compares. */
    if (characterId < 0 && characterId >= CHARA_COUNT) {
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
    } else if (kartType == KART_ORIGINAL || kartType == KART_ORIGINAL_ENHANCED) {
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
    } else {
        scale.x = g_kartTireScaleByCharacter[characterId];
        scale.y = g_kartTireScaleByCharacter[characterId];
        scale.z = g_kartTireScaleByCharacter[characterId];
    }
}

KartTireFX::~KartTireFX() {
    if (loaded == 1) {
        if (model) {
            delete model;
        }
        model = 0;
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
/* Shows or hides a part, when the kart model has it. */
inline void KartTireFX::ShowPart(HSD_JObj *part)
{
    if (part) {
        model->ShowJObj(part, JOBJ_HIDDEN);
    }
}

inline void KartTireFX::HidePart(HSD_JObj *part)
{
    if (part) {
        model->HideJObj(part, JOBJ_HIDDEN);
    }
}

/* Shows the tires (and grids) of each side's stage and hides the others. */
void KartTireFX::ShowGearStageJObjs() {
    if (leftStage == TIRE_STAGE_NORMAL) {
        ShowPart(nomalTireFL);
        ShowPart(nomalTireRL);
    } else {
        HidePart(nomalTireFL);
        HidePart(nomalTireRL);
    }
    if (rightStage == TIRE_STAGE_NORMAL) {
        ShowPart(nomalTireFR);
        ShowPart(nomalTireRR);
    } else {
        HidePart(nomalTireRR);
        HidePart(nomalTireFR);
    }
    if (leftStage == TIRE_STAGE_KAKU) {
        ShowPart(kakuTireFL);
        ShowPart(kakuTireRL);
    } else {
        HidePart(kakuTireFL);
        HidePart(kakuTireRL);
    }
    if (rightStage == TIRE_STAGE_KAKU) {
        ShowPart(kakuTireFR);
        ShowPart(kakuTireRR);
    } else {
        HidePart(kakuTireFR);
        HidePart(kakuTireRR);
    }
    if (leftStage == TIRE_STAGE_SNOW) {
        ShowPart(snowTireFL);
        ShowPart(snowTireRL);
    } else {
        HidePart(snowTireFL);
        HidePart(snowTireRL);
    }
    if (rightStage == TIRE_STAGE_SNOW) {
        ShowPart(snowTireFR);
        ShowPart(snowTireRR);
    } else {
        HidePart(snowTireFR);
        HidePart(snowTireRR);
    }
    if (leftStage == TIRE_STAGE_OIL) {
        ShowPart(oilTireFL);
        ShowPart(oilTireRL);
        ShowPart(oilGridFL);
        ShowPart(oilGridRL);
    } else {
        HidePart(oilTireFL);
        HidePart(oilTireRL);
        HidePart(oilGridFL);
        HidePart(oilGridRL);
    }
    if (rightStage == TIRE_STAGE_OIL) {
        ShowPart(oilTireFR);
        ShowPart(oilTireRR);
        ShowPart(oilGridFR);
        ShowPart(oilGridRR);
    } else {
        HidePart(oilTireFR);
        HidePart(oilTireRR);
        HidePart(oilGridFR);
        HidePart(oilGridRR);
    }
    if (leftStage == TIRE_STAGE_PUNK) {
        ShowPart(punkTireFL);
        ShowPart(punkTireRL);
        ShowPart(punkGridFL);
        ShowPart(punkGridRL);
    } else {
        HidePart(punkTireFL);
        HidePart(punkTireRL);
        HidePart(punkGridFL);
        HidePart(punkGridRL);
    }
    if (rightStage == TIRE_STAGE_PUNK) {
        ShowPart(punkGridFR);
        ShowPart(punkGridRR);
        ShowPart(punkTireFR);
        ShowPart(punkTireRR);
    } else {
        HidePart(punkGridFR);
        HidePart(punkGridRR);
        HidePart(punkTireFR);
        HidePart(punkTireRR);
    }
}
