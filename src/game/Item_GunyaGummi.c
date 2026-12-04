/* ---- Item_GunyaGummi.c ---- */
#include "game/types/ItemObject.h"
#include "game/types/BounceItemWork.h"
#include "game/types/Vec.h"
#include "game/types/AnimEntry.h"

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern signed char ItemObject_GetGroundTypeAt(Vec *pos, float *outY, int a);
extern void GetSpawnPosition(void *, float x, float y, float z);
extern void Item_DecayVelocityScalar(void *, float k);
extern void Matrix4_Identity(void *m);
extern void Mtx44_Scale_PerAxis(void *m, void *src, float x, float y, float z);
extern void Matrix4_PreMultiplyRotX(float a, float *m, float *src);
extern void Matrix4_PreMultiplyRotY(float a, float *m, float *src);
extern void Mtx44_Translate(float *m, float *src, Vec *v);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, void *src);

void Item_GunyaGummi_SquashOnLanding(ItemObject *self, BounceItemWork *sub)
{
    float m[16];
    Vec pos;
    Vec tpos;
    float groundY;

    switch (self->step) {
    case 0:
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        sub->u14.groundY = 0.0f;
        self->step++;
    case 1:
        self->velocity.y += -0.10000000149011612f;
        self->rotation.x += 0.034906577318906784f;
        if (1.570796012878418f < self->rotation.x) {
            self->rotation.x = 1.570796012878418f;
        }
        pos = self->position;
        if (ItemObject_GetGroundTypeAt(&pos, &groundY, 0)) {
            if (self->position.y < groundY) {
                self->rotation.x = 1.570796012878418f;
                self->position.y = 1.0f + groundY;
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->step++;
            }
        } else {
            self->step = 3;
        }
        break;
    case 2:
        sub->u14.groundY += 0.30000001192092896f;
        if (0.9900000095367432f < sub->u14.groundY) {
            sub->u14.groundY = 0.9900000095367432f;
        }
        self->sprite.alpha = self->sprite.alpha - 0.05000000074505806f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        break;
    case 3:
        self->velocity.y += -0.10000000149011612f;
        self->rotation.x += 0.034906577318906784f;
        if (1.570796012878418f < self->rotation.x) {
            self->rotation.x = 1.570796012878418f;
        }
        self->sprite.alpha = self->sprite.alpha - 0.10000000149011612f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        break;
    }
    Item_DecayVelocityScalar(self, 2.0f);
    Matrix4_Identity(m);
    Mtx44_Scale_PerAxis(m, m, self->scale, self->scale, self->scale);
    Matrix4_PreMultiplyRotX(self->rotation.x, m, m);
    Mtx44_Scale_PerAxis(m, m, 1.0f + sub->u14.groundY, 1.0f - sub->u14.groundY, 1.0f + sub->u14.groundY);
    Matrix4_PreMultiplyRotY(self->rotation.y, m, m);
    tpos = self->position;
    Mtx44_Translate(m, m, &tpos);
    DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m);
}

extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *src);
extern void Item_PrepareHitRebound(ItemObject *self, void *a, void *b, void *c);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
extern void Effect_ExplosionPiece_Update(void);
extern unsigned char *DrawEffect_SpawnDirect(void (*fn)(void));
extern void Vec3_Copy(void *dst, void *src);
extern float Rand_RangeFloat(float lo, float hi);
extern void Vec2_RotateX(void *dst, void *src, float a);
extern void Vec2_RotateY(void *dst, void *src, float a);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int id, void *, int a);
extern void Vec3_AddNormalizedXZ(ItemObject *self, void *a, Vec *b);
extern void Vec3_Add_DestFirst(void *, void *, void *);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);

