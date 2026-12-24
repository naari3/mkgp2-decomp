#ifndef GAME_TERRAIN_H
#define GAME_TERRAIN_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

void Collision_SetGlobalData(void *, int);
unsigned char Terrain_GetGroundHeight(struct Vec *pos, float *outHeight, struct Vec *outNormal, unsigned int *outAttr);
unsigned char Terrain_GetGroundHeightWithPenetration(struct Vec *pos, float *outHeight, struct Vec *outNormal, unsigned int *outAttr, float penetration);
unsigned char Terrain_RaycastWall(const struct Vec *from, const struct Vec *to, struct Vec *outPos, struct Vec *outNormal);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TERRAIN_H */
