#ifndef GAME_TYPES_INPUTMANAGER_H
#define GAME_TYPES_INPUTMANAGER_H

/* The input manager (InputMgr.cpp): owns the one player input object and
 * ticks the JVS board once a frame. g_inputManager / GetInputManager. */
#include "game/clInputJAMMA.h"

struct InputManager {
    clInputJAMMA *inputs[1]; /* one per player */
    InputManager() { clInputJAMMA::Initialize(); inputs[0] = new clInputJAMMA(0); }
    ~InputManager() { delete inputs[0]; clInputJAMMA::Finalize(); }
    void TickAndDispatch();
    clInputInterface *GetPlayer(unsigned int playerIdx);
};

#endif /* GAME_TYPES_INPUTMANAGER_H */
