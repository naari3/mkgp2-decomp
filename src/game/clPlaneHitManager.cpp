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
 * list and both vtables.
 */
#include "game/types/size_t.h"
#include "game/MathInline.h"
struct SpecialFaceSource {
    Vec3f vertices[4];
    int count;
};
struct SpecialFaceVec {
    float x, y, z;
    SpecialFaceVec();
    ~SpecialFaceVec() {}
};
struct SpecialFaceNative {
    SpecialFaceSource source;
    SpecialFaceVec normal;
    float distance;
    SpecialFaceVec edges[4];
    float minX, maxX, minZ, maxZ;
    SpecialFaceNative(const SpecialFaceSource *);
};
extern "C" void SpecialFace_BuildPlaneAndEdges(SpecialFaceNative *, const SpecialFaceSource *);
#include "game/WarpZoneInsertPrivate.h"
#include "game/singleton.h"

void *operator new(size_t);
void operator delete(void *) throw();

extern "C" {
extern const float lbl_806D2F78;
extern const float lbl_806D2F7C;
void PtrVec_Reserve(void *, unsigned int);
void PtrVec_InsertFill(void *, SpecialFaceNative **, unsigned int, SpecialFaceNative **);
}

struct FacePtrStorage {
    unsigned int capacity, count;
    SpecialFaceNative **data;
    FacePtrStorage() : capacity(0), count(0), data(0) {}
    ~FacePtrStorage() { if (data) operator delete(data); }
};
struct FacePtrMid : FacePtrStorage { ~FacePtrMid() {} };
struct FacePtrVec : FacePtrMid { ~FacePtrVec(); };

class clPlaneHitManager;
extern "C" clPlaneHitManager *lbl_806D1138;

template <class T> struct teSingleton {
    teSingleton() { lbl_806D1138 = (T *)this; }
    virtual ~teSingleton();
};

struct FaceSourceGroup { SpecialFaceSource *data; int count; };

/* fakematch (deferred codegen order): the natural code is the inline
 * `virtual ~teSingleton() {}` in the template; the specialization is an
 * ordinary function, which deferred mode emits last, where the original has
 * it (docs/notes/rtti_classes.md). */
template <> teSingleton<clPlaneHitManager>::~teSingleton() {}

class clPlaneHitManager : public teSingleton<clPlaneHitManager> {
public:
    FacePtrVec faces;
    clPlaneHitManager(FaceSourceGroup *, int);
    virtual ~clPlaneHitManager();
};

struct FaceRaySegment {
    SpecialFaceVec endpoints[2];
    Vec3f delta;
    FaceRaySegment() {}
    ~FaceRaySegment();
};
struct FaceRayBounds { float minZ, maxZ, minX, maxX; };
extern "C" {
unsigned char SpecialFace_RaycastSegment(SpecialFaceNative *, const FaceRayBounds *,
                                       const FaceRaySegment *, Vec3f *, Vec3f *);
unsigned char SpecialFaceMesh_Raycast(clPlaneHitManager *, const Vec3f *,
                                    const Vec3f *, Vec3f *, Vec3f *);
}

static inline void FaceCopyBackward(SpecialFaceNative **first,
        SpecialFaceNative **last, SpecialFaceNative **result) {
    while (last > first) *--result = *--last;
}

static inline SpecialFaceNative **FaceCopyForward(SpecialFaceNative **first, SpecialFaceNative **last, SpecialFaceNative **result) {
    while (first < last) *result++ = *first++;
    return result;
}

#pragma dont_inline on
extern "C" void PtrVec_Reserve(void *storage, unsigned int capacity) {
    FacePtrStorage *s = (FacePtrStorage *)storage;
    if (capacity > s->capacity) {
        if (capacity > 0x3fffffff) throw std::length_error("vector::reserve length error");
        SpecialFaceNative **old = s->data;
        s->data = (SpecialFaceNative **)Alloc(capacity * 4);
        if (old) {
            SpecialFaceNative **end = old + s->count, **p = old, **out = s->data;
            while (p < end) *out++ = *p++;
            operator delete(old);
        }
        s->capacity = capacity;
    }
}

