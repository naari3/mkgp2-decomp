#ifndef GAME_TYPES_CLRESULTTYPE01_H
#define GAME_TYPES_CLRESULTTYPE01_H
#include "game/types/clResultInterface.h"
struct clResultType01 : clResultInterface {
    clResultType01();
    virtual ~clResultType01();
    virtual void Destroy() { delete this; }
    virtual void Enter(unsigned int);
    virtual void Leave(unsigned int);
};
#endif
