#ifndef GAME_TYPES_CLFLOWFIGUREBT_H
#define GAME_TYPES_CLFLOWFIGUREBT_H

#include "game/types/clFlowProcess.h"
#include <dolphin/os/OSTime.h>

struct Sprite;

struct clFlowFigureBT : clFlowProcess {
    unsigned char unused04; /* never used */
    signed char peerCount;
    signed char role;
    signed char wait;
    float sync;
    float coins;
    int state;
    int pad14;
    OSTime startTime;
    Sprite *sprites[5];
    clFlowFigureBT();
    virtual ~clFlowFigureBT();
    virtual int Update();
    virtual void Draw();
    int Step();
    inline void CheckCoins();
};

#endif