extern "C" void PtrVec_InsertFill(void *storage, SpecialFaceNative **position,
        unsigned int n, SpecialFaceNative **value) {
    FacePtrStorage *s = (FacePtrStorage *)storage;
    if (n != 0) {
        if (n > 0x3fffffff || s->count > 0x3fffffff - n) throw std::length_error("vector::insert length error");
        SpecialFaceNative **old;
        unsigned int size = s->count + n;
        if (size <= s->capacity) {
            SpecialFaceNative **source = value;
            unsigned int tail = (s->data + s->count) - position;
            SpecialFaceNative **end = s->data + s->count;
            if (end - (tail - n) <= value && value < end) source += n;
            if (tail != 0) {
                FaceCopyBackward(position, end, end + n);
            }
            SpecialFaceNative **out = position;
            for (unsigned int i = n; i; --i) *out++ = *source;
            s->count += n;
        } else {
            old = s->data;
            int offset = position - old;
            unsigned int capacity = s->capacity ? s->capacity : 1;
            while (size > capacity) {
                if (capacity < 0x1fffffff) capacity *= 2;
                else capacity = 0x3fffffff;
            }
            s->data = (SpecialFaceNative **)Alloc(capacity * 4);
            SpecialFaceNative **out = s->data + offset;
            for (unsigned int i = n; i; --i) *out++ = *value;
            if (old) {
                FaceCopyForward(old, old + offset, s->data);
                SpecialFaceNative **end = old + s->count;
                SpecialFaceNative **result = s->data + offset + n;
                FaceCopyForward(old + offset, end, result);
                operator delete(old);
            }
            s->count = size;
            s->capacity = capacity;
        }
    }
}

#pragma dont_inline reset

FacePtrVec::~FacePtrVec() {}

SpecialFaceVec::SpecialFaceVec() {}

extern "C" void FUN_8007c56c(FaceSourceGroup *src, int extra) {
    clPlaneHitManager *mesh = SINGLETON_INSTANCE(lbl_806D1138);
    if (!mesh) new clPlaneHitManager(src, extra);
}

extern "C" unsigned char SpecialFaceMesh_AddFace(clPlaneHitManager *self, const SpecialFaceSource *src) {
    SpecialFaceNative *face = new SpecialFaceNative(src);
    PtrVec_InsertFill(&self->faces, self->faces.data + self->faces.count, 1, &face);
    return 1;
}

#pragma dont_inline on
extern "C" unsigned char SpecialFaceMesh_RaycastThunk(clPlaneHitManager *self,
        const Vec3f *from, const Vec3f *to, Vec3f *out, Vec3f *normal) {
    return SpecialFaceMesh_Raycast(self, from, to, out, normal);
}
#pragma dont_inline reset

FaceRaySegment::~FaceRaySegment() {}

