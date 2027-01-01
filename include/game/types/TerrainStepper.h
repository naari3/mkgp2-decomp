#ifndef GAME_TYPES_TERRAINSTEPPER_H
#define GAME_TYPES_TERRAINSTEPPER_H

#include "game/types/TerrainSample.h"
#include "game/types/Vec.h"

/* Walks a position across the collision grid (Terrain_RaycastWall):
 * two samples, the current one at index. A wall hit leaves the wall's
 * normal and the hit point in normal / pos (WallSegmentTest). */
typedef struct TerrainStepper TerrainStepper;
struct TerrainStepper {
    TerrainSample samples[2];
    Vec normal;
    Vec pos;
    int index;
    unsigned char pad_4C[4];
    float delta[3];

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
        samples[index].onTriangle = FindTriangleAtPosition(x, y, z);
    }

    void Advance(float x, float y, float z)
    {
        index++;
        index &= 1;
        samples[index].x = x;
        samples[index].y = y;
        samples[index].z = z;
        samples[index].onTriangle = FindTriangleAtPosition(x, y, z);
    }

    ~TerrainStepper();
    unsigned char FindTriangleAtPosition(float x, float y, float z);
    unsigned char SegmentIntersection2D(float ax, float az, float bx, float bz, float cx, float cz, float dx,
                                        float dz, float *out);
    unsigned char WallSegmentTest(struct TerrainCell *list, struct TerrainSegment *seg);
    unsigned char StepAndResolve();
    void Push(float dx, float dz);
    unsigned char TriangleEdgeTest(TerrainTri *tri, const TerrainSegment &seg);
    unsigned char WallEdgeTest();
};

#endif /* GAME_TYPES_TERRAINSTEPPER_H */
