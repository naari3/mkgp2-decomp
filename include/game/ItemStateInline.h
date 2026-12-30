#ifndef GAME_ITEMSTATEINLINE_H
#define GAME_ITEMSTATEINLINE_H

/* The state changes every item tick writes (ItemObject::state / step /
 * subStep, see game/types/ItemObject.h). In their own header so that only
 * their users carry the inlines; ItemObject::Finish is in game/ItemFinish.h. */

#include "game/types/ItemObject.h"

/* Enter a state at its first step. */
inline void ItemObject::SetState(int state)
{
    this->state = state;
    step = ITEM_STEP_SETUP;
}

/* Enter the reaction state; `mode` selects which reaction the tick runs. */
inline void ItemObject::React(int mode)
{
    SetState(ITEM_STATE_REACT);
    this->mode = mode;
}

/* The item met a kart (`hit`, ITEMCOLL_*): the reaction for it. */
inline void ItemObject::ReactToKart(int hit)
{
    if (hit != ITEMCOLL_HELD) {
        React(ITEM_REACT_HIT_KART);
    } else {
        React(ITEM_REACT_TETHER);
    }
}

/* How long the fade out of a reaction waits: 10 frames, none after a
 * timeout. */
inline void ItemObject::SetFadeDelay(unsigned int *timer)
{
    if (mode != ITEM_REACT_TIMEOUT) {
        *timer = 10;
    } else {
        *timer = 0;
    }
}

/* Start of the fall-and-fade reaction: the fade delay, and after
 * ITEM_REACT_TIMEOUT the item does not fall. */
inline void ItemObject::BeginFallFade(unsigned int *timer)
{
    SetFadeDelay(timer);
    if (mode == ITEM_REACT_TIMEOUT) {
        velocity.y = 0.0f;
    }
}

/* Its fall: `gravity` a frame, except after ITEM_REACT_TIMEOUT. */
inline void ItemObject::FallUnlessTimeout(float gravity)
{
    if (mode != ITEM_REACT_TIMEOUT) {
        velocity.y += gravity;
    }
}

/* Go on to the next step of the current state, at its first sub-step. */
inline void ItemObject::NextStep()
{
    step++;
    subStep = 0;
}

/* The same for sub-steps that have steps of their own, counted in mode. */
inline void ItemObject::SetSubStep(int subStep)
{
    this->subStep = subStep;
    mode = 0;
}

inline void ItemObject::NextSubStep()
{
    subStep++;
    mode = 0;
}

/* One of the bounces an item has left before it breaks. */
static inline void Item_UseBounce(unsigned char &bounces)
{
    if (bounces != 0) {
        bounces--;
    }
}

/* Jump to a given step of the current state, at its first sub-step. */
inline void ItemObject::SetStep(int step)
{
    this->step = step;
    subStep = 0;
}

/* Leave the setup state: hits off for now, then the active state. */
inline void ItemObject::StartActive()
{
    hitState = ITEMHIT_OFF;
    SetState(ITEM_STATE_ACTIVE);
}

/* Leave the setup state with hit priority `priority` (see
 * ItemObject::hitPriority). */
inline void ItemObject::StartActiveWithPriority(int priority)
{
    hitPriority = priority;
    StartActive();
}

#endif /* GAME_ITEMSTATEINLINE_H */
