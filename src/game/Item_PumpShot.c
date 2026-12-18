/* ---- Item_PumpShot.c ---- */
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/types/LauncherItemWork.h"
#include "game/types/DrawEffect.h"
#include "game/ItemEffectBusPrivate.h"

extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int enable);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void Item_BendVelocityByGroundProbe(void *vel, float *pos, float yaw, float k1, float k2);
extern signed char ItemObject_GetGroundTypeAt(void *, float *outGroundY, int flag);
extern void Item_HomingScanAndSteer(ItemObject *self, float *heading, int flag);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
extern int ItemAlias_HitRemapLookup(int itemId);
extern void RaceVoice_OnItemHitKart(void *driver, void *target, int remap, int flag);
extern void RaceVoice_OnItemBlocked(void *driver, void *target);
extern void RaceVoice_OnItemResult3(void *driver, void *target);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
extern char * DrawEffect_SpawnDirect(void *);
extern void TwinSpriteOverlay_Update(void);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, float *pos, int flag);
static inline void SoundMgr_PlaySE_Positional_ByValue(int se, Vec pos, int flag) { SoundMgr_PlaySE_Positional(se, (float *)&pos, flag); }
extern void Item_ComputeYawRelativeApproach(float *vel, void *target, float *pos, float *outVel);
extern float Vec3_ToYaw(float *v);
extern void GetSpawnPosition(void *, float x, float y, float z);
extern int Item_CheckWallCollision(ItemObject *self, void *out, void *out2);
extern int Item_AdvanceProjectileSimple(float k1, float k2, ItemObject *self, void *);
extern int g_ccClass;

