#ifndef GAME_CARD_REWARD_H
#define GAME_CARD_REWARD_H

/*
 * game/CardReward.cpp: pick the item a card earns (a cup round's reward,
 * a coin milestone's character item) and read the pick back.
 */

#include "game/CardTrack.h"

extern "C" {

/* A packed player card (card_pack). */
typedef unsigned char CardRow[CARD_TRACK_BYTES];

/* The item CardReward_PickForCharacter chose last, -1 for none. */
int CardReward_GetPicked(void);
/* An item the player does not have yet for character chara: the star first,
 * then one of the character's five, then any of the 65; -1 when all are
 * owned or chara is out of range. */
int CardReward_PickForCharacter(int chara);
/* The item CardReward_Pick chose last; 0 without a card reader. */
int CardReward_GetItem(void);
/* The item a race at cup and round (0..7, 4.. the reverse rounds) earns:
 * the round's own item the first time, otherwise mostly the one
 * CardReward_RollRandomItem rolled (-1 when it found none); 0 for no reward
 * or without a card reader. Kept for CardReward_GetItem. */
int CardReward_Pick(int cup, int round);
/* Rolls this race's random reward (g_cardRewardRandomItem) from the table
 * for the class and round, and g_cardRewardCommonItems from
 * CardSnapshot_ResolveCommonItems on this player's card alone. */
void CardReward_RollRandomItem(void);
/* One reward item for the up to four cards (an entry of 0 is no card): from
 * the list for the front rounds or the URA rounds (g_roundIndex 4 and up),
 * the item the fewest cards already have, as long as not all of them do.
 * Cards that hold every item are left out. -1 when no card lacks one, 0
 * without a card reader. */
int CardSnapshot_ResolveCommonItems(CardRow **cards);

}

#endif
