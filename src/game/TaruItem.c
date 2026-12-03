#include "game/types/Vec.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/TaruItemDispatch25Private.h"

/* TaruItem_OnGroundDriftTick_25 (0x800E9E94): the barrel rolling loose on
 * the ground.  After an optional linger time (none for kind 5) it fades out
 * and hands over to state 3.  Otherwise it falls, accelerates (class-
 * dependent), spins, steers its yaw towards the velocity, bounces off walls
 * and, on landing, tilts with the ground and veers down steep slopes. */

typedef struct TaruItem {
    unsigned char pad000[0x28];
    signed char visible;    /* 0x028 */
    unsigned char pad029[0x3];
    float alpha;            /* 0x02C */
    unsigned char pad030[0xA0 - 0x30];
    Vec pos;                /* 0x0A0 */
    float spin;             /* 0x0AC */
    float yaw;              /* 0x0B0 */
    float pitch;            /* 0x0B4 */
    Vec vel;                /* 0x0B8 */
    unsigned char pad0C4[0xC8 - 0xC4];
    signed char state;      /* 0x0C8 */
    signed char subState;   /* 0x0C9 */
    unsigned char pad0CA;
    signed char hitType;    /* 0x0CB */
} TaruItem;

typedef struct TaruTimers {
    unsigned int pad00;
    unsigned int linger; /* 0x04 */
} TaruTimers;

extern void GetSpawnPosition(Vec *out, float x, float y, float z);
extern int g_ccClass;

