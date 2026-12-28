/*
 * 0x801375D8..0x80138CE4: frustum and occluder culling of spheres.
 * Scene3D builds the frustum and calls Cull_BeginFrame each frame;
 * CourseEnvironment collects the course's occluders and frees them.
 */
#include "game/types/size_t.h"
#include "game/Cull_SphereInFrustum.h"

#include "game/types/Vec.h"
#include "game/types/CameraFrustum.h"
#include "game/types/HSD_DObj.h"
#include "game/types/HSD_PObj.h"
#include "game/types/HSD_JObj.h"
#include "game/types/operator_new.h"
#include "game/JObjNav.h"
#include "game/types/mtx_fns.h"
#include "game/PathCursor.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/types/math_fns.h"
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

    Occluder(Vec *a, Vec *b, Vec *c, Vec *d);
    unsigned char SphereNotOccluded(Vec *v, float r);
};

extern "C" {
float (*g_cullViewMtx)[4];
CameraFrustum *g_cullFrustum;
Occluder *g_occluders;
Occluder *g_activeOccluders;
Vec g_cullViewCenter;

struct HSD_JObj;
struct HSD_PObj;
unsigned char DList_GetWorldQuad(HSD_JObj *jobj, HSD_PObj *pobj, Vec *corner0, Vec *corner1, Vec *corner2, Vec *corner3);
unsigned char Occluder_ProjectToView(OccluderShape *s);

}

/* Bounds vector of the occluder setup: an array-backed vec, so whole-vector
 * copies are word copies (lwz/stw) like the target. */
struct OccVec {
    float v[3];
    void OccVecMax(Vec *p);
    void OccVecMin(Vec *p);
};

inline void OccVec::OccVecMax(Vec *p) {
    if (p->x > v[0]) {
        v[0] = p->x;
    }
    if (p->y > v[1]) {
        v[1] = p->y;
    }
    if (p->z > v[2]) {
        v[2] = p->z;
    }
}

inline void OccVec::OccVecMin(Vec *p) {
    if (p->x < v[0]) {
        v[0] = p->x;
    }
    if (p->y < v[1]) {
        v[1] = p->y;
    }
    if (p->z < v[2]) {
        v[2] = p->z;
    }
}

/* Occluder from four corner points: stores the quad and a bounding sphere
 * (center of the AABB, radius to its max corner). */
Occluder::Occluder(Vec *a, Vec *b, Vec *c, Vec *d) {
    OccVec mx;
    OccVec mn;

    next = 0;
    activeNext = 0;
    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    radius = 0.0f;
    shape.pts[0] = *a;
    shape.pts[1] = *b;
    shape.pts[2] = *c;
    shape.pts[3] = *d;
    mx = *(const OccVec *)a;
    mn = mx;
    mx.OccVecMax(b);
    mn.OccVecMin(b);
    mx.OccVecMax(c);
    mn.OccVecMin(c);
    mx.OccVecMax(d);
    mn.OccVecMin(d);
    center.x = 0.5f * (mx.v[0] + mn.v[0]);
    center.y = 0.5f * (mx.v[1] + mn.v[1]);
    center.z = 0.5f * (mx.v[2] + mn.v[2]);
    PSVECSubtract((Vec *)&mx, &center, (Vec *)&mx);
    radius = PSVECMag((Vec *)&mx);
}

/* The plane through a, b, c: unit normal (b - a) x (c - a), and d so that
 * n . a + d = 0. */
inline void FrustumPlane::MakePlane(Vec *a, Vec *b, Vec *c) {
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
    x = n.x;
    y = n.y;
    z = n.z;
    d = -(n.x * a->x + n.y * a->y + n.z * a->z);
}

/* The view-space frustum of a camera with vertical field of view fovy
 * (radians): the clip distances and the four side planes through the eye. */
extern "C" void Frustum_Build(CameraFrustum *frustum, float fovy, float aspect, float znear, float zfar)
{
    Vec origin;
    Vec b;
    Vec c;
    if (frustum != 0) {
        frustum->nearZ = -znear;
        frustum->farZ = -zfar;
        float t = tanf(0.5f * fovy);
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
        frustum->right.MakePlane(&origin, &b, &c);
        b.x = -frustum->farZ * w;
        b.y = frustum->farZ * t;
        b.z = frustum->farZ;
        c.x = b.x;
        c.y = -b.y;
        c.z = b.z;
        frustum->left.MakePlane(&origin, &b, &c);
        b.x = -frustum->farZ * w;
        b.y = -frustum->farZ * t;
        b.z = frustum->farZ;
        c.x = -b.x;
        c.y = b.y;
        c.z = b.z;
        frustum->bottom.MakePlane(&origin, &b, &c);
        b.x = frustum->farZ * w;
        b.y = frustum->farZ * t;
        b.z = frustum->farZ;
        c.x = -b.x;
        c.y = b.y;
        c.z = b.z;
        frustum->top.MakePlane(&origin, &b, &c);
    }
}

