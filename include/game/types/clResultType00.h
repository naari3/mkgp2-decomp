#ifndef GAME_TYPES_CLRESULTTYPE00_H
#define GAME_TYPES_CLRESULTTYPE00_H
#include "game/types/clResultInterface.h"
#include "game/HudFlowPrivate.h"
struct clResultType00 : clResultInterface {
    clResultType00();
    virtual ~clResultType00();
    virtual void Destroy() { delete this; }
    virtual void Enter(unsigned int);
    virtual void Leave(unsigned int);
};
#endif
