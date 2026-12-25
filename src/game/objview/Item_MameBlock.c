#define MATHLIB_VEC3_LERP_BY_VALUE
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
/* Item.h functions; Item.h is not included because it declares
 * FindNearestDriverWithinConeAndRadius by pointer (see below) */
extern int KartCharacterParam_GetIdentityIndex(struct KartDriver *);
#ifdef __MWERKS__
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
static inline void Vec3_Lerp_ByValue(Vec *out, Vec from, Vec to, float t) { Vec3_Lerp(out, &from, &to, t); }
#define Vec3_Lerp Vec3_Lerp_ByValue
#endif
/* Item.h functions, see the note at the top */
extern int KartItem_QueryEffectStateFromIse(struct KartDriver *);
extern void KartItem_ApplyEffectToTarget(ItemObject *, struct KartDriver *, int);
#include "game/ItemAlias.h"
/* Item.h */
extern void ItemHit_Dispatch(struct ItemObject *self, signed char kind, Vec *pos, struct KartDriver *kart);
#include "game/DrawEffectItemFx.h"
#include "game/DrawEffectSpawn.h"
#include "game/SoundMgr_SE.h"
/* Item.h */
extern void Item_DecayVelocityScalar(ItemObject *, float);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(struct KartDriver *);

extern int Item_AdvanceProjectileSimple(float targetHeight, float heightStep, ItemObject *item, float *height);
extern int Item_OrbitAnchorKart(ItemObject *self, Vec *off, unsigned int keep, float dYaw, float dPitch);
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
#include "game/byvalue/ItemObject_GetGroundTypeAt.h"
#include "game/ItemStateInline.h"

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
        Item_DecayVelocityScalar(self, 2.0f);
        Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &state->u14.groundY);
        {
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = 0;
            }
        }
        break;
    }
}

static void Orbit(ItemObject *self, ItemWorkCommon *state) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StopNoShadow(self);
        Vec3_Subtract_DestFirst(&state->anchor, &self->position, &self->hitBy->position);
        state->timers[0] = 30;
        self->step++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    Item_DecayVelocityScalar(self, 2.0f);
    if (Item_OrbitAnchorKart(self, &state->anchor, state->timers[0], 0.26179934f, 0.26179934f)) {
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
    }
}

