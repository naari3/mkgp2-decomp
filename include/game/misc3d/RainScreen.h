#ifndef GAME_MISC3D_RAINSCREEN_H
#define GAME_MISC3D_RAINSCREEN_H

/* game/misc3d/RainScreen.cpp: the rain overlay that clDKRain draws in front
 * of the camera (mapeffect/Cave16ACtor.cpp). The caller passes the camera's
 * frustum (CObj_GetLineBufferPtr) as void * and the view matrix as float *,
 * so RainScreen.cpp (CameraFrustum *, a 3x4 matrix) keeps its own definitions.
 * The class is game/types/RainScreen.h. */

#include "game/types/RainScreen.h"

#ifdef __cplusplus
extern "C" {
#endif

void RainScreen_Draw(RainScreen *self);
void RainScreen_Update(RainScreen *self, void *cam, float *view);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MISC3D_RAINSCREEN_H */
