#ifndef GAME_ITEMBOXSPAWN_H
#define GAME_ITEMBOXSPAWN_H

#include "game/types/clItemBox.h"
#include "game/types/ItemBoxSpawnEntry.h"

#ifdef __cplusplus
extern "C" {
#endif
clItemBox *clItemBox_FactoryCreate(const ItemBoxSpawnEntry *entry);
unsigned char IsSpawnTableTerminator(const ItemBoxSpawnEntry *entry);
#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMBOXSPAWN_H */
