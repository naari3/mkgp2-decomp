#ifndef GAME_ITEMCHASEINLINE_H
#define GAME_ITEMCHASEINLINE_H

/* Steps that items thrown at a kart repeat on their way to it and back. */

#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/math_fns.h"
#include "game/DegToRad.h"
#include "game/Item.h"
#include "game/ItemMotionInline.h"
#include "game/voice/RaceVoice.h"

/* Steers at the kart it is after and speeds up, with the announcer told. */
static inline void Item_ChaseKart(ItemObject *&item, float cap50, float cap)
{
    item->HomingScanAndSteer(&item->rotation.y, 0);
    Item_AccelForClass(item, cap50, cap);
    RaceVoice_OnItemMove(&item->position.x);
}

/* An item leaning over more than 15 degrees turns that way. */
static inline void Item_TurnWithLean(ItemObject *&item)
{
    if (DEG_TO_RAD(15.0f) < Math_FAbs(item->rotation.z)) {
        if (0.0f < item->rotation.z) {
            Vec2_RotateY(&item->velocity, &item->velocity, 0.1f * -(item->rotation.z - DEG_TO_RAD(15.0f)));
        } else {
            Vec2_RotateY(&item->velocity, &item->velocity, 0.1f * -(DEG_TO_RAD(15.0f) + item->rotation.z));
        }
    }
}

#endif /* GAME_ITEMCHASEINLINE_H */
