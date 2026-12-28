#ifndef GAME_INPUTMGR_H
#define GAME_INPUTMGR_H

/* InputMgr.cpp: the input manager's per-player accessor. The manager holds
 * one clInputJAMMA; callers use it through its interface. */
struct InputManager;
class clInputInterface;

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

struct InputManager *GetInputManager();

void InputMgr_Init();
void InputMgr_Shutdown();

}

#include "game/types/InputManager.h"

#endif /* GAME_INPUTMGR_H */
