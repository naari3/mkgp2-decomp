#ifndef GAME_INPUTMGR_H
#define GAME_INPUTMGR_H

#include "game/types/InputManager.h"

/* InputMgr.cpp: the input manager's per-player accessor. The manager holds
 * one clInputJAMMA; callers use it through its interface. */
struct InputManager;

extern "C" {

InputManager *GetInputManager();

void InputMgr_Init();
void InputMgr_Shutdown();

}

#endif /* GAME_INPUTMGR_H */
