#ifndef GAME_TYPES_TERRAINTRI_H
#define GAME_TYPES_TERRAINTRI_H

#include "game/types/TerrainVertex.h"

/* One course collision triangle (0x6C bytes): its XZ bounds, corners, edge
 * normals, which edges are walls and its plane. */
typedef struct TerrainTri {
    float minX;
    float minZ;
    float maxX;
    float maxZ;
    TerrainVertex verts[3];
    float edgeNormal[3][3];
    unsigned int wallEdges;
    unsigned int attr;  /* surface attribute; bit 31 = special face */
    float plane[4];
    int EdgeSide(int e, float x, float z);
    int OutsideEdges(float x, float z);
    float PlaneSide(float x, float y, float z);
} TerrainTri;

#endif /* GAME_TYPES_TERRAINTRI_H */
