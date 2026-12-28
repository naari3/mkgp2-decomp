/*
 * ShadowTree.cpp, 0x80174698..0x801752C0: a shadow caster bound to a model's
 * joint tree. Setup walks the tree once to optionally swap flagged joints for
 * proxy copies (restored by the proxy destructor), measures the model's
 * bounds, and registers every display object with the shadow set.
 *
 * Built with -inline deferred: the functions stand in the reverse of their
 * address order. ShadowTree_Free calls itself; the compiler expands that call
 * once, and the size it estimates for it (over the limit) is what keeps
 * ~Proxy, FreeProxies, Clear, Setup and the caster's constructor and
 * destructor calls.
 */

#include "game/ShadowTree.h"
#include "game/types/HSD_JObj.h"
#include "game/types/Vec.h"
#include "game/types/BBox.h"
#include "game/types/ShadowCaster.h"
#include "game/JObjNav.h"
#include "sysdolphin/baselib/debug.h"
#include "game/JObjInline.h"

extern "C" {
#include "sysdolphin/baselib/dobj.h"
#include "sysdolphin/baselib/jobj.h"

/* Overlay for the parent and transform fields omitted by the partial SDK header. */
typedef struct ShadowJointFields {
    char object[8];
    HSD_JObj *next, *parent, *child;
    unsigned int flags;
    HSD_DObj *dobj;
    float transform[10];
} ShadowJointFields;
extern int g_shadowJObjCount, g_shadowDObjCount;
extern HSD_DObj *HSD_DObjAlloc(void);
extern void HSD_DObjInsertNext(HSD_DObj *, HSD_DObj *);
extern void HSD_JObjAddDObj(HSD_JObj *, HSD_DObj *);
extern void HSD_DObjRemove(HSD_DObj *);
extern HSD_JObj *HSD_JObjAlloc(void);
extern void ShadowTree_Free(HSD_JObj *j, unsigned char keep);
extern void ShadowTree_CloneJoint(HSD_JObj *src, HSD_JObj *dst, HSD_JObj *parent, unsigned char root);
static inline int ShadowHasDObj(HSD_JObj *j) { int result; if (j->flags & 0x4020) result = 0; else result = 1; return result; }
static inline void ShadowSetupMatrix(HSD_JObj *j) {
    if (j && HSD_JObjMtxIsDirty(j)) HSD_JObjSetupMatrixSub(j);
}

#include "game/miyazakishare/DListUtil.h"

/* Live counts of the objects ShadowTree_CloneJoint allocates; CourseEnvironment
 * prints them with the sizes 0x88 (HSD_JObj) and 0x18 (HSD_DObj). */
int g_shadowJObjCount;
int g_shadowDObjCount;
}

struct Proxy {
    Proxy *next;
    HSD_JObj *jobj;
    HSD_JObj *orig;
    unsigned int origFlags;

    ~Proxy();
    Proxy(HSD_JObj *jobj) {
        next = 0;
        this->jobj = jobj;
        orig = 0;
        if (this->jobj) {
            orig = this->jobj->child;
            origFlags = this->jobj->flags;
            HSD_JObjClearFlags(this->jobj, JOBJ_INSTANCE);
            if (this->jobj->flags & JOBJ_OPA) {
                this->jobj->flags |= JOBJ_ROOT_OPA;
                this->jobj->flags &= ~JOBJ_OPA;
            }
            if (this->jobj->flags & JOBJ_XLU) {
                this->jobj->flags |= JOBJ_ROOT_XLU;
                this->jobj->flags &= ~JOBJ_XLU;
            }
            if (this->jobj->flags & JOBJ_TEXEDGE) {
                this->jobj->flags |= JOBJ_ROOT_TEXEDGE;
                this->jobj->flags &= ~JOBJ_TEXEDGE;
            }
            this->jobj->child = HSD_JObjAlloc();
            g_shadowJObjCount++;
            ShadowTree_CloneJoint(orig, this->jobj->child, this->jobj, 1);
        }
    }
};

#include "game/DObjNav.h"

