#ifndef GAME_ITEMFINISH_H
#define GAME_ITEMFINISH_H

/* The end of an item object: its sprite stops animating and the object
 * is marked done, with the step back at setup; the item manager removes
 * done objects on its next pass. In its own header so that only its
 * users carry the inline. */

#include "game/types/ItemObject.h"

inline void ItemObject::Finish()
{
    sprite.animated = 0;
    state = ITEM_STATE_DONE;
    step = ITEM_STEP_SETUP;
}

/* Fade the sprite out by `step`; true once it is gone. */
inline bool ItemObject::FadeStep(float step)
{
    sprite.alpha -= step;
    if (sprite.alpha < 0.0f) {
        return true;
    }
    return false;
}

/* Fade the sprite out by `step`; once it is gone, end the object. */
inline void ItemObject::FadeOut(float step)
{
    sprite.alpha -= step;
    if (sprite.alpha < 0.0f) {
        Finish();
    }
}

/* A held item that is let go of without being used: clear the pending
 * launch request (`*launch`, the holder's throw / drop / discard choice)
 * and end the object. */
inline void ItemObject::Discard(signed char *launch)
{
    *launch = 0;
    Finish();
}

/* Free the item object held in `*slot` (a child or a carried item) and
 * clear the slot. */
static inline void Item_FreeAndClear(ItemObject **slot)
{
    (*slot)->FreeToPool();
    *slot = 0;
}

#endif /* GAME_ITEMFINISH_H */
