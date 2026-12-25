/*
 * 0x8007B798..0x8007CC9C: clPlaneHitManager, the singleton that holds the
 * special collision faces of a course (one SpecialFaceNative per face, in a
 * vector of pointers) and casts rays against them.
 *
 * One TU (was SpecialFaceMesh_Dtor.cpp, SpecialFaceMesh_Ctor.cpp,
 * SpecialFace_Init.cpp, SpecialFace_BuildPlaneAndEdges.cpp,
 * SpecialFaceMesh_Raycast.cpp and the autodata they read), compiled with
 * -inline deferred: the definitions are in reverse address order. It owns
 * .rodata 0x80311BA8..0x80311C50, .data 0x803FE0A0..0x803FE0C8 and .sdata
 * 0x806CEF88..0x806CEF98; the compiler emits the class names, RTTI, base
 * list and both vtables. Under -sym on the header functions (Vec3c(),
 * the vector's destructor, insert and reserve, ~teSingleton) follow the
 * file's .text; the constructor
 * leaves its inline callees and cleanup destructors pending, and they are
 * flushed in reverse order of reference (docs/notes/rtti_classes.md).
 */
#include "game/types/size_t.h"
#include "game/MathInline.h"
#include "game/types/SpecialFaceSource.h"
/* This unit holds the linked copy of Vec3c's empty constructor (0x8007C5DC):
 * under -sym on it and the vector's destructor follow the unit's own
 * functions, ahead of <vector>'s insert and reserve. */
#include "game/types/Vec3c.h"
struct FaceRayBounds;
struct FaceRaySegment;
struct SpecialFaceNative {
    SpecialFaceSource source;
    Vec3c normal;
    float distance;
    Vec3c edges[4];
    float minX, maxX, minZ, maxZ;
    SpecialFaceNative(const SpecialFaceSource *);
    unsigned char RaycastSegment(const FaceRayBounds *, const FaceRaySegment *, Vec3f *, Vec3f *);
};
extern "C" void SpecialFace_BuildPlaneAndEdges(SpecialFaceNative *, const SpecialFaceSource *);
#include <vector>
#include "game/singleton.h"

void operator delete(void *) throw();


#include "game/types/clPlaneHitManager.h"
/* The instance pointer (g_specialFaceMesh) is in this unit's .sbss. */
template <> clPlaneHitManager *teSingleton<clPlaneHitManager>::ms_instance;

struct FaceRaySegment {
    Vec3c endpoints[2];
    Vec3f delta;
    FaceRaySegment() {}
    ~FaceRaySegment();
};
struct FaceRayBounds { float minZ, maxZ, minX, maxX; };


extern "C" void clPlaneHitManager_Create(FaceSourceGroup *src, int extra) {
    clPlaneHitManager *mesh = SINGLETON_INSTANCE(teSingleton<clPlaneHitManager>::ms_instance);
    if (!mesh) new clPlaneHitManager(src, extra);
}

extern "C" unsigned char clPlaneHitManager_AddFace(clPlaneHitManager *self, const SpecialFaceSource *src) {
    SpecialFaceNative *face = new SpecialFaceNative(src);
    self->faces.push_back(face);
    return 1;
}

/* The C entry to Raycast for units that cannot see the class (its vector
 * needs the MSL C++ headers): CarBodyDamage.cpp and Terrain.c. */
extern "C" unsigned char clPlaneHitManager_RaycastThunk(clPlaneHitManager *self,
        const Vec3f *from, const Vec3f *to, Vec3f *out, Vec3f *normal) {
    return self->Raycast(from, to, out, normal);
}

FaceRaySegment::~FaceRaySegment() {}

static inline void NormalizeFaceVector(Vec3c &v) {
    float yy = v.y * v.y;
    float xx = v.x * v.x;
    float zz = v.z * v.z;
    float xy = xx + yy;
    float length = MathInline_sqrtf(zz + xy);
    if (length <= 0.0f) {
        v.x = v.y = v.z = 0.0f;
    } else {
        float inv = 1.0f / length;
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
    }
}

static inline void CrossRayEdge(Vec3c &cross, const Vec3c &edge,
                                float dx, float dy, float dz) {
    float edgeZ = edge.z, edgeY = edge.y;
    cross.x = edge.x;
    cross.y = edgeY;
    cross.z = edgeZ;
    float x = dy * cross.z - dz * cross.y;
    float y = dz * cross.x - dx * cross.z;
    float z = dx * cross.y - dy * cross.x;
    cross.x = x;
    cross.y = y;
    cross.z = z;
}