extern "C" {
/* Copies joint src into the newly allocated dst under parent, then its
 * children and (unless root) its siblings the same way. Each copy gets its own
 * display objects sharing src's materials and polygons, except that a joint
 * flagged 0x4000 or 0x20 shares src's display object and one flagged 0x1000
 * src's children. root keeps dst's own transform. */
void ShadowTree_CloneJoint(HSD_JObj *src, HSD_JObj *dst, HSD_JObj *parent, unsigned char root) {
    ShadowJointFields *s = (ShadowJointFields *)src;
    ShadowJointFields *d = (ShadowJointFields *)dst;
    if (!src || !dst || !parent) {
        return;
    }
    d->parent = parent;
    dst->flags = src->flags | 0x40;
    if (!root) {
        d->transform[0] = s->transform[0];
        d->transform[1] = s->transform[1];
        d->transform[2] = s->transform[2];
        d->transform[3] = s->transform[3];
        d->transform[4] = s->transform[4];
        d->transform[5] = s->transform[5];
        d->transform[6] = s->transform[6];
        d->transform[7] = s->transform[7];
        d->transform[8] = s->transform[8];
        d->transform[9] = s->transform[9];
    }
    if (ShadowHasDObj(src)) {
        HSD_DObj *p = HSD_JObjGetDObj(src);
        HSD_DObj *prev = 0;
        while (p) {
            HSD_DObj *copy = HSD_DObjAlloc();
            g_shadowDObjCount++;
            if (!prev) {
                HSD_JObjAddDObj(dst, copy);
            } else {
                HSD_DObjInsertNext(prev, copy);
            }
            copy->flags = p->flags;
            copy->mobj = p->mobj;
            copy->pobj = p->pobj;
            prev = copy;
            p = HSD_DObjGetNext(p);
        }
    } else if (src->flags & JOBJ_SPLINE) {
        dst->dobj = src->dobj;
    } else if (src->flags & JOBJ_PTCL) {
        dst->dobj = src->dobj;
    }
    ShadowSetupMatrix(dst);
    if (src->flags & JOBJ_INSTANCE) {
        dst->child = src->child;
    } else if (src->child) {
        dst->child = HSD_JObjAlloc();
        g_shadowJObjCount++;
        ShadowTree_CloneJoint(src->child, dst->child, dst, 0);
    } else {
        dst->child = 0;
    }
    if (!root && src->next) {
        dst->next = HSD_JObjAlloc();
        g_shadowJObjCount++;
        ShadowTree_CloneJoint(src->next, dst->next, parent, 0);
    } else {
        dst->next = 0;
    }
}

/* Frees a cloned joint tree: each joint's display objects (a spline or
 * particle joint's dobj field holds something else and is only cleared),
 * its children (not below an instance joint, whose child is shared) and
 * its siblings, then the joint itself unless keep. */
void ShadowTree_Free(HSD_JObj *j, unsigned char keep) {
    if (j) {
        if ((j->flags & (JOBJ_SPLINE | JOBJ_PTCL)) ? 0 : 1) {
            HSD_DObj *d = HSD_JObjGetDObj(j);
            while (d) {
                HSD_DObj *next = HSD_DObjGetNext(d);
                d->flags = 0;
                d->mobj = 0;
                d->pobj = 0;
                HSD_DObjRemove(d);
                g_shadowDObjCount--;
                d = next;
            }
            j->dobj = 0;
        } else if (j->flags & JOBJ_SPLINE) {
            j->dobj = 0;
        } else if (j->flags & JOBJ_PTCL) {
            j->dobj = 0;
        }
        if (!(j->flags & JOBJ_INSTANCE)) {
            ShadowTree_Free(j->child, 0);
        }
        j->child = 0;
        ShadowTree_Free(j->next, 0);
        j->next = 0;
        if (!keep) {
            HSD_JObjUnref(j);
            g_shadowJObjCount--;
        }
    }
}
}

Proxy::~Proxy() {
    if (orig) {
        ShadowTree_Free(jobj->child, 1);
        HSD_JObjUnref(jobj->child);
        g_shadowJObjCount--;
        jobj->child = orig;
        jobj->flags = origFlags;
        orig = 0;
    }
}

Caster::Caster(HSD_JObj *root, unsigned char proxy) {
    this->root = 0;
    proxies = 0;
    this->Setup(root, proxy);
}

Caster::~Caster() {
    this->Clear();
}

/* Rebuilds the caster for root: with proxy, collects the instance joints;
 * then sizes the tree from the joints' bounds and inserts every visible
 * display object. 0 without a root. */
