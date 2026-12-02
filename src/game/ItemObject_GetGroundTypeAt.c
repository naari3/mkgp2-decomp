#include "game/ItemGroundProbe.h"

signed char ItemObject_GetGroundTypeAt(Vec *position, float *height, int hit)
{
    return ItemGround_QueryType(position, height, hit);
}
