#ifndef GAME_TYPES_CLCGAME_H
#define GAME_TYPES_CLCGAME_H

#include "game/types/clJobRunner.h"

/* Base of the mini-games (clCGameDN, clCGameKP, clCGameRB, ...). Its
 * destructor is the key function and Update and Draw are empty; all three
 * are in clCGame.cpp. */
struct clCGame : clJobRunner {
    float brakeHoldTime; /* HandleBrakeInput: seconds of idle
                          * input, up to 4, after which the kart accelerates */
    clCGame() { brakeHoldTime = 0.0f; }
    virtual ~clCGame();
    virtual int Update();
    virtual void Draw();
    /* The challenge results, shared by the mini-games (clCGame.cpp). */
    unsigned char HandleBrakeInput(bool brake);
    void SaveResult(int coins, unsigned int won);
    int CalcResultText(unsigned char goal, int text);
    int TransitionToResult();
};

#endif /* GAME_TYPES_CLCGAME_H */
