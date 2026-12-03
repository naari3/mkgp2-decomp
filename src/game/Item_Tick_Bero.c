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
extern void ItemObject_DispatchVtable18_GetState(void *kart);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx_Copy(void *dst, void *src);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *src);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern const float lbl_806D6998;
extern const float lbl_806D699C;
extern const float lbl_806D69A0;

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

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
            ItemObject_DispatchVtable18_GetState(ItemTracker_GetTargetKart(self));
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
