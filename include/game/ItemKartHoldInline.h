#ifndef GAME_ITEMKARTHOLDINLINE_H
#define GAME_ITEMKARTHOLDINLINE_H

/* An item that something knocked away moves along with its target kart. In
 * its own header so that only its users carry the inlines. */

#include "game/ItemMotionInline.h"
#include "game/MathLib.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/KartDriver.h"

/* The item starts to move along with its target kart: keeps its place from the
 * kart and its speed in the work, and stops by itself. */
static inline void Item_HoldToKart(ItemObject *item, ItemWorkCommon *work, Vec *root)
{
    Mtx44_GetTranslation_RowMajor(root, work->target->GetKartRootMtx());
    Vec3_Subtract_DestFirst(&work->anchor, &item->position, root);
    Vec3_Copy(&work->vel, &item->velocity);
    Item_Stop(item);
}

/* One frame of it: the place from the kart moves by the kept speed. */
static inline void Item_MoveWithKart(ItemObject *item, ItemWorkCommon *work, Vec *root)
{
    Vec3_Add_DestFirst(&work->anchor, &work->anchor, &work->vel);
    Mtx44_GetTranslation_RowMajor(root, work->target->GetKartRootMtx());
    Vec3_Add_DestFirst(&item->position, root, &work->anchor);
}

#endif /* GAME_ITEMKARTHOLDINLINE_H */