void Item_PumpShot_Homing(ItemObject *self, ItemWorkCommon *sub)
{
    Vec wallN;
    Vec wallPos;
    Vec bendPos;
    Vec posCopy;
    Vec sePos;
    Vec localPos;
    Vec localVel;
    Vec sePos4;
    Vec sePos7;
    float range;
    float speedCap;
    int collision;
    char *e;

    switch (self->step) {
    case 0:
        speedCap = (g_ccClass == 0) ? 12.0f : 17.0f;
        bendPos = self->position;
        Item_BendVelocityByGroundProbe(&self->velocity, (float *)&bendPos, self->rotation.y, speedCap, 0.0f);
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->hitState = 1;
        self->sprite.castShadow = 1;
        posCopy = self->position;
        ItemObject_GetGroundTypeAt((float *)&posCopy, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        sub->timers[0] = 300;
        sub->timers[1] = 0;
        self->step++;
    case 1:
        break;
    }
    Item_HomingScanAndSteer(self, &self->rotation.y, 0);
    range = (g_ccClass == 0) ? 1.0f : 2.0f;
    speedCap = (g_ccClass == 0) ? 12.0f : 17.0f;
    Item_AccelClampVelocity(self, speedCap, range);
    Item_DecayVelocityScalar(self, 3.0f);
    collision = ItemCollision_Check(self);
    switch (collision) {
    case 1:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                    (short)ItemAlias_HitRemapLookup(self->kind), 0);
    case 2:
        if (collision == 2) {
            RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        }
        sub->target = ItemTracker_GetTargetKart(self);
        if (collision == 1) {
            ItemHit_Dispatch(self, 0, 0, 0);
            if (sub->target->visible_238 != 0) {
                e = (void *)DrawEffect_SpawnDirect(TwinSpriteOverlay_Update);
                *(void **)(e + 0x11c) = sub->target;
            }
        }
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        sePos = self->position;
        SoundMgr_PlaySE_Positional(0xd1, (float *)&sePos, 0);
        self->state = 2;
        self->step = 0;
        self->mode = 0;
        return;
    case 3:
        RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
        sub->homing = 0;
        localVel = self->velocity;
        localPos = self->position;
        Item_ComputeYawRelativeApproach(&self->velocity.x, ItemTracker_GetTargetKart(self),
                                        (float *)&localPos, (float *)&localVel);
        self->rotation.y = Vec3_ToYaw(&self->velocity.x);
        ItemTracker_SetTrackPhase(self, 0);
        sub->timers[1] = 5;
        break;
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
        if ((int)self->hitSource == 1) {
            GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
            sePos4 = self->position;
            SoundMgr_PlaySE_Positional(0xd1, (float *)&sePos4, 0);
            self->state = 2;
            self->step = 0;
            self->mode = 4;
            return;
        }
        self->state = 2;
        self->step = 0;
        self->mode = 6;
        return;
    }
    if (Item_CheckWallCollision(self, &wallN, &wallPos) != 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->position.x = wallPos.x;
        self->position.z = wallPos.z;
        GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
        self->rotation.y = Vec3_ToYaw((float *)&wallN);
        sePos7 = self->position;
        SoundMgr_PlaySE_Positional(0xd1, (float *)&sePos7, 0);
        self->state = 2;
        self->step = 0;
        self->mode = 7;
        return;
    }
    if (Item_AdvanceProjectileSimple(15.0f, 1.0f, self, &sub->u14.groundY) == 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->sprite.animated = 0;
        self->state = 3;
        return;
    }
    if (sub->timers[0] != 0) {
        return;
    }
    ItemTracker_ReleaseLock(self);
    self->hitState = 0;
    self->state = 2;
    self->step = 0;
    self->mode = 5;
}

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void Item_PumpShot_Homing(ItemObject *self, ItemWorkCommon *sub);
extern void Effect_DustScatter_Update(void);
extern void Effect_HitFlash_Update(void);
extern void EffectVfx82_FieldItemDropPuff_Tick(void);
extern void Vec3_Copy(void *dst, void *src);
extern float Rand_RangeFloat(float lo, float hi);
extern void Vec2_RotateX(void *dst, void *src, float a);
extern void Vec2_RotateY(void *dst, void *src, float a);
extern float BuildOrientationFromYaw(float yaw);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_PumpShot(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;
    Vec gpos;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x99);
        self->hitPriority = 2;
        self->hitState = 0;
        self->scale = 3.0f;
        self->state = 1;
        self->step = 0;
    case 1:
        Item_PumpShot_Homing(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0: {
            int i;
            unsigned char *e;
            for (i = 0; i < 5; i++) {
                e = (void *)DrawEffect_SpawnDirect(Effect_DustScatter_Update);
                if (e) {
                    *(int *)(e + 0x10) = 2;
                    Vec3_Copy(e + 0x8C, &self->position);
                    GetSpawnPosition(e + 0xA4, 0.0f, 0.0f, Rand_RangeFloat(0.8f, 1.2f));
                    Vec2_RotateX(e + 0xA4, e + 0xA4, 0.017453289f * Rand_RangeFloat(-90.0f, -30.0f));
                    Vec2_RotateY(e + 0xA4, e + 0xA4, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                    *(int *)(e + 0x11C) = (int)sub->target;
                }
            }
            self->sprite.animated = 0;
            self->state = 3;
        } break;
        case 4: {
            int i;
            unsigned char *e;
            for (i = 0; i < 5; i++) {
                e = (void *)DrawEffect_SpawnDirect(Effect_DustScatter_Update);
                if (e) {
                    *(int *)(e + 0x10) = 2;
                    Vec3_Copy(e + 0x8C, &self->position);
                    GetSpawnPosition(e + 0xA4, 0.0f, 0.0f, Rand_RangeFloat(0.8f, 1.2f));
                    Vec2_RotateX(e + 0xA4, e + 0xA4, 0.017453289f * Rand_RangeFloat(-90.0f, -30.0f));
                    Vec2_RotateY(e + 0xA4, e + 0xA4, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                    *(int *)(e + 0x11C) = (int)sub->target;
                }
            }
            self->sprite.animated = 0;
            self->state = 3;
        } break;
        case 6:
            switch (self->step) {
            case 0: {
                int i;
                unsigned char *e;
                for (i = 0; i < 5; i++) {
                    e = (void *)DrawEffect_SpawnDirect(Effect_HitFlash_Update);
                    if (e) {
                        *(int *)(e + 0x10) = 2;
                        Vec3_Copy(e + 0x8C, &self->position);
                        *(int *)(e + 0xCC) = (int)self->hitBy;
                    }
                }
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
                sub->timers[0] = 30;
                self->step++;
            }
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 3.0f);
            if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.5235987f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7: {
            int i;
            unsigned char *e;
            for (i = 0; i < 5; i++) {
                e = (void *)DrawEffect_SpawnDirect(Effect_DustScatter_Update);
                if (e) {
                    *(int *)(e + 0x10) = 2;
                    Vec3_Copy(e + 0x8C, &self->position);
                    GetSpawnPosition(e + 0xA4, 0.0f, 0.0f, Rand_RangeFloat(0.8f, 1.2f));
                    Vec2_RotateX(e + 0xA4, e + 0xA4, 0.017453289f * Rand_RangeFloat(-90.0f, -30.0f));
                    Vec2_RotateY(e + 0xA4, e + 0xA4,
                                 BuildOrientationFromYaw(0.017453289f * Rand_RangeFloat(90.0f, 270.0f) +
                                                         self->rotation.y));
                }
            }
            e = (void *)DrawEffect_SpawnDirect(EffectVfx82_FieldItemDropPuff_Tick);
            if (e) {
                Vec3_Copy(e + 0x8C, &self->position);
                GetSpawnPosition(e + 0x98, 0.0f, 3.141592f + self->rotation.y, 0.0f);
            }
            self->sprite.animated = 0;
            self->state = 3;
        } break;
        case 5:
            switch (self->step) {
            case 0:
                gpos = self->position;
                ItemObject_GetGroundTypeAt(&gpos, &sub->u14.groundY, 0);
                sub->u14.groundY = self->position.y - sub->u14.groundY;
                self->step++;
            case 1:
                Item_DecayVelocityScalar(self, 3.0f);
                Item_AdvanceProjectileSimple(15.0f, 1.0f, self, &sub->u14.groundY);
                self->sprite.alpha = self->sprite.alpha - 0.1f;
                if (self->sprite.alpha < 0.0f) {
                    self->sprite.animated = 0;
                    self->state = 3;
                    self->step = 0;
                }
                break;
            }
            break;
        }
        break;
    case 3:
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}

/* Triple-item throw phase: swing the held item, aim at the nearest kart and release it. */

extern void AnimState_SetGlobalScale(void *anim, float s);
extern void AnimState_SetEnabledTimers(void *anim, float t);
extern void AnimState_Step(void *anim);
extern float AnimState_GetTotalScaleX(void *anim);
extern float AnimState_GetTotalScaleY(void *anim);
extern float AnimState_GetTotalScaleZ(void *anim);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, void *);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
#ifdef __MWERKS__
extern void *FindNearestDriverWithinConeAndRadius(Vec pos, void *kart, int flag, float yaw, float cone, float radius);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void * FindNearestDriverWithinConeAndRadius(Vec *, void *, int, float, float, float);
static inline void * FindNearestDriverWithinConeAndRadius_ByValue(Vec pos, void *kart, int flag, float yaw, float cone, float radius) { return FindNearestDriverWithinConeAndRadius(&pos, kart, flag, yaw, cone, radius); }
#define FindNearestDriverWithinConeAndRadius FindNearestDriverWithinConeAndRadius_ByValue
#endif
extern ItemObject *ItemObject_SpawnWithAlias(int id, int alias);
extern void JointByName_GetWorldPosition(void *out, void *slot, char *name);
extern void KartBurstShard_SpawnSet(unsigned char *fx);
extern int KartCharacterParam_GetIdentityIndex(void *kart);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Matrix4_Identity(void *);
extern void Matrix4_Multiply(void *, void *, void *);
extern void Matrix4_PreMultiplyRotX(float a, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotY(float a, void *, void *);
extern void Matrix4_PreMultiplyTranslation(float x, float y, float z, float dst[4][4], float src[4][4]);
extern float Mtx44_GetPitchOfPosZ_Padded(void *m);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
extern void Mtx44_GetTranslation_RowMajor(void *out, void *m);
extern float Mtx44_GetYawOfPosZ_Padded(void *m);
extern void Mtx44_Lerp(float dst[4][4], float a[4][4], float b[4][4], float t);
extern void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(void *out, float m[4][4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(void *, float m[4][4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(void *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
#ifdef __MWERKS__
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *);
static inline void Mtx44_Translate_ByValue(float dst[4][4], float src[4][4], Vec v) { Mtx44_Translate(dst, src, &v); }
#define Mtx44_Translate Mtx44_Translate_ByValue
#endif
extern void Mtx_TransposeToMtx44(void *, void *src);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int anim, float frame);
extern void SpriteSlot_SetJointScaleByName(void *slot, char *name, float x, float y, float z);
extern void SpriteSlot_TickAnim(void *slot);
extern float Mtx44_GetZAxisScale(float m[4][4]);

extern float g_pumpSwingStep; /* swing speed */
extern float g_pumpSwingMax; /* swing limit */
extern float g_pumpAimRadius; /* aim radius */
extern float g_pumpAimCone; /* aim cone */
extern char lbl_80332498[];
extern char lbl_803324AC[];
extern Vec g_pumpMountOffsets[13];

#define KART_FLAGS(k) ((k)->itemBus->mask)

/* Places an effect's matrix so that its origin sits on the named joint of self. */
static inline void PlaceAtJoint(unsigned char *fx, ItemObject *self, char *name)
{
    float m[4][4];
    Vec jp;
    Vec tr;

    JointByName_GetWorldPosition(&jp, &self->sprite, name);
    Mtx_TransposeToMtx44(m, self->sprite.matrix);
    Mtx44_GetTranslation_ColMajor(&tr, m);
    Matrix4_PreMultiplyTranslation(-tr.x + jp.x, -tr.y + jp.y, -tr.z + jp.z, m, m);
    DbgScene_CopyMatrix3x4Transpose(fx + 0x48, m);
}

/* Steps the two joint-scale animations and applies them to the item's joints. */
static inline void ScaleJointsByAnim(ItemObject *self, void *a, void *b)
{
    AnimState_SetGlobalScale(a, 0.0f);
    AnimState_SetGlobalScale(b, 0.0f);
    AnimState_SetEnabledTimers(a, self->sprite.frame);
    AnimState_SetEnabledTimers(b, self->sprite.frame);
    AnimState_Step(a);
    AnimState_Step(b);
    SpriteSlot_SetJointScaleByName(&self->sprite, lbl_803324AC, AnimState_GetTotalScaleX(a),
                                   AnimState_GetTotalScaleY(a), AnimState_GetTotalScaleZ(a));
    SpriteSlot_SetJointScaleByName(&self->sprite, lbl_80332498, AnimState_GetTotalScaleX(b),
                                   AnimState_GetTotalScaleY(b), AnimState_GetTotalScaleZ(b));
}

void Item_Pump_MountedAimFire(ItemObject *self, LauncherItemWork *sub)
{
    float joint[4][4];
    float m[4][4];
    float prev[4][4];
    float r[4][4];
    Vec pos;
    float yaw;
    ItemObject *it;  /* also holds the burst effect below */

    switch (self->subStep) {
    case 0:
        sub->timers[0] = 600;
        sub->swing = 0.0f;
        sub->swingRight = 0;
        sub->mount = 0.0f;
        sub->unk_01C = 0.0f;
        sub->fire = 0;
        sub->timers[2] = 60;
        self->subStep++;
    case 1:
        sub->mount += 0.1f;
        if (1.0f < sub->mount) {
            sub->mount = 1.0f;
            self->subStep++;
        }
        break;
    case 2:
        sub->timers[1] = 10;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
        self->subStep++;
    case 3:
        if (sub->swingRight) {
            sub->swing += g_pumpSwingStep;
            if (g_pumpSwingMax < sub->swing) {
                sub->swing = g_pumpSwingMax;
                sub->swingRight = 0;
            }
        } else {
            sub->swing -= g_pumpSwingStep;
            if (sub->swing < -g_pumpSwingMax) {
                sub->swing = -g_pumpSwingMax;
                sub->swingRight = 1;
            }
        }
        if (sub->timers[1] == 0) {
            yaw = Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(sub->driver));
            yaw = BuildOrientationFromYaw(yaw + sub->swing);
            Mtx44_GetTranslation_RowMajor(&pos, KartDriver_GetKartRootMtx(sub->driver));
            sub->target = FindNearestDriverWithinConeAndRadius(pos, sub->driver, 1, yaw, g_pumpAimCone, g_pumpAimRadius);
            if (sub->target != 0 && (KART_FLAGS(sub->target) & 0x0080000000000000ULL) != 0) {
                sub->target = 0;
            }
            sub->fire = 1;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
            self->subStep++;
        } else if (sub->timers[0] == 0) {
            self->subStep = 5;
        }
        break;
    case 4:
        if (self->sprite.state == 1) {
            self->subStep = 2;
        }
        break;
    case 5:
        self->sprite.alpha -= 0.1f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    if (sub->timers[2] == 0 && (KART_FLAGS(sub->driver) & 0x0000040000000000ULL) == 0) {
        sub->timers[0] = 0;
    }

    Mtx_TransposeToMtx44(joint, KartDriver_GetJointByIdx(sub->driver, 15));
    Matrix4_Identity(m);
    Matrix4_PreMultiplyRotY(1.570796f, m, m);
    Mtx44_Translate(m, m, g_pumpMountOffsets[KartCharacterParam_GetIdentityIndex(sub->driver)]);
    Matrix4_Multiply(m, m, joint);
    if (self->subStep == 1) {
        if (sub->child != 0) {
            Mtx_TransposeToMtx44(prev, sub->child->sprite.matrix);
        } else {
            Mtx_TransposeToMtx44(prev, self->sprite.matrix);
        }
        Mtx44_Lerp(m, m, prev, sub->mount);
    }
    if (sub->child != 0) {
        DbgScene_CopyMatrix3x4Transpose(sub->child->sprite.matrix, m);
        it = sub->child;
        Mtx44_GetTranslation_RowMajor(&it->position, it->sprite.matrix);
        sub->child->sprite.animated = self->sprite.animated;
        sub->child->sprite.alpha = self->sprite.alpha;
    }

    self->scale = Mtx44_GetZAxisScale(m);
    GetSpawnPosition(&self->position, 0.0f, 1.0f, 0.0f);
    Mtx44_TransformVec3(&self->position, m, self->position);
    self->rotation.x = Mtx44_GetPitchOfPosZ_Padded(KartDriver_GetKartRootMtx(sub->driver));
    self->rotation.y = Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(sub->driver));
    Matrix4_Identity(r);
    Matrix4_PreMultiplyTranslation(0.0f, -1.0f, 0.0f, r, r);
    Matrix4_PreMultiplyRotY(1.570796f, r, r);
    Matrix4_PreMultiplyRotY(sub->swing, r, r);
    Mtx44_Scale_Uniform(self->scale, r, r);
    Matrix4_PreMultiplyRotX(self->rotation.x, r, r);
    Matrix4_PreMultiplyRotY(self->rotation.y, r, r);
    Mtx44_Translate(r, r, self->position);
    DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, r);

    /* The target tests both pointers as integers and loads them again below. */
    if (self->sprite.anim == 1 && *(unsigned int *)&sub->animA != 0 && *(unsigned int *)&sub->animB != 0) {
        void *a = sub->animA;
        void *b = sub->animB;

        ScaleJointsByAnim(self, a, b);
    }

    {
        int visible = self->sprite.animated;
        self->sprite.animated = 1;
        SpriteSlot_TickAnim(&self->sprite);
        self->sprite.animated = visible;
    }

    if (sub->fire) {
        it = ItemObject_SpawnWithAlias(0x9E, 0xFF);
        if (it != 0) {
            JointByName_GetWorldPosition(&it->position, &self->sprite, lbl_80332498);
            it->rotation.y = Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(sub->driver));
            it->rotation.y = BuildOrientationFromYaw(it->rotation.y + sub->swing);
            ((ItemWorkCommon *)it->work)->owner = sub->owner;
            ((ItemWorkCommon *)it->work)->driver = sub->driver;
            ((ItemWorkCommon *)it->work)->homing = sub->target;
        }
        if (self->sprite.animated) {
            it = (ItemObject *)DrawEffect_SpawnDirect(KartBurstShard_SpawnSet);
            PlaceAtJoint((unsigned char *)it, self, lbl_80332498);
            ((DrawEffect *)it)->driver = sub->driver;
            KartBurstShard_SpawnSet((unsigned char *)it);
        }
        SoundMgr_PlaySE_Positional_ByValue(0xD0, self->position, 0);
        sub->fire = 0;
    }
}

extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int a, float f);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern void Mtx_Copy(void *dst, void *src);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *src);
extern const float lbl_806D6A20;
extern const float lbl_806D6A18;
extern const float lbl_806D6A60;
extern const float g_pumpHandHeight;
extern const float g_pumpHandYaw;
extern const float g_pumpHandScale;

