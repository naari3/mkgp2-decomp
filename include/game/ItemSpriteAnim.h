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

#endif /* GAME_ITEMSPRITEANIM_H */
