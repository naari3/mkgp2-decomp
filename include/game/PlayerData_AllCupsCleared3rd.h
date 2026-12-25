#ifndef GAME_PLAYERDATA_ALLCUPSCLEARED3RD_H
#define GAME_PLAYERDATA_ALLCUPSCLEARED3RD_H

/* PlayerData_AllCupsCleared3rd.c: whether every cup of the class cc has been
 * finished in the top three. It returns int; most callers were compiled
 * against a byte result and use that view. Define ALLCUPSCLEARED3RD_INT
 * before including for the int view (the owner, PCBCheck and Accolade). */

struct PlayerData;

#ifdef __cplusplus
extern "C" {
#endif

#ifdef ALLCUPSCLEARED3RD_INT
int PlayerData_AllCupsCleared3rd(struct PlayerData *p, int cc);
#else
unsigned char PlayerData_AllCupsCleared3rd(struct PlayerData *p, int cc);
#endif

#ifdef __cplusplus
}
#endif

#endif /* GAME_PLAYERDATA_ALLCUPSCLEARED3RD_H */
