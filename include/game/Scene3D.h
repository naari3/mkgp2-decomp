#ifndef GAME_SCENE3D_H
#define GAME_SCENE3D_H

/* The camera functions of Scene3D.c, as they are defined there. The
 * outputs written through `void *` are Vec-shaped (three floats). */

struct clCamera;

#ifdef __cplusplus
extern "C" {
#endif

int CObj_UpdatePerspParam(struct clCamera *self, float farPlane);
void CObj_ProjectPoint(struct clCamera *self, float *outX, float *outY,
                       float *outZ, float *outDepth, float x, float y, float z);
void CObj_UnprojectPoint(struct clCamera *self, float x, float y, float z,
                         float *outX, float *outY, float *outZ);
void Scene3D_GetCameraPos(struct clCamera *scene3d, float *fov, float *aspect);
int Scene3D_SetupProjection(struct clCamera *scene, float fov, float aspectIn);
int CObj_ApplyViewport(struct clCamera *self, const void *value);
int CObj_LoadIntoGX(struct clCamera *self, const void *value);
int CObj_SetWorldMatrix(struct clCamera *self, const void *matrix);
int CObj_GetInterest(struct clCamera *self, void *output);
int CObj_GetEyePosition(struct clCamera *self, void *output);
/* Both return the camera object's matrix (an Mtx), or 0 before load. */
float (*CObj_GetProjMatrix_Cached(struct clCamera *self))[4];
float (*CObj_GetViewMatrix_Cached(struct clCamera *self))[4];
void clCamera_DebugDraw(struct clCamera *cam);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SCENE3D_H */
