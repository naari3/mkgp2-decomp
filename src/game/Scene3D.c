/* Scene3D: the members that reach the HSD camera object (projection,
 * point projection and unprojection, eye / interest / world matrix),
 * 0x80030010..0x800304E0. The class itself is C++ (vtable at 0); these read
 * it through the plain view in game/types/Scene3DView.h. */
#include "game/types/Scene3DView.h"
#include "game/types/Vec3.h"

typedef float Matrix3x4[3][4];

/* The fields of an HSD_CObj that Scene3D_SetWorldMatrix writes. */
typedef struct CObjSDKCameraView {
    unsigned char pad00[8];
    unsigned int flags;
    unsigned char pad0C[0x48];
    float worldMatrix[3][4];
} CObjSDKCameraView;

extern int HSD_CObjGetProjectionType(void *);
extern float HSD_CObjGetAspect(void *);
extern float HSD_CObjGetFov(void *);
extern void HSD_CObjGetPerspective(void *cobj, float *fov, float *aspect);
extern void HSD_CObjSetPerspective(void *cobj, float fov, float aspect);
extern Matrix3x4 *HSD_CObjGetViewingMtxPtr(void *);
extern void HSD_CObjSetupViewingMtx(void *);
extern void HSD_CObjSetInterest(void *, const void *);
extern void HSD_CObjSetEyePosition(void *, const void *);
extern void Frustum_Build(void *, float, float, float, float);
extern void DebugPrintf(const char *, ...);
extern void GXGetProjectionv(float *);
extern void GXGetViewportv(float *);
extern void GXProject(float x, float y, float z, const Matrix3x4 mtx, const float *pm, const float *vp,
                      float *sx, float *sy, float *sz);
extern void PSMTXMultVec(const void *matrix, const void *source, void *destination);
extern void PSMTXCopy(const void *source, void *destination);
extern void __assert(const char *, int, const char *);
extern const char lbl_802E96D0[], lbl_802E96FC[];
extern const Vec3 lbl_802E96B8;
extern const char lbl_806D22E4[7];
extern const char lbl_806D22EC[5];

static inline Matrix3x4 *Scene3D_GetView(Scene3DView *self)
{
    return !self->active ? 0 : HSD_CObjGetViewingMtxPtr(self->camera);
}

#pragma exceptions on
#pragma push
#pragma use_lmw_stmw on
int CObj_UpdatePerspParam(Scene3DView *self, float farPlane)
{
    float aspect;
    if (!self->active) {
        return 0;
    }
    self->farZ = farPlane;
    if (HSD_CObjGetProjectionType(self->camera) == 1) {
        aspect = HSD_CObjGetAspect(self->camera);
        Frustum_Build(self->projection, 0.017453292f * HSD_CObjGetFov(self->camera),
                    aspect, self->nearZ, self->farZ);
    } else {
        DebugPrintf(lbl_802E96D0);
        DebugPrintf(lbl_802E96FC);
        DebugPrintf(lbl_802E96D0);
    }
    return 1;
}

void CObj_ProjectPoint(Scene3DView *self, float *outX, float *outY,
                       float *outZ, float *outDepth, float x, float y, float z)
{
    float projection[7];
    float viewport[6];
    Vec3 point;
    Vec3 transformed;
    Matrix3x4 *matrix;

    GXGetProjectionv(projection);
    GXGetViewportv(viewport);
    matrix = Scene3D_GetView(self);
    GXProject(x, y, z, *matrix, projection, viewport, outX, outY, outDepth);
    point = lbl_802E96B8;
    point.x = x;
    point.y = y;
    point.z = z;
    HSD_CObjSetupViewingMtx(self->camera);
    matrix = Scene3D_GetView(self);
    PSMTXMultVec(*matrix, &point, &transformed);
    *outZ = transformed.z;
}
#pragma pop

void CObj_UnprojectPoint(Scene3DView *self, float x, float y, float z,
                         float *outX, float *outY, float *outZ) {
    float matrix[3][4];
    float vector[3];
    const void *source;

    if (self->active == 0) source = 0;
    else source = HSD_CObjGetViewingMtxPtr(self->camera);
    PSMTXCopy(source, matrix);
    vector[0] = x;
    vector[1] = y;
    vector[2] = z;
    PSMTXMultVec(matrix, vector, vector);
    if (outX != 0) *outX = vector[0];
    if (outY != 0) *outY = vector[1];
    if (outZ != 0) *outZ = vector[2];
}

void Scene3D_GetCameraPos(Scene3DView *scene3d, float *fov, float *aspect) {
    if (scene3d->active != 0) {
        HSD_CObjGetPerspective(scene3d->camera, fov, aspect);
    }
}

int Scene3D_SetupProjection(Scene3DView *scene, float fov, float aspectIn) {
    float aspect;

    if (scene->active == 0) {
        return 0;
    }
    HSD_CObjSetPerspective(scene->camera, fov, aspectIn);
    if (HSD_CObjGetProjectionType(scene->camera) == 1) {
        aspect = HSD_CObjGetAspect(scene->camera);
        Frustum_Build(scene->projection, 0.017453292f * HSD_CObjGetFov(scene->camera), aspect,
                    scene->nearZ, scene->farZ);
    } else {
        DebugPrintf(lbl_802E96D0);
        DebugPrintf(lbl_802E96FC);
        DebugPrintf(lbl_802E96D0);
    }
    return 1;
}

int CObj_ApplyViewport(Scene3DView *self, const void *value) {
    if (self->active == 0) return 0;
    HSD_CObjSetInterest(self->camera, value);
    return 1;
}

int CObj_LoadIntoGX(Scene3DView *self, const void *value) {
    if (self->active == 0) return 0;
    HSD_CObjSetEyePosition(self->camera, value);
    return 1;
}

int CObj_SetWorldMatrix(Scene3DView *self, const void *matrix) {
    CObjSDKCameraView *camera;
    if (self->active == 0) return 0;
    camera = (CObjSDKCameraView *)self->camera;
    if (camera == 0) __assert(lbl_806D22E4, 0x1A2, lbl_806D22EC);
    camera->flags |= 0x80000002;
    PSMTXCopy(matrix, camera->worldMatrix);
    return 1;
}
