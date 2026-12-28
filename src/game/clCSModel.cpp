/* clCSKartModel, clCSModel and PreviewModel: one TU (0x8013C4A4..0x8013DD38), they share
 * one float pool. -inline deferred emits the functions in reverse source
 * order, so PreviewModel (the later addresses) comes first. */
#include "game/GameIds.h"
#include "game/PreviewModel.h"
/* clCSModel and the eight preview layers (0x8013D4B0..0x8013DD38).
 * -inline deferred: the definitions are in reverse address order.
 * PreviewList's constructor is in game/PreviewListCtor.h, included before
 * ~PreviewList so it is generated right after it. Under -sym on the two
 * headers' .text follows the file's (clCSModelInterface's inline destructor
 * and Draw, then the constructor). Single-declaration C++ linkage
 * specifications keep the member definitions on the same no-cleanup parser
 * path as the C entry points.
 */
#include "game/types/size_t.h"
#include "game/types/PreviewLight.h"
/* Declarations both parts use, in the one form that fits both. */
#include "game/OrthoCam.h"
#include "game/clNormal3D.h"
#include "game/PreviewLight.h"

#include "game/types/clNormal3D.h"

#include "game/types/operator_new.h"

#include "game/types/operator_new.h"

#include "game/types/clCSModel.h"

struct ListNodeBase {
    ListNodeBase *prev;
    ListNodeBase *next;
};

struct ListNode : ListNodeBase {
    clCSModel *data;
};

struct ListBase {
    struct iterator {
        ListNodeBase *node;
        iterator(ListNodeBase *n) : node(n) {}
        iterator(const iterator &o) : node(o.node) {}
        clCSModel *&operator*() const { return ((ListNode *)node)->data; }
        iterator &operator++() {
            node = node->next;
            return *this;
        }
        bool operator!=(const iterator &o) const { return node != o.node; }
    };
    unsigned long count;
    ListNodeBase end_;
    ListBase();
    ~ListBase() { clear(); }
    iterator begin() { return iterator(end_.next); }
    iterator end() { return iterator(&end_); }
    bool empty() const { return count == 0; }
    iterator erase(iterator first, iterator last);
    iterator insert(iterator pos, clCSModel *const &value);
    void clear() { erase(begin(), end()); }
    void push_back(clCSModel *const &value) { insert(end(), value); }
    void EraseFrom(ListNodeBase *e);
};

struct ListMid : ListBase {
    ~ListMid() {}
};

struct PreviewList : ListMid {
    PreviewList();
    ~PreviewList();
};

struct CBase {
    ListNodeBase *node;
    CBase(ListNodeBase *n) : node(n) {}
    CBase &operator++() {
        node = node->next;
        return *this;
    }
};

struct CIter : CBase {
    CIter(const ListBase::iterator &o) : CBase(o.node) {}
    clCSModel *operator*() const { return ((ListNode *)node)->data; }
    bool operator!=(const ListBase::iterator &o) const { return node != o.node; }
};

struct PreviewLists {
    PreviewList lists[8];
    PreviewLists() {
        for (int i = 0; i < 8; i++) {
            lists[i].clear();
        }
    }
    ~PreviewLists() {}
    void clearAll() {
        for (int i = 0; i < 8; i++) {
            lists[i].clear();
        }
    }
    void RenderAll();
};

extern "C" { PreviewLists *g_previewLists; }

static inline void RenderRange(CIter first, const ListBase::iterator &last) {
    for (; first != last; ++first) {
        (*first)->Draw();
    }
}

inline void ListBase::EraseFrom(ListNodeBase *e) {
    erase(ListBase::iterator(e->next), ListBase::iterator(e));
}

