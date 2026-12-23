#ifndef GAME_SCENE3D_H
#define GAME_SCENE3D_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct clCamera;
struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

void CObj_ApplyViewport(void *cam, const void *v);
void CObj_GetEyePosition(void *cam, void *out);
void CObj_GetInterest(void *cam, void *out);
float *CObj_GetProjMatrix_Cached(void *);
void *CObj_GetViewMatrix_Cached(void *);
void CObj_LoadIntoGX(void *cam, const void *v);
void CObj_UpdatePerspParam(void *cam, float fovy);
void Scene3D_GetCameraPos(void *scene, float *a, float *b);
void Scene3D_SetupProjection(void *scene, float a, float b);
void clCamera_DebugDraw(struct clCamera *cam);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SCENE3D_H */
