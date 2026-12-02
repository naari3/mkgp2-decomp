/* ItemObject_TryAcquireTarget (0x800A4F64): homing lock-on test. The target
 * must be free, within maxDist and inside +-halfAngle degrees of the item's
 * heading. Karts of types 0..3 that designate this seeker take priority.
 * Other candidates compete on distance. */
#include "game/MathInline.h"
#include "game/types/RaceContextSlot.h"

extern const float lbl_806D4868; /* 0.0 */
extern const float lbl_806D489C; /* 180.0 */
extern const float lbl_806D48A0; /* 3.1415 */
extern const float lbl_806D48A4; /* -1.0 */
extern const float lbl_806D48A8; /* 90.0 */
extern const float lbl_806D48AC; /* -90.0 */
extern void PSMTXMultVec(float mtx[3][4], const Vec3f *in, Vec3f *out);
extern double atan2(double y, double x);

int ItemObject_TryAcquireTarget(RaceContextSlot *self, float maxDist, float halfAngle,
                                int selfIndex, int targetIndex, RaceContextSlot *target)
{
    Vec3f d;
    Vec3f local;
    float dist;
    float angle;

    d.x = target->pos.x - self->pos.x;
    d.y = target->pos.y - self->pos.y;
    d.z = target->pos.z - self->pos.z;
    dist = MathInline_sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    PSMTXMultVec(self->mtx, &d, &local);
    angle = lbl_806D489C * (float)atan2(local.z, local.x) / lbl_806D48A0;
    if (angle < lbl_806D48AC) {
        angle *= lbl_806D48A4;
    } else {
        angle -= lbl_806D48A8;
    }

    if (target->phase != 0) {
        return 0;
    }
    if (maxDist < dist) {
        return 0;
    }
    if (angle < -halfAngle || halfAngle < angle) {
        return 0;
    }
    if (target->type >= 0 && target->type <= 3 && target->index94 == selfIndex) {
        self->target = targetIndex;
        self->targetDist = lbl_806D4868;
        target->lockCount++;
    } else {
        if (self->targetDist < dist) {
            return 0;
        }
        self->target = targetIndex;
        self->targetDist = dist;
        target->lockCount++;
    }
    self->targetSlot = target;
    self->targetKart = target->ownerKart;
    return 1;
}
