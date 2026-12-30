#ifndef GAME_ITEMCHASEINLINE_H
#define GAME_ITEMCHASEINLINE_H

/* Steps that items thrown at a kart repeat on their way to it and back. */

#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/DegToRad.h"
#include "game/Item.h"
#include "game/ItemMotionInline.h"
#include "game/voice/RaceVoice.h"

/* Steers at the kart it is after and speeds up, with the announcer told. */
inline void ItemObject::ChaseKart(float cap50, float cap)
{
    HomingScanAndSteer(&rotation.y, 0);
    AccelForClass(cap50, cap);
    RaceVoice_OnItemMove(&position);
}

/* An item leaning over more than 15 degrees turns that way. */
inline void ItemObject::TurnWithLean()
{
    if (DEG_TO_RAD(15.0f) < Math_FAbs(rotation.z)) {
        if (0.0f < rotation.z) {
            Vec2_RotateY(&velocity, &velocity, 0.1f * -(rotation.z - DEG_TO_RAD(15.0f)));
        } else {
            Vec2_RotateY(&velocity, &velocity, 0.1f * -(DEG_TO_RAD(15.0f) + rotation.z));
        }
    }
}

#endif /* GAME_ITEMCHASEINLINE_H */
