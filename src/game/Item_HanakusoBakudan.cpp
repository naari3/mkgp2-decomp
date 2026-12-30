/* 0x8010EA84..0x8010F40C: Wario's nose bomb (ITEM_HANAKUSO_BAKUDAN,
 * it_o_01_hanakuso_bom.dat). */
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/GameIds.h"
#include "game/ItemMotionInline.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/MathLib.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/Item.h"
#include "game/types/SpriteSlot.h"
#include "game/ItemObjectManager.h"
#include "game/ItemTracker.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemTicks.h"
#include "game/ItemHitVoice.h"

/* The hanakuso bakudan (ITEM_HANAKUSO_BAKUDAN, it_o_01_hanakuso_bom.dat).
 * Held at the kart's hand joint (KARTJOINT_HAND) until used, then thrown
 * ahead (speed 10) and falling (Item_HanakusoBakudan_HeldAndThrown). On a
 * kart it hits or on an item, a wall or the ground it sticks and fades out
 * after 10 frames (Item_HanakusoBakudan_StickAndFade), and pushed it circles
 * the pusher. */
static void Hanakuso_OrbitBack(ItemObject *self, ItemWorkCommon *work);
static void Hanakuso_TetherToKart(ItemObject *self, ItemWorkCommon *work);
void Item_HanakusoBakudan_StickAndFade(ItemObject *self, ItemWorkCommon *work);
void Item_HanakusoBakudan_HeldAndThrown(ItemObject *self, ItemWorkCommon *work);

/* What the end of the flight looks like, by its cause (self->mode). */
static inline void TickReact(ItemObject *self, ItemWorkCommon *work) {
    switch (self->mode) {
    case ITEM_REACT_HIT_KART:
        Item_HanakusoBakudan_StickAndFade(self, work);
        break;
    case ITEM_REACT_TETHER:
        Hanakuso_TetherToKart(self, work);
        break;
    case ITEM_REACT_ITEM_HIT:
        Item_HanakusoBakudan_StickAndFade(self, work);
        break;
    case ITEM_REACT_PUSHED:
        Hanakuso_OrbitBack(self, work);
        break;
    case ITEM_REACT_WALL:
        Item_HanakusoBakudan_StickAndFade(self, work);
        break;
    case ITEM_REACT_LANDED:
        Item_HanakusoBakudan_StickAndFade(self, work);
        break;
    case ITEM_REACT_FELL:
        Item_HanakusoBakudan_StickAndFade(self, work);
        break;
    }
}

/* The nose bomb's tick: held and thrown, then its reaction (circle back
 * when pushed, else stick and fade); moves and places the sprite. */
void Item_Tick_HanakusoBakudan(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_O_01_HANAKUSO_BOM);
        self->StartActiveWithPriority(ITEMPRI_LIGHT);
    case ITEM_STATE_ACTIVE:
        Item_HanakusoBakudan_HeldAndThrown(self, work);
        break;
    case ITEM_STATE_REACT:
        TickReact(self, work);
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    Timers_Tick(work->timers);
}

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, ItemWorkCommon *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.animated = 0;
        self->subStep++;
    case ITEM_STEP_RUN:
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            work->launch = 0;
            work->driver->GetJointTranslation(KARTJOINT_HAND, &self->position);
            self->Launch(10.0f, 0.0f, work->anchor);
            break;
        case ITEM_LAUNCH_DISCARD:
            self->Discard(&work->launch);
            break;
        default:
            work->driver->GetJointTranslation(KARTJOINT_HAND, &work->anchor);
            break;
        }
        break;
    }
}

/* Hidden in the hand until thrown (from hand joint (KARTJOINT_HAND), speed
 * 10) or discarded; then it falls in an arc and reacts to a kart, a block, an
 * item, a push, a wall, landing or a fall. */
void Item_HanakusoBakudan_HeldAndThrown(ItemObject *self, ItemWorkCommon *work) {
    int landed;
    int collision;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_HELD:
        TickHeld(self, work);
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->HitOnWithShadow();
            self->sprite.animated = 1;
            self->sprite.alpha = 1.0f;
            self->scale = 1.0f;
            work->timers[0] = 0;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        self->velocity.y += -0.05f;
        collision = self->CheckCollision();
        switch (collision) {
        case ITEMCOLL_HIT:
            self->SayHit(work->driver);
        case ITEMCOLL_BLOCKED:
            self->SayIfBlocked(work, collision);
        case ITEMCOLL_HELD:
            if (collision == ITEMCOLL_HELD) {
                self->SayHeld(work->driver);
            }
            self->StrikeAndEnd(collision, &work->target);
            if (collision != ITEMCOLL_HELD) {
                self->React(ITEM_REACT_HIT_KART);
                return;
            }
            self->React(ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_DEFLECTED:
            self->SayDeflected(work->driver);
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            work->timers[0] = 5;
            break;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        self->BackOnTrackAfter(work->timers[0]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            self->ReactToHitStopping();
            return;
        }
        if (self->CheckWallCollision() != 0) {
            self->Stop();
            self->HitOffAndReact(ITEM_REACT_WALL);
            return;
        }
        if (self->AdvanceFallingDrop(0.0f, &landed, 0)) {
            if (landed) {
                self->Stop();
                self->HitOffAndReact(ITEM_REACT_LANDED);
            }
        } else {
            self->HitOffAndReact(ITEM_REACT_FELL);
        }
        break;
    }
}

/* Sticks to the kart it hit, 6 out from its centre on the ground plane (or
 * falls on its own), and fades out after 10 frames. */
void Item_HanakusoBakudan_StickAndFade(ItemObject *self, ItemWorkCommon *work) {
    float kartMtx[4][4];
    float inv[4][4];

    switch (self->step) {
    case ITEM_STEP_SETUP:
        work->timers[0] = 10;
        if (work->target) {
            Vec3_Subtract_DestFirst(&self->position, &self->position, &self->velocity);
            work->target->GetRootMatrix44(kartMtx);
            Mtx44_Inverse_GaussJordan(inv, kartMtx);
            Mtx44_TransformVec3(&work->anchor, inv, self->position);
            Vec3_ScaleXZ(&work->anchor, &work->anchor, 6.0f * (1.0f / Vec3_HorizontalMagnitude(&work->anchor)));
            self->Stop();
        }
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        self->sprite.alpha -= 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = ITEM_STEP_SETUP;
            return;
        }
    }
    if (work->target == 0) {
        if (self->mode == ITEM_REACT_ITEM_HIT || self->mode == ITEM_REACT_FELL) {
            self->velocity.y += -0.1f;
        }
    } else {
        float m[4][4];
        if (work->target->IsFirstPersonViewer()) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        work->target->GetRootMatrix44(m);
        Mtx44_TransformVec3(&self->position, m, work->anchor);
    }
    self->EaseScale(1.0f);
}

static void Hanakuso_TetherToKart(ItemObject *self, ItemWorkCommon *work) {
    self->ReturnToOwner(&work->tether, &work->tetherScale, 0.0f, 0.0f);
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Hanakuso_OrbitBack(ItemObject *self, ItemWorkCommon *work) {
    self->OrbitHitter(&work->anchor, &work->timers[0], 1.0f, 0.0f, 0.0f);
}
