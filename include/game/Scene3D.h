#ifndef GAME_SCENE3D_H
#define GAME_SCENE3D_H

#include "game/types/clCamera.h"

/* The camera functions of Scene3D.c, as they are defined there. The
 * outputs written through `void *` are Vec-shaped (three floats). */

struct clCamera;

#ifdef __cplusplus
extern "C" {
#endif

/* Both return the camera object's matrix (an Mtx), or 0 before load. */
void clCamera_DebugDraw(struct clCamera *cam);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SCENE3D_H */
