/* 0x800FCCAC..0x800FD784: the magic hand item (ITEM_MAGIC_HAND,
 * it_e_01_magic_hand.dat). */
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/MathLib.h"
#include "game/types/ItemObject.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemTimer.h"
#include "game/GameIds.h"
#include "game/types/HandOverWork.h"
#include "game/types/Vec.h"

#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/Item.h"
#include "game/KartItem.h"
#include "game/types/math_fns.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemFinish.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemObjectPool.h"
#include "game/ItemObjectManager.h"
#include "game/ItemStateInline.h"
#include "game/ItemTicks.h"
#include "game/FloatStep.h"
#include "game/AngleTurnInline.h"
#include "game/Lerp.h"

/* The animations of the magic hand's model. */
enum HandOverAnim {
    HANDANIM_HELD = 0,
    HANDANIM_THROWN = 1,
    HANDANIM_RETURN = 2,
    HANDANIM_GRAB = 3
};

/* The magic hand (ITEM_MAGIC_HAND), step by step: held at the kart's hand
 * until it is used; then it sways ahead of the kart for 600 frames (780 with
 * longLife), and a second hand of the same kart ends the first one's search.
 * Once a kart is in front (45 degrees, 70 units), the hand flies to it, takes
 * its item (KartDriver::CancelItem) as a hit, brings it back and hands it to
 * its own kart (GrantItemIfBounded). With nobody found it fades out. */

/* Defined below. */
void Item_HandOver_HandToHand(ItemObject *self, HandOverWork *work);

/* The magic hand's tick (g_itemClassTable). */
void Item_Tick_HandOver(ItemObject *self) {
    HandOverWork *work = (HandOverWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_E_01_MAGIC_HAND);
        self->SetState(ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        Item_HandOver_HandToHand(self, work);
        break;
    case ITEM_STATE_REACT:
    case ITEM_STATE_DONE:
        self->DecrementCategoryBudget();
        work->driver->noItems = 0;
        self->FreeToPool();
        return;
    }
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    Timers_Tick(work->timers);
}

/* The magic hand's step after ITEM_STEP_THROWN, and the sub steps of both
 * (0 is ITEM_STEP_SETUP). */
enum HandOverStep {
    HANDOVER_STEAL = 3 /* a kart was found ahead */
};
enum HandOverThrownSubStep {
    HANDOVER_SEARCH = 1,
    HANDOVER_GIVE_UP = 2 /* nobody found in time: fades out */
};
enum HandOverStealSubStep {
    HANDOVER_REACH = 1,      /* flies to the kart and takes its item */
    HANDOVER_GRAB = 2,       /* the grab animation */
    HANDOVER_BRING_BACK = 3, /* back to its own kart, which gets the item */
    HANDOVER_FADE_OUT = 4
};

/* The item floats a little above a kart's hand. */
static inline void GetPlaceAboveHand(KartDriver *&kart, Vec &at) {
    kart->GetJointTranslation(KARTJOINT_HAND, &at);
    at.y += kart->GetVfxBindHeightOffset();
    at.y += 3.0f;
}

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, HandOverWork *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->ShowOnHand(HANDANIM_HELD);
        self->subStep++;
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(work->driver, 1.0f, DEG_TO_RAD(-15.0f), 1.5f);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->sprite.SetMatrixSourceEnabled(0);
            work->launch = 0;
            self->sprite.alpha = 1.0f;
            self->NextStep();
            break;
        case ITEM_LAUNCH_DISCARD:
            self->Discard(&work->launch);
            break;
        }
        break;
    }
}

/* In the hand until used; then it floats by the kart (600 frames, 780 for
 * the long one; an older hand of the same kart gives up) looking for a kart
 * within 70 and 45 degrees ahead. Found, it reaches out, takes that kart's
 * item (SE_HAND_OVER, a hit), and brings it back to the user's hand. */
