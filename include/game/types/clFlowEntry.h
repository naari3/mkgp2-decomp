#ifndef GAME_TYPES_CLFLOWENTRY_H
#define GAME_TYPES_CLFLOWENTRY_H

#include "game/types/clFlowProcess.h"

struct ChoicePanel;

class clFlowEntry : public clFlowProcess {
public:
    virtual ~clFlowEntry();
    virtual int Update();
    virtual void Draw();
    int Poll();
    clFlowEntry();
    unsigned char done, cardMode, cardDone, clean;
    int peers; float timeLeft; int next;
    void *sprite, *fade;
    ChoicePanel *card;
};

#endif
