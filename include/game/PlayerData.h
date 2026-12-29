#ifndef GAME_PLAYERDATA_H
#define GAME_PLAYERDATA_H

/* game/card2.cpp, the player record: the functions other units call and
 * the card field tables. The class is game/types/PlayerData.h. */

#include "game/types/BitpackEntry.h"

struct PlayerData;

extern "C" {

int GetCoinMilage(struct PlayerData *p);
int PlayerData_ResolveUnlockedIdByIndex(struct PlayerData *self, int idx);

/* The card record schemas: the version header and the 0x49 fields of the
 * whole record (card2.cpp packs and unpacks the card with them). */
extern BitpackEntry g_cardVersionBitFields[3];
extern BitpackEntry g_cardFieldLayout[73];

}

#endif /* GAME_PLAYERDATA_H */
