/* KartPreview + PreviewModel: one TU (0x8013C4A4..0x8013DD38), they share
 * one float pool. -inline deferred emits the functions in reverse source
 * order, so PreviewModel (the later addresses) comes first. */
#include "game/types/c_region.h"
C_REGION_BEGIN
/* clCSModel and the eight preview layers (0x8013D4B0..0x8013DD38).
 * -inline deferred: the definitions are in reverse address order. The key
 * function clCSModelInterface::Draw is defined in
 * game/clCSModelInterface_impl.h, included last, so the class's inline
 * destructor is generated first; PreviewList's constructor is in
 * game/PreviewListCtor.h, included before ~PreviewList so it is generated
 * right after it. Under -sym on the three headers' .text follows the file's
 * (destructor, Draw, constructor). Single-declaration C++ linkage
 * specifications keep the member definitions on the same no-cleanup parser
 * path as the C entry points.
 */
#include "game/types/size_t.h"
C_REGION_END
#pragma cplusplus on
#include "game/types/RenderTargetHolder.h"
/* Declarations both parts use, in the one form that fits both. */
extern "C" {
#include "game/OrthoCam.h"
extern void Object_RenderJObjTree(void *obj, int flags);
extern void Object_SetColorRGBA(void *obj, int, float r, float g, float b, float a);
extern void Object_SetJObjRotationX(void *obj, float r);
extern void Object_SetJObjRotationY(void *obj, float r);
extern void Object_SetJObjScaleXYZ(void *obj, float x, float y, float z);
extern int PreviewLight_Apply(RenderTargetHolder *h);
extern void PreviewLight_Deactivate(RenderTargetHolder *h);
extern RenderTargetHolder *PreviewLight_Get(void);
extern void __ct__10clNormal3DFPCcUc(void *self, const char *name, int flags);
extern int clNormal3D_Exec(void *obj);
extern void clNormal3D_SetFlags(void *obj, unsigned int set, unsigned int clear);
extern int clNormal3D_SetAnimLoop(void *obj, float frame, void *anim, float a, float b, float c);
}

#include "game/types/clNormal3D.h"

extern "C" {
#include "game/MemoryManager_Alloc.h"
extern void Object_SetJObjRotationZ(clNormal3D *obj, float r);
extern void Object_SetJObjPositionXYZ(clNormal3D *obj, float x, float y, float z);
extern int PreviewLight_Acquire(void);
extern void PreviewLight_Release(void);
}

void *operator new(size_t size);
void operator delete(void *p);

#include "game/types/clCSModel.h"

extern "C" {
extern void DoublyLinkedList_EraseRange();

void PreviewModel_RenderLayer(int layer);
void PreviewModel_RenderAll(void);
}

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
};

extern "C" { PreviewLists *g_previewLists; }

extern "C" int PreviewModel_InitLists(void);

static inline void RenderRange(CIter first, const ListBase::iterator &last) {
    for (; first != last; ++first) {
        (*first)->Draw();
    }
}

static inline void EraseFrom(ListBase &l, ListNodeBase *e) {
    l.erase(ListBase::iterator(e->next), ListBase::iterator(e));
}

static inline void RenderAll(PreviewLists *p) {
    for (int i = 0; i < 8; i++) {
        PreviewList &l = p->lists[i];
        if (!l.empty()) {
            RenderRange(l.begin(), l.end());
            l.clear();
        }
    }
}
int PreviewModel_InitLists(void) {
    if (!g_previewLists) {
        g_previewLists = new PreviewLists;
    }
    if (!g_previewLists) {
        return 0;
    }
    return 1;
}

extern "C" void PreviewModel_FreeLists(void) {
    if (g_previewLists) {
        delete g_previewLists;
        g_previewLists = 0;
    }
}

