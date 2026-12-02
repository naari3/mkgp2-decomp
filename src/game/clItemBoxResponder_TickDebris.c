/* Advance all 15 item-box debris particles; deactivate the burst once every
 * particle has expired. Returns nonzero when the burst is (now) inactive. */
#include "game/ItemBoxDebrisUpdate.h"
#include "game/types/DebrisResponder.h"

unsigned char clItemBoxResponder_TickDebris(DebrisResponder *self)
{
    return DebrisBurst_Tick(self->debris) == 0;
}
