#include "game/types/ItemObject.h"
#include "game/types/TeresaWork.h"
#include "game/types/Vec.h"
#include "game/ItemEffectBusPrivate.h"

/* ItemObject_Teresa_TrackToKart_Sub (0x800E3C30): Teresa (Boo) item that
 * flies to the target kart's joint 13 and follows it. It plays its laugh
 * animations, then fades out. If the target becomes invincible (status
 * flag 0x10000) it bursts into six pieces and vanishes; while the target
 * is not in the stolen state its lifetime is cut short. */

extern const char lbl_8032E630[];
extern void GetSpawnPosition(Vec *out, float x, float y, float z);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float f);
extern void SpriteSlot_SetScale(void *slot, float s);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int ch);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);
extern void JointByName_GetWorldPosition(Vec *out, void *slot, const char *name);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void Effect_ExplosionPiece_Update(unsigned char *self);
extern void Vec3_Copy(Vec *dst, const Vec *src);
extern float Rand_RangeFloat(float lo, float hi);
extern void Vec2_RotateX(Vec *out, const Vec *in, float angle);
extern void Vec2_RotateY(Vec *out, const Vec *in, float angle);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);
extern void Vec3_Subtract_DestFirst(Vec *out, const Vec *a, const Vec *b);
extern void Vec3_Scale(float s, Vec *out, const Vec *in);
extern void Vec3_Add_DestFirst(Vec *out, const Vec *a, const Vec *b);
extern float Vec3_HorizontalYawTo(const Vec *from, const Vec *to);
extern float AngleStepTowards_Shortest(float current, float target, float step);
extern float KartFxParam_GetConst1p5(void *driver);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);

static inline unsigned char has_flag(ItemEffectBus *st, unsigned long long mask)
{
    unsigned char result;

    if ((st->mask & mask) == 0) {
        result = 0;
    } else {
        result = 1;
    }
    return result;
}

extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);

static void Teresa_Burst(ItemObject *self, TeresaWork *sub)
{
    Vec jpos;
    Vec se;
    unsigned char *e;
    int i;

    JointByName_GetWorldPosition(&jpos, &self->sprite, lbl_8032E630);
    for (i = 0; i < 6; i++) {
        e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
        if (e != 0) {
            Vec3_Copy((Vec *)(e + 0x8C), &jpos);
            GetSpawnPosition((Vec *)(e + 0xA4), 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
            Vec2_RotateX((Vec *)(e + 0xA4), (Vec *)(e + 0xA4), 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            Vec2_RotateY((Vec *)(e + 0xA4), (Vec *)(e + 0xA4), 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            e[0x190] = 1;
            e[0x191] = 2;
            e[0x192] = 1;
            *(void **)(e + 0x11C) = sub->target;
            GetSpawnPosition((Vec *)(e + 0x120), 1.0f, 1.0f, 1.0f);
            e[0x193] = 1;
        }
    }
    se = self->position;
    SoundMgr_PlaySE_Positional(0x87, &se, 0);
    self->sprite.animated = 0;
    self->state = 3;
    self->step = 0;
}

static void Teresa_OrbitBack(ItemObject *self, TeresaWork *sub)
{
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
        sub->timers[0] = 30;
        self->step++;
    case 1:
        break;
    }
    Item_DecayVelocityScalar(self, 1.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.0f, 0.26179934f) != 0) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}

static void Teresa_TetherToKart(ItemObject *self, TeresaWork *sub)
{
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        sub->u14.groundY = 0.0f;
        sub->tetherScale = self->scale;
        self->step++;
    case 1:
        break;
    }
    if (Item_AdvanceTetherToJoint13(sub->tetherScale, 0.087266445f, 0.087266445f, self, &sub->u14.groundY) != 0) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}

