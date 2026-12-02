#include "game/types/ItemObject.h"
#include "game/types/Vec.h"

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
extern void *ItemObject_AllocGabyou(void);
extern void SpriteSlot_SetScale(void *slot, float scale);
extern void Item_RenderFlyingFromKart(ItemObject *self, void *gabyou, int flag, float a, float b, float c);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void Item_InitLaunchFromKart(ItemObject *self, void *pos, float x, float y);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void Item_HomingScanAndSteer(ItemObject *self, void *yaw, int flag);
extern float BuildOrientationFromYaw(float yaw);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(int id);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void fn_801B1D5C(void *kart, void *target, int alias, int flag);
extern void fn_801B1660(void *kart, void *target);
extern void fn_801B158C(void *kart, void *target);
extern void fn_801B14B8(void *kart, void *target);
extern void ItemHit_Dispatch(ItemObject *self, int kind, void *pos, void *kart);
extern void Item_ComputeYawRelativeApproach(void *vel, void *target, Vec *pos, Vec *v);
extern float Vec3_ToYaw(void *v);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
extern int Item_AdvanceFallingDrop(ItemObject *self, int *landed, int flag, float k);

void fn_80100284(ItemObject *self, unsigned char *sub)
{
    Vec apPos;
    Vec apVel;
    int landed;
    int hit;
    void *g;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            *(void **)(sub + 0x5C) = ItemObject_AllocGabyou();
            SpriteSlot_SetScale(&self->sprite, 0.0f);
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
        case 1:
            Item_RenderFlyingFromKart(self, *(void **)(sub + 0x5C), 1, -0.8f, 2.356194f, 1.2f);
            g = *(void **)(sub + 0x5C);
            if (g != 0) {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, (unsigned char)self->sprite.anim, *(float *)((unsigned char *)g + 0x20));
            }
            if (FinalLapCoinJump_CheckActiveForObject(*(void **)(sub + 0x98))) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch (*(signed char *)(sub + 0xA0)) {
            case 1:
                self->sprite.animated = 1;
                sub[0xA0] = 0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                SpriteSlot_Container_Free(*(void **)(sub + 0x5C));
                *(void **)(sub + 0x5C) = 0;
                Item_InitLaunchFromKart(self, 0, 1.0f, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                sub[0xA0] = 0;
                SpriteSlot_Container_Free(*(void **)(sub + 0x5C));
                *(void **)(sub + 0x5C) = 0;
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
            *(unsigned int *)(sub + 0x4) = 10;
            *(unsigned int *)(sub + 0x8) = 0;
            self->subStep++;
        case 1:
            break;
        }
        self->velocity.y += -0.1f;
        Item_HomingScanAndSteer(self, &self->rotation.y, 1);
        self->rotation.x = BuildOrientationFromYaw(0.087266445f + self->rotation.x);
        Item_DecayVelocityScalar(self, 2.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 1:
            fn_801B1D5C(*(void **)(sub + 0x98), ItemTracker_GetTargetKart(self),
                        ItemAlias_HitRemapLookup(self->kind), 0);
        case 2:
            if (hit == 2) {
                fn_801B1660(*(void **)(sub + 0x98), ItemTracker_GetTargetKart(self));
            }
            if (hit == 1) {
                ItemHit_Dispatch(self, 0, &self->position, 0);
            }
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 0;
            return;
        case 3:
            fn_801B158C(*(void **)(sub + 0x98), ItemTracker_GetTargetKart(self));
            *(int *)(sub + 0x7C) = 0;
            apVel = self->velocity;
            apPos = self->position;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), &apPos, &apVel);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            *(unsigned int *)(sub + 0x8) = 5;
            break;
        case 4:
            fn_801B14B8(*(void **)(sub + 0x98), ItemTracker_GetTargetKart(self));
            *(void **)(sub + 0x9C) = ItemTracker_GetTargetKart(self);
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
        if (Item_CheckWallCollision(self, 0, 0)) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
            self->state = 2;
            self->step = 0;
            self->mode = 7;
            return;
        }
        if (Item_AdvanceFallingDrop(self, &landed, 0, 0.0f)) {
            if (landed) {
                ItemTracker_ReleaseLock(self);
                self->hitState = 0;
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->state = 2;
                self->step = 0;
                self->mode = 8;
                return;
            }
        } else {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 9;
            return;
        }
        if (*(unsigned int *)(sub + 0x4) == 0) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 5;
        }
        break;
    }
}
