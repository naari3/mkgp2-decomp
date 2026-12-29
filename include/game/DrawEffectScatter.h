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

/* Throws the piece out from `from` at `speed` or a little more or less,
 * tilted by `low`..`high` degrees and turned any way round. */
static inline void DrawEffect_ThrowFrom(DrawEffect *&piece, Vec *const &from, float speed, float low, float high)
{
    Vec3_Copy(&piece->pos, from);
    Vec3_Set(&piece->vel, 0.0f, 0.0f, speed * Rand_RangeFloat(0.7f, 1.3f));
    DrawEffect_Scatter(piece, low, high);
}

/* A smoke piece that grows as it goes, in the colour (r, g, b); `driver` is
 * the kart whose first-person view it hides from. */
static inline void DrawEffect_SetSmoke(DrawEffect *&piece, int size, int kind, KartDriver *&driver, float r, float g, float b, int shade)
{
    piece->work.smoke.grows = 1;
    piece->work.smoke.size = size;
    piece->work.smoke.kind = kind;
    piece->work.driver = driver;
    Vec3_Set(&piece->work.offset, r, g, b);
    piece->work.smoke.shade = shade;
}

#endif
