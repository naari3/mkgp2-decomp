/* Scene3D and clCamera, 0x80030010..0x80030D24: the clCamera class, the
 * cached view getters, the line-path camera, and the members that reach the
 * HSD camera object (eye / interest / world matrix, projection, point
 * projection and unprojection). One file in the original (joined 12-22 from
 * Scene3D.c and clCamera.c), built with -inline deferred: the functions are
 * generated in the reverse of this order, the class's type-info name is
 * written ahead of them (0x802E96C4, right behind the zero vector), and the
 * string literals follow in the order the functions are generated. The
 * class itself is C++ (vtable at 0). The members after Render were C
 * functions on struct clCamera until 12-24; they keep those names as
 * symbols (CObj_*, Scene3D_SetupProjection, Scene3D_GetCameraPos; json). */
#pragma cplusplus on
#include "game/types/clCamera.h"
#pragma cplusplus reset
#include "game/types/c_region.h"
C_REGION_BEGIN
#include "game/types/Vec3.h"
#include "game/Scene3D.h"

typedef float Matrix3x4[3][4];

#include "game/types/HSD_CObj.h"

extern int HSD_CObjGetProjectionType(void *);
extern float HSD_CObjGetAspect(void *); /* sysdolphin/baselib/cobj.h with the definition's declaration did not replace this here (tried 12-25) */
/* kept local: with sysdolphin/baselib/cobj.h in place of the local copies this unit does not build */
extern float HSD_CObjGetFov(void *);
extern void HSD_CObjGetPerspective(void *cobj, float *fov, float *aspect);
extern void HSD_CObjSetPerspective(void *cobj, float fov, float aspect);
/* kept local: with sysdolphin/baselib/cobj.h in place of the local copies this unit does not build */
extern Matrix3x4 *HSD_CObjGetViewingMtxPtr(void *);
extern void HSD_CObjSetupViewingMtx(void *);
/* kept local: with sysdolphin/baselib/cobj.h in place of the local copies this unit does not build */
extern void HSD_CObjSetInterest(void *, const void *);
extern void HSD_CObjSetEyePosition(void *, const void *);
extern void Frustum_Build(void *, float, float, float, float);
extern void GXGetProjectionv(float *);
extern void GXGetViewportv(float *);
extern void GXProject(float x, float y, float z, const Matrix3x4 mtx, const float *pm, const float *vp,
                      float *sx, float *sy, float *sz);
/* dolphin/mtx.h needs MSL's <stdarg.h>, which is not on the game units' include path */
extern void PSMTXMultVec(const void *matrix, const void *source, void *destination);
extern void PSMTXCopy(const void *source, void *destination);
#include "sysdolphin/baselib/debug.h"

static inline Matrix3x4 *Scene3D_GetView(struct clCamera *self)
{
    return !self->archive ? 0 : HSD_CObjGetViewingMtxPtr(self->cobj);
}

/* ---- clCamera.c ---- */
typedef struct LinePoint { float x, y, z; } LinePoint;

/* dolphin/mtx.h needs MSL's <stdarg.h>, which is not on the game units' include path */
extern void C_MTXMultVec(const float *, const LinePoint *, LinePoint *);
#include "game/types/math_fns.h"
#include "game/Profiler.h"
/* Inlined camera setters mirror CObjViewport.c's defensive wrappers. */
/* MSL sqrtf: three Newton refinements and a single-precision spill. */
#include "game/MathInline.h"


/* Both status callees copy three words into the second argument. */
extern void HSD_CObjGetInterest(void *, void *output);
/* kept local: with sysdolphin/baselib/cobj.h in place of the local copies this unit does not build */
extern void HSD_CObjGetEyePosition(void *, void *output);
extern float (*HSD_CObjGetInvViewingMtxPtr(void *))[4];

/* clCamera: 0x80030A48..0x80030D24.
 * Keep the SDK reference-counting helpers in C mode: their comparison result
 * type affects the inlined IR and the deleting destructor register allocation. */
