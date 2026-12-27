#ifndef GAME_CLENEMYTHINK_H
#define GAME_CLENEMYTHINK_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/KartDriver.h"
#include "game/types/clEnemyThink.h"

#ifdef __cplusplus
extern "C" {
#endif

int AI_GetCollidedObject(struct clEnemyThink *);
int AI_GetItemType(struct clEnemyThink *);
int AI_GetWaypointIndex(struct clEnemyThink *);
float AI_GetMatrixYaw(struct clEnemyThink *);
int AI_GetPathId(clEnemyThink *);
void *AI_GetPosition(struct clEnemyThink *self);
float AI_GetYaw(struct clEnemyThink *);
float AI_GetYawF(struct clEnemyThink *);
unsigned char AI_HasItem(struct clEnemyThink *);
unsigned char AI_HasItemBoxHit(struct clEnemyThink *);
unsigned char AI_IsItemIdle(struct clEnemyThink *);
void AI_PickRunChance(clEnemyThink *);
void AI_Render(struct clEnemyThink *kart, int arg);
void AI_SetAvoidance(clEnemyThink *, unsigned char);
void AI_SetItemBoxHit(struct clEnemyThink *self, unsigned char v);
void AI_SetItemRestore(struct clEnemyThink *kart, int v);
void AI_SetMatrixYaw(struct clEnemyThink *kart, float v);
void AI_SetPosition(struct clEnemyThink *self, float *pos);
void AI_SetYaw(struct clEnemyThink *kart, float v);
void AI_SetItemTarget(struct clEnemyThink *, void *);
KartDriver *KartController_GetRenderObj(struct clEnemyThink *);
void KartController_SetTargetSpeed(struct clEnemyThink *kart, float min, float max);
void KartController_TimedUpdate(struct clEnemyThink *kart);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLENEMYTHINK_H */
