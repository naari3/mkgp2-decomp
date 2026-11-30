#include "game/SpecialFaceRaycastPrivate.h"
#include "game/singleton.h"

extern "C" const float lbl_806D2F78;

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

extern "C" unsigned char SpecialFaceMesh_Raycast(SpecialFaceMeshNative *self,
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

/* This helper block keeps the weak ray-segment destructor between the ray
 * tests and the public thunk in the MWCC text section. */
static inline void FaceCopyBackward(SpecialFaceNative **first,
        SpecialFaceNative **last, SpecialFaceNative **result) {
    while (last > first) *--result = *--last;
}

static inline SpecialFaceNative **FaceCopyForward(SpecialFaceNative **first, SpecialFaceNative **last, SpecialFaceNative **result) {
    while (first < last) *result++ = *first++;
    return result;
}

#pragma dont_inline on
extern "C" unsigned char SpecialFaceMesh_RaycastThunk(SpecialFaceMeshNative *self,
        const Vec3f *from, const Vec3f *to, Vec3f *out, Vec3f *normal) {
    return SpecialFaceMesh_Raycast(self, from, to, out, normal);
}
#pragma dont_inline reset

extern "C" unsigned char SpecialFaceMesh_AddFace(SpecialFaceMeshNative *self, const SpecialFaceSource *src) {
    SpecialFaceNative *face = new SpecialFaceNative(src);
    PtrVec_InsertFill(&self->faces, self->faces.data + self->faces.count, 1, &face);
    return 1;
}

extern "C" void FUN_8007c56c(FaceSourceGroup *src, int extra) {
    SpecialFaceMeshNative *mesh = SINGLETON_INSTANCE(lbl_806D1138);
    if (!mesh) new SpecialFaceMeshNative(src, extra);
}

extern "C" void fn_8007C5DC(void *) {}

extern "C" FacePtrVec *dtor_8007C5E0(FacePtrVec *self, short release) {
    if (self) {
        if (self) { if (self) { if (self->data) operator delete(self->data); } }
        if (release > 0) operator delete(self);
    }
    return self;
}

extern "C" void PtrVec_InsertFill(void *storage, SpecialFaceNative **position,
        unsigned int n, SpecialFaceNative **value) {
    FacePtrStorage *s = (FacePtrStorage *)storage;
    if (n != 0) {
        if (n > 0x3fffffff || s->count > 0x3fffffff - n) throw std::length_error(lbl_80311BDC);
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

extern "C" void PtrVec_Reserve(void *storage, unsigned int capacity) {
    FacePtrStorage *s = (FacePtrStorage *)storage;
    if (capacity > s->capacity) {
        if (capacity > 0x3fffffff) throw std::length_error(lbl_80311C30);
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

extern "C" FaceMeshBase *dtor_8007CC54(FaceMeshBase *self, short release) {
    if (self) { self->vptr = SpecialFaceMesh_vtable_803FE0B8; if (release > 0) operator delete(self); }
    return self;
}