/* Scene3D: camera scene loaded from an archive, 0x80030AF0..0x80030D24.
 * The view layout matches CObjDebugRender.c. */
#include "game/types/HSD_ClassInfo.h"

typedef struct HSDObj {
    HSD_ClassInfo *info;
    unsigned short ref_count;
} HSDObj;


#include "game/clRom.h"
#include "sysdolphin/baselib/archive.h"
/* kept local: with sysdolphin/baselib/cobj.h in place of the local copies this unit does not build */
HSDObj *HSD_CObjLoadDesc(void *desc);
float HSD_CObjGetNear(HSDObj *cobj);
float HSD_CObjGetFar(HSDObj *cobj);
void Frustum_Build(void *proj, float fov, float aspect, float near, float far);
#include "game/Debug.h"
#include "game/MemoryManager_Alloc.h"

static inline int ref_DEC(void *o)
{
    int ret;
    if ((ret = (unsigned char)(((HSDObj *)o)->ref_count == (unsigned short)-1))) {
        return ret;
    }
    return (((HSDObj *)o)->ref_count-- == 0) & 0xFF;
}

static inline void hsdDelete(void *object)
{
    if (object == 0) {
        return;
    }
    ((HSDObj *)object)->info->release(object);
    ((HSDObj *)object)->info->destroy(object);
}

static inline void HSD_CObjUnref(HSDObj *cobj)
{
    if (cobj == 0) {
        return;
    }
    if (ref_DEC(cobj) != 0) {
        hsdDelete(cobj);
    }
}

static const Vec3 s_cameraOrigin = { 0.0f, 0.0f, 0.0f };

C_REGION_END
#pragma cplusplus on

#include "game/types/operator_new.h"

extern "C" {
/* kept local: with sysdolphin/baselib/cobj.h in place of the local copies this unit does not build */
void HSD_CObjEndCurrent(void *);
#include "sysdolphin/baselib/lobj.h"
#include "game/Cull_SphereInFrustum.h"
/* kept local: with sysdolphin/baselib/cobj.h in place of the local copies this unit does not build */
int HSD_CObjSetCurrent(HSDObj *);
}
clCamera::clCamera(const char *name) {

    archive = 0;
    pointCount = 0;
    recording = 0;
    flag9 = 0;
    mode = 0;
    angle = 0.0f;
    radius = 0.0f;
    nearClip = 0.0f;
    farClip = 0.0f;
    archive = FileLoader_Open(name);
    if (archive) {
        desc = (Scene3DDesc *)HSD_ArchiveGetPublicAddress(Archive_GetCurrent(archive), "scene_data");
        if (desc->camera) {
            cobj = HSD_CObjLoadDesc(desc->camera->desc);
            nearClip = HSD_CObjGetNear(cobj);
            farClip = HSD_CObjGetFar(cobj);
            if (HSD_CObjGetProjectionType(cobj) == 1) {
                float aspect = HSD_CObjGetAspect(cobj);
                Frustum_Build(projection, 0.017453292f * HSD_CObjGetFov(cobj), aspect, nearClip,
                            farClip);
            } else {
                DebugPrintf("************************************** \n");
                DebugPrintf("CObj ProjectionType is not PERSPECTIVE \n");
                DebugPrintf("************************************** \n");
            }
        }
    }
}

clCamera::~clCamera() {
    if (archive) {
        HSD_CObjUnref(cobj);
        clRom_Release(archive);
    }
}

extern "C" void clCamera_DebugDraw(struct clCamera *) {}

unsigned char clCamera::Ready() {
    if (archive == 0) return 0;
    return HSD_CObjSetCurrent(cobj) != 0;
}

void clCamera::DebugFlush() {
    HSD_LObjSetupInit(cobj);
    Cull_BeginFrame((float (*)[4])HSD_CObjGetViewingMtxPtr(cobj), projection);
}

