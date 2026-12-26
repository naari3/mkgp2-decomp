#ifndef GAME_TYPES_CLCAMERA_H
#define GAME_TYPES_CLCAMERA_H

struct HSDObj;
struct HSD_CObj;
#include "game/types/Scene3DDesc.h"

struct clCamera {
    virtual ~clCamera();
    virtual unsigned char Ready();
    virtual void Render();
    void DebugFlush();
    clCamera(const char *name);
    /* Scene3D.c; linked under their C names (CObj_*, Scene3D_SetupProjection,
     * Scene3D_GetCameraPos). The names are guesses from those. */
    float (*GetViewMatrix_Cached())[4];
    float (*GetProjMatrix_Cached())[4];
    int GetEyePosition(void *output);
    int GetInterest(void *output);
    int LinePath_Step(float *matrix, float height, float y, float z);
    int SetWorldMatrix(const void *matrix);
    int LoadIntoGX(const void *value);
    int SetMode(unsigned char value);
    int ApplyViewport(const void *value);
    int SetupProjection(float fov, float aspect);
    void GetCameraPos(float *fov, float *aspect);
    void UnprojectPoint(float x, float y, float z, float *outX, float *outY, float *outZ);
    void ProjectPoint(float *outX, float *outY, float *outZ, float *outDepth, float x, float y, float z);
    int UpdatePerspParam(float farPlane);
    struct HSD_CObj *cobj; /* 0x04 */
    unsigned char recording; /* 0x08: CObj_LinePath_Step records the kart's path into points */
    unsigned char flag9; /* 0x09 */
    unsigned char mode; /* 0x0A: 1 = circle the kart (CObj_LinePath_Step) */
    float angle; /* 0x0C: degrees around the kart in mode 1 */
    float radius; /* 0x10 */
    float offsetX, offsetY, offsetZ; /* 0x14 JyugemuFlag::Update adds these to the kart's position */
    float yaw;                       /* 0x20 and turns the flag by this */
    int pointCount; /* 0x24: points recorded */
    struct clRom *archive; /* 0x28: nonzero once the scene is loaded; the C helpers test it */
    Scene3DDesc *desc; /* 0x2C */
    unsigned char pad30[0x4];
    float points[1024][3]; /* 0x34: the recorded path (x, y, z) */
    float projection[18]; /* 0x3034: a CameraFrustum (Frustum_Build) */
    float nearClip; /* 0x307C */
    float farClip; /* 0x3080 */
};

#endif
