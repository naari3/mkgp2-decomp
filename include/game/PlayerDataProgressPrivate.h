#ifndef PLAYER_DATA_PROGRESS_PRIVATE_H
#define PLAYER_DATA_PROGRESS_PRIVATE_H

#include "game/GameIds.h"
#include "game/types/RoundResult.h"
#include "game/types/PlayerData.h"

/* The course globals and CupRank, the player's rank in a cup and cc class;
 * a challenge cup (9..16) reads the slot of its cup (1..8). */
extern int g_cupId, g_reverseRoundFlag, g_longRoundFlag;
extern enum CcClass g_ccClass;

static inline int CupRank(PlayerData *p, int cc, int cup) {
    if (cc < 0 || cc > 2) return 0;
    if (cup < 1 || cup >= 17) return 0;
    if (cup >= 9) cup -= 9; else cup -= 1;
    return p->cupRank[cc][cup];
}
#endif
