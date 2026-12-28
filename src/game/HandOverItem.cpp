/* 0x800FCCAC..0x800FD784: the magic hand item (ITEM_MAGIC_HAND,
 * it_e_01_magic_hand.dat). */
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

/* The magic hand (ITEM_MAGIC_HAND), step by step: held at the kart's hand
 * until it is used; then it sways ahead of the kart for 600 frames (780 with
 * longLife), and a second hand of the same kart ends the first one's search.
 * Once a kart is in front (45 degrees, 70 units), the hand flies to it, takes
 * its item (KartDriver::CancelItem) as a hit, brings it back and hands it to
 * its own kart (GrantItemIfBounded). With nobody found it fades out. */
struct KartDriver;
struct Vec;

/* Defined below. */
void Item_HandOver_HandToHandTick(ItemObject *self, HandOverWork *sub);

/* Item_Tick_HandOver (0x800FD648): the magic hand's tick (g_itemClassTable). */
void Item_Tick_HandOver(ItemObject *self) {
    HandOverWork *sub = (HandOverWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_E_01_MAGIC_HAND);
        Item_SetState(self, ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        Item_HandOver_HandToHandTick(self, sub);
        break;
    case ITEM_STATE_REACT:
    case ITEM_STATE_DONE:
        ItemObject_DecrementCategoryBudget(self);
        sub->driver->noItems = 0;
        ItemObject_FreeToPool(self);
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
 * item (sound 0xB1, a hit), and brings it back to the user's hand. */
void Item_HandOver_HandToHandTick(ItemObject *self, HandOverWork *sub) {
    float m[4][4];
    float inv[4][4];
    Vec pos;
    ItemObject *it;
    int i;
    float s;
    float y;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(self);
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.SetMatrixSourceEnabled(1);
            Item_StartSpriteAnim(self, 0);
            Item_BeginFadeIn(self);
            self->subStep++;
        case ITEM_STEP_RUN:
            Item_BuildLocalTransformFromHandJoint(1.0f, -0.26179934f, 1.5f, self, 1);
            Item_HideInFirstPerson(self, sub->driver);
            switch (sub->launch) {
            case ITEM_LAUNCH_RELEASE:
                self->sprite.SetMatrixSourceEnabled(0);
                sub->launch = 0;
                self->sprite.alpha = 1.0f;
                Item_NextStep(self);
                break;
            case ITEM_LAUNCH_DISCARD:
                Item_Discard(self, &sub->launch);
                break;
            }
            break;
        }
        break;
    case ITEM_STEP_THROWN: {
        Mtx_TransposeToMtx44(m, sub->driver->GetKartRootMtx());
        Mtx44_GetTranslation_ColMajor(&pos, m);
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_StartSpriteAnim(self, 1);
            Mtx44_Inverse_GaussJordan(inv, m);
            Mtx44_TransformVec3(&sub->offset, inv, self->position);
            if (sub->longLife) {
                sub->timers[0] = 780;
            } else {
                sub->timers[0] = 600;
            }
            sub->u14.angle = -1.570796f;
            sub->blend = 0.0f;
            for (i = 0; i < 0x100; i++) {
                it = &g_itemObjectManager.slots[i];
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
                                                               0.785398f, 70.0f);
            if (sub->target != 0) {
                Item_NextStep(self);
            } else if (sub->timers[0] == 0) {
                self->subStep++;
            }
            break;
        case HANDOVER_GIVE_UP:
            if (Item_FadeStep(self, 0.1f)) {
                Item_Finish(self);
                return;
            }
            break;
        }
        if (self->sprite.state == SPRITE_ANIM_DONE) {
            Item_StartSpriteAnim(self, 2);
        }
        sub->blend += 0.06666667f;
        if (1.0f < sub->blend) {
            sub->blend = 1.0f;
        }
        sub->u14.angle = Angle_Wrap(0.034906577f + sub->u14.angle);
        Vec dir = { 0.0f, 7.0f, 10.0f };
        Vec2_RotateY(&dir, &dir, 0.785398f * sinf(sub->u14.angle));
        Vec3_Lerp(&sub->offset, dir, sub->offset, sub->blend);
        Mtx44_TransformVec3(&self->position, m, sub->offset);
        s = sinf(sub->u14.angle);
        y = Angle_Wrap(3.141592f + (0.785398f * s + Mtx44_GetYawOfPosZ(m)));
        self->rotation.y = Angle_Wrap(self->rotation.y * (1.0f - sub->blend) + y * sub->blend);
        self->scale = 1.5f * sub->driver->GetItemSizeFactor();
        Item_HideInFirstPerson(self, sub->driver);
        break;
    }
    case HANDOVER_STEAL: {
        Vec pa;
        Mtx44_GetTranslation_RowMajor(&pa, KartDriver_GetJointByIdx(sub->target, KARTJOINT_HAND));
        pa.y += sub->target->GetVfxBindHeightOffset();
        pa.y += 3.0f;
        Vec pb;
        Mtx44_GetTranslation_RowMajor(&pb, KartDriver_GetJointByIdx(sub->driver, KARTJOINT_HAND));
        pb.y += sub->driver->GetVfxBindHeightOffset();
        pb.y += 3.0f;
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.animated = 1;
            sub->blend = 0.0f;
            self->subStep++;
            self->mode = 0;
        case HANDOVER_REACH:
            switch (self->mode) {
            case 0:
                Item_StartSpriteAnim(self, 2);
                sub->u14.angle = 0.0f;
                self->mode++;
            case 1:
                Vec3_Lerp(&self->position, pa, self->position, sub->u14.angle);
                sub->u14.angle += 0.05f;
                if (1.0f < sub->u14.angle) {
                    sub->u14.angle = 1.0f;
                    sub->takerState = sub->target->CancelItem();
                    ItemHit_Dispatch(self, 0, &self->position, sub->target);
                    SoundMgr_PlaySE_Positional(0xB1, self->position, 0);
                    self->subStep++;
                    self->mode = 0;
                }
                break;
            }
            break;
        case HANDOVER_GRAB:
            switch (self->mode) {
            case 0:
                Item_StartSpriteAnim(self, 3);
                self->mode++;
            case 1:
                Vec3_Copy(&self->position, &pa);
                if (self->sprite.state == SPRITE_ANIM_DONE) {
                    self->subStep++;
                    self->mode = 0;
                }
                break;
            }
            break;
        case HANDOVER_BRING_BACK:
            switch (self->mode) {
            case 0:
                sub->u14.angle = 0.0f;
                self->mode++;
            case 1:
                Vec3_Lerp(&self->position, pb, self->position, sub->u14.angle);
                sub->u14.angle += 0.05f;
                if (1.0f < sub->u14.angle) {
                    sub->driver->GrantItemIfBounded(sub->takerState, 0);
                    sub->u14.angle = 1.0f;
                    self->subStep++;
                    self->mode = 0;
                }
                break;
            }
            break;
        case HANDOVER_FADE_OUT:
            Item_HideInFirstPerson(self, sub->driver);
            Vec3_Copy(&self->position, &pb);
            if (Item_FadeStep(self, 0.1f)) {
                Item_Finish(self);
                return;
            }
            break;
        }
        if (self->subStep != HANDOVER_FADE_OUT) {
            sub->blend += 0.1f;
            if (1.0f < sub->blend) {
                sub->blend = 1.0f;
            }
            y = Vec3_HorizontalYawTo(&pa, &pb);
            self->rotation.y =
                Angle_Wrap(self->rotation.y * (1.0f - sub->blend) + y * sub->blend);
        }
        self->scale = 1.5f * sub->driver->GetItemSizeFactor();
        break;
    }
    }
}
