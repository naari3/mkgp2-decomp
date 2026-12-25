#include "game/singleton.h"

#include "game/types/clItemBoxResponder.h"
#include "game/singleton/ItemBoxManager.h"

extern "C" {
extern struct clItemBoxManager *g_itemBoxManager;
void clItemBoxManager_UnregisterResponder(struct clItemBoxManager *, clItemBoxResponder *);
void clItemBoxManager_RegisterResponder(struct clItemBoxManager *, clItemBoxResponder *);
}
void operator delete(void *);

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
    if (ItemBoxManager_Get() != 0) {
        clItemBoxManager_UnregisterResponder(ItemBoxManager_Get(), this);
    }
}

clItemBoxResponder::clItemBoxResponder(float *pos) {
    boundPos = pos;
    cmdTimer = 0;
    if (ItemBoxManager_Get() == 0) {
        return;
    }
    clItemBoxManager_RegisterResponder(ItemBoxManager_Get(), this);
}
