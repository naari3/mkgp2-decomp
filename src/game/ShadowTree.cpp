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

extern "C" {
#include "sysdolphin/baselib/dobj.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/ShadowTree_private.h"
struct HSD_JObj;
struct HSD_DObj;
unsigned char DObj_GetBoundingSphere(struct HSD_JObj *, struct HSD_DObj *, Vec *, float *);
unsigned char JObjTree_GetBounds(struct HSD_JObj *root, Vec *min, Vec *max);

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
            if (this->jobj->flags & 0x40000) {
                this->jobj->flags |= 0x10000000;
                this->jobj->flags &= ~0x40000;
            }
            if (this->jobj->flags & 0x80000) {
                this->jobj->flags |= 0x20000000;
                this->jobj->flags &= ~0x80000;
            }
            if (this->jobj->flags & 0x100000) {
                this->jobj->flags |= 0x40000000;
                this->jobj->flags &= ~0x100000;
            }
            this->jobj->child = HSD_JObjAlloc();
            g_shadowJObjCount++;
            ShadowTree_CloneJoint(orig, this->jobj->child, this->jobj, 1);
        }
    }
};

extern "C" {

HSD_DObj *HSD_DObjGetNext(HSD_DObj *dobj) {
    return dobj ? dobj->next : 0;
}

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
    } else if (src->flags & 0x4000) {
        dst->dobj = src->dobj;
    } else if (src->flags & 0x20) {
        dst->dobj = src->dobj;
    }
    ShadowSetupMatrix(dst);
    if (src->flags & 0x1000) {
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

void ShadowTree_Free(HSD_JObj *j, unsigned char keep) {
    if (j) {
        if ((j->flags & 0x4020) ? 0 : 1) {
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
        } else if (j->flags & 0x4000) {
            j->dobj = 0;
        } else if (j->flags & 0x20) {
            j->dobj = 0;
        }
        if (!(j->flags & 0x1000)) {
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

void Caster::CollectProxies() {
    if (this->root) {
        HSD_JObj *jobj = this->root;
        int depth = 0;
        HSD_JObj *next;

        while (jobj) {
            if (depth < 0) {
                break;
            }
            if (!(HSD_JObjGetFlags(jobj) & 0x10)) {
                if (HSD_JObjGetFlags(jobj) & 0x1000) {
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
                if (!(HSD_JObjGetFlags(jobj) & 0x1000) && (next = HSD_JObjGetChild(jobj))) {
                    depth++;
                    goto advance;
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
        advance:
            jobj = next;
        }
    }
}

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

void Caster::InsertDObjs() {
    if (this->root) {
        HSD_DObj *dobj;
        HSD_JObj *jobj = this->root;
        int depth = 0;
        HSD_JObj *next;

        while (jobj) {
            if (!(HSD_JObjGetFlags(jobj) & 0x10)) {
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
                if (!(HSD_JObjGetFlags(jobj) & 0x1000) && (next = HSD_JObjGetChild(jobj))) {
                    depth++;
                    goto advance;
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
        advance:
            jobj = next;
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
