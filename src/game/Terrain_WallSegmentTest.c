/* Wall list vs. XZ segment test, 0x80036278..0x800364C8. */

#include "game/types/TerrainSegment.h"
#include "game/types/TerrainStepper.h"

extern const float lbl_806D2384;
extern const float lbl_806D2388;
extern const double lbl_806D23A0;
extern const double lbl_806D23A8;

extern unsigned char Math_SegmentIntersection2D(void *self, float ax, float az, float bx, float bz, float cx,
                                                float cz, float dx, float dz, float *out);

unsigned char Terrain_WallSegmentTest(TerrainStepper *hit, TerrainCell *list, TerrainSegment *seg)
{
    float loZ;
    float loX;
    float hiX;
    float hiZ;
    int i;

    if (list == 0) {
        return 0;
    }
    if (list->wallCount <= 0) {
        return 0;
    }
    if (seg->az > seg->bz) {
        loZ = seg->bz;
        hiZ = seg->az;
    } else {
        loZ = seg->az;
        hiZ = seg->bz;
    }
    if (seg->ax > seg->bx) {
        loX = seg->bx;
        hiX = seg->ax;
    } else {
        loX = seg->ax;
        hiX = seg->bx;
    }
    for (i = 0; i < list->wallCount; i++) {
        TerrainWall *wall = &list->walls[i];

        if (loZ <= wall->maxZ && hiZ >= wall->minZ && loX <= wall->maxX && hiX >= wall->minX) {
            if (Math_SegmentIntersection2D(hit, seg->ax, seg->az, seg->bx, seg->bz, wall->x0, wall->z0, wall->x1,
                                           wall->z1, &hit->pos.x) == 1) {
                float len;
                float inv;

                hit->normal.x = -(wall->z1 - wall->z0);
                hit->normal.y = lbl_806D2384;
                hit->normal.z = wall->x1 - wall->x0;
                len = hit->normal.x * hit->normal.x + hit->normal.y * hit->normal.y +
                      hit->normal.z * hit->normal.z;
                if (len > lbl_806D2384) {
                    double guess = __frsqrte(len);
                    volatile float y;

                    guess = lbl_806D23A0 * guess * (lbl_806D23A8 - len * (guess * guess));
                    guess = lbl_806D23A0 * guess * (lbl_806D23A8 - len * (guess * guess));
                    guess = lbl_806D23A0 * guess * (lbl_806D23A8 - len * (guess * guess));
                    y = (float)(len * guess);
                    len = y;
                }
                inv = lbl_806D2388 / len;
                hit->normal.x *= inv;
                hit->normal.y *= inv;
                hit->normal.z *= inv;
                return 1;
            }
        }
    }
    return 0;
}
