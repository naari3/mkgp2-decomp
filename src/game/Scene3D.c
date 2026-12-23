/* Scene3D and clCamera, 0x80030010..0x80030D24: the members that reach the
 * HSD camera object (projection, point projection and unprojection, eye /
 * interest / world matrix), the line-path camera, the cached view getters
 * and the clCamera class. One file in the original: the two halves share one
 * .sdata2 pool (0.017453292f from Scene3D is read again by the clCamera
 * constructor, and clCamera's literals follow Scene3D's at 0x806D22F4 with no
 * 8-byte break) and one .rodata block (Scene3D's two debug strings sit among
 * clCamera's). Scene3D matches under clCamera's GC/1.3.2 and flags. Joined
 * 12-22 from Scene3D.c and clCamera.c. The class itself is C++ (vtable at 0);
 * the C first half names it as struct clCamera. */
#pragma cplusplus on
#include "game/types/clCamera.h"
#pragma cplusplus reset
#include "game/types/Vec3.h"

typedef float Matrix3x4[3][4];

#include "game/types/HSD_CObj.h"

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

static inline Matrix3x4 *Scene3D_GetView(struct clCamera *self)
{
    return !self->archive ? 0 : HSD_CObjGetViewingMtxPtr(self->cobj);
}

#pragma exceptions on
#pragma push
#pragma use_lmw_stmw on
int CObj_UpdatePerspParam(struct clCamera *self, float farPlane)
{
    float aspect;
    if (!self->archive) {
        return 0;
    }
    self->farClip = farPlane;
    if (HSD_CObjGetProjectionType(self->cobj) == 1) {
        aspect = HSD_CObjGetAspect(self->cobj);
        Frustum_Build(self->projection, 0.017453292f * HSD_CObjGetFov(self->cobj),
                    aspect, self->nearClip, self->farClip);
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

void CObj_ProjectPoint(struct clCamera *self, float *outX, float *outY,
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
    HSD_CObjSetupViewingMtx(self->cobj);
    matrix = Scene3D_GetView(self);
    PSMTXMultVec(*matrix, &point, &transformed);
    *outZ = transformed.z;
}
#pragma pop

void CObj_UnprojectPoint(struct clCamera *self, float x, float y, float z,
                         float *outX, float *outY, float *outZ) {
    float matrix[3][4];
    float vector[3];
    const void *source;

    if (self->archive == 0) source = 0;
    else source = HSD_CObjGetViewingMtxPtr(self->cobj);
    PSMTXCopy(source, matrix);
    vector[0] = x;
    vector[1] = y;
    vector[2] = z;
    PSMTXMultVec(matrix, vector, vector);
    if (outX != 0) *outX = vector[0];
    if (outY != 0) *outY = vector[1];
    if (outZ != 0) *outZ = vector[2];
}

void Scene3D_GetCameraPos(struct clCamera *scene3d, float *fov, float *aspect) {
    if (scene3d->archive != 0) {
        HSD_CObjGetPerspective(scene3d->cobj, fov, aspect);
    }
}

int Scene3D_SetupProjection(struct clCamera *scene, float fov, float aspectIn) {
    float aspect;

    if (scene->archive == 0) {
        return 0;
    }
    HSD_CObjSetPerspective(scene->cobj, fov, aspectIn);
    if (HSD_CObjGetProjectionType(scene->cobj) == 1) {
        aspect = HSD_CObjGetAspect(scene->cobj);
        Frustum_Build(scene->projection, 0.017453292f * HSD_CObjGetFov(scene->cobj), aspect,
                    scene->nearClip, scene->farClip);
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

int CObj_ApplyViewport(struct clCamera *self, const void *value) {
    if (self->archive == 0) return 0;
    HSD_CObjSetInterest(self->cobj, value);
    return 1;
}

int CObj_LoadIntoGX(struct clCamera *self, const void *value) {
    if (self->archive == 0) return 0;
    HSD_CObjSetEyePosition(self->cobj, value);
    return 1;
}

int CObj_SetWorldMatrix(struct clCamera *self, const void *matrix) {
    HSD_CObj *camera;
    if (self->archive == 0) return 0;
    camera = (HSD_CObj *)self->cobj;
    if (camera == 0) __assert("cobj.h", 0x1A2, "cobj");
    camera->flags |= 0x80000002;
    PSMTXCopy(matrix, camera->view_mtx);
    return 1;
}

/* ---- clCamera.c ---- */
#pragma push
#pragma use_lmw_stmw on
typedef struct LinePoint { float x, y, z; } LinePoint;

extern void C_MTXMultVec(const float *, const LinePoint *, LinePoint *);
extern double sin(double);
extern double cos(double);
extern void DebugTextOutput(int, const char *, ...);
/* Inlined camera setters mirror CObjViewport.c's defensive wrappers. */
static inline int LinePath_ApplyViewport(struct clCamera *self, const LinePoint *value) {
    if (self->archive == 0) return 0;
    HSD_CObjSetInterest(self->cobj, value);
    return 1;
}

static inline int LinePath_LoadIntoGX(struct clCamera *self, const LinePoint *value) {
    if (self->archive == 0) return 0;
    HSD_CObjSetEyePosition(self->cobj, value);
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

int CObj_LinePath_Step(struct clCamera *self, const float *matrix,
                      float height, float y, float z) {
    volatile LinePoint vector;
    /* Preserve ordered component reads while assembling camera vectors. */
    const volatile float *translation = matrix;
    const char *formats = (const char *)&CObj_GlobalProjPushFrame_rodata_802E96B8;
    float x = 0.0f;
    if (self->archive == 0) return 0;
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
        self->offsetX = -(13.0f * (float)sin((float)radians));
        self->offsetY = y - 5.0f;
        self->offsetZ = 13.0f * (float)cos((float)radians);
        {
            float behind = 195.0f;
            float half = 180.0f;
            float step = 0.8f;
            a = behind + self->angle;
            if (a >= 360.0f) a -= 360.0f;
            self->yaw = half - a;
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

    if (self->recording == 1 && self->pointCount > 10) {
        float dz = matrix[11] - self->points[1][2];
        float dx = matrix[3] - self->points[1][0];
        float distance = LinePath_sqrtf(dx * dx + dz * dz);
        if (distance < 100.0f) {
            int i;
            DebugTextOutput(1, formats + 0x70);
            for (i = 1; i < self->pointCount; ++i)
                DebugTextOutput(1, formats + 0x88, self->points[i][0], self->points[i][1], self->points[i][2]);
            DebugTextOutput(1, formats + 0xAC, self->pointCount - 1);
            DebugTextOutput(1, "};\n");
            DebugTextOutput(1, "\n");
            self->recording = 0;
        }
    }
    if (self->recording == 1) {
        float dx = matrix[3] - self->points[self->pointCount - 1][0];
        float dz = matrix[11] - self->points[self->pointCount - 1][2];
        float distance = LinePath_sqrtf(dx * dx + dz * dz);
        if (self->pointCount < 1024 && distance >= 100.0f) {
            self->points[self->pointCount][0] = matrix[3];
            self->points[self->pointCount][1] = matrix[7];
            self->points[self->pointCount][2] = matrix[11];
            ++self->pointCount;
        }
    } else {
        self->points[0][0] = matrix[3];
        self->points[1][1] = matrix[3];
        self->points[2][2] = matrix[3];
    }
    return 1;
}
#pragma pop


/* Both status callees copy three words into the second argument. */
extern void HSD_CObjGetInterest(void *, void *output);
extern void HSD_CObjGetEyePosition(void *, void *output);
extern float *HSD_CObjGetInvViewingMtxPtr(void *);

int CObj_GetInterest(struct clCamera *self, void *output) {
    if (self->archive == 0) return 0;
    HSD_CObjGetInterest(self->cobj, output);
    return 1;
}

int CObj_GetEyePosition(struct clCamera *self, void *output) {
    if (self->archive == 0) return 0;
    HSD_CObjGetEyePosition(self->cobj, output);
    return 1;
}

float *CObj_GetProjMatrix_Cached(struct clCamera *self) {
    if (self->archive == 0) return 0;
    return HSD_CObjGetInvViewingMtxPtr(self->cobj);
}

float *CObj_GetViewMatrix_Cached(struct clCamera *self) {
    if (self->archive == 0) return 0;
    return (float *)HSD_CObjGetViewingMtxPtr(self->cobj);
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


#include "game/clRom.h"
void *HSD_ArchiveGetPublicAddress(void *archive, const char *name);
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

static const float cameraOrigin[3] = { 0.0f, 0.0f, 0.0f };

C_REGION_END
#pragma cplusplus on

void operator delete(void *p);

extern "C" {
void HSD_CObjEndCurrent(void *);
void HSD_LObjSetupInit(HSDObj *);
#include "game/Cull_SphereInFrustum.h"
int HSD_CObjSetCurrent(HSDObj *);
}
void clCamera::Render() { HSD_CObjEndCurrent(this); }
void clCamera::DebugFlush() {
    HSD_LObjSetupInit(cobj);
    Cull_BeginFrame((const float *)HSD_CObjGetViewingMtxPtr((HSD_CObj *)cobj), projection);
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
                DebugPrintf(lbl_802E96D0);
                DebugPrintf(lbl_802E96FC);
                DebugPrintf(lbl_802E96D0);
            }
        }
    }
}
