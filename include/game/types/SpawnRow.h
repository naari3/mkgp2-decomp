#ifndef GAME_TYPES_SPAWNROW_H
#define GAME_TYPES_SPAWNROW_H

enum SpawnRowFlag {
    SPAWN_ON_GROUND = 1, /* no height: the object drops to the ground */
    SPAWN_END = 2        /* the row after the last */
};

struct clItemBox;

/* One row of a placement table: item boxes (clItemBoxManager), coins
 * (CoinSystem_Init), the banana field and the Nokonoko troop. Every table
 * ends with a row SpawnRow::IsEnd (game/ItemBoxSpawn.cpp) accepts: */
typedef struct SpawnRow {
    float x, y, z;
    unsigned int flags;

    clItemBox *CreateItemBox() const;
    unsigned char IsEnd() const;
} SpawnRow;

#endif /* GAME_TYPES_SPAWNROW_H */
