/* Item_MameBlock (0x80198ABC..0x801998F8): the MameBlock item: its tick
 * (Item_Tick_MameBlock, with the seek for the nearest kart ahead) and its
 * hit on a kart (Item_MameBlock_HitKart). */
#include "game/ItemTimer.h"
#include "game/MathLib.h"
#include "game/ItemMotionInline.h"
#include "game/ItemOrbitInline.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemTracker.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/DrawEffect.h"

/* Per-character lift of the block above the kart (by identity index). */
const float kMameBlockCharacterLift[12] = {
    2.5f, 3.0f, 1.5f, 2.0f, 0.5f, 2.0f, 1.0f, 2.0f,
    3.0f, 3.0f, 1.0f, 0.0f
};
Vec g_mameBlockHeldPos = {0.0f, 1.5f, 0.0f};
Vec g_mameBlockHeldRot = {0.34906578f, 2.6179934f, 0.0f};
struct KartDriver;
#include "game/KartItem.h"
#include "game/Item.h"
#include "game/ItemAlias.h"
#include "game/DrawEffectItemFx.h"
#include "game/DrawEffectSpawn.h"
#include "game/SoundMgr_SE.h"

#include "game/ItemObjectManager.h"
#include "game/ItemStateInline.h"

#include "game/clGame.h"
#include "game/ItemHitInline.h"

float g_mameBlockHeldScale = 2.0f;
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"
struct SpriteSlot;

static void Drop(ItemObject *self, ItemWorkCommon *state);
static void Orbit(ItemObject *self, ItemWorkCommon *state);
static void Fade(ItemObject *self, ItemWorkCommon *state);
void Item_MameBlock_HitKart(ItemObject *self, ItemWorkCommon *state);
void Item_MameBlock_Seek(ItemObject *self, ItemWorkCommon *state);
static void Item_MameBlock_Held(ItemObject *self, ItemWorkCommon *state);

/* Held, then thrown (Seek); in ITEM_STATE_REACT the mode picks HitKart,
 * Fade, Orbit or Drop. Moves the block by its velocity every frame. */
void Item_Tick_MameBlock(ItemObject *self) {
    ItemWorkCommon *state = &self->common;
    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(0x85); /* it_v_00_block.dat */
        self->hitPriority = 3;
        self->hitState = ITEMHIT_OFF;
        self->state = ITEM_STATE_ACTIVE;
        Item_SetStep(self, ITEM_STEP_SETUP);
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            Item_MameBlock_Held(self, state);
            break;
        case ITEM_STEP_RUN:
            Item_MameBlock_Seek(self, state);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_MameBlock_HitKart(self, state);
            break;
        case ITEM_REACT_BLOCKED:
            Fade(self, state);
            break;
        case ITEM_REACT_ITEM_HIT:
            Fade(self, state);
            break;
        case ITEM_REACT_PUSHED:
            Orbit(self, state);
            break;
        case ITEM_REACT_WALL:
            Fade(self, state);
            break;
        case ITEM_REACT_TIMEOUT:
            Drop(self, state);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    ItemObject_TickTimers(state->timers);
}

static void Item_MameBlock_Held(ItemObject *self, ItemWorkCommon *state) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        Item_ShowFadingIn(self);
        self->subStep++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    Item_RenderHandheldByCharacter(self, g_mameBlockHeldPos, g_mameBlockHeldRot, 1, g_mameBlockHeldScale);
    Item_HideInFirstPerson(self, state->driver);
    switch (state->launch) {
    case 1:
        self->sprite.animated = 1;
        self->sprite.SetMatrixSourceEnabled(0);
        self->sprite.alpha = 1.0f;
        state->launch = 0;
        Item_InitLaunchFromKart(5.0f, 0.0f, self, &state->anchor);
        Item_NextStep(self);
        break;
    case 2:
        state->launch = 0;
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = ITEM_STEP_SETUP;
        break;
    default:
        Mtx44_GetTranslation_RowMajor(&state->anchor, KartDriver_GetJointByIdx(state->driver, 12));
        break;
    }
}

/* The thrown block speeds up to the class's cap and follows the ground for
 * up to 300 frames. When a kart other than the thrower is within 30 units
 * and 45 degrees of its heading, it goes on to Item_MameBlock_HitKart.
 * Otherwise how it ends is ItemObject::mode in ITEM_STATE_REACT
 * (ItemReaction): knocked away by another item (Fade), pushed by a kart
 * (Orbit), bounced off a wall (Fade) or timed out (Drop). */
