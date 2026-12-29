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

#include "game/ItemHitRegistry.h"
#include "game/types/math_fns.h"
#include "game/ItemAlias.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"

/* The bagubaguti (ITEM_BAGUBAGUTI, it_v_03_bag.dat): a biting bag held in the
 * hand and thrown (ITEM_LAUNCH_RELEASE) or taken away (ITEM_LAUNCH_DISCARD).
 * On the ground it wanders in a slow circle around the spot it landed on,
 * never more than 100 units from it, turning off walls and karts that deflect
 * it. A kart it bites loses its item (KartDriver::CancelItem) as a hit. It
 * goes when the hit registry drops it (ItemObject::RemoveHitEntry; the
 * 900-frame timer passed there is not used): the oldest dropped items go
 * while more than three are on the course. */
static void Item_Bagubaguti_Fade(ItemObject *self);
void Item_Bagubaguti_Dropped(ItemObject *self, ItemWorkCommon *sub);

/* The bag's tick: in the hand, then dropped and wandering; at its reaction
 * it fades out. */
void Item_Tick_Bagubaguti(ItemObject *self) {
    ItemWorkCommon *sub = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        sub->active = 1;
        self->sprite.Init(ITEMMODEL_IT_V_03_BAG);
        Item_StartActiveWithPriority(self, 0);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_IN_HAND:
            switch (self->subStep) {
            case ITEM_STEP_SETUP:
                self->sprite.SetMatrixSourceEnabled(1);
                self->sprite.SetAnim(0, 0.0f);
                Item_BeginFadeIn(self);
                self->subStep++;
            case ITEM_STEP_RUN:
                Item_BuildLocalTransformFromHandJoint(0.0f, DEG_TO_RAD(120.0f), 1.0f, self, 1);
                Item_HideInFirstPerson(self, sub->driver);
                switch (sub->launch) {
                case ITEM_LAUNCH_RELEASE:
                    Item_Throw(self, &sub->launch, 1.0f, 0.0f, 0);
                    break;
                case ITEM_LAUNCH_DISCARD:
                    Item_Discard(self, &sub->launch);
                    break;
                }
                break;
            }
            break;
        case ITEM_STEP_LET_GO:
            Item_Bagubaguti_Dropped(self, sub);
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
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    ItemObject_TickTimers(sub->timers);
}

/* On the ground: after 10 frames it walks in a turning circle, turned back
 * when it strays 100 from where it stopped, and reacts to karts and walls.
 * It goes once the item-hit registry marks it. */
void Item_Bagubaguti_Dropped(ItemObject *self, ItemWorkCommon *sub) {
    Vec wallN;
    Vec wallPos;
    int landed;
    float d;
    Vec dir;
    float sn;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->sprite.castShadow = 1;
        self->sprite.SetAnim(10, 0.0f);
        sub->timers[0] = 900;
        sub->timers[1] = 0;
        sub->timers[2] = 10;
        sub->seCh = -1;
        self->subStep++;
        self->AddHitEntry();
    case ITEM_DROPPED_SLIDE:
        if (sub->timers[2] == 0) {
            sub->u14.angle = 0.0f;
            sub->u18.angle = 0.0f;
            sub->anchor.x = self->position.x;
            sub->anchor.z = self->position.z;
            self->subStep++;
        }
        break;
    case ITEM_DROPPED_SETTLED:
        sub->u14.angle = Angle_Wrap(DEG_TO_RAD(3.0f) + sub->u14.angle);
        sub->u18.angle = Angle_Wrap(DEG_TO_RAD(3.0f) + sub->u18.angle);
        self->rotation.y = sub->u14.angle;
        sn = sinf(self->rotation.y);
        self->velocity.x = 0.5f * (3.0f * sn);
        sn = cosf(self->rotation.y);
        self->velocity.z = 0.5f * (3.0f * sn);
        d = Vec3_HorizontalDistance(&self->position, &sub->anchor);
        if (100.0f < d) {
            dir.x = self->position.x - sub->anchor.x;
            dir.z = self->position.z - sub->anchor.z;
            dir.x = 100.0f * (dir.x / d);
            dir.z = 100.0f * (dir.z / d);
            self->position.x = sub->anchor.x + dir.x;
            self->position.z = sub->anchor.z + dir.z;
            sub->u14.angle = Angle_Wrap(DEG_TO_RAD(90.0f) + sub->u14.angle);
        }
        break;
    }
    self->velocity.y += -0.1f;
    self->EaseScale(2.4f);
    if (sub->seCh < 0) {
        sub->seCh = SoundMgr_FindFreeSEChannel(SE_BAGUBAGUTI);
        if (sub->seCh >= 0) {
            SoundMgr_PlaySE_Positional(SE_BAGUBAGUTI, self->position, sub->seCh);
        }
    } else {
        SoundMgr_PlaySE_WithChannel(SE_BAGUBAGUTI, self->position, sub->seCh);
    }
    int collision = self->CheckCollision();
    switch (collision) {
    case ITEMCOLL_HIT:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                                ItemAlias_HitRemapLookup(self->kind), 0);
    case ITEMCOLL_BLOCKED:
        if (collision == ITEMCOLL_BLOCKED) {
            RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        }
        if (collision == ITEMCOLL_HIT) {
            ItemTracker_GetTargetKart(self)->CancelItem();
            self->DispatchHit(0, 0, 0);
        }
        ItemTracker_SetTrackPhase(self, 0);
        sub->timers[1] = 5; /* overwritten at once, as in the target */
        sub->timers[1] = 30;
        break;
    case ITEMCOLL_DEFLECTED:
        RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
        sub->u14.angle = Angle_Wrap(DEG_TO_RAD(180.0f) + sub->u14.angle);
        ItemTracker_SetTrackPhase(self, 0);
        sub->timers[1] = 5;
        break;
    case ITEMCOLL_NO_HIT:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    if (sub->timers[1] == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if (self->CheckWallCollision(&wallN, &wallPos) != 0) {
        sub->u14.angle = Angle_Wrap(DEG_TO_RAD(10.0f) + sub->u14.angle);
        self->position.x = wallPos.x;
        self->position.z = wallPos.z;
    }
    if (self->AdvanceFallingDrop(0.0f, &landed, 0) && landed) {
        self->velocity.y = 0.0f;
    }
    if (self->RemoveHitEntry(sub->timers[0], 0)) {
        if (sub->seCh >= 0) {
            SoundMgr_StopSE_OrSpecial(SE_BAGUBAGUTI, sub->seCh);
            sub->seCh = -1;
        }
        Item_HitOff(self);
        Item_Dispose(self);
    }
}

static void Item_Bagubaguti_Fade(ItemObject *self) {
    int landed;
    self->EaseScale(2.4f);
    if (self->AdvanceFallingDrop(0.0f, &landed, 0) && landed) {
        self->velocity.y = 0.0f;
    }
    Item_FadeOut(self, 0.1f);
}
