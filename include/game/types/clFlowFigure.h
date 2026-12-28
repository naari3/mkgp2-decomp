#ifndef GAME_TYPES_CLFLOWFIGURE_H
#define GAME_TYPES_CLFLOWFIGURE_H

#include "game/types/clFlowProcess.h"
#include "game/os_time.h"

struct Sprite;

struct clFlowFigure : clFlowProcess {
    unsigned char pad_4;
    signed char peerCount;
    signed char inputDelay; /* frames before the menu button counts */
    float syncValue;        /* the sync countdown; at 0 the flow returns to the title */
    float coins;            /* coin count seen last frame */
    int next;               /* the flow chosen, -1 while waiting */
    OSTime startTime;
    Sprite *sprites[5];

    clFlowFigure();
    virtual ~clFlowFigure();
    virtual int Update();
    virtual void Draw();
    int PollJoin();  /* the menu button / coin check that picks next */
};

#endif
