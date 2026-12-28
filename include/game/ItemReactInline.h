#ifndef GAME_ITEMREACTINLINE_H
#define GAME_ITEMREACTINLINE_H

#include "game/ItemOrbitInline.h"
#include "game/Item.h"
#include "game/ItemObjectManager.h"
#include "game/ItemFinish.h"
#include "game/types/ItemWorkCommon.h"

/* A reaction to being pushed: circles the kart that hit it for 30 frames,
 * spinning by spinX and spinY, then ends. */
static inline void Item_OrbitHitter(ItemObject *item, Vec *anchor, unsigned int *timer, float scale, float spinX, float spinY)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(item, anchor, timer, 30);
        item->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_EaseScale(item, scale);
    if (Item_OrbitAnchorKart(item, anchor, *timer, spinX, spinY)) {
        Item_Finish(item);
    }
}

/* A reaction to meeting the owner's kart: pulled back to it, then ends. */
static inline void Item_ReturnToOwner(ItemObject *item, float *tether, float *tetherScale, float spinX, float spinY)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_BeginReturnToOwner(item, tether, tetherScale);
        item->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(*tetherScale, spinX, spinY, item, tether)) {
        Item_Finish(item);
    }
}

/* A reaction that drops the item to `targetHeight` above the ground while it
 * fades; `height` is kept across the frames. */
static inline void Item_DropAndFade(ItemObject *item, float *height, float scale, float targetHeight)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(item->position, height, 0);
        *height = item->position.y - *height;
        item->step++;
    case ITEM_STEP_RUN:
        Item_EaseScale(item, scale);
        Item_AdvanceProjectileSimple(targetHeight, 1.0f, item, height);
        Item_FadeOut(item, 0.1f);
        break;
    }
}

#endif /* GAME_ITEMREACTINLINE_H */
