/* TaruItem_Tick_HeldAndHoming_25 (0x800EA0E8): the barrel item while held
 * on the kart (state 1) and while rolling/homing after launch (state 2).
 * Structural twin of EggItem_Tick_HeldAndHoming_3B3C.
 * sub = self->work (ItemWorkCommon): timers[0] life, timers[1] landing burst,
 * timers[2] track timer, bounces = wall bounces left, rollSeCh = SE 0xbd channel. */
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern float AngleStepTowards_Shortest(float cur, float target, float step);
extern float BuildOrientationFromYaw(float yaw);
#ifdef __MWERKS__
extern void DrawEffect_ItemHitOriented_Spawn(Vec pos, Vec vel, int mode);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void DrawEffect_ItemHitOriented_Spawn(Vec *, Vec *, int);
static inline void DrawEffect_ItemHitOriented_Spawn_ByValue(Vec pos, Vec vel, int mode) { DrawEffect_ItemHitOriented_Spawn(&pos, &vel, mode); }
#define DrawEffect_ItemHitOriented_Spawn DrawEffect_ItemHitOriented_Spawn_ByValue
#endif
extern float FAbs_FloatAsDouble(float x);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
#ifdef __MWERKS__
extern void GetSpawnPosition(float x, float y, float z, float *out);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void GetSpawnPosition(float *, float, float, float);
static inline void GetSpawnPosition_Reordered(float x, float y, float z, float *out) { GetSpawnPosition(out, x, y, z); }
#define GetSpawnPosition GetSpawnPosition_Reordered
#endif
extern int ItemAlias_HitRemapLookup(int itemId);
extern int ItemCollision_Check(ItemObject *self);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int enable);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
#ifdef __MWERKS__
extern int Item_AdvanceFallingDrop(ItemObject *self, float gravity, int *landed, float *groundY);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern int Item_AdvanceFallingDrop(void *, int *, float *, float);
static inline int Item_AdvanceFallingDrop_Reordered(void *self, float gravity, int *landed, float *groundY) { return Item_AdvanceFallingDrop(self, landed, groundY, gravity); }
#define Item_AdvanceFallingDrop Item_AdvanceFallingDrop_Reordered
#endif
extern void Item_BounceOffWall(float k1, float k2, void *self, Vec normal, int se, int flag);
extern int Item_CheckWallCollision(ItemObject *self, float *out, int flag);
#ifdef __MWERKS__
extern void Item_ComputeYawRelativeApproach(float *vel, void *target, Vec pos, Vec curVel);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_ComputeYawRelativeApproach(float *, void *, Vec *, Vec *);
static inline void Item_ComputeYawRelativeApproach_ByValue(float *vel, void *target, Vec pos, Vec curVel) { Item_ComputeYawRelativeApproach(vel, target, &pos, &curVel); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
#endif
extern void Item_DecayVelocityScalar(ItemObject *item, float scalar);
#ifdef __MWERKS__
extern void Item_InitLaunchFromKart(float k1, float k2, void *self, float *vel);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Item_InitLaunchFromKart(void *, float *, float, float);
static inline void Item_InitLaunchFromKart_Reordered(float k1, float k2, void *self, float *vel) { Item_InitLaunchFromKart(self, vel, k1, k2); }
#define Item_InitLaunchFromKart Item_InitLaunchFromKart_Reordered
#endif
#ifdef __MWERKS__
extern float Item_ProbeLateralGroundPitch(Vec pos, float yaw, float a, float b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeLateralGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeLateralGroundPitch_ByValue(Vec pos, float yaw, float a, float b) { return Item_ProbeLateralGroundPitch(&pos, yaw, a, b); }
#define Item_ProbeLateralGroundPitch Item_ProbeLateralGroundPitch_ByValue
#endif
extern void Item_RenderCharacterScaledFromJoint12(ItemObject *self, Vec ofs, Vec rot, int flag, float scale);
extern float *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(float *out, float *mtx);
extern int SoundMgr_CountActiveSEInstances(int se);
extern void SoundMgr_PlaySE_Positional(int se, Vec pos, int ch);
#ifdef __MWERKS__
extern void SoundMgr_PlaySE_WithChannel(int se, Vec pos, int ch);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SoundMgr_PlaySE_WithChannel(int, Vec *, int);
static inline void SoundMgr_PlaySE_WithChannel_ByValue(int se, Vec pos, int ch) { SoundMgr_PlaySE_WithChannel(se, &pos, ch); }
#define SoundMgr_PlaySE_WithChannel SoundMgr_PlaySE_WithChannel_ByValue
#endif
extern void SoundMgr_StopSE_OrSpecial(int se, int ch);
extern void Vec2_RotateY(float *dst, float *src, float yaw);
extern float Vec3_ToYaw(float *v);
extern void fn_801B129C(float *pos);
extern void fn_801B14B8(void *driver, void *target);
extern void fn_801B158C(void *driver, void *target);
extern void fn_801B1660(void *driver, void *target);
extern void fn_801B1D5C(void *driver, void *target, int remap, int flag);

extern int g_ccClass;
extern const float lbl_806D5DE0;
extern const float lbl_806D5DE8;
extern const float lbl_806D5DEC;
extern const float lbl_806D5DF4;
extern const float lbl_806D5DF8;
extern const float lbl_806D5DFC;
extern const float lbl_806D5E00;
extern const float lbl_806D5E04;
extern const float lbl_806D5E08;
extern const float lbl_806D5E0C;
extern const float lbl_806D5E10;
extern const float lbl_806D5E14;
extern const float lbl_806D5E18;
extern const float lbl_806D5E1C;
extern const float lbl_806D5E20;
extern Vec TaruItem_Tick_HeldAndHoming_25_rodata_8032F440;
extern Vec TaruItem_Tick_HeldAndHoming_25_rodata_8032F44C;

static inline void TaruItem_StopRollSE(ItemWorkCommon *sub)
{
    if (sub->rollSeCh >= 0) {
        SoundMgr_StopSE_OrSpecial(0xbd, sub->rollSeCh);
        sub->rollSeCh = -1;
    }
}

#pragma exceptions on
void TaruItem_Tick_HeldAndHoming_25(ItemObject *self, ItemWorkCommon *sub)
{
    Vec wallResult;
    int landed;
    float groundY;
    int collision;
    float speedCap;
    float range;

    switch (self->step) {
    case 0:
        self->step = (unsigned char)self->step + 1;
        self->subStep = 0;
        /* fallthrough */
    case 1:
        switch (self->subStep) {
        case 0:
            sub->u00.directHit = 0;
            self->sprite.animated = 1;
            self->sprite.alpha = lbl_806D5DE0;
            self->subStep = (unsigned char)self->subStep + 1;
            /* fallthrough */
        case 1:
            Item_RenderCharacterScaledFromJoint12(self, TaruItem_Tick_HeldAndHoming_25_rodata_8032F440, TaruItem_Tick_HeldAndHoming_25_rodata_8032F44C, 1, lbl_806D5E18);
            if (FinalLapCoinJump_CheckActiveForObject(sub->driver) != 0) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch (sub->launch) {
            case 1:
                self->sprite.animated = 1;
                sub->launch = 0;
                sub->u00.directHit = 1;
                Item_InitLaunchFromKart(lbl_806D5DE8, lbl_806D5E1C, self, &sub->anchor.x);
                self->step = (unsigned char)self->step + 1;
                self->subStep = 0;
                return;
            case 2:
                sub->launch = 0;
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                return;
            }
            Mtx44_GetTranslation_RowMajor(&sub->anchor.x,
                                          KartDriver_GetJointByIdx(sub->driver, 0xc));
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->hitState = 1;
            self->sprite.castShadow = 1;
            sub->timers[0] = 600;
            sub->timers[2] = 0;
            sub->timers[1] = 0;
            sub->directHit = 0;
            sub->bounces = 8;
            sub->rollSeCh = -1;
            self->subStep = (unsigned char)self->subStep + 1;
            /* fallthrough */
        case 1:
            break;
        }
        self->velocity.y = self->velocity.y + lbl_806D5DF4;
        range = (g_ccClass == 0) ? lbl_806D5DF8 : lbl_806D5DFC;
        speedCap = (g_ccClass == 0) ? lbl_806D5E00 : lbl_806D5E04;
        Item_AccelClampVelocity(self, speedCap, range);
        fn_801B129C(&self->position.x);
        self->rotation.x = BuildOrientationFromYaw(lbl_806D5DEC + self->rotation.x);
        self->rotation.y =
            AngleStepTowards_Shortest(self->rotation.y, Vec3_ToYaw(&self->velocity.x), lbl_806D5E08);
        Item_DecayVelocityScalar(self, lbl_806D5DE8);
        collision = ItemCollision_Check(self);
        switch (collision) {
        case 1:
            fn_801B1D5C(sub->driver, ItemTracker_GetTargetKart(self),
                        (short)ItemAlias_HitRemapLookup(self->kind), 0);
            /* fallthrough */
        case 2:
            if (collision == 2) {
                fn_801B1660(sub->driver, ItemTracker_GetTargetKart(self));
            }
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            TaruItem_StopRollSE(sub);
            if (collision == 1) {
                sub->directHit = 1;
            } else {
                sub->directHit = 0;
            }
            self->state = 2;
            self->step = 0;
            self->mode = 0;
            return;
        case 3:
            fn_801B158C(sub->driver, ItemTracker_GetTargetKart(self));
            Item_ComputeYawRelativeApproach(&self->velocity.x, ItemTracker_GetTargetKart(self),
                                            self->position, self->velocity);
            self->rotation.y = Vec3_ToYaw(&self->velocity.x);
            ItemTracker_SetTrackPhase(self, 0);
            sub->timers[2] = 5;
            break;
        case 4:
            fn_801B14B8(sub->driver, ItemTracker_GetTargetKart(self));
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            TaruItem_StopRollSE(sub);
            self->state = 2;
            self->step = 0;
            self->mode = 3;
            return;
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (sub->timers[2] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((int)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            GetSpawnPosition(lbl_806D5DE0, lbl_806D5DE0, lbl_806D5DE0, &self->velocity.x);
            TaruItem_StopRollSE(sub);
            self->state = 2;
            self->step = 0;
            self->mode = 4;
            return;
        }
        if (Item_CheckWallCollision(self, (float *)&wallResult, 0) != 0) {
            if (sub->bounces != 0) {
                sub->bounces = sub->bounces - 1;
            }
            if (sub->bounces != 0) {
                Item_BounceOffWall(lbl_806D5E0C, lbl_806D5DE0, self, wallResult, 0, 3);
            } else {
                ItemTracker_ReleaseLock(self);
                self->hitState = 0;
                GetSpawnPosition(lbl_806D5DE0, lbl_806D5DE0, lbl_806D5DE0, &self->velocity.x);
                TaruItem_StopRollSE(sub);
                self->state = 2;
                self->step = 0;
                self->mode = 7;
                return;
            }
        }
        if (Item_AdvanceFallingDrop(self, lbl_806D5E10, &landed, &groundY) != 0) {
            if (landed != 0) {
                if (sub->timers[1] == 0) {
                    DrawEffect_ItemHitOriented_Spawn(self->position, self->velocity, 3);
                    sub->timers[1] = 3;
                }
                if (sub->directHit != 0) {
                    self->velocity.y = self->velocity.y * lbl_806D5DF4;
                } else {
                    self->velocity.y = self->velocity.y * lbl_806D5E20;
                }
                sub->directHit = 1;
                self->rotation.z = Item_ProbeLateralGroundPitch(
                    self->position, self->rotation.y, lbl_806D5DE8, self->position.y - groundY);
                if (lbl_806D5DEC < FAbs_FloatAsDouble(self->rotation.z)) {
                    if (lbl_806D5DE0 < self->rotation.z) {
                        Vec2_RotateY(&self->velocity.x, &self->velocity.x,
                                     lbl_806D5E14 * -(self->rotation.z - lbl_806D5DEC));
                    } else {
                        Vec2_RotateY(&self->velocity.x, &self->velocity.x,
                                     lbl_806D5E14 * -(lbl_806D5DEC + self->rotation.z));
                    }
                }
                if (sub->rollSeCh < 0) {
                    sub->rollSeCh = SoundMgr_CountActiveSEInstances(0xbd);
                    if (sub->rollSeCh >= 0) {
                        SoundMgr_PlaySE_Positional(0xbd, self->position, sub->rollSeCh);
                    }
                } else {
                    SoundMgr_PlaySE_WithChannel(0xbd, self->position, sub->rollSeCh);
                }
            } else {
                TaruItem_StopRollSE(sub);
            }
        } else {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            TaruItem_StopRollSE(sub);
            self->state = 2;
            self->step = 0;
            self->mode = 9;
            return;
        }
        if (sub->timers[0] != 0) {
            return;
        }
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        TaruItem_StopRollSE(sub);
        self->state = 2;
        self->step = 0;
        self->mode = 5;
        return;
    }
}
#pragma exceptions reset