int Caster::Setup(HSD_JObj *root, unsigned char proxy) {
    this->Clear();
    if (!root) {
        return 0;
    }
    this->root = root;
    if (proxy) {
        this->CollectProxies();
    }
    {
        Vec min = { 0.0f, 0.0f, 0.0f };
        Vec max = { 0.0f, 0.0f, 0.0f };

        if (JObjTree_GetBounds(this->root, &min, &max)) {
            this->sub.SetBounds(&min, &max);
        }
    }
    this->InsertDObjs();
    return 1;
}

void Caster::Clear() {
    this->sub.Clear();
    this->FreeProxies();
    this->root = 0;
}

/* Appends a Proxy for each visible instance joint, in walk order; the walk
 * does not enter instances or hidden joints. */
void Caster::CollectProxies() {
    if (this->root) {
        HSD_JObj *jobj;
        int depth = 0;
        HSD_JObj *next;

        for (jobj = this->root; jobj; jobj = next) {
            if (depth < 0) {
                break;
            }
            if (!(HSD_JObjGetFlags(jobj) & JOBJ_HIDDEN)) {
                if (HSD_JObjGetFlags(jobj) & JOBJ_INSTANCE) {
                    Proxy *proxy = new Proxy(jobj);
                    Proxy *p = this->proxies;

                    if (!p) {
                        this->proxies = proxy;
                    } else {
                        while (p->next) {
                            p = p->next;
                        }
                        p->next = proxy;
                    }
                }
                if (!(HSD_JObjGetFlags(jobj) & JOBJ_INSTANCE) && (next = HSD_JObjGetChild(jobj))) {
                    depth++;
                    continue;
                }
            }
            if (!(next = HSD_JObjGetNext(jobj))) {
                do {
                    next = HSD_JObjGetParent(jobj);
                    if (!next) {
                        break;
                    }
                    jobj = next;
                    depth--;
                } while (!(next = HSD_JObjGetNext(jobj)));
            }
        }
    }
}

/* Deletes the proxy list from its tail, walking it again for each one. */
void Caster::FreeProxies() {
    Proxy *prev = 0;
    Proxy *p = this->proxies;

    while (p) {
        while (p->next) {
            prev = p;
            p = p->next;
        }
        delete p;
        if (!prev) {
            break;
        }
        prev->next = 0;
        prev = 0;
        p = this->proxies;
    }
    this->proxies = 0;
}

/* Inserts each display object of the visible joints by its world bounding
 * sphere. The walk skips instances' children and stops when it climbs back
 * to the root, so the root's siblings are left out. */
void Caster::InsertDObjs() {
    if (this->root) {
        HSD_DObj *dobj;
        HSD_JObj *jobj;
        int depth = 0;
        HSD_JObj *next;

        for (jobj = this->root; jobj; jobj = next) {
            if (!(HSD_JObjGetFlags(jobj) & JOBJ_HIDDEN)) {
                if (HSD_JObjGetDObj(jobj)) {
                    dobj = HSD_JObjGetDObj(jobj);
                    while (dobj) {
                        Vec pos;
                        float r;

                        if (DObj_GetBoundingSphere(jobj, dobj, &pos, &r)) {
                            this->sub.Insert((FlagObject *)jobj, (FlagObject *)dobj, &pos, r);
                        }
                        if (dobj) {
                            dobj = dobj->next;
                        } else {
                            dobj = 0;
                        }
                    }
                }
                if (!(HSD_JObjGetFlags(jobj) & JOBJ_INSTANCE) && (next = HSD_JObjGetChild(jobj))) {
                    depth++;
                    continue;
                }
            }
            if (depth <= 0 || !(next = HSD_JObjGetNext(jobj))) {
                do {
                    next = HSD_JObjGetParent(jobj);
                    depth--;
                    if (!next) {
                        break;
                    }
                    jobj = next;
                } while (!(next = HSD_JObjGetNext(jobj)));
                if (depth <= 0) {
                    break;
                }
            }
        }
    }
}

void Caster::Cull() {
    this->sub.Visible();
}

extern "C" {
int ShadowTree_GetJObjCount(void *renderer) {
    return g_shadowJObjCount;
}

int ShadowTree_GetDObjCount(void *renderer) {
    return g_shadowDObjCount;
}
}
