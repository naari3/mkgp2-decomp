#ifndef GAME_TYPES_TERRAINSAMPLE_H
#define GAME_TYPES_TERRAINSAMPLE_H

#include "game/types/TerrainCell.h"

/* A position on the collision grid and what TerrainStepper::FindTriangleAtPosition
 * found there. */
typedef struct TerrainSample {
    TerrainCell *cell;
    TerrainTri *triangle;
    float x;
    float y;
    float z;
    unsigned char onTriangle;
    unsigned char pad_15[3];
} TerrainSample;

#endif /* GAME_TYPES_TERRAINSAMPLE_H */
