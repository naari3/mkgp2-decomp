#ifndef GAME_PHYSICS_COLLISION_PRIVATE_H
#define GAME_PHYSICS_COLLISION_PRIVATE_H

/* Declarations the kart physics units share. */
#include "game/types/Vec3c.h"
#include "game/types/CollisionObject.h"

extern "C" {
extern const Vec g_enemyRunGroundCorners[4];
extern struct clEnemyThink *g_enemyThinks[];
extern struct clObjCollChecker *g_objCollChecker;
struct clCarObject *GetPlayerCarBySlot(int slot);
void Mtx4x4_TransposeTo4x3(const void *, void *);
void HSD_MtxGetRotation(const void *, void *);
#include "game/clObjCollChecker.h"
#include "game/types/mtx_fns.h"
double atan2(double, double);
struct KartDriver;
#include "game/KartItem.h"
double cos(double);
double sin(double);
}
#endif