static inline void NormalizeFaceVector(SpecialFaceVec &v) {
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

static inline void CrossRayEdge(SpecialFaceVec &cross, const SpecialFaceVec &edge,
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

extern "C" unsigned char SpecialFace_RaycastSegment(SpecialFaceNative *self,
        const FaceRayBounds *bounds, const FaceRaySegment *ray, Vec3f *out, Vec3f *normal) {
    if (bounds->minZ > self->maxZ) return 0;
    if (bounds->maxZ < self->minZ) return 0;
    if (bounds->maxX < self->minX) return 0;
    if (bounds->minX > self->maxX) return 0;
    float normalX = self->normal.x, normalY = self->normal.y, normalZ = self->normal.z;
    if (normalX * ray->delta.x + normalY * ray->delta.y + normalZ * ray->delta.z > 0.0f) return 0;
    float startY = ray->endpoints[0].y, startZ = ray->endpoints[0].z;
    SpecialFaceVec a;
    a.x = ray->endpoints[0].x;
    a.y = startY;
    a.z = startZ;
    a.x -= self->source.vertices[0].x;
    a.y -= self->source.vertices[0].y;
    a.z -= self->source.vertices[0].z;
    float endY = ray->endpoints[1].y, endZ = ray->endpoints[1].z;
    SpecialFaceVec b;
    b.x = ray->endpoints[1].x;
    b.y = endY;
    b.z = endZ;

    b.x -= self->source.vertices[0].x;
    b.y -= self->source.vertices[0].y;
    b.z -= self->source.vertices[0].z;
    float ax = a.x * normalX, ay = a.y * normalY, az = a.z * normalZ;
    float bx = b.x * normalX, by = b.y * normalY, bz = b.z * normalZ;
    float da = az + (ax + ay), db = bz + (bx + by);
    if (da > 0.0f && db > 0.0f) return 0;
    if (da < 0.0f && db < 0.0f) return 0;
    const Vec3f *vertex;
    int count = self->source.count;
    vertex = self->source.vertices + count;
    while (--vertex, count-- > 0) {
        float originY, originZ, dirX, dirZ, dirY;
        dirZ = ray->delta.z;
        dirX = ray->delta.x;
        dirY = ray->delta.y;
        originZ = ray->endpoints[0].z;
        originY = ray->endpoints[0].y;
        const SpecialFaceVec *edge = (const SpecialFaceVec *)((const char *)vertex + sizeof(SpecialFaceSource) + sizeof(SpecialFaceVec) + sizeof(float));
        SpecialFaceVec cross;
        CrossRayEdge(cross, *edge, dirX, dirY, dirZ);
        SpecialFaceVec relative;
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
    /* fakematch: the plane dot samples each direction component separately
     * from the displacement below, interleaved with the normal reads.
     * natural: dot the normal with ray->delta using ordinary float loads. */
    const volatile SpecialFaceVec &planeNormal = self->normal;
    const volatile Vec3f &direction = ray->delta;
    nx = planeNormal.x;
    dx = direction.x;
    ny = planeNormal.y;
    dy = direction.y;
    nz = self->normal.z;
    dz = direction.z;
    float xx = nx * dx, yy = ny * dy, zz = nz * dz;
    float denom = zz + (xx + yy);
    float offsetY, offsetZ, offsetX, reciprocal;
    reciprocal = denom;
    if (denom != 0.0f) reciprocal = lbl_806D2F78 / denom;
    Vec3f origin;
    origin.x = ray->endpoints[0].x;
    origin.y = ray->endpoints[0].y;
    origin.z = ray->endpoints[0].z;
    float planeX = nx * origin.x;
    float planeY = ny * origin.y;
    float planeZ = nz * origin.z;
    reciprocal *= -(planeZ + (planeX + planeY) - self->distance);
    SpecialFaceVec offset;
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
    offset.x *= lbl_806D2F7C;
    offset.y *= lbl_806D2F7C;
    offset.z *= lbl_806D2F7C;
    out->x += offset.x;
    out->y += offset.y;
    out->z += offset.z;
    normal->x = -self->normal.x;
    normal->y = -self->normal.y;
    normal->z = -self->normal.z;
    return 1;
}

extern "C" unsigned char SpecialFaceMesh_Raycast(clPlaneHitManager *self,
        const Vec3f *from, const Vec3f *to, Vec3f *out, Vec3f *normal) {
    FaceRaySegment ray;
    float endY, endX, startZ, startY, startX, endZ;
    float directionStartZ, directionStartY, directionStartX;
    /* fakematch: preserve MWCC's separate reads for the stored start and ray direction.
     * natural: copy the endpoints and subtract the two input vectors. */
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
     * natural: read the first endpoint's X coordinate directly. */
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
    SpecialFaceNative **p = self->faces.data;
    int count = self->faces.count;
    while (count-- > 0) {
        if (*p && SpecialFace_RaycastSegment(*p, &bounds, &ray, out, normal) == 1) return 1;
        ++p;
    }
    return 0;
}

static inline void SetVector(SpecialFaceVec *v, float x, float y, float z) {
    v->x = x; v->y = y; v->z = z;
}
static inline void CrossVector(SpecialFaceVec *out, const SpecialFaceVec *a, const SpecialFaceVec *b) {
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;
    out->x = x; out->y = y; out->z = z;
}
static inline void Normalize(SpecialFaceVec *v) {
    float yy = v->y * v->y;
    float xx = v->x * v->x;
    float zz = v->z * v->z;
    float xy = xx + yy;
    float len = MathInline_sqrtf(zz + xy);
    if (len <= 0.0f) { v->x = v->y = v->z = 0.0f; }
    else {
        float inv = 1.0f / len;
        v->x *= inv; v->y *= inv; v->z *= inv;
    }
}
extern "C" void SpecialFace_BuildPlaneAndEdges(SpecialFaceNative *self, const SpecialFaceSource *src) {
    SpecialFaceVec a, b;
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
    self->normal.x = b.x; self->normal.y = b.y; self->normal.z = b.z;
    self->distance = b.x * src->vertices[0].x + b.y * src->vertices[0].y + b.z * src->vertices[0].z;
    for (int i = 0; i < src->count; i++) {
        int next = (i + 1) % src->count;
        SetVector(&self->edges[i],
            src->vertices[next].x - src->vertices[i].x,
            src->vertices[next].y - src->vertices[i].y,
            src->vertices[next].z - src->vertices[i].z);
    }
}

SpecialFaceNative::SpecialFaceNative(const SpecialFaceSource *src) {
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

#pragma dont_inline on
clPlaneHitManager::clPlaneHitManager(FaceSourceGroup *__restrict src, int extra) {
    PtrVec_Reserve(&faces, src->count + extra);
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
        PtrVec_InsertFill(&faces, faces.data + faces.count, 1, &face);
    }
}

#pragma dont_inline reset

/* opt_strength_reduction off: the target's byte offset into faces.data is
 * the frontend index temp, coloured above the hoisted dtor address. */
#pragma opt_strength_reduction off
clPlaneHitManager::~clPlaneHitManager() {
    for (unsigned int i = 0; i < faces.count; i++) {
        delete faces.data[i];
    }
}
#pragma opt_strength_reduction reset
