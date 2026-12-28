#ifndef GAME_ITEMBOXSPAWN_H
#define GAME_ITEMBOXSPAWN_H

#include "game/types/clItemBox.h"
#include "game/types/SpawnRow.h"

extern "C" {
clItemBox *clItemBox_FactoryCreate(const SpawnRow *entry);
unsigned char IsSpawnTableTerminator(const SpawnRow *entry);
}

#endif /* GAME_ITEMBOXSPAWN_H */