void Item_GunyaGummi_ReboundOffKart(ItemObject *self, BounceItemWork *sub)
{
    Vec root;
    Vec kpos;
    Vec pos;
    Vec dir;
    int i;
    unsigned char *e;

    Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(sub->target));
    switch (self->step) {
    case 0:
        Item_PrepareHitRebound(self, &sub->offset, &sub->anchor, &sub->timers[0]);
        self->step++;
    case 1:
        if (sub->timers[0] == 0) {
            if (sub->directHit) {
                ItemHit_Dispatch(self, 0, &self->position, sub->target);
            }
            Mtx44_GetTranslation_RowMajor(&kpos, KartDriver_GetKartRootMtx(sub->target));
            for (i = 0; i < 3; i++) {
                e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
                if (e) {
                    Vec3_Copy(e + 0x8C, &kpos);
                    GetSpawnPosition(e + 0xA4, 0.0f, 0.0f, 0.6000000238418579f * Rand_RangeFloat(0.699999988079071f, 1.2999999523162842f));
                    Vec2_RotateX(e + 0xA4, e + 0xA4, 0.017453288659453392f * Rand_RangeFloat(-60.0f, 0.0f));
                    Vec2_RotateY(e + 0xA4, e + 0xA4, 0.017453288659453392f * Rand_RangeFloat(-180.0f, 180.0f));
                    e[0x190] = 1;
                    e[0x191] = 3;
                    *(void **)(e + 0x11C) = sub->target;
                    e[0x192] = 0;
                    GetSpawnPosition(e + 0x120, 1.0f, 0.0f, 0.5f);
                    e[0x193] = 1;
                }
            }
            pos = self->position;
            SoundMgr_PlaySE_Positional(0x87, &pos, 0);
            self->step++;
        }
        break;
    case 2:
        self->sprite.alpha = self->sprite.alpha - 0.10000000149011612f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        break;
    }
    dir = sub->anchor;
    Vec3_AddNormalizedXZ(self, &sub->offset, &dir);
    Vec3_Add_DestFirst(&self->position, &root, &sub->offset);
    Item_DecayVelocityScalar(self, 2.0f);
    if (FinalLapCoinJump_CheckActiveForObject(sub->target)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
}

extern double sin(double);
extern float BuildOrientationFromYaw(float yaw);
extern int ItemCollision_Check(void *);
/* the call sites that pass the position by value; the parameter is laid out like the argument copy */
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *y, int n) { return ItemObject_GetGroundTypeAt(&pos, y, n); }
extern void ItemTracker_AcquireLock(void *);
extern void * ItemTracker_GetTargetKart(void *);
extern void ItemTracker_ReleaseLock(void *);
extern void ItemTracker_SetTrackPhase(void *, int phase);
extern void Item_BounceOffWall(float k1, float k2, void *, void *n, int se, int flag);
/* by-value call sites; the parameter is laid out like the argument copy */
static inline void Item_BounceOffWall_ByValue(float k1, float k2, ItemObject *self, Vec n, int se, int flag) { Item_BounceOffWall(k1, k2, self, &n, se, flag); }
extern int Item_CheckWallCollision(void *, void *, int flag);
extern void Item_ComputeYawRelativeApproach(void *, void *target, void *pos, void *v);
/* by-value call sites; the parameter is laid out like the argument copy */
static inline void Item_ComputeYawRelativeApproach_ByValue(void *vel, void *target, Vec pos, Vec v) { Item_ComputeYawRelativeApproach(vel, target, &pos, &v); }
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern float Vec3_ToYaw(void *);

