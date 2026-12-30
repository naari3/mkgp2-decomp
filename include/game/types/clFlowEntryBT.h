#ifndef GAME_TYPES_CLFLOWENTRYBT_H
#define GAME_TYPES_CLFLOWENTRYBT_H

#include "game/types/clFlowProcess.h"
#include <dolphin/os/OSTime.h>

struct Sprite;
struct ChoicePanel;

struct clFlowEntryBT : clFlowProcess {
    int peerCount;
    unsigned char waiting;  /* 1 until no cabinet is entering any more */
    unsigned char asking;   /* the "play by yourself?" dialog is up */
    unsigned char askDone;  /* it is answered and closing */
    unsigned char takeCard; /* the card reader is in use */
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
