#ifndef GAME_ITEMBOXSPAWN_H
#define GAME_ITEMBOXSPAWN_H

#include "game/types/clItemBox.h"
#include "game/types/SpawnRow.h"

#ifdef __cplusplus
extern "C" {
#endif
clItemBox *clItemBox_FactoryCreate(const SpawnRow *entry);
unsigned char IsSpawnTableTerminator(const SpawnRow *entry);
#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMBOXSPAWN_H */
