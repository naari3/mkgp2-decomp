#ifndef GAME_THINKBOXCREATE_H
#define GAME_THINKBOXCREATE_H

#include "game/AIItemSlot.h"
#include "game/types/AIPairRecord.h"

extern "C" {

float PseudoRandom_Next(void);
int PseudoRandom_NextIndex(void);
}

extern "C" {
struct PathManager;
extern struct PathManager *g_pathSystem;
extern AIItemSlot g_aiItemSlots[8];     /* one per kart: the item the AI holds and aims */
extern AIPairRecord g_aiPairRecords[8];
}

#endif /* GAME_THINKBOXCREATE_H */
