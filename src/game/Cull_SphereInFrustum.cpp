/*
 * 0x801375D8..0x80138CE4: course object culling and occluder setup.
 * Activation and the per-frame update live in CoinSystem.cpp.
 */
#include "game/types/size_t.h"
#include "game/Cull_SphereInFrustum.h"

#include "game/types/Vec.h"
#include "game/types/CameraFrustum.h"
struct OccluderShape {
    Vec pts[4];
    float zmax;
    FrustumPlane planes[5];
};
struct Occluder {
    Occluder *next;
    Occluder *activeNext;
    OccluderShape shape;
    Vec center;
    float radius;

    inline Occluder(Vec *a, Vec *b, Vec *c, Vec *d);
    Occluder * Init(Vec *a, Vec *b, Vec *c, Vec *d);
};
#include "game/types/HSD_DObj.h"
#include "game/types/HSD_PObj.h"
#include "game/types/HSD_JObj.h"

extern "C" {
float (*g_cullViewMtx)[4];
CameraFrustum *g_cullFrustum;
Occluder *g_occluders;
Occluder *g_activeOccluders;
Vec g_cullViewCenter;
#include "game/types/mtx_fns.h"
#include "game/PathCursor.h"
#include "game/MemoryManager_Alloc.h"

#include "sysdolphin/baselib/jobj.h"
struct HSD_JObj;
struct HSD_PObj;
unsigned char DList_GetWorldQuad(struct HSD_JObj *jobj, struct HSD_PObj *pobj, Vec *corner0, Vec *corner1, Vec *corner2, Vec *corner3);
#include "game/types/math_fns.h"
unsigned char Occluder_ProjectToView(OccluderShape *s);

}

static inline unsigned char SphereInViewFrustum(Vec *p, Vec *v, float r) {
    v->z = g_cullViewMtx[2][0] * p->x + g_cullViewMtx[2][1] * p->y + g_cullViewMtx[2][2] * p->z +
           g_cullViewMtx[2][3];
    if (v->z - r > g_cullFrustum->nearZ) {
        return 0;
    }
    if (v->z + r < g_cullFrustum->farZ) {
        return 0;
    }
    v->x = g_cullViewMtx[0][0] * p->x + g_cullViewMtx[0][1] * p->y + g_cullViewMtx[0][2] * p->z +
           g_cullViewMtx[0][3];
    if (v->x * g_cullFrustum->right.x + v->z * g_cullFrustum->right.z > r) {
        return 0;
    }
    if (v->x * g_cullFrustum->left.x + v->z * g_cullFrustum->left.z > r) {
        return 0;
    }
    v->y = g_cullViewMtx[1][0] * p->x + g_cullViewMtx[1][1] * p->y + g_cullViewMtx[1][2] * p->z +
           g_cullViewMtx[1][3];
    if (v->y * g_cullFrustum->bottom.y + v->z * g_cullFrustum->bottom.z > r) {
        return 0;
    }
    if (v->y * g_cullFrustum->top.y + v->z * g_cullFrustum->top.z > r) {
        return 0;
    }
    return 1;
}

static inline unsigned char SphereNotOccluded(Occluder *o, Vec *v, float r) {
    if (o->shape.zmax < v->z + r) {
        return 1;
    }
    if (v->x * o->shape.planes[0].x + v->y * o->shape.planes[0].y + v->z * o->shape.planes[0].z +
            o->shape.planes[0].d >
        -r) {
        return 1;
    }
    if (v->x * o->shape.planes[1].x + v->y * o->shape.planes[1].y + v->z * o->shape.planes[1].z +
            o->shape.planes[1].d >
        -r) {
        return 1;
    }
    if (v->x * o->shape.planes[2].x + v->y * o->shape.planes[2].y + v->z * o->shape.planes[2].z +
            o->shape.planes[2].d >
        -r) {
        return 1;
    }
    if (v->x * o->shape.planes[3].x + v->y * o->shape.planes[3].y + v->z * o->shape.planes[3].z +
            o->shape.planes[3].d >
        -r) {
        return 1;
    }
    if (v->x * o->shape.planes[4].x + v->y * o->shape.planes[4].y + v->z * o->shape.planes[4].z +
            o->shape.planes[4].d >
        -r) {
        return 1;
    }
    return 0;
}

