#ifndef GAME_PLAYERDATA_ISURAUNLOCKED_H
#define GAME_PLAYERDATA_ISURAUNLOCKED_H

/* PlayerData_IsUraUnlocked.cpp: whether the class cc's reverse (URA) rounds
 * are open: every cup has its fourth round cleared. */

struct PlayerData;

extern "C" {

bool PlayerData_IsUraUnlocked(const struct PlayerData *p, int cc);

}

#endif /* GAME_PLAYERDATA_ISURAUNLOCKED_H */
