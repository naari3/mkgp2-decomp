/* Scene3D and clCamera, 0x80030010..0x80030D24: the members that reach the
 * HSD camera object (projection, point projection and unprojection, eye /
 * interest / world matrix), the line-path camera, the cached view getters
 * and the clCamera class. One file in the original: the two halves share one
 * .sdata2 pool (0.017453292f from Scene3D is read again by the clCamera
 * constructor, and clCamera's literals follow Scene3D's at 0x806D22F4 with no
 * 8-byte break) and one .rodata block (Scene3D's two debug strings sit among
 * clCamera's). Scene3D matches under clCamera's GC/1.3.2 and flags. Joined
 * 12-22 from Scene3D.c and clCamera.c. The class itself is C++ (vtable at 0);
 * the first half reads it through the plain view in game/types/Scene3DView.h. */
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
extern const Vec3 CObj_GlobalProjPushFrame_rodata_802E96B8;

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
        /* Block scope: declared at file scope before the definition in the
         * clCamera part, the two strings would go to .data. */
        extern const char lbl_802E96D0[], lbl_802E96FC[];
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
    point = CObj_GlobalProjPushFrame_rodata_802E96B8;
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
        /* Block scope: declared at file scope before the definition in the
         * clCamera part, the two strings would go to .data. */
        extern const char lbl_802E96D0[], lbl_802E96FC[];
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
    if (camera == 0) __assert("cobj.h", 0x1A2, "cobj");
    camera->flags |= 0x80000002;
    PSMTXCopy(matrix, camera->worldMatrix);
    return 1;
}

/* ---- clCamera.c ---- */
#pragma push
#pragma use_lmw_stmw on
/* Minimal field view reconstructed from the complete wrapper instructions. */
typedef struct LinePoint { float x, y, z; } LinePoint;
typedef struct CObjLinePathView {
    unsigned char pad00[4];
    void *camera;
    unsigned char recording, pad09, mode, pad0B;
    float angle, radius;
    LinePoint offset;
    float angleAux;
    int count;
    unsigned int ready;
    unsigned char pad2C[8];
    LinePoint points[1024];
} CObjLinePathView;

extern void C_MTXMultVec(const float *, const LinePoint *, LinePoint *);
extern double sin(double);
extern double cos(double);
extern void DebugTextOutput(int, const char *, ...);
/* Inlined camera setters mirror CObjViewport.c's defensive wrappers. */
static inline int LinePath_ApplyViewport(CObjLinePathView *self, const LinePoint *value) {
    if (self->ready == 0) return 0;
    HSD_CObjSetInterest(self->camera, value);
    return 1;
}

static inline int LinePath_LoadIntoGX(CObjLinePathView *self, const LinePoint *value) {
    if (self->ready == 0) return 0;
    HSD_CObjSetEyePosition(self->camera, value);
    return 1;
}

/* MSL sqrtf: three Newton refinements and a single-precision spill. */
static inline float LinePath_sqrtf(float x) {
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        y = (float)(x * guess);
        return y;
    }
    return x;
}

int CObj_LinePath_Step(CObjLinePathView *self, const float *matrix,
                      float height, float y, float z) {
    volatile LinePoint vector;
    /* Preserve ordered component reads while assembling camera vectors. */
    const volatile float *translation = matrix;
    const char *formats = (const char *)&CObj_GlobalProjPushFrame_rodata_802E96B8;
    float x = 0.0f;
    if (self->ready == 0) return 0;
    vector.x = translation[3];
    vector.y = translation[7] + height;
    vector.z = translation[11];
    LinePath_ApplyViewport(self, (const LinePoint *)&vector);

    if (self->mode == 1) {
        float a;
        double radians;
        x = -(self->radius * (float)sin((float)(0.017453292519943295 * self->angle)));
        z = self->radius * (float)cos((float)(0.017453292519943295 * self->angle));
        a = 280.0f + self->angle;
        if (a >= 360.0f) a -= 360.0f;
        radians = 0.017453292519943295 * a;
        self->offset.x = -(13.0f * (float)sin((float)radians));
        self->offset.y = y - 5.0f;
        self->offset.z = 13.0f * (float)cos((float)radians);
        {
            float behind = 195.0f;
            float half = 180.0f;
            float step = 0.8f;
            a = behind + self->angle;
            if (a >= 360.0f) a -= 360.0f;
            self->angleAux = half - a;
            a = self->angle + step;
        }
        self->angle = a;
        if (a >= 360.0f) self->angle -= 360.0f;
    } else self->radius = z;

    vector.x = x;
    vector.y = y;
    vector.z = z;
    if (self->mode == 1) {
        float tx = (float)(double)x;
        float ty = (float)(double)y;
        float tz = (float)(double)z;
        vector.x = tx + translation[3];
        vector.y = ty + translation[7];
        vector.z = tz + translation[11];
    } else C_MTXMultVec(matrix, (const LinePoint *)&vector, (LinePoint *)&vector);
    LinePath_LoadIntoGX(self, (const LinePoint *)&vector);

    if (self->recording == 1 && self->count > 10) {
        float dz = matrix[11] - self->points[1].z;
        float dx = matrix[3] - self->points[1].x;
        float distance = LinePath_sqrtf(dx * dx + dz * dz);
        if (distance < 100.0f) {
            int i;
            DebugTextOutput(1, formats + 0x70);
            for (i = 1; i < self->count; ++i)
                DebugTextOutput(1, formats + 0x88, self->points[i].x, self->points[i].y, self->points[i].z);
            DebugTextOutput(1, formats + 0xAC, self->count - 1);
            DebugTextOutput(1, "};\n");
            DebugTextOutput(1, "\n");
            self->recording = 0;
        }
    }
    if (self->recording == 1) {
        float dx = matrix[3] - self->points[self->count - 1].x;
        float dz = matrix[11] - self->points[self->count - 1].z;
        float distance = LinePath_sqrtf(dx * dx + dz * dz);
        if (self->count < 1024 && distance >= 100.0f) {
            self->points[self->count].x = matrix[3];
            self->points[self->count].y = matrix[7];
            self->points[self->count].z = matrix[11];
            ++self->count;
        }
    } else {
        self->points[0].x = matrix[3];
        self->points[1].y = matrix[3];
        self->points[2].z = matrix[3];
    }
    return 1;
}
#pragma pop