void Item_GunyaGummi_BounceInPlace(ItemObject *self, BounceItemWork *w)
{
    Vec n;
    float y;
    int hit;

    switch (self->subStep) {
    case 0:
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->sprite.castShadow = 1;
        w->timers[1] = 0;
        w->u14.groundY = 0.0f;
        self->subStep++;
    case 1:
        break;
    }
    Item_DecayVelocityScalar(self, 2.0f);
    self->velocity.y += -0.1f;
    {
        float s = sin(w->u14.groundY);
        self->scale = self->scale / (0.2f * s + 1.0f);
    }
    w->u14.groundY = BuildOrientationFromYaw(0.34906578f + w->u14.groundY);
    {
        float s = sin(w->u14.groundY);
        self->scale = self->scale * (0.1f * s + 1.0f);
    }

    hit = ItemCollision_Check(self);
    switch (hit) {
    case 0:
        break;
    case 1:
    case 2:
        w->target = ItemTracker_GetTargetKart(self);
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        if (hit == 1) {
            w->directHit = 1;
        } else {
            w->directHit = 0;
        }
        self->state = 2;
        self->step = 0;
        self->mode = 0;
        return;
    case 3:
        w->approach = 0;
        Item_ComputeYawRelativeApproach_ByValue(&self->velocity, ItemTracker_GetTargetKart(self),
                                        self->position, self->velocity);
        self->rotation.y = Vec3_ToYaw(&self->velocity);
        ItemTracker_SetTrackPhase(self, 0);
        w->timers[1] = 5;
        break;
    case 5:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    if (w->timers[1] == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if (Item_CheckWallCollision(self, &n, 0)) {
        Item_BounceOffWall_ByValue(0.05f, 2.0f, self, n, 0xCB, 2);
        self->rotation.y = Vec3_ToYaw(&self->velocity);
    }
    if (ItemObject_GetGroundTypeAt_ByValue(self->position, &y, 0)) {
        if (self->position.y < y) {
            self->position.y = y;
            self->velocity.y = 1.5f;
            ItemTracker_ReleaseLock(self);
            self->state = 2;
            self->step = 0;
            self->mode = 8;
        }
    } else {
        ItemTracker_ReleaseLock(self);
        self->state = 2;
        self->step = 0;
        self->mode = 9;
    }
}

extern void Item_HomingScanAndSteer(void *self, float *heading, int flag);
extern void Item_AccelClampVelocity(void *self, float accel, float maxv);
extern int ItemAlias_HitRemapLookup(int itemId);
extern void RaceVoice_OnItemHitKart(void *driver, void *target, int remap, int flag);
extern void RaceVoice_OnItemBlocked(void *driver, void *target);
extern void RaceVoice_OnItemResult3(void *driver, void *target);
extern int Item_AdvanceProjectileSimple(float k1, float k2, void *self, float *anchor);
extern void RaceVoice_OnItemMove(float *pos);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#endif
extern int g_ccClass;

void Item_GunyaGummi_Thrown(ItemObject *self, BounceItemWork *sub)
{
    Vec wallResult;
    Vec posCopy;
    Vec localPos;
    Vec localVel;
    Vec sePos;
    Vec wallVec;
    Vec sePos2;
    float range;
    float speedCap;
    int collision;

    switch (self->subStep) {
    case 0:
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->hitState = 1;
        self->sprite.castShadow = 1;
        posCopy = self->position;
        ItemObject_GetGroundTypeAt((Vec *)&posCopy, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        sub->timers[0] = 300;
        sub->timers[1] = 0;
        self->subStep++;
    case 1:
        break;
    }
    Item_HomingScanAndSteer(self, &self->rotation.y, 0);
    range = (g_ccClass == 0) ? 1.0f : 2.0f;
    speedCap = (g_ccClass == 0) ? 17.0f : 22.0f;
    Item_AccelClampVelocity(self, speedCap, range);
    RaceVoice_OnItemMove(&self->position.x);
    Item_DecayVelocityScalar(self, 2.0f);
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
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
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
        sub->approach = 0;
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
            Vec3_Add_DestFirst(&self->velocity.x, &self->velocity.x, &self->hitImpulse.x);
            self->velocity.y = 2.0f;
            self->velocity.x *= 0.05f;
            self->velocity.z *= 0.05f;
            sePos = self->position;
            SoundMgr_PlaySE_Positional(0xcb, (float *)&sePos, 0);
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
    if (Item_CheckWallCollision(self, (float *)&wallResult, 0) != 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        wallVec = wallResult;
        Item_BounceOffWall(0.05f, 2.0f, self, (float *)&wallVec, 0xcb, 2);
        self->rotation.y = Vec3_ToYaw(&self->velocity.x);
        sePos2 = self->position;
        SoundMgr_PlaySE_Positional(0xcb, (float *)&sePos2, 0);
        self->step = 2;
        self->subStep = 0;
        return;
    }
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY) == 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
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
    self->state = 2;
    self->step = 0;
    self->mode = 5;
}

/* --- owned .data 0x80421FE0..0x8042209C (tools/own_data.py) --- */
unsigned int g_gunyaGummiHeldAnimCh8Keys[6] = { 0x00000000, 0x00000001, 0x0000000C, 0x0000002A, 0x0000003C, 0xFFFFFFFE };
unsigned int g_gunyaGummiHeldAnimCh8Values[5] = { 0x3F19999A, 0x3F0CCCCD, 0x3EA8F5C3, 0x3F933333, 0x3F19999A };
unsigned int g_gunyaGummiHeldAnimCh9Keys[6] = { 0x00000000, 0x00000001, 0x0000000F, 0x00000028, 0x0000003C, 0xFFFFFFFE };
unsigned int g_gunyaGummiHeldAnimCh9Values[5] = { 0x3F4CCCCD, 0x3F5C28F6, 0x3F947AE1, 0x3ECCCCCD, 0x3F4CCCCD };
unsigned int g_gunyaGummiHeldAnimCh10Keys[6] = { 0x00000000, 0x00000001, 0x00000015, 0x0000002F, 0x0000003C, 0xFFFFFFFE };
unsigned int g_gunyaGummiHeldAnimCh10Values[5] = { 0x3F0F5C29, 0x3F0F5C29, 0x3F6147AE, 0x3EB851EC, 0x3F0F5C29 };
AnimEntry g_gunyaGummiHeldAnim[7] = {
    { 0, { 0, 0, 0 }, &g_gunyaGummiHeldAnimCh8Keys },
    { 8, { 0, 0, 0 }, &g_gunyaGummiHeldAnimCh8Values },
    { 0, { 0, 0, 0 }, &g_gunyaGummiHeldAnimCh9Keys },
    { 9, { 0, 0, 0 }, &g_gunyaGummiHeldAnimCh9Values },
    { 0, { 0, 0, 0 }, &g_gunyaGummiHeldAnimCh10Keys },
    { 10, { 0, 0, 0 }, &g_gunyaGummiHeldAnimCh10Values },
    { 13, { 0, 0, 0 }, 0 }
};
/* Item_GunyaGummi_Held (0x80116DD0): item held in the driver's hand: spawn its
 * scaling anim state, follow the hand joint while held, and either launch
 * it (phase 1) or drop it (phase 2). */

typedef float Mtx44[4][4];

extern void *AnimStatePool_Alloc(void *pool);
extern void AnimStatePool_Free(void *anim);
extern float AnimState_GetTotalScaleX(void *anim);
extern float AnimState_GetTotalScaleY(void *anim);
extern float AnimState_GetTotalScaleZ(void *anim);
extern void AnimState_SetGlobalScale(void *anim, float scale);
extern void AnimState_Step(void *anim);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float a, float b, float c, ItemObject *self, int flag);
extern void Item_InitLaunchFromKart(float speed, float b, ItemObject *self, void *pos);
extern void *KartDriver_GetJointByIdx(void *driver, int idx);
extern void Matrix4_Multiply(Mtx44 a, Mtx44 b, Mtx44 out);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *joint);
extern void Mtx_TransposeToMtx44(Mtx44 dst, void *src);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *sprite, int anim, float frame);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *sprite, int enable);