unsigned char SpecialFaceNative::RaycastSegment(
        const FaceRayBounds *bounds, const FaceRaySegment *ray, Vec3f *out, Vec3f *normal) {
    if (bounds->minZ > this->maxZ) return 0;
    if (bounds->maxZ < this->minZ) return 0;
    if (bounds->maxX < this->minX) return 0;
    if (bounds->minX > this->maxX) return 0;
    float normalX = this->normal.x, normalY = this->normal.y, normalZ = this->normal.z;
    if (normalX * ray->delta.x + normalY * ray->delta.y + normalZ * ray->delta.z > 0.0f) return 0;
    float startY = ray->endpoints[0].y, startZ = ray->endpoints[0].z;
    Vec3c a;
    a.x = ray->endpoints[0].x;
    a.y = startY;
    a.z = startZ;
    a.x -= this->source.vertices[0].x;
    a.y -= this->source.vertices[0].y;
    a.z -= this->source.vertices[0].z;
    float endY = ray->endpoints[1].y, endZ = ray->endpoints[1].z;
    Vec3c b;
    b.x = ray->endpoints[1].x;
    b.y = endY;
    b.z = endZ;

    b.x -= this->source.vertices[0].x;
    b.y -= this->source.vertices[0].y;
    b.z -= this->source.vertices[0].z;
    float ax = a.x * normalX, ay = a.y * normalY, az = a.z * normalZ;
    float bx = b.x * normalX, by = b.y * normalY, bz = b.z * normalZ;
    float da = az + (ax + ay), db = bz + (bx + by);
    if (da > 0.0f && db > 0.0f) return 0;
    if (da < 0.0f && db < 0.0f) return 0;
    const Vec3f *vertex;
    int count = this->source.count;
    vertex = this->source.vertices + count;
    while (--vertex, count-- > 0) {
        float originY, originZ, dirX, dirZ, dirY;
        dirZ = ray->delta.z;
        dirX = ray->delta.x;
        dirY = ray->delta.y;
        originZ = ray->endpoints[0].z;
        originY = ray->endpoints[0].y;
        const Vec3c *edge = (const Vec3c *)((const char *)vertex + sizeof(SpecialFaceSource) + sizeof(Vec3c) + sizeof(float));
        Vec3c cross;
        CrossRayEdge(cross, *edge, dirX, dirY, dirZ);
        Vec3c relative;
        relative.x = ray->endpoints[0].x;
        relative.y = originY;
        relative.z = originZ;
        relative.x -= vertex->x;
        relative.y -= vertex->y;
        relative.z -= vertex->z;
        float x = cross.x * relative.x, y = cross.y * relative.y, z = cross.z * relative.z;
        if (z + (x + y) > 0.0f) return 0;
    }

    float ny, nx, nz;
    float dy, dx, dz;
    const Vec3c &planeNormal = this->normal;
    const Vec3f &direction = ray->delta;
    nx = planeNormal.x;
    ny = planeNormal.y;
    nz = planeNormal.z;
    dx = direction.x;
    dy = direction.y;
    dz = direction.z;
    float xx = nx * dx, yy = ny * dy, zz = nz * dz;
    float denom = zz + (xx + yy);
    float offsetY, offsetZ, offsetX, reciprocal;
    reciprocal = denom;
    if (denom != 0.0f) reciprocal = 1.0f / denom;
    Vec3f origin;
    origin.x = ray->endpoints[0].x;
    origin.y = ray->endpoints[0].y;
    origin.z = ray->endpoints[0].z;
    float planeX = nx * origin.x;
    float planeY = ny * origin.y;
    float planeZ = nz * origin.z;
    reciprocal *= -(planeZ + (planeX + planeY) - this->distance);
    Vec3c offset;
    offsetY = ray->delta.y;
    offsetX = ray->delta.x;
    offsetZ = ray->delta.z;
    offset.x = offsetX;
    offset.y = offsetY;
    offset.z = offsetZ;
    offset.x *= reciprocal;
    offset.y *= reciprocal;
    offset.z *= reciprocal;
    out->x = origin.x + offset.x;
    out->y = origin.y + offset.y;
    out->z = origin.z + offset.z;
    NormalizeFaceVector(offset);
    offset.x *= (-2.0f);
    offset.y *= (-2.0f);
    offset.z *= (-2.0f);
    out->x += offset.x;
    out->y += offset.y;
    out->z += offset.z;
    normal->x = -this->normal.x;
    normal->y = -this->normal.y;
    normal->z = -this->normal.z;
    return 1;
}

