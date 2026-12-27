#ifndef GAME_TYPES_INPUTMANAGER_H
#define GAME_TYPES_INPUTMANAGER_H

/* The input manager (InputMgr.cpp): owns the one player input object and
 * ticks the JVS board once a frame. g_inputManager / GetInputManager. */
#include "game/types/clInputJAMMA.h"

struct InputManager {
    clInputJAMMA *input;
    InputManager() { clInputJAMMA::Initialize(); input = new clInputJAMMA(0); }
    ~InputManager() { delete input; clInputJAMMA::Finalize(); }
    void TickAndDispatch();
    clInputInterface *GetPlayer(unsigned int playerIdx);
};

#endif /* GAME_TYPES_INPUTMANAGER_H */
