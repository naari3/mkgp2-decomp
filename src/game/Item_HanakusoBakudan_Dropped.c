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
extern void GetSpawnPosition(float *out, float x, float y, float z);
extern int Item_CheckWallCollision(ItemObject *self, float *out, int flag);
extern int Item_AdvanceFallingDrop(ItemObject *self, float f, int *out, int a);

void Item_HanakusoBakudan_Dropped(ItemObject *self, ItemWorkCommon *sub)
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
            self->sprite.animated = 0;
            self->subStep++;
        case 1:
            switch (sub->launch) {
            case 1:
                sub->launch = 0;
                Mtx44_GetTranslation_RowMajor(&self->position, KartDriver_GetJointByIdx(sub->driver, 12));
                Item_InitLaunchFromKart(1e+01f, 0.0f, self, &sub->anchor);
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
            self->sprite.animated = 1;
            self->sprite.alpha = 1.0f;
            self->scale = 1.0f;
            sub->timers[0] = 0;
            self->subStep++;
        case 1:
            break;
        }
        self->velocity.y += -0.05f;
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
            localVel = self->velocity;
            localPos = self->position;
            Item_ComputeYawRelativeApproach(&self->velocity.x, ItemTracker_GetTargetKart(self),
                                            (float *)&localPos, (float *)&localVel);
            ItemTracker_SetTrackPhase(self, 0);
            sub->timers[0] = 5;
            break;
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (sub->timers[0] == 0) {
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
        if (Item_AdvanceFallingDrop(self, 0.0f, &landed, 0)) {
            if (landed) {
                GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
                ItemTracker_ReleaseLock(self);
                self->hitState = 0;
                self->state = 2;
                self->step = 0;
                self->mode = 8;
            }
        } else {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 9;
        }
        break;
    }
}