void Item_Pump_Held(ItemObject *self, LauncherItemWork *sub)
{
    float m0[16];
    float m1[16];
    ItemObject *o;

    switch (self->subStep) {
    case 0:
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, lbl_806D6A20);
        self->sprite.alpha = lbl_806D6A20;
        self->subStep++;
    case 1:
        GabyouItem_BuildLocalTransformFromHandJoint(g_pumpHandHeight, g_pumpHandYaw, g_pumpHandScale, self, 1);
        switch (sub->launch) {
        case 1:
            sub->launch = 0;
            self->sprite.alpha = lbl_806D6A18;
            self->step++;
            self->subStep = 0;
            break;
        case 2:
            sub->launch = 0;
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        }
        break;
    }
    if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    Matrix4_Identity(m0);
    Matrix4_PreMultiplyRotY(lbl_806D6A60, m0, m0);
    Mtx_TransposeToMtx44(m1, self->sprite.matrix);
    Matrix4_Multiply(m1, m0, m1);
    DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m1);
    SpriteSlot_TickAnim(&self->sprite);
    if (sub->child) {
        Mtx_Copy(sub->child->sprite.matrix, self->sprite.matrix);
        o = sub->child;
        Mtx44_GetTranslation_RowMajor(&o->position, o->sprite.matrix);
        sub->child->sprite.animated = self->sprite.animated;
        sub->child->sprite.alpha = self->sprite.alpha;
    }
}

