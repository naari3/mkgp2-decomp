#ifndef GAME_DRAWEFFECTSCATTER_H
#define GAME_DRAWEFFECTSCATTER_H
/* The direction a piece of a burst (smoke, drops, ink, sparks) flies in. */

#include "game/DegToRad.h"
#include "game/types/DrawEffect.h"

/* Tilt the piece's velocity by `low`..`high` degrees and turn it any way
 * round. Below 0 is up. */
inline void DrawEffect::Scatter(float low, float high)
{
    Vec2_RotateX(&vel, &vel, DEG_TO_RAD(Rand_RangeFloat(low, high)));
    Vec2_RotateY(&vel, &vel, DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f)));
}

/* Throws the piece out from `from` at `speed` or a little more or less,
 * tilted by `low`..`high` degrees and turned any way round. */
inline void DrawEffect::ThrowFrom(Vec *const &from, float speed, float low, float high)
{
    Vec3_Copy(&pos, from);
    Vec3_Set(&vel, 0.0f, 0.0f, speed * Rand_RangeFloat(0.7f, 1.3f));
    Scatter(low, high);
}

/* A smoke piece that grows as it goes, in the colour (r, g, b); `driver` is
 * the kart whose first-person view it hides from. */
inline void DrawEffect::SetSmoke(int size, int kind, KartDriver *&driver, float r, float g, float b, int shade)
{
    work.smoke.grows = 1;
    work.smoke.size = size;
    work.smoke.kind = kind;
    work.driver = driver;
    Vec3_Set(&work.offset, r, g, b);
    work.smoke.shade = shade;
}

#endif
