/* Scene3D and clCamera, 0x80030010..0x80030D24: the clCamera class, the
 * cached view getters, the line-path camera, and the members that reach the
 * HSD camera object (eye / interest / world matrix, projection, point
 * projection and unprojection). One file in the original, built with -inline
 * deferred: the functions are generated in the reverse of this order, the
 * class's type-info name is written ahead of them (0x802E96C4, right behind
 * the zero vector), and the string literals follow in the order the functions
 * are generated. */
#include "game/DegToRad.h"
#include "game/types/MtxTypes.h"
#include "game/types/clCamera.h"
#include "game/types/Vec.h"
#include "game/Scene3D.h"

#include "game/types/HSD_CObj.h"

#include "sysdolphin/baselib/cobj.h"
#include "game/Cull_SphereInFrustum.h"
#include "dolphin/gx/GXGet.h"
#include "dolphin/gx/GXTransform.h"
#include "sysdolphin/baselib/debug.h"
#include "game/types/math_fns.h"
#include "game/Profiler.h"
#include "game/MathInline.h"
#include "game/clRom.h"
#include "sysdolphin/baselib/archive.h"
#include "game/Debug.h"
#include "game/types/operator_new.h"
#include "game/HsdRefInline.h"
#include "sysdolphin/baselib/lobj.h"
#include <dolphin/mtx.h>

static Mtx *Scene3D_GetView(clCamera *self) {
    return !self->archive ? 0 : (Mtx *)HSD_CObjGetViewingMtxPtr(self->cobj);
}

inline void clCamera::BuildFrustum() {
    if (HSD_CObjGetProjectionType(cobj) == PROJ_PERSPECTIVE) {
        float aspect = HSD_CObjGetAspect(cobj);
        frustum.Build(MTXDegToRad(HSD_CObjGetFov(cobj)), aspect, nearClip, farClip);
    } else {
        DebugPrintf("************************************** \n");
        DebugPrintf("CObj ProjectionType is not PERSPECTIVE \n");
        DebugPrintf("************************************** \n");
    }
}

/* The camera scene loaded from an archive. */
clCamera::clCamera(const char *name) {
    archive = 0;
    pointCount = 0;
    recording = 0;
    flag9 = 0;
    mode = CAMERA_FOLLOW;
    angle = 0.0f;
    radius = 0.0f;
    nearClip = 0.0f;
    farClip = 0.0f;
    archive = FileLoader_Open(name);
    if (archive) {
        desc = (Scene3DDesc *)HSD_ArchiveGetPublicAddress(archive->GetCurrent(), "scene_data");
        if (desc->camera) {
            cobj = HSD_CObjLoadDesc((HSD_CObjDesc *)desc->camera->desc);
            nearClip = HSD_CObjGetNear(cobj);
            farClip = HSD_CObjGetFar(cobj);
            BuildFrustum();
        }
    }
}

clCamera::~clCamera() {
    if (archive) {
        HsdRef_Unref((HSD_Obj *)cobj);
        archive->Release();
    }
}

/* Empty in this build (the debug camera drawing was left out). */
void clCamera::DebugDraw() {}

unsigned char clCamera::Ready() {
    if (archive == 0) {
        return 0;
    }
    return HSD_CObjSetCurrent(cobj) != 0;
}

void clCamera::DebugFlush() {
    HSD_LObjSetupInit(cobj);
    Cull_BeginFrame(HSD_CObjGetViewingMtxPtr(cobj), &frustum);
}

void clCamera::Render() {
    HSD_CObjEndCurrent();
}
float (*clCamera::GetViewMatrix_Cached())[4] {
    if (this->archive == 0) {
        return 0;
    }
    return HSD_CObjGetViewingMtxPtr(this->cobj);
}

float (*clCamera::GetInvViewMatrix())[4] {
    if (this->archive == 0) {
        return 0;
    }
    return HSD_CObjGetInvViewingMtxPtr(this->cobj);
}

int clCamera::GetEyePosition(Vec *output) {
    if (archive == 0) {
        return 0;
    }
    HSD_CObjGetEyePosition(cobj, output);
    return 1;
}

int clCamera::GetInterest(Vec *output) {
    if (archive == 0) {
        return 0;
    }
    HSD_CObjGetInterest(cobj, output);
    return 1;
}

/* Points the camera at the kart (matrix, raised by height) from (0, y, z)
 * in kart space, or in CAMERA_ORBIT circles it 0.8 degrees a frame at
 * radius. While recording, keeps the kart's position every 100 units and,
 * once it is back within 100 of the start after more than 10 points, prints
 * them as a stLine2 table and stops. */
