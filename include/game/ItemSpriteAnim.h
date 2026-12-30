#ifndef GAME_ITEMSPRITEANIM_H
#define GAME_ITEMSPRITEANIM_H

/* Switching an item's sprite animation, as the item ticks write it. In
 * its own header so that only its users carry the inline. */

#include "game/types/ItemObject.h"

/* Start sprite animation `anim` from its first frame, at scale 1. */
inline void ItemObject::StartSpriteAnim(int anim)
{
    sprite.SetAnim(anim);
    sprite.SetSpeed(1.0f);
}

/* Has the sprite placed by a matrix (the hand joint's), plays `anim` and
 * fades it in. */
inline void ItemObject::ShowOnHand(int anim)
{
    sprite.SetMatrixSourceEnabled(1);
    StartSpriteAnim(anim);
    BeginFadeIn();
}

/* Once the running animation has played to its end, start `anim` and go to
 * the next sub-step. */
inline void ItemObject::StartAnimAfter(int anim)
{
    if (sprite.state == SPRITE_ANIM_DONE) {
        StartSpriteAnim(anim);
        subStep++;
    }
}

#endif /* GAME_ITEMSPRITEANIM_H */