void Item_MameBlock_Seek(ItemObject *self, ItemWorkCommon *state) {
    Vec wall;
    float step;
    float maxSpeed;
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->hitState = ITEMHIT_ACTIVE;
        self->sprite.castShadow = 1;
        ItemObject_GetGroundTypeAt(self->position, &state->u14.groundY, 0);
        state->u14.groundY = self->position.y - state->u14.groundY;
        state->timers[0] = 300;
        state->timers[1] = 0;
        self->subStep++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    step = g_ccClass == CCCLASS_50 ? 1.0f : 2.0f;
    maxSpeed = g_ccClass == CCCLASS_50 ? 17.0f : 22.0f;
    Item_AccelClampVelocity(self, maxSpeed, step);
    Item_EaseScale(self, 2.0f);
    state->target = FindNearestDriverWithinConeAndRadius(self->position, state->driver, 0,
                                                         Vec3_ToYaw(&self->velocity), 0.785398f, 30.0f);
    if (state->target != 0) {
        self->hitState = ITEMHIT_OFF;
        ItemTracker_ReleaseLock(self);
        self->state = ITEM_STATE_REACT;
        self->step = ITEM_STEP_SETUP;
        self->mode = ITEM_REACT_HIT_KART;
        return;
    }
    if (self->hitState == ITEMHIT_HIT) {
        Item_HitOff(self);
        if (self->hitSource == ITEMHIT_SRC_ITEM) {
            Item_ApplyHitImpulse(self);
            self->velocity.x *= 0.2f;
            self->velocity.z *= 0.2f;
            self->velocity.y = 2.0f;
            SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
            self->state = ITEM_STATE_REACT;
            self->step = ITEM_STEP_SETUP;
            self->mode = ITEM_REACT_ITEM_HIT;
            return;
        }
        self->state = ITEM_STATE_REACT;
        self->step = ITEM_STEP_SETUP;
        self->mode = ITEM_REACT_PUSHED;
        return;
    }
    if (Item_CheckWallCollision(self, &wall, 0)) {
        Item_HitOff(self);
        Item_BounceOffWall(0.2f, 2.0f, self, wall, 0, 0);
        SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
        self->state = ITEM_STATE_REACT;
        self->step = ITEM_STEP_SETUP;
        self->mode = ITEM_REACT_WALL;
        return;
    }
    if (!Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &state->u14.groundY)) {
        Item_HitOff(self);
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = ITEM_STEP_SETUP;
        return;
    }
    if (state->timers[0] == 0) {
        Item_HitOff(self);
        self->state = ITEM_STATE_REACT;
        self->step = ITEM_STEP_SETUP;
        self->mode = ITEM_REACT_TIMEOUT;
    }
}

/* The block's step after ITEM_STEP_RUN, and the sub steps of that one (0 is
 * ITEM_STEP_SETUP in both). */
enum MameBlockStep {
    MAME_FALL_OFF = 2 /* falls away and fades */
};
enum MameBlockDropSubStep {
    MAME_HOVER = 1, /* 20 frames over the head */
    MAME_DROP = 2   /* drops onto it */
};

/* The block flies over the target, 11 units above its joint 15 plus the
 * character's lift, waits 20 frames and drops on it; at the bottom the
 * hit is applied (voice, sound 0xCB, the ring effect on a hit). It drops
 * three times, unless one misses (ITEMCOLL_NO_HIT); then it falls away,
 * hopping up first after the third, and fades out after 10 frames. */