void Item_GunyaGummi_Held(ItemObject *self, BounceItemWork *w)
{
    Mtx44 scale;
    Mtx44 m;

    switch (self->subStep) {
    case 0:
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        w->anim = AnimStatePool_Alloc(g_gunyaGummiHeldAnim);
        AnimState_SetGlobalScale(w->anim, 1.5f);
        self->sprite.animated = 1;
        self->sprite.alpha = 0.0f;
        self->subStep++;
    case 1:
        GabyouItem_BuildLocalTransformFromHandJoint(0.0f, 2.7925262f, 1.5f, self, 1);
        if (w->anim) {
            void *anim;
            float y;
            float z;
            AnimState_Step(anim = w->anim);
            Matrix4_Identity(scale);
            z = AnimState_GetTotalScaleZ(anim);
            y = AnimState_GetTotalScaleY(anim);
            Mtx44_Scale_PerAxis(scale, scale, AnimState_GetTotalScaleX(anim), y, z);
            Mtx_TransposeToMtx44(m, self->sprite.matrix);
            Matrix4_Multiply(m, scale, m);
            DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m);
        }
        if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        switch (w->launch) {
        case 1:
            self->sprite.animated = 1;
            w->launch = 0;
            if (w->anim) {
                AnimStatePool_Free(w->anim);
            }
            w->anim = 0;
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
            Item_InitLaunchFromKart(5.0f, 0.0f, self, &w->anchor);
            self->step++;
            self->subStep = 0;
            return;
        case 2:
            w->launch = 0;
            if (w->anim) {
                AnimStatePool_Free(w->anim);
            }
            w->anim = 0;
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        break;
    }
    Mtx44_GetTranslation_RowMajor(&w->anchor, KartDriver_GetJointByIdx(w->driver, 12));
}

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void Item_GunyaGummi_Held(ItemObject *self, BounceItemWork *w);
extern void Item_GunyaGummi_Thrown(ItemObject *self, BounceItemWork *w);
extern void Item_GunyaGummi_BounceInPlace(ItemObject *self, BounceItemWork *w);
extern void Item_GunyaGummi_ReboundOffKart(ItemObject *self, BounceItemWork *w);
extern void Item_GunyaGummi_SquashOnLanding(ItemObject *self, BounceItemWork *w);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(void *self);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern const float lbl_806D6AC0;
extern const float lbl_806D6AC4;
extern const float lbl_806D6AC8;

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_GunyaGummi(ItemObject *self)
{
    BounceItemWork *sub = (BounceItemWork *)self->work;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x92);
        self->hitPriority = 2;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            Item_GunyaGummi_Held(self, sub);
            break;
        case 1:
            Item_GunyaGummi_Thrown(self, sub);
            break;
        case 2:
            Item_GunyaGummi_BounceInPlace(self, sub);
            break;
        }
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item_GunyaGummi_ReboundOffKart(self, sub);
            break;
        case 4:
            Item_GunyaGummi_SquashOnLanding(self, sub);
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, lbl_806D6AC0, lbl_806D6AC0, lbl_806D6AC0);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
                sub->timers[0] = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, lbl_806D6AC4);
            if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], lbl_806D6AC8, lbl_806D6AC8)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 9:
            Item_GunyaGummi_SquashOnLanding(self, sub);
            break;
        case 5:
            Item_GunyaGummi_SquashOnLanding(self, sub);
            break;
        case 7:
            Item_GunyaGummi_SquashOnLanding(self, sub);
            break;
        case 8:
            Item_GunyaGummi_SquashOnLanding(self, sub);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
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

