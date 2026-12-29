#ifndef GAME_DRAWEFFECTSCATTER_H
#define GAME_DRAWEFFECTSCATTER_H
/* The direction a piece of a burst (smoke, drops, ink, sparks) flies in. */

#include "game/types/DrawEffect.h"
#include "game/types/math_fns.h"

/* Tilt the piece's velocity by `low`..`high` degrees and turn it any way
 * round. Below 0 is up. */
static inline void DrawEffect_Scatter(DrawEffect *piece, float low, float high)
{
    Vec2_RotateX(&piece->vel, &piece->vel, DEG_TO_RAD(Rand_RangeFloat(low, high)));
    Vec2_RotateY(&piece->vel, &piece->vel, DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f)));
}

#endif
