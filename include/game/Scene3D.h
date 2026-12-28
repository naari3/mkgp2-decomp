#ifndef GAME_SCENE3D_H
#define GAME_SCENE3D_H

/* The camera functions of Scene3D.c, as they are defined there. The
 * outputs written through `void *` are Vec-shaped (three floats). */

struct clCamera;

#ifdef __cplusplus
extern "C" {
#endif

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
