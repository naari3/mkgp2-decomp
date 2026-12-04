#ifndef GAME_KARTITEM_REAR_TARGET_PRIVATE_H
#define GAME_KARTITEM_REAR_TARGET_PRIVATE_H
#include "game/KartMovement.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
struct RearTargetOwner { char pad[8]; KartDriver *kart; };
struct RearTargetResult { KartDriver *kart; float distance; int side; };
extern "C" {
float *KartDriver_GetKartRootMtx(KartDriver *);
void KartDriver_GetJointPosition(KartDriver *, int, Vec3 *);
float Vec3_Magnitude(Vec3 *);
void Vec3_Normalize(Vec3 *, Vec3 *);
float Vec3_Dot(Vec3 *, Vec3 *);
void SetAnimWallHitA(KartDriver *);
void SetAnimWallHitB(KartDriver *);
extern const float lbl_806D2F40, lbl_806D2F44, lbl_806D2F48;
}
#endif
