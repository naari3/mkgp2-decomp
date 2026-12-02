#include "game/MathInline.h"

extern float PSVECSquareDistance(const Vec3f *a, const Vec3f *b);

float Vec3_DistanceSqrt(const Vec3f *a, const Vec3f *b)
{
    return MathInline_sqrtf(PSVECSquareDistance(a, b));
}
