#ifndef GAME_TYPES_TERRAINTYPEENTRY_H
#define GAME_TYPES_TERRAINTYPEENTRY_H

/* A row of g_terrainTypeTable: flags with any of mask set are terrain id. */
struct TerrainTypeEntry {
    unsigned int mask;  /* TerrainFlag bits */
    signed char id;     /* enum TerrainType */
};

#endif /* GAME_TYPES_TERRAINTYPEENTRY_H */
