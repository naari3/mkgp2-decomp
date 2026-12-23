#ifndef GAME_TYPES_CLCSPARTSRESULTTIMENUM_H
#define GAME_TYPES_CLCSPARTSRESULTTIMENUM_H

/* clCSPartsResultTimeNum (game/CSPartsResultTimeNum.cpp): one digit of the
 * time attack clock on the result screen, a clCSParts whose two animation
 * nodes show sprite `res`. */
#include "game/CSParts.h"

struct clCSPartsResultTimeNum : clCSParts {
    clCSPartsResultTimeNum(int res);
    virtual ~clCSPartsResultTimeNum();
};

#endif /* GAME_TYPES_CLCSPARTSRESULTTIMENUM_H */