void ItemObject_Teresa_TrackToKart_Sub(ItemObject *self, TeresaWork *sub)
{
    float root[4][4];
    Vec trans;
    Vec target;
    Vec diff;
    Vec se1;
    Vec se2;
    Vec local;
    Vec se3;
    Vec jpos;
    unsigned char *e;
    int i;

    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        sub->timers[0] = 1800;
        sub->timers[2] = 10;
        sub->u14.groundY = 0.0f;
        se1 = self->position;
        SoundMgr_PlaySE_Positional(0x88, &se1, 0);
        self->step++;
    case 1:
        if (self->sprite.state == 1) {
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
        }
        if (sub->timers[0] == 0 && self->sprite.state == 2) {
            se2 = self->position;
            SoundMgr_PlaySE_Positional(0x88, &se2, 0);
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 4, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            sub->timers[1] = 40;
            self->step++;
        }
        break;
    case 2:
        if (sub->timers[1] == 0) {
            self->sprite.alpha -= 0.05f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                return;
            }
        }
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(sub->target)) {
        self->sprite.flags |= 2;
    } else {
        self->sprite.flags &= ~2;
    }
    if (sub->target != 0 && sub->timers[2] == 0) {
        ItemEffectBus *st = sub->target->itemBus;
        if (has_flag(st, 0x10000ULL)) {
            JointByName_GetWorldPosition(&jpos, &self->sprite, lbl_8032E630);
            for (i = 0; i < 6; i++) {
                e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
                if (e != 0) {
                    Vec3_Copy((Vec *)(e + 0x8C), &jpos);
                    GetSpawnPosition((Vec *)(e + 0xA4), 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
                    Vec2_RotateX((Vec *)(e + 0xA4), (Vec *)(e + 0xA4), 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                    Vec2_RotateY((Vec *)(e + 0xA4), (Vec *)(e + 0xA4), 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                    e[0x190] = 1;
                    e[0x191] = 2;
                    e[0x192] = 1;
                    *(void **)(e + 0x11C) = sub->target;
                    GetSpawnPosition((Vec *)(e + 0x120), 1.0f, 1.0f, 1.0f);
                    e[0x193] = 1;
                }
            }
            se3 = self->position;
            SoundMgr_PlaySE_Positional(0x87, &se3, 0);
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        } else if (!(st->mask & 2ULL)) {
            sub->timers[0] = 0;
        }
    }
    if (sub->target != 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetJointByIdx(sub->target, 13));
        Mtx44_GetTranslation_ColMajor(&trans, root);
        GetSpawnPosition(&target, 0.0f, 0.0f, -0.1f);
        local = target;
        Mtx44_TransformVec3(&target, root, &local);
        sub->u14.groundY += 0.05f;
        if (1.0f < sub->u14.groundY) {
            sub->u14.groundY = 1.0f;
        }
        if (1.0f == sub->u14.groundY) {
            Vec3_Copy(&self->position, &target);
        } else {
            Vec3_Subtract_DestFirst(&diff, &target, &self->position);
            Vec3_Scale(sub->u14.groundY, &diff, &diff);
            Vec3_Add_DestFirst(&self->position, &self->position, &diff);
        }
        self->rotation.y = AngleStepTowards_Shortest(self->rotation.y, Vec3_HorizontalYawTo(&self->position, &trans), 0.785398f);
    }
    Item_DecayVelocityScalar(self, 0.6f * KartFxParam_GetConst1p5(sub->target));
}

/* ItemObject_Teresa_GrabAndArc_Sub (0x800E40C8): Teresa (Boo) item held in
 * the character's hand, then thrown. Once thrown it homes in on the
 * tracked target and, on a hit, steals that kart's item (the ItemCollision
 * result picks the outcome) and switches to the track-to-kart state. Wall
 * hits, landing and timeouts end it with their own end codes in mode. */

extern int g_ccClass;
extern void *KartDriver_GetKartRootMtx(void *driver);
extern void Mtx44_GetTranslation_RowMajor(Vec *out, void *mtx);
extern float Vec3_ToYaw(const Vec *v);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern signed char ItemObject_GetGroundTypeAt(Vec *pos, float *outGroundY, int mode);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
extern void RaceVoice_OnItemMove(Vec *pos);
extern void Item_HomingScanAndSteer(ItemObject *self, float *yaw, int mode);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(unsigned int itemId);
extern void RaceVoice_OnItemHitKart(void *a, void *kart, int remapId, int flag);
extern void ItemHit_Dispatch(ItemObject *self, int a, Vec *pos, int b);
extern void RaceVoice_OnItemBlocked(void *driver, void *target);
extern void RaceVoice_OnItemResult3(void *driver, void *target);
extern void RaceVoice_OnItemResult4(void *driver, void *target);
extern void Item_ComputeYawRelativeApproach(Vec *vel, void *kart, Vec *pos, Vec *prevVel);
extern int Item_CheckWallCollision(ItemObject *self, Vec *outNormal, int mode);
extern int Item_AdvanceProjectileSimple(float k1, float k2, ItemObject *self, float *anchor);

static void Teresa_Fade(ItemObject *self, TeresaWork *sub)
{
    switch (self->step) {
    case 0:
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 4, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        sub->timers[0] = 40;
        self->step++;
    case 1:
        break;
    }
    Item_DecayVelocityScalar(self, 1.0f);
    Vec3_Scale(0.9f, &self->velocity, &self->velocity);
    if (sub->timers[0] == 0) {
        self->sprite.alpha -= 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
        }
    }
}

