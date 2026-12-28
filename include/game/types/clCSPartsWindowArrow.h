#ifndef GAME_TYPES_CLCSPARTSWINDOWARROW_H
#define GAME_TYPES_CLCSPARTSWINDOWARROW_H

/* clCSPartsWindowArrow (game/clCSPartsWindowArrow.cpp): the blinking arrow
 * (sprite 0x8CD) of the result screens' windows, a clCSParts of four
 * animation nodes. */
#include "game/CSParts.h"

/* The arrow of a result screen window (clCSPartsWindowArrow.cpp). */
struct clCSPartsWindowArrow : clCSParts {
    clCSPartsWindowArrow();
    virtual ~clCSPartsWindowArrow();
    void PlayTrack0();
    void PlayTrack1();
};

#endif /* GAME_TYPES_CLCSPARTSWINDOWARROW_H */
