#ifndef GAME_TERRAIN_H
#define GAME_TERRAIN_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Vec3f;

#ifdef __cplusplus
extern "C" {
#endif

void Collision_SetGlobalData(void *, int);
unsigned char Terrain_GetGroundHeight(float *pos, float *outHeight, float *outNormal, unsigned int *outAttr);
unsigned char Terrain_GetGroundHeightWithPenetration(struct Vec3f *pos, float *out, void *a, void *b, float range);
unsigned char Terrain_RaycastWall(float *from, float *to, float *outPos, float *outNormal);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TERRAIN_H */
