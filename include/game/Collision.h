#ifndef GAME_COLLISION_H
#define GAME_COLLISION_H

/* Sphere/box collision objects and their manager (0x80207E3C..0x80209330). */

#include "game/types/Vec.h"
typedef float Mtx[3][4];

extern "C" {
#include "game/types/mtx_fns.h"
}

#include "game/types/CollisionObject.h"

#endif
