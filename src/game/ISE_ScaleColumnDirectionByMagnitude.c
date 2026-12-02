#include "game/types/RaceContextSlot.h"

extern void Vec3_Normalize(const Vec *src, Vec *dst);

int ISE_ScaleColumnDirectionByMagnitude(RaceContextSlot *slot, RaceContextSlot *target,
                                       Vec *out, float scale)
{
    const float (*matrix)[4] = *slot->srcMtx;
    Vec dir;

    dir.x = matrix[0][2];
    dir.y = matrix[1][2];
    dir.z = matrix[2][2];
    Vec3_Normalize(&dir, &dir);
    out->x = dir.x * scale;
    out->y = dir.y * scale;
    out->z = dir.z * scale;
    return 1;
}
