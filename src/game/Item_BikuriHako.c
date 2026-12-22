/* ---- Item_BikuriHako.c ---- */
#include "game/types/ItemObject.h"
#include "game/types/BobItemWork.h"
#include "game/types/Vec.h"

extern void ItemTracker_AcquireLock(void *self);
extern void ItemTracker_SetTrackPhase(void *self, int enable);
extern void ItemTracker_ReleaseLock(void *self);
extern void *ItemTracker_GetTargetKart(void *self);
extern void ItemHitRegistry_AddEntry(void *self);
extern unsigned char ItemHitRegistry_RemoveEntry(void *self, int t, int a);
extern void Item_DecayVelocityScalar(void *, float k);
extern int ItemCollision_Check(void *self);
extern short ItemAlias_HitRemapLookup(int itemId);
extern void RaceVoice_OnItemHitKart(void *driver, void *target, int remap, int flag);
extern void RaceVoice_OnItemBlocked(void *driver, void *target);
extern void RaceVoice_OnItemResult3(void *driver, void *target);
extern void GetSpawnPosition(void *, float x, float y, float z);
extern int Item_CheckWallCollision(void *self, void *out, void *out2);
extern int Item_AdvanceFallingDrop(void *self, float f, void *a, float *out);
extern void ItemObject_DecrementCategoryBudget(void *);
extern void SpriteSlot_Container_Free(void *self);
extern double sin(double);
extern const double lbl_806D6BD8;

void Item_BikuriHako_Fly(ItemObject *self, BobItemWork *sub)
{
    float groundY;
    Vec wallN;
    Vec wallPos;
    int collision;
    int alias;
    int lastHit;
    float s;
    float g;

    switch (self->subStep) {
    case 0:
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->hitState = 1;
        self->sprite.castShadow = 1;
        sub->timers[0] = 900;
        sub->timers[1] = 0;
        sub->timers[2] = 10;
        sub->phase = 0.0f;
        self->subStep++;
        ItemHitRegistry_AddEntry(self);
    case 1:
        if (sub->timers[2] == 0) {
            self->velocity.x = 0.0f;
            self->velocity.z = 0.0f;
            self->subStep++;
        }
        break;
    case 2:
        break;
    }
    self->velocity.y = -1.0f;
    Item_DecayVelocityScalar(self, 1.0f);
    collision = ItemCollision_Check(self);
    switch (collision) {
    case 1:
        lastHit = self->subStep == 2;
        alias = ItemAlias_HitRemapLookup(self->kind);
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self), alias, !!lastHit);
        sub->target = ItemTracker_GetTargetKart(self);
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
        self->state = 2;
        self->step = 0;
        self->mode = 0;
        return;
    case 2:
        RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
        self->state = 2;
        self->step = 0;
        self->mode = 1;
        return;
    case 3:
        RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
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
        GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
        if ((int)self->hitSource == 1) {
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
        self->position.x = wallPos.x;
        self->position.z = wallPos.z;
    }
    Item_AdvanceFallingDrop(self, 0.0f, 0, &groundY);
    s = sin(0.017453289f * (3.6e+02f * sub->phase));
    self->position.y = self->position.y - (lbl_806D6BD8 * s + lbl_806D6BD8);
    if (self->position.y + self->velocity.y < 8.0f + groundY) {
        self->position.y = 8.0f + groundY;
        self->velocity.y = 0.0f;
    }
    sub->phase += 0.01f;
    if (1.0f <= sub->phase) {
        sub->phase = 0.0f;
    }
    s = sin(0.017453289f * (3.6e+02f * sub->phase));
    self->position.y = self->position.y + (lbl_806D6BD8 * s + lbl_806D6BD8);
    if (ItemHitRegistry_RemoveEntry(self, sub->timers[0], 0)) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
    }
}

