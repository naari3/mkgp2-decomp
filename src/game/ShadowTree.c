/* ---- ShadowTree_Counts.c ---- */
extern int g_shadowJObjCount;
extern int g_shadowDObjCount;

/* Live counts of the objects ShadowTree_CloneJoint allocates; CourseEnvironment
 * prints them with the sizes 0x88 (HSD_JObj) and 0x18 (HSD_DObj). */
int ShadowTree_GetDObjCount(void) {
    return g_shadowDObjCount;
}

int ShadowTree_GetJObjCount(void) {
    return g_shadowJObjCount;
}

/* ---- ShadowCaster.cpp ---- */
#pragma push
#pragma exceptions on
#pragma cplusplus on
/*
 * 0x801746A8..0x80174D94: a shadow caster bound to a model's joint tree.
 * Setup walks the tree once to optionally swap flagged joints for proxy
 * copies (restored by the proxy destructor), measures the model's bounds,
 * and registers every display object with the shadow set; draw, reset,
 * destructor and constructor follow; the tree free/clone helpers and
 * HSD_DObjGetNext come after it in this file.
 * Real C++ for the proxy ctor/dtor; mangled names are bridged in
 * tools/extab_user_renames.json.
 */

#include "game/types/HSD_JObj.h"
#include "sysdolphin/baselib/dobj.h"


#include "game/types/Vec3f.h"
#include "game/types/BBox.h"

extern "C" {
unsigned int HSD_JObjGetFlags(HSD_JObj *);
HSD_DObj *HSD_JObjGetDObj(HSD_JObj *);
unsigned char DObj_GetBoundingSphere(HSD_JObj *, HSD_DObj *, Vec3f *, float *);
void BBox_Insert(BBox *, HSD_JObj *, HSD_DObj *, Vec3f *, float);
void BBox_Cull(BBox *);
void HSD_JObjClearFlags(HSD_JObj *, unsigned int);
HSD_JObj *HSD_JObjAlloc(void);
void ShadowTree_CloneJoint(HSD_JObj *, HSD_JObj *, HSD_JObj *, unsigned char);
extern int g_shadowJObjCount;
}

struct Proxy {
    ~Proxy();
    Proxy *next;
    HSD_JObj *jobj;
    HSD_JObj *orig;
    unsigned int origFlags;

