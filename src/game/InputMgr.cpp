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
class InputDevice {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void Dispatch();
};

struct InputObj {
    InputDevice *device;
};

extern "C" void Tick__12clInputJAMMAFv(InputObj *);

extern "C" void InputObj_TickAndDispatch(InputObj *input) {
    Tick__12clInputJAMMAFv(input);
    input->device->Dispatch();
}
#pragma pop

/* ---- InputMgr.c ---- */
#pragma push
#pragma exceptions on
/* Native C++ ownership for the input manager and its virtual input object. */
#include "game/types/size_t.h"
void *operator new(size_t);
void operator delete(void *);
#include "game/types/clInputJAMMA.h"
struct InputManager {
    clInputJAMMA *input;
    InputManager() { clInputJAMMA::Initialize(); input = new clInputJAMMA(0); }
    ~InputManager() { delete input; clInputJAMMA::Finalize(); }
};
extern "C" {
InputManager *g_inputManager;
InputManager *GetInputManager(void) { return g_inputManager; }
void InputMgr_Shutdown(void) { delete g_inputManager; g_inputManager = 0; }
void InputMgr_Init(void) { if (!g_inputManager) g_inputManager = new InputManager; }
}
#pragma pop