inline void PreviewLists::RenderAll() {
    for (int i = 0; i < 8; i++) {
        PreviewList &l = lists[i];
        if (!l.empty()) {
            RenderRange(l.begin(), l.end());
            l.clear();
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
    PreviewLists *p = g_previewLists;
    if (p) {
        p->clearAll();
    }
}

extern "C" void PreviewModel_Queue(clCSModel *m, int layer) {
    if (g_previewLists) {
        clCSModel *v = m;
        if (v && layer >= 0 && layer < 8) {
            g_previewLists->lists[layer].push_back(v);
        }
    }
}

extern "C" void PreviewModel_RenderAll() {
    if (g_previewLists) g_previewLists->RenderAll();
}

extern "C" void PreviewModel_RenderLayer(int layer) {
    if (g_previewLists && layer >= 0 && layer < 8) {
        PreviewList &l = g_previewLists->lists[layer];
        if (!l.empty()) {
            ListNodeBase *e = &l.end_;
            CIter b = ListBase::iterator(e->next);
            RenderRange(b, ListBase::iterator(e));
            l.EraseFrom(e);
        }
    }
}

#include "game/PreviewListCtor.h"

extern "C++" PreviewList::~PreviewList() {}

/* A menu model from file, drawn with the shared orthographic camera and
 * preview light (both taken here, given back in the destructor). */
extern "C++" clCSModel::clCSModel(const char *file, unsigned char flag) {
    OrthoCam_Acquire();
    PreviewLight_Acquire();
    model = 0;
    x = 0.0f;
    y = 0.0f;
    r = 1.0f;
    g = 1.0f;
    b = 1.0f;
    model = new clNormal3D(file, flag);
    if (flag) {
        model->SetFlags(0x40000000, 0);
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
    if (this->model == 0) {
        return 0;
    } else {
        return this->model->SetAnimLoop(sx, 0, sy, 0.0f, 0.0f);
    }
}

int clCSModel::Exec() {
    int ret;
    if (this->model == 0) {
        ret = 0;
    } else {
        ret = this->model->Exec();
    }
    return ret;
}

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
    if (this->model) {
        this->model->SetJObjPositionXYZ(x, y, z);
    }
}

void clCSModel::SetScale(float x, float y, float z) {
    if (this->model) {
        this->model->SetJObjScaleXYZ(x, y, z);
    }
}

void clCSModel::SetRotation(float rx, float ry, float rz) {
    if (this->model) {
        this->model->SetJObjRotationZ(rz);
        this->model->SetJObjRotationX(rx);
        this->model->SetJObjRotationY(ry);
    }
}

void clCSModel::SetRotationY(float ry) {
    if (this->model) {
        this->model->SetJObjRotationY(ry);
    }
}

void clCSModel::SetColor(float r, float g, float b, float a) {
    this->model->SetColorRGBA(0, r, g, b, a);
    this->r = r;
    this->g = g;
    this->b = b;
    this->a = a;
}

void clCSModel::SetAlpha(float a) {
    this->model->SetColorRGBA(0, this->r, this->g, this->b, a);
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


#include "game/types/HSD_JObj.h"


#include "game/types/CharacterData.h"


#include "sysdolphin/baselib/lobj.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/jobj.h"
struct HSD_JObj;
#include "game/clGame.h"




#include "game/types/clCSKartModel.h"

#include "game/JObjInline.h"

extern "C" {

#include "game/types/KartModelFiles.h"


#include "game/types/str_fns.h"

/* .rodata 0x803600E0..0x80360440 (TU-owned): these anim ids, then the
 * model and joint name literals of the constructor. */
extern const int g_kartPreviewAnimIds[4];
const int g_kartPreviewAnimIds[4] = {0, 5, 42, 43};
/* Character name stems of the preview model files (.data). */
char *g_kartPreviewCharaNames[CHARA_COUNT] = {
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

        {
            Vec v;
            sprintf(buf, "%s_cart_tire_fl_joint", g_kartPreviewCharaNames[chara]);
            src = kart->ResolveJointByName(buf);
            HSD_JObjGetTranslation(src, &v);
            HSD_JObjSetTranslate(tireSetFL, &v);
        }
        {
            Vec v;
            sprintf(buf, "%s_cart_tire_fr_joint", g_kartPreviewCharaNames[chara]);
            src = kart->ResolveJointByName(buf);
            HSD_JObjGetTranslation(src, &v);
            HSD_JObjSetTranslate(tireSetFR, &v);
        }
        {
            Vec v;
            sprintf(buf, "%s_cart_tire_rl_joint", g_kartPreviewCharaNames[chara]);
            src = kart->ResolveJointByName(buf);
            HSD_JObjGetTranslation(src, &v);
            HSD_JObjSetTranslate(tireSetRL, &v);
        }
        {
            Vec v;
            sprintf(buf, "%s_cart_tire_rr_joint", g_kartPreviewCharaNames[chara]);
            src = kart->ResolveJointByName(buf);
            HSD_JObjGetTranslation(src, &v);
            HSD_JObjSetTranslate(tireSetRR, &v);
        }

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
        HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_punk_grid_fl_joint"), JOBJ_HIDDEN);
        HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_punk_grid_fr_joint"), JOBJ_HIDDEN);
        HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_punk_grid_rl_joint"), JOBJ_HIDDEN);
        HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_punk_grid_rr_joint"), JOBJ_HIDDEN);
        HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_punk_tire_fl_joint"), JOBJ_HIDDEN);
        HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_punk_tire_fr_joint"), JOBJ_HIDDEN);
        HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_punk_tire_rl_joint"), JOBJ_HIDDEN);
        HSD_JObjSetFlagsAll(tires->ResolveJointByName("cart_punk_tire_rr_joint"), JOBJ_HIDDEN);

        for (i = 0; i < 4; i++) {
            anims[i] = new clNormal3D(cd->anims[g_kartPreviewAnimIds[i]], 0);
        }
        bonePose->SetAnimLoop(30.0f, anims[0], 0.0f, 0.0f, 0.0f);
        driver->BlendOrCopyTimed(bonePose->GetRootJObj(), driver->GetRootJObj(), 0.0f, 0);
        if (flag) {
            kart->SetFlags(0x40000000, 0);
            driver->SetFlags(0x40000000, 0);
        }
    }
    return;
}

/* Frees the kart, tyres, driver, bones, animations and ponytail, and gives
 * back the camera and light. */
clCSKartModel::~clCSKartModel() {
    int i;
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
        for (i = 0; i < 4; i++) {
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
    this->anim_state = CSKART_ANIM_WIN;
    this->frame = 0.0f;
    this->end_frame = GetCharacterDataEntry(this->chara)->winAnimEnd;
    if (this->chara == CHARA_PEACH) {
        HSD_JObjClearFlags(this->handPaJoint, JOBJ_HIDDEN);
        HSD_JObjSetFlags(this->handGooJoint, JOBJ_HIDDEN);
        HSD_JObjSetFlags(this->handFinJoint, JOBJ_HIDDEN);
    } else {
        HSD_JObjClearFlags(this->handGooJoint, JOBJ_HIDDEN);
        HSD_JObjSetFlags(this->handPaJoint, JOBJ_HIDDEN);
        HSD_JObjSetFlags(this->handFinJoint, JOBJ_HIDDEN);
    }
}

void clCSKartModel::PlayPlacedAnim() {
    this->anim_state = CSKART_ANIM_PLACED;
    this->frame = 0.0f;
    this->end_frame = GetCharacterDataEntry(this->chara)->placedAnimEnd;
    HSD_JObjClearFlags(this->handGooJoint, JOBJ_HIDDEN);
    HSD_JObjSetFlags(this->handPaJoint, JOBJ_HIDDEN);
    HSD_JObjSetFlags(this->handFinJoint, JOBJ_HIDDEN);
}

/* Poses the driver from the current animation's frame (looping at its
 * end) and runs the ponytail. */
void clCSKartModel::Animate() {
    clNormal3D *anim;
    float frame;
    if (this->driver) {
        if (this->anim_state == CSKART_ANIM_WIN) {
            anim = this->anims[2];
        } else if (this->anim_state == CSKART_ANIM_PLACED) {
            anim = this->anims[3];
        } else {
            anim = this->anims[1];
        }
        this->bonePose->SetAnimLoop(this->frame, anim, 0.0f, 0.0f, 0.0f);
        this->driver->BlendOrCopyTimed(this->bonePose->GetRootJObj(), this->driver->GetRootJObj(), 0.0f, 0);
        this->driver->DriveAnimMatrix();
        if (this->ponytail) {
            this->ponytail->Exec();
        }
        frame = this->frame;
        frame += 1.0f;
        this->frame = frame;
        if (frame >= this->end_frame) {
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
    this->view_x = x;
    this->view_y = y;
}

void clCSKartModel::SetScale(float x, float y, float z) {
    if (this->kart == 0 || this->driver == 0) {
        return;
    }
    this->kart->SetJObjScaleXYZ(x, y, z);
    this->tires->SetJObjScaleXYZ(x, y, z);
    this->driver->SetJObjScaleXYZ(x, y, z);
    this->bonePose->SetJObjScaleXYZ(x, y, z);
    if (this->ponytail) {
        this->ponytail->SetJObjScaleXYZ(x, y, z);
    }
}

void clCSKartModel::SetRotationX(float r) {
    if (this->kart == 0 || this->driver == 0) {
        return;
    }
    this->kart->SetJObjRotationX(r);
    this->tires->SetJObjRotationX(r);
    this->driver->SetJObjRotationX(r);
    this->bonePose->SetJObjRotationX(r);
}

void clCSKartModel::SetRotationY(float r) {
    if (this->kart == 0 || this->driver == 0) {
        return;
    }
    this->kart->SetJObjRotationY(r);
    this->tires->SetJObjRotationY(r);
    this->driver->SetJObjRotationY(r);
    this->bonePose->SetJObjRotationY(r);
}

void clCSKartModel::SetColor(float r, float g, float b, float a) {
    if (this->kart == 0 || this->driver == 0) {
        return;
    }
    this->kart->SetColorRGBA(0, r, g, b, a);
    this->tires->SetColorRGBA(0, r, g, b, a);
    this->driver->SetColorRGBA(0, r, g, b, a);
    if (this->ponytail) {
        this->ponytail->SetColorRGBA(0, r, g, b, a);
    }
}

void clCSKartModel::SetAlpha(float a) {
    if (this->kart == 0 || this->driver == 0) {
        return;
    }
    this->kart->SetColorAlphaOnly(a, 0);
    this->tires->SetColorAlphaOnly(a, 0);
    this->driver->SetColorAlphaOnly(a, 0);
    if (this->ponytail) {
        this->ponytail->SetColorAlphaOnly(a, 0);
    }
}
