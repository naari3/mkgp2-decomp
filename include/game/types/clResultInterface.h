#ifndef GAME_TYPES_CLRESULTINTERFACE_H
#define GAME_TYPES_CLRESULTINTERFACE_H

/*
 * clResultInterface (RTTI): the base of the three result flows
 * (clResultType00 GP, clResultType01 time attack, clResultType02 battle;
 * types/clResultType0N.h). It runs one result scene at a time in child:
 * Enter(state) starts the scene for a state, Leave(state) closes it and
 * picks the next. Methods in game/clResultInterface.cpp.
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
    /* The result scene each state runs (Enter creates it, Leave picks the
     * next); the three result flows share the numbering. */
    enum State {
        RESULT_NONE = -1,       /* before the first scene, and when done */
        RESULT_ACCOLADE = 0,    /* clCSSceneAccolade / AccoladeTA */
        RESULT_GET_TITLE = 1,   /* clCSSceneGetTitle */
        RESULT_COIN_MILAGE = 2, /* clCSSceneCoinMilage */
        RESULT_GET_RACE = 3,    /* clCSSceneGetRace */
        RESULT_CONTINUE = 4,    /* clRsContinueGP / TA / BT */
        RESULT_ENDING = 5,      /* clCSSceneEnding */
        RESULT_GAME_OVER = 6,   /* clGameOver */
        RESULT_CARD_EJECT = 7   /* set by Update on a card eject */
    };
    int state;
    clSceneInterface *child;  /* the running result scene */
};

#endif /* GAME_TYPES_CLRESULTINTERFACE_H */
