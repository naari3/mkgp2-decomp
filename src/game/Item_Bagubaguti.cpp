/* 0x8011D118..0x8011D890: the bagubaguti item (ITEM_BAGUBAGUTI,
 * it_v_03_bag.dat). */
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemLaunchInline.h"
#include "game/Item.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemObjectManager.h"
#include "game/ItemTracker.h"
#include "game/MathLib.h"

#include "game/types/math_fns.h"
#include "game/ItemAlias.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"

/* The animations of the Bagubaguti's model that the item uses. */
enum BaguAnim {
    BAGUANIM_HELD = 0,
    BAGUANIM_RUN = 10
};

/* The bagubaguti (ITEM_BAGUBAGUTI, it_v_03_bag.dat): a biting bag held in the
 * hand and thrown (ITEM_LAUNCH_RELEASE) or taken away (ITEM_LAUNCH_DISCARD).
 * On the ground it wanders in a slow circle around the spot it landed on,
 * never more than 100 units from it, turning off walls and karts that deflect
 * it. A kart it bites loses its item (KartDriver::CancelItem) as a hit. It
 * goes when the hit registry drops it (ItemObject::RemoveHitEntry; the
 * 900-frame timer passed there is not used): the oldest dropped items go
 * while more than three are on the course. */
static void Item_Bagubaguti_Fade(ItemObject *self);
void Item_Bagubaguti_Dropped(ItemObject *self, ItemWorkCommon *work);

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, ItemWorkCommon *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.SetMatrixSourceEnabled(1);
        self->sprite.SetAnim(BAGUANIM_HELD);
        self->BeginFadeIn();
        self->subStep++;
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(work->driver, 0.0f, DEG_TO_RAD(120.0f), 1.0f);
        self->ThrowOrDiscard(&work->launch, 1.0f, 0.0f);
        break;
    }
}

/* The bag's tick: in the hand, then dropped and wandering; at its reaction
 * it fades out. */
void Item_Tick_Bagubaguti(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        work->active = 1;
        self->sprite.Init(ITEMMODEL_IT_V_03_BAG);
        self->StartActiveWithPriority(ITEMPRI_NONE);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_IN_HAND:
            TickHeld(self, work);
            break;
        case ITEM_STEP_LET_GO:
            Item_Bagubaguti_Dropped(self, work);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            self->step++;
        case ITEM_STEP_RUN:
            Item_Bagubaguti_Fade(self);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    Timers_Tick(work->timers);
}

/* Walks in curves around the spot where it fell, at most 100 away. */
static inline void Wander(ItemObject *self, ItemWorkCommon *work) {
    Angle_TurnBy(work->angle, 3.0f);
    Angle_TurnBy(work->phase, 3.0f);
    self->rotation.y = work->angle;
    float sn = sinf(self->rotation.y);
    self->velocity.x = 0.5f * (3.0f * sn);
    sn = cosf(self->rotation.y);
    self->velocity.z = 0.5f * (3.0f * sn);
    float distance = Vec3_HorizontalDistance(&self->position, &work->anchor);
    if (100.0f < distance) {
        Vec dir;
        dir.x = self->position.x - work->anchor.x;
        dir.z = self->position.z - work->anchor.z;
        dir.x = 100.0f * (dir.x / distance);
        dir.z = 100.0f * (dir.z / distance);
        self->position.x = work->anchor.x + dir.x;
        self->position.z = work->anchor.z + dir.z;
        Angle_TurnBy(work->angle, 90.0f);
    }
}

/* On the ground: after 10 frames it walks in a turning circle, turned back
 * when it strays 100 from where it stopped, and reacts to karts and walls.
 * It goes once the item-hit registry marks it. */
void Item_Bagubaguti_Dropped(ItemObject *self, ItemWorkCommon *work) {
    Vec wallN;
    Vec wallPos;
    int landed;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->BeginTracking();
        self->sprite.castShadow = 1;
        self->sprite.SetAnim(BAGUANIM_RUN);
        Timers_Start(work->timers, 900);
        work->timers[2] = 10;
        work->seCh = -1;
        self->subStep++;
        self->AddHitEntry();
    case ITEM_DROPPED_SLIDE:
        if (work->timers[2] == 0) {
            work->angle = 0.0f;
            work->phase = 0.0f;
            work->anchor.x = self->position.x;
            work->anchor.z = self->position.z;
            self->subStep++;
        }
        break;
    case ITEM_DROPPED_SETTLED:
        Wander(self, work);
        break;
    }
    self->velocity.y += -0.1f;
    self->EaseScale(2.4f);
    SoundMgr_LoopSE(SE_BAGUBAGUTI, self->position, work->seCh);
    int collision = self->CheckCollision();
    switch (collision) {
    case ITEMCOLL_HIT:
        self->SayHit(work->driver);
    case ITEMCOLL_BLOCKED:
        self->SayIfBlocked(work, collision);
        if (collision == ITEMCOLL_HIT) {
            ItemTracker_GetTargetKart(self)->CancelItem();
            self->DispatchHit(0, 0, 0);
        }
        ItemTracker_SetTrackPhase(self, 0);
        work->timers[1] = 5; /* overwritten at once, as in the target */
        work->timers[1] = 30;
        break;
    case ITEMCOLL_DEFLECTED:
        self->SayDeflected(work->driver);
        Angle_TurnBy(work->angle, 180.0f);
        ItemTracker_SetTrackPhase(self, 0);
        work->timers[1] = 5;
        break;
    case ITEMCOLL_NO_HIT:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    self->BackOnTrackAfter(work->timers[1]);
    if (self->CheckWallCollision(&wallN, &wallPos) != 0) {
        Angle_TurnBy(work->angle, 10.0f);
        self->position.x = wallPos.x;
        self->position.z = wallPos.z;
    }
    if (self->AdvanceFallingDrop(0.0f, &landed, 0) && landed) {
        self->velocity.y = 0.0f;
    }
    if (self->RemoveHitEntry(work->timers[0])) {
        SoundMgr_EndSE(SE_BAGUBAGUTI, work->seCh);
        self->HitOff();
        self->Dispose();
    }
}

static void Item_Bagubaguti_Fade(ItemObject *self) {
    int landed;
    self->EaseScale(2.4f);
    if (self->AdvanceFallingDrop(0.0f, &landed, 0) && landed) {
        self->velocity.y = 0.0f;
    }
    self->FadeOut(0.1f);
}
