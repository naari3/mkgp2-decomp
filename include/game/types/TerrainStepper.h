#ifndef GAME_TYPES_TERRAINSTEPPER_H
#define GAME_TYPES_TERRAINSTEPPER_H

#include "game/types/TerrainSample.h"
#include "game/types/Vec3.h"

/* Walks a position across the collision grid (Terrain_RaycastWall):
 * two samples, the current one at index. A wall hit leaves the wall's
 * normal and the hit point in normal / pos (Terrain_WallSegmentTest). */
typedef struct TerrainStepper TerrainStepper;
#ifdef __cplusplus
extern "C" unsigned char Terrain_FindTriangleAtPosition(TerrainStepper *, float, float, float);
#endif
struct TerrainStepper {
    TerrainSample samples[2];
    Vec3 normal;
    Vec3 pos;
    int index;
    unsigned char pad_4C[4];
    float delta[3];
#ifdef __cplusplus

    TerrainStepper(float x, float y, float z)
    {
        index = 0;
        for (int i = 0; i < 2; i++) {
            samples[i].x = x;
            samples[i].y = y;
            samples[i].z = z;
            samples[i].cell = 0;
            samples[i].triangle = 0;
        }
        samples[index].onTriangle = Terrain_FindTriangleAtPosition(this, x, y, z);
    }

    void Advance(float x, float y, float z)
    {
        index++;
        index &= 1;
        samples[index].x = x;
        samples[index].y = y;
        samples[index].z = z;
        samples[index].onTriangle = Terrain_FindTriangleAtPosition(this, x, y, z);
    }

    ~TerrainStepper() {} /* out of line: TerrainStepper_Dtor */
#endif
};

#endif /* GAME_TYPES_TERRAINSTEPPER_H */
