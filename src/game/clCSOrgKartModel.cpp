/*
 * 0x8021A430..0x8021B568: clCSOrgKartModel, the kart + driver model shown
 * on the result / course select screens (vtable __vt__16clCSOrgKartModel, base
 * __vt__18clCSModelInterface). One TU, built with -inline deferred and -RTTI on, so the
 * functions are written in reverse address order (ctor, dtor, Update, Draw).
 * The class action (RTTI + vtable) runs before the deferred ctor is
 * generated, so the ctor reaches the vtable through the .data section anchor
 * (g_orgKartCharaNames + 0x74), like TaMode (docs/matching_rules.md section 6).
 */

#include "game/types/KartModelFiles.h"
#include "game/types/size_t.h"
#include "game/types/HSD_JObj.h"

#include "game/types/Vec3.h"

#include "game/types/clNormal3D.h"

#include "game/types/CharacterData.h"

void *operator new(size_t size);
void operator delete(void *p) throw();

extern "C" {
void __assert(const char *file, int line, const char *expr);
void HSD_JObjSetupMatrixSub(HSD_JObj *jobj);
void HSD_JObjSetMtxDirtySub(HSD_JObj *jobj);
void HSD_JObjSetFlags(HSD_JObj *jobj, unsigned int flags);
void HSD_JObjSetFlagsAll(HSD_JObj *jobj, unsigned int flags);
#include "game/OrthoCam.h"
void *PreviewLight_Get(void);
void PreviewLight_Apply(void *l);
void PreviewLight_Deactivate(void *l);
void PreviewLight_Release(void);
void PreviewLight_Acquire(void);
void Object_RenderJObjTree(clNormal3D *n, int mask);
void Object_SetColorAlphaOnly(clNormal3D *obj, float a, int mode);
void Object_SetColorRGBA(clNormal3D *obj, int mode, float r, float g, float b, float a);
void Object_SetJObjRotationX(clNormal3D *obj, float v);
void Object_SetJObjRotationY(clNormal3D *obj, float v);
void Object_SetJObjRotationZ(clNormal3D *obj, float v);
void Object_SetJObjScaleXYZ(clNormal3D *obj, float x, float y, float z);
void Object_SetJObjPositionXYZ(clNormal3D *obj, float x, float y, float z);
void Object_SetAnimBinding(clNormal3D *n, void *anim, int a);
void Object_DriveAnimMatrix(clNormal3D *n);
void clNormal3D_Exec(clNormal3D *n);
void clNormal3D_SetAnimLoop(clNormal3D *n, float t, void *anim, float a, float b, float c);
void clNormal3D_SetFlags(clNormal3D *n, unsigned int flags, int a);
HSD_JObj *Archive_GetRootJObj(clNormal3D *n);
void ObjectTree_BlendOrCopy_Timed(clNormal3D *n, HSD_JObj *src, HSD_JObj *dst, float t, int a);
HSD_JObj *ResolveJointByName(clNormal3D *n, const char *name);
KartModelFiles *GetKartModelNameEntry(int character, int variant);
CharacterData *GetCharacterDataEntry(int character);
int sprintf(char *buf, const char *fmt, ...);
}

#include "game/JObjInline.h"
#define CLCSORGKARTMODEL_IMPL
#include "game/types/clCSOrgKartModel.h"

static const int animIds[4] = {0, 5, 42, 43};

static const char *drivers[13] = {"mario", "luigi", "wario", "peach", "koopa", "kinopio", "donkey", "yoshi", "pacman", "mspacman", "monster", "waluigi", "mametch"};
static const char *tireFiles[13] = {"sp_tire_set_mario.dat", "sp_tire_set_luigi.dat", "sp_tire_set_wario.dat", "sp_tire_set_peach.dat", "sp_tire_set_koopa.dat", "sp_tire_set_kinopio.dat", "sp_tire_set_donkey.dat", "sp_tire_set_yoshi.dat", "sp_tire_set_pacman.dat", "sp_tire_set_mspacman.dat", "sp_tire_set_monster.dat", "sp_tire_set_waluigi.dat", "sp_tire_set_mametch.dat"};


