#ifndef GAME_TYPES_CLCTASKMANAGER_H
#define GAME_TYPES_CLCTASKMANAGER_H

/* The task list (RTTI names clYTaskManager<clCTaskInterface>, clCTaskManager):
 * the shared template of types/clYTaskManager.h. Every unit that uses it
 * generates the destructor and the members it calls; the linker keeps the
 * first copies (Add and KillAll from clTimeupDisp.cpp, Find and Contains
 * from HudManager.cpp); the CoinReward* / clCpop units still use the hand-written
 * TaskListBase/TaskListImpl view of the same object (game/FadeLogo.h). */

#include "game/types/clYTaskInterface.h"
#include "game/types/clYTaskManager.h"

class clCTaskManager : public clYTaskManager<clCTaskInterface> {
public:
    virtual ~clCTaskManager() { KillAll(); }
    virtual void Update();
    virtual void Draw();
    void Sort();
};


#endif