/* Same frustum test as SphereInViewFrustum, writing the view-space centre to g_cullViewCenter. */
static inline unsigned char SphereInViewFrustumGlobal(Vec *p, float r) {
    g_cullViewCenter.z = g_cullViewMtx[2][0] * p->x + g_cullViewMtx[2][1] * p->y +
                         g_cullViewMtx[2][2] * p->z + g_cullViewMtx[2][3];
    if (g_cullViewCenter.z - r > g_cullFrustum->nearZ) {
        return 0;
    }
    if (g_cullViewCenter.z + r < g_cullFrustum->farZ) {
        return 0;
    }
    float x = g_cullViewMtx[0][0] * p->x + g_cullViewMtx[0][1] * p->y + g_cullViewMtx[0][2] * p->z +
              g_cullViewMtx[0][3];
    g_cullViewCenter.x = x;
    if (x * g_cullFrustum->right.x + g_cullViewCenter.z * g_cullFrustum->right.z > r) {
        return 0;
    }
    if (x * g_cullFrustum->left.x + g_cullViewCenter.z * g_cullFrustum->left.z > r) {
        return 0;
    }
    g_cullViewCenter.y = g_cullViewMtx[1][0] * p->x + g_cullViewMtx[1][1] * p->y +
                         g_cullViewMtx[1][2] * p->z + g_cullViewMtx[1][3];
    if (g_cullViewCenter.y * g_cullFrustum->bottom.y + g_cullViewCenter.z * g_cullFrustum->bottom.z > r) {
        return 0;
    }
    if (g_cullViewCenter.y * g_cullFrustum->top.y + g_cullViewCenter.z * g_cullFrustum->top.z > r) {
        return 0;
    }
    return 1;
}

extern "C" unsigned char Cull_SphereInFrustum(Vec *p, float r)
{
    return SphereInViewFrustumGlobal(p, r);
}

extern "C" unsigned char Cull_SphereVisibleEx(Vec *p, Vec *out, float r)
{
    if (out == 0) {
        out = &g_cullViewCenter;
    }
    if (!SphereInViewFrustum(p, out, r)) {
        return 0;
    }
    for (Occluder *o = g_activeOccluders; o != 0; o = o->activeNext) {
        if (!SphereNotOccluded(o, out, r)) {
            return 0;
        }
    }
    return 1;
}

extern "C" unsigned char Cull_SphereVisible(Vec *p, float r)
{
    if (!SphereInViewFrustumGlobal(p, r)) {
        return 0;
    }
    for (Occluder *o = g_activeOccluders; o != 0; o = o->activeNext) {
        if (!SphereNotOccluded(o, &g_cullViewCenter, r)) {
            return 0;
        }
    }
    return 1;
}

extern "C" void Cull_BeginFrame(float (*m)[4], CameraFrustum *frustum)
{
    Occluder *o;
    Occluder *tail;
    g_cullViewMtx = m;
    g_cullFrustum = frustum;
    g_activeOccluders = 0;
    tail = 0;
    for (o = g_occluders; o != 0; o = o->next) {
        Vec v;
        if (SphereInViewFrustum(&o->center, &v, o->radius) && Occluder_ProjectToView(&o->shape)) {
            if (tail == 0) {
                g_activeOccluders = o;
                tail = o;
                o->activeNext = 0;
            } else {
                tail->activeNext = o;
                tail = o;
                o->activeNext = 0;
            }
        }
    }
}

