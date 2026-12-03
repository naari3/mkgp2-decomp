#ifndef GAME_TYPES_CLCGAME_H
#define GAME_TYPES_CLCGAME_H

#include "game/types/clJobRunner.h"

/* Base of the mini-games (clCGameDN, clCGameKP, clCGameRB, ...). Its
 * destructor is the key function and Update and Draw are empty; all three
 * are in MiniGame.c. The float at 0x4 is only ever cleared by the
 * constructor. */
struct clCGame : clJobRunner {
    float x4;
    clCGame() { x4 = 0.0f; }
    virtual ~clCGame();
    virtual int Update();
    virtual void Draw();
};

#endif /* GAME_TYPES_CLCGAME_H */
