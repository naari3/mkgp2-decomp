#include "game/InputMgr.h"
#include "game/types/size_t.h"
#include "game/types/operator_new.h"
#include "game/types/InputManager.h"

/* ---- InputManager::GetPlayer ---- */
/* The manager holds one player input; any other index has none. */
clInputInterface *InputManager::GetPlayer(unsigned int playerIdx) {
    if (playerIdx >= 1) {
        return 0;
    }
    return (&input)[playerIdx];
}

/* ---- InputManager::TickAndDispatch ---- */
void InputManager::TickAndDispatch() {
    clInputJAMMA::Tick();
    input->Read();
}

/* ---- InputMgr.cpp ---- */
/* Native C++ ownership for the input manager and its virtual input object. */
extern "C" {
InputManager *g_inputManager;
InputManager *GetInputManager(void) { return g_inputManager; }
void InputMgr_Shutdown(void) { delete g_inputManager; g_inputManager = 0; }
void InputMgr_Init(void) { if (!g_inputManager) g_inputManager = new InputManager; }
}