static inline void MakePlane(FrustumPlane *plane, Vec *a, Vec *b, Vec *c) {
    Vec e1;
    Vec e2;
    Vec n;
    e1.x = b->x - a->x;
    e1.y = b->y - a->y;
    e1.z = b->z - a->z;
    e2.x = c->x - a->x;
    e2.y = c->y - a->y;
    e2.z = c->z - a->z;
    PSVECCrossProduct(&e1, &e2, &n);
    PSVECNormalize(&n, &n);
    plane->x = n.x;
    plane->y = n.y;
    plane->z = n.z;
    plane->d = -(n.x * a->x + n.y * a->y + n.z * a->z);
}

extern "C" unsigned char Occluder_ProjectToView(OccluderShape *s)
{
    Vec v0;
    Vec v1;
    Vec v2;
    Vec v3;
    if (g_cullViewMtx == 0 || s == 0) {
        return 0;
    }
    PSMTXMultVec(g_cullViewMtx, &s->pts[0], &v0);
    PSMTXMultVec(g_cullViewMtx, &s->pts[1], &v1);
    PSMTXMultVec(g_cullViewMtx, &s->pts[2], &v2);
    PSMTXMultVec(g_cullViewMtx, &s->pts[3], &v3);
    s->zmax = v0.z;
    if (v1.z > s->zmax) {
        s->zmax = v1.z;
    }
    if (v2.z > s->zmax) {
        s->zmax = v2.z;
    }
    if (v3.z > s->zmax) {
        s->zmax = v3.z;
    }
    Vec origin;
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    MakePlane(&s->planes[0], &v0, &v1, &v2);
    if (s->planes[0].d > 0.0f) {
        MakePlane(&s->planes[1], &origin, &v0, &v1);
        MakePlane(&s->planes[2], &origin, &v1, &v2);
        MakePlane(&s->planes[3], &origin, &v2, &v3);
        MakePlane(&s->planes[4], &origin, &v3, &v0);
        return 0;
    }
    MakePlane(&s->planes[0], &v2, &v1, &v0);
    MakePlane(&s->planes[1], &origin, &v1, &v0);
    MakePlane(&s->planes[2], &origin, &v2, &v1);
    MakePlane(&s->planes[3], &origin, &v3, &v2);
    MakePlane(&s->planes[4], &origin, &v0, &v3);
    return 1;
}

extern "C" void Occluder_FreeAll(void)
{
    Occluder *p = g_occluders;
    while (p) {
        Occluder *next = p->next;
        if (p) {
            MemoryManager_TimedFree(p);
        }
        p = next;
    }
    g_occluders = 0;
    g_activeOccluders = 0;
}

#include "game/types/operator_new.h"

inline Occluder::Occluder(Vec *a, Vec *b, Vec *c, Vec *d) {
    this->Init(a, b, c, d);
}

static inline HSD_PObj *DObjPObj(HSD_DObj *d) {
    return d != 0 ? d->pobj : 0;
}

static inline HSD_PObj *PObjNext(HSD_PObj *p) {
    return p != 0 ? p->next : 0;
}

static inline HSD_DObj *DObjNext(HSD_DObj *d) {
    return d != 0 ? d->next : 0;
}

