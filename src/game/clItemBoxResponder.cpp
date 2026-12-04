#include "game/singleton.h"

#include "game/types/clItemBoxResponder.h"

extern "C" {
extern void *g_itemBoxManager;
void clItemBoxManager_UnregisterResponder(void *, clItemBoxResponder *);
void clItemBoxManager_RegisterResponder(void *, clItemBoxResponder *);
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
extern "C" bool clItemBoxResponder_IsCmdSlotFree(clItemBoxResponder *self)
{
    return self->cmdTimer <= 0;
}

extern "C" void clItemBoxResponder_CmdSlotCountdown(clItemBoxResponder *self)
{
    if (self->cmdTimer > 0) {
        self->cmdTimer--;
    }
}

extern "C" void *clItemBoxResponder_GetBoundPosVec3(clItemBoxResponder *self)
{
    return self->boundPos;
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
