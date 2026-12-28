#ifndef GAME_SCENE3D_H
#define GAME_SCENE3D_H

#include "game/types/clCamera.h"

/* The camera functions of Scene3D.cpp, as they are defined there. The
 * outputs written through `void *` are Vec-shaped (three floats). */

struct clCamera;

extern "C" {

/* Both return the camera object's matrix (an Mtx), or 0 before load. */
void clCamera_DebugDraw(struct clCamera *cam);

}

#endif /* GAME_SCENE3D_H */
