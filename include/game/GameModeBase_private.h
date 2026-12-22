#ifndef GAME_MODE_BASE_PRIVATE_H
#define GAME_MODE_BASE_PRIVATE_H

#include "game/types/PlayerData.h"

/* A game used one play of the card: REMAIN (PlayerData::playsLeft) goes
 * down when the game mode ends, never below 0. */
static inline void PlayerData_UsePlay(PlayerData *data) {
    if (data->playsLeft > 0) {
        --data->playsLeft;
    }
}

#endif
