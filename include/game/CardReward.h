#ifndef GAME_CARD_REWARD_H
#define GAME_CARD_REWARD_H

/*
 * game/CardReward.cpp: pick the item a card earns (a cup round's reward,
 * a coin milestone's character item) and read the pick back.
 */

#include "game/CardTrack.h"

#ifdef __cplusplus
extern "C" {
#endif

/* A packed player card (card_pack). */
typedef unsigned char CardRow[CARD_TRACK_BYTES];

int CardReward_GetPicked(void);
int CardReward_PickForCharacter(int chara);
int CardReward_GetItem(void);
int CardReward_Pick(int cup, int round);
void CardReward_RollRandomItem(void);
/* The items every one of the up to four cards has; an entry of 0 is no card. */
int CardSnapshot_ResolveCommonItems(CardRow **cards);

#ifdef __cplusplus
}
#endif

#endif
