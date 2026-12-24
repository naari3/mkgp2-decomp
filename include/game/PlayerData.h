#ifndef GAME_PLAYERDATA_H
#define GAME_PLAYERDATA_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct PlayerData;

#ifdef __cplusplus
extern "C" {
#endif

int GetCoinMilage(struct PlayerData *playerData);
unsigned char PlayerData_HasItem(struct PlayerData *pd, int item, int flag);
int PlayerData_ResolveUnlockedIdByIndex(struct PlayerData *playerData, int index);

#ifdef __cplusplus
}
#endif

#endif /* GAME_PLAYERDATA_H */
