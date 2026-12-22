#ifndef GAME_SCENE3D_H
#define GAME_SCENE3D_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct SceneCamera;
struct Vec;
struct Vec3f;

#ifdef __cplusplus
extern "C" {
#endif

void CObj_ApplyViewport(void *cam, struct Vec *v);
void CObj_DebugVizPathFlush(void *);
void CObj_GetEyePosition(void *, struct Vec3f *);
void CObj_GetInterest(void *scene, struct Vec *v);
float *CObj_GetProjMatrix_Cached(void *);
void *CObj_GetViewMatrix_Cached(void *);
void CObj_LoadIntoGX(void *cam, struct Vec *v);
void CObj_UpdatePerspParam(clCamera *scene, float fovy);
void Scene3D_GetCameraPos(void *scene, float *a, float *b);
void Scene3D_SetupProjection(void *scene, float a, float b);
void clCamera_DebugDraw(struct SceneCamera *cam);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SCENE3D_H */
