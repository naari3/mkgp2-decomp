#ifndef GAME_SCENE3D_H
#define GAME_SCENE3D_H

#include "game/types/clCamera.h"

/* The free camera function of Scene3D.cpp that other units call. */

struct clCamera;

extern "C" {

/* Empty in this build (the debug camera drawing was left out). */
void clCamera_DebugDraw(struct clCamera *cam);

}

#endif /* GAME_SCENE3D_H */
