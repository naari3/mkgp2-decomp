#ifndef GAME_TYPES_CLFLOWFIGURE_H
#define GAME_TYPES_CLFLOWFIGURE_H

#include "game/types/clFlowProcess.h"
#include "game/os_time.h"

struct Sprite;

struct clFlowFigure : clFlowProcess {
    unsigned char pad_4;
    signed char peerCount;
    unsigned char phase;
    char pad_7;
    float syncValue;
    float coins;
    int unused10;
    char pad_14[4];
    OSTime startTime;
    Sprite *sprites[5];

    clFlowFigure();
    virtual ~clFlowFigure();
    virtual int Update();
    virtual void Draw();
};

#endif