extern "C" void PreviewModel_ClearLists(void) {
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

extern "C" void PreviewModel_RenderAll(void) {
    if (g_previewLists) RenderAll(g_previewLists);
}

extern "C" void PreviewModel_RenderLayer(int layer) {
    if (g_previewLists && layer >= 0 && layer < 8) {
        PreviewList &l = g_previewLists->lists[layer];
        if (!l.empty()) {
            ListNodeBase *e = &l.end_;
            CIter b = ListBase::iterator(e->next);
            RenderRange(b, ListBase::iterator(e));
            EraseFrom(l, e);
        }
    }
}

#include "game/PreviewListCtor.h"

extern "C++" PreviewList::~PreviewList() {}

extern "C++" clCSModel::clCSModel(void *resource, unsigned char flag) {
    OrthoCam_Acquire();
    PreviewLight_Acquire();
    model = 0;
    x = 0.0f;
    y = 0.0f;
    r = 1.0f;
    g = 1.0f;
    b = 1.0f;
    model = new clNormal3D((const char *)resource, flag);
    if (flag) {
        clNormal3D_SetFlags(model, 0x40000000, 0);
    }
}

clCSModel::~clCSModel() {
    if (model) {
        delete model;
    }
    OrthoCam_Release();
    PreviewLight_Release();
}

extern "C" int clCSModel_SetScreenScale(clCSModel *p, float sx, float sy) {
    if (p->model == 0) {
        return 0;
    } else {
        return clNormal3D_SetAnimLoop(p->model, sx, 0, sy, 0.0f, 0.0f);
    }
}

extern "C" int clCSModel_Exec(clCSModel *p) {
    int ret;
    if (p->model == 0) {
        ret = 0;
    } else {
        ret = clNormal3D_Exec(p->model);
    }
    return ret;
}

void clCSModel::Draw() {
    clCSModel *p = this;
    if (p->model && OrthoCam_GetView() && PreviewLight_Get()) {
        CamView_ShiftFrustum(OrthoCam_GetView(), p->x, p->y);
        if (CamView_Begin(OrthoCam_GetView())) {
            PreviewLight_Apply(PreviewLight_Get());
            CamView_SetupLights(OrthoCam_GetView());
            Object_RenderJObjTree(p->model, 7);
            CamView_End(OrthoCam_GetView());
            PreviewLight_Deactivate(PreviewLight_Get());
        }
    }
}

extern "C" void clCSModel_SetScreenPos(clCSModel *p, float x, float y) {
    p->x = x;
    p->y = y;
}

extern "C" void clCSModel_SetPos(clCSModel *p, float x, float y, float z) {
    if (p->model) {
        Object_SetJObjPositionXYZ(p->model, x, y, z);
    }
}

extern "C" void clCSModel_SetScale(clCSModel *p, float x, float y, float z) {
    if (p->model) {
        Object_SetJObjScaleXYZ(p->model, x, y, z);
    }
}

extern "C" void clCSModel_SetRotation(clCSModel *p, float rx, float ry, float rz) {
    if (p->model) {
        Object_SetJObjRotationZ(p->model, rz);
        Object_SetJObjRotationX(p->model, rx);
        Object_SetJObjRotationY(p->model, ry);
    }
}

extern "C" void clCSModel_SetRotationY(clCSModel *p, float ry) {
    if (p->model) {
        Object_SetJObjRotationY(p->model, ry);
    }
}

extern "C" void clCSModel_SetColor(clCSModel *p, float r, float g, float b, float a) {
    Object_SetColorRGBA(p->model, 0, r, g, b, a);
    p->r = r;
    p->g = g;
    p->b = b;
    p->a = a;
}

extern "C" void clCSModel_SetAlpha(clCSModel *p, float a) {
    Object_SetColorRGBA(p->model, 0, p->r, p->g, p->b, a);
    p->a = a;
}

#include "game/clCSModelInterface_impl.h"

/* ---- KartPreview ---- */
#pragma cplusplus reset
#include "game/types/c_region.h"
C_REGION_BEGIN
/*
 * Kart/driver preview model shown on the select screens
 * (0x8013C4A4..0x8013D4B0): model wrapper setters, render, anim, dtor
 * and ctor. The render target singleton lives in RenderTargetSingleton.c.
 *
 * The model setters and the render function start with
 * `if (kart == 0 || driver == 0) return;`, which is what produces the
 * `beq end; ...; bne body; b end` branch-over-branch on the second test.
 * clCSKartModel owns its compiler-emitted vtable and RTTI. Deferred
 * generation requires the out-of-line definitions in reverse address order.
 * The base Draw method and strong destructor are in the PreviewModel part
 * above.
 */

#include "game/types/size_t.h"
C_REGION_END
#pragma cplusplus on

extern "C" {

#include "game/types/HSD_JObj.h"

#include "game/types/RenderTargetHolder.h"

#include "game/types/CharacterData.h"

extern unsigned int g_previewLightRefCount;
extern RenderTargetHolder *g_previewLight;
extern char g_renderTargetLightDesc[];

extern void HSD_LObjDeleteCurrentAll(int);
extern void HSD_LObjAddCurrent(void *rt);
extern void HSD_LObjRemoveAll(void *rt);
extern void *HSD_LObjLoadDesc(void *desc);
extern void Object_SetColorAlphaOnly(void *obj, float a, int);
extern void __assert(char *file, int line, char *expr);
extern void HSD_JObjSetupMatrixSub(HSD_JObj *jobj);
extern void Object_SetAnimBinding(void *obj, void *anim, int);
extern void Object_DriveAnimMatrix(void *obj);
extern void *Archive_GetRootJObj(void *obj);
extern void ObjectTree_BlendOrCopy_Timed(void *obj, void *a, void *b, float t, int);
extern CharacterData *GetCharacterDataEntry(int chara);
extern void HSD_JObjClearFlags(HSD_JObj *jobj, int flags);
extern void HSD_JObjSetFlags(HSD_JObj *jobj, int flags);
extern void Object_DtorWithGXSync(void *obj, int flag);

extern void PreviewLight_Release(void);
extern int PreviewLight_Acquire(void);

}

void *operator new(size_t size);
void operator delete(void *p);

#include "game/types/clCSKartModel.h"

extern "C" {

/* jobj.h inlines (HSD_JObjMtxIsDirty / SetupMatrix / GetMtxPtr), as in
 * AnimState_UpdateEquipped.c. */
static inline unsigned char HSD_JObjMtxIsDirty(HSD_JObj *jobj)
{
    unsigned char result;

    if (jobj == 0) {
        __assert("jobj.h", 0x25D, "jobj");
    }
    result = 0;
    if (!(jobj->flags & 0x00800000) && (jobj->flags & 0x40)) {
        result = 1;
    }
    return result;
}

static inline void HSD_JObjSetupMatrix(HSD_JObj *jobj)
{
    if (jobj == 0) {
        return;
    }
    if (HSD_JObjMtxIsDirty(jobj)) {
        HSD_JObjSetupMatrixSub(jobj);
    }
}

static inline void *HSD_JObjGetMtxPtr(HSD_JObj *jobj)
{
    if (jobj == 0) {
        __assert("jobj.h", 0x47C, "jobj");
    }
    HSD_JObjSetupMatrix(jobj);
    return jobj->mtx;
}

}

extern "C" {

#include "game/types/KartModelFiles.h"

typedef struct KPCharData {
    int pad0;
    char *driverModel;  /* 0x04 */
    char *kartModel;    /* 0x08 */
    unsigned char pad0C[0x18 - 0x0C];
    char **anims;       /* 0x18 */
} KPCharData;

/* .rodata 0x803600E0: anim indices and the model/joint name strings */
typedef struct KPStrings {
    char wingJoint[0x1C];      /* 0x40 */
    char wingModel[0x0C];      /* 0x5C */
    char fmtHead[0x18];        /* 0x68 */
    char fmtHandL[0x18];       /* 0x80 */
    char fmtHandR[0x18];       /* 0x98 */
    char kartModel[0x10];      /* 0xB0 */
    char kartJoint[4][0x18];   /* 0xC0 */
    char fmtDriver[4][0x18];   /* 0x120 */
    char hidden[20][0x18];     /* 0x180 */
} KPStrings;

extern KartModelFiles *GetKartModelNameEntry(int chara, int kind);
extern HSD_JObj *ResolveJointByName(void *model, const char *name);
extern int sprintf(char *buf, const char *fmt, ...);
extern void HSD_JObjSetFlagsAll(void *jobj, int flags);
extern void HSD_JObjSetMtxDirtySub(HSD_JObj *jobj);

/* .rodata 0x803600E0..0x80360440 (TU-owned). The ctor addresses everything
 * from the section start, so the tables it reads are statics. */
extern const int g_kartPreviewAnimIds[4];
const int g_kartPreviewAnimIds[4] = {0, 5, 42, 43};
#define sKPPonyJoint "chara_peach_pony_null_joint"
#define sKPPonyModel "pony.dat"
#define sKPFmtHandGoo "chara_%s_hand_goo_joint"
#define sKPFmtHandPa "chara_%s_hand_pa_joint"
#define sKPFmtHandFin "chara_%s_hand_fin_joint"
#define sKPTireModel "cart_tire.dat"
#define sKPKartJoint0 "cart_tireset_fl_joint"
#define sKPKartJoint1 "cart_tireset_fr_joint"
#define sKPKartJoint2 "cart_tireset_rl_joint"
#define sKPKartJoint3 "cart_tireset_rr_joint"
#define sKPFmtDriver0 "%s_cart_tire_fl_joint"
#define sKPFmtDriver1 "%s_cart_tire_fr_joint"
#define sKPFmtDriver2 "%s_cart_tire_rl_joint"
#define sKPFmtDriver3 "%s_cart_tire_rr_joint"
#define sKPHidden0 "cart_big_tire_fl_joint"
#define sKPHidden1 "cart_big_tire_fr_joint"
#define sKPHidden2 "cart_big_tire_rl_joint"
#define sKPHidden3 "cart_big_tire_rr_joint"
#define sKPHidden4 "cart_kaku_tire_fl_joint"
#define sKPHidden5 "cart_kaku_tire_fr_joint"
#define sKPHidden6 "cart_kaku_tire_rl_joint"
#define sKPHidden7 "cart_kaku_tire_rr_joint"
#define sKPHidden8 "cart_oil_tire_fl_joint"
#define sKPHidden9 "cart_oil_tire_fr_joint"
#define sKPHidden10 "cart_oil_tire_rl_joint"
#define sKPHidden11 "cart_oil_tire_rr_joint"
#define sKPHidden12 "cart_punk_grid_fl_joint"
#define sKPHidden13 "cart_punk_grid_fr_joint"
#define sKPHidden14 "cart_punk_grid_rl_joint"
#define sKPHidden15 "cart_punk_grid_rr_joint"
#define sKPHidden16 "cart_punk_tire_fl_joint"
#define sKPHidden17 "cart_punk_tire_fr_joint"
#define sKPHidden18 "cart_punk_tire_rl_joint"
#define sKPHidden19 "cart_punk_tire_rr_joint"
/* Character name stems of the preview model files (.data). */
char *g_kartPreviewCharaNames[13] = {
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
extern void __dt__18clCSModelInterfaceFv();

static inline void KP_GetTranslate(HSD_JObj *j, Vec3 *v) {
    if (!j) {
        __assert("jobj.h", 0x3e4, "jobj");
    }
    *v = j->translate;
}

static inline unsigned char KP_MtxIsDirty(HSD_JObj *j) {
    unsigned char ret;

    if (!j) {
        __assert("jobj.h", 0x25d, "jobj");
    }
    ret = 0;
    if (!(j->flags & 0x800000) && (j->flags & 0x40)) {
        ret = 1;
    }
    return ret;
}

static inline void KP_SetMtxDirty(HSD_JObj *j) {
    if (j && !KP_MtxIsDirty(j)) {
        HSD_JObjSetMtxDirtySub(j);
    }
}

static inline void KP_SetTranslate(HSD_JObj *j, float x, float y, float z) {
    if (!j) {
        __assert("jobj.h", 0x3a9, "jobj");
    }
    j->translate.x = x;
    j->translate.y = y;
    j->translate.z = z;
    if (!(j->flags & 0x2000000)) {
        KP_SetMtxDirty(j);
    }
}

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
    view_x = 0.0f;
    view_y = 0.0f;
    chara = ch;
    anim_state = 0;
    frame = 0.0f;
    end_frame = 60.0f;
    kart = 0;
    tires = 0;
    driver = 0;
    kartPose = 0;
    anims[0] = 0;
    anims[1] = 0;
    anims[2] = 0;
    anims[3] = 0;
    ponytail = 0;
    ponytailJoint = 0;
    if (chara < 0 || chara >= 13) {
        return;
    }
    {
        km = GetKartModelNameEntry(chara, -1);
        cd = GetCharacterDataEntry(chara);
        kart = new clNormal3D((char *)km->full, flag);
        driver = new clNormal3D((const char *)cd->driver_model, flag);
        kartPose = new clNormal3D((const char *)cd->kart_model, 0);
        clNormal3D_SetAnimLoop(driver, 0.0f, 0, 1.0f, 0.0f, 0.0f);
        switch (chara) {
        case 3:
            ponytailJoint = ResolveJointByName(driver, sKPPonyJoint);
            ponytail = new clNormal3D(sKPPonyModel, flag);
            clNormal3D_SetAnimLoop(ponytail, 0.0f, 0, 1.0f, 0.0f, 30.0f);
            break;
        }
        sprintf(buf, sKPFmtHandGoo, g_kartPreviewCharaNames[chara]);
        handGooJoint = ResolveJointByName(driver, buf);
        sprintf(buf, sKPFmtHandPa, g_kartPreviewCharaNames[chara]);
        handPaJoint = ResolveJointByName(driver, buf);
        sprintf(buf, sKPFmtHandFin, g_kartPreviewCharaNames[chara]);
        handFinJoint = ResolveJointByName(driver, buf);
        HSD_JObjSetFlags(handPaJoint, 0x10);
        HSD_JObjSetFlags(handFinJoint, 0x10);
        tires = new clNormal3D(sKPTireModel, flag);
        tireSetFL = ResolveJointByName(tires, sKPKartJoint0);
        tireSetFR = ResolveJointByName(tires, sKPKartJoint1);
        tireSetRL = ResolveJointByName(tires, sKPKartJoint2);
        tireSetRR = ResolveJointByName(tires, sKPKartJoint3);

        {
            float x;
            float y;
            float z;
            sprintf(buf, sKPFmtDriver0, g_kartPreviewCharaNames[chara]);
            src = ResolveJointByName(kart, buf);
            if (!src) {
                __assert("jobj.h", 0x3e4, "jobj");
            }
            x = src->translate.x;
            y = src->translate.y;
            z = src->translate.z;
            KP_SetTranslate((tireSetFL), x, y, z);
        }
        {
            float x;
            float y;
            float z;
            sprintf(buf, sKPFmtDriver1, g_kartPreviewCharaNames[chara]);
            src = ResolveJointByName(kart, buf);
            if (!src) {
                __assert("jobj.h", 0x3e4, "jobj");
            }
            x = src->translate.x;
            y = src->translate.y;
            z = src->translate.z;
            KP_SetTranslate((tireSetFR), x, y, z);
        }
        {
            float x;
            float y;
            float z;
            sprintf(buf, sKPFmtDriver2, g_kartPreviewCharaNames[chara]);
            src = ResolveJointByName(kart, buf);
            if (!src) {
                __assert("jobj.h", 0x3e4, "jobj");
            }
            x = src->translate.x;
            y = src->translate.y;
            z = src->translate.z;
            KP_SetTranslate((tireSetRL), x, y, z);
        }
        {
            float x;
            float y;
            float z;
            sprintf(buf, sKPFmtDriver3, g_kartPreviewCharaNames[chara]);
            src = ResolveJointByName(kart, buf);
            if (!src) {
                __assert("jobj.h", 0x3e4, "jobj");
            }
            x = src->translate.x;
            y = src->translate.y;
            z = src->translate.z;
            KP_SetTranslate((tireSetRR), x, y, z);
        }

        HSD_JObjSetFlagsAll(ResolveJointByName(tires, sKPHidden0), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(tires, sKPHidden1), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(tires, sKPHidden2), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(tires, sKPHidden3), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(tires, sKPHidden4), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(tires, sKPHidden5), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(tires, sKPHidden6), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(tires, sKPHidden7), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(tires, sKPHidden8), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(tires, sKPHidden9), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(tires, sKPHidden10), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(tires, sKPHidden11), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(tires, sKPHidden12), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(tires, sKPHidden13), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(tires, sKPHidden14), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(tires, sKPHidden15), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(tires, sKPHidden16), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(tires, sKPHidden17), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(tires, sKPHidden18), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(tires, sKPHidden19), 0x10);

        for (i = 0; i < 4; i++) {
            anims[i] = new clNormal3D(((KPCharData *)cd)->anims[g_kartPreviewAnimIds[i]], 0);
        }
        clNormal3D_SetAnimLoop(kartPose, 30.0f, anims[0], 0.0f, 0.0f, 0.0f);
        ObjectTree_BlendOrCopy_Timed(driver, Archive_GetRootJObj(kartPose), Archive_GetRootJObj(driver), 0.0f, 0);
        if (flag) {
            clNormal3D_SetFlags(kart, 0x40000000, 0);
            clNormal3D_SetFlags(driver, 0x40000000, 0);
        }
    }
    return;
}

clCSKartModel::~clCSKartModel() {
    clCSKartModel *p = this;
    int i;
    {
        if (p->kart) {
            Object_DtorWithGXSync(p->kart, 1);
        }
        if (p->tires) {
            Object_DtorWithGXSync(p->tires, 1);
        }
        if (p->driver) {
            Object_DtorWithGXSync(p->driver, 1);
        }
        if (p->kartPose) {
            Object_DtorWithGXSync(p->kartPose, 1);
        }
        for (i = 0; i < 4; i++) {
            if (p->anims[i]) {
                Object_DtorWithGXSync(p->anims[i], 1);
            }
        }
        if (p->ponytail) {
            Object_DtorWithGXSync(p->ponytail, 1);
        }
        OrthoCam_Release();
        PreviewLight_Release();

    }

}

extern "C" void clCSKartModel_PlayWinAnim(clCSKartModel *p) {
    p->anim_state = 2;
    p->frame = 0.0f;
    p->end_frame = GetCharacterDataEntry(p->chara)->winAnimEnd;
    if (p->chara == 3) {
        HSD_JObjClearFlags(p->handPaJoint, 0x10);
        HSD_JObjSetFlags(p->handGooJoint, 0x10);
        HSD_JObjSetFlags(p->handFinJoint, 0x10);
    } else {
        HSD_JObjClearFlags(p->handGooJoint, 0x10);
        HSD_JObjSetFlags(p->handPaJoint, 0x10);
        HSD_JObjSetFlags(p->handFinJoint, 0x10);
    }
}

extern "C" void clCSKartModel_PlayPlacedAnim(clCSKartModel *p) {
    p->anim_state = 3;
    p->frame = 0.0f;
    p->end_frame = GetCharacterDataEntry(p->chara)->placedAnimEnd;
    HSD_JObjClearFlags(p->handGooJoint, 0x10);
    HSD_JObjSetFlags(p->handPaJoint, 0x10);
    HSD_JObjSetFlags(p->handFinJoint, 0x10);
}

extern "C" void clCSKartModel_Animate(clCSKartModel *p) {
    void *anim;
    float frame;
    if (p->driver) {
        if (p->anim_state == 2) {
            anim = p->anims[2];
        } else if (p->anim_state == 3) {
            anim = p->anims[3];
        } else {
            anim = p->anims[1];
        }
        clNormal3D_SetAnimLoop(p->kartPose, p->frame, anim, 0.0f, 0.0f, 0.0f);
        ObjectTree_BlendOrCopy_Timed(p->driver, Archive_GetRootJObj(p->kartPose), Archive_GetRootJObj(p->driver), 0.0f, 0);
        Object_DriveAnimMatrix(p->driver);
        if (p->ponytail) {
            clNormal3D_Exec(p->ponytail);
        }
        frame = p->frame;
        frame += 1.0f;
        p->frame = frame;
        if (frame >= p->end_frame) {
            p->frame = 0.0f;
        }
    }
}

void clCSKartModel::Draw() {
    clCSKartModel *p = this;
    if (p->kart == 0 || p->driver == 0) {
        return;
    }
    if (OrthoCam_GetView() == 0) {
        return;
    }
    if (PreviewLight_Get() == 0) {
        return;
    }
    CamView_ShiftFrustum(OrthoCam_GetView(), p->view_x, p->view_y);
    if (!CamView_Begin(OrthoCam_GetView())) {
        return;
    }
    PreviewLight_Apply(PreviewLight_Get());
    CamView_SetupLights(OrthoCam_GetView());
    Object_RenderJObjTree(p->kart, 7);
    Object_RenderJObjTree(p->tires, 7);
    Object_RenderJObjTree(p->driver, 7);
    if (p->ponytail != 0 && p->ponytailJoint != 0) {
        Object_SetAnimBinding(p->ponytail, HSD_JObjGetMtxPtr(p->ponytailJoint), 0);
        Object_DriveAnimMatrix(p->ponytail);
        Object_RenderJObjTree(p->ponytail, 7);
    }
    CamView_End(OrthoCam_GetView());
    PreviewLight_Deactivate(PreviewLight_Get());
}

extern "C" void clCSKartModel_SetViewOffset(clCSKartModel *p, float x, float y) {
    p->view_x = x;
    p->view_y = y;
}

extern "C" void clCSKartModel_SetScale(clCSKartModel *p, float x, float y, float z) {
    if (p->kart == 0 || p->driver == 0) {
        return;
    }
    Object_SetJObjScaleXYZ(p->kart, x, y, z);
    Object_SetJObjScaleXYZ(p->tires, x, y, z);
    Object_SetJObjScaleXYZ(p->driver, x, y, z);
    Object_SetJObjScaleXYZ(p->kartPose, x, y, z);
    if (p->ponytail) {
        Object_SetJObjScaleXYZ(p->ponytail, x, y, z);
    }
}

extern "C" void clCSKartModel_SetRotationX(clCSKartModel *p, float r) {
    if (p->kart == 0 || p->driver == 0) {
        return;
    }
    Object_SetJObjRotationX(p->kart, r);
    Object_SetJObjRotationX(p->tires, r);
    Object_SetJObjRotationX(p->driver, r);
    Object_SetJObjRotationX(p->kartPose, r);
}

extern "C" void clCSKartModel_SetRotationY(clCSKartModel *p, float r) {
    if (p->kart == 0 || p->driver == 0) {
        return;
    }
    Object_SetJObjRotationY(p->kart, r);
    Object_SetJObjRotationY(p->tires, r);
    Object_SetJObjRotationY(p->driver, r);
    Object_SetJObjRotationY(p->kartPose, r);
}

extern "C" void clCSKartModel_SetColor(clCSKartModel *p, float r, float g, float b, float a) {
    if (p->kart == 0 || p->driver == 0) {
        return;
    }
    Object_SetColorRGBA(p->kart, 0, r, g, b, a);
    Object_SetColorRGBA(p->tires, 0, r, g, b, a);
    Object_SetColorRGBA(p->driver, 0, r, g, b, a);
    if (p->ponytail) {
        Object_SetColorRGBA(p->ponytail, 0, r, g, b, a);
    }
}

extern "C" void clCSKartModel_SetAlpha(clCSKartModel *p, float a) {
    if (p->kart == 0 || p->driver == 0) {
        return;
    }
    Object_SetColorAlphaOnly(p->kart, a, 0);
    Object_SetColorAlphaOnly(p->tires, a, 0);
    Object_SetColorAlphaOnly(p->driver, a, 0);
    if (p->ponytail) {
        Object_SetColorAlphaOnly(p->ponytail, a, 0);
    }
}
