#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int enable);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int a, float f);
extern void ItemHitRegistry_AddEntry(ItemObject *self);
extern unsigned char ItemHitRegistry_RemoveEntry(ItemObject *self, int t, int a);
extern float BuildOrientationFromYaw(float yaw);
extern double sin(double);
extern double cos(double);
extern float Vec3_HorizontalDistance(void *a, void *b);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int SoundMgr_CountActiveSEInstances(int se);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int ch);
extern void SoundMgr_PlaySE_WithChannel(int se, Vec *pos, int ch);
extern void SoundMgr_StopSE_OrSpecial(int se, int ch);
extern int ItemCollision_Check(ItemObject *self);
extern int ItemAlias_HitRemapLookup(int itemId);
extern void RaceVoice_OnItemHitKart(void *driver, void *target, int remap, int flag);
extern void RaceVoice_OnItemBlocked(void *driver, void *target);
extern void RaceVoice_OnItemResult3(void *driver, void *target);
extern void ItemObject_DispatchVtable18_GetState(ItemObject *obj);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
extern int Item_CheckWallCollision(ItemObject *self, void *out, void *out2);
extern int Item_AdvanceFallingDrop(ItemObject *self, float f, int *out, int a);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);

void Item_Bagubaguti_Dropped(ItemObject *self, ItemWorkCommon *sub)
{
    Vec wallN;
    Vec wallPos;
    Vec sePos;
    Vec sePos2;
    int landed;
    float d;
    Vec dir;
    float sn;
    float dx;
    float dz;
    float nx;
    float nz;
    float ox;
    float oz;
    int collision;

    switch (self->subStep) {
    case 0:
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->sprite.castShadow = 1;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 10, 0.0f);
        sub->timers[0] = 900;
        sub->timers[1] = 0;
        sub->timers[2] = 10;
        sub->seCh = -1;
        self->subStep++;
        ItemHitRegistry_AddEntry(self);
    case 1:
        if (sub->timers[2] == 0) {
            sub->u14.f = 0.0f;
            sub->u18.f = 0.0f;
            sub->anchor.x = self->position.x;
            sub->anchor.z = self->position.z;
            self->subStep++;
        }
        break;
    case 2:
        sub->u14.f = BuildOrientationFromYaw(0.052359864f + sub->u14.f);
        sub->u18.f = BuildOrientationFromYaw(0.052359864f + sub->u18.f);
        self->rotation.y = sub->u14.f;
        sn = sin(self->rotation.y);
        self->velocity.x = 0.5f * (3.0f * sn);
        sn = cos(self->rotation.y);
        self->velocity.z = 0.5f * (3.0f * sn);
        d = Vec3_HorizontalDistance(&self->position, &sub->anchor);
        if (1e+02f < d) {
            dir.x = self->position.x - sub->anchor.x;
            dir.z = self->position.z - sub->anchor.z;
            dir.x = 1e+02f * (dir.x / d);
            dir.z = 1e+02f * (dir.z / d);
            self->position.x = sub->anchor.x + dir.x;
            self->position.z = sub->anchor.z + dir.z;
            sub->u14.f = BuildOrientationFromYaw(1.570796f + sub->u14.f);
        }
        break;
    }
    self->velocity.y += -0.1f;
    Item_DecayVelocityScalar(self, 2.4f);
    if (sub->seCh < 0) {
        sub->seCh = SoundMgr_CountActiveSEInstances(0xD2);
        if (sub->seCh >= 0) {
            sePos = self->position;
            SoundMgr_PlaySE_Positional(0xD2, &sePos, sub->seCh);
        }
    } else {
        sePos2 = self->position;
        SoundMgr_PlaySE_WithChannel(0xD2, &sePos2, sub->seCh);
    }
    collision = ItemCollision_Check(self);
    switch (collision) {
    case 1:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                    (short)ItemAlias_HitRemapLookup(self->kind), 0);
    case 2:
        if (collision == 2) {
            RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        }
        if (collision == 1) {
            ItemObject_DispatchVtable18_GetState(ItemTracker_GetTargetKart(self));
            ItemHit_Dispatch(self, 0, 0, 0);
        }
        ItemTracker_SetTrackPhase(self, 0);
        sub->timers[1] = 5;
        sub->timers[1] = 30;
        break;
    case 3:
        RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
        sub->u14.f = BuildOrientationFromYaw(3.141592f + sub->u14.f);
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
    if (Item_CheckWallCollision(self, &wallN, &wallPos) != 0) {
        sub->u14.f = BuildOrientationFromYaw(0.17453289f + sub->u14.f);
        self->position.x = wallPos.x;
        self->position.z = wallPos.z;
    }
    if (Item_AdvanceFallingDrop(self, 0.0f, &landed, 0) && landed) {
        self->velocity.y = 0.0f;
    }
    if (ItemHitRegistry_RemoveEntry(self, (int)sub->timers[0], 0)) {
        if (sub->seCh >= 0) {
            SoundMgr_StopSE_OrSpecial(0xD2, sub->seCh);
            sub->seCh = -1;
        }
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
    }
}

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void Item_Bagubaguti_Dropped(ItemObject *self, ItemWorkCommon *sub);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern const float lbl_806D6D54;
extern const float lbl_806D6D7C;
extern const float lbl_806D6D80;
extern const float lbl_806D6D50;
extern const float lbl_806D6D58;

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_Bagubaguti(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;
    int landed;

    switch (self->state) {
    case 0:
        sub->active = 1;
        SpriteSlot_InitNonLoop(&self->sprite, 0x87);
        self->hitPriority = 0;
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
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, lbl_806D6D54);
                self->sprite.animated = 1;
                self->sprite.alpha = lbl_806D6D54;
                self->subStep++;
            case 1:
                GabyouItem_BuildLocalTransformFromHandJoint(lbl_806D6D54, lbl_806D6D7C, lbl_806D6D80, self, 1);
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
                    Item_InitLaunchFromKart(lbl_806D6D80, lbl_806D6D54, self, 0);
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
            Item_Bagubaguti_Dropped(self, sub);
            break;
        }
        break;
    case 2:
        switch (self->step) {
        case 0:
            self->step++;
        case 1:
            Item_DecayVelocityScalar(self, lbl_806D6D50);
            if (Item_AdvanceFallingDrop(self, lbl_806D6D54, &landed, 0) && landed) {
                self->velocity.y = lbl_806D6D54;
            }
            self->sprite.alpha = self->sprite.alpha - lbl_806D6D58;
            if (self->sprite.alpha < lbl_806D6D54) {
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