/* ---- Item_Tick_EiyoDrink.c ---- */
#pragma push
#pragma use_lmw_stmw off
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void Effect_BindRes25_Init(void);
extern unsigned char *DrawEffect_SpawnDirect(void (*fn)(void));
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(Vec *out, float (*m)[4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec *, float (*)[4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(Vec *out, float (*m)[4], Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
#ifdef __MWERKS__
extern void Effect_BuildYawPitchScaleMtx_48(unsigned char *e, Vec pos, float scale, float yaw);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Effect_BuildYawPitchScaleMtx_48(unsigned char *, Vec *, float, float);
static inline void Effect_BuildYawPitchScaleMtx_48_ByValue(unsigned char *e, Vec pos, float scale, float yaw) { Effect_BuildYawPitchScaleMtx_48(e, &pos, scale, yaw); }
#define Effect_BuildYawPitchScaleMtx_48 Effect_BuildYawPitchScaleMtx_48_ByValue
#endif
extern int g_eiyoDrinkSpriteClass;
extern float lbl_806D6B30;
extern float g_eiyoDrinkHandHeight;
extern float g_eiyoDrinkHandYaw;
extern float g_eiyoDrinkHandScale;
extern float g_eiyoDrinkFxHeight;
extern float g_eiyoDrinkFxScale;

void Item_Tick_EiyoDrink(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    Mtx44 m;
    Vec pos;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, (unsigned char)g_eiyoDrinkSpriteClass);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.alpha = lbl_806D6B30;
        w->fx = DrawEffect_SpawnDirect(Effect_BindRes25_Init);
        self->state = 1;
    case 1:
        break;
    }
    GabyouItem_BuildLocalTransformFromHandJoint(g_eiyoDrinkHandHeight, g_eiyoDrinkHandYaw, g_eiyoDrinkHandScale, self, 1);
    if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    if (w->fx) {
        GetSpawnPosition(&pos, lbl_806D6B30, g_eiyoDrinkFxHeight, lbl_806D6B30);
        Mtx_TransposeToMtx44(m, self->sprite.matrix);
        Mtx44_TransformVec3(&pos, m, pos);
        if (self->sprite.animated) {
            Effect_BuildYawPitchScaleMtx_48(w->fx, pos,
                self->scale * g_eiyoDrinkFxScale, self->sprite.alpha);
        } else {
            Effect_BuildYawPitchScaleMtx_48(w->fx, pos,
                self->scale * g_eiyoDrinkFxScale, lbl_806D6B30);
        }
    }
    if (w->launch) {
        if (w->fx) {
            (w->fx)[0xC9] = 1;
        }
        w->fx = 0;
        SpriteSlot_Container_Free(self);
    }
}
#pragma pop
