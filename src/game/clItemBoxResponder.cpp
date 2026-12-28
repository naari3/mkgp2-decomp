#include "game/clItemBoxManager.h"
#include "game/singleton.h"

#include "game/types/clItemBoxResponder.h"
#include "game/types/teSingleton.h"
class clItemBoxManager;

extern "C" {
}
#include "game/types/operator_new.h"

/* Arm the responder's command timer and fetch the world position through
 * its vtable. */
void clItemBoxResponder::CmdGetWorldPos(float *x, float *y, float *z) {
    this->cmdTimer = 0x3c;
    this->Respond(x, y, z);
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
        teSingleton<clItemBoxManager>::GetInstance()->UnregisterResponder(this);
    }
}

clItemBoxResponder::clItemBoxResponder(float *pos) {
    boundPos = pos;
    cmdTimer = 0;
    if (teSingleton<clItemBoxManager>::GetInstance() == 0) {
        return;
    }
    teSingleton<clItemBoxManager>::GetInstance()->RegisterResponder(this);
}
