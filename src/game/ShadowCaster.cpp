/*
 * 0x801746A8..0x80174D94: a shadow caster bound to a model's joint tree.
 * Setup walks the tree once to optionally swap flagged joints for proxy
 * copies (restored by the proxy destructor), measures the model's bounds,
 * and registers every display object with the shadow set; draw, reset,
 * destructor and constructor follow. The tree free/clone helpers after it
 * (0x80174D94..0x801752C0) are still asm.
 * Real C++ for the proxy ctor/dtor; mangled names are bridged in
 * tools/extab_user_renames.json.
 */

struct DObj {
    char pad00[0x4];
    DObj *next;
};

struct JObj {
    char pad00[0x8];
    JObj *next;
    JObj *parent;
    JObj *child;
    unsigned int flags;
};

struct ShadowSet;

#include "game/types/Vec3f.h"

extern "C" {
unsigned int HSD_JObjGetFlags(JObj *);
DObj *HSD_JObjGetDObj(JObj *);
unsigned char DObj_GetBoundingSphere(JObj *, DObj *, Vec3f *, float *);
void BBox_Insert(ShadowSet *, JObj *, DObj *, Vec3f *, float);
void BBox_Cull(ShadowSet *);
void HSD_JObjClearFlags(JObj *, unsigned int);
JObj *HSD_JObjAlloc(void);
void fn_80175048(JObj *, JObj *, JObj *, unsigned char);
extern int lbl_806D15E8;
}

struct Proxy {
    ~Proxy();
    Proxy *next;
    JObj *jobj;
    JObj *orig;
    unsigned int origFlags;

    Proxy(JObj *jobj) {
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
            lbl_806D15E8++;
            fn_80175048(orig, this->jobj->child, this->jobj, 1);
        }
    }
};


static inline DObj *DObjNext(DObj *d) {
    if (d) {
        return d->next;
    }
    return 0;
}

static inline JObj *JObjChild(JObj *j) {
    return j == 0 ? 0 : j->child;
}

static inline JObj *JObjNext(JObj *j) {
    return j == 0 ? 0 : j->next;
}

static inline JObj *JObjParent(JObj *j) {
    return j == 0 ? 0 : j->parent;
}

struct ShadowSet {
    ShadowSet();
    ~ShadowSet();
    char pad00[0x40];
};

struct Caster {
    JObj *root;
    ShadowSet sub;
    Proxy *proxies;

    Caster(JObj *root, unsigned char proxy);
    ~Caster();
};

extern "C" {
extern const Vec3f ShadowCaster_rodata_80370858;
extern const Vec3f ShadowCaster_rodata_80370864;
void BBox_Clear(ShadowSet *);
unsigned char JObjTree_GetBounds(JObj *, Vec3f *, Vec3f *);
void BBox_SetBounds(ShadowSet *, Vec3f *, Vec3f *);
void ShadowTree_Free(JObj *, unsigned char);
void HSD_JObjUnref(JObj *);
}

#pragma auto_inline off

extern "C" {

void Caster_Cull(Caster *self) {
    BBox_Cull(&self->sub);
}

void Caster_InsertDObjs(Caster *self) {
    if (self->root) {
        DObj *dobj;
        JObj *jobj = self->root;
        int depth = 0;
        JObj *next;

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
        JObj *jobj = self->root;
        int depth = 0;
        JObj *next;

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

int Caster_Setup(Caster *self, JObj *root, unsigned char proxy) {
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

#pragma exceptions on

Caster::~Caster() {
    Caster_Clear(this);
}

Caster::Caster(JObj *root, unsigned char proxy) {
    this->root = 0;
    proxies = 0;
    Caster_Setup(this, root, proxy);
}

Proxy::~Proxy() {
    if (orig) {
        ShadowTree_Free(jobj->child, 1);
        HSD_JObjUnref(jobj->child);
        lbl_806D15E8--;
        jobj->child = orig;
        jobj->flags = origFlags;
        orig = 0;
    }
}

#pragma exceptions reset

#pragma auto_inline reset
