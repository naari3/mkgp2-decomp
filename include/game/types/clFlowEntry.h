#ifndef GAME_TYPES_CLFLOWENTRY_H
#define GAME_TYPES_CLFLOWENTRY_H

#include "game/types/clFlowProcess.h"

struct ChoicePanel;
struct Sprite;

/* The entry step of the game flow (clFlowEntry.cpp). */
class clFlowEntry : public clFlowProcess {
public:
    virtual ~clFlowEntry();
    virtual int Update();
    virtual void Draw();
    int Poll();
    clFlowEntry();
    unsigned char done, cardMode, cardDone, clean;
    int peers; float timeLeft; int next;
    Sprite *sprite, *fade;
    ChoicePanel *choice; /* the yes / no prompt of card mode */
};

#endif
