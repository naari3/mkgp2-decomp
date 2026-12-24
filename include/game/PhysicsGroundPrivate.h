#ifndef GAME_PHYSICS_GROUND_PRIVATE_H
#define GAME_PHYSICS_GROUND_PRIVATE_H

#include "game/PhysicsCollisionPrivate.h"
#include "game/kartmove/collision_private.h"

struct PhysicsGroundMatrix {
    float m[4][4];
    PhysicsGroundMatrix() {}
    PhysicsGroundMatrix(const PhysicsGroundMatrix &other) {
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j) m[i][j] = other.m[i][j];
    }
};

extern "C" {
void QuadFrame_FromPackedCorners(float *, float *, float *);
void Mtx34_Orthonormalize(void *);
}

#endif
