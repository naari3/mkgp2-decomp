/* ---- InputMgr_GetPlayer.c ---- */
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
#pragma cplusplus on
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

extern "C" void JvsInput_TickPoll(InputObj *);

extern "C" void InputObj_TickAndDispatch(InputObj *input) {
    JvsInput_TickPoll(input);
    input->device->Dispatch();
}
#pragma pop

/* ---- InputMgr.c ---- */
#pragma push
#pragma exceptions on
#include "game/types/c_region.h"
C_REGION_BEGIN
/* Native C++ ownership for the input manager and its virtual input object. */
#include "game/types/size_t.h"
C_REGION_END
#pragma cplusplus on
void *operator new(size_t);
void operator delete(void *);
extern "C" void JvsInput_ResetCalibration(void);
extern "C" void InputMgr_TeardownStub(void);
#include "game/types/clInputJAMMA.h"
struct InputManager {
    clInputJAMMA *input;
    InputManager() { JvsInput_ResetCalibration(); input = new clInputJAMMA(0); }
    ~InputManager() { delete input; InputMgr_TeardownStub(); }
};
extern "C" {
extern InputManager *g_inputManager;
InputManager *GetInputManager(void) { return g_inputManager; }
void InputMgr_Shutdown(void) { delete g_inputManager; g_inputManager = 0; }
void InputMgr_Init(void) { if (!g_inputManager) g_inputManager = new InputManager; }
}
#pragma pop