/* ---- Item_Tick_Pump.c ---- */
#pragma push
#pragma use_lmw_stmw off
#include "game/types/ItemObject.h"
#include "game/types/LauncherItemWork.h"
#include "game/types/AnimEntry.h"
/* --- owned .data 0x80421DC8..0x80421F20 (tools/own_data.py) --- */
unsigned int g_pumpAnimACh8Keys[4] = { 0x00000000, 0x00000009, 0x0000000F, 0xFFFFFFFE };
unsigned int g_pumpAnimACh8Values[3] = { 0x3F800000, 0x3FA66666, 0x3F800000 };
unsigned int g_pumpAnimACh9Keys[5] = { 0x00000000, 0x00000004, 0x0000000A, 0x0000000F, 0xFFFFFFFE };
unsigned int g_pumpAnimACh9Values[4] = { 0x3F800000, 0x40000000, 0x3F800000, 0x3F800000 };
unsigned int g_pumpAnimACh10Keys[6] = { 0x00000000, 0x00000006, 0x0000000A, 0x0000000D, 0x0000000F, 0xFFFFFFFE };
unsigned int g_pumpAnimACh10Values[5] = { 0x3F800000, 0x40000000, 0x3F99999A, 0x3F800000, 0x3F800000 };
AnimEntry g_pumpAnimA[7] = {
    { 0, { 0, 0, 0 }, &g_pumpAnimACh8Keys },
    { 8, { 0, 0, 0 }, &g_pumpAnimACh8Values },
    { 0, { 0, 0, 0 }, &g_pumpAnimACh9Keys },
    { 9, { 0, 0, 0 }, &g_pumpAnimACh9Values },
    { 0, { 0, 0, 0 }, &g_pumpAnimACh10Keys },
    { 10, { 0, 0, 0 }, &g_pumpAnimACh10Values },
    { 13, { 0, 0, 0 }, 0 }
};
unsigned int g_pumpAnimBCh8Keys[5] = { 0x00000000, 0x00000004, 0x00000009, 0x0000000F, 0xFFFFFFFE };
unsigned int g_pumpAnimBCh8Values[4] = { 0x3F800000, 0x3F8CCCCD, 0x3FC66666, 0x3F800000 };
unsigned int g_pumpAnimBCh9Keys[6] = { 0x00000000, 0x00000005, 0x0000000A, 0x0000000C, 0x0000000F, 0xFFFFFFFE };
unsigned int g_pumpAnimBCh9Values[5] = { 0x3F800000, 0x3E800000, 0x3FD00000, 0x3F570A3D, 0x3F800000 };
unsigned int g_pumpAnimBCh10Keys[6] = { 0x00000000, 0x00000005, 0x0000000A, 0x0000000C, 0x0000000F, 0xFFFFFFFE };
unsigned int g_pumpAnimBCh10Values[5] = { 0x3F800000, 0x3EB851EC, 0x3FAA3D71, 0x3F800000, 0x3F800000 };
AnimEntry g_pumpAnimB[7] = {
    { 0, { 0, 0, 0 }, &g_pumpAnimBCh8Keys },
    { 8, { 0, 0, 0 }, &g_pumpAnimBCh8Values },
    { 0, { 0, 0, 0 }, &g_pumpAnimBCh9Keys },
    { 9, { 0, 0, 0 }, &g_pumpAnimBCh9Values },
    { 0, { 0, 0, 0 }, &g_pumpAnimBCh10Keys },
    { 10, { 0, 0, 0 }, &g_pumpAnimBCh10Values },
    { 13, { 0, 0, 0 }, 0 }
};
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void ItemObject_NullTick(ItemObject *self);
extern ItemObject *ItemObject_AllocFromPool(void (*fn)(ItemObject *));
extern void *AnimStatePool_Alloc(void *pool);
extern void AnimStatePool_Free(void *p);
extern void Item_Pump_Held(ItemObject *self, LauncherItemWork *sub);
extern void Item_Pump_MountedAimFire(ItemObject *self, LauncherItemWork *sub);
extern int g_pumpSpriteClass;
extern int g_pumpChildSpriteClass;