void clCamera::Render() { HSD_CObjEndCurrent(this); }
float (*clCamera::GetViewMatrix_Cached())[4] {
    if (this->archive == 0) return 0;
    return *HSD_CObjGetViewingMtxPtr(this->cobj);
}

float (*clCamera::GetProjMatrix_Cached())[4] {
    if (this->archive == 0) return 0;
    return HSD_CObjGetInvViewingMtxPtr(this->cobj);
}

int clCamera::GetEyePosition(void *output) {
    if (this->archive == 0) return 0;
    HSD_CObjGetEyePosition(this->cobj, output);
    return 1;
}

int clCamera::GetInterest(void *output) {
    if (this->archive == 0) return 0;
    HSD_CObjGetInterest(this->cobj, output);
    return 1;
}

int clCamera::LinePath_Step(float *matrix, float height, float y, float z) {
    LinePoint vector;
    float x = 0.0f;
    if (this->archive == 0) return 0;
    vector.x = matrix[3];
    vector.y = matrix[7] + height;
    vector.z = matrix[11];
    ApplyViewport(&vector);

    if (this->mode == 1) {
        float a;
        double radians;
        x = -(this->radius * (float)sin((float)(0.017453292519943295 * this->angle)));
        z = this->radius * (float)cos((float)(0.017453292519943295 * this->angle));
        a = 280.0f + this->angle;
        if (a >= 360.0f) a -= 360.0f;
        radians = 0.017453292519943295 * a;
        this->offsetX = -(13.0f * (float)sin((float)radians));
        this->offsetY = y - 5.0f;
        this->offsetZ = 13.0f * (float)cos((float)radians);
        {
            float behind = 195.0f;
            float step = 0.8f;
            a = behind + this->angle;
            if (a >= 360.0f) a -= 360.0f;
            this->yaw = 180.0f - a;
            a = this->angle + step;
        }
        this->angle = a;
        if (a >= 360.0f) this->angle -= 360.0f;
    } else this->radius = z;

    vector.x = x;
    vector.y = y;
    vector.z = z;
    if (this->mode == 1) {
        vector.x += matrix[3];
        vector.y += matrix[7];
        vector.z += matrix[11];
    } else C_MTXMultVec(matrix, &vector, &vector);
    LoadIntoGX(&vector);

    if (this->recording == 1 && this->pointCount > 10) {
        float dz = matrix[11] - this->points[1][2];
        float dx = matrix[3] - this->points[1][0];
        float distance = MathInline_sqrtf(dx * dx + dz * dz);
        if (distance < 100.0f) {
            int i;
            DebugTextOutput(1, "stLine2 line_no1[] = {\n");
            for (i = 1; i < this->pointCount; ++i)
                DebugTextOutput(1, "\tLINE1(% 14ff, % 14ff, % 14ff),\n", this->points[i][0], this->points[i][1], this->points[i][2]);
            DebugTextOutput(1, "\tLINE_END(%d),\n", this->pointCount - 1);
            DebugTextOutput(1, "};\n");
            DebugTextOutput(1, "\n");
            this->recording = 0;
        }
    }
    if (this->recording == 1) {
        float dx = matrix[3] - this->points[this->pointCount - 1][0];
        float dz = matrix[11] - this->points[this->pointCount - 1][2];
        float distance = MathInline_sqrtf(dx * dx + dz * dz);
        if (this->pointCount < 1024 && distance >= 100.0f) {
            this->points[this->pointCount][0] = matrix[3];
            this->points[this->pointCount][1] = matrix[7];
            this->points[this->pointCount][2] = matrix[11];
            ++this->pointCount;
        }
    } else {
        this->points[0][0] = matrix[3];
        this->points[1][1] = matrix[3];
        this->points[2][2] = matrix[3];
    }
    return 1;
}

