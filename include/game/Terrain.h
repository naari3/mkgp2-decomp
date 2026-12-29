#ifndef GAME_TERRAIN_H
#define GAME_TERRAIN_H

#include "game/types/TerrainGrid.h"

struct Vec;

unsigned char Terrain_GetGroundHeight(const Vec *pos, float *outHeight, Vec *outNormal = 0, unsigned int *outAttr = 0);
unsigned char Terrain_GetGroundHeightWithPenetration(const Vec *pos, float *outHeight, Vec *outNormal, unsigned int *outAttr, float penetration);
unsigned char Terrain_RaycastWall(const Vec *from, const Vec *to, Vec *outPos, Vec *outNormal);
extern "C" {

extern CollisionGlobals g_collisionData;

void Collision_SetGlobalData(void *grid, int arg);

}

#endif /* GAME_TERRAIN_H */
