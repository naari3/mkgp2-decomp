#ifndef GAME_TYPES_TERRAINCELL_H
#define GAME_TYPES_TERRAINCELL_H

#include "game/types/TerrainTri.h"

/* A wall segment of a collision cell: its XZ bounds and end points. */
struct TerrainWall {
    float minX;
    float minZ;
    float maxX;
    float maxZ;
    float x0;
    float z0;
    float x1;
    float z1;
};

struct TerrainCell {
    TerrainTri *tris;
    int triCount;
    TerrainWall *walls;
    int wallCount;
};

#endif /* GAME_TYPES_TERRAINCELL_H */
