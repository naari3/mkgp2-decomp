/* 0x8011CC34..0x8011D118: the sea urchin (ITEM_UNIBO, it_u_05_uni.dat) and
 * the urchin stuck on a kart. */
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/ItemFinish.h"
#include "game/types/ItemObject.h"
#include "game/ItemSpriteInline.h"
#include "game/MathLib.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/Vec.h"
#include "game/Item.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/ItemObjectManager.h"
#include "game/ItemTracker.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemTicks.h"

/* The unibo (ITEM_UNIBO, it_u_05_uni.dat): held in the hand until used
 * (Item_Tick_Unibo); a use (launch 1) spawns three ITEM_UNIBO_HIT spiny
 * balls (Item_Tick_UniboAttached) that circle the kart at 0, 120 and 240
 * degrees, 10 units out. Each hits the karts it touches (5 frames apart)
 * and fades out after 600 frames, or once the kart's ITEMFX_UNIBO flag is
 * gone (checked from frame 60); the first ball carries the looping SE. */
void Item_Tick_Unibo(ItemObject *self) {
    ItemWorkCommon *w = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_U_05_UNI);
        self->sprite.SetMatrixSourceEnabled(1);
        self->sprite.alpha = 0.0f;
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        break;
    }
    Item_HideInFirstPerson(self, w->driver);
    if (w->launch) {
        if (w->launch == ITEM_LAUNCH_RELEASE) {
            for (int i = 0; i < 3; i++) {
                ItemObject *o = ItemObject_SpawnWithAlias(ITEM_UNIBO_HIT, 0xFF);
                if (o) {
                    o->variant = i;
                    o->common.owner = w->owner;
                    o->common.driver = w->driver;
                }
            }
        }
        self->FreeToPool();
    } else {
        Item_BuildLocalTransformFromHandJoint(5.0f, 0.0f, 0.5f, self, 1);
    }
}

/* One of the three urchins circling a kart (variant 0..2, 120 degrees
 * apart), 10 out from it, spinning, with SE_UNIBO_LOOP on the first: it hits
 * the other karts it touches (then rests 5 frames), for up to 600 frames or
 * until the kart loses ITEMFX_UNIBO, then fades out. */
void Item_Tick_UniboAttached(ItemObject *self) {
    ItemWorkCommon *w = &self->common;
    float m[4][4];

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_U_05_UNI);
        self->sprite.castShadow = 1;
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        w->u14.t = 0.0f;
        {
            /* Starting yaw of each of the three spiny balls: 0, 120 and 240 degrees. */
            float tbl[3] = { 0.0f, DEG_TO_RAD(120.0f), DEG_TO_RAD(240.0f) };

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
    Item_HideInFirstPerson(self, w->driver);
    if (self->variant == 0) {
        if (w->seCh < 0) {
            w->seCh = SoundMgr_FindFreeSEChannel(SE_UNIBO_LOOP);
            if (w->seCh >= 0) {
                SoundMgr_PlaySE_Positional(SE_UNIBO_LOOP, self->position, w->seCh);
            }
        } else {
            SoundMgr_PlaySE_WithChannel(SE_UNIBO_LOOP, self->position, w->seCh);
        }
    }
    if (self->CheckCollision() == ITEMCOLL_HIT && w->driver != ItemTracker_GetTargetKart(self)) {
        self->DispatchHit(0, 0, 0);
        ItemTracker_SetTrackPhase(self, 0);
        w->timers[1] = 5;
    }
    if (w->timers[1] == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if (w->timers[3] == 0) {
        if (!w->driver->itemBus->HasFlag(ITEMFX_UNIBO)) {
            w->timers[0] = 0;
        }
    }
    if (w->timers[0] == 0) {
        if (Item_FadeStep(self, 0.1f)) {
            if (w->seCh >= 0) {
                SoundMgr_StopSE_OrSpecial(SE_UNIBO_LOOP, w->seCh);
                w->seCh = -1;
            }
            ItemTracker_ReleaseLock(self);
            self->FreeToPool();
            return;
        }
    }
    w->u14.t += 0.05f;
    if (1.0f < w->u14.t) {
        w->u14.t = 1.0f;
    }
    w->u18.angle = Angle_Wrap(DEG_TO_RAD(-5.0f) + w->u18.angle);
    Vec3_Set(&self->position, 0.0f, 5.0f, 10.0f * w->u14.t);
    Vec2_RotateY(&self->position, &self->position, w->u18.angle);
    Mtx_TransposeToMtx44(m, w->driver->GetKartRootMtx());
    Mtx44_TransformVec3(&self->position, m, self->position);
    self->rotation.y = Angle_Wrap(DEG_TO_RAD(-10.0f) + self->rotation.y);
    self->scale = 0.8f * w->u14.t;
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    ItemObject_TickTimers(w->timers);
}
