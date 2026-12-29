/* clCSKartModel, clCSModel and PreviewModel: one TU (0x8013C4A4..0x8013DD38),
 * they share one float pool. -inline deferred emits the functions in reverse
 * source order, so PreviewModel (the later addresses) comes first. */
#include <list>
#include "game/GameIds.h"
#include "game/PreviewModel.h"
/* clCSModel and the eight preview layers (0x8013D4B0..0x8013DD38).
 * -inline deferred: the definitions are in reverse address order.
 * The layers are std::list<clCSModelInterface *>. Under -sym on the headers'
 * .text follows the file's (clCSModelInterface's inline destructor and Draw,
 * then the list's constructor). Single-declaration C++ linkage
 * specifications keep the member definitions on the same no-cleanup parser
 * path as the C entry points.
 */
#include "game/types/HSD_RenderMode.h"
#include "game/types/size_t.h"
#include "game/types/PreviewLight.h"
/* Declarations both parts use, in the one form that fits both. */
#include "game/OrthoCam.h"
#include "game/clNormal3D.h"
#include "game/PreviewLight.h"

#include "game/types/clNormal3D.h"

#include "game/types/operator_new.h"

#include "game/types/clCSModel.h"
#include "game/types/HSD_JObj.h"
#include "game/types/CharacterData.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/clGame.h"
#include "game/types/clCSKartModel.h"
#include "game/JObjInline.h"
#include "game/types/KartModelFiles.h"
#include "game/types/str_fns.h"

typedef std::list<clCSModelInterface *> PreviewList;

struct PreviewLists {
    PreviewList lists[8];
    PreviewLists();
    ~PreviewLists();
    void clearAll() {
        for (int i = 0; i < 8; i++) {
            lists[i].clear();
        }
    }
    void Add(clCSModelInterface *m, int layer) {
        if (m && layer >= 0 && layer < 8) {
            lists[layer].push_back(m);
        }
    }
    void RenderAll();
    void Render(int i);
};

extern "C" { PreviewLists *g_previewLists; }

static void DrawRange(PreviewList::const_iterator first, PreviewList::iterator last) {
    for (; first != last; ++first) (*first)->Draw();
}

inline void PreviewLists::Render(int i) {
    if (i >= 0 && i < 8) {
        if (!lists[i].empty()) {
            DrawRange(lists[i].begin(), lists[i].end());
            lists[i].clear();
        }
    }
}

inline void PreviewLists::RenderAll() {
    for (int i = 0; i < 8; i++) {
        if (!lists[i].empty()) {
            DrawRange(lists[i].begin(), lists[i].end());
            lists[i].clear();
        }
    }
}

int PreviewModel_InitLists() {
    if (!g_previewLists) {
        g_previewLists = new PreviewLists;
    }
    if (!g_previewLists) {
        return 0;
    }
    return 1;
}

extern "C" void PreviewModel_FreeLists() {
    if (g_previewLists) {
        delete g_previewLists;
        g_previewLists = 0;
    }
}

extern "C" void PreviewModel_ClearLists() {
    if (g_previewLists) {
        g_previewLists->clearAll();
    }
}

extern "C" void PreviewModel_Queue(clCSModelInterface *m, int layer) {
    if (g_previewLists) g_previewLists->Add(m, layer);
}

extern "C" void PreviewModel_RenderAll() {
    if (g_previewLists) g_previewLists->RenderAll();
}

extern "C" void PreviewModel_RenderLayer(int layer) {
    if (g_previewLists) g_previewLists->Render(layer);
}

PreviewLists::PreviewLists() {
    for (int i = 0; i < 8; i++) {
        lists[i].clear();
    }
}

PreviewLists::~PreviewLists() {}

/* A menu model from file, drawn with the shared orthographic camera and
 * preview light (both taken here, given back in the destructor). */
clCSModel::clCSModel(const char *file, unsigned char flag) {
    OrthoCam_Acquire();
    PreviewLight_Acquire();
    model = 0;
    SetScreenPos(0.0f, 0.0f);
    r = 1.0f;
    g = 1.0f;
    b = 1.0f;
    model = new clNormal3D(file, flag);
    if (flag) {
        model->SetFlags(RENDER_XLU, 0);
    }
}

clCSModel::~clCSModel() {
    if (model) {
        delete model;
    }
    OrthoCam_Release();
    PreviewLight_Release();
}

int clCSModel::SetScreenScale(float sx, float sy) {
    if (model == 0) {
        return 0;
    } else {
        return model->SetAnimLoop(sx, 0, sy, 0.0f, 0.0f);
    }
}

int clCSModel::Exec() {
    int ret;
    if (model == 0) {
        ret = 0;
    } else {
        ret = model->Exec();
    }
    return ret;
}

