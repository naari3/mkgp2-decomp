#ifndef GAME_TYPES_TERRAINGRID_H
#define GAME_TYPES_TERRAINGRID_H

#include "game/types/TerrainCell.h"

struct TerrainGrid {
    int width;
    int height;
    float cellWidth;
    float cellDepth;
    unsigned char pad_10[0x10];
    float offsetX;
    float offsetZ;
    TerrainCell *cells;
    int Index(int row, int col) { return row * width + col; }
};

/* What Collision_SetGlobalData stores for the course: the grid and its
 * second argument (0 from every caller; nothing reads it). Terrain.cpp defines
 * the object. */
struct CollisionGlobals {
    TerrainGrid *grid;
    int arg;
};

#endif /* GAME_TYPES_TERRAINGRID_H */