static void Fade(ItemObject *self, ItemWorkCommon *state) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->rotation.z = 0.785398f;
        state->timers[0] = 10;
        self->step++;
    case ITEM_STEP_RUN:
        self->velocity.y += (-0.1f);
        Item_DecayVelocityScalar(self, 2.0f);
        if (state->timers[0] == 0) {
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = 0;
            }
        }
        break;
    }
}
void Item_MameBlock_HitKart(ItemObject *self, ItemWorkCommon *state) {
    Vec root;
    Vec joint;
    int result;
    DrawEffect *effect;
    Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(state->target));
    switch (self->step) {
    case 0:
        Item_Stop(self);
        state->u00.count = 3;
        Item_NextStep(self);
    case 1:
        switch (self->subStep) {
        case 2:
            break;
        case 0:
            state->u14.groundY = 0.0f;
            state->u18.lift = 11.0f;
            state->timers[0] = 20;
            state->u1C.gravity = 0.0f;
            self->subStep++;
        case 1:
            if (state->timers[0] == 0) self->subStep++;
            break;
        }
        {
            float step, value;
            value = state->u14.groundY;
            step = 0.2f;
            state->u14.groundY = value + step;
            if (1.0f < state->u14.groundY) state->u14.groundY = 1.0f;
        }
        if (state->timers[0] == 0) state->u1C.gravity += -0.1f;
        {
            float gravity, lift;
            lift = state->u18.lift;
            gravity = state->u1C.gravity;
            state->u18.lift = lift + gravity;
            if (state->u18.lift <= 0.0f) state->u18.lift = 0.0f;
        }
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(state->target, 15));
        joint.y += self->scale + (state->u18.lift + kMameBlockCharacterLift[KartCharacterParam_GetIdentityIndex(state->target)]);
        Vec3_Lerp(&self->position, joint, self->position, state->u14.groundY);
        if (state->u18.lift <= 0.0f) {
            result = KartItem_QueryEffectStateFromIse(state->target);
            KartItem_ApplyEffectToTarget(self, state->target, result);
            switch (result) {
            case ITEMCOLL_HIT:
                result = ItemAlias_HitRemapLookup(self->kind);
                RaceVoice_OnItemHitKart(state->driver, ItemTracker_GetTargetKart(self), result, 0);
                ItemHit_Dispatch(self, 0, &self->position, state->target);
                SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
                effect = DrawEffect_SpawnDirect(Effect_KartJoint15_Res7B_Update);
                if (effect != 0) {
                    Vec3_Copy(&effect->pos, &self->position);
                    effect->scale = self->scale;
                    effect->driver = state->target;
                }
                break;
            case ITEMCOLL_BLOCKED:
                RaceVoice_OnItemBlocked(state->driver, ItemTracker_GetTargetKart(self));
            case ITEMCOLL_DEFLECTED:
                if (result == ITEMCOLL_DEFLECTED) RaceVoice_OnItemDeflected(state->driver, ItemTracker_GetTargetKart(self));
                SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
                break;
            case ITEMCOLL_NO_HIT:
                Item_SetStep(self, 2);
                state->u00.count = 1;
                state->u14.groundY = state->u1C.gravity;
                Vec3_Subtract_DestFirst(&state->anchor, &self->position, &root);
                return;
            }
            if (state->u00.count != 0) state->u00.count--;
            if (state->u00.count != 0) {
                self->subStep = 0;
            } else {
                Item_SetStep(self, 2);
                state->u00.count = 0;
                Vec3_Subtract_DestFirst(&state->anchor, &self->position, &root);
                return;
            }
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            if (state->u00.count == 0) state->u14.groundY = 2.0f;
            state->timers[0] = 10;
            self->subStep++;
            break;
        case 1:
            break;
        }
        if (state->timers[0] == 0) {
            self->sprite.alpha -= 0.05f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = 0;
                return;
            }
        }
        state->u14.groundY += -0.1f;
        state->anchor.y += state->u14.groundY;
        Vec3_Add_DestFirst(&self->position, &root, &state->anchor);
        break;
    }
    Item_DecayVelocityScalar(self, 5.0f);
    if (FinalLapCoinJump_CheckActiveForObject(state->target)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
}
/* How a flying block ended is ItemObject::mode in ITEM_STATE_REACT
 * (ItemReaction): it found a kart, was knocked away by another item, timed
 * out and drops, was pushed by a kart and orbits, or bounced off a wall. */


#include "game/clGame.h"
/* the call passes the position by value, unlike Item.h's pointer form;
 * see docs/notes/port_abi.md */
