#include "game/types/ItemObject.h"
#include "game/types/Vec.h"

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enable);
extern void GabyouItem_BuildLocalTransformFromHandJoint(ItemObject *self, int flag, float a, float b, float c);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void Item_InitLaunchFromKart(ItemObject *self, int flag, float a, float b);
extern float Vec3_ToYaw(void *v);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void ItemHitRegistry_AddEntry(ItemObject *self);
extern void Item_HomingScanAndSteer(ItemObject *self, void *yaw, int flag);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(int id);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void fn_801B1D5C(void *kart, void *target, int alias, int flag);
extern void fn_801B1660(void *kart, void *target);
extern void fn_801B158C(void *kart, void *target);
extern void fn_801B14B8(void *kart, void *target);
extern void Item_ComputeYawRelativeApproach(void *vel, void *target, Vec *pos, Vec *v);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
extern void Item_BounceOffWall(ItemObject *self, Vec *n, int a, int b, float k1, float k2);
extern int Item_AdvanceFallingDrop(ItemObject *self, int *landed, int flag, float k);
extern void DrawEffect_ItemHitBurst_Spawn(Vec *pos, Vec *vel, int kind);
extern unsigned char ItemHitRegistry_RemoveEntry(ItemObject *self, int id, int flag);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);


void fn_8011040C(ItemObject *self, unsigned char *sub)
{
    Vec n;
    Vec apPos;
    Vec apVel;
    Vec wall;
    Vec bpos;
    Vec bvel;
    int landed;
    int hit;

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
            GabyouItem_BuildLocalTransformFromHandJoint(self, 1, 3.0f, 0.0f, 1.2f);
            if (FinalLapCoinJump_CheckActiveForObject(*(void **)(sub + 0x98))) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch ((signed char)sub[0xA0]) {
            case 1:
                self->sprite.animated = 1;
                sub[0xA0] = 0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                Item_InitLaunchFromKart(self, 0, 1.0f, 0.0f);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                sub[0xA0] = 0;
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
            *(int *)(sub + 0x4) = 900;
            ItemHitRegistry_AddEntry(self);
            *(int *)(sub + 0x8) = 0;
            self->subStep++;
        case 1:
            self->velocity.y += -0.1f;
            Item_HomingScanAndSteer(self, &self->rotation.y, 1);
            break;
        case 2:
            break;
        }

        Item_DecayVelocityScalar(self, 3.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 1: {
            int alias;
            int last;
            last = self->subStep == 2;
            alias = ItemAlias_HitRemapLookup(self->kind);
            fn_801B1D5C(*(void **)(sub + 0x98), ItemTracker_GetTargetKart(self), alias, !!last);
        }
        case 2:
            if (hit == 2) {
                fn_801B1660(*(void **)(sub + 0x98), ItemTracker_GetTargetKart(self));
            }
        case 3:
            if (hit == 3) {
                fn_801B158C(*(void **)(sub + 0x98), ItemTracker_GetTargetKart(self));
            }
        case 4:
            if (hit == 4) {
                fn_801B14B8(*(void **)(sub + 0x98), ItemTracker_GetTargetKart(self));
            }
            if (hit == 3 && self->subStep == 1) {
                *(int *)(sub + 0x7C) = 0;
                apVel = self->velocity;
                apPos = self->position;
                Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), &apPos, &apVel);
                self->rotation.y = Vec3_ToYaw(&self->velocity);
                ItemTracker_SetTrackPhase(self, 0);
                *(int *)(sub + 0x8) = 5;
                break;
            }
            *(void **)(sub + 0x9C) = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if (hit == 1) {
                sub[0x1] = 1;
            } else {
                sub[0x1] = 0;
            }
            if (hit != 4) {
                self->state = 2;
                self->step = 0;
                self->mode = 0;
            } else {
                self->state = 2;
                self->step = 0;
                self->mode = 3;
            }
            return;
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }

        if (*(unsigned int *)(sub + 0x8) == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((signed char)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if ((signed char)self->hitSource == 1) {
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
        if (self->subStep == 1) {
            if (Item_CheckWallCollision(self, &n, 0)) {
                wall = n;
                Item_BounceOffWall(self, &wall, 0xCB, 2, 0.2f, 0.0f);
                self->rotation.y = Vec3_ToYaw(&self->velocity);
            }
            if (Item_AdvanceFallingDrop(self, &landed, 0, 4.0f)) {
                if (landed != 0) {
                    bvel = self->velocity;
                    bpos = self->position;
                    DrawEffect_ItemHitBurst_Spawn(&bpos, &bvel, 2);
                    GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                    self->subStep = 2;
                }
            } else {
                ItemTracker_ReleaseLock(self);
                self->hitState = 0;
                self->state = 2;
                self->step = 0;
                self->mode = 9;
                return;
            }
        }
        if (ItemHitRegistry_RemoveEntry(self, *(int *)(sub + 0x4), 0)) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            ItemObject_DecrementCategoryBudget(self);
            SpriteSlot_Container_Free(self);
        }
        break;
    }
}