typedef float Mtx44[4][4];

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void SpriteSlot_SetScale(void *slot, float scale);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int b);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enable);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float a, float b, float c, ItemObject *self, int flag);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void Item_InitLaunchFromKart(float a, float b, ItemObject *self, int flag);
extern void Item_BikuriHako_Fly(ItemObject *self, BobItemWork *sub);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx_TransposeToMtx44(Mtx44 dst, void *src);
extern void Mtx44_Inverse_GaussJordan(Mtx44 dst, Mtx44 src);
extern void Mtx44_TransformVec3(void *dst, Mtx44 m, Vec *v);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
extern unsigned char *DrawEffect_SpawnDirect(void *fn);
extern void SpawnRisingTextAndBurst(void);
extern void DebrisArray_Update(void);
extern void Vec3_Copy(void *dst, void *src);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int flag);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);

static const char sShardNullJoint[] = "item_hahen_null_joint";

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_BikuriHako(ItemObject *self)
{
    BobItemWork *sub = (BobItemWork *)self->work;
    Mtx44 inv;
    Mtx44 m;
    Vec pos;
    Vec rot;
    Vec se0;
    Vec p;
    Vec se1;
    Vec se4;
    unsigned char *e;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x90);
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
        SpriteSlot_SetScale(&self->sprite, -1.0f);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, sShardNullJoint, 0x10, 1);
        self->hitPriority = 2;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            switch (self->subStep) {
            case 0:
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
                self->sprite.animated = 1;
                self->sprite.alpha = 0.0f;
                self->subStep++;
            case 1:
                GabyouItem_BuildLocalTransformFromHandJoint(8.0f, 0.0f, 0.5f, self, 1);
                if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
                    self->sprite.animated = 0;
                } else {
                    self->sprite.animated = 1;
                }
                switch (sub->launch) {
                case 1:
                    self->sprite.animated = 1;
                    sub->launch = 0;
                    SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                    Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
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
            break;
        case 1:
            Item_BikuriHako_Fly(self, sub);
            break;
        }
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(sub->target));
            switch (self->step) {
            case 0:
                Mtx44_Inverse_GaussJordan(inv, m);
                p = self->position;
                Mtx44_TransformVec3(&sub->anchor, inv, &p);
                sub->phase = 0.0f;
                self->step++;
            case 1:
                ItemHit_Dispatch(self, 0, &self->position, sub->target);
                if (sub->target->visible_238 != 0) {
                    e = DrawEffect_SpawnDirect(SpawnRisingTextAndBurst);
                    Vec3_Copy(e + 0x8C, &self->position);
                } else {
                    e = DrawEffect_SpawnDirect(DebrisArray_Update);
                    Vec3_Copy(e + 0x8C, &self->position);
                    Vec3_Copy(e + 0xA4, &self->velocity);
                }
                se0 = self->position;
                SoundMgr_PlaySE_Positional(0xCE, &se0, 0);
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                break;
            }
            break;
        case 1:
            e = DrawEffect_SpawnDirect(DebrisArray_Update);
            Vec3_Copy(e + 0x8C, &self->position);
            Vec3_Copy(e + 0xA4, &self->velocity);
            se1 = self->position;
            SoundMgr_PlaySE_Positional(0xBB, &se1, 0);
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 4:
            e = DrawEffect_SpawnDirect(DebrisArray_Update);
            Vec3_Copy(e + 0x8C, &self->position);
            Vec3_Copy(e + 0xA4, &self->velocity);
            se4 = self->position;
            SoundMgr_PlaySE_Positional(0xBB, &se4, 0);
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
                sub->timers[0] = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 1.0f);
            if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 5:
            Item_DecayVelocityScalar(self, 1.0f);
            self->sprite.alpha = self->sprite.alpha - 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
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

/* ---- Item_Tick_Magnet.c ---- */
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void TripleBladeRing_Update(void);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern float Vec3_PitchTo(void *a, void *b);
extern float Vec3_HorizontalYawTo(void *a, void *b);
extern void Matrix4_Identity(float *m);
extern void Mtx44_Scale_Uniform(float s, float *m, float *src);
extern void Matrix4_PreMultiplyRotX(float a, float *m, float *src);
extern void Matrix4_PreMultiplyRotY(float a, float *m, float *src);
extern void Mtx44_Translate(float *m, float *src, Vec *v);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float *src);
extern void TripleBladeRing_SetWorldYaw(unsigned char *e, void *mtx, float yaw);
#include "game/types/CameraView.h"
extern CameraView g_drawEffectCamera;
extern float lbl_806D6BF0;
extern float lbl_806D6BF4;