void Item_Tick_Pump(ItemObject *self)
{
    LauncherItemWork *sub = (LauncherItemWork *)self->work;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, (unsigned char)g_pumpSpriteClass);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.flags = 4;
        sub->child = ItemObject_AllocFromPool(ItemObject_NullTick);
        if (sub->child) {
            SpriteSlot_InitNonLoop(&sub->child->sprite, (unsigned char)g_pumpChildSpriteClass);
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&sub->child->sprite, 1);
        }
        sub->animA = AnimStatePool_Alloc(g_pumpAnimA);
        sub->animB = AnimStatePool_Alloc(g_pumpAnimB);
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            Item_Pump_Held(self, sub);
            break;
        case 1:
            Item_Pump_MountedAimFire(self, sub);
            break;
        }
        break;
    case 2:
        break;
    case 3:
        if (sub->animA) {
            AnimStatePool_Free(sub->animA);
        }
        if (sub->animB) {
            AnimStatePool_Free(sub->animB);
        }
        if (sub->child) {
            SpriteSlot_Container_Free(sub->child);
        }
        SpriteSlot_Container_Free(self);
        return;
    }
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}
#pragma pop

/* Where the pump sits on each kart, by KartCharacterParam_GetIdentityIndex. */
Vec g_pumpMountOffsets[13] = {
    { 0.0f, 3.0f, 0.0f }, { 0.0f, 4.0f, 0.0f }, { 0.0f, 2.0f, 0.0f },
    { 0.0f, 2.5f, 0.0f }, { 0.0f, 1.0f, -2.5f }, { 0.0f, 3.0f, 0.0f },
    { 0.0f, 1.5f, -0.5f }, { 0.0f, 3.0f, 0.0f }, { 0.0f, 4.0f, 0.0f },
    { 0.0f, 4.0f, 0.0f }, { 0.0f, 2.0f, 0.0f }, { 0.0f, 2.5f, 0.0f },
    { 0.0f, 1.5f, -1.0f }
};
