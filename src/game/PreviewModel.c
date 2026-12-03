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

/* Stays a local view: the constructor call passes the unsigned char flag
 * unconverted, which the real clNormal3D(const char *, int) would widen. */
struct Normal3D {
    unsigned char opaque[0x5C];
    Normal3D(void *resource, unsigned char mode);
    ~Normal3D();
};

extern "C" {
extern void *Alloc(unsigned long size);
extern void MemoryManager_TimedFree(void *p);
extern void Object_SetColorRGBA(Normal3D *obj, int, float r, float g, float b, float a);
extern void Object_SetJObjRotationX(Normal3D *obj, float r);
extern void Object_SetJObjRotationY(Normal3D *obj, float r);
extern void Object_SetJObjRotationZ(Normal3D *obj, float r);
extern void Object_SetJObjScaleXYZ(Normal3D *obj, float x, float y, float z);
extern void Object_SetJObjPositionXYZ(Normal3D *obj, float x, float y, float z);
extern void Object_RenderJObjTree(Normal3D *obj, int flags);
extern int clNormal3D_Exec(Normal3D *obj);
extern int clNormal3D_SetScale(Normal3D *obj, float, int, float, float, float);
extern void clNormal3D_SetFlags(Normal3D *obj, unsigned int set, unsigned int clear);
extern void *OrthoCam_GetView(void);
extern void CamView_ShiftFrustum(void *cam, float x, float y);
extern unsigned char CamView_Begin(void *cam);
extern void CamView_SetupLights(void *cam);
extern void CamView_End(void *cam);
extern int OrthoCam_Acquire(void);
extern void OrthoCam_Release(void);
extern void *PreviewLight_Get(void);
extern void PreviewLight_Apply(void *rt);
extern void PreviewLight_Deactivate(void *rt);
extern int PreviewLight_Acquire(void);
extern void PreviewLight_Release(void);
}

void *operator new(size_t size);
void operator delete(void *p);

#include "game/types/clCSModel.h"

extern "C" {
extern void DoublyLinkedList_EraseRange();
extern void __ct__10clNormal3DFPCci();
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

extern "C" PreviewLists *PreviewModel_bss_806D1560;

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
    if (!PreviewModel_bss_806D1560) {
        PreviewModel_bss_806D1560 = new PreviewLists;
    }
    if (!PreviewModel_bss_806D1560) {
        return 0;
    }
    return 1;
}

extern "C" void PreviewModel_FreeLists(void) {
    if (PreviewModel_bss_806D1560) {
        delete PreviewModel_bss_806D1560;
        PreviewModel_bss_806D1560 = 0;
    }
}

extern "C" void PreviewModel_ClearLists(void) {
    PreviewLists *p = PreviewModel_bss_806D1560;
    if (p) {
        p->clearAll();
    }
}

extern "C" void PreviewModel_Queue(clCSModel *m, int layer) {
    if (PreviewModel_bss_806D1560) {
        clCSModel *v = m;
        if (v && layer >= 0 && layer < 8) {
            PreviewModel_bss_806D1560->lists[layer].push_back(v);
        }
    }
}

extern "C" void PreviewModel_RenderAll(void) {
    if (PreviewModel_bss_806D1560) RenderAll(PreviewModel_bss_806D1560);
}

extern "C" void PreviewModel_RenderLayer(int layer) {
    if (PreviewModel_bss_806D1560 && layer >= 0 && layer < 8) {
        PreviewList &l = PreviewModel_bss_806D1560->lists[layer];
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
    model = new Normal3D(resource, flag);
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
