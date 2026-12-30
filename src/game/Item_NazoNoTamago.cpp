/* 0x8011040C..0x80111124: the mystery egg (ITEM_NAZO_NO_TAMAGO,
 * it_p_03_mystery_egg.dat). */
#include "game/SoundIds.h"
#include "game/DegToRad.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemMotionInline.h"
#include "game/ItemReactInline.h"
#include "game/types/HSD_JObj.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/speed_curves.h"
#include "game/MathLib.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemObjectManager.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"

#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemLeaveInline.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/DrawEffectCallbacks.h"
#include "game/RaceClock.h"
#include "game/ItemTicks.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"

/* What the egg holds (contents). */
enum {
    EGG_EMPTY,  /* nothing but the hit */
    EGG_TERESA, /* a Boo that goes for the struck kart */
    EGG_BOMB,
    EGG_CONTENTS
};

/* The nazo no tamago (ITEM_NAZO_NO_TAMAGO, it_p_03_mystery_egg.dat), the
 * mystery egg. Held until used, then thrown; it rolls and bounces off walls,
 * steering by ItemObject::HomingScanAndSteer (Item_NazoNoTamago_HeldThrown).
 * On a kart or an item it opens (Item_ResolveHit): a kart it struck directly
 * takes the hit and, by what the egg holds, also a teresa (ITEM_TERESA) or an
 * explosion (ITEM_BOMB_EXPLOSION). Pushed, it circles the pusher; a fall or
 * the hit registry dropping it make it fall and fade. */
extern void Item_NazoNoTamago_HeldThrown(ItemObject *self, ItemWorkCommon *work);

static void Item_NazoNoTamago_OrbitBack(ItemObject *self, ItemWorkCommon *work);
static void Item_NazoNoTamago_TetherToKart(ItemObject *self, ItemWorkCommon *work);
static void Item_TickFall(ItemObject *self, ItemWorkCommon *work);

/* The egg cracks open. On a direct kart hit it hits the kart, and by
 * contents holds nothing (0), lets out a Boo (1, ITEM_TERESA) or
 * blows up (2, ITEM_BOMB_EXPLOSION). */
static void Item_ResolveHit(ItemObject *self, ItemWorkCommon *work) {

    if (self->mode == ITEM_REACT_HIT_KART && work->reboundHit != 0) {
        ItemObject *teresa;
        self->DispatchHit(0, &self->position, work->target);
        switch (work->contents) {
        case EGG_EMPTY:
            self->sprite.HideJoint("item_mystery_egg_top_joint");
            break;
        case EGG_TERESA:
            self->sprite.HideJoint("item_mystery_egg_top_joint");
            teresa = ItemObject_SpawnWithAlias(ITEM_TERESA);
            if (teresa != 0) {
                teresa->variant = ITEMORIGIN_LOOSE;
                Vec3_Copy(&teresa->position, &self->position);
                teresa->common.SetUserFrom(*work);
                teresa->common.target = work->target;
            }
            break;
        case EGG_BOMB:
            self->LeaveHit(ITEM_BOMB_EXPLOSION, *work);
            break;
        }
    } else {
        self->sprite.HideJoint("item_mystery_egg_top_joint");
    }
    self->Finish();
}

/* The egg's states: held, thrown and homing; a kart hit, an item hit or a
 * push open it, a fall or a time-out make it fall and fade. */