unsigned char clPlaneHitManager::Raycast(
        const Vec3f *from, const Vec3f *to, Vec3f *out, Vec3f *normal) {
    FaceRaySegment ray;
    float endY, endX, startZ, startY, startX, endZ;
    float directionStartZ, directionStartY, directionStartX;
    /* fakematch: preserve MWCC's separate reads for the stored start and ray direction.
     * natural: copy the endpoints and subtract the two input vectors.
     * The target reads `to` once and every component of `from` twice,
     * and it keeps the dead `delta = to` stores: under GC/2.6 that is a
     * const `to`, a non-const `from` and stores made through a pointer
     * in between. Tried 12-23, sizes for 396: plain member-wise code with
     * any mix of const, 384 (one read of `from`); the subtraction in an
     * inline writing through a pointer, with exactly one of the inputs
     * const, 396 but in another order (37 words); the same with the
     * difference computed first into a temporary, 400; a helper filling
     * the whole segment through a pointer, 384. 12-24 (lane 2): pointer
     * locals (`Vec3f *d = &ray.delta`, `Vec3c *e = ray.endpoints`), the
     * endpoints by Vec3c::Set or member-wise and `ray.delta = *to` first:
     * 384 each (one read of `from`); assigning `*from` to a Vec3c builds a
     * temporary, 456. 12-25 (lane 2, the fable thread's const forms):
     * plain `const Vec3f &` for both references 49 lines, `const Vec3f
     * *const` locals bound to them 33, only `to` non-volatile 8. With
     * tools/helpers/formclimb.py (648 forms: the segment filled in place, by a
     * free or a reference inline, inputs as pointers, const pointers or
     * references, endpoints member-wise / Set / copied, delta copied then
     * subtracted or subtracted, either first) the best is 38 lines.
     * 12-25 (fable thread): 20 lines, all of them register numbers, the
     * instructions and their order being right. No volatile anywhere:
     * `to` const and `from` not; e = to->x, z, y and s = from->y, x, z into
     * float locals; delta = e, endpoints[0] = s, endpoints[1] = e
     * member-wise; `delta -= from` in an inline that writes through a
     * pointer; both bounds by one inline `Sort2(first, min, max)`. Left over:
     * from->x / from->y trade f6 and f7, and the X sort's first / min trade
     * f2 and f0. About 5500 forms around it (orders of the twelve floats,
     * 16 ways to sort, 4 ways to fill the bounds) do not get below that. */
    const volatile Vec3f &sampledEnd = *to;
    const volatile Vec3f &sampledStart = *from;
    endZ = to->z;
    endX = sampledEnd.x;
    endY = sampledEnd.y;
    startZ = sampledStart.z;
    directionStartX = sampledStart.x;
    directionStartY = sampledStart.y;
    directionStartZ = from->z;
    volatile float &initialDeltaX = ray.delta.x;
    initialDeltaX = endX;
    startX = from->x;
    ray.delta.y = endY;
    startY = from->y;
    ray.delta.z = endZ;
    ray.endpoints[0].x = startX;
    ray.endpoints[0].y = startY;
    ray.endpoints[0].z = startZ;
    ray.endpoints[1].x = endX;
    ray.endpoints[1].y = endY;
    ray.endpoints[1].z = endZ;
    ray.delta.x = endX - directionStartX;
    ray.delta.y = endY - directionStartY;
    ray.delta.z = endZ - directionStartZ;

    float minX, minZ, firstX;
    float maxZ = endZ;
    if (startZ < maxZ) minZ = startZ;
    else {
        minZ = maxZ;
        maxZ = startZ;
    }
    /* fakematch: the X bound uses a separate temporary across the comparison.
     * natural: read the first endpoint's X coordinate directly.
     * 12-24 (lane 3): without the cast the bounds' scratch FPRs are
     * renumbered (f1/f2/f0 for f2/f0/f1, 86 lines); declaring firstX at any
     * of six places in the float lists gives the same 86.
     * 12-25 (lane 2): with minX, minZ, firstX declared in the leading block
     * the natural read is 18 lines, and a hill climb over the order of the
     * twelve floats gets 12 (minZ before minX): firstX and minX still trade
     * f2 and f0. Reading endpoints[0].x twice, comparing against endX /
     * startX, or setting maxX in both branches: 12 to 22. */
    firstX = (double)ray.endpoints[0].x;
    float maxX = ray.endpoints[1].x;
    if (firstX < maxX) minX = firstX;
    else {
        minX = maxX;
        maxX = firstX;
    }

    FaceRayBounds bounds;
    bounds.minZ = minZ;
    bounds.maxZ = maxZ;
    bounds.minX = minX;
    bounds.maxX = maxX;
    SpecialFaceNative **p = this->faces.begin();
    int count = this->faces.size();
    while (count-- > 0) {
        if (*p && (*p)->RaycastSegment(&bounds, &ray, out, normal) == 1) return 1;
        ++p;
    }
    return 0;
}

