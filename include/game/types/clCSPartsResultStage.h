#ifndef GAME_TYPES_CLCSPARTSRESULTSTAGE_H
#define GAME_TYPES_CLCSPARTSRESULTSTAGE_H

/* clCSPartsResultStage (game/CSPartsResultStage.cpp): the stage banner of the
 * result screen (cup and round for the current game mode). */
#include "game/CSParts.h"

struct clCSPartsResultStage : clCSParts {
    int mode;
    int cup;
    int longRound;

    clCSPartsResultStage();
    virtual ~clCSPartsResultStage();
};

#endif /* GAME_TYPES_CLCSPARTSRESULTSTAGE_H */