    Proxy(HSD_JObj *jobj) {
        next = 0;
        this->jobj = jobj;
        orig = 0;
        if (this->jobj) {
            orig = this->jobj->child;
            origFlags = this->jobj->flags;
            HSD_JObjClearFlags(this->jobj, 0x1000);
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


static inline HSD_DObj *DObjNext(HSD_DObj *d) {
    if (d) {
        return d->next;
    }
    return 0;
}

static inline HSD_JObj *JObjChild(HSD_JObj *j) {
    return j == 0 ? 0 : j->child;
}

static inline HSD_JObj *JObjNext(HSD_JObj *j) {
    return j == 0 ? 0 : j->next;
}

static inline HSD_JObj *JObjParent(HSD_JObj *j) {
    return j == 0 ? 0 : j->parent;
}


#include "game/types/ShadowCaster.h"

extern "C" {
extern const Vec3f ShadowCaster_rodata_80370858;
extern const Vec3f ShadowCaster_rodata_80370864;
void BBox_Clear(BBox *);
unsigned char JObjTree_GetBounds(HSD_JObj *, Vec3f *, Vec3f *);
void BBox_SetBounds(BBox *, Vec3f *, Vec3f *);
void ShadowTree_Free(HSD_JObj *, unsigned char);
void HSD_JObjUnref(HSD_JObj *);
}

#pragma auto_inline off

extern "C" {

void Caster_Cull(Caster *self) {
    BBox_Cull(&self->sub);
}

void Caster_InsertDObjs(Caster *self) {
    if (self->root) {
        HSD_DObj *dobj;
        HSD_JObj *jobj = self->root;
        int depth = 0;
        HSD_JObj *next;

        while (jobj) {
            if (!(HSD_JObjGetFlags(jobj) & 0x10)) {
                if (HSD_JObjGetDObj(jobj)) {
                    for (dobj = HSD_JObjGetDObj(jobj); dobj; dobj = DObjNext(dobj)) {
                        Vec3f pos;
                        float r;

                        if (DObj_GetBoundingSphere(jobj, dobj, &pos, &r)) {
                            BBox_Insert(&self->sub, jobj, dobj, &pos, r);
                        }
                    }
                }
                if (!(HSD_JObjGetFlags(jobj) & 0x1000) && (next = JObjChild(jobj))) {
                    depth++;
                    goto advance;
                }
            }
            if (depth <= 0 || !(next = JObjNext(jobj))) {
                do {
                    next = JObjParent(jobj);
                    depth--;
                    if (!next) {
                        break;
                    }
                    jobj = next;
                } while (!(next = JObjNext(jobj)));
                if (depth <= 0) {
                    break;
                }
            }
        advance:
            jobj = next;
        }
    }
}

void Caster_FreeProxies(Caster *self) {
    Proxy *prev = 0;
    Proxy *p = self->proxies;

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
        p = self->proxies;
    }
    self->proxies = 0;
}

void Caster_CollectProxies(Caster *self) {
    if (self->root) {
        HSD_JObj *jobj = self->root;
        int depth = 0;
        HSD_JObj *next;

        while (jobj) {
            if (depth < 0) {
                break;
            }
            if (!(HSD_JObjGetFlags(jobj) & 0x10)) {
                if (HSD_JObjGetFlags(jobj) & 0x1000) {
                    Proxy *proxy = new Proxy(jobj);
                    Proxy *p = self->proxies;

                    if (!p) {
                        self->proxies = proxy;
                    } else {
                        while (p->next) {
                            p = p->next;
                        }
                        p->next = proxy;
                    }
                }
                if (!(HSD_JObjGetFlags(jobj) & 0x1000) && (next = JObjChild(jobj))) {
                    depth++;
                    goto advance;
                }
            }
            if (!(next = JObjNext(jobj))) {
                do {
                    next = JObjParent(jobj);
                    if (!next) {
                        break;
                    }
                    jobj = next;
                    depth--;
                } while (!(next = JObjNext(jobj)));
            }
        advance:
            jobj = next;
        }
    }
}

void Caster_Clear(Caster *self) {
    BBox_Clear(&self->sub);
    Caster_FreeProxies(self);
    self->root = 0;
}

int Caster_Setup(Caster *self, HSD_JObj *root, unsigned char proxy) {
    Caster_Clear(self);
    if (!root) {
        return 0;
    }
    self->root = root;
    if (proxy) {
        Caster_CollectProxies(self);
    }
    {
        Vec3f min = ShadowCaster_rodata_80370858;
        Vec3f max = ShadowCaster_rodata_80370864;

        if (JObjTree_GetBounds(self->root, &min, &max)) {
            BBox_SetBounds(&self->sub, &min, &max);
        }
    }
    Caster_InsertDObjs(self);
    return 1;
}

}


Caster::~Caster() {
    Caster_Clear(this);
}

Caster::Caster(HSD_JObj *root, unsigned char proxy) {
    this->root = 0;
    proxies = 0;
    Caster_Setup(this, root, proxy);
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
#pragma pop

/* ---- ShadowTree.c ---- */
#pragma push
#pragma exceptions on
#pragma use_lmw_stmw on
/* ---- ShadowTreeFree.c ---- */
#include "game/ShadowTree_private.h"
static inline void FreeJoint(HSD_JObj *j) {
    if (j) {
        int has_dobj;
        if (j->flags & 0x4020) has_dobj = 0; else has_dobj = 1;
        if (has_dobj) {
            HSD_DObj *d = HSD_JObjGetDObj(j);
            while (d) {
                HSD_DObj *next = HSD_DObjGetNext(d);
                d->flags = 0; d->mobj = 0; d->pobj = 0;
                HSD_DObjRemove(d); g_shadowDObjCount--;
                d = next;
            }
            j->dobj = 0;
        } else if (j->flags & 0x4000) j->dobj = 0;
        else if (j->flags & 0x20) j->dobj = 0;
        if (!(j->flags & 0x1000)) ShadowTree_Free(j->child, 0);
        j->child = 0;
        ShadowTree_Free(j->next, 0);
        j->next = 0;
        HSD_JObjUnref(j); g_shadowJObjCount--;
    }
}
void ShadowTree_Free(HSD_JObj *j, unsigned char keep) {
    if (j) {
        int has_dobj;
        if (j->flags & 0x4020) has_dobj = 0; else has_dobj = 1;
        if (has_dobj) {
            HSD_DObj *d = HSD_JObjGetDObj(j);
            while (d) {
                HSD_DObj *next = ShadowDObjNext(d);
                d->flags = 0; d->mobj = 0; d->pobj = 0;
                HSD_DObjRemove(d); g_shadowDObjCount--;
                d = next;
            }
            j->dobj = 0;
        } else if (j->flags & 0x4000) j->dobj = 0;
        else if (j->flags & 0x20) j->dobj = 0;
        if (!(j->flags & 0x1000)) FreeJoint(j->child);
        j->child = 0;
        FreeJoint(j->next);
        j->next = 0;
        if (!keep) { HSD_JObjUnref(j); g_shadowJObjCount--; }
    }
}

/* ---- ShadowTreeClone.c ---- */
#pragma push
#pragma readonly_strings on
#include "game/ShadowTree_private.h"
void ShadowTree_CloneJoint(HSD_JObj *src, HSD_JObj *dst, HSD_JObj *parent, unsigned char root) {
    ShadowJointFields *s = (ShadowJointFields *)src;
    ShadowJointFields *d = (ShadowJointFields *)dst;
    if (!src || !dst || !parent) return;
    d->parent = parent;
    dst->flags = src->flags | 0x40;
    if (!root) {
        d->transform[0] = s->transform[0]; d->transform[1] = s->transform[1];
        d->transform[2] = s->transform[2]; d->transform[3] = s->transform[3];
        d->transform[4] = s->transform[4]; d->transform[5] = s->transform[5];
        d->transform[6] = s->transform[6]; d->transform[7] = s->transform[7];
        d->transform[8] = s->transform[8]; d->transform[9] = s->transform[9];
    }
    if (ShadowHasDObj(src)) {
        HSD_DObj *p = HSD_JObjGetDObj(src);
        HSD_DObj *prev = 0;
        while (p) {
            HSD_DObj *copy = HSD_DObjAlloc();
            g_shadowDObjCount++;
            if (!prev) HSD_JObjAddDObj(dst, copy);
            else HSD_DObjInsertNext(prev, copy);
            copy->flags = p->flags;
            copy->mobj = p->mobj;
            copy->pobj = p->pobj;
            prev = copy;
            p = ShadowDObjNext(p);
        }
    } else if (src->flags & 0x4000) dst->dobj = src->dobj;
    else if (src->flags & 0x20) dst->dobj = src->dobj;
    ShadowSetupMatrix(dst);
    if (src->flags & 0x1000) dst->child = src->child;
    else if (src->child) {
        dst->child = HSD_JObjAlloc();
        g_shadowJObjCount++;
        ShadowTree_CloneJoint(src->child, dst->child, dst, 0);
    } else dst->child = 0;
    if (!root && src->next) {
        dst->next = HSD_JObjAlloc();
        g_shadowJObjCount++;
        ShadowTree_CloneJoint(src->next, dst->next, parent, 0);
    } else dst->next = 0;
}
#pragma pop
#pragma pop

/* ---- HSD_DObjGetNext.c ---- */
HSD_DObj *HSD_DObjGetNext(HSD_DObj *dobj) {
    if (dobj != 0) return dobj->next;
    return 0;
}