#pragma push
#pragma optimize_for_size on
clCSOrgKartModel::clCSOrgKartModel(int character_, int variant, unsigned char withDriver, unsigned char flag) {
    OrthoCam_Acquire();
    PreviewLight_Acquire();
    viewX = 0.0f;
    viewY = 0.0f;
    character = character_;
    animSel = 0;
    animTime = 0.0f;
    animEnd = 60.0f;
    kart = 0;
    tires = 0;
    driver = 0;
    driverAnim = 0;
    kartMtx = 0;
    anims[0] = 0;
    anims[1] = 0;
    anims[2] = 0;
    anims[3] = 0;
    pony = 0;
    ponyJoint = 0;
    if (character < 0 || character >= 13) {
        return;
    }
    KartModelFiles *ent = GetKartModelNameEntry(character, variant);
    CharacterData *cd = GetCharacterDataEntry(character);
    kart = new clNormal3D(ent->full, flag);
    char buf[0x20];
    if (withDriver == 1) {
        driver = new clNormal3D(cd->driver_model, flag);
        driverAnim = new clNormal3D(cd->bone_model, 0);
        clNormal3D_SetAnimLoop(driver, 0.0f, 0, 1.0f, 0.0f, 0.0f);
        switch (character) {
        case 3:
            ponyJoint = ResolveJointByName(driver, "chara_peach_pony_null_joint");
            pony = new clNormal3D("pony.dat", flag);
            clNormal3D_SetAnimLoop(pony, 0.0f, 0, 1.0f, 0.0f, 30.0f);
            break;
        }
        sprintf(buf, "chara_%s_hand_goo_joint", drivers[character]);
        handJoints[0] = ResolveJointByName(driver, buf);
        sprintf(buf, "chara_%s_hand_pa_joint", drivers[character]);
        handJoints[1] = ResolveJointByName(driver, buf);
        sprintf(buf, "chara_%s_hand_fin_joint", drivers[character]);
        handJoints[2] = ResolveJointByName(driver, buf);
        HSD_JObjSetFlags(handJoints[1], JOBJ_HIDDEN);
        HSD_JObjSetFlags(handJoints[2], JOBJ_HIDDEN);
    }
    if (variant >= 2) {
        tires = new clNormal3D(tireFiles[character_], flag);
    } else {
        tires = new clNormal3D("cart_tire.dat", flag);
    }
    tireJoints[0] = ResolveJointByName(tires, "cart_tireset_fl_joint");
    tireJoints[1] = ResolveJointByName(tires, "cart_tireset_fr_joint");
    tireJoints[2] = ResolveJointByName(tires, "cart_tireset_rl_joint");
    tireJoints[3] = ResolveJointByName(tires, "cart_tireset_rr_joint");
    Vec3 t;
    sprintf(buf, "%s_cart_tire_fl_joint", drivers[character]);
    HSD_JObjGetTranslation(ResolveJointByName(kart, buf), &t);
    HSD_JObjSetTranslate(tireJoints[0], &t);
    sprintf(buf, "%s_cart_tire_fr_joint", drivers[character]);
    HSD_JObjGetTranslation(ResolveJointByName(kart, buf), &t);
    HSD_JObjSetTranslate(tireJoints[1], &t);
    sprintf(buf, "%s_cart_tire_rl_joint", drivers[character]);
    HSD_JObjGetTranslation(ResolveJointByName(kart, buf), &t);
    HSD_JObjSetTranslate(tireJoints[2], &t);
    sprintf(buf, "%s_cart_tire_rr_joint", drivers[character]);
    HSD_JObjGetTranslation(ResolveJointByName(kart, buf), &t);
    HSD_JObjSetTranslate(tireJoints[3], &t);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_big_tire_fl_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_big_tire_fr_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_big_tire_rl_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_big_tire_rr_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_kaku_tire_fl_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_kaku_tire_fr_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_kaku_tire_rl_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_kaku_tire_rr_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_oil_tire_fl_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_oil_tire_fr_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_oil_tire_rl_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_oil_tire_rr_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_oil_grid_fl_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_oil_grid_fr_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_oil_grid_rl_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_oil_grid_rr_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_punk_grid_fl_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_punk_grid_fr_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_punk_grid_rl_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_punk_grid_rr_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_punk_tire_fl_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_punk_tire_fr_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_punk_tire_rl_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_punk_tire_rr_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_snow_tire_fl_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_snow_tire_fr_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_snow_tire_rl_joint"), 0x10);
    HSD_JObjSetFlagsAll(ResolveJointByName(tires, "cart_snow_tire_rr_joint"), 0x10);
    if (withDriver == 1) {
        const int *id = animIds;
        for (int i = 0; i < 4; id++, i++) {
            anims[i] = new clNormal3D(cd->anims[*id], 0);
        }
        clNormal3D_SetAnimLoop(driverAnim, 30.0f, anims[0], 0.0f, 0.0f, 0.0f);
        ObjectTree_BlendOrCopy_Timed(driver, Archive_GetRootJObj(driverAnim), Archive_GetRootJObj(driver), 0.0f, 0);
        if (flag) {
            clNormal3D_SetFlags(kart, 0x40000000, 0);
            clNormal3D_SetFlags(driver, 0x40000000, 0);
        }
    }
}

#pragma pop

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

