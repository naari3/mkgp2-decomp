#ifndef GAME_CLCARDERRCHECK_H
#define GAME_CLCARDERRCHECK_H

/* The card error checks of MnCardSys.cpp: each maps a Sci2Card result
 * code to a CARDACT_* action (game/CardRwResult.h) and records it in
 * g_cardErrorAction. */

int CardErr_CheckRewrite(int code);
int CardErr_CheckNewCardSave(int code);
int CardErr_CheckEject(int code);
int CardErr_CheckRead(int code);
int CardErr_CheckCancel(void);
int CardErr_CheckInsert(int code, unsigned char retry);
extern "C" {

/* After a card save: on an error that is not fatal they start the save
 * again, as a renewal (renew screens: the card in the reader is written as
 * updated and ejected, then a new card takes its data) or as a new card from
 * the dispenser (buy screen). */

}

#include "game/FlowScene.h"

/* Owns a menu task list at +4 and runs it (vtable __vt__14clCardErrCheck:
 * the destructor only), defined in game/MnCardSys.cpp; it is a base
 * of clMnSystem (private) and of the race HUD scene. */
struct clCardErrCheck {
    virtual ~clCardErrCheck();
    std::auto_ptr<clMnTaskManager> list;
    clCardErrCheck();
    void DrawScenes();
    bool HasEjectTask();
    void UpdateScenes();
};

#endif /* GAME_CLCARDERRCHECK_H */
