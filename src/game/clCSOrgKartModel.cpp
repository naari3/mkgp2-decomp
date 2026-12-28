/*
 * 0x8021A430..0x8021B568: clCSOrgKartModel, the kart + driver model shown
 * on the character select (clFlowChara) and coin mileage screens (vtable __vt__16clCSOrgKartModel, base
 * __vt__18clCSModelInterface). One TU, built with -inline deferred and -RTTI on, so the
 * functions are written in reverse address order (ctor, dtor, Update, Draw).
 * The class action (RTTI + vtable) runs before the deferred ctor is
 * generated, so the ctor reaches the vtable through the .data section anchor
 * (g_orgKartCharaNames + 0x74), like TaMode (docs/matching_rules.md section 6).
 */

#include "game/GameIds.h"
#include "game/types/KartModelFiles.h"
#include "game/types/size_t.h"
#include "game/types/HSD_JObj.h"
#include "game/types/Vec.h"
#include "game/types/clNormal3D.h"
#include "game/types/CharacterData.h"
#include "game/types/operator_new.h"

extern "C" {
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/OrthoCam.h"
#include "game/PreviewLight.h"
#include "game/clNormal3D.h"
#include "game/clGame.h"
#include "game/types/str_fns.h"
}

#include "game/JObjInline.h"
#define CLCSORGKARTMODEL_IMPL
#include "game/types/clCSOrgKartModel.h"

static const int animIds[4] = {0, 5, 42, 43};

static const char *drivers[CHARA_COUNT] = {"mario", "luigi", "wario", "peach", "koopa", "kinopio", "donkey", "yoshi", "pacman", "mspacman", "monster", "waluigi", "mametch"};
static const char *tireFiles[CHARA_COUNT] = {"sp_tire_set_mario.dat", "sp_tire_set_luigi.dat", "sp_tire_set_wario.dat", "sp_tire_set_peach.dat", "sp_tire_set_koopa.dat", "sp_tire_set_kinopio.dat", "sp_tire_set_donkey.dat", "sp_tire_set_yoshi.dat", "sp_tire_set_pacman.dat", "sp_tire_set_mspacman.dat", "sp_tire_set_monster.dat", "sp_tire_set_waluigi.dat", "sp_tire_set_mametch.dat"};

/* A kart for the select screens, optionally with its driver (and Peach's
 * pony tail). Variant 2 and up use the character's own tyre set, others the
 * shared one; the tyres are moved onto the kart's tyre joints and every
 * special tyre shape in the file (big, square, oil, punk, snow) is hidden.
 * The driver starts in the pose at frame 30 of anims[0], with only the
 * "pa" and "fin" hands hidden. */
