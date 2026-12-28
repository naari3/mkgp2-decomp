#ifndef GAME_TYPES_SPAWNROW_H
#define GAME_TYPES_SPAWNROW_H

/* One row of a placement table: item boxes (clItemBoxManager), coins
 * (CoinSystem_Init), the banana field and the Nokonoko troop. Every table
 * ends with a row SpawnRow::IsEnd (game/ItemBoxSpawn.cpp) accepts:
 * flags bit 0 = no height (the object drops to the ground), bit 1 = end of
 * the table. */
struct clItemBox;

typedef struct SpawnRow {
    float x, y, z;
    unsigned int flags;

    clItemBox *CreateItemBox() const;
    unsigned char IsEnd() const;
} SpawnRow;

#endif /* GAME_TYPES_SPAWNROW_H */
