#ifndef GAME_TYPES_CLRESULTINTERFACE_H
#define GAME_TYPES_CLRESULTINTERFACE_H

/*
 * clResultInterface (RTTI): the base of the three result flows
 * (clResultType00 GP, clResultType01 time attack, clResultType02 battle;
 * types/clResultType0N.h). It runs one result scene at a time in child:
 * Enter(state) starts the scene for a state, Leave(state) closes it and
 * picks the next. Methods in game/RaceHudDraw.cpp.
 *
 * clCardErrCheck is a private base (the card error task list), so the
 * public RTTI ancestry leaves it out, as for clMnSystem.
 */
#include "game/types/clSceneInterface.h"
#include "game/types/clCardErrCheck.h"

struct clResultInterface : clSceneInterface, private clCardErrCheck {
    clResultInterface();
    virtual ~clResultInterface();
    virtual void Destroy() = 0;
    virtual void Update();
    virtual void Draw();
    virtual void Enter(unsigned int) = 0;
    virtual void Leave(unsigned int) = 0;
    int state;                /* -1 before the first scene, 7 on a card eject */
    clSceneInterface *child;  /* the running result scene */
};

#endif /* GAME_TYPES_CLRESULTINTERFACE_H */
