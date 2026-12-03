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
struct clInputJAMMA {
    clInputJAMMA(int);
    virtual ~clInputJAMMA();
    char payload[0x24];
};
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