/* The model in the preview camera, shifted to (x, y) and lit by the
 * preview light. */
void clCSModel::Draw() {
    if (model && OrthoCam_GetView() && PreviewLight_Get()) {
        OrthoCam_GetView()->ShiftFrustum(x, y);
        if (OrthoCam_GetView()->Begin()) {
            PreviewLight_Get()->Apply();
            OrthoCam_GetView()->SetupLights();
            model->RenderJObjTree(7);
            OrthoCam_GetView()->End();
            PreviewLight_Get()->Deactivate();
        }
    }
}

void clCSModel::SetScreenPos(float x, float y) {
    this->x = x;
    this->y = y;
}

void clCSModel::SetPos(float x, float y, float z) {
    if (model) {
        model->SetJObjPositionXYZ(x, y, z);
    }
}

void clCSModel::SetScale(float x, float y, float z) {
    if (model) {
        model->SetJObjScaleXYZ(x, y, z);
    }
}

void clCSModel::SetRotation(float rx, float ry, float rz) {
    if (model) {
        model->SetJObjRotationZ(rz);
        model->SetJObjRotationX(rx);
        model->SetJObjRotationY(ry);
    }
}

void clCSModel::SetRotationY(float ry) {
    if (model) {
        model->SetJObjRotationY(ry);
    }
}

void clCSModel::SetColor(float r, float g, float b, float a) {
    model->SetColorRGBA(0, r, g, b, a);
    this->r = r;
    this->g = g;
    this->b = b;
    this->a = a;
}

void clCSModel::SetAlpha(float a) {
    model->SetColorRGBA(0, r, g, b, a);
    this->a = a;
}

/*
 * Kart/driver preview model shown on the select screens
 * (0x8013C4A4..0x8013D4B0): model wrapper setters, render, anim, dtor
 * and ctor. The preview light set lives in PreviewLight.cpp.
 *
 * The model setters and the render function start with
 * `if (kart == 0 || driver == 0) return;`, which is what produces the
 * `beq end; ...; bne body; b end` branch-over-branch on the second test.
 * clCSKartModel owns its compiler-emitted vtable and RTTI. Deferred
 * generation requires the out-of-line definitions in reverse address order.
 * The base Draw method and strong destructor are in the PreviewModel part
 * above.
 */

extern "C" {

/* .rodata 0x803600E0..0x80360440 (TU-owned): these anim ids, then the
 * model and joint name literals of the constructor. */
extern const int g_kartPreviewAnimIds[4];
const int g_kartPreviewAnimIds[4] = {0, 5, 42, 43};
/* Character name stems of the preview model files (.data). */
const char *g_kartPreviewCharaNames[CHARA_COUNT] = {
    "mario",
    "luigi",
    "wario",
    "peach",
    "koopa",
    "kinopio",
    "donkey",
    "yoshi",
    "pacman",
    "mspacman",
    "monster",
    "waluigi",
    "mametch"
};

}

/* Definitions below are emitted in reverse source order. */

/* Moves a tyre joint to where the character's kart has it. */
inline void clCSKartModel::PlaceTire(HSD_JObj *&tire, const char *name) {
    Vec v;
    HSD_JObjGetTranslation(kart->ResolveJointByName(name), &v);
    HSD_JObjSetTranslate(tire, &v);
}

inline void clCSKartModel::HideTire(const char *joint) {
    HSD_JObjSetFlagsAll(tires->ResolveJointByName(joint), JOBJ_HIDDEN);
}

