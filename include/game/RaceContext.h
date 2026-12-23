#ifndef GAME_RACECONTEXT_H
#define GAME_RACECONTEXT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct RaceContextSlot;

#ifdef __cplusplus
extern "C" {
#endif

void ItemObjectManager_PerFrameUpdate(void *);
struct RaceContextSlot *RaceContextSlot_GetIfAlive(struct RaceContextSlot *slots, int idx);
void RankingTable_Init(void *);

#ifdef __cplusplus
}
#endif

#endif /* GAME_RACECONTEXT_H */
