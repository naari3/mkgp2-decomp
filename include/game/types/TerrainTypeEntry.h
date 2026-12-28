#ifndef GAME_TYPES_TERRAINTYPEENTRY_H
#define GAME_TYPES_TERRAINTYPEENTRY_H

/* A row of g_terrainTypeTable: flags with any of mask set are terrain id. */
typedef struct TerrainTypeEntry {
    unsigned int mask;  /* TerrainFlag bits */
    signed char id;     /* enum TerrainType */
} TerrainTypeEntry;

#endif /* GAME_TYPES_TERRAINTYPEENTRY_H */
