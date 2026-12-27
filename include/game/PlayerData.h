#ifndef GAME_PLAYERDATA_H
#define GAME_PLAYERDATA_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/BitpackEntry.h"

struct PlayerData;

#ifdef __cplusplus
extern "C" {
#endif

int GetCoinMilage(struct PlayerData *playerData);
void AddCoinMilage(struct PlayerData *p, int n);
unsigned char PlayerData_HasItem(struct PlayerData *pd, int id, int aliases);
int PlayerData_ResolveUnlockedIdByIndex(struct PlayerData *pd, int idx);
void PlayerData_SetLastKart(struct PlayerData *p, int kart); /* lastKart, 0 outside 0..3 */

/* The card record schemas: the version header and the 0x49 fields of the
 * whole record (PlayerDataCard.cpp packs and unpacks the card with them). */
extern BitpackEntry g_cardVersionBitFields[3];
extern BitpackEntry g_cardFieldLayout[73];

#ifdef __cplusplus
}
#endif

#endif /* GAME_PLAYERDATA_H */
