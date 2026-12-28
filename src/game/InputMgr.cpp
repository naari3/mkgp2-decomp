#include "game/InputMgr.h"
#include "game/types/size_t.h"
#include "game/types/operator_new.h"
#include "game/types/InputManager.h"

/* Native C++ ownership for the input manager and its virtual input object. */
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