void Item_HandOver_HandToHand(ItemObject *self, HandOverWork *work) {
    float m[4][4];
    float inv[4][4];
    Vec pos;
    float y;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_HELD:
        TickHeld(self, work);
        break;
    case ITEM_STEP_THROWN: {
        work->driver->GetRootMatrix44(m, &pos);
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->StartSpriteAnim(HANDANIM_THROWN);
            Mtx44_Inverse_GaussJordan(inv, m);
            Mtx44_TransformVec3(&work->offset, inv, self->position);
            if (work->longLife) {
                work->timers[0] = 780;
            } else {
                work->timers[0] = 600;
            }
            work->angle = DEG_TO_RAD(-90.0f);
            work->blend = 0.0f;
            for (int i = 0; i < ITEM_OBJECT_SLOTS; i++) {
                ItemObject *other = &g_itemObjectManager.slots[i];
                if (other->inUse && other->released == 0 && other != self && other->kind == ITEM_MAGIC_HAND) {
                    HandOverWork *isub = (HandOverWork *)other->work;
                    if (work->driver == isub->driver && other->state == ITEM_STATE_ACTIVE && other->step == ITEM_STEP_THROWN &&
                        other->subStep == HANDOVER_SEARCH) {
                        isub->timers[0] = 0;
                    }
                }
            }
            self->subStep++;
        case HANDOVER_SEARCH:
            work->target = FindNearestDriverWithinConeAndRadius(pos, work->driver, 1, Mtx44_GetYawOfPosZ(m),
                                                                DEG_TO_RAD(45.0f), 70.0f);
            if (work->target != 0) {
                self->NextStep();
            } else if (work->timers[0] == 0) {
                self->subStep++;
            }
            break;
        case HANDOVER_GIVE_UP:
            if (self->FadeStep(0.1f)) {
                self->Finish();
                return;
            }
            break;
        }
        if (self->sprite.state == SPRITE_ANIM_DONE) {
            self->StartSpriteAnim(HANDANIM_RETURN);
        }
        Float_StepUp(&work->blend, 1.0f / 15.0f, 1.0f);
        Angle_TurnBy(work->angle, 2.0f);
        Vec dir = { 0.0f, 7.0f, 10.0f };
        Vec2_RotateY(&dir, &dir, DEG_TO_RAD(45.0f) * sinf(work->angle));
        Vec3_Lerp(&work->offset, dir, work->offset, work->blend);
        Mtx44_TransformVec3(&self->position, m, work->offset);
        y = Angle_Wrap(DEG_TO_RAD(45.0f) * sinf(work->angle) + Mtx44_GetYawOfPosZ(m) + DEG_TO_RAD(180.0f));
        self->rotation.y = Angle_Wrap(Blend(self->rotation.y, y, work->blend));
        self->scale = 1.5f * work->driver->GetItemSizeFactor();
        self->HideInFirstPerson(work->driver);
        break;
    }
    case HANDOVER_STEAL: {
        Vec pa;
        GetPlaceAboveHand(work->target, pa);
        Vec pb;
        GetPlaceAboveHand(work->driver, pb);
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.animated = 1;
            work->blend = 0.0f;
            self->NextSubStep();
        case HANDOVER_REACH:
            switch (self->mode) {
            case ITEM_STEP_SETUP:
                self->StartSpriteAnim(HANDANIM_RETURN);
                work->angle = 0.0f;
                self->mode++;
            case ITEM_STEP_RUN:
                Vec3_Lerp(&self->position, pa, self->position, work->angle);
                work->angle += 0.05f;
                if (1.0f < work->angle) {
                    work->angle = 1.0f;
                    work->takerState = work->target->CancelItem();
                    self->DispatchHit(0, &self->position, work->target);
                    SoundMgr_PlaySE_Positional(SE_HAND_OVER, self->position);
                    self->NextSubStep();
                }
                break;
            }
            break;
        case HANDOVER_GRAB:
            switch (self->mode) {
            case ITEM_STEP_SETUP:
                self->StartSpriteAnim(HANDANIM_GRAB);
                self->mode++;
            case ITEM_STEP_RUN:
                Vec3_Copy(&self->position, &pa);
                if (self->sprite.state == SPRITE_ANIM_DONE) {
                    self->NextSubStep();
                }
                break;
            }
            break;
        case HANDOVER_BRING_BACK:
            switch (self->mode) {
            case ITEM_STEP_SETUP:
                work->angle = 0.0f;
                self->mode++;
            case ITEM_STEP_RUN:
                Vec3_Lerp(&self->position, pb, self->position, work->angle);
                work->angle += 0.05f;
                if (1.0f < work->angle) {
                    work->driver->GrantItemIfBounded(work->takerState, 0);
                    work->angle = 1.0f;
                    self->NextSubStep();
                }
                break;
            }
            break;
        case HANDOVER_FADE_OUT:
            self->HideInFirstPerson(work->driver);
            Vec3_Copy(&self->position, &pb);
            if (self->FadeStep(0.1f)) {
                self->Finish();
                return;
            }
            break;
        }
        if (self->subStep != HANDOVER_FADE_OUT) {
            Float_StepUp(&work->blend, 0.1f, 1.0f);
            y = Vec3_HorizontalYawTo(&pa, &pb);
            self->rotation.y =
                Angle_Wrap(Blend(self->rotation.y, y, work->blend));
        }
        self->scale = 1.5f * work->driver->GetItemSizeFactor();
        break;
    }
    }
}
