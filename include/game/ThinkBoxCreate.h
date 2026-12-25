#ifndef GAME_THINKBOXCREATE_H
#define GAME_THINKBOXCREATE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


struct AISystem;

#ifdef __cplusplus
extern "C" {
#endif

void AISystem_RenderAll(void *p, int flag);
void RankingMgr_UpdatePositions(struct AISystem *self);

float PseudoRandom_Next(void);
int PseudoRandom_NextIndex(void);
#ifdef __cplusplus
}
#endif

#include "game/types/AIItemSlot.h"
#include "game/types/AIPairRecord.h"

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
struct PathManager;
extern struct PathManager *g_pathSystem;
extern AIItemSlot g_aiItemSlots[8];     /* one per kart: the item the AI holds and aims */
extern AIPairRecord g_aiPairRecords[8];
#ifdef __cplusplus
}
#endif

#endif /* GAME_THINKBOXCREATE_H */
