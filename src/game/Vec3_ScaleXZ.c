#include "game/types/Vec3.h"

void Vec3_ScaleXZ(Vec3 *dst, const Vec3 *src, float scale) {
    dst->x = src->x * scale;
    dst->y = src->y;
    dst->z = src->z * scale;
}
