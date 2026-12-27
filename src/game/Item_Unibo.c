#include "game/types/ItemObject.h"
#include "game/ItemSpriteInline.h"
#include "game/MathLib.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/Vec.h"
#include "game/Item.h"
#include "game/SpriteSlot.h"
#include "game/KartItem.h"
#include "game/ItemObjectManager.h"
#include "game/ItemTracker.h"


extern int SoundMgr_CountActiveSEInstances(int se); /* with SoundMgr_SE.h in place of this copy the unit does not build the same */
extern void SoundMgr_PlaySE_Positional(int se, Vec pos, int ch); /* with SoundMgr_SE.h in place of this copy the unit does not build the same */
extern void SoundMgr_PlaySE_WithChannel(int se, Vec pos, int ch); /* with SoundMgr_SE.h in place of this copy the unit does not build the same */
extern void SoundMgr_StopSE_OrSpecial(unsigned int id, int ch); /* with SoundMgr_SE.h in place of this copy the unit does not build the same */
#include "game/Mtx_TransposeToMtx44.h"

void Item_Tick_UniboAttached(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    float m[4][4];

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, 0x84);
        self->sprite.castShadow = 1;
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        w->u14.t = 0.0f;
        {
            /* Starting yaw of each of the three spiny balls: 0, 120 and 240 degrees. */
            float tbl[3] = { 0.0f, 2.0943947f, 4.1887894f };

            w->u18.angle = tbl[self->variant];
        }
        w->timers[0] = 600;
        w->timers[1] = 0;
        w->timers[2] = 0;
        w->timers[3] = 60;
        w->seCh = -1;
        self->state++;
    case ITEM_STATE_ACTIVE:
        break;
    }
    Item_HideDuringCoinJump(self, w->driver);
    if (self->variant == 0) {
        if (w->seCh < 0) {
            w->seCh = SoundMgr_CountActiveSEInstances(0xCC);
            if (w->seCh >= 0) {
                SoundMgr_PlaySE_Positional(0xCC, self->position, w->seCh);
            }
        } else {
            SoundMgr_PlaySE_WithChannel(0xCC, self->position, w->seCh);
        }
    }
    if (ItemCollision_Check(self) == 1 && w->driver != ItemTracker_GetTargetKart(self)) {
        ItemHit_Dispatch(self, 0, 0, 0);
        ItemTracker_SetTrackPhase(self, 0);
        w->timers[1] = 5;
    }
    if (w->timers[1] == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if (w->timers[3] == 0) {
        if ((w->driver->itemBus->mask & 0x1000000000000ULL) == 0) {
            w->timers[0] = 0;
        }
    }
    if (w->timers[0] == 0) {
        self->sprite.alpha = self->sprite.alpha - 0.1f;
        if (self->sprite.alpha < 0.0f) {
            if (w->seCh >= 0) {
                SoundMgr_StopSE_OrSpecial(0xCC, w->seCh);
                w->seCh = -1;
            }
            ItemTracker_ReleaseLock(self);
            ItemObject_FreeToPool(self);
            return;
        }
    }
    w->u14.t += 0.05f;
    if (1.0f < w->u14.t) {
        w->u14.t = 1.0f;
    }
    w->u18.angle = BuildOrientationFromYaw(-0.087266445f + w->u18.angle);
    Vec3_Set(&self->position, 0.0f, 5.0f, 10.0f * w->u14.t);
    Vec2_RotateY(&self->position, &self->position, w->u18.angle);
    Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(w->driver));
    Mtx44_TransformVec3(&self->position, m, self->position);
    self->rotation.y = BuildOrientationFromYaw(-0.17453289f + self->rotation.y);
    self->scale = 0.8f * w->u14.t;
    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    ItemObject_TickTimers(w->timers);
}


void Item_Tick_Unibo(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    int i;
    ItemObject *o;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, 0x84);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.alpha = 0.0f;
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        break;
    }
    Item_HideDuringCoinJump(self, w->driver);
    if (w->launch) {
        if (w->launch == 1) {
            for (i = 0; i < 3; i++) {
                o = ItemObject_SpawnWithAlias(0x8D, 0xFF);
                if (o) {
                    o->variant = i;
                    o->common.owner = w->owner;
                    o->common.driver = w->driver;
                }
            }
        }
        ItemObject_FreeToPool(self);
    } else {
        Item_BuildLocalTransformFromHandJoint(5.0f, 0.0f, 0.5f, self, 1);
    }
}

