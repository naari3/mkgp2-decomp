/* 0x80112738..0x8011297C: Yoshi's tongue (ITEM_BERO). */
#include "game/SoundIds.h"
#include "game/ItemPlaceInline.h"
#include "game/types/ItemObject.h"
#include "game/GameIds.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/types/SpriteSlot.h"
#include "game/KartItem.h"
#include "game/ItemObjectManager.h"
#include "game/ItemTracker.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemDispose.h"
#include "game/ItemTicks.h"

/* Yoshi's tongue (ITEM_BERO, yoshi_bero.dat). It waits on the kart; each use
 * (used) plays the tongue animation from the head joint
 * (KARTJOINT_HEAD); a kart it catches meanwhile loses its item
 * (KartDriver::CancelItem) as a hit, and the user's usesLeft becomes 1. The
 * launch flag frees it. */
void Item_Tick_Bero(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_YOSHI_BERO);
        self->sprite.animated = 0;
        self->sprite.SetMatrixSourceEnabled(1);
        work->used = 0;
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 0);
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        if (work->used) {
            self->StartSpriteAnim(2);
            self->sprite.animated = 1;
            work->used = 0;
        }
        if (self->sprite.animated) {
            if (self->sprite.frame == 10.0f) {
                SoundMgr_PlaySE_Positional(SE_BERO, self->position);
            }
            if (self->sprite.state == SPRITE_ANIM_WRAP) {
                self->sprite.animated = 0;
            }
        }
        if (self->CheckCollision() == ITEMCOLL_HIT && work->driver != ItemTracker_GetTargetKart(self)) {
            self->DispatchHit(0, 0, 0);
            ItemTracker_GetTargetKart(self)->CancelItem();
            work->driver->usesLeft = 1;
        }
        if (self->sprite.animated) {
            ItemTracker_SetTrackPhase(self, 1);
        } else {
            ItemTracker_SetTrackPhase(self, 0);
        }
        if (self->sprite.animated) {
            Mtx_Copy(self->sprite.matrix, work->driver->GetJointByIdx(KARTJOINT_HEAD));
            self->PositionFromMatrix();
            self->scale = 1.0f;
        }
        if (work->launch) {
            ItemTracker_ReleaseLock(self);
            self->Dispose();
            return;
        }
        break;
    }
    Timers_Tick(work->timers);
}
