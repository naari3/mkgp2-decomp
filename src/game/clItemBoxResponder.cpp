#include "game/singleton.h"

#include "game/types/clItemBoxResponder.h"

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
    if (SINGLETON_INSTANCE(g_itemBoxManager) != 0) {
        clItemBoxManager_UnregisterResponder(SINGLETON_INSTANCE(g_itemBoxManager), this);
    }
}

clItemBoxResponder::clItemBoxResponder(float *pos) {
    boundPos = pos;
    cmdTimer = 0;
    if (SINGLETON_INSTANCE(g_itemBoxManager) == 0) {
        return;
    }
    clItemBoxManager_RegisterResponder(SINGLETON_INSTANCE(g_itemBoxManager), this);
}