#include "game/JObjNav.h"
extern "C" void Occluder_CollectFromJObj(HSD_JObj *root)
{
    Vec v[4];

    if (root) {
        HSD_JObj *jobj = root;
        int depth = 0;
        HSD_JObj *next;

        while (jobj) {
            for (HSD_DObj *dobj = HSD_JObjGetDObj(jobj); dobj; dobj = DObjNext(dobj)) {
                for (HSD_PObj *pobj = DObjPObj(dobj); pobj; pobj = PObjNext(pobj)) {
                    if (DList_GetWorldQuad(jobj, pobj, &v[0], &v[1], &v[2], &v[3])) {
                        Occluder *o = new Occluder(&v[0], &v[1], &v[2], &v[3]);
                        Occluder *p;
                        if ((p = g_occluders) == 0) {
                            g_occluders = o;
                        } else {
                            while (p->next) {
                                p = p->next;
                            }
                            p->next = o;
                        }
                    }
                }
            }
            if (!(HSD_JObjGetFlags(jobj) & JOBJ_INSTANCE) && (next = HSD_JObjGetChild(jobj))) {
                depth++;
                goto advance;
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

extern "C" void Frustum_Build(CameraFrustum *frustum, float fovy, float aspect, float zfar, float znear)
{
    Vec origin;
    Vec b;
    Vec c;
    if (frustum != 0) {
        frustum->nearZ = -zfar;
        frustum->farZ = -znear;
        float t = tan(0.5f * fovy);
        float w = t * aspect;
        origin.x = 0.0f;
        origin.y = 0.0f;
        origin.z = 0.0f;
        b.x = frustum->farZ * w;
        b.y = -frustum->farZ * t;
        b.z = frustum->farZ;
        c.x = b.x;
        c.y = -b.y;
        c.z = b.z;
        MakePlane(&frustum->right, &origin, &b, &c);
        b.x = -frustum->farZ * w;
        b.y = frustum->farZ * t;
        b.z = frustum->farZ;
        c.x = b.x;
        c.y = -b.y;
        c.z = b.z;
        MakePlane(&frustum->left, &origin, &b, &c);
        b.x = -frustum->farZ * w;
        b.y = -frustum->farZ * t;
        b.z = frustum->farZ;
        c.x = -b.x;
        c.y = b.y;
        c.z = b.z;
        MakePlane(&frustum->bottom, &origin, &b, &c);
        b.x = frustum->farZ * w;
        b.y = frustum->farZ * t;
        b.z = frustum->farZ;
        c.x = -b.x;
        c.y = b.y;
        c.z = b.z;
        MakePlane(&frustum->top, &origin, &b, &c);
    }
}

/* Bounds vector of the occluder setup: an array-backed vec, so whole-vector
 * copies are word copies (lwz/stw) like the target. */
struct OccVec {
    float v[3];
};

static inline void OccVecMax(OccVec *m, Vec *p) {
    if (p->x > m->v[0]) {
        m->v[0] = p->x;
    }
    if (p->y > m->v[1]) {
        m->v[1] = p->y;
    }
    if (p->z > m->v[2]) {
        m->v[2] = p->z;
    }
}

static inline void OccVecMin(OccVec *m, Vec *p) {
    if (p->x < m->v[0]) {
        m->v[0] = p->x;
    }
    if (p->y < m->v[1]) {
        m->v[1] = p->y;
    }
    if (p->z < m->v[2]) {
        m->v[2] = p->z;
    }
}

static inline void OccVecSet(Vec *dst, Vec *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* Occluder from four corner points: stores the quad and a bounding sphere
 * (center of the AABB, radius to its max corner). */
Occluder *Occluder::Init(Vec *a, Vec *b, Vec *c, Vec *d) {
    OccVec mx;
    OccVec mn;

    this->next = 0;
    this->activeNext = 0;
    this->center.x = 0.0f;
    this->center.y = 0.0f;
    this->center.z = 0.0f;
    this->radius = 0.0f;
    OccVecSet(&this->shape.pts[0], a);
    OccVecSet(&this->shape.pts[1], b);
    OccVecSet(&this->shape.pts[2], c);
    OccVecSet(&this->shape.pts[3], d);
    mx = *(const OccVec *)a;
    mn = mx;
    OccVecMax(&mx, b);
    OccVecMin(&mn, b);
    OccVecMax(&mx, c);
    OccVecMin(&mn, c);
    OccVecMax(&mx, d);
    OccVecMin(&mn, d);
    this->center.x = 0.5f * (mx.v[0] + mn.v[0]);
    this->center.y = 0.5f * (mx.v[1] + mn.v[1]);
    this->center.z = 0.5f * (mx.v[2] + mn.v[2]);
    PSVECSubtract((Vec *)&mx, &this->center, (Vec *)&mx);
    this->radius = PSVECMag((Vec *)&mx);
    return this;
}
