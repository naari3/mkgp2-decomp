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
extern void CamView_ShiftFrustum(void *cam, float x, float y);
extern void Object_RenderJObjTree(void *obj, int flags);
extern void Object_SetColorRGBA(void *obj, int, float r, float g, float b, float a);
extern void Object_SetJObjRotationX(void *obj, float r);
extern void Object_SetJObjRotationY(void *obj, float r);
extern void Object_SetJObjScaleXYZ(void *obj, float x, float y, float z);
extern int OrthoCam_Acquire(void);
extern int PreviewLight_Apply(RenderTargetHolder *h);
extern void PreviewLight_Deactivate(RenderTargetHolder *h);
extern RenderTargetHolder *PreviewLight_Get(void);
extern void __ct__10clNormal3DFPCcUc(void *self, const char *name, int flags);
extern int clNormal3D_Exec(void *obj);
extern void clNormal3D_SetFlags(void *obj, unsigned int set, unsigned int clear);
extern int clNormal3D_SetScale(void *obj, float frame, void *anim, float a, float b, float c);
}

#include "game/types/clNormal3D.h"

extern "C" {
extern void *Alloc(unsigned long size);
extern void MemoryManager_TimedFree(void *p);
extern void Object_SetJObjRotationZ(clNormal3D *obj, float r);
extern void Object_SetJObjPositionXYZ(clNormal3D *obj, float x, float y, float z);
extern void *OrthoCam_GetView(void);
extern unsigned char CamView_Begin(void *cam);
extern void CamView_SetupLights(void *cam);
extern void CamView_End(void *cam);
extern void OrthoCam_Release(void);
extern int PreviewLight_Acquire(void);
extern void PreviewLight_Release(void);
}

void *operator new(size_t size);
void operator delete(void *p);

#include "game/types/clCSModel.h"