void Item_Tick_NazoNoTamago(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        work->active = 1;
        self->sprite.Init(ITEMMODEL_IT_P_03_MYSTERY_EGG);
        self->sprite.ShowJoint("item_mystery_egg_top_joint");
        self->sprite.HideJoint("item_hahen_joint");
        self->hitPriority = ITEMPRI_MEDIUM;
        self->hitState = ITEMHIT_OFF;
        {
            /* In versus mode the fixed sequence, in turn, else at random. */
            unsigned char tbl[9] = { EGG_EMPTY, EGG_BOMB, EGG_TERESA, EGG_BOMB, EGG_EMPTY, EGG_TERESA,
                                     EGG_BOMB, EGG_EMPTY, EGG_TERESA };

            if (g_gameMode == GAMEMODE_VS) {
                work->contents = tbl[g_tamagoPickCursor++ % 9];
            } else {
                work->contents = Rand_RangeIntMax(15) % EGG_CONTENTS;
            }
        }
        self->SetState(ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        Item_NazoNoTamago_HeldThrown(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_ResolveHit(self, work);
            break;
        case ITEM_REACT_TETHER:
            Item_NazoNoTamago_TetherToKart(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_ResolveHit(self, work);
            break;
        case ITEM_REACT_PUSHED:
            Item_NazoNoTamago_OrbitBack(self, work);
            break;
        case ITEM_REACT_FELL:
            Item_TickFall(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_TickFall(self, work);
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

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, ItemWorkCommon *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->ShowFadingIn();
        self->subStep++;
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(work->driver, 3.0f, 0.0f, 1.2f);
        self->ThrowOrDiscard(&work->launch, 1.0f, 0.0f);
        break;
    }
}

/* In the hand until thrown or dropped, then flies at its target, bouncing
 * off walls (SE_ITEM_HIT), and turns into the reaction its collision gives. */
void Item_NazoNoTamago_HeldThrown(ItemObject *self, ItemWorkCommon *work) {
    Vec normal;
    int landed;
    int hit;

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
            work->timers[0] = 900;
            self->AddHitEntry();
            work->timers[1] = 0;
            self->subStep++;
        case ITEM_TOSS_FLY:
            self->FallAndSteer();
            break;
        case ITEM_TOSS_LANDED:
            break;
        }

        self->EaseScale(3.0f);
        hit = self->CheckCollision();
        switch (hit) {
        case ITEMCOLL_HIT:
            self->SayHit(work->driver, self->subStep == ITEM_TOSS_LANDED ? 1 : 0);
        case ITEMCOLL_BLOCKED:
            self->SayIfBlocked(work, hit);
        case ITEMCOLL_DEFLECTED:
            if (hit == ITEMCOLL_DEFLECTED) {
                self->SayDeflected(work->driver);
            }
        case ITEMCOLL_HELD:
            if (hit == ITEMCOLL_HELD) {
                self->SayHeld(work->driver);
            }
            if (hit == ITEMCOLL_DEFLECTED && self->subStep == ITEM_TOSS_FLY) {
                work->homing = 0;
                Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                                self->position, self->velocity);
                self->FlyFreeFor(&work->timers[1], 5);
                break;
            }
            self->EndHit(&work->target, &work->reboundHit, hit);
            self->ReactToKart(hit);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }

        self->BackOnTrackAfter(work->timers[1]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            self->ReactToHit();
            return;
        }
        if (self->subStep == ITEM_TOSS_FLY) {
            if (self->CheckWallCollision(&normal)) {
                Item_BounceOffWall(0.2f, 0.0f, self, normal, SE_ITEM_HIT, HITFX_MEDIUM);
                self->FaceVelocity();
            }
            if (self->AdvanceFallingDrop(4.0f, &landed, 0)) {
                if (landed != 0) {
                    DrawEffect_ItemHitBurst_Spawn(self->position, self->velocity, HITFX_MEDIUM);
                    self->Stop();
                    self->subStep = ITEM_TOSS_LANDED;
                }
            } else {
                self->HitOffAndReact(ITEM_REACT_FELL);
                return;
            }
        }
        if (self->RemoveHitEntry(work->timers[0])) {
            self->HitOff();
            self->Dispose();
        }
        break;
    }
}

/* Off the course or out of time: falls (not on a time-out) and fades. */
static void Item_TickFall(ItemObject *self, ItemWorkCommon *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->SetFadeDelay(&work->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        if (self->FadeStep(0.05f)) {
            self->Finish();
            return;
        }
    }
    if (self->mode == ITEM_REACT_FELL) {
        self->velocity.y += -0.1f;
    }
    if (self->mode == ITEM_REACT_FELL) {
        Angle_TurnBy(self->rotation.x, 5.0f);
    }
    self->EaseScale(3.0f);
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void Item_NazoNoTamago_TetherToKart(ItemObject *self, ItemWorkCommon *work) {
    self->ReturnToOwner(&work->tether, &work->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_NazoNoTamago_OrbitBack(ItemObject *self, ItemWorkCommon *work) {
    self->OrbitHitter(&work->anchor, &work->timers[0], 3.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}
