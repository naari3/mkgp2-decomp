#ifndef GAME_ITEMSTATEINLINE_H
#define GAME_ITEMSTATEINLINE_H

/* The state changes every item tick writes (ItemObject::state / step /
 * subStep, see game/types/ItemObject.h). In their own header so that only
 * their users carry the inlines; Item_Finish is in game/ItemFinish.h. */

#include "game/types/ItemObject.h"

/* Enter a state at its first step. */
static inline void Item_SetState(ItemObject *item, int state)
{
    item->state = state;
    item->step = ITEM_STEP_SETUP;
}

/* Enter the reaction state; `mode` selects which reaction the tick runs. */
static inline void Item_React(ItemObject *item, int mode)
{
    Item_SetState(item, ITEM_STATE_REACT);
    item->mode = mode;
}

/* The item met a kart (`hit`, ITEMCOLL_*): the reaction for it. */
static inline void Item_ReactToKart(ItemObject *item, int hit)
{
    if (hit != ITEMCOLL_HELD) {
        Item_React(item, ITEM_REACT_HIT_KART);
    } else {
        Item_React(item, ITEM_REACT_TETHER);
    }
}

/* How long the fade out of a reaction waits: 10 frames, none after a
 * timeout. */
static inline void Item_SetFadeDelay(ItemObject *item, unsigned int *timer)
{
    if (item->mode != ITEM_REACT_TIMEOUT) {
        *timer = 10;
    } else {
        *timer = 0;
    }
}

/* Start of the fall-and-fade reaction: the fade delay, and after
 * ITEM_REACT_TIMEOUT the item does not fall. */
static inline void Item_BeginFallFade(ItemObject *item, unsigned int *timer)
{
    Item_SetFadeDelay(item, timer);
    if (item->mode == ITEM_REACT_TIMEOUT) {
        item->velocity.y = 0.0f;
    }
}

/* Its fall: `gravity` a frame, except after ITEM_REACT_TIMEOUT. */
static inline void Item_FallUnlessTimeout(ItemObject *item, float gravity)
{
    if (item->mode != ITEM_REACT_TIMEOUT) {
        item->velocity.y += gravity;
    }
}

/* Go on to the next step of the current state, at its first sub-step. */
static inline void Item_NextStep(ItemObject *item)
{
    item->step++;
    item->subStep = 0;
}

/* Jump to a given step of the current state, at its first sub-step. */
static inline void Item_SetStep(ItemObject *item, int step)
{
    item->step = step;
    item->subStep = 0;
}

/* Leave the setup state: hits off for now, then the active state. */
static inline void Item_StartActive(ItemObject *item)
{
    item->hitState = ITEMHIT_OFF;
    Item_SetState(item, ITEM_STATE_ACTIVE);
}

/* Leave the setup state with hit priority `priority` (see
 * ItemObject::hitPriority). */
static inline void Item_StartActiveWithPriority(ItemObject *item, int priority)
{
    item->hitPriority = priority;
    Item_StartActive(item);
}

#endif /* GAME_ITEMSTATEINLINE_H */
