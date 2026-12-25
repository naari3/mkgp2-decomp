#ifndef GAME_CLENEMYRUNINTERFACE_H
#define GAME_CLENEMYRUNINTERFACE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/clEnemyRunInterface.h"
struct AIPosition;
struct KCMatrix;

#ifdef __cplusplus
extern "C" {
#endif

unsigned int EnemyRun_GetWaypointIndex(clEnemyRunInterface *ctx);
struct KCMatrix *PhysicsState_GetOrientMatrixPtr(clEnemyRunInterface *);
struct AIPosition *PhysicsState_GetPositionPtr(clEnemyRunInterface *);
void PhysicsState_RenewLine(clEnemyRunInterface *);
void KartPhysics_UpdateSmoothing(clEnemyRunInterface *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLENEMYRUNINTERFACE_H */
