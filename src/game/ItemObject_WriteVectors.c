#include "game/ItemObjectAccess.h"
#include "game/types/ItemObject.h"

extern void Vec3_Copy(Vec *dst, const Vec *src);

void ItemObject_WritePositionTo(ItemObject *item, const Vec *position)
{
    if (item != 0) {
        Vec3_Copy(&item->position, position);
    }
}

void ItemObject_WriteVec3At0x190To(ItemObject *item, const Vec *direction)
{
    if (item != 0) {
        Vec3_Copy(&item->common.dir, direction);
    }
}
