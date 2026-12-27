#ifndef GAME_TERRAIN_H
#define GAME_TERRAIN_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/TerrainGrid.h"

struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

extern CollisionGlobals g_collisionData;

void Collision_SetGlobalData(void *grid, int arg);
unsigned char Terrain_GetGroundHeight(struct Vec *pos, float *outHeight, struct Vec *outNormal, unsigned int *outAttr);
unsigned char Terrain_GetGroundHeightWithPenetration(struct Vec *pos, float *outHeight, struct Vec *outNormal, unsigned int *outAttr, float penetration);
unsigned char Terrain_RaycastWall(const struct Vec *from, const struct Vec *to, struct Vec *outPos, struct Vec *outNormal);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TERRAIN_H */
