#include "game/singleton.h"

#include "game/types/clItemBoxResponder.h"
#include "game/types/teSingleton.h"
class clItemBoxManager;

extern "C" {
#include "game/clItemBoxManager.h"
}
#include "game/types/operator_new.h"

/* Arm the responder's command timer and fetch the world position through
 * its vtable. */
extern "C" void clItemBoxResponder_CmdGetWorldPos(clItemBoxResponder *self, float *x, float *y, float *z)
{
    self->cmdTimer = 0x3c;
    self->Respond(x, y, z);
}

/* Command-slot helpers the item-box manager calls. */
bool clItemBoxResponder::IsCmdSlotFree() {
    return this->cmdTimer <= 0;
}

void clItemBoxResponder::CmdSlotCountdown() {
    if (this->cmdTimer > 0) {
        this->cmdTimer--;
    }
}

float *clItemBoxResponder::GetBoundPosVec3() {
    return this->boundPos;
}

clItemBoxResponder::~clItemBoxResponder() {
    if (teSingleton<clItemBoxManager>::GetInstance() != 0) {
        clItemBoxManager_UnregisterResponder(teSingleton<clItemBoxManager>::GetInstance(), this);
    }
}

clItemBoxResponder::clItemBoxResponder(float *pos) {
    boundPos = pos;
    cmdTimer = 0;
    if (teSingleton<clItemBoxManager>::GetInstance() == 0) {
        return;
    }
    clItemBoxManager_RegisterResponder(teSingleton<clItemBoxManager>::GetInstance(), this);
}
