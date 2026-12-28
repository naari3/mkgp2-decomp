#ifndef GAME_CUPRANKINLINE_H
#define GAME_CUPRANKINLINE_H

#include "game/GameIds.h"

/* The column of a cup in PlayerData::cupRank: a challenge cup shares the
 * column of its normal cup. */
static inline void ToCupRankColumn(int &cup) {
    if (cup >= CUP_MR_CHALLENGE) {
        cup -= CUP_MR_CHALLENGE;
    } else {
        cup -= CUP_MR;
    }
}

#endif /* GAME_CUPRANKINLINE_H */
