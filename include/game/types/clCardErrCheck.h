#ifndef GAME_TYPES_CLCARDERRCHECK_H
#define GAME_TYPES_CLCARDERRCHECK_H

#include "game/FlowScene.h"

/* Owns a menu task list at +4 and runs it (vtable __vt__14clCardErrCheck:
 * the destructor only). Ctor / dtor in game/clCardErrCheck.cpp; it is a base
 * of clMnSystem (private) and of the race HUD scene. */
struct clCardErrCheck {
    virtual ~clCardErrCheck();
    std::auto_ptr<FlowSceneList> list;
    clCardErrCheck();
    void DrawScenes();    /* clMnCardT0Interface_DrawOwner */
    bool HasEjectTask();  /* FlowSceneHost_HasEjectTask */
    void UpdateScenes();  /* FlowSceneHost_UpdateScenes */
};

#endif /* GAME_TYPES_CLCARDERRCHECK_H */
