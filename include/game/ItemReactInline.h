#ifndef GAME_ITEMREACTINLINE_H
#define GAME_ITEMREACTINLINE_H

#include "game/ItemOrbitInline.h"
#include "game/Item.h"
#include "game/ItemObjectManager.h"
#include "game/ItemFinish.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemSpriteAnim.h"

/* Circle the kart that hit the item until `keep` runs out, then end. */
static inline void Item_OrbitThenFinish(ItemObject *item, Vec *anchor, unsigned int keep, float spinX, float spinY)
{
    if (item->OrbitAnchorKart(anchor, keep, spinX, spinY)) {
        Item_Finish(item);
    }
}

/* Pull the item back to its owner's kart, then end. */
static inline void Item_PullBackThenFinish(ItemObject *item, float *tether, float tetherScale, float spinX, float spinY)
{
    if (Item_AdvanceTetherToJoint13(tetherScale, spinX, spinY, item, tether)) {
        Item_Finish(item);
    }
}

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
    item->EaseScale(scale);
    Item_OrbitThenFinish(item, anchor, *timer, spinX, spinY);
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
    Item_PullBackThenFinish(item, tether, *tetherScale, spinX, spinY);
}

/* Item_ReturnToOwner that also starts the item's sprite animation `anim`. */
static inline void Item_ReturnToOwnerAnim(ItemObject *item, float *tether, float *tetherScale, int anim, float spinX, float spinY)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_BeginReturnToOwner(item, tether, tetherScale);
        Item_StartSpriteAnim(item, anim);
        item->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_PullBackThenFinish(item, tether, *tetherScale, spinX, spinY);
}

/* The same with the animation started first. */
static inline void Item_ReturnToOwnerAnimFirst(ItemObject *item, float *tether, float *tetherScale, int anim, float spinX, float spinY)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_StartSpriteAnim(item, anim);
        Item_BeginReturnToOwner(item, tether, tetherScale);
        item->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_PullBackThenFinish(item, tether, *tetherScale, spinX, spinY);
}

/* The same with the animation started between stopping the item and
 * clearing the tether. */
static inline void Item_ReturnToOwnerStopAnim(ItemObject *item, float *tether, float *tetherScale, int anim, float spinX, float spinY)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_StopNoShadow(item);
        Item_StartSpriteAnim(item, anim);
        *tether = 0.0f;
        *tetherScale = item->scale;
        item->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_PullBackThenFinish(item, tether, *tetherScale, spinX, spinY);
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
        item->EaseScale(scale);
        Item_AdvanceProjectileSimple(targetHeight, 1.0f, item, height);
        Item_FadeOut(item, 0.1f);
        break;
    }
}

#endif /* GAME_ITEMREACTINLINE_H */
