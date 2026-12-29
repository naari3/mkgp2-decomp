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
#include "game/KartJointPosition.h"
#include "game/KartPosition.h"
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
void Item_HandOver_HandToHand(ItemObject *self, HandOverWork *sub);

/* The magic hand's tick (g_itemClassTable). */
void Item_Tick_HandOver(ItemObject *self) {
    HandOverWork *sub = (HandOverWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_E_01_MAGIC_HAND);
        self->SetState(ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        Item_HandOver_HandToHand(self, sub);
        break;
    case ITEM_STATE_REACT:
    case ITEM_STATE_DONE:
        self->DecrementCategoryBudget();
        sub->driver->noItems = 0;
        self->FreeToPool();
        return;
    }
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    ItemObject_TickTimers(sub->timers);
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

/* In the hand until used; then it floats by the kart (600 frames, 780 for
 * the long one; an older hand of the same kart gives up) looking for a kart
 * within 70 and 45 degrees ahead. Found, it reaches out, takes that kart's
 * item (SE_HAND_OVER, a hit), and brings it back to the user's hand. */
void Item_HandOver_HandToHand(ItemObject *self, HandOverWork *sub) {
    float m[4][4];
    float inv[4][4];
    Vec pos;
    float y;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.SetMatrixSourceEnabled(1);
            self->StartSpriteAnim(HANDANIM_HELD);
            self->BeginFadeIn();
            self->subStep++;
        case ITEM_STEP_RUN:
            Item_BuildLocalTransformFromHandJoint(1.0f, DEG_TO_RAD(-15.0f), 1.5f, self, ITEMHOLD_FADE_IN);
            self->HideInFirstPerson(sub->driver);
            switch (sub->launch) {
            case ITEM_LAUNCH_RELEASE:
                self->sprite.SetMatrixSourceEnabled(0);
                sub->launch = 0;
                self->sprite.alpha = 1.0f;
                self->NextStep();
                break;
            case ITEM_LAUNCH_DISCARD:
                self->Discard(&sub->launch);
                break;
            }
            break;
        }
        break;
    case ITEM_STEP_THROWN: {
        KartDriver_ReadMatrix(m, sub->driver);
        Mtx44_GetTranslation_ColMajor(&pos, m);
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->StartSpriteAnim(HANDANIM_THROWN);
            Mtx44_Inverse_GaussJordan(inv, m);
            Mtx44_TransformVec3(&sub->offset, inv, self->position);
            if (sub->longLife) {
                sub->timers[0] = 780;
            } else {
                sub->timers[0] = 600;
            }
            sub->angle = DEG_TO_RAD(-90.0f);
            sub->blend = 0.0f;
            for (int i = 0; i < 0x100; i++) {
                ItemObject *it = &g_itemObjectManager.slots[i];
                if (it->inUse && it->released == 0 && it != self && it->kind == ITEM_MAGIC_HAND) {
                    HandOverWork *isub = (HandOverWork *)it->work;
                    if (sub->driver == isub->driver && it->state == ITEM_STATE_ACTIVE && it->step == ITEM_STEP_THROWN &&
                        it->subStep == HANDOVER_SEARCH) {
                        isub->timers[0] = 0;
                    }
                }
            }
            self->subStep++;
        case HANDOVER_SEARCH:
            sub->target = FindNearestDriverWithinConeAndRadius(pos, sub->driver, 1, Mtx44_GetYawOfPosZ(m),
                                                               DEG_TO_RAD(45.0f), 70.0f);
            if (sub->target != 0) {
                self->NextStep();
            } else if (sub->timers[0] == 0) {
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
        Float_StepUp(&sub->blend, 1.0f / 15.0f, 1.0f);
        Angle_TurnBy(sub->angle, 2.0f);
        Vec dir = { 0.0f, 7.0f, 10.0f };
        Vec2_RotateY(&dir, &dir, DEG_TO_RAD(45.0f) * sinf(sub->angle));
        Vec3_Lerp(&sub->offset, dir, sub->offset, sub->blend);
        Mtx44_TransformVec3(&self->position, m, sub->offset);
        y = Angle_Wrap(DEG_TO_RAD(45.0f) * sinf(sub->angle) + Mtx44_GetYawOfPosZ(m) + DEG_TO_RAD(180.0f));
        self->rotation.y = Angle_Wrap(Blend(self->rotation.y, y, sub->blend));
        self->scale = 1.5f * sub->driver->GetItemSizeFactor();
        self->HideInFirstPerson(sub->driver);
        break;
    }
    case HANDOVER_STEAL: {
        Vec pa;
        KartDriver_GetJointPosition(&pa, sub->target, KARTJOINT_HAND);
        pa.y += sub->target->GetVfxBindHeightOffset();
        pa.y += 3.0f;
        Vec pb;
        KartDriver_GetJointPosition(&pb, sub->driver, KARTJOINT_HAND);
        pb.y += sub->driver->GetVfxBindHeightOffset();
        pb.y += 3.0f;
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.animated = 1;
            sub->blend = 0.0f;
            self->subStep++;
            self->mode = ITEM_STEP_SETUP;
        case HANDOVER_REACH:
            switch (self->mode) {
            case ITEM_STEP_SETUP:
                self->StartSpriteAnim(HANDANIM_RETURN);
                sub->angle = 0.0f;
                self->mode++;
            case ITEM_STEP_RUN:
                Vec3_Lerp(&self->position, pa, self->position, sub->angle);
                sub->angle += 0.05f;
                if (1.0f < sub->angle) {
                    sub->angle = 1.0f;
                    sub->takerState = sub->target->CancelItem();
                    self->DispatchHit(0, &self->position, sub->target);
                    SoundMgr_PlaySE_Positional(SE_HAND_OVER, self->position);
                    self->subStep++;
                    self->mode = ITEM_STEP_SETUP;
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
                    self->subStep++;
                    self->mode = ITEM_STEP_SETUP;
                }
                break;
            }
            break;
        case HANDOVER_BRING_BACK:
            switch (self->mode) {
            case ITEM_STEP_SETUP:
                sub->angle = 0.0f;
                self->mode++;
            case ITEM_STEP_RUN:
                Vec3_Lerp(&self->position, pb, self->position, sub->angle);
                sub->angle += 0.05f;
                if (1.0f < sub->angle) {
                    sub->driver->GrantItemIfBounded(sub->takerState, 0);
                    sub->angle = 1.0f;
                    self->subStep++;
                    self->mode = ITEM_STEP_SETUP;
                }
                break;
            }
            break;
        case HANDOVER_FADE_OUT:
            self->HideInFirstPerson(sub->driver);
            Vec3_Copy(&self->position, &pb);
            if (self->FadeStep(0.1f)) {
                self->Finish();
                return;
            }
            break;
        }
        if (self->subStep != HANDOVER_FADE_OUT) {
            Float_StepUp(&sub->blend, 0.1f, 1.0f);
            y = Vec3_HorizontalYawTo(&pa, &pb);
            self->rotation.y =
                Angle_Wrap(Blend(self->rotation.y, y, sub->blend));
        }
        self->scale = 1.5f * sub->driver->GetItemSizeFactor();
        break;
    }
    }
}