int clCamera::SetWorldMatrix(const void *matrix) {
    HSD_CObj *camera;
    if (this->archive == 0) return 0;
    camera = (HSD_CObj *)this->cobj;
    if (camera == 0) __assert("cobj.h", 0x1A2, "cobj");
    camera->flags |= 0x80000002;
    PSMTXCopy(matrix, camera->view_mtx);
    return 1;
}

int clCamera::LoadIntoGX(const void *value) {
    if (this->archive == 0) return 0;
    HSD_CObjSetEyePosition(this->cobj, value);
    return 1;
}

int clCamera::ApplyViewport(const void *value) {
    if (this->archive == 0) return 0;
    HSD_CObjSetInterest(this->cobj, value);
    return 1;
}

int clCamera::SetupProjection(float fov, float aspectIn) {
    float aspect;

    if (this->archive == 0) {
        return 0;
    }
    HSD_CObjSetPerspective(this->cobj, fov, aspectIn);
    if (HSD_CObjGetProjectionType(this->cobj) == 1) {
        aspect = HSD_CObjGetAspect(this->cobj);
        Frustum_Build(this->projection, 0.017453292f * HSD_CObjGetFov(this->cobj), aspect,
                    this->nearClip, this->farClip);
    } else {
        /* Block scope: declared at file scope before the definition in the
         * clCamera part, the two strings would go to .data. */
        DebugPrintf("************************************** \n");
        DebugPrintf("CObj ProjectionType is not PERSPECTIVE \n");
        DebugPrintf("************************************** \n");
    }
    return 1;
}

void clCamera::GetCameraPos(float *fov, float *aspect) {
    if (this->archive != 0) {
        HSD_CObjGetPerspective(this->cobj, fov, aspect);
    }
}

void clCamera::UnprojectPoint(float x, float y, float z, float *outX, float *outY, float *outZ) {
    float matrix[3][4];
    float vector[3];
    const void *source;

    if (this->archive == 0) source = 0;
    else source = HSD_CObjGetViewingMtxPtr(this->cobj);
    PSMTXCopy(source, matrix);
    vector[0] = x;
    vector[1] = y;
    vector[2] = z;
    PSMTXMultVec(matrix, vector, vector);
    if (outX != 0) *outX = vector[0];
    if (outY != 0) *outY = vector[1];
    if (outZ != 0) *outZ = vector[2];
}

void clCamera::ProjectPoint(float *outX, float *outY, float *outZ, float *outDepth, float x, float y,
                            float z)
{
    float projection[7];
    float viewport[6];
    Vec3 point;
    Vec3 transformed;
    Matrix3x4 *matrix;

    GXGetProjectionv(projection);
    GXGetViewportv(viewport);
    matrix = Scene3D_GetView(this);
    GXProject(x, y, z, *matrix, projection, viewport, outX, outY, outDepth);
    point = s_cameraOrigin;
    point.x = x;
    point.y = y;
    point.z = z;
    HSD_CObjSetupViewingMtx(this->cobj);
    matrix = Scene3D_GetView(this);
    PSMTXMultVec(*matrix, &point, &transformed);
    *outZ = transformed.z;
}

int clCamera::UpdatePerspParam(float farPlane)
{
    float aspect;
    if (!this->archive) {
        return 0;
    }
    this->farClip = farPlane;
    if (HSD_CObjGetProjectionType(this->cobj) == 1) {
        aspect = HSD_CObjGetAspect(this->cobj);
        Frustum_Build(this->projection, 0.017453292f * HSD_CObjGetFov(this->cobj),
                    aspect, this->nearClip, this->farClip);
    } else {
        /* Block scope: declared at file scope before the definition in the
         * clCamera part, the two strings would go to .data. */
        DebugPrintf("************************************** \n");
        DebugPrintf("CObj ProjectionType is not PERSPECTIVE \n");
        DebugPrintf("************************************** \n");
    }
    return 1;
}
#pragma cplusplus reset

