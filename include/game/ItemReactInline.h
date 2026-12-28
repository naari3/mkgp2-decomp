#ifndef GAME_ITEMREACTINLINE_H
#define GAME_ITEMREACTINLINE_H

#include "game/ItemOrbitInline.h"
#include "game/Item.h"
#include "game/ItemFinish.h"
#include "game/types/ItemWorkCommon.h"

/* A reaction to being pushed: circles the kart that hit it for 30 frames,
 * turning by the two angles, then ends. */
static inline void Item_OrbitHitter(ItemObject *item, Vec *anchor, unsigned int *timer, float scale, float yaw, float pitch)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(item, anchor, timer, 30);
        item->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_EaseScale(item, scale);
    if (Item_OrbitAnchorKart(item, anchor, *timer, yaw, pitch)) {
        Item_Finish(item);
    }
}

/* A reaction to meeting the owner's kart: pulled back to it, then ends. */
static inline void Item_ReturnToOwner(ItemObject *item, float *tether, float *tetherScale, float yaw, float pitch)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_BeginReturnToOwner(item, tether, tetherScale);
        item->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(*tetherScale, yaw, pitch, item, tether)) {
        Item_Finish(item);
    }
}

#endif /* GAME_ITEMREACTINLINE_H */