void clCSOrgKartModel::Update() {
    if (kartMtx != 0) {
        Object_SetAnimBinding(kart, kartMtx, 0);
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
        clNormal3D_SetAnimLoop(driverAnim, animTime, a, 0.0f, 0.0f, 0.0f);
        ObjectTree_BlendOrCopy_Timed(driver, Archive_GetRootJObj(driverAnim), Archive_GetRootJObj(driver), 0.0f, 0);
        Object_DriveAnimMatrix(driver);
        if (pony != 0) {
            clNormal3D_Exec(pony);
        }
        float t = animTime;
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
            Object_RenderJObjTree(kart, 7);
            Object_RenderJObjTree(tires, 7);
            if (driver != 0) {
                Object_RenderJObjTree(driver, 7);
            }
            DrawPony();
        } else {
            CamView_ShiftFrustum(OrthoCam_GetView(), viewX, viewY);
            if (CamView_Begin(OrthoCam_GetView())) {
                PreviewLight_Apply(PreviewLight_Get());
                CamView_SetupLights(OrthoCam_GetView());
                Object_RenderJObjTree(kart, 7);
                Object_RenderJObjTree(tires, 7);
                if (driver != 0) {
                    Object_RenderJObjTree(driver, 7);
                }
                DrawPony();
                CamView_End(OrthoCam_GetView());
                PreviewLight_Deactivate(PreviewLight_Get());
            }
        }
    }
}


extern "C" void clCSOrgKartModel_SetViewOffset(clCSOrgKartModel *m, float x, float y) {
    m->viewX = x;
    m->viewY = y;
}

/* ---- was ObjGroup.c (0x8021A430..0x8021A7BC): the setters that apply a
 * colour or a transform to every model of the kart (kart and tires, then
 * the driver pair, then the pony). Emitted first, so written last. ---- */
extern "C" void ObjGroup_SetPos(clCSOrgKartModel *g, float x, float y, float z) {
    if (g->kart != 0) {
        Object_SetJObjPositionXYZ(g->kart, x, y, z);
        Object_SetJObjPositionXYZ(g->tires, x, y, z);
        if (g->driver != 0) {
            Object_SetJObjPositionXYZ(g->driver, x, y, z);
            Object_SetJObjPositionXYZ(g->driverAnim, x, y, z);
        }
    }
}

extern "C" void ObjGroup_SetScale(clCSOrgKartModel *g, float x, float y, float z) {
    if (g->kart != 0) {
        Object_SetJObjScaleXYZ(g->kart, x, y, z);
        Object_SetJObjScaleXYZ(g->tires, x, y, z);
        if (g->driver != 0) {
            Object_SetJObjScaleXYZ(g->driver, x, y, z);
            Object_SetJObjScaleXYZ(g->driverAnim, x, y, z);
            if (g->pony != 0) {
                Object_SetJObjScaleXYZ(g->pony, x, y, z);
            }
        }
    }
}

extern "C" void ObjGroup_SetRotation(clCSOrgKartModel *g, float x, float y, float z) {
    if (g->kart != 0) {
        Object_SetJObjRotationX(g->kart, x);
        Object_SetJObjRotationY(g->kart, y);
        Object_SetJObjRotationZ(g->kart, z);
        Object_SetJObjRotationX(g->tires, x);
        Object_SetJObjRotationY(g->tires, y);
        Object_SetJObjRotationZ(g->tires, z);
        if (g->driver != 0) {
            Object_SetJObjRotationX(g->driver, x);
            Object_SetJObjRotationY(g->driver, y);
            Object_SetJObjRotationZ(g->driver, z);
            Object_SetJObjRotationX(g->driverAnim, x);
            Object_SetJObjRotationY(g->driverAnim, y);
            Object_SetJObjRotationZ(g->driverAnim, z);
        }
    }
}

extern "C" void ObjGroup_SetColor(clCSOrgKartModel *g, float r, float gr, float b, float a) {
    if (g->kart != 0) {
        Object_SetColorRGBA(g->kart, 0, r, gr, b, a);
        Object_SetColorRGBA(g->tires, 0, r, gr, b, a);
        if (g->driver != 0) {
            Object_SetColorRGBA(g->driver, 0, r, gr, b, a);
            if (g->pony != 0) {
                Object_SetColorRGBA(g->pony, 0, r, gr, b, a);
            }
        }
    }
}

extern "C" void ObjGroup_SetAlpha(clCSOrgKartModel *g, float a) {
    if (g->kart != 0) {
        Object_SetColorAlphaOnly(g->kart, a, 0);
        Object_SetColorAlphaOnly(g->tires, a, 0);
        if (g->driver != 0) {
            Object_SetColorAlphaOnly(g->driver, a, 0);
            if (g->pony != 0) {
                Object_SetColorAlphaOnly(g->pony, a, 0);
            }
        }
    }
}
