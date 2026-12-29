#ifndef GAME_TYPES_CLCSPARTSRESULTRANK_H
#define GAME_TYPES_CLCSPARTSRESULTRANK_H

#include "game/CSParts.h"

/* The finishing-rank badge of the GP result screen (game/CSPartsResultRank.cpp,
 * used by clCSResultGP). Include "game/CSParts.h" first. */
struct clCSPartsResultRank : clCSParts {
    int slot;
    int cup;
    int mode;

    clCSPartsResultRank();
    virtual ~clCSPartsResultRank();
};

#endif /* GAME_TYPES_CLCSPARTSRESULTRANK_H */