static inline void SetVector(Vec3c *v, float x, float y, float z) {
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void CrossVector(Vec3c *out, const Vec3c *a, const Vec3c *b) {
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}
static inline void Normalize(Vec3c *v) {
    float yy = v->y * v->y;
    float xx = v->x * v->x;
    float zz = v->z * v->z;
    float xy = xx + yy;
    float len = MathInline_sqrtf(zz + xy);
    if (len <= 0.0f) { v->x = v->y = v->z = 0.0f; }
    else {
        float inv = 1.0f / len;
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}
extern "C" inline void SpecialFace_BuildPlaneAndEdges(SpecialFaceNative *self, const SpecialFaceSource *src) {
    Vec3c a, b;
    SetVector(&a,
        src->vertices[1].x - src->vertices[0].x,
        src->vertices[1].y - src->vertices[0].y,
        src->vertices[1].z - src->vertices[0].z);
    Normalize(&a);
    SetVector(&b,
        src->vertices[2].x - src->vertices[0].x,
        src->vertices[2].y - src->vertices[0].y,
        src->vertices[2].z - src->vertices[0].z);
    Normalize(&b);
    CrossVector(&b, &a, &b);
    self->normal.x = b.x;
    self->normal.y = b.y;
    self->normal.z = b.z;
    self->distance = b.x * src->vertices[0].x + b.y * src->vertices[0].y + b.z * src->vertices[0].z;
    for (int i = 0; i < src->count; i++) {
        int next = (i + 1) % src->count;
        SetVector(&self->edges[i],
            src->vertices[next].x - src->vertices[i].x,
            src->vertices[next].y - src->vertices[i].y,
            src->vertices[next].z - src->vertices[i].z);
    }
}

inline SpecialFaceNative::SpecialFaceNative(const SpecialFaceSource *src) {
    source = *src;
    SpecialFace_BuildPlaneAndEdges(this, &source);
    minX = source.vertices[0].x;
    for (int i = 1; i < source.count; i++)
        if (minX > source.vertices[i].x) minX = source.vertices[i].x;
    maxX = source.vertices[0].x;
    for (int i = 1; i < source.count; i++)
        if (maxX < source.vertices[i].x) maxX = source.vertices[i].x;
    minZ = source.vertices[0].z;
    for (int i = 1; i < source.count; i++)
        if (minZ > source.vertices[i].z) minZ = source.vertices[i].z;
    maxZ = source.vertices[0].z;
    for (int i = 1; i < source.count; i++)
        if (maxZ < source.vertices[i].z) maxZ = source.vertices[i].z;
}

clPlaneHitManager::clPlaneHitManager(const FaceSourceGroup *src, int extra) {
    faces.reserve(src->count + extra);
    int count;
    const unsigned char *data;
    int offset;
    int i;
    data = (const unsigned char *)src->data;
    i = 0;
    count = src->count;
    offset = 0;
    for (; i < count; offset += sizeof(SpecialFaceSource), i++) {
        SpecialFaceNative *face = new SpecialFaceNative((const SpecialFaceSource *)(data + offset));
        faces.push_back(face);
    }
}

/* The counter is a plain int compared with size(). */
clPlaneHitManager::~clPlaneHitManager() {
    for (int i = 0; i < faces.size(); i++) {
        delete faces[i];
    }
}
