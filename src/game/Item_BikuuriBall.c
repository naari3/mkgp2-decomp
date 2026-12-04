/* ---- Item_BikuuriBall.c ---- */
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(void *out, void *mtx);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int enable);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern int ItemCollision_Check(ItemObject *self);
extern int ItemAlias_HitRemapLookup(int itemId);
extern void RaceVoice_OnItemHitKart(void *driver, void *target, int remap, int flag);
extern void RaceVoice_OnItemBlocked(void *driver, void *target);
extern void RaceVoice_OnItemResult4(void *driver, void *target);
extern void RaceVoice_OnItemResult3(void *driver, void *target);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
extern void Item_ComputeYawRelativeApproach(float *vel, void *target, float *pos, float *outVel);
extern void GetSpawnPosition(void *, float x, float y, float z);
extern int Item_CheckWallCollision(ItemObject *self, float *out, int flag);
extern int Item_AdvanceFallingDrop(ItemObject *self, float f, int *out, int a);

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern void Item_HomingScanAndSteer(ItemObject *self, float *heading, int flag);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);

void Item_BikuuriBall_HeldThrown(ItemObject *self, ItemWorkCommon *sub)
{
    Vec localPos;
    Vec localVel;
    int landed;
    int collision;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(0.0f, 2.8797927f, 1.0f, self, 1);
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
                Item_InitLaunchFromKart(1.0f, -0.034906577f, self, 0);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                break;
            }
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
            sub->timers[0] = 60;
            sub->timers[1] = 0;
            self->subStep++;
        case 1:
            break;
        }
        self->velocity.y += -0.1f;
        Item_HomingScanAndSteer(self, &self->rotation.y, 1);
        Item_DecayVelocityScalar(self, 1.0f);
        collision = ItemCollision_Check(self);
        switch (collision) {
        case 1:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                        (short)ItemAlias_HitRemapLookup(self->kind), 0);
        case 2:
            if (collision == 2) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
        case 4:
            if (collision == 4) {
                RaceVoice_OnItemResult4(sub->driver, ItemTracker_GetTargetKart(self));
            }
            if (collision == 1) {
                ItemHit_Dispatch(self, 0, 0, 0);
            }
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if (collision != 4) {
                GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
                self->state = 2;
                self->step = 0;
                self->mode = 0;
                return;
            }
            self->state = 2;
            self->step = 0;
            self->mode = 3;
            return;
        case 3:
            RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
            sub->homing = 0;
            localVel = self->velocity;
            localPos = self->position;
            Item_ComputeYawRelativeApproach(&self->velocity.x, ItemTracker_GetTargetKart(self),
                                            (float *)&localPos, (float *)&localVel);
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
        if (Item_CheckWallCollision(self, 0, 0) != 0) {
            GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 7;
            return;
        }
        if (Item_AdvanceFallingDrop(self, 0.0f, &landed, 0) && landed) {
            GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 8;
            return;
        }
        if (sub->timers[0] == 0) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 5;
        }
        break;
    }
}

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int a, float f);
extern void SpriteSlot_SetScale(void *slot, float s);
extern void Item_BikuuriBall_HeldThrown(ItemObject *self, ItemWorkCommon *sub);
extern unsigned char *ItemObject_SpawnWithAlias(int id, int alias);
extern void Vec3_Copy(void *dst, void *src);
extern int Item_AdvanceTetherToJoint13(float b, float c, float d, ItemObject *self, void *a);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_BikuuriBall(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;
    unsigned char *o;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x74);
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        Item_BikuuriBall_HeldThrown(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            o = ItemObject_SpawnWithAlias(0x68, 0xFF);
            if (o) {
                o[0x1DC] = sub->aliased;
                *(int *)(o + 0x1E0) = sub->aliasKind;
                Vec3_Copy(o + 0xA0, &self->position);
                *(int *)(o + 0x180) = (int)sub->owner;
                *(int *)(o + 0x184) = (int)sub->driver;
            }
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                sub->u14.tether = 0.0f;
                sub->u18.tetherScale = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.087266445f, 0.087266445f, self, &sub->u14.tether)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            o = ItemObject_SpawnWithAlias(0x68, 0xFF);
            if (o) {
                o[0x1DC] = sub->aliased;
                *(int *)(o + 0x1E0) = sub->aliasKind;
                Vec3_Copy(o + 0xA0, &self->position);
                *(int *)(o + 0x180) = (int)sub->owner;
                *(int *)(o + 0x184) = (int)sub->driver;
            }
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
        case 7:
            o = ItemObject_SpawnWithAlias(0x68, 0xFF);
            if (o) {
                o[0x1DC] = sub->aliased;
                *(int *)(o + 0x1E0) = sub->aliasKind;
                Vec3_Copy(o + 0xA0, &self->position);
                *(int *)(o + 0x180) = (int)sub->owner;
                *(int *)(o + 0x184) = (int)sub->driver;
            }
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 8:
            o = ItemObject_SpawnWithAlias(0x68, 0xFF);
            if (o) {
                o[0x1DC] = sub->aliased;
                *(int *)(o + 0x1E0) = sub->aliasKind;
                Vec3_Copy(o + 0xA0, &self->position);
                *(int *)(o + 0x180) = (int)sub->owner;
                *(int *)(o + 0x184) = (int)sub->driver;
            }
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 5:
            o = ItemObject_SpawnWithAlias(0x68, 0xFF);
            if (o) {
                o[0x1DC] = sub->aliased;
                *(int *)(o + 0x1E0) = sub->aliasKind;
                Vec3_Copy(o + 0xA0, &self->position);
                *(int *)(o + 0x180) = (int)sub->owner;
                *(int *)(o + 0x184) = (int)sub->driver;
            }
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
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

