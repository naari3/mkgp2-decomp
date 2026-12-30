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
#include "game/Item.h"
#include "game/types/SpriteSlot.h"
#include "game/ItemObjectManager.h"
#include "game/ItemTracker.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemTicks.h"
#include "game/ItemMotionInline.h"
#include "game/FloatStep.h"
#include "game/AngleTurnInline.h"

/* The unibo (ITEM_UNIBO, it_u_05_uni.dat): held in the hand until used
 * (Item_Tick_Unibo); a use (ITEM_LAUNCH_RELEASE) spawns three ITEM_UNIBO_HIT
 * spiny balls (Item_Tick_UniboAttached) that circle the kart at 0, 120 and
 * 240 degrees, 10 units out. Each hits the karts it touches (5 frames apart)
 * and fades out after 600 frames, or once the kart's ITEMFX_UNIBO flag is
 * gone (checked from frame 60); the first ball carries the looping SE. */
void Item_Tick_Unibo(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_U_05_UNI);
        self->ShowTransparent();
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        break;
    }
    self->HideInFirstPerson(work->driver);
    if (work->launch) {
        if (work->launch == ITEM_LAUNCH_RELEASE) {
            for (int i = 0; i < 3; i++) {
                ItemObject *hit = ItemObject_SpawnWithAlias(ITEM_UNIBO_HIT);
                if (hit) {
                    hit->variant = i;
                    hit->common.SetUserFrom(*work);
                }
            }
        }
        self->FreeToPool();
    } else {
        Item_BuildLocalTransformFromHandJoint(5.0f, 0.0f, 0.5f, self, ITEMHOLD_FADE_IN);
    }
}

/* One of the three urchins circling a kart (variant 0..2, 120 degrees
 * apart), 10 out from it, spinning, with SE_UNIBO_LOOP on the first: it hits
 * the other karts it touches (then rests 5 frames), for up to 600 frames or
 * until the kart loses ITEMFX_UNIBO, then fades out. */
void Item_Tick_UniboAttached(ItemObject *self) {
    ItemWorkCommon *work = &self->common;
    float m[4][4];

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_U_05_UNI);
        self->sprite.castShadow = 1;
        self->BeginTracking();
        work->t = 0.0f;
        {
            /* The starting yaw of each of the three spiny balls. */
            float tbl[3] = { 0.0f, DEG_TO_RAD(120.0f), DEG_TO_RAD(240.0f) };

            work->phase = tbl[self->variant];
        }
        Timers_Start(work->timers, 600);
        work->timers[2] = 0;
        work->timers[3] = 60;
        work->seCh = -1;
        self->state++;
    case ITEM_STATE_ACTIVE:
        break;
    }
    self->HideInFirstPerson(work->driver);
    if (self->variant == 0) {
        if (work->seCh < 0) {
            work->seCh = SoundMgr_FindFreeSEChannel(SE_UNIBO_LOOP);
            if (work->seCh >= 0) {
                SoundMgr_PlaySE_Positional(SE_UNIBO_LOOP, self->position, work->seCh);
            }
        } else {
            SoundMgr_SetPos_WithChannel(SE_UNIBO_LOOP, self->position, work->seCh);
        }
    }
    if (self->CheckCollision() == ITEMCOLL_HIT && work->driver != ItemTracker_GetTargetKart(self)) {
        self->DispatchHit(0, 0, 0);
        ItemTracker_SetTrackPhase(self, 0);
        work->timers[1] = 5;
    }
    self->BackOnTrackAfter(work->timers[1]);
    if (work->timers[3] == 0) {
        if (!work->driver->itemBus->HasFlag(ITEMFX_UNIBO)) {
            work->timers[0] = 0;
        }
    }
    if (work->timers[0] == 0) {
        if (self->FadeStep(0.1f)) {
            SoundMgr_EndSE(SE_UNIBO_LOOP, work->seCh);
            ItemTracker_ReleaseLock(self);
            self->FreeToPool();
            return;
        }
    }
    Float_StepUp(&work->t, 0.05f, 1.0f);
    Angle_TurnBy(work->phase, -5.0f);
    Vec3_Set(&self->position, 0.0f, 5.0f, 10.0f * work->t);
    Vec2_RotateY(&self->position, &self->position, work->phase);
    work->driver->GetRootMatrix44(m);
    Mtx44_TransformVec3(&self->position, m, self->position);
    Angle_TurnBy(self->rotation.y, -10.0f);
    self->scale = 0.8f * work->t;
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    Timers_Tick(work->timers);
}
