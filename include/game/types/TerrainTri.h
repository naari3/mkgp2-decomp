#ifndef GAME_TYPES_TERRAINTRI_H
#define GAME_TYPES_TERRAINTRI_H

#include "game/types/TerrainVertex.h"
#include "game/types/Vec.h"

/* One course collision triangle (0x70 bytes): its XZ bounds, corners, edge
 * normals, which edges are walls and its plane. */
struct TerrainTri {
    float minX;
    float minZ;
    float maxX;
    float maxZ;
    TerrainVertex verts[3];
    float edgeNormal[3][3];
    unsigned int wallEdges;
    unsigned int attr;  /* surface attribute; bit 31 = special face */
    float plane[4];
    int EdgeSide(int edge, float x, float z);
    int OutsideEdges(float x, float z);
    float PlaneSide(float x, float y, float z);
    float PlaneHeight(const Vec *p);
};

#endif /* GAME_TYPES_TERRAINTRI_H */