void Item_Tick_Magnet(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    Vec pos;
    float m[16];
    Vec *cam;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x94);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.animated = 1;
        self->sprite.alpha = lbl_806D6BF0;
        w->fx = DrawEffect_SpawnDirect(TripleBladeRing_Update);
        self->state = 1;
    case 1:
        GabyouItem_BuildLocalTransformFromHandJoint(lbl_806D6BF4, lbl_806D6BF0, lbl_806D6BF4, self, 1);
        cam = &g_drawEffectCamera.eye;
        self->rotation.x = Vec3_PitchTo(cam, &self->position);
        self->rotation.y = Vec3_HorizontalYawTo(cam, &self->position);
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(self->scale, m, m);
        Matrix4_PreMultiplyRotX(self->rotation.x, m, m);
        Matrix4_PreMultiplyRotY(self->rotation.y, m, m);
        pos = self->position;
        Mtx44_Translate(m, m, &pos);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m);
        if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        if (w->fx) {
            if (self->sprite.animated) {
                TripleBladeRing_SetWorldYaw(w->fx, self->sprite.matrix, self->sprite.alpha);
            } else {
                TripleBladeRing_SetWorldYaw(w->fx, self->sprite.matrix, lbl_806D6BF0);
            }
        }
        if (w->launch) {
            if (w->fx) {
                (w->fx)[0xC9] = 1;
            }
            SpriteSlot_Container_Free(self);
        }
        break;
    }
}

