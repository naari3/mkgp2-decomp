/* ItemObject_CheckPairCollision (0x800D7ACC): sphere test between two item
 * objects; on overlap the lower-priority one (or both on a tie) is pushed out
 * along the centre line and flagged as hit. */
#include "game/types/ItemObject.h"

extern void Vec3_Copy(Vec *dst, const Vec *src);
extern void Vec3_Subtract_DestFirst(Vec *dst, const Vec *a, const Vec *b);
extern float Vec3_Magnitude_Wrapper(const Vec *v);
extern void Vec3_Scale(Vec *dst, const Vec *src, float scale);
extern void Vec3_Add_DestFirst(Vec *dst, const Vec *a, const Vec *b);

extern float Vec3_DistanceSqrt(const Vec *a, const Vec *b);

void ItemObject_CheckPairCollision(ItemObject *a, ItemObject *b)
{
    ItemObject *obj[2];
    Vec d;
    Vec pos[2];
    float rad[2];
    int hit[2];
    int i;

    if (a == 0 || b == 0) {
        return;
    }
    obj[0] = a;
    obj[1] = b;
    if (a->hitPriority == 1 && b->hitPriority == 1) {
        return;
    }

    for (i = 0; i < 2; i++) {
        Vec3_Copy(&pos[i], &obj[i]->center);
        rad[i] = obj[i]->radius;
    }

    if (Vec3_DistanceSqrt(&pos[0], &pos[1]) - rad[0] - rad[1] < 0.0f) {
        if (obj[0]->hitPriority < obj[1]->hitPriority) {
            hit[0] = 1;
            hit[1] = 0;
        } else if (obj[0]->hitPriority == obj[1]->hitPriority) {
            hit[0] = 1;
            hit[1] = 1;
        } else {
            hit[0] = 0;
            hit[1] = 1;
        }

        for (i = 0; i < 2; i++) {
            if (hit[i] != 0) {
                obj[i]->hitState = 2;
                obj[i]->hitSource = 1;
                Vec3_Subtract_DestFirst(&d, &pos[i], &pos[1 - i]);
                Vec3_Scale(&d, &d, rad[1 - i] * (1.0f / Vec3_Magnitude_Wrapper(&d)));
                Vec3_Add_DestFirst(&obj[i]->hitImpulse, &d, &obj[1 - i]->velocity);
            }
        }
    }
}
