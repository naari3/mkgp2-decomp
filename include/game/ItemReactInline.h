#ifndef GAME_ITEMREACTINLINE_H
#define GAME_ITEMREACTINLINE_H

#include "game/ItemOrbitInline.h"
#include "game/Item.h"
#include "game/ItemObjectManager.h"
#include "game/ItemFinish.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemSpriteAnim.h"

/* Circle the kart that hit the item until `keep` runs out, then end. */
inline void ItemObject::OrbitThenFinish(Vec *anchor, unsigned int keep, float spinX, float spinY)
{
    if (OrbitAnchorKart(anchor, keep, spinX, spinY)) {
        Finish();
    }
}

/* Pull the item back to its owner's kart, then end. */
inline void ItemObject::PullBackThenFinish(float *tether, float tetherScale, float spinX, float spinY)
{
    if (Item_AdvanceTetherToJoint13(tetherScale, spinX, spinY, this, tether)) {
        Finish();
    }
}

/* A reaction to being pushed: circles the kart that hit it for 30 frames,
 * spinning by spinX and spinY, then ends. */
inline void ItemObject::OrbitHitter(Vec *anchor, unsigned int *timer, float scale, float spinX, float spinY)
{
    switch (step) {
    case ITEM_STEP_SETUP:
        BeginOrbitHitterFor(anchor, timer, 30);
        step++;
    case ITEM_STEP_RUN:
        break;
    }
    EaseScale(scale);
    OrbitThenFinish(anchor, *timer, spinX, spinY);
}

/* A reaction to meeting the owner's kart: pulled back to it, then ends. */
inline void ItemObject::ReturnToOwner(float *tether, float *tetherScale, float spinX, float spinY)
{
    switch (step) {
    case ITEM_STEP_SETUP:
        BeginReturnToOwner(tether, tetherScale);
        step++;
    case ITEM_STEP_RUN:
        break;
    }
    PullBackThenFinish(tether, *tetherScale, spinX, spinY);
}

/* Item_ReturnToOwner that also starts the item's sprite animation `anim`. */
inline void ItemObject::ReturnToOwnerAnim(float *tether, float *tetherScale, int anim, float spinX, float spinY)
{
    switch (step) {
    case ITEM_STEP_SETUP:
        BeginReturnToOwner(tether, tetherScale);
        StartSpriteAnim(anim);
        step++;
    case ITEM_STEP_RUN:
        break;
    }
    PullBackThenFinish(tether, *tetherScale, spinX, spinY);
}

/* The same with the animation started first. */
inline void ItemObject::ReturnToOwnerAnimFirst(float *tether, float *tetherScale, int anim, float spinX, float spinY)
{
    switch (step) {
    case ITEM_STEP_SETUP:
        StartSpriteAnim(anim);
        BeginReturnToOwner(tether, tetherScale);
        step++;
    case ITEM_STEP_RUN:
        break;
    }
    PullBackThenFinish(tether, *tetherScale, spinX, spinY);
}

/* The same with the animation started between stopping the item and
 * clearing the tether. */
inline void ItemObject::ReturnToOwnerStopAnim(float *tether, float *tetherScale, int anim, float spinX, float spinY)
{
    switch (step) {
    case ITEM_STEP_SETUP:
        StopNoShadow();
        StartSpriteAnim(anim);
        *tether = 0.0f;
        *tetherScale = scale;
        step++;
    case ITEM_STEP_RUN:
        break;
    }
    PullBackThenFinish(tether, *tetherScale, spinX, spinY);
}

/* A reaction that drops the item to `targetHeight` above the ground while it
 * fades; `height` is kept across the frames. */
inline void ItemObject::DropAndFade(float *height, float scale, float targetHeight)
{
    switch (step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(position, height);
        *height = position.y - *height;
        step++;
    case ITEM_STEP_RUN:
        EaseScale(scale);
        Item_AdvanceProjectileSimple(targetHeight, 1.0f, this, height);
        FadeOut(0.1f);
        break;
    }
}

#endif /* GAME_ITEMREACTINLINE_H */