extern void Item_AccelClampVelocity(void *, float accel, float maxv);
extern float BuildOrientationFromYaw(float yaw);
extern float Vec3_ToYaw(void *);
extern float AngleStepTowards_Shortest(float cur, float target, float step);
extern void Item_DecayVelocityScalar(void *, float k);
extern int Item_CheckWallCollision(void *, void *, int mode);
#ifdef __MWERKS__
extern void Item_BounceOffWall(float restitution, float c, void *, Vec normal, int a, int b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
static inline void Item_BounceOffWall_ByValue(float restitution, float c, TaruItem *self, Vec normal, int a, int b) { Item_BounceOffWall(restitution, c, self, &normal, a, b); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#endif
extern int Item_AdvanceFallingDrop(void *, float gravity, int *landed, float *groundY);
#ifdef __MWERKS__
extern float Item_ProbeLateralGroundPitch(Vec pos, float yaw, float a, float b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeLateralGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeLateralGroundPitch_ByValue(Vec pos, float yaw, float a, float b) { return Item_ProbeLateralGroundPitch(&pos, yaw, a, b); }
#define Item_ProbeLateralGroundPitch Item_ProbeLateralGroundPitch_ByValue
#endif
extern float FAbs_FloatAsDouble(float x);
extern void Vec2_RotateY(void *, void *, float a);

#pragma exceptions on
void TaruItem_OnGroundDriftTick_25(TaruItem *self, TaruTimers *timers)
{
    Vec normal;
    int landed;
    float groundY;

    switch (self->subState) {
    case 0:
        if (self->hitType != 5) {
            timers->linger = 10;
        } else {
            timers->linger = 0;
        }
        self->subState++;
    case 1:
        break;
    }

    if (timers->linger == 0) {
        self->alpha -= 0.05f;
        if (self->alpha < 0.0f) {
            self->visible = 0;
            self->state = 3;
            self->subState = 0;
            return;
        }
    }

    self->vel.y += -0.2f;
    Item_AccelClampVelocity(self, g_ccClass == 0 ? 12.0f : 17.0f, g_ccClass == 0 ? 1.0f : 2.0f);
    self->spin = BuildOrientationFromYaw(0.26179934f + self->spin);
    self->yaw = AngleStepTowards_Shortest(self->yaw, Vec3_ToYaw(&self->vel), 0.17453289f);
    Item_DecayVelocityScalar(self, 5.0f);
    if (Item_CheckWallCollision(self, &normal, 0)) {
        Item_BounceOffWall(0.8f, 0.0f, self, normal, 0, 0);
    }
    if (Item_AdvanceFallingDrop(self, 1.6f, &landed, &groundY) && landed != 0) {
        self->vel.y *= -0.2f;
        self->pitch = Item_ProbeLateralGroundPitch(self->pos, self->yaw, 5.0f, self->pos.y - groundY);
        if (0.26179934f < FAbs_FloatAsDouble(self->pitch)) {
            if (0.0f < self->pitch) {
                Vec2_RotateY(&self->vel, &self->vel, 0.1f * -(self->pitch - 0.26179934f));
            } else {
                Vec2_RotateY(&self->vel, &self->vel, 0.1f * -(0.26179934f + self->pitch));
            }
        }
    }
}

/* TaruItem_Tick_HeldAndHoming_25 (0x800EA0E8): the barrel item while held
 * on the kart (state 1) and while rolling/homing after launch (state 2).
 * Structural twin of EggItem_Tick_HeldAndHoming_3B3C.
 * sub = self->work (ItemWorkCommon): timers[0] life, timers[1] landing burst,
 * timers[2] track timer, bounces = wall bounces left, rollSeCh = SE 0xbd channel. */

#ifdef __MWERKS__
extern void DrawEffect_ItemHitOriented_Spawn(Vec pos, Vec vel, int mode);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void DrawEffect_ItemHitOriented_Spawn(Vec *, Vec *, int);
static inline void DrawEffect_ItemHitOriented_Spawn_ByValue(Vec pos, Vec vel, int mode) { DrawEffect_ItemHitOriented_Spawn(&pos, &vel, mode); }
#define DrawEffect_ItemHitOriented_Spawn DrawEffect_ItemHitOriented_Spawn_ByValue
#endif
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern int ItemAlias_HitRemapLookup(int itemId);
extern int ItemCollision_Check(ItemObject *self);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int enable);
#ifdef __MWERKS__
extern void Item_ComputeYawRelativeApproach(float *vel, void *target, Vec pos, Vec curVel);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_ComputeYawRelativeApproach(float *, void *, Vec *, Vec *);
static inline void Item_ComputeYawRelativeApproach_ByValue(float *vel, void *target, Vec pos, Vec curVel) { Item_ComputeYawRelativeApproach(vel, target, &pos, &curVel); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
#endif
extern void Item_InitLaunchFromKart(float k1, float k2, void *self, float *vel);
extern void Item_RenderCharacterScaledFromJoint12(ItemObject *self, Vec ofs, Vec rot, int flag, float scale);
extern float *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(void *, void *);
extern int SoundMgr_CountActiveSEInstances(int se);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, void *pos, int ch);
/* the call sites that pass the position by value; the parameter is laid out like the argument copy */
static inline void SoundMgr_PlaySE_Positional_ByValue(int se, Vec pos, int ch) { SoundMgr_PlaySE_Positional(se, &pos, ch); }
#ifdef __MWERKS__
extern void SoundMgr_PlaySE_WithChannel(int se, Vec pos, int ch);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SoundMgr_PlaySE_WithChannel(int, Vec *, int);
static inline void SoundMgr_PlaySE_WithChannel_ByValue(int se, Vec pos, int ch) { SoundMgr_PlaySE_WithChannel(se, &pos, ch); }
#define SoundMgr_PlaySE_WithChannel SoundMgr_PlaySE_WithChannel_ByValue
#endif
extern void SoundMgr_StopSE_OrSpecial(int se, int ch);
extern void RaceVoice_OnItemMove(float *pos);
extern void RaceVoice_OnItemResult4(void *driver, void *target);
extern void RaceVoice_OnItemResult3(void *driver, void *target);
extern void RaceVoice_OnItemBlocked(void *driver, void *target);
extern void RaceVoice_OnItemHitKart(void *driver, void *target, int remap, int flag);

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
        RaceVoice_OnItemMove(&self->position.x);
        self->rotation.x = BuildOrientationFromYaw(lbl_806D5DEC + self->rotation.x);
        self->rotation.y =
            AngleStepTowards_Shortest(self->rotation.y, Vec3_ToYaw(&self->velocity.x), lbl_806D5E08);
        Item_DecayVelocityScalar(self, lbl_806D5DE8);
        collision = ItemCollision_Check(self);
        switch (collision) {
        case 1:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                        (short)ItemAlias_HitRemapLookup(self->kind), 0);
            /* fallthrough */
        case 2:
            if (collision == 2) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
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
            RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
            Item_ComputeYawRelativeApproach(&self->velocity.x, ItemTracker_GetTargetKart(self),
                                            self->position, self->velocity);
            self->rotation.y = Vec3_ToYaw(&self->velocity.x);
            ItemTracker_SetTrackPhase(self, 0);
            sub->timers[2] = 5;
            break;
        case 4:
            RaceVoice_OnItemResult4(sub->driver, ItemTracker_GetTargetKart(self));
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
            GetSpawnPosition((Vec *)&self->velocity, lbl_806D5DE0, lbl_806D5DE0, lbl_806D5DE0);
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
                GetSpawnPosition((Vec *)&self->velocity, lbl_806D5DE0, lbl_806D5DE0, lbl_806D5DE0);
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
                        SoundMgr_PlaySE_Positional_ByValue(0xbd, self->position, sub->rollSeCh);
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

extern void SpriteSlot_InitNonLoop(void *, int);
extern void SpriteSlot_SetJointVisibilityByName(void *, const void *, int, int);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *, int);
extern void *KartDriver_GetKartRootMtx(void *);
extern void Item_PrepareHitRebound(Item *, Vec3 *, Vec3 *, unsigned int *);
extern void ItemHit_Dispatch(Item *, int, int, void *);
extern void ShellPile_Spawn(Item *, TaruState *);
extern void Vec3_AddNormalizedXZ(Item *, Vec3 *, Vec3 *);
extern void Vec3_Add_DestFirst(Vec3 *, Vec3 *, Vec3 *);
extern float BuildOrientationFromYaw(float);
extern int Item_AdvanceTetherToJoint13(float, float, float, Item *, float *);
extern void ItemObject_DecrementCategoryBudget(Item *);
extern void SpriteSlot_Container_Free(Item *);
extern void Matrix4_Identity(float *);
extern void Mtx44_Scale_Uniform(float, float *, float *);
extern void Matrix4_PreMultiplyRotX(float, float *, float *);
extern void Matrix4_PreMultiplyRotY(float, float *, float *);
extern void Matrix4_PreMultiplyRotZ(float, float *, float *);
extern void Mtx44_Translate(float *, float *, Vec3 *);
extern void DbgScene_CopyMatrix3x4Transpose(void *, float *);
extern char lbl_8032F458[], lbl_8032F468[];
#pragma exceptions on
void TaruItem_Dispatch_25(Item *item)
{
    TaruState *state = (TaruState *)((char *)item + 0xec);
    float matrix[16];
    Vec3 translation;
    switch (item->phase) {
    case 0:
        SpriteSlot_InitNonLoop(item->sprite, 0x3b);
        SpriteSlot_SetJointVisibilityByName(item->sprite, lbl_8032F458, 0x10, 0);
        SpriteSlot_SetJointVisibilityByName(item->sprite, lbl_8032F468, 0x10, 1);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(item->sprite, 1);
        state->render = 1;
        item->flags8c = 4;
        item->tracking = 0;
        item->phase = 1;
        item->subphase = 0;
    case 1:
        TaruItem_Tick_HeldAndHoming_25((void *)item, (void *)state);
        break;
    case 2:
        switch (item->reason) {
        case 0: {
            Vec3 velocity, base;
            Mtx44_GetTranslation_RowMajor(&base, KartDriver_GetKartRootMtx(state->driver));
            switch (item->subphase) {
            case 0:
                Item_PrepareHitRebound(item, &state->offset, &state->velocity, &state->timer);
                item->subphase++;
                break;
            case 1: break;
            }
            if (state->timer == 0) {
                Vec3 sound;
                if (state->hit) ItemHit_Dispatch(item, 0, 0, state->driver);
                ShellPile_Spawn(item, state);
                sound = item->pos;
                SoundMgr_PlaySE_Positional(0xbe, &sound, 0);
                item->visible = 0;
                item->phase = 3;
                item->subphase = 0;
            } else {
                velocity = state->velocity;
                Vec3_AddNormalizedXZ(item, &state->offset, &velocity);
                Vec3_Add_DestFirst(&item->pos, &base, &state->offset);
                Item_DecayVelocityScalar(item, 5.0f);
                item->rotation.x = BuildOrientationFromYaw(0.26179934f + item->rotation.x);
            }
            break;
        }
        case 3:
            switch (item->subphase) {
            case 0:
                GetSpawnPosition((Vec *)&item->velocity, 0.0f, 0.0f, 0.0f);
                item->x3c = 0;
                state->height = 0.0f;
                state->lift = item->param;
                item->subphase++;
                break;
            case 1: break;
            }
            if (Item_AdvanceTetherToJoint13(state->lift, 0.087266445f, 0.087266445f, item, &state->height)) {
                item->visible = 0;
                item->phase = 3;
                item->subphase = 0;
            }
            break;
        case 4: {
            Vec3 sound;
            ShellPile_Spawn(item, state);
            sound = item->pos;
            SoundMgr_PlaySE_Positional(0xbe, &sound, 0);
            item->visible = 0;
            item->phase = 3;
            item->subphase = 0;
            break;
        }
        case 7: {
            Vec3 sound;
            ShellPile_Spawn(item, state);
            sound = item->pos;
            SoundMgr_PlaySE_Positional(0xbe, &sound, 0);
            item->visible = 0;
            item->phase = 3;
            item->subphase = 0;
            break;
        }
        case 9: TaruItem_OnGroundDriftTick_25((void *)item, (void *)state); break;
        case 5: TaruItem_OnGroundDriftTick_25((void *)item, (void *)state); break;
        case 1: case 2: case 6: case 8: break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(item);
        SpriteSlot_Container_Free(item);
        return;
    }
    Vec3_Add_DestFirst(&item->pos, &item->pos, &item->velocity);
    if (state->render) {
        Matrix4_Identity(matrix);
        Mtx44_Scale_Uniform(item->param, matrix, matrix);
        Matrix4_PreMultiplyRotX(item->rotation.x, matrix, matrix);
        Matrix4_PreMultiplyRotZ(item->rotation.z, matrix, matrix);
        Matrix4_PreMultiplyRotY(item->rotation.y, matrix, matrix);
        translation = item->pos;
        Mtx44_Translate(matrix, matrix, &translation);
        DbgScene_CopyMatrix3x4Transpose((char *)item + 0x48, matrix);
    }
    if (state->timer) state->timer--;
    if (state->timer2) state->timer2--;
    if (state->timer3) state->timer3--;
    if (state->timer4) state->timer4--;
}

