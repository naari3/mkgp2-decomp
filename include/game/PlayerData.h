#ifndef GAME_PLAYERDATA_H
#define GAME_PLAYERDATA_H

/* game/card2.cpp, the player record: the functions other units call and
 * the card field tables. The class is game/types/PlayerData.h. */

#include "game/types/BitpackEntry.h"

struct PlayerData;

extern "C" {

int GetCoinMilage(struct PlayerData *playerData);
void AddCoinMilage(struct PlayerData *p, int coins); /* capped at 99999 */
unsigned char PlayerData_HasItem(struct PlayerData *pd, int id, unsigned char aliases);
int PlayerData_ResolveUnlockedIdByIndex(struct PlayerData *pd, int idx);
void PlayerData_SetLastKart(struct PlayerData *p, int kart); /* lastKart, 0 outside 0..3 */

/* The card record schemas: the version header and the 0x49 fields of the
 * whole record (PlayerDataCard.cpp packs and unpacks the card with them). */
extern BitpackEntry g_cardVersionBitFields[3];
extern BitpackEntry g_cardFieldLayout[73];

}

#endif /* GAME_PLAYERDATA_H */