typedef struct CObjSDKCameraView CObjSDKCameraView;
typedef struct CObjCachedView {
    unsigned char pad00[4];
    CObjSDKCameraView *camera;
    unsigned char pad08[0x20];
    unsigned int ready;
} CObjCachedView;

/* Both status callees copy three words into the second argument. */
extern void HSD_CObjGetInterest(CObjSDKCameraView *, void *output);
extern void HSD_CObjGetEyePosition(CObjSDKCameraView *, void *output);
extern float *HSD_CObjGetInvViewingMtxPtr(CObjSDKCameraView *);

int CObj_GetInterest(CObjCachedView *self, void *output) {
    if (self->ready == 0) return 0;
    HSD_CObjGetInterest(self->camera, output);
    return 1;
}

int CObj_GetEyePosition(CObjCachedView *self, void *output) {
    if (self->ready == 0) return 0;
    HSD_CObjGetEyePosition(self->camera, output);
    return 1;
}

float *CObj_GetProjMatrix_Cached(CObjCachedView *self) {
    if (self->ready == 0) return 0;
    return HSD_CObjGetInvViewingMtxPtr(self->camera);
}

float *CObj_GetViewMatrix_Cached(CObjCachedView *self) {
    if (self->ready == 0) return 0;
    return (float *)HSD_CObjGetViewingMtxPtr(self->camera);
}

#include "game/types/c_region.h"
C_REGION_BEGIN
/* clCamera: 0x80030A48..0x80030D24.
 * Keep the SDK reference-counting helpers in C mode: their comparison result
 * type affects the inlined IR and the deleting destructor register allocation. */
/* Scene3D: camera scene loaded from an archive, 0x80030AF0..0x80030D24.
 * The view layout matches CObjDebugRender.c. */
typedef struct HSDClassInfo {
    unsigned char pad[0x30];
    void (*release)(void *obj);
    void (*destroy)(void *obj);
} HSDClassInfo;

typedef struct HSDObj {
    HSDClassInfo *info;
    unsigned short ref_count;
} HSDObj;


void clRom_Release(void *archive);
void *FileLoader_Open(const char *name);
void *Archive_GetCurrent(void *archive);
void *HSD_ArchiveGetPublicAddress(void *archive, const char *name);
HSDObj *HSD_CObjLoadDesc(void *desc);
float HSD_CObjGetNear(HSDObj *cobj);
float HSD_CObjGetFar(HSDObj *cobj);
void Frustum_Build(void *proj, float fov, float aspect, float near, float far);
void DebugPrintf(const char *fmt, ...);
void MemoryManager_TimedFree(void *p);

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

static const float cameraOrigin[3] = { 0.0f, 0.0f, 0.0f };

C_REGION_END
#pragma cplusplus on
#include "game/types/clCamera.h"

void operator delete(void *p);

extern "C" {
void HSD_CObjEndCurrent(void *);
void HSD_LObjSetupInit(HSDObj *);
void Cull_BeginFrame(const float *, const void *);
int HSD_CObjSetCurrent(HSDObj *);
}
void clCamera::Render() { HSD_CObjEndCurrent(this); }
void clCamera::DebugFlush() {
    HSD_LObjSetupInit(cobj);
    Cull_BeginFrame((const float *)HSD_CObjGetViewingMtxPtr((CObjSDKCameraView *)cobj), projection);
}
unsigned char clCamera::Ready() {
    if (archive == 0) return 0;
    return HSD_CObjSetCurrent(cobj) != 0;
}
extern "C" void clCamera_DebugDraw(void) {}

clCamera::~clCamera() {
    if (archive) {
        HSD_CObjUnref(cobj);
        clRom_Release(archive);
    }
}
// Fakematch: an uncalled diagnostic preserves the RTTI name's place in the pool.
void clCamera::PrintTypeName() { DebugPrintf("clCamera"); }
extern "C" const char lbl_802E96D0[] = "************************************** \n";
extern "C" const char lbl_802E96FC[] = "CObj ProjectionType is not PERSPECTIVE \n";
extern "C" const char lbl_802E9728[] = "stLine2 line_no1[] = {\n";
extern "C" const char lbl_802E9740[] = "\tLINE1(% 14ff, % 14ff, % 14ff),\n";
extern "C" const char lbl_802E9764[] = "\tLINE_END(%d),\n";

clCamera::clCamera(const char *name) {

    archive = 0;
    ready = 0;
    flag8 = 0;
    flag9 = 0;
    flagA = 0;
    c = 0.0f;
    d = 0.0f;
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
                DebugPrintf(lbl_802E96D0);
                DebugPrintf(lbl_802E96FC);
                DebugPrintf(lbl_802E96D0);
            }
        }
    }
}
