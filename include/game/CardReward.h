#ifndef GAME_CARD_REWARD_H
#define GAME_CARD_REWARD_H

/*
 * game/CardReward.cpp: pick the item a card earns (a cup round's reward,
 * a coin milestone's character item) and read the pick back.
 */

#ifdef __cplusplus
extern "C" {
#endif

int CardReward_GetPicked(void);
int CardReward_PickForCategory(int character);
int CardReward_GetItem(void);
int CardReward_Pick(int course, int stage);
void CardReward_RollRandomItem(void);

#ifdef __cplusplus
}
#endif

#endif
