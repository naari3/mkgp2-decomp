/* 0x80112738..0x8011297C: Yoshi's tongue (ITEM_BERO). */
#include "game/SoundIds.h"
#include "game/types/ItemObject.h"
#include "game/GameIds.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/ItemObjectManager.h"
#include "game/ItemTracker.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemDispose.h"
#include "game/ItemTicks.h"

/* Item_Tick_Bero: Yoshi's tongue (ITEM_BERO, yoshi_bero.dat). It waits on
 * the kart; each use (u00.directHit) plays the tongue animation from the
 * kart's joint 15, and a kart it catches meanwhile loses its item
 * (KartDriver::CancelItem) as a hit, which sets the user's itemResult. The
 * launch flag frees it. */
void Item_Tick_Bero(ItemObject *self) {
    ItemWorkCommon *w = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_YOSHI_BERO);
        self->sprite.animated = 0;
        self->sprite.SetMatrixSourceEnabled(1);
        w->u00.directHit = 0;
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 0);
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        if (w->u00.directHit) {
            Item_StartSpriteAnim(self, 2);
            self->sprite.animated = 1;
            w->u00.directHit = 0;
        }
        if (self->sprite.animated) {
            if (10.0f == self->sprite.frame) {
                SoundMgr_PlaySE_Positional(SE_BERO, self->position, 0);
            }
            if (self->sprite.state == SPRITE_ANIM_WRAP) {
                self->sprite.animated = 0;
            }
        }
        if (self->CheckCollision() == 1 && w->driver != ItemTracker_GetTargetKart(self)) {
            self->DispatchHit(0, 0, 0);
            ItemTracker_GetTargetKart(self)->CancelItem();
            w->driver->itemResult = 1;
        }
        if (self->sprite.animated) {
            ItemTracker_SetTrackPhase(self, 1);
        } else {
            ItemTracker_SetTrackPhase(self, 0);
        }
        if (self->sprite.animated) {
            Mtx_Copy(self->sprite.matrix, KartDriver_GetJointByIdx(w->driver, KARTJOINT_HEAD));
            Mtx44_GetTranslation_RowMajor(&self->position, self->sprite.matrix);
            self->scale = 1.0f;
        }
        if (w->launch) {
            ItemTracker_ReleaseLock(self);
            Item_Dispose(self);
            return;
        }
        break;
    }
    ItemObject_TickTimers(w->timers);
}