/* ---- Item_Tick_BananaTrain.c ---- */
/* --- owned .data 0x804220C8..0x80422188 (tools/own_data.py) --- */
char g_bananaTrainJointNames[3][64] = { 105, 116, 101, 109, 95, 98, 97, 110, 97, 110, 97, 95, 121, 117, 114, 97, 51, 95, 106, 111, 105, 110, 116, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 105, 116, 101, 109, 95, 98, 97, 110, 97, 110, 97, 95, 121, 117, 114, 97, 50, 95, 106, 111, 105, 110, 116, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 105, 116, 101, 109, 95, 98, 97, 110, 97, 110, 97, 95, 121, 117, 114, 97, 49, 95, 106, 111, 105, 110, 116, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
#include "game/types/GabyouTripleWork.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemEffectBusPrivate.h"
extern float lbl_806D6C0C; /* 25.0f, shared .sdata2 pool constant */
typedef float Mtx44[4][4];

extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern short ItemAlias_HitRemapLookup(int id);
extern void ItemEffectBus_OrMask(ItemEffectBus *bus, unsigned long long mask);
extern void ItemHit_Dispatch(ItemObject *self, int kind, void *pos, void *kart);
extern ItemObject *ItemObject_AllocFromPool(void *update);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx_TransposeToMtx44(Mtx44 out, void *src);
extern void Vec3_Add_DestFirst(void *out, void *a, void *b);
extern void Vec3_Copy(void *dst, void *src);
extern float Vec3_HorizontalYawTo(void *from, void *to);
extern float Vec3_Magnitude_Wrapper(Vec *v);
extern void Vec3_Scale(float s, void *out, void *v);
extern void RaceVoice_OnItemResult3(void *kart, void *target);
extern void RaceVoice_OnItemBlocked(void *kart, void *target);
extern void RaceVoice_OnItemHitKart(void *kart, void *target, int alias, int flag);
extern unsigned int CourseInteractMover_Update[];
extern unsigned int KartAttachedSpin_Update[];
extern void GabyouItem_BuildLocalTransformFromHandJoint(float a, float b, float c, ItemObject *self, int flag);
#ifdef __MWERKS__
extern void Item_BendVelocityByGroundProbe(void *vel, Vec pos, float yaw, float a, float b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BendVelocityByGroundProbe(void *, Vec *, float, float, float);
static inline void Item_BendVelocityByGroundProbe_ByValue(void *vel, Vec pos, float yaw, float a, float b) { Item_BendVelocityByGroundProbe(vel, &pos, yaw, a, b); }
#define Item_BendVelocityByGroundProbe Item_BendVelocityByGroundProbe_ByValue
#endif
extern void JointByName_GetLocalMatrix4x3(void *out, void *slot, char *name);
extern void Mtx44_GetTranslation_RowMajor(void *out, void *m);
extern float Mtx44_GetYawOfPosZ(Mtx44 m);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
extern void SpriteSlot_TickAnim(void *slot);
extern float Vec3_ToYaw(void *v);
extern float Mtx44_GetZAxisScale(Mtx44 m);
static const char sBananaHeadJoint[] = "item_banana_head_joint";
extern ItemObject *ItemObject_SpawnWithAlias(int kind, int alias);
extern void SpriteSlot_Container_Free(void *self);
extern void SpriteSlot_InitNonLoop(void *slot, int id);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);

#define ITEM(sub, i) ((sub)->items[i])
#define WORK(o) ((ItemWorkCommon *)(o)->work)

#pragma use_lmw_stmw on

void Item_BananaTrain_Thrown(ItemObject *self, GabyouTripleWork *sub)
{
    int landed;
    Vec tgt;
    Vec diff;
    Vec save;
    Mtx44 m;
    float dist;
    int i;
    int j;
    int hit;
    ItemObject *n;

    switch (self->subStep) {
    case 0:
        for (i = 0; i < 3; i++) {
            if (ITEM(sub, i) != 0) {
                ItemTracker_AcquireLock(ITEM(sub, i));
                ItemTracker_SetTrackPhase(ITEM(sub, i), 1);
                ITEM(sub, i)->hitState = 1;
                ITEM(sub, i)->sprite.castShadow = 1;
                WORK(ITEM(sub, i))->timers[0] = 0;
            }
        }
        sub->timers[0] = 600;
        sub->timers[1] = 60;
        self->subStep++;
    case 1:
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }

    for (i = 0; i < 3; i++) {
        if (ITEM(sub, i) == 0) {
            continue;
        }
        ITEM(sub, i)->sprite.animated = self->sprite.animated;
        hit = ItemCollision_Check(ITEM(sub, i));
        switch (hit) {
        case 1:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                        ItemAlias_HitRemapLookup(self->kind), 0);
        case 2:
            if (hit == 2) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
            sub->hitKart = ItemTracker_GetTargetKart(ITEM(sub, i));
            ItemHit_Dispatch(ITEM(sub, i), 0, 0, 0);
            for (j = 0; j < 3; j++) {
                if (ITEM(sub, j) != 0) {
                    n = ItemObject_AllocFromPool(KartAttachedSpin_Update);
                    if (n != 0) {
                        Vec3_Copy(&n->position, &ITEM(sub, j)->position);
                        Vec3_Copy(&n->rotation, &ITEM(sub, j)->rotation);
                        n->scale = ITEM(sub, j)->scale;
                        WORK(n)->target = sub->hitKart;
                    }
                    ItemTracker_ReleaseLock(ITEM(sub, j));
                    ITEM(sub, j)->hitState = 0;
                    ITEM(sub, j)->sprite.animated = 0;
                }
            }
            ItemEffectBus_OrMask(sub->driver->itemBus, 0x0400000000000000ULL);
            self->state = 3;
            return;
        case 3:
            RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
            ItemTracker_SetTrackPhase(ITEM(sub, i), 0);
            WORK(ITEM(sub, i))->timers[0] = 5;
            break;
        case 5:
            ItemTracker_SetTrackPhase(ITEM(sub, i), 1);
            break;
        }

        if (WORK(ITEM(sub, i))->timers[0] == 0) {
            ItemTracker_SetTrackPhase(ITEM(sub, i), 1);
        }
        if (WORK(ITEM(sub, i))->timers[0] != 0) {
            WORK(ITEM(sub, i))->timers[0]--;
        }

        if ((signed char)ITEM(sub, i)->hitState == 2) {
            for (j = 0; j < 3; j++) {
                if (ITEM(sub, j) != 0) {
                    if ((signed char)ITEM(sub, i)->hitSource == 1) {
                        n = ItemObject_AllocFromPool(KartAttachedSpin_Update);
                        if (n != 0) {
                            Vec3_Copy(&n->position, &ITEM(sub, j)->position);
                            Vec3_Copy(&n->rotation, &ITEM(sub, j)->rotation);
                            n->scale = ITEM(sub, j)->scale;
                        }
                    } else {
                        n = ItemObject_AllocFromPool(CourseInteractMover_Update);
                        if (n != 0) {
                            Vec3_Copy(&n->position, &ITEM(sub, j)->position);
                            Vec3_Copy(&n->rotation, &ITEM(sub, j)->rotation);
                            n->scale = ITEM(sub, j)->scale;
                            n->hitBy = ITEM(sub, i)->hitBy;
                        }
                    }
                    ItemTracker_ReleaseLock(ITEM(sub, j));
                    ITEM(sub, j)->hitState = 0;
                    ITEM(sub, j)->sprite.animated = 0;
                }
            }
            ItemEffectBus_OrMask(sub->driver->itemBus, 0x0400000000000000ULL);
            self->state = 3;
            return;
        }

        Item_DecayVelocityScalar(ITEM(sub, i), 2.5f);
        ITEM(sub, i)->velocity.x *= 0.95f;
        ITEM(sub, i)->velocity.z *= 0.95f;
        ITEM(sub, i)->velocity.y += -0.1f;
        if (Item_AdvanceFallingDrop(ITEM(sub, i), 0.0f, &landed, 0) && landed) {
            ITEM(sub, i)->velocity.y = 0.0f;
        }
        Vec3_Add_DestFirst(&ITEM(sub, i)->position, &ITEM(sub, i)->position, &ITEM(sub, i)->velocity);

        if (i != 0 && ITEM(sub, i - 1) != 0) {
            Vec3_Copy(&tgt, &ITEM(sub, i - 1)->position);
        } else {
            Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(sub->driver));
            GetSpawnPosition(&tgt, 0.0f, 0.0f, -3.0f);
            {
                Vec v = tgt;
                Mtx44_TransformVec3(&tgt, m, &v);
            }
        }

        Vec3_Subtract_DestFirst(&diff, &ITEM(sub, i)->position, &tgt);
        dist = Vec3_Magnitude_Wrapper(&diff);
        if (lbl_806D6C0C < dist) {
            Vec3_Copy(&save, &ITEM(sub, i)->position);

            Vec3_Scale((1.0f / dist) * lbl_806D6C0C, &ITEM(sub, i)->position, &diff);
            Vec3_Add_DestFirst(&ITEM(sub, i)->position, &ITEM(sub, i)->position, &tgt);
            if (26.0f < dist) {
                ITEM(sub, i)->rotation.y = Vec3_HorizontalYawTo(&save, &ITEM(sub, i)->position);
            }
            ITEM(sub, i)->velocity.y *= 0.8f;
        }

        {
            Vec pos;
            Vec rot;
            rot = ITEM(sub, i)->rotation;
            pos = ITEM(sub, i)->position;
            SpriteSlot_SetTransform(&ITEM(sub, i)->sprite, (float *)&pos, (float *)&rot, ITEM(sub, i)->scale);
        }
    }

    if (sub->timers[1] == 0 &&
        (sub->driver->itemBus->mask &
         0x0000200000000000ULL) == 0) {
        sub->timers[0] = 0;
    }

    if (sub->timers[0] == 0) {
        for (j = 0; j < 3; j++) {
            if (ITEM(sub, j) != 0) {
                if (!FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
                    n = ItemObject_AllocFromPool(KartAttachedSpin_Update);
                    if (n != 0) {
                        Vec3_Copy(&n->position, &ITEM(sub, j)->position);
                        Vec3_Copy(&n->rotation, &ITEM(sub, j)->rotation);
                        n->scale = ITEM(sub, j)->scale;
                        WORK(n)->target = sub->driver;
                    }
                }
                ItemTracker_ReleaseLock(ITEM(sub, j));
                ITEM(sub, j)->hitState = 0;
                ITEM(sub, j)->sprite.animated = 0;
            }
        }
        self->state = 3;
    }
}

