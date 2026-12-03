#ifndef GAME_COMMON_REWARD_PICKER_PRIVATE_H
#define GAME_COMMON_REWARD_PICKER_PRIVATE_H
#include "game/types/PlayerData.h"
extern "C" {
extern PlayerData g_playerData;
extern int lbl_806D02E4;
extern int g_cardRewardCategoryItems[65];
unsigned char PlayerData_HasItem(PlayerData *, int, int);
int Rand15(void);
int WrapInRange(int, int, int);
int CardReward_PickForCategory(int);
}
#endif
