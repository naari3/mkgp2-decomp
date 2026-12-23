/* ---- InputMgr_GetPlayer.c ---- */
extern "C" {
struct InputObject;

struct InputObject *InputMgr_GetPlayer(struct InputObject **mgr, unsigned int playerIdx) {
    if (playerIdx >= 1) {
        return 0;
    }
    return mgr[playerIdx];
}

/* ---- InputObj_TickAndDispatch.cpp ---- */
#pragma push
#pragma exceptions on
} /* extern "C" */
#include "game/types/size_t.h"
void *operator new(size_t);
void operator delete(void *);
#include "game/types/InputManager.h"

void InputManager::TickAndDispatch() {
    clInputJAMMA::Tick();
    input->Read();
}
#pragma pop

/* ---- InputMgr.c ---- */
#pragma push
#pragma exceptions on
/* Native C++ ownership for the input manager and its virtual input object. */
extern "C" {
InputManager *g_inputManager;
InputManager *GetInputManager(void) { return g_inputManager; }
void InputMgr_Shutdown(void) { delete g_inputManager; g_inputManager = 0; }
void InputMgr_Init(void) { if (!g_inputManager) g_inputManager = new InputManager; }
}
#pragma pop