void Item_BananaTrain_Held(ItemObject *self, GabyouTripleWork *sub)
{
    Mtx44 m;
    int i;

    switch (self->subStep) {
    case 0:
        self->sprite.alpha = 0.0f;
        for (i = 0; i < 3; i++) {
            if (ITEM(sub, i) != 0) {
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&ITEM(sub, i)->sprite, 1);
                if (i != 0) {
                    SpriteSlot_SetJointVisibilityByName(&ITEM(sub, i)->sprite, sBananaHeadJoint, 0x10, 1);
                }
            }
        }
        self->subStep++;
    case 1:
        GabyouItem_BuildLocalTransformFromHandJoint(0.0f, 2.9670591f, 1.0f, self, 1);
        self->sprite.animated = 1;
        SpriteSlot_TickAnim(&self->sprite);
        self->sprite.animated = 0;
        if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        for (i = 0; i < 3; i++) {
            if (ITEM(sub, i) != 0) {
                JointByName_GetLocalMatrix4x3(ITEM(sub, i)->sprite.matrix, &self->sprite, g_bananaTrainJointNames[i]);
                Mtx44_GetTranslation_RowMajor(&ITEM(sub, i)->position, ITEM(sub, i)->sprite.matrix);
                ITEM(sub, i)->sprite.alpha = self->sprite.alpha;
                ITEM(sub, i)->sprite.animated = self->sprite.animated;
            }
        }
        switch (sub->launch) {
        case 1:
            sub->launch = 0;
            self->rotation.y = Vec3_ToYaw(&sub->launchDir);
            for (i = 0; i < 3; i++) {
                if (ITEM(sub, i) != 0) {
                    SpriteSlot_SetMatrixSourceEnabled_WithReseed(&ITEM(sub, i)->sprite, 0);
                    SpriteSlot_SetJointVisibilityByName(&ITEM(sub, i)->sprite, sBananaHeadJoint, 0x10, 0);
                    ITEM(sub, i)->sprite.alpha = 1.0f;
                    Mtx_TransposeToMtx44(m, ITEM(sub, i)->sprite.matrix);
                    ITEM(sub, i)->rotation.y = Mtx44_GetYawOfPosZ(m);
                    ITEM(sub, i)->scale = Mtx44_GetZAxisScale(m);
                    Item_BendVelocityByGroundProbe(&ITEM(sub, i)->velocity, ITEM(sub, i)->position,
                                                   self->rotation.y, 5.0f, -0.5235987f);
                }
            }
            self->step++;
            self->subStep = 0;
            break;
        case 2:
            sub->launch = 0;
            self->state = 3;
            self->step = 0;
            break;
        }
        break;
    }
}