void ItemObject_Teresa_GrabAndArc_Sub(ItemObject *self, TeresaWork *sub)
{
    Vec kartPos;
    Vec ground;
    Vec pos;
    Vec prevVel;
    int alias;

    switch (self->step) {
    case 0:
        if (self->variant != 0) {
            Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(sub->target));
            self->rotation.y = Vec3_HorizontalYawTo(&self->position, &kartPos);
            self->scale = 1.0f;
            self->sprite.alpha = 1.0f;
            self->state = 2;
            self->step = 0;
            self->mode = 0;
            return;
        }
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 5, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(-0.5f, -0.26179934f, 0.7f, self, 1);
            if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
                self->sprite.flags |= 2;
            } else {
                self->sprite.flags &= ~2;
            }
            switch (sub->launch) {
            case 1:
                sub->launch = 0;
                self->sprite.flags &= ~2;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                Item_InitLaunchFromKart(5.0f, 0.0f, self, &sub->anchor);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                sub->launch = 0;
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, 12));
            }
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->hitState = 1;
            self->sprite.castShadow = 1;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.5f);
            ground = self->position;
            ItemObject_GetGroundTypeAt(&ground, &sub->u14.groundY, 0);
            sub->u14.groundY = self->position.y - sub->u14.groundY;
            sub->timers[0] = 300;
            sub->timers[1] = 0;
            self->subStep++;
        case 1:
            if (self->sprite.state == 1) {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                self->subStep++;
            }
            break;
        case 2:
            Item_AccelClampVelocity(self, (g_ccClass == 0) ? 17.0f : 22.0f, (g_ccClass == 0) ? 1.0f : 2.0f);
            RaceVoice_OnItemMove(&self->position);
            break;
        }

        Item_HomingScanAndSteer(self, &self->rotation.y, 0);
        Item_DecayVelocityScalar(self, 1.0f);
        switch (ItemCollision_Check(self)) {
        case 1:
            alias = ItemAlias_HitRemapLookup(self->kind);
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self), alias, 0);
            sub->target = ItemTracker_GetTargetKart(self);
            ItemHit_Dispatch(self, 0, 0, 0);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 0;
            return;
        case 2:
            RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 1;
            return;
        case 3:
            RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
            sub->approach = 0;
            prevVel = self->velocity;
            pos = self->position;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), &pos, &prevVel);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            sub->timers[1] = 5;
            break;
        case 4:
            RaceVoice_OnItemResult4(sub->driver, ItemTracker_GetTargetKart(self));
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 3;
            return;
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (sub->timers[1] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((int)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
            if ((int)self->hitSource == 1) {
                self->state = 2;
                self->step = 0;
                self->mode = 4;
            } else {
                self->state = 2;
                self->step = 0;
                self->mode = 6;
            }
            return;
        }
        if (Item_CheckWallCollision(self, 0, 0) != 0) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
            self->state = 2;
            self->step = 0;
            self->mode = 7;
            return;
        }
        if (Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &sub->u14.groundY) == 0 && self->subStep == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 9;
            return;
        }
        if (sub->timers[0] == 0 && self->subStep == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 5;
        }
        break;
    }
}

/* ItemObject_Tick_Kind2b_Teresa (0x800E4760): Teresa (Boo) item. State 1
 * runs the hold/throw/homing logic (ItemObject_Teresa_GrabAndArc_Sub);
 * state 2 plays the ending picked by the end code in mode: track the
 * robbed kart, burst into pieces, tether back to the owner, orbit the kart
 * or fade away. */

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif
extern void SpriteSlot_Container_Free(void *self);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void ItemObject_Teresa_GrabAndArc_Sub(ItemObject *self, TeresaWork *sub);
extern void ItemObject_Teresa_TrackToKart_Sub(ItemObject *self, TeresaWork *sub);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#endif
extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);

static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void ItemObject_Tick_Kind2b_Teresa(ItemObject *self)
{
    TeresaWork *sub = (TeresaWork *)self->work;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x2B);
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        ItemObject_Teresa_GrabAndArc_Sub(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            ItemObject_Teresa_TrackToKart_Sub(self, sub);
            break;
        case 1:
            Teresa_Burst(self, sub);
            break;
        case 3:
            Teresa_TetherToKart(self, sub);
            break;
        case 4:
            Teresa_Burst(self, sub);
            break;
        case 6:
            Teresa_OrbitBack(self, sub);
            break;
        case 7:
            Teresa_Burst(self, sub);
            break;
        case 9:
            Teresa_Fade(self, sub);
            break;
        case 5:
            Teresa_Fade(self, sub);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }

    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    Timer_Tick(&sub->timers[0]);
    Timer_Tick(&sub->timers[1]);
    Timer_Tick(&sub->timers[2]);
    Timer_Tick(&sub->timers[3]);
}