extern "C" {
extern void DoublyLinkedList_EraseRange();
extern const float lbl_806D76E0;
extern const float lbl_806D76E4;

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
    x = lbl_806D76E0;
    y = lbl_806D76E0;
    r = lbl_806D76E4;
    g = lbl_806D76E4;
    b = lbl_806D76E4;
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
        return clNormal3D_SetScale(p->model, sx, 0, sy, 0.0f, 0.0f);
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
extern char lbl_806D76D0[7];
extern char lbl_806D76D8[5];
extern const float lbl_806D76E0;
extern const float lbl_806D76E4;

extern void HSD_LObjDeleteCurrentAll(int);
extern void HSD_LObjAddCurrent(void *rt);
extern void HSD_LObjRemoveAll(void *rt);
extern void *HSD_LObjLoadDesc(void *desc);
extern void *Alloc(unsigned long size);
extern void MemoryManager_TimedFree(void *p);
extern void Object_SetColorAlphaOnly(void *obj, float a, int);
extern void *OrthoCam_GetView(void);
extern unsigned char CamView_Begin(void *cam);
extern void CamView_SetupLights(void *cam);
extern void CamView_End(void *cam);
extern void OrthoCam_Release(void);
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
        __assert(lbl_806D76D0, 0x25D, lbl_806D76D8);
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
        __assert(lbl_806D76D0, 0x47C, lbl_806D76D8);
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
extern const float lbl_806D76E8;
extern const float lbl_806D76EC;

/* .rodata 0x803600E0..0x80360440 (TU-owned). The ctor addresses everything
 * from the section start, so the tables it reads are statics. */
extern const int KartPreview_rodata_803600E0[4];
extern const char lbl_803600F0[9];
const int KartPreview_rodata_803600E0[4] = {0, 5, 42, 43};
const char lbl_803600F0[9] = "mspacman";
#define sKPWingJoint "chara_peach_pony_null_joint"
#define sKPWingModel "pony.dat"
#define sKPFmtHead "chara_%s_hand_goo_joint"
#define sKPFmtHandL "chara_%s_hand_pa_joint"
#define sKPFmtHandR "chara_%s_hand_fin_joint"
#define sKPKartModel "cart_tire.dat"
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
extern char lbl_806D7670[];
extern char lbl_806D7678[];
extern char lbl_806D7680[];
extern char lbl_806D7688[];
extern char lbl_806D7690[];
extern char lbl_806D7698[];
extern char lbl_806D76A0[];
extern char lbl_806D76A8[];
extern char lbl_806D76B0[];
extern char lbl_806D76B8[];
extern char lbl_806D76C0[];
extern char lbl_806D76C8[];
/* Character name stems of the preview model files (.data). */
char *g_kartPreviewCharaNames[13] = {
    (char *)&lbl_806D7670,
    (char *)&lbl_806D7678,
    (char *)&lbl_806D7680,
    (char *)&lbl_806D7688,
    (char *)&lbl_806D7690,
    (char *)&lbl_806D7698,
    (char *)&lbl_806D76A0,
    (char *)&lbl_806D76A8,
    (char *)&lbl_806D76B0,
    (char *)&lbl_803600F0,
    (char *)&lbl_806D76B8,
    (char *)&lbl_806D76C0,
    (char *)&lbl_806D76C8
};
extern void __dt__18clCSModelInterfaceFv();


static inline void KP_GetTranslate(HSD_JObj *j, Vec3 *v) {
    if (!j) {
        __assert(lbl_806D76D0, 0x3e4, lbl_806D76D8);
    }
    *v = j->translate;
}

static inline unsigned char KP_MtxIsDirty(HSD_JObj *j) {
    unsigned char ret;

    if (!j) {
        __assert(lbl_806D76D0, 0x25d, lbl_806D76D8);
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
        __assert(lbl_806D76D0, 0x3a9, lbl_806D76D8);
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

#pragma push
#pragma use_lmw_stmw on
clCSKartModel::clCSKartModel(int ch, unsigned char flag) {
    char buf[0x28];
    CharacterData *cd;
    KartModelFiles *km;
    HSD_JObj *src;
    int i;

    OrthoCam_Acquire();
    PreviewLight_Acquire();
    view_x = lbl_806D76E0;
    view_y = lbl_806D76E0;
    chara = ch;
    anim_state = 0;
    frame = lbl_806D76E0;
    end_frame = lbl_806D76E8;
    kart = 0;
    obj8 = 0;
    driver = 0;
    obj10 = 0;
    anims14[0] = 0;
    anims14[1] = 0;
    anims14[2] = 0;
    anims14[3] = 0;
    obj24 = 0;
    jobj28 = 0;
    if (chara < 0 || chara >= 13) {
        return;
    }
    {
        km = GetKartModelNameEntry(chara, -1);
        cd = GetCharacterDataEntry(chara);
        kart = new clNormal3D((char *)km->full, flag);
        driver = new clNormal3D((const char *)cd->driver_model, flag);
        obj10 = new clNormal3D((const char *)cd->kart_model, 0);
        clNormal3D_SetScale(driver, lbl_806D76E0, 0, lbl_806D76E4, lbl_806D76E0, lbl_806D76E0);
        switch (chara) {
        case 3:
            jobj28 = ResolveJointByName(driver, sKPWingJoint);
            obj24 = new clNormal3D(sKPWingModel, flag);
            clNormal3D_SetScale(obj24, lbl_806D76E0, 0, lbl_806D76E4, lbl_806D76E0, lbl_806D76EC);
            break;
        }
        sprintf(buf, sKPFmtHead, g_kartPreviewCharaNames[chara]);
        jobj3C = ResolveJointByName(driver, buf);
        sprintf(buf, sKPFmtHandL, g_kartPreviewCharaNames[chara]);
        jobj40 = ResolveJointByName(driver, buf);
        sprintf(buf, sKPFmtHandR, g_kartPreviewCharaNames[chara]);
        jobj44 = ResolveJointByName(driver, buf);
        HSD_JObjSetFlags(jobj40, 0x10);
        HSD_JObjSetFlags(jobj44, 0x10);
        obj8 = new clNormal3D(sKPKartModel, flag);
        jobj2C = ResolveJointByName(obj8, sKPKartJoint0);
        jobj30 = ResolveJointByName(obj8, sKPKartJoint1);
        jobj34 = ResolveJointByName(obj8, sKPKartJoint2);
        jobj38 = ResolveJointByName(obj8, sKPKartJoint3);

        {
            float x;
            float y;
            float z;
            sprintf(buf, sKPFmtDriver0, g_kartPreviewCharaNames[chara]);
            src = ResolveJointByName(kart, buf);
            if (!src) {
                __assert(lbl_806D76D0, 0x3e4, lbl_806D76D8);
            }
            x = src->translate.x;
            y = src->translate.y;
            z = src->translate.z;
            KP_SetTranslate((jobj2C), x, y, z);
        }
        {
            float x;
            float y;
            float z;
            sprintf(buf, sKPFmtDriver1, g_kartPreviewCharaNames[chara]);
            src = ResolveJointByName(kart, buf);
            if (!src) {
                __assert(lbl_806D76D0, 0x3e4, lbl_806D76D8);
            }
            x = src->translate.x;
            y = src->translate.y;
            z = src->translate.z;
            KP_SetTranslate((jobj30), x, y, z);
        }
        {
            float x;
            float y;
            float z;
            sprintf(buf, sKPFmtDriver2, g_kartPreviewCharaNames[chara]);
            src = ResolveJointByName(kart, buf);
            if (!src) {
                __assert(lbl_806D76D0, 0x3e4, lbl_806D76D8);
            }
            x = src->translate.x;
            y = src->translate.y;
            z = src->translate.z;
            KP_SetTranslate((jobj34), x, y, z);
        }
        {
            float x;
            float y;
            float z;
            sprintf(buf, sKPFmtDriver3, g_kartPreviewCharaNames[chara]);
            src = ResolveJointByName(kart, buf);
            if (!src) {
                __assert(lbl_806D76D0, 0x3e4, lbl_806D76D8);
            }
            x = src->translate.x;
            y = src->translate.y;
            z = src->translate.z;
            KP_SetTranslate((jobj38), x, y, z);
        }

        HSD_JObjSetFlagsAll(ResolveJointByName(obj8, sKPHidden0), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(obj8, sKPHidden1), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(obj8, sKPHidden2), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(obj8, sKPHidden3), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(obj8, sKPHidden4), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(obj8, sKPHidden5), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(obj8, sKPHidden6), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(obj8, sKPHidden7), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(obj8, sKPHidden8), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(obj8, sKPHidden9), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(obj8, sKPHidden10), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(obj8, sKPHidden11), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(obj8, sKPHidden12), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(obj8, sKPHidden13), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(obj8, sKPHidden14), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(obj8, sKPHidden15), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(obj8, sKPHidden16), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(obj8, sKPHidden17), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(obj8, sKPHidden18), 0x10);
        HSD_JObjSetFlagsAll(ResolveJointByName(obj8, sKPHidden19), 0x10);

        for (i = 0; i < 4; i++) {
            anims14[i] = new clNormal3D(((KPCharData *)cd)->anims[KartPreview_rodata_803600E0[i]], 0);
        }
        clNormal3D_SetScale(obj10, lbl_806D76EC, anims14[0], lbl_806D76E0, lbl_806D76E0, lbl_806D76E0);
        ObjectTree_BlendOrCopy_Timed(driver, Archive_GetRootJObj(obj10), Archive_GetRootJObj(driver), lbl_806D76E0, 0);
        if (flag) {
            clNormal3D_SetFlags(kart, 0x40000000, 0);
            clNormal3D_SetFlags(driver, 0x40000000, 0);
        }
    }
    return;
}
#pragma pop

clCSKartModel::~clCSKartModel() {
    clCSKartModel *p = this;
    int i;
    {
        if (p->kart) {
            Object_DtorWithGXSync(p->kart, 1);
        }
        if (p->obj8) {
            Object_DtorWithGXSync(p->obj8, 1);
        }
        if (p->driver) {
            Object_DtorWithGXSync(p->driver, 1);
        }
        if (p->obj10) {
            Object_DtorWithGXSync(p->obj10, 1);
        }
        for (i = 0; i < 4; i++) {
            if (p->anims14[i]) {
                Object_DtorWithGXSync(p->anims14[i], 1);
            }
        }
        if (p->obj24) {
            Object_DtorWithGXSync(p->obj24, 1);
        }
        OrthoCam_Release();
        PreviewLight_Release();

    }

}

extern "C" void clCSKartModel_PlayWinAnim(clCSKartModel *p) {
    p->anim_state = 2;
    p->frame = 0.0f;
    p->end_frame = GetCharacterDataEntry(p->chara)->anim1C;
    if (p->chara == 3) {
        HSD_JObjClearFlags(p->jobj40, 0x10);
        HSD_JObjSetFlags(p->jobj3C, 0x10);
        HSD_JObjSetFlags(p->jobj44, 0x10);
    } else {
        HSD_JObjClearFlags(p->jobj3C, 0x10);
        HSD_JObjSetFlags(p->jobj40, 0x10);
        HSD_JObjSetFlags(p->jobj44, 0x10);
    }
}

extern "C" void clCSKartModel_PlayPlacedAnim(clCSKartModel *p) {
    p->anim_state = 3;
    p->frame = 0.0f;
    p->end_frame = GetCharacterDataEntry(p->chara)->anim24;
    HSD_JObjClearFlags(p->jobj3C, 0x10);
    HSD_JObjSetFlags(p->jobj40, 0x10);
    HSD_JObjSetFlags(p->jobj44, 0x10);
}

extern "C" void clCSKartModel_Animate(clCSKartModel *p) {
    void *anim;
    float frame;
    if (p->driver) {
        if (p->anim_state == 2) {
            anim = p->anims14[2];
        } else if (p->anim_state == 3) {
            anim = p->anims14[3];
        } else {
            anim = p->anims14[1];
        }
        clNormal3D_SetScale(p->obj10, p->frame, anim, lbl_806D76E0, lbl_806D76E0, lbl_806D76E0);
        ObjectTree_BlendOrCopy_Timed(p->driver, Archive_GetRootJObj(p->obj10), Archive_GetRootJObj(p->driver), lbl_806D76E0, 0);
        Object_DriveAnimMatrix(p->driver);
        if (p->obj24) {
            clNormal3D_Exec(p->obj24);
        }
        frame = p->frame + lbl_806D76E4;
        p->frame = frame;
        if (frame >= p->end_frame) {
            p->frame = lbl_806D76E0;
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
    Object_RenderJObjTree(p->obj8, 7);
    Object_RenderJObjTree(p->driver, 7);
    if (p->obj24 != 0 && p->jobj28 != 0) {
        Object_SetAnimBinding(p->obj24, HSD_JObjGetMtxPtr(p->jobj28), 0);
        Object_DriveAnimMatrix(p->obj24);
        Object_RenderJObjTree(p->obj24, 7);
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
    Object_SetJObjScaleXYZ(p->obj8, x, y, z);
    Object_SetJObjScaleXYZ(p->driver, x, y, z);
    Object_SetJObjScaleXYZ(p->obj10, x, y, z);
    if (p->obj24) {
        Object_SetJObjScaleXYZ(p->obj24, x, y, z);
    }
}

extern "C" void clCSKartModel_SetRotationX(clCSKartModel *p, float r) {
    if (p->kart == 0 || p->driver == 0) {
        return;
    }
    Object_SetJObjRotationX(p->kart, r);
    Object_SetJObjRotationX(p->obj8, r);
    Object_SetJObjRotationX(p->driver, r);
    Object_SetJObjRotationX(p->obj10, r);
}

extern "C" void clCSKartModel_SetRotationY(clCSKartModel *p, float r) {
    if (p->kart == 0 || p->driver == 0) {
        return;
    }
    Object_SetJObjRotationY(p->kart, r);
    Object_SetJObjRotationY(p->obj8, r);
    Object_SetJObjRotationY(p->driver, r);
    Object_SetJObjRotationY(p->obj10, r);
}

extern "C" void clCSKartModel_SetColor(clCSKartModel *p, float r, float g, float b, float a) {
    if (p->kart == 0 || p->driver == 0) {
        return;
    }
    Object_SetColorRGBA(p->kart, 0, r, g, b, a);
    Object_SetColorRGBA(p->obj8, 0, r, g, b, a);
    Object_SetColorRGBA(p->driver, 0, r, g, b, a);
    if (p->obj24) {
        Object_SetColorRGBA(p->obj24, 0, r, g, b, a);
    }
}

extern "C" void clCSKartModel_SetAlpha(clCSKartModel *p, float a) {
    if (p->kart == 0 || p->driver == 0) {
        return;
    }
    Object_SetColorAlphaOnly(p->kart, a, 0);
    Object_SetColorAlphaOnly(p->obj8, a, 0);
    Object_SetColorAlphaOnly(p->driver, a, 0);
    if (p->obj24) {
        Object_SetColorAlphaOnly(p->obj24, a, 0);
    }
}