void Item_Tick_BananaTrain(ItemObject *self)
{
    GabyouTripleWork *sub = (GabyouTripleWork *)self->work;
    int i;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x95);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
        self->sprite.flags = 4;
        self->sprite.animated = 0;
        for (i = 0; i < 3; i++) {
            ITEM(sub, i) = ItemObject_SpawnWithAlias(0x9C, 0xFF);
            if (ITEM(sub, i) != 0) {
                WORK(ITEM(sub, i))->owner = sub->owner;
                WORK(ITEM(sub, i))->driver = sub->driver;
                ITEM(sub, i)->parent = self;
                SpriteSlot_InitNonLoop(&ITEM(sub, i)->sprite, 0x96);
                ITEM(sub, i)->sprite.flags = 4;
                ITEM(sub, i)->hitPriority = 3;
                ITEM(sub, i)->hitState = 0;
            }
        }
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            Item_BananaTrain_Held(self, sub);
            break;
        case 1:
            Item_BananaTrain_Thrown(self, sub);
            break;
        }
        break;
    case 2:
        break;
    case 3:
        for (i = 0; i < 3; i++) {
            if (ITEM(sub, i) != 0) {
                SpriteSlot_Container_Free(ITEM(sub, i));
            }
            ITEM(sub, i) = 0;
        }
        SpriteSlot_Container_Free(self);
        return;
    }

    for (i = 0; i < 3; i++) {
        if (ITEM(sub, i) != 0) {
            SpriteSlot_TickAnim(&ITEM(sub, i)->sprite);
        }
    }
    if (sub->timers[0] != 0) {
        sub->timers[0]--;
    }
    if (sub->timers[1] != 0) {
        sub->timers[1]--;
    }
    if (sub->timers[2] != 0) {
        sub->timers[2]--;
    }
    if (sub->timers[3] != 0) {
        sub->timers[3]--;
    }
}
