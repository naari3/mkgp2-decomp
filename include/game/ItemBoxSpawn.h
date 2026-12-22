#ifndef GAME_ITEMBOXSPAWN_H
#define GAME_ITEMBOXSPAWN_H

/* One row of a course's item box table (game/ItemBoxSpawn.cpp):
 * flags bit 0 = no height (the box drops to the ground), bit 1 = end of
 * the table. */
#include "game/types/clItemBox.h"

typedef struct ItemBoxSpawnEntry {
    float x, y, z;
    unsigned int flags;
} ItemBoxSpawnEntry;

#ifdef __cplusplus
extern "C" {
#endif
clItemBox *clItemBox_FactoryCreate(const ItemBoxSpawnEntry *entry);
unsigned char IsSpawnTableTerminator(const ItemBoxSpawnEntry *entry);
#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMBOXSPAWN_H */
