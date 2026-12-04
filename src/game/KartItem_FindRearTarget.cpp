#include "game/KartItemRearTargetPrivate.h"

static inline unsigned char HasRearTargetFlag(ItemEffectBus *flags, unsigned long long mask) {
    if ((flags->mask & mask) == 0) return 0;
    return 1;
}

extern "C" int KartItem_FindRearTarget_v1(RearTargetOwner *self, KartDriver *target, RearTargetResult *result) {
    Vec3 right, forward, delta;
    float *matrix;
    float dot;
    if (!target) return 0;
    if (target == self->kart) return 0;
    unsigned char hidden = HasRearTargetFlag(target->itemBus, 0x80ULL);
    if (hidden) return 0;
    if ((target->itemBus->mask & 0x8000000000ULL) != 0) return 0;
    result->kart = target;
    matrix = KartDriver_GetKartRootMtx(self->kart);
    KartDriver_GetJointPosition(target, -1, &delta);
    delta.x -= matrix[3];
    delta.y = 0.0f;
    delta.z -= matrix[11];
    result->distance = Vec3_Magnitude(&delta);
    if (result->distance > 820.0f) return 0;
    right.x = matrix[0]; right.y = 0.0f; right.z = matrix[8];
    forward.x = matrix[2]; forward.y = 0.0f; forward.z = matrix[10];
    Vec3_Normalize(&delta, &delta);
    Vec3_Normalize(&right, &right);
    Vec3_Normalize(&forward, &forward);
    dot = Vec3_Dot(&right, &delta);
    if (Vec3_Dot(&forward, &delta) < 0.0f) return 0;
    if ((float)__fabs(dot) < 0.6f) result->side = 0;
    else if (dot < 0.0f) SetAnimWallHitA(target);
    else SetAnimWallHitB(target);
    return 1;
}

extern "C" int KartItem_FindRearTarget_v2(RearTargetOwner *self, KartDriver *target, RearTargetResult *result) {
    Vec3 right, forward, delta;
    float *matrix;
    float dot;
    if (!target) return 0;
    if (target == self->kart) return 0;
    unsigned char hidden = HasRearTargetFlag(target->itemBus, 0x80ULL);
    if (hidden) return 0;
    if ((target->itemBus->mask & 0x8000000000ULL) != 0) return 0;
    result->kart = target;
    matrix = KartDriver_GetKartRootMtx(self->kart);
    KartDriver_GetJointPosition(target, -1, &delta);
    if ((float)__fabs(delta.y - matrix[7]) > 40.0f) return 0;
    delta.x -= matrix[3];
    delta.y = 0.0f;
    delta.z -= matrix[11];
    result->distance = Vec3_Magnitude(&delta);
    if (result->distance > 80.0f) return 0;
    right.x = matrix[0]; right.y = 0.0f; right.z = matrix[8];
    forward.x = matrix[2]; forward.y = 0.0f; forward.z = matrix[10];
    Vec3_Normalize(&delta, &delta);
    Vec3_Normalize(&right, &right);
    Vec3_Normalize(&forward, &forward);
    dot = Vec3_Dot(&right, &delta);
    if (Vec3_Dot(&forward, &delta) < 0.0f && (float)__fabs(dot) < 0.5f) return 1;
    if ((float)__fabs(dot) < 0.6f) result->side = 0;
    else if (dot < 0.0f) result->side = 2;
    else result->side = 1;
    return 1;
}

extern "C" int KartItem_FindRearTarget_v3(RearTargetOwner *self, KartDriver *target, RearTargetResult *result) {
    Vec3 right, forward, delta;
    float *matrix;
    float dot;
    if (!target) return 0;
    if (target == self->kart) return 0;
    unsigned char hidden = HasRearTargetFlag(target->itemBus, 0x80ULL);
    if (hidden) return 0;
    if ((target->itemBus->mask & 0x8000000000ULL) != 0) return 0;
    result->kart = target;
    matrix = KartDriver_GetKartRootMtx(self->kart);
    KartDriver_GetJointPosition(target, -1, &delta);
    if ((float)__fabs(delta.y - matrix[7]) > 40.0f) return 0;
    delta.x -= matrix[3];
    delta.y = 0.0f;
    delta.z -= matrix[11];
    result->distance = Vec3_Magnitude(&delta);
    if (result->distance > 40.0f) return 0;
    right.x = matrix[0]; right.y = 0.0f; right.z = matrix[8];
    forward.x = matrix[2]; forward.y = 0.0f; forward.z = matrix[10];
    Vec3_Normalize(&delta, &delta);
    Vec3_Normalize(&right, &right);
    Vec3_Normalize(&forward, &forward);
    dot = Vec3_Dot(&right, &delta);
    if (Vec3_Dot(&forward, &delta) < 0.0f && (float)__fabs(dot) < 0.5f) return 1;
    if ((float)__fabs(dot) < 0.5f) result->side = 0;
    else if (dot < 0.0f) result->side = 2;
    else result->side = 1;
    return 1;
}