#include "game/DObjNav.h"
#include "game/PObjNav.h"

/* Adds an occluder for every quad of the model tree under root (not
 * descending into instances) to g_occluders. */
extern "C" void Occluder_CollectFromJObj(HSD_JObj *root)
{
    Vec v[4];

    if (root) {
        HSD_JObj *jobj;
        int depth = 0;
        HSD_JObj *next;

        for (jobj = root; jobj; jobj = next) {
            for (HSD_DObj *dobj = HSD_JObjGetDObj(jobj); dobj; dobj = HSD_DObjGetNext(dobj)) {
                for (HSD_PObj *pobj = HSD_DObjGetPObj(dobj); pobj; pobj = HSD_PObjGetNext(pobj)) {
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
                continue;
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

extern "C" void Occluder_FreeAll()
{
    Occluder *p = g_occluders;
    while (p) {
        Occluder *next = p->next;
        if (p) {
            delete p;
        }
        p = next;
    }
    g_occluders = 0;
    g_activeOccluders = 0;
}

/* Moves an occluder quad into view space for this frame: its nearest z
 * (zmax) and five planes, its own and one through the eye and each edge,
 * oriented by the sign of its own plane's d. 1 when the corners had to be
 * taken in reverse order for that, else 0; Cull_BeginFrame uses only the
 * occluders that give 1. */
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
    s->planes[0].MakePlane(&v0, &v1, &v2);
    if (s->planes[0].d > 0.0f) {
        s->planes[1].MakePlane(&origin, &v0, &v1);
        s->planes[2].MakePlane(&origin, &v1, &v2);
        s->planes[3].MakePlane(&origin, &v2, &v3);
        s->planes[4].MakePlane(&origin, &v3, &v0);
        return 0;
    }
    s->planes[0].MakePlane(&v2, &v1, &v0);
    s->planes[1].MakePlane(&origin, &v1, &v0);
    s->planes[2].MakePlane(&origin, &v2, &v1);
    s->planes[3].MakePlane(&origin, &v3, &v2);
    s->planes[4].MakePlane(&origin, &v0, &v3);
    return 1;
}

/* Whether the sphere at p (world) of radius r touches the frustum: moves p
 * to view space in v one axis at a time (z, then x, then y), testing near and
 * far, then the side planes, then bottom and top. */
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

/* This frame's view matrix and frustum, and the list of occluders in view
 * that can hide something (g_activeOccluders). */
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

/* Whether the sphere at v (view space) is not wholly hidden behind this
 * occluder: 1 when it reaches nearer than the occluder's zmax or crosses any
 * of its five planes. */
inline unsigned char Occluder::SphereNotOccluded(Vec *v, float r) {
    if (shape.zmax < v->z + r) {
        return 1;
    }
    if (v->x * shape.planes[0].x + v->y * shape.planes[0].y + v->z * shape.planes[0].z +
            shape.planes[0].d >
        -r) {
        return 1;
    }
    if (v->x * shape.planes[1].x + v->y * shape.planes[1].y + v->z * shape.planes[1].z +
            shape.planes[1].d >
        -r) {
        return 1;
    }
    if (v->x * shape.planes[2].x + v->y * shape.planes[2].y + v->z * shape.planes[2].z +
            shape.planes[2].d >
        -r) {
        return 1;
    }
    if (v->x * shape.planes[3].x + v->y * shape.planes[3].y + v->z * shape.planes[3].z +
            shape.planes[3].d >
        -r) {
        return 1;
    }
    if (v->x * shape.planes[4].x + v->y * shape.planes[4].y + v->z * shape.planes[4].z +
            shape.planes[4].d >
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

extern "C" unsigned char Cull_SphereVisible(Vec *p, float r)
{
    if (!SphereInViewFrustumGlobal(p, r)) {
        return 0;
    }
    for (Occluder *o = g_activeOccluders; o != 0; o = o->activeNext) {
        if (!o->SphereNotOccluded(&g_cullViewCenter, r)) {
            return 0;
        }
    }
    return 1;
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
        if (!o->SphereNotOccluded(out, r)) {
            return 0;
        }
    }
    return 1;
}

extern "C" unsigned char Cull_SphereInFrustum(Vec *p, float r)
{
    return SphereInViewFrustumGlobal(p, r);
}