int clCamera::LinePath_Step(float *matrix, float height, float y, float z) {
    Vec vector;
    float x = 0.0f;
    if (archive == 0) {
        return 0;
    }
    vector.x = matrix[3];
    vector.y = matrix[7] + height;
    vector.z = matrix[11];
    SetInterest(&vector);

    if (mode == CAMERA_ORBIT) {
        x = -(radius * sinf(DEG_TO_RAD_D(angle)));
        z = radius * cosf(DEG_TO_RAD_D(angle));
        float a = 280.0f + angle;
        if (a >= 360.0f) {
            a -= 360.0f;
        }
        double radians = DEG_TO_RAD_D(a);
        offsetX = -(13.0f * sinf(radians));
        offsetY = y - 5.0f;
        offsetZ = 13.0f * cosf(radians);
        {
            float step = 0.8f;
            a = 195.0f + angle;
            if (a >= 360.0f) {
                a -= 360.0f;
            }
            yaw = 180.0f - a;
            a = angle + step;
        }
        angle = a;
        if (a >= 360.0f) {
            angle -= 360.0f;
        }
    } else {
        radius = z;
    }

    vector.x = x;
    vector.y = y;
    vector.z = z;
    if (mode == CAMERA_ORBIT) {
        vector.x += matrix[3];
        vector.y += matrix[7];
        vector.z += matrix[11];
    } else {
        C_MTXMultVec((MtxPtr)matrix, &vector, &vector);
    }
    SetEyePosition(&vector);

    if (recording == 1 && pointCount > 10) {
        float dz = matrix[11] - points[1][2];
        float dx = matrix[3] - points[1][0];
        float distance = sqrtf(dx * dx + dz * dz);
        if (distance < 100.0f) {
            DebugTextOutput(1, "stLine2 line_no1[] = {\n");
            for (int i = 1; i < pointCount; ++i) {
                DebugTextOutput(1, "\tLINE1(% 14ff, % 14ff, % 14ff),\n", points[i][0],
                                points[i][1], points[i][2]);
            }
            DebugTextOutput(1, "\tLINE_END(%d),\n", pointCount - 1);
            DebugTextOutput(1, "};\n");
            DebugTextOutput(1, "\n");
            recording = 0;
        }
    }
    if (recording == 1) {
        float dx = matrix[3] - points[pointCount - 1][0];
        float dz = matrix[11] - points[pointCount - 1][2];
        float distance = sqrtf(dx * dx + dz * dz);
        if (pointCount < 1024 && distance >= 100.0f) {
            points[pointCount][0] = matrix[3];
            points[pointCount][1] = matrix[7];
            points[pointCount][2] = matrix[11];
            ++pointCount;
        }
    } else {
        points[0][0] = matrix[3];
        points[1][1] = matrix[3];
        points[2][2] = matrix[3];
    }
    return 1;
}

/* Sets the CObj's view matrix directly (and marks it user-set). */
int clCamera::SetViewMatrix(float (*matrix)[4]) {
    if (archive == 0) {
        return 0;
    }
    HSD_CObj *camera = cobj;
    if (camera == 0) {
        __assert("cobj.h", 0x1A2, "cobj");
    }
    camera->flags |= 0x80000002;
    PSMTXCopy(matrix, camera->view_mtx);
    return 1;
}

int clCamera::SetEyePosition(const Vec *value) {
    if (archive == 0) {
        return 0;
    }
    HSD_CObjSetEyePosition(cobj, (Vec *)value);
    return 1;
}

int clCamera::SetInterest(const Vec *value) {
    if (archive == 0) {
        return 0;
    }
    HSD_CObjSetInterest(cobj, (Vec *)value);
    return 1;
}

/* Sets the CObj's fov and aspect and rebuilds the frustum (perspective
 * cameras only; others print a warning). */
int clCamera::SetPerspective(float fov, float aspectIn) {
    if (archive == 0) {
        return 0;
    }
    HSD_CObjSetPerspective(cobj, fov, aspectIn);
    BuildFrustum();
    return 1;
}

void clCamera::GetPerspective(float *fov, float *aspect) {
    if (archive != 0) {
        HSD_CObjGetPerspective(cobj, fov, aspect);
    }
}

/* (x, y, z) through the CObj's viewing matrix; any out pointer may be 0. */
void clCamera::UnprojectPoint(float x, float y, float z, float *outX, float *outY, float *outZ) {
    Mtx matrix;
    Vec vector;
    MtxPtr source;

    if (archive == 0) {
        source = 0;
    } else {
        source = HSD_CObjGetViewingMtxPtr(cobj);
    }
    PSMTXCopy(source, matrix);
    vector.x = x;
    vector.y = y;
    vector.z = z;
    PSMTXMultVec(matrix, &vector, &vector);
    if (outX != 0) {
        *outX = vector.x;
    }
    if (outY != 0) {
        *outY = vector.y;
    }
    if (outZ != 0) {
        *outZ = vector.z;
    }
}

/* A world point on screen: GXProject's x, y and depth with the current
 * projection and viewport, and its z in view space. */
void clCamera::ProjectPoint(float *outX, float *outY, float *outZ, float *outDepth, float x, float y,
                            float z) {
    float projection[7];
    float viewport[6];

    GXGetProjectionv(projection);
    GXGetViewportv(viewport);
    Mtx *matrix = Scene3D_GetView(this);
    GXProject(x, y, z, *matrix, projection, viewport, outX, outY, outDepth);
    Vec point = { 0.0f, 0.0f, 0.0f };
    Vec transformed;
    point.x = x;
    point.y = y;
    point.z = z;
    HSD_CObjSetupViewingMtx(cobj);
    matrix = Scene3D_GetView(this);
    PSMTXMultVec(*matrix, &point, &transformed);
    *outZ = transformed.z;
}

/* Sets the far plane and rebuilds the frustum (perspective cameras only;
 * others print a warning). */
int clCamera::SetFarClip(float farPlane) {
    if (!archive) {
        return 0;
    }
    farClip = farPlane;
    BuildFrustum();
    return 1;
}

CameraFrustum *clCamera::GetFrustum() {
    return &frustum;
}

int clCamera::SetMode(unsigned char value) {
    mode = value;
    return 1;
}

/* One more display mode that counts as enabled, besides 1, 2 and 4. Nothing
 * in the linked program sets it. */
int g_enabledDisplayMode;

/* Profiler.cpp asks before it writes debug text to a channel. */
extern "C" unsigned char IsDisplayModeEnabled(int mode) {
    if (mode == 1) {
        return 1;
    }
    if (mode == 2) {
        return 1;
    }
    if (mode == 4) {
        return 1;
    }
    return mode == g_enabledDisplayMode;
}
