#ifndef GAME_ITEMLEAVEINLINE_H
#define GAME_ITEMLEAVEINLINE_H

/* An item object leaving another one where it is: an explosion, or its own
 * hit form. Templates, because several items have a work struct of their
 * own (see ItemWorkCommon::SetUserFrom). */

#include "game/ItemObjectManager.h"
#include "game/MathLib.h"
#include "game/types/ItemObject.h"

/* Leaves item `id` here, used by the same kart. */
template <class Work>
inline void ItemObject::LeaveItem(int id, const Work &work)
{
    ItemObject *left = ItemObject_SpawnWithAlias(id);
    if (left) {
        Vec3_Copy(&left->position, &position);
        left->common.SetUserFrom(work);
    }
}

/* Leaves hit form `id` here, of the same alias and used by the same kart. */
template <class Work>
inline void ItemObject::LeaveHit(int id, const Work &work)
{
    ItemObject *left = ItemObject_SpawnWithAlias(id);
    if (left) {
        left->common.SetAliasFrom(work);
        Vec3_Copy(&left->position, &position);
        left->common.SetUserFrom(work);
    }
}

/* LeaveHit, and the hit form keeps the item's velocity. */
template <class Work>
inline void ItemObject::LeaveMovingHit(int id, const Work &work)
{
    ItemObject *left = ItemObject_SpawnWithAlias(id);
    if (left) {
        left->common.SetAliasFrom(work);
        Vec3_Copy(&left->position, &position);
        Vec3_Copy(&left->velocity, &velocity);
        left->common.SetUserFrom(work);
    }
}

#endif /* GAME_ITEMLEAVEINLINE_H */