/* ---- Item_Tick_Bero.c ---- */
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int a, float f);
extern void SpriteSlot_SetScale(void *slot, float s);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int id, Vec *pos, int a);
extern int ItemCollision_Check(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
extern void KartDriver_CancelItem(void *kart);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx_Copy(void *dst, void *src);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *src);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern const float lbl_806D6998;
extern const float lbl_806D699C;
extern const float lbl_806D69A0;

void Item_Tick_Bero(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    Vec pos;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x75);
        self->sprite.animated = 0;
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        w->u00.directHit = 0;
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 0);
        self->state = 1;
    case 1:
        if (w->u00.directHit) {
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, lbl_806D6998);
            SpriteSlot_SetScale(&self->sprite, lbl_806D699C);
            self->sprite.animated = 1;
            w->u00.directHit = 0;
        }
        if (self->sprite.animated) {
            if (lbl_806D69A0 == self->sprite.frame) {
                pos = self->position;
                SoundMgr_PlaySE_Positional(0xB8, &pos, 0);
            }
            if (self->sprite.state == 2) {
                self->sprite.animated = 0;
            }
        }
        if (ItemCollision_Check(self) == 1 && w->driver != ItemTracker_GetTargetKart(self)) {
            ItemHit_Dispatch(self, 0, 0, 0);
            KartDriver_CancelItem(ItemTracker_GetTargetKart(self));
            w->driver->itemResult = 1;
        }
        if (self->sprite.animated) {
            ItemTracker_SetTrackPhase(self, 1);
        } else {
            ItemTracker_SetTrackPhase(self, 0);
        }
        if (self->sprite.animated) {
            Mtx_Copy(self->sprite.matrix, KartDriver_GetJointByIdx(w->driver, 0xF));
            Mtx44_GetTranslation_RowMajor(&self->position, self->sprite.matrix);
            self->scale = lbl_806D699C;
        }
        if (w->launch) {
            ItemTracker_ReleaseLock(self);
            ItemObject_DecrementCategoryBudget(self);
            SpriteSlot_Container_Free(self);
            return;
        }
        break;
    }
    ItemObject_TickTimer((unsigned int *)(&w->timers[0]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[1]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[2]));
    ItemObject_TickTimer((unsigned int *)(&w->timers[3]));
}