clCSOrgKartModel::clCSOrgKartModel(int character_, int variant, unsigned char withDriver, unsigned char flag) {
    OrthoCam_Acquire();
    PreviewLight_Acquire();
    SetViewOffset(0.0f, 0.0f);
    character = character_;
    animSel = 0;
    animTime = 0.0f;
    animEnd = 60.0f;
    kart = 0;
    tires = 0;
    driver = 0;
    driverAnim = 0;
    kartMtx = 0;
    for (int k = 0; k < 4; k++) {
        anims[k] = 0;
    }
    pony = 0;
    ponyJoint = 0;
    if (character < 0 || character >= CHARA_COUNT) {
        return;
    }
    KartModelFiles *ent = GetKartModelNameEntry(character, variant);
    CharacterData *cd = GetCharacterDataEntry(character);
    kart = new clNormal3D(ent->full, flag);
    char buf[0x20];
    if (withDriver == 1) {
        driver = new clNormal3D(cd->driver_model, flag);
        driverAnim = new clNormal3D(cd->bone_model, 0);
        driver->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
        switch (character) {
        case CHARA_PEACH:
            ponyJoint = driver->ResolveJointByName("chara_peach_pony_null_joint");
            pony = new clNormal3D("pony.dat", flag);
            pony->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 30.0f);
            break;
        }
        sprintf(buf, "chara_%s_hand_goo_joint", drivers[character]);
        handJoints[0] = driver->ResolveJointByName(buf);
        sprintf(buf, "chara_%s_hand_pa_joint", drivers[character]);
        handJoints[1] = driver->ResolveJointByName(buf);
        sprintf(buf, "chara_%s_hand_fin_joint", drivers[character]);
        handJoints[2] = driver->ResolveJointByName(buf);
        HSD_JObjSetFlags(handJoints[1], JOBJ_HIDDEN);
        HSD_JObjSetFlags(handJoints[2], JOBJ_HIDDEN);
    }
    if (variant >= 2) {
        tires = new clNormal3D(tireFiles[character_], flag);
    } else {
        tires = new clNormal3D("cart_tire.dat", flag);
    }
    tireJoints[0] = tires->ResolveJointByName("cart_tireset_fl_joint");
    tireJoints[1] = tires->ResolveJointByName("cart_tireset_fr_joint");
    tireJoints[2] = tires->ResolveJointByName("cart_tireset_rl_joint");
    tireJoints[3] = tires->ResolveJointByName("cart_tireset_rr_joint");
    Vec t;
    sprintf(buf, "%s_cart_tire_fl_joint", drivers[character]);
    HSD_JObjGetTranslation(kart->ResolveJointByName(buf), &t);
    HSD_JObjSetTranslate(tireJoints[0], &t);
    sprintf(buf, "%s_cart_tire_fr_joint", drivers[character]);
    HSD_JObjGetTranslation(kart->ResolveJointByName(buf), &t);
    HSD_JObjSetTranslate(tireJoints[1], &t);
    sprintf(buf, "%s_cart_tire_rl_joint", drivers[character]);
    HSD_JObjGetTranslation(kart->ResolveJointByName(buf), &t);
    HSD_JObjSetTranslate(tireJoints[2], &t);
    sprintf(buf, "%s_cart_tire_rr_joint", drivers[character]);
    HSD_JObjGetTranslation(kart->ResolveJointByName(buf), &t);
    HSD_JObjSetTranslate(tireJoints[3], &t);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_big_tire_fl_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_big_tire_fr_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_big_tire_rl_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_big_tire_rr_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_kaku_tire_fl_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_kaku_tire_fr_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_kaku_tire_rl_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_kaku_tire_rr_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_oil_tire_fl_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_oil_tire_fr_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_oil_tire_rl_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_oil_tire_rr_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_oil_grid_fl_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_oil_grid_fr_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_oil_grid_rl_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_oil_grid_rr_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_punk_grid_fl_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_punk_grid_fr_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_punk_grid_rl_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_punk_grid_rr_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_punk_tire_fl_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_punk_tire_fr_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_punk_tire_rl_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_punk_tire_rr_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_snow_tire_fl_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_snow_tire_fr_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_snow_tire_rl_joint"), JOBJ_HIDDEN);
    HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_snow_tire_rr_joint"), JOBJ_HIDDEN);
    if (withDriver == 1) {
        for (int i = 0; i < 4; i++) {
            anims[i] = new clNormal3D(cd->anims[animIds[i]], 0);
        }
        driverAnim->SetAnimLoop(30.0f, anims[0], 0.0f, 0.0f, 0.0f);
        driver->BlendOrCopyTimed(driverAnim->GetRootJObj(), driver->GetRootJObj(), 0.0f, 0);
        if (flag) {
            kart->SetFlags(0x40000000, 0);
            driver->SetFlags(0x40000000, 0);
        }
    }
}

clCSOrgKartModel::~clCSOrgKartModel() {
    if (kart != 0) {
        delete kart;
    }
    if (tires != 0) {
        delete tires;
    }
    if (driver != 0) {
        delete driver;
    }
    if (driverAnim != 0) {
        delete driverAnim;
    }
    for (int i = 0; i < 4; i++) {
        if (anims[i] != 0) {
            delete anims[i];
        }
    }
    if (pony != 0) {
        delete pony;
    }
    OrthoCam_Release();
    PreviewLight_Release();
}

/* Plays the driver animation for animSel (2 and 3 their own, anything else
 * anims[1]) on a loop of animEnd frames. With kartMtx the kart follows that
 * matrix (it sits in a 3D scene) instead of the preview camera. */
