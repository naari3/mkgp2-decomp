#ifndef GAME_PHYSICS_GROUND_PRIVATE_H
#define GAME_PHYSICS_GROUND_PRIVATE_H

#include "game/PhysicsCollisionPrivate.h"
#include "game/types/Vec3c.h"
#include "game/types/Matrix44.h"
#include "game/Terrain.h"

extern "C" {
double cos(double);
double sin(double);
void QuadFrame_FromPackedCorners(float *, float *, float *);
void Mtx34_Orthonormalize(float (*m)[4]);
}

#endif
