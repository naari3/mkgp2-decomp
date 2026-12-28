#ifndef GAME_PHYSICS_COLLISION_PRIVATE_H
#define GAME_PHYSICS_COLLISION_PRIVATE_H

#include "game/Mtx4x4_TransposeTo4x3.h"
#include "game/types/math_fns.h"
#include "game/types/Vec3c.h"
#include "game/types/CollisionObject.h"
#include "game/clObjCollChecker.h"
#include "game/types/mtx_fns.h"
#include "game/KartItem.h"

/* Declarations the kart physics units share. */

extern "C" {
extern struct clEnemyThink *g_enemyThinks[];
extern struct clObjCollChecker *g_objCollChecker;
struct clCarObject *GetPlayerCarBySlot(int slot);
void HSD_MtxGetRotation(const void *, void *);
struct KartDriver;
double cos(double);
double sin(double);
}
#endif
