#ifndef GAME_TYPES_CAMERAFRUSTUM_H
#define GAME_TYPES_CAMERAFRUSTUM_H

/* The view frustum CameraFrustum::Build (Cull_SphereInFrustum.cpp) writes into a
 * clCamera at 0x3034 (clCamera::frustum), returned by
 * clCamera::GetFrustum. The planes pass through the eye; their normals
 * point out of the frustum, so the culling tests compare dot products of
 * a view-space point with the radius. nearZ and farZ are the negated clip
 * distances (view space looks down -z). */
struct Vec;
struct FrustumPlane {
    float x, y, z, d;
    void MakePlane(Vec *a, Vec *b, Vec *c);
};

struct CameraFrustum {
    struct FrustumPlane right;  /* 0x00 */
    struct FrustumPlane left;   /* 0x10 */
    struct FrustumPlane bottom; /* 0x20 */
    struct FrustumPlane top;    /* 0x30 */
    float nearZ;                /* 0x40 */
    float farZ;                 /* 0x44 */

    void Build(float fovy, float aspect, float znear, float zfar);
};

#endif /* GAME_TYPES_CAMERAFRUSTUM_H */
