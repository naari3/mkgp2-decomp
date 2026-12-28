#ifndef GAME_TYPES_CLCARDERRCHECK_H
#define GAME_TYPES_CLCARDERRCHECK_H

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

#endif /* GAME_TYPES_CLCARDERRCHECK_H */
