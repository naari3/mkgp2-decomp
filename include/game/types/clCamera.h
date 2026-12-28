#ifndef GAME_TYPES_CLCAMERA_H
#define GAME_TYPES_CLCAMERA_H

struct HSDObj;
struct HSD_CObj;
#include "game/types/CameraFrustum.h"
#include "game/types/Scene3DDesc.h"


/* clCamera::mode (SetMode): CObj_LinePath_Step keeps the camera behind the
 * kart, or circles it once the race is over. */
enum clCameraMode {
    CAMERA_FOLLOW = 0,
    CAMERA_ORBIT = 1
};

struct clCamera {
    virtual ~clCamera();
    virtual unsigned char Ready();
    virtual void Render();
    void DebugFlush();
    clCamera(const char *name);
    /* Scene3D.c; linked under their C names (CObj_*, Scene3D_SetPerspective,
     * Scene3D_GetPerspective). The names are guesses from those. */
    float (*GetViewMatrix_Cached())[4];
    float (*GetProjMatrix_Cached())[4];
    int GetEyePosition(void *output);
    int GetInterest(void *output);
    int LinePath_Step(float *matrix, float height, float y, float z);
    int SetViewMatrix(const void *matrix);
    int SetEyePosition(const void *value);
    int SetMode(unsigned char value);
    int SetInterest(const void *value);
    int SetPerspective(float fov, float aspect);
    void GetPerspective(float *fov, float *aspect);
    void UnprojectPoint(float x, float y, float z, float *outX, float *outY, float *outZ);
    void ProjectPoint(float *outX, float *outY, float *outZ, float *outDepth, float x, float y, float z);
    int SetFarClip(float farPlane);
    struct HSD_CObj *cobj; /* 0x04 */
    unsigned char recording; /* 0x08: CObj_LinePath_Step records the kart's path into points */
    unsigned char flag9; /* 0x09 */
    unsigned char mode; /* 0x0A: clCameraMode */
    float angle; /* 0x0C: degrees around the kart in CAMERA_ORBIT */
    float radius; /* 0x10 */
    float offsetX, offsetY, offsetZ; /* 0x14 JyugemuFlag::Update adds these to the kart's position */
    float yaw;                       /* 0x20 and turns the flag by this */
    int pointCount; /* 0x24: points recorded */
    struct clRom *archive; /* 0x28: nonzero once the scene is loaded; the C helpers test it */
    Scene3DDesc *desc; /* 0x2C */
    unsigned char pad30[0x4];
    float points[1024][3]; /* 0x34: the recorded path (x, y, z) */
    CameraFrustum frustum; /* 0x3034 */
    float nearClip; /* 0x307C */
    float farClip; /* 0x3080 */
};

#endif