void clCSOrgKartModel::Update() {
    if (kartMtx != 0) {
        kart->SetAnimBinding(kartMtx, 0);
    }
    if (driver != 0) {
        clNormal3D *a;
        if (animSel == 2) {
            a = anims[2];
        } else if (animSel == 3) {
            a = anims[3];
        } else {
            a = anims[1];
        }
        driverAnim->SetAnimLoop(animTime, a, 0.0f, 0.0f, 0.0f);
        driver->BlendOrCopyTimed(driverAnim->GetRootJObj(), driver->GetRootJObj(), 0.0f, 0);
        driver->DriveAnimMatrix();
        if (pony != 0) {
            pony->Exec();
        }
        float t = animTime; /* the copy keeps one load and one store */
        t += 1.0f;
        animTime = t;
        if (t >= animEnd) {
            animTime = 0.0f;
        }
    }
}

void clCSOrgKartModel::Draw() {
    if (OrthoCam_GetView() != 0 && PreviewLight_Get() != 0) {
        if (kartMtx != 0) {
            kart->RenderJObjTree(7);
            tires->RenderJObjTree(7);
            if (driver != 0) {
                driver->RenderJObjTree(7);
            }
            DrawPony();
        } else {
            OrthoCam_GetView()->ShiftFrustum(viewX, viewY);
            if (OrthoCam_GetView()->Begin()) {
                PreviewLight_Get()->Apply();
                OrthoCam_GetView()->SetupLights();
                kart->RenderJObjTree(7);
                tires->RenderJObjTree(7);
                if (driver != 0) {
                    driver->RenderJObjTree(7);
                }
                DrawPony();
                OrthoCam_GetView()->End();
                PreviewLight_Get()->Deactivate();
            }
        }
    }
}

void clCSOrgKartModel::SetViewOffset(float x, float y) {
    viewX = x;
    viewY = y;
}

/* 0x8021A430..0x8021A7BC: the setters that apply a
 * colour or a transform to every model of the kart (kart and tires, then
 * the driver pair, then the pony). Emitted first, so written last. */
void clCSOrgKartModel::SetPos(float x, float y, float z) {
    if (this->kart != 0) {
        this->kart->SetJObjPositionXYZ(x, y, z);
        this->tires->SetJObjPositionXYZ(x, y, z);
        if (this->driver != 0) {
            this->driver->SetJObjPositionXYZ(x, y, z);
            this->driverAnim->SetJObjPositionXYZ(x, y, z);
        }
    }
}

void clCSOrgKartModel::SetScale(float x, float y, float z) {
    if (this->kart != 0) {
        this->kart->SetJObjScaleXYZ(x, y, z);
        this->tires->SetJObjScaleXYZ(x, y, z);
        if (this->driver != 0) {
            this->driver->SetJObjScaleXYZ(x, y, z);
            this->driverAnim->SetJObjScaleXYZ(x, y, z);
            if (this->pony != 0) {
                this->pony->SetJObjScaleXYZ(x, y, z);
            }
        }
    }
}

void clCSOrgKartModel::SetRotation(float x, float y, float z) {
    if (this->kart != 0) {
        this->kart->SetJObjRotationX(x);
        this->kart->SetJObjRotationY(y);
        this->kart->SetJObjRotationZ(z);
        this->tires->SetJObjRotationX(x);
        this->tires->SetJObjRotationY(y);
        this->tires->SetJObjRotationZ(z);
        if (this->driver != 0) {
            this->driver->SetJObjRotationX(x);
            this->driver->SetJObjRotationY(y);
            this->driver->SetJObjRotationZ(z);
            this->driverAnim->SetJObjRotationX(x);
            this->driverAnim->SetJObjRotationY(y);
            this->driverAnim->SetJObjRotationZ(z);
        }
    }
}

void clCSOrgKartModel::SetColor(float r, float gr, float b, float a) {
    if (this->kart != 0) {
        this->kart->SetColorRGBA(0, r, gr, b, a);
        this->tires->SetColorRGBA(0, r, gr, b, a);
        if (this->driver != 0) {
            this->driver->SetColorRGBA(0, r, gr, b, a);
            if (this->pony != 0) {
                this->pony->SetColorRGBA(0, r, gr, b, a);
            }
        }
    }
}

void clCSOrgKartModel::SetAlpha(float a) {
    if (this->kart != 0) {
        this->kart->SetColorAlphaOnly(a, 0);
        this->tires->SetColorAlphaOnly(a, 0);
        if (this->driver != 0) {
            this->driver->SetColorAlphaOnly(a, 0);
            if (this->pony != 0) {
                this->pony->SetColorAlphaOnly(a, 0);
            }
        }
    }
}
