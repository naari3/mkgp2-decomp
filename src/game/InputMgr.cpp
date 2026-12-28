/* The input manager (types/InputManager.h), 0x80039020..0x80039154: the one
 * g_inputManager, which reads the cabinet inputs (clInputJAMMA) each frame and
 * hands out the player's clInputInterface. */
#include "game/InputMgr.h"
#include "game/types/size_t.h"
#include "game/types/operator_new.h"
#include "game/types/InputManager.h"

extern "C" {
InputManager *g_inputManager;
}

void InputMgr_Init() {
    if (!g_inputManager) {
        g_inputManager = new InputManager;
    }
}

void InputMgr_Shutdown() {
    delete g_inputManager;
    g_inputManager = 0;
}

InputManager *GetInputManager() {
    return g_inputManager;
}

void InputManager::TickAndDispatch() {
    clInputJAMMA::Tick();
    input->Read();
}

/* The manager holds one player input; any other index has none. */
clInputInterface *InputManager::GetPlayer(unsigned int playerIdx) {
    if (playerIdx >= 1) {
        return 0;
    }
    return (&input)[playerIdx];
}
