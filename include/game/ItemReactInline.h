#ifndef GAME_ITEMREACTINLINE_H
#define GAME_ITEMREACTINLINE_H

#include "game/ItemOrbitInline.h"
#include "game/Item.h"
#include "game/ItemObjectManager.h"
#include "game/ItemFinish.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemSpriteAnim.h"

/* Whirl round the tornado until `keep` runs out, then end. */
inline void ItemObject::WhirlThenFinish(Vec *anchor, unsigned int keep, float spinX, float spinY)
{
    if (WhirlInTornado(anchor, keep, spinX, spinY)) {
        Finish();
    }
}

/* Pull the item into the kart it reached (Item_PullIntoTeresaJoint), then
 * end. */
inline void ItemObject::PullInThenFinish(float *tether, float tetherScale, float spinX, float spinY)
{
    if (Item_PullIntoTeresaJoint(tetherScale, spinX, spinY, this, tether)) {
        Finish();
    }
}

/* A reaction to being caught by a tornado: whirls round it for 30 frames,
 * spinning by spinX and spinY, then ends. */
inline void ItemObject::WhirlReaction(Vec *anchor, unsigned int *timer, float scale, float spinX, float spinY)
{
    switch (step) {
    case ITEM_STEP_SETUP:
        BeginWhirlFor(anchor, timer, 30);
        step++;
    case ITEM_STEP_RUN:
        break;
    }
    EaseScale(scale);
    WhirlThenFinish(anchor, *timer, spinX, spinY);
}

/* The reaction ITEM_REACT_TETHER (never reached): pulled into the kart, which
 * gets the item, then ends. */
inline void ItemObject::PullIntoKart(float *tether, float *tetherScale, float spinX, float spinY)
{
    switch (step) {
    case ITEM_STEP_SETUP:
        BeginPullIntoKart(tether, tetherScale);
        step++;
    case ITEM_STEP_RUN:
        break;
    }
    PullInThenFinish(tether, *tetherScale, spinX, spinY);
}

/* PullIntoKart that also starts the item's sprite animation `anim`. */
inline void ItemObject::PullIntoKartAnim(float *tether, float *tetherScale, int anim, float spinX, float spinY)
{
    switch (step) {
    case ITEM_STEP_SETUP:
        BeginPullIntoKart(tether, tetherScale);
        StartSpriteAnim(anim);
        step++;
    case ITEM_STEP_RUN:
        break;
    }
    PullInThenFinish(tether, *tetherScale, spinX, spinY);
}

/* The same with the animation started first. */
inline void ItemObject::PullIntoKartAnimFirst(float *tether, float *tetherScale, int anim, float spinX, float spinY)
{
    switch (step) {
    case ITEM_STEP_SETUP:
        StartSpriteAnim(anim);
        BeginPullIntoKart(tether, tetherScale);
        step++;
    case ITEM_STEP_RUN:
        break;
    }
    PullInThenFinish(tether, *tetherScale, spinX, spinY);
}

/* The same with the animation started between stopping the item and
 * clearing the tether. */
inline void ItemObject::PullIntoKartStopAnim(float *tether, float *tetherScale, int anim, float spinX, float spinY)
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
    PullInThenFinish(tether, *tetherScale, spinX, spinY);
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
        Item_FollowGround(targetHeight, 1.0f, this, height);
        FadeOut(0.1f);
        break;
    }
}

#endif /* GAME_ITEMREACTINLINE_H */
