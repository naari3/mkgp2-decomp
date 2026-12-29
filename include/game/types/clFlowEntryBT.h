#ifndef GAME_TYPES_CLFLOWENTRYBT_H
#define GAME_TYPES_CLFLOWENTRYBT_H

#include "game/types/clFlowProcess.h"
#include <dolphin/os/OSTime.h>

struct Sprite
;struct ChoicePanel;

struct clFlowEntryBT : clFlowProcess {
    int peerCount;
    unsigned char waiting;
    unsigned char active;
    unsigned char finished;
    unsigned char takeCard;
    float sync;
    OSTime startTime;
    int state;
    Sprite *icon;
    Sprite *fade;
    ChoicePanel *dialog;
    clFlowEntryBT();
    virtual ~clFlowEntryBT();
    virtual int Update();
    virtual void Draw();
    int Step();
};

#endif
