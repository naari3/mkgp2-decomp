#ifndef GAME_CLENEMYTHINK_H
#define GAME_CLENEMYTHINK_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/KartDriver.h"
#include "game/types/clEnemyThink.h"

#ifdef __cplusplus
extern "C" {
#endif

int AI_GetItemType(struct clEnemyThink *self);
int AI_GetWaypointIndex(struct clEnemyThink *self);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "game/types/clEnemyThink.h"
extern "C" {
#endif
/* Methods of clEnemyThink (C++ calls the members), by the C names their symbols
 * keep: the C units call these. */
void *AI_GetCollidedObject(struct clEnemyThink *self);
float AI_GetMatrixYaw(struct clEnemyThink *self);
int AI_GetPathId(clEnemyThink *);
void *AI_GetPosition(struct clEnemyThink *self);
float AI_GetYaw(struct clEnemyThink *self);
float AI_GetYawF(struct clEnemyThink *self);
unsigned char AI_HasItem(struct clEnemyThink *);
unsigned char AI_HasItemBoxHit(struct clEnemyThink *);
unsigned char AI_IsItemIdle(struct clEnemyThink *);
void AI_PickRunChance(clEnemyThink *);
void AI_Render(struct clEnemyThink *self, int arg);
void AI_SetAvoidance(clEnemyThink *, unsigned char);
void AI_SetItemBoxHit(struct clEnemyThink *self, unsigned char v);
void AI_SetItemRestore(struct clEnemyThink *self, int enable);
void AI_SetMatrixYaw(struct clEnemyThink *self, float v);
void AI_SetPosition(struct clEnemyThink *self, float *pos);
void AI_SetYaw(struct clEnemyThink *self, float v);
void AI_SetItemTarget(struct clEnemyThink *, void *);
KartDriver *AI_GetDriver(struct clEnemyThink *);
void KartController_SetTargetSpeed(struct clEnemyThink *self, float min, float max);
void KartController_TimedUpdate(struct clEnemyThink *self);
#ifdef __cplusplus
}
#endif

#endif /* GAME_CLENEMYTHINK_H */