clCSKartModel::clCSKartModel(int ch, unsigned char flag) {
    char buf[0x28];
    CharacterData *cd;
    KartModelFiles *km;
    HSD_JObj *src;
    int i;

    OrthoCam_Acquire();
    PreviewLight_Acquire();
    SetViewOffset(0.0f, 0.0f);
    chara = ch;
    anim_state = CSKART_ANIM_IDLE;
    frame = 0.0f;
    end_frame = 60.0f;
    kart = 0;
    tires = 0;
    driver = 0;
    bonePose = 0;
    for (int i = 0; i < 4; i++) {
        anims[i] = 0;
    }
    ponytail = 0;
    ponytailJoint = 0;
    if (chara < 0 || chara >= CHARA_COUNT) {
        return;
    }
    {
        km = GetKartModelNameEntry(chara, -1);
        cd = GetCharacterDataEntry(chara);
        kart = new clNormal3D(km->full, flag);
        driver = new clNormal3D(cd->driver_model, flag);
        bonePose = new clNormal3D(cd->bone_model, 0);
        driver->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
        switch (chara) {
        case CHARA_PEACH:
            ponytailJoint = driver->ResolveJointByName("chara_peach_pony_null_joint");
            ponytail = new clNormal3D("pony.dat", flag);
            ponytail->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 30.0f);
            break;
        }
        sprintf(buf, "chara_%s_hand_goo_joint", g_kartPreviewCharaNames[chara]);
        handGooJoint = driver->ResolveJointByName(buf);
        sprintf(buf, "chara_%s_hand_pa_joint", g_kartPreviewCharaNames[chara]);
        handPaJoint = driver->ResolveJointByName(buf);
        sprintf(buf, "chara_%s_hand_fin_joint", g_kartPreviewCharaNames[chara]);
        handFinJoint = driver->ResolveJointByName(buf);
        HSD_JObjSetFlags(handPaJoint, JOBJ_HIDDEN);
        HSD_JObjSetFlags(handFinJoint, JOBJ_HIDDEN);
        tires = new clNormal3D("cart_tire.dat", flag);
        tireSetFL = tires->ResolveJointByName("cart_tireset_fl_joint");
        tireSetFR = tires->ResolveJointByName("cart_tireset_fr_joint");
        tireSetRL = tires->ResolveJointByName("cart_tireset_rl_joint");
        tireSetRR = tires->ResolveJointByName("cart_tireset_rr_joint");

        sprintf(buf, "%s_cart_tire_fl_joint", g_kartPreviewCharaNames[chara]);
        PlaceTire(tireSetFL, buf);
        sprintf(buf, "%s_cart_tire_fr_joint", g_kartPreviewCharaNames[chara]);
        PlaceTire(tireSetFR, buf);
        sprintf(buf, "%s_cart_tire_rl_joint", g_kartPreviewCharaNames[chara]);
        PlaceTire(tireSetRL, buf);
        sprintf(buf, "%s_cart_tire_rr_joint", g_kartPreviewCharaNames[chara]);
        PlaceTire(tireSetRR, buf);

        HideTire("cart_big_tire_fl_joint");
        HideTire("cart_big_tire_fr_joint");
        HideTire("cart_big_tire_rl_joint");
        HideTire("cart_big_tire_rr_joint");
        HideTire("cart_kaku_tire_fl_joint");
        HideTire("cart_kaku_tire_fr_joint");
        HideTire("cart_kaku_tire_rl_joint");
        HideTire("cart_kaku_tire_rr_joint");
        HideTire("cart_oil_tire_fl_joint");
        HideTire("cart_oil_tire_fr_joint");
        HideTire("cart_oil_tire_rl_joint");
        HideTire("cart_oil_tire_rr_joint");
        HideTire("cart_punk_grid_fl_joint");
        HideTire("cart_punk_grid_fr_joint");
        HideTire("cart_punk_grid_rl_joint");
        HideTire("cart_punk_grid_rr_joint");
        HideTire("cart_punk_tire_fl_joint");
        HideTire("cart_punk_tire_fr_joint");
        HideTire("cart_punk_tire_rl_joint");
        HideTire("cart_punk_tire_rr_joint");

        for (i = 0; i < 4; i++) {
            anims[i] = new clNormal3D(cd->anims[g_kartPreviewAnimIds[i]], 0);
        }
        bonePose->SetAnimLoop(30.0f, anims[0], 0.0f, 0.0f, 0.0f);
        driver->BlendOrCopyTimed(bonePose->GetRootJObj(), driver->GetRootJObj(), 0.0f, 0);
        if (flag) {
            kart->SetFlags(RENDER_XLU, 0);
            driver->SetFlags(RENDER_XLU, 0);
        }
    }
    return;
}

/* Frees the kart, tyres, driver, bones, animations and ponytail, and gives
 * back the camera and light. */
clCSKartModel::~clCSKartModel() {
    {
        if (kart) {
            delete kart;
        }
        if (tires) {
            delete tires;
        }
        if (driver) {
            delete driver;
        }
        if (bonePose) {
            delete bonePose;
        }
        for (int i = 0; i < 4; i++) {
            if (anims[i]) {
                delete anims[i];
            }
        }
        if (ponytail) {
            delete ponytail;
        }
        OrthoCam_Release();
        PreviewLight_Release();
    }
}

/* The character's win animation, Peach with the open hand, the others with
 * the fist. */
void clCSKartModel::PlayWinAnim() {
    anim_state = CSKART_ANIM_WIN;
    frame = 0.0f;
    end_frame = GetCharacterDataEntry(chara)->winAnimEnd;
    if (chara == CHARA_PEACH) {
        HSD_JObjClearFlags(handPaJoint, JOBJ_HIDDEN);
        HSD_JObjSetFlags(handGooJoint, JOBJ_HIDDEN);
        HSD_JObjSetFlags(handFinJoint, JOBJ_HIDDEN);
    } else {
        HSD_JObjClearFlags(handGooJoint, JOBJ_HIDDEN);
        HSD_JObjSetFlags(handPaJoint, JOBJ_HIDDEN);
        HSD_JObjSetFlags(handFinJoint, JOBJ_HIDDEN);
    }
}

void clCSKartModel::PlayPlacedAnim() {
    anim_state = CSKART_ANIM_PLACED;
    frame = 0.0f;
    end_frame = GetCharacterDataEntry(chara)->placedAnimEnd;
    HSD_JObjClearFlags(handGooJoint, JOBJ_HIDDEN);
    HSD_JObjSetFlags(handPaJoint, JOBJ_HIDDEN);
    HSD_JObjSetFlags(handFinJoint, JOBJ_HIDDEN);
}

/* Poses the driver from the current animation's frame (looping at its
 * end) and runs the ponytail. */
void clCSKartModel::Animate() {
    clNormal3D *anim;
    float frame;
    if (driver) {
        if (anim_state == CSKART_ANIM_WIN) {
            anim = anims[2];
        } else if (anim_state == CSKART_ANIM_PLACED) {
            anim = anims[3];
        } else {
            anim = anims[1];
        }
        bonePose->SetAnimLoop(this->frame, anim, 0.0f, 0.0f, 0.0f);
        driver->BlendOrCopyTimed(bonePose->GetRootJObj(), driver->GetRootJObj(), 0.0f, 0);
        driver->DriveAnimMatrix();
        if (ponytail) {
            ponytail->Exec();
        }
        if ((this->frame += 1.0f) >= end_frame) {
            this->frame = 0.0f;
        }
    }
}

/* Draws kart, tyres, driver and ponytail through the orthographic camera,
 * shifted by the view offset, with the preview light. */
void clCSKartModel::Draw() {
    if (kart == 0 || driver == 0) {
        return;
    }
    if (OrthoCam_GetView() == 0) {
        return;
    }
    if (PreviewLight_Get() == 0) {
        return;
    }
    OrthoCam_GetView()->ShiftFrustum(view_x, view_y);
    if (!OrthoCam_GetView()->Begin()) {
        return;
    }
    PreviewLight_Get()->Apply();
    OrthoCam_GetView()->SetupLights();
    kart->RenderJObjTree(7);
    tires->RenderJObjTree(7);
    driver->RenderJObjTree(7);
    if (ponytail != 0 && ponytailJoint != 0) {
        ponytail->SetAnimBinding(HSD_JObjGetMtxPtr(ponytailJoint), 0);
        ponytail->DriveAnimMatrix();
        ponytail->RenderJObjTree(7);
    }
    OrthoCam_GetView()->End();
    PreviewLight_Get()->Deactivate();
}

void clCSKartModel::SetViewOffset(float x, float y) {
    view_x = x;
    view_y = y;
}

void clCSKartModel::SetScale(float x, float y, float z) {
    if (kart == 0 || driver == 0) {
        return;
    }
    kart->SetJObjScaleXYZ(x, y, z);
    tires->SetJObjScaleXYZ(x, y, z);
    driver->SetJObjScaleXYZ(x, y, z);
    bonePose->SetJObjScaleXYZ(x, y, z);
    if (ponytail) {
        ponytail->SetJObjScaleXYZ(x, y, z);
    }
}

void clCSKartModel::SetRotationX(float r) {
    if (kart == 0 || driver == 0) {
        return;
    }
    kart->SetJObjRotationX(r);
    tires->SetJObjRotationX(r);
    driver->SetJObjRotationX(r);
    bonePose->SetJObjRotationX(r);
}

void clCSKartModel::SetRotationY(float r) {
    if (kart == 0 || driver == 0) {
        return;
    }
    kart->SetJObjRotationY(r);
    tires->SetJObjRotationY(r);
    driver->SetJObjRotationY(r);
    bonePose->SetJObjRotationY(r);
}

void clCSKartModel::SetColor(float r, float g, float b, float a) {
    if (kart == 0 || driver == 0) {
        return;
    }
    kart->SetColorRGBA(0, r, g, b, a);
    tires->SetColorRGBA(0, r, g, b, a);
    driver->SetColorRGBA(0, r, g, b, a);
    if (ponytail) {
        ponytail->SetColorRGBA(0, r, g, b, a);
    }
}

void clCSKartModel::SetAlpha(float a) {
    if (kart == 0 || driver == 0) {
        return;
    }
    kart->SetColorAlphaOnly(a, 0);
    tires->SetColorAlphaOnly(a, 0);
    driver->SetColorAlphaOnly(a, 0);
    if (ponytail) {
        ponytail->SetColorAlphaOnly(a, 0);
    }
}