#ifdef __MWERKS__
extern void *FindNearestDriverWithinConeAndRadius(Vec, void *, int, float, float, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void * FindNearestDriverWithinConeAndRadius(Vec *, void *, int, float, float, float);
static inline void * FindNearestDriverWithinConeAndRadius_ByValue(Vec pos, void *kart, int flag, float yaw, float cone, float radius) { return FindNearestDriverWithinConeAndRadius(&pos, kart, flag, yaw, cone, radius); }
#define FindNearestDriverWithinConeAndRadius FindNearestDriverWithinConeAndRadius_ByValue
#endif
extern int Item_CheckWallCollision(ItemObject *item, Vec *outNormal, Vec *outHitPosition);
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
#include "game/byvalue/Item_BounceOffWall.h"
#include "game/ItemHitInline.h"

void Item_MameBlock_Seek(ItemObject *self, ItemWorkCommon *state) {
    Vec wall;
    float maxv;
    float accel;
    switch (self->subStep) {
    case 0:
        self->hitState = ITEMHIT_ACTIVE;
        self->sprite.castShadow = 1;
        ItemObject_GetGroundTypeAt(self->position, &state->u14.groundY, 0);
        state->u14.groundY = self->position.y - state->u14.groundY;
        state->timers[0] = 300;
        state->timers[1] = 0;
        self->subStep++;
        break;
    case 1:
        break;
    }
    maxv = g_ccClass == CCCLASS_50 ? 1.0f : 2.0f;
    accel = g_ccClass == CCCLASS_50 ? 17.0f : 22.0f;
    Item_AccelClampVelocity(self, accel, maxv);
    Item_DecayVelocityScalar(self, 2.0f);
    state->target = FindNearestDriverWithinConeAndRadius(self->position, state->driver, 0, Vec3_ToYaw(&self->velocity), 0.785398f, 30.0f);
    if (state->target != 0) {
        self->hitState = ITEMHIT_OFF;
        ItemTracker_ReleaseLock(self);
        self->state = ITEM_STATE_REACT;
        self->step = 0;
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
            self->step = 0;
            self->mode = ITEM_REACT_ITEM_HIT;
            return;
        }
        self->state = ITEM_STATE_REACT;
        self->step = 0;
        self->mode = ITEM_REACT_PUSHED;
        return;
    }
    if (Item_CheckWallCollision(self, &wall, 0)) {
        Item_HitOff(self);
        Item_BounceOffWall(0.2f, 2.0f, self, wall, 0, 0);
        SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
        self->state = ITEM_STATE_REACT;
        self->step = 0;
        self->mode = ITEM_REACT_WALL;
        return;
    }
    if (!Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &state->u14.groundY)) {
        Item_HitOff(self);
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
        return;
    }
    if (state->timers[0] == 0) {
        Item_HitOff(self);
        self->state = ITEM_STATE_REACT;
        self->step = 0;
        self->mode = ITEM_REACT_TIMEOUT;
    }
}

float g_mameBlockHeldScale = 2.0f;
#include "game/SpriteSlot.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
/* Item.h functions, see the note at the top */
struct SpriteSlot;
extern void Item_RenderHandheldByCharacter(ItemObject *item, const Vec *offset, const Vec *rotation, int mode, float baseScale);
extern void Item_InitLaunchFromKart(float distance, float bend, ItemObject *self, const Vec *origin);
extern void Item_MameBlock_Seek(ItemObject *, ItemWorkCommon *);
extern void Item_MameBlock_HitKart(ItemObject *, ItemWorkCommon *);
void Item_Tick_MameBlock(ItemObject *self) {
    /* Preserve the by-value vector copies used by these pointer ABIs. */
    Vec transformPos;
    Vec transformRot;
    Vec heldRot;
    Vec heldPos;
    ItemWorkCommon *state = &self->common;
    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, 0x85);
        self->hitPriority = 3;
        self->hitState = ITEMHIT_OFF;
        self->state = ITEM_STATE_ACTIVE;
        Item_SetStep(self, 0);
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            switch (self->subStep) {
            case 0:
                Item_ShowFadingIn(self);
                self->subStep++;
                break;
            case 1:
                break;
            }
            heldRot = g_mameBlockHeldRot;
            heldPos = g_mameBlockHeldPos;
            Item_RenderHandheldByCharacter(self, &heldPos, &heldRot, 1, g_mameBlockHeldScale);
            if (FinalLapCoinJump_CheckActiveForObject(state->driver)) self->sprite.animated = 0;
            else self->sprite.animated = 1;
            switch (state->launch) {
            case 1:
                self->sprite.animated = 1;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                self->sprite.alpha = 1.0f;
                state->launch = 0;
                Item_InitLaunchFromKart(5.0f, 0.0f, self, &state->anchor);
                Item_NextStep(self);
                break;
            case 2:
                state->launch = 0;
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = 0;
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&state->anchor, KartDriver_GetJointByIdx(state->driver, 12));
                break;
            }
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
    transformRot = self->rotation;
    transformPos = self->position;
    SpriteSlot_SetTransform(&self->sprite, &transformPos, &transformRot, self->scale);
    if (state->timers[0] != 0) state->timers[0]--;
    if (state->timers[1] != 0) state->timers[1]--;
    if (state->timers[2] != 0) state->timers[2]--;
    if (state->timers[3] != 0) state->timers[3]--;
}

