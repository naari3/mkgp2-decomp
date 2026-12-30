#ifndef GAME_ANGLETURNINLINE_H
#define GAME_ANGLETURNINLINE_H

/* Angles kept in radians and turned by steps, mostly given in degrees. */

#include "game/DegToRad.h"
#include "game/MathLib.h"

/* Turns `angle` by `degrees`, keeping it within a turn. */
static inline void Angle_TurnBy(float &angle, float degrees) {
    angle = Angle_Wrap(DEG_TO_RAD(degrees) + angle);
}

/* The other way round. */
static inline void Angle_TurnBackBy(float &angle, float degrees) {
    angle = Angle_Wrap(angle - DEG_TO_RAD(degrees));
}

/* Turns `angle` by `by` radians, keeping it within a turn. */
static inline void Angle_Turn(float &angle, float by) {
    angle = Angle_Wrap(angle + by);
}

#endif /* GAME_ANGLETURNINLINE_H */