void Item_MameBlock_HitKart(ItemObject *self, ItemWorkCommon *state) {
    Vec root;
    Vec joint;
    int result;
    short alias;
    DrawEffect *effect;
    Mtx44_GetTranslation_RowMajor(&root, state->target->GetKartRootMtx());
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_Stop(self);
        state->u00.count = 3;
        Item_NextStep(self);
    case ITEM_STEP_RUN:
        switch (self->subStep) {
        case MAME_DROP:
            break;
        case ITEM_STEP_SETUP:
            state->u14.t = 0.0f;
            state->u18.lift = 11.0f;
            state->timers[0] = 20;
            state->u1C.gravity = 0.0f;
            self->subStep++;
        case MAME_HOVER:
            if (state->timers[0] == 0) {
                self->subStep++;
            }
            break;
        }
        {
            float step, value;
            value = state->u14.t;
            step = 0.2f;
            state->u14.t = value + step;
            if (1.0f < state->u14.t) {
                state->u14.t = 1.0f;
            }
        }
        if (state->timers[0] == 0) {
            state->u1C.gravity += -0.1f;
        }
        {
            float gravity, lift;
            lift = state->u18.lift;
            gravity = state->u1C.gravity;
            state->u18.lift = lift + gravity;
            if (state->u18.lift <= 0.0f) {
                state->u18.lift = 0.0f;
            }
        }
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(state->target, 15));
        joint.y +=
            self->scale + (state->u18.lift + kMameBlockCharacterLift[state->target->GetCharaIndex()]);
        Vec3_Lerp(&self->position, joint, self->position, state->u14.t);
        if (state->u18.lift <= 0.0f) {
            result = state->target->GetItemCollision();
            KartItem_ApplyEffectToTarget(self, state->target, result);
            switch (result) {
            case ITEMCOLL_HIT:
                alias = ItemAlias_HitRemapLookup(self->kind);
                RaceVoice_OnItemHitKart(state->driver, ItemTracker_GetTargetKart(self), alias, 0);
                ItemHit_Dispatch(self, 0, &self->position, state->target);
                SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
                effect = DrawEffect_SpawnDirect(Effect_BombRing_Update);
                if (effect != 0) {
                    Vec3_Copy(&effect->pos, &self->position);
                    effect->scale = self->scale;
                    effect->work.driver = state->target;
                }
                break;
            case ITEMCOLL_BLOCKED:
                RaceVoice_OnItemBlocked(state->driver, ItemTracker_GetTargetKart(self));
            case ITEMCOLL_DEFLECTED:
                if (result == ITEMCOLL_DEFLECTED) {
                    RaceVoice_OnItemDeflected(state->driver, ItemTracker_GetTargetKart(self));
                }
                SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
                break;
            case ITEMCOLL_NO_HIT:
                Item_SetStep(self, MAME_FALL_OFF);
                state->u00.count = 1;
                state->u14.vy = state->u1C.gravity;
                Vec3_Subtract_DestFirst(&state->anchor, &self->position, &root);
                return;
            }
            if (state->u00.count != 0) {
                state->u00.count--;
            }
            if (state->u00.count != 0) {
                self->subStep = ITEM_STEP_SETUP;
            } else {
                Item_SetStep(self, MAME_FALL_OFF);
                state->u00.count = 0;
                Vec3_Subtract_DestFirst(&state->anchor, &self->position, &root);
                return;
            }
        }
        break;
    case MAME_FALL_OFF:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            if (state->u00.count == 0) {
                state->u14.vy = 2.0f;
            }
            state->timers[0] = 10;
            self->subStep++;
            break;
        case ITEM_STEP_RUN:
            break;
        }
        if (state->timers[0] == 0) {
            self->sprite.alpha -= 0.05f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = ITEM_STEP_SETUP;
                return;
            }
        }
        state->u14.vy += -0.1f;
        state->anchor.y += state->u14.vy;
        Vec3_Add_DestFirst(&self->position, &root, &state->anchor);
        break;
    }
    Item_EaseScale(self, 5.0f);
    Item_HideInFirstPerson(self, state->target);
}

static void Fade(ItemObject *self, ItemWorkCommon *state) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->rotation.z = 0.785398f;
        state->timers[0] = 10;
        self->step++;
    case ITEM_STEP_RUN:
        self->velocity.y += -0.1f;
        Item_EaseScale(self, 2.0f);
        if (state->timers[0] == 0) {
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = ITEM_STEP_SETUP;
            }
        }
        break;
    }
}

static void Orbit(ItemObject *self, ItemWorkCommon *state) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitter(self, &state->anchor);
        state->timers[0] = 30;
        self->step++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    Item_EaseScale(self, 2.0f);
    if (Item_OrbitAnchorKart(self, &state->anchor, state->timers[0], 0.26179934f, 0.26179934f)) {
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = ITEM_STEP_SETUP;
    }
}

/* Phases 5, 6 and the fade of phases 1, 4 and 7 are static functions that
 * Item_Tick_MameBlock expands. Their stand-alone copies come first in the
 * object and are dropped by the linker; they are why the float pool starts
 * with 2, 7, 1, 0.1, 0 (Drop), 0.2618 (Orbit) and 0.785, -0.1 (Fade) ahead
 * of HitKart's 11. The split into these three functions is ASSUMED. */
static void Drop(ItemObject *self, ItemWorkCommon *state) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &state->u14.groundY, 0);
        state->u14.groundY = self->position.y - state->u14.groundY;
        self->step++;
    case ITEM_STEP_RUN:
        Item_EaseScale(self, 2.0f);
        Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &state->u14.groundY);
        {
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = ITEM_STEP_SETUP;
            }
        }
        break;
    }
}
