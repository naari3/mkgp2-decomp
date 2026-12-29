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
#include "game/DObjNav.h"
#include "game/PObjNav.h"
struct OccluderShape {
    Vec pts[4];
    float zmax;
    FrustumPlane planes[5];

    unsigned char ProjectToView();
};
struct Occluder {
    Occluder *next;
    Occluder *activeNext;
    OccluderShape shape;
    Vec center;
    float radius;

    Occluder(Vec *a, Vec *b, Vec *c, Vec *d);
    unsigned char SphereNotOccluded(Vec *viewCenter, float radius);
};

extern "C" {
float (*g_cullViewMtx)[4];
CameraFrustum *g_cullFrustum;
Occluder *g_occluders;
Occluder *g_activeOccluders;
Vec g_cullViewCenter;

/* miyazakishare.cpp; no header declares it. */
unsigned char DList_GetWorldQuad(HSD_JObj *jobj, HSD_PObj *pobj, Vec *corner0, Vec *corner1, Vec *corner2, Vec *corner3);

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
    OccVec mx = *(const OccVec *)a;
    OccVec mn = mx;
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

static inline void MirrorY(Vec &mirrored, Vec &corner) {
    mirrored.x = corner.x;
    mirrored.y = -corner.y;
    mirrored.z = corner.z;
}

static inline void MirrorX(Vec &mirrored, Vec &corner) {
    mirrored.x = -corner.x;
    mirrored.y = corner.y;
    mirrored.z = corner.z;
}

/* The view-space frustum of a camera with vertical field of view fovy
 * (radians): the clip distances and the four side planes through the eye. */
void CameraFrustum::Build(float fovy, float aspect, float znear, float zfar) {
    Vec origin;
    Vec farCorner;
    Vec mirroredCorner;
    if (this != 0) {
        nearZ = -znear;
        farZ = -zfar;
        float tanHalfFovY = tanf(0.5f * fovy);
        float tanHalfFovX = tanHalfFovY * aspect;
        origin.x = 0.0f;
        origin.y = 0.0f;
        origin.z = 0.0f;
        farCorner.x = farZ * tanHalfFovX;
        farCorner.y = -farZ * tanHalfFovY;
        farCorner.z = farZ;
        MirrorY(mirroredCorner, farCorner);
        right.MakePlane(&origin, &farCorner, &mirroredCorner);
        farCorner.x = -farZ * tanHalfFovX;
        farCorner.y = farZ * tanHalfFovY;
        farCorner.z = farZ;
        MirrorY(mirroredCorner, farCorner);
        left.MakePlane(&origin, &farCorner, &mirroredCorner);
        farCorner.x = -farZ * tanHalfFovX;
        farCorner.y = -farZ * tanHalfFovY;
        farCorner.z = farZ;
        MirrorX(mirroredCorner, farCorner);
        bottom.MakePlane(&origin, &farCorner, &mirroredCorner);
        farCorner.x = farZ * tanHalfFovX;
        farCorner.y = farZ * tanHalfFovY;
        farCorner.z = farZ;
        MirrorX(mirroredCorner, farCorner);
        top.MakePlane(&origin, &farCorner, &mirroredCorner);
    }
}

/* Adds an occluder for every quad of the model tree under root (not
 * descending into instances) to g_occluders. */
extern "C" void Occluder_CollectFromJObj(HSD_JObj *root)
{
    Vec quad[4];

    if (root) {
        HSD_JObj *jobj;
        int depth = 0;
        HSD_JObj *next;

        for (jobj = root; jobj; jobj = next) {
            for (HSD_DObj *dobj = HSD_JObjGetDObj(jobj); dobj; dobj = HSD_DObjGetNext(dobj)) {
                for (HSD_PObj *pobj = HSD_DObjGetPObj(dobj); pobj; pobj = HSD_PObjGetNext(pobj)) {
                    if (DList_GetWorldQuad(jobj, pobj, &quad[0], &quad[1], &quad[2], &quad[3])) {
                        Occluder *o = new Occluder(&quad[0], &quad[1], &quad[2], &quad[3]);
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
unsigned char OccluderShape::ProjectToView() {
    Vec v0;
    Vec v1;
    Vec v2;
    Vec v3;
    if (g_cullViewMtx == 0 || this == 0) {
        return 0;
    }
    PSMTXMultVec(g_cullViewMtx, &pts[0], &v0);
    PSMTXMultVec(g_cullViewMtx, &pts[1], &v1);
    PSMTXMultVec(g_cullViewMtx, &pts[2], &v2);
    PSMTXMultVec(g_cullViewMtx, &pts[3], &v3);
    zmax = v0.z;
    if (v1.z > zmax) {
        zmax = v1.z;
    }
    if (v2.z > zmax) {
        zmax = v2.z;
    }
    if (v3.z > zmax) {
        zmax = v3.z;
    }
    Vec origin;
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    planes[0].MakePlane(&v0, &v1, &v2);
    if (planes[0].d > 0.0f) {
        planes[1].MakePlane(&origin, &v0, &v1);
        planes[2].MakePlane(&origin, &v1, &v2);
        planes[3].MakePlane(&origin, &v2, &v3);
        planes[4].MakePlane(&origin, &v3, &v0);
        return 0;
    }
    planes[0].MakePlane(&v2, &v1, &v0);
    planes[1].MakePlane(&origin, &v1, &v0);
    planes[2].MakePlane(&origin, &v2, &v1);
    planes[3].MakePlane(&origin, &v3, &v2);
    planes[4].MakePlane(&origin, &v0, &v3);
    return 1;
}

/* Whether the sphere at center (world) of the given radius touches the
 * frustum: moves center to view space in viewCenter one axis at a time
 * (z, then x, then y), testing near and far, then the side planes, then
 * bottom and top. */
static unsigned char SphereInViewFrustum(Vec *center, Vec *viewCenter, float radius) {
    viewCenter->z = g_cullViewMtx[2][0] * center->x + g_cullViewMtx[2][1] * center->y + g_cullViewMtx[2][2] * center->z +
           g_cullViewMtx[2][3];
    if (viewCenter->z - radius > g_cullFrustum->nearZ) {
        return 0;
    }
    if (viewCenter->z + radius < g_cullFrustum->farZ) {
        return 0;
    }
    viewCenter->x = g_cullViewMtx[0][0] * center->x + g_cullViewMtx[0][1] * center->y + g_cullViewMtx[0][2] * center->z +
           g_cullViewMtx[0][3];
    if (viewCenter->x * g_cullFrustum->right.x + viewCenter->z * g_cullFrustum->right.z > radius) {
        return 0;
    }
    if (viewCenter->x * g_cullFrustum->left.x + viewCenter->z * g_cullFrustum->left.z > radius) {
        return 0;
    }
    viewCenter->y = g_cullViewMtx[1][0] * center->x + g_cullViewMtx[1][1] * center->y + g_cullViewMtx[1][2] * center->z +
           g_cullViewMtx[1][3];
    if (viewCenter->y * g_cullFrustum->bottom.y + viewCenter->z * g_cullFrustum->bottom.z > radius) {
        return 0;
    }
    if (viewCenter->y * g_cullFrustum->top.y + viewCenter->z * g_cullFrustum->top.z > radius) {
        return 0;
    }
    return 1;
}

/* This frame's view matrix and frustum, and the list of occluders in view
 * that can hide something (g_activeOccluders). */
extern "C" void Cull_BeginFrame(float (*viewMtx)[4], CameraFrustum *frustum)
{
    Occluder *o;
    g_cullViewMtx = viewMtx;
    g_cullFrustum = frustum;
    g_activeOccluders = 0;
    Occluder *tail = 0;
    for (o = g_occluders; o != 0; o = o->next) {
        Vec viewCenter;
        if (SphereInViewFrustum(&o->center, &viewCenter, o->radius) && o->shape.ProjectToView()) {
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
inline unsigned char Occluder::SphereNotOccluded(Vec *viewCenter, float radius) {
    if (shape.zmax < viewCenter->z + radius) {
        return 1;
    }
    if (viewCenter->x * shape.planes[0].x + viewCenter->y * shape.planes[0].y + viewCenter->z * shape.planes[0].z +
            shape.planes[0].d >
        -radius) {
        return 1;
    }
    if (viewCenter->x * shape.planes[1].x + viewCenter->y * shape.planes[1].y + viewCenter->z * shape.planes[1].z +
            shape.planes[1].d >
        -radius) {
        return 1;
    }
    if (viewCenter->x * shape.planes[2].x + viewCenter->y * shape.planes[2].y + viewCenter->z * shape.planes[2].z +
            shape.planes[2].d >
        -radius) {
        return 1;
    }
    if (viewCenter->x * shape.planes[3].x + viewCenter->y * shape.planes[3].y + viewCenter->z * shape.planes[3].z +
            shape.planes[3].d >
        -radius) {
        return 1;
    }
    if (viewCenter->x * shape.planes[4].x + viewCenter->y * shape.planes[4].y + viewCenter->z * shape.planes[4].z +
            shape.planes[4].d >
        -radius) {
        return 1;
    }
    return 0;
}

/* Same frustum test as SphereInViewFrustum, writing the view-space centre to
 * g_cullViewCenter. */
static unsigned char SphereInViewFrustumGlobal(Vec *center, float radius) {
    g_cullViewCenter.z = g_cullViewMtx[2][0] * center->x + g_cullViewMtx[2][1] * center->y +
                         g_cullViewMtx[2][2] * center->z + g_cullViewMtx[2][3];
    if (g_cullViewCenter.z - radius > g_cullFrustum->nearZ) {
        return 0;
    }
    if (g_cullViewCenter.z + radius < g_cullFrustum->farZ) {
        return 0;
    }
    float x = g_cullViewMtx[0][0] * center->x + g_cullViewMtx[0][1] * center->y + g_cullViewMtx[0][2] * center->z +
              g_cullViewMtx[0][3];
    g_cullViewCenter.x = x;
    if (x * g_cullFrustum->right.x + g_cullViewCenter.z * g_cullFrustum->right.z > radius) {
        return 0;
    }
    if (x * g_cullFrustum->left.x + g_cullViewCenter.z * g_cullFrustum->left.z > radius) {
        return 0;
    }
    g_cullViewCenter.y = g_cullViewMtx[1][0] * center->x + g_cullViewMtx[1][1] * center->y +
                         g_cullViewMtx[1][2] * center->z + g_cullViewMtx[1][3];
    if (g_cullViewCenter.y * g_cullFrustum->bottom.y + g_cullViewCenter.z * g_cullFrustum->bottom.z > radius) {
        return 0;
    }
    if (g_cullViewCenter.y * g_cullFrustum->top.y + g_cullViewCenter.z * g_cullFrustum->top.z > radius) {
        return 0;
    }
    return 1;
}

/* Inside the frustum and behind no active occluder; the occluders test
 * the view-space centre SphereInViewFrustumGlobal leaves in
 * g_cullViewCenter. */
extern "C" unsigned char Cull_SphereVisible(Vec *center, float radius)
{
    if (!SphereInViewFrustumGlobal(center, radius)) {
        return 0;
    }
    for (Occluder *o = g_activeOccluders; o != 0; o = o->activeNext) {
        if (!o->SphereNotOccluded(&g_cullViewCenter, radius)) {
            return 0;
        }
    }
    return 1;
}

/* 1 when the sphere (center, radius) touches the view frustum and no active
 * occluder hides it; out (g_cullViewCenter when 0) gets its view-space
 * centre. */
extern "C" unsigned char Cull_SphereVisibleEx(Vec *center, Vec *out, float radius)
{
    if (out == 0) {
        out = &g_cullViewCenter;
    }
    if (!SphereInViewFrustum(center, out, radius)) {
        return 0;
    }
    for (Occluder *o = g_activeOccluders; o != 0; o = o->activeNext) {
        if (!o->SphereNotOccluded(out, radius)) {
            return 0;
        }
    }
    return 1;
}

extern "C" unsigned char Cull_SphereInFrustum(Vec *p, float r)
{
    return SphereInViewFrustumGlobal(p, r);
}
