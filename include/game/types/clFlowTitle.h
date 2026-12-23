#ifndef GAME_TYPES_CLFLOWTITLE_H
#define GAME_TYPES_CLFLOWTITLE_H

#include "game/types/clFlowProcess.h"

struct clJobRunner;

class clFlowTitle : public clFlowProcess {
public:
    clFlowTitle();
    virtual ~clFlowTitle();
    virtual int Update();
    virtual void Draw();
    int PollEntry();
    int timer;
    int next;
    char pad_C[4];
    clJobRunner *child;  /* the attract scene (clAttract) */
};

#endif
