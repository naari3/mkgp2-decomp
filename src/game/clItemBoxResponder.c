#include "game/types/c_region.h"
C_REGION_BEGIN
/* Arm the responder's command timer and fetch the world position through
 * its vtable. */
C_REGION_END
#pragma cplusplus on

#include "game/types/clItemBoxResponder.h"

extern "C" void clItemBoxResponder_CmdGetWorldPos(clItemBoxResponder *self, float *x, float *y, float *z)
{
    self->cmdTimer = 0x3c;
    self->Respond(x, y, z);
}

