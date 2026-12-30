#ifndef GAME_TYPES_CLFLOWFIGURE_H
#define GAME_TYPES_CLFLOWFIGURE_H

#include "game/types/clFlowProcess.h"
#include <dolphin/os/OSTime.h>

struct Sprite;

struct clFlowFigure : clFlowProcess {
    unsigned char pad_4;
    signed char peerCount;  /* cabinets that have joined (CountPeersWithRole(1)) */
    signed char inputDelay; /* frames before the menu button counts */
    float timeLeft;         /* the entry's seconds left (PcbSyncTable_GetMyTimeLeft); at 0 back to the title */
    float coins;            /* coin count seen last frame */
    int next;               /* the flow chosen, -1 while waiting */
    OSTime startTime;
    Sprite *background, *peerDigit; /* peerDigit: the number of linked players */
    Sprite *fade;                   /* full screen, over the last six seconds */
    Sprite *openingAnim;            /* plays once and goes */
    Sprite *skipButton;

    clFlowFigure();
    virtual ~clFlowFigure();
    virtual int Update();
    virtual void Draw();
    int PollJoin();  /* the menu button / coin check that picks next */
};

#endif
