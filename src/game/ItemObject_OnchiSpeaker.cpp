#include "game/MathLib.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemOrbitInline.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemMotionInline.h"
#include "game/DrawEffectFreeInline.h"
#include "game/JointByName.h"
#include "game/ItemTracker.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/DrawEffect.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"

/* Active (attached to kart) state for the Onchi Speaker item. */

#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
#include "game/KartItem.h"
#include "game/clGame.h"

#include "game/DrawEffectPool.h"
#include "game/DrawEffectSpawn.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/types/SpriteSlot.h"
#include "game/types/math_fns.h"
#include "game/DrawEffectItemFx.h"
#include "game/ItemAlias.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"
struct SpriteSlot;

struct DrawEffect;

static void OnchiSpeaker_OrbitBack(ItemObject *item, ItemWorkCommon *state);
static void OnchiSpeaker_TetherToKart(ItemObject *item, ItemWorkCommon *state);
void OnchiSpeaker_HauntHitKart(ItemObject *item, ItemWorkCommon *state);
void OnchiSpeaker_State2_Flight(ItemObject *item, ItemWorkCommon *state);
void OnchiSpeaker_State1_Held(ItemObject *item, ItemWorkCommon *state);

void ItemObject_Tick_OnchiSpeaker(ItemObject *item) {
    ItemWorkCommon *state = &item->common;
    switch (item->state) {
    case ITEM_STATE_SPAWN:
        item->sprite.InitNonLoop(0x40); /* it_j_02_onchi_speaker.dat */
        item->sprite.flags = 4;
        Item_StartActiveWithPriority(item, 3);
    case ITEM_STATE_ACTIVE:
        OnchiSpeaker_State1_Held(item, state);
        break;
    case ITEM_STATE_REACT:
        switch (item->mode) {
        case ITEM_REACT_HIT_KART:
            OnchiSpeaker_HauntHitKart(item, state);
            break;
        case ITEM_REACT_BLOCKED:
            OnchiSpeaker_State2_Flight(item, state);
            break;
        case ITEM_REACT_TETHER:
            OnchiSpeaker_TetherToKart(item, state);
            break;
        case ITEM_REACT_ITEM_HIT:
            OnchiSpeaker_State2_Flight(item, state);
            break;
        case ITEM_REACT_PUSHED:
            OnchiSpeaker_OrbitBack(item, state);
            break;
        case ITEM_REACT_WALL:
            OnchiSpeaker_State2_Flight(item, state);
            break;
        case ITEM_REACT_FELL:
            OnchiSpeaker_State2_Flight(item, state);
            break;
        case ITEM_REACT_TIMEOUT:
            OnchiSpeaker_State2_Flight(item, state);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(item);
        return;
    }
    Item_Move(item);
    item->sprite.SetTransform(item->position, item->rotation, item->scale);
    item->sprite.TickAnim();
    if (item->sprite.animated) {
        DrawEffect_OnchiSoundWave_FollowItem(state->effect, item->position, item->scale, item->sprite.alpha);
    } else {
        DrawEffect_OnchiSoundWave_FollowItem(state->effect, item->position, item->scale, 0.0f);
    }
    if (state->timers[0]) {
        state->timers[0]--;
    }
    if (state->timers[1]) {
        state->timers[1]--;
    }
    if (state->timers[2]) {
        state->timers[2]--;
    }
    if (state->timers[3]) {
        state->timers[3]--;
    }
}

/* Held/launch/homing state for the Onchi Speaker item. */
static inline void PlayImpactSound(ItemObject *item) {
    SoundMgr_PlaySE_Positional(203, item->position, 0);
}

static inline void BounceSpeaker(ItemObject *item, Vec *wall) {
    Item_BounceOffWall(0.2f, 2.0f, item, *wall, 203, 2);
}

void OnchiSpeaker_State1_Held(ItemObject *item, ItemWorkCommon *state) {
    Vec wall;
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(item);
    case ITEM_STEP_RUN:
        switch (item->subStep) {
        case ITEM_STEP_SETUP:
            item->sprite.SetMatrixSourceEnabled_WithReseed(1);
            Item_StartSpriteAnim(item, 0);
            Item_BeginFadeIn(item);
            item->subStep++;
        case ITEM_STEP_RUN:
            Item_BuildLocalTransformFromHandJoint(3.0f, 2.8797927f, 1.2f, item, 1);
            if (Kart_IsFirstPersonViewer(state->driver)) {
                item->sprite.animated = 0;
            } else {
                item->sprite.animated = 1;
            }
            switch (state->launch) {
            case 1:
                Item_Throw(item, &state->launch, 5.0f, 0.0f, &state->anchor);
                break;
            case 2:
                Item_Discard(item, &state->launch);
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&state->anchor, KartDriver_GetJointByIdx(state->driver, 12));
                break;
            }
            break;
        }
        break;
    case 2:
        switch (item->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(item);
            Item_StartSpriteAnim(item, 1);
            ItemObject_GetGroundTypeAt(item->position, &state->u14.groundY, 0);
            state->u14.groundY = item->position.y - state->u14.groundY;
            state->timers[0] = 300;
            state->timers[1] = 0;
            item->subStep++;
            break;
        case ITEM_STEP_RUN:
            break;
        }
        Item_HomingScanAndSteer(item, &item->rotation.y, 0);
        Item_AccelClampVelocity(item, g_ccClass == CCCLASS_50 ? 17.0f : 22.0f,
                                g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
        Item_EaseScale(item, 3.0f);
        switch (ItemCollision_Check(item)) {
        case ITEMCOLL_HIT: {
            short hit = ItemAlias_HitRemapLookup(item->kind);
            RaceVoice_OnItemHitKart(state->driver, ItemTracker_GetTargetKart(item), hit, 0);
            state->target = ItemTracker_GetTargetKart(item);
            ItemHit_Dispatch(item, 0, 0, 0);
            Item_HitOffAndReact(item, ITEM_REACT_HIT_KART);
            return;
        }
        case ITEMCOLL_BLOCKED:
            RaceVoice_OnItemBlocked(state->driver, ItemTracker_GetTargetKart(item));
            Item_HitOffKeepTarget(item, &state->target);
            Item_PopUp(item, 0.1f);
            Item_React(item, ITEM_REACT_BLOCKED);
            return;
        case 3:
            RaceVoice_OnItemDeflected(state->driver, ItemTracker_GetTargetKart(item));
            state->counter = 0;
            Item_ComputeYawRelativeApproach(&item->velocity, ItemTracker_GetTargetKart(item), item->position,
                                            item->velocity);
            Item_FlyFreeFor(item, &state->timers[1], 5);
            break;
        case 4:
            Item_ReportHitKeepTarget(item, &state->driver, &state->target);
            Item_React(item, ITEM_REACT_TETHER);
            return;
        case 5:
            ItemTracker_SetTrackPhase(item, 1);
            break;
        }
        if (state->timers[1] == 0) {
            ItemTracker_SetTrackPhase(item, 1);
        }
        if (item->hitState == ITEMHIT_HIT) {
            Item_HitOff(item);
            if (item->hitSource == ITEMHIT_SRC_ITEM) {
                PlayImpactSound(item);
                Item_KnockUp(item, 0.2f);
                Item_React(item, ITEM_REACT_ITEM_HIT);
            } else {
                Item_React(item, ITEM_REACT_PUSHED);
            }
            return;
        }
        if (Item_CheckWallCollision(item, &wall, 0)) {
            Item_HitOff(item);
            BounceSpeaker(item, &wall);
            Item_React(item, ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, item, &state->u14.groundY)) {
            Item_HitOffAndReact(item, ITEM_REACT_FELL);
            return;
        }
        if (state->timers[0] == 0) {
            Item_HitOffAndReact(item, ITEM_REACT_TIMEOUT);
        }
        break;
    }
}

void OnchiSpeaker_State2_Flight(ItemObject *item, ItemWorkCommon *state) {
    Vec initialRoot;
    Vec root;
    float height;
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_StartSpriteAnim(item, 0);
        ItemObject_GetGroundTypeAt(item->position, &state->u14.height, 0);
        if (item->mode != ITEM_REACT_TIMEOUT) {
            state->timers[0] = 10;
        } else {
            state->timers[0] = 0;
        }
        if (item->mode == ITEM_REACT_TIMEOUT) {
            item->velocity.y = 0.0f;
        }
        if (state->target) {
            Mtx44_GetTranslation_RowMajor(&initialRoot, state->target->GetKartRootMtx());
            Vec3_Subtract_DestFirst(&state->anchor, &item->position, &initialRoot);
            Vec3_Copy(&state->vel, &item->velocity);
            Item_Stop(item);
        }
        item->step++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    if (state->timers[0] == 0) {
        item->sprite.alpha -= 0.05f;
        if (item->sprite.alpha < 0.0f) {
            Item_Finish(item);
            return;
        }
    }
    Item_EaseScale(item, 3.0f);
    switch (item->mode) {
    case ITEM_REACT_BLOCKED:
        item->rotation.x = BuildOrientationFromYaw(item->rotation.x - 0.17453289f);
        break;
    case ITEM_REACT_ITEM_HIT:
        item->rotation.x = BuildOrientationFromYaw(item->rotation.x - 0.17453289f);
        break;
    case ITEM_REACT_WALL:
        item->rotation.x = BuildOrientationFromYaw(item->rotation.x - 0.17453289f);
        break;
    case ITEM_REACT_FELL:
        item->rotation.x = BuildOrientationFromYaw(0.052359864f + item->rotation.x);
        break;
    }
    if (state->target == 0) {
        if (item->mode != ITEM_REACT_TIMEOUT) {
            item->velocity.y += -0.1f;
        }
        if (ItemObject_GetGroundTypeAt(item->position, &height, 0)) {
            item->position.y += height - state->u14.height;
            state->u14.height = height;
        }
    } else {
        state->vel.y += -0.1f;
        Vec3_Add_DestFirst(&state->anchor, &state->anchor, &state->vel);
        Mtx44_GetTranslation_RowMajor(&root, state->target->GetKartRootMtx());
        Vec3_Add_DestFirst(&item->position, &root, &state->anchor);
    }
}

static inline float OnchiSpeaker_Blend(float a, float b, float t) {
    return a * t + b * (1.0f - t);
}

void OnchiSpeaker_HauntHitKart(ItemObject *item, ItemWorkCommon *state) {
    float m[4][4];
    Vec root;
    Vec kart;
    DrawEffect *smoke;
    ItemEffectBus *input;
    float yaw;

    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(item);
    case ITEM_STEP_RUN: {
        switch (item->subStep) {
        case ITEM_STEP_SETUP:
            Item_StartSpriteAnim(item, 2);
            Item_StopNoShadow(item);
            state->u14.t = 0.0f;
            state->u18.angle = 0.0f;
            state->timers[0] = 1800;
            state->timers[1] = 10;
            state->timers[2] = 0;
            state->effect = DrawEffect_SpawnDirect(DrawEffect_Cb_OnchiSoundWave_Tick);
            if (state->effect) {
                state->effect->work.driver = state->target;
                state->effect->work.target = item;
            }
            item->subStep++;
            break;
        case ITEM_STEP_RUN:
            break;
        }
        if (Kart_IsFirstPersonViewer(state->target)) {
            item->sprite.animated = 0;
        } else {
            item->sprite.animated = 1;
        }
        if (state->timers[0] == 0) {
            item->sprite.alpha -= 0.05f;
            if (item->sprite.alpha < 0.0f) {
                item->sprite.animated = 0;
                DrawEffect_FreeAndClear(&state->effect);
                Item_SetState(item, ITEM_STATE_DONE);
                break;
            }
        } else if (state->timers[2] == 0) {
            smoke = DrawEffect_SpawnDirect(DrawEffect_Cb_KlaxonNote_Tick);
            if (smoke) {
                JointByName_GetWorldPosition(&smoke->pos, &item->sprite, "item_speaker2_joint");
                smoke->work.driver = state->target;
            }
            state->timers[2] = 10;
        }
        Item_EaseScale(item, 1.5f * state->target->GetItemSizeFactor());
        state->u14.t += 0.05f;
        if (1.0f < state->u14.t) {
            state->u14.t = 1.0f;
        }
        state->u18.angle = BuildOrientationFromYaw(0.034906577f + state->u18.angle);
        Mtx_TransposeToMtx44(m, state->target->GetKartRootMtx());
        Mtx44_GetTranslation_ColMajor(&root, m);
        Vec local = { 0.0f, 20.0f, 15.0f };
        Vec2_RotateY(&local, &local, 1.0471973f * (float)sin(state->u18.angle));
        Mtx44_TransformVec3(&local, m, local);
        yaw = Vec3_HorizontalYawTo(&item->position, &root);
        Vec3_Lerp(&item->position, local, item->position, state->u14.t);
        item->rotation.x = BuildOrientationFromYaw(OnchiSpeaker_Blend(0.0f, item->rotation.x, state->u14.t));
        item->rotation.y =
            BuildOrientationFromYaw(yaw * state->u14.t + item->rotation.y * (1.0f - state->u14.t));
        if (state->timers[1] == 0) {
            input = state->target->itemBus;
            if ((input->mask & ITEMFX_ONCHI_HIT) == 0) {
                state->timers[0] = 0;
            }
            if (input->mask & ITEMFX_ITEM_STRUCK) {
                DrawEffect_FreeAndClear(&state->effect);
                Item_SetStep(item, 2);
            }
        }
        break;
    }
    case 2: {
        Vec kart;
        Mtx44_GetTranslation_RowMajor(&kart, state->target->GetKartRootMtx());
        switch (item->subStep) {
        case ITEM_STEP_SETUP:
            Item_StartSpriteAnim(item, 0);
            Vec3_Subtract_DestFirst(&state->anchor, &item->position, &kart);
            Vec3_Set(&state->vel, 0.0f, 2.0f, 0.0f);
            item->subStep++;
            break;
        case ITEM_STEP_RUN:
            break;
        }
        item->sprite.alpha -= 0.05f;
        if (item->sprite.alpha < 0.0f) {
            Item_Finish(item);
            break;
        }
        item->rotation.x = BuildOrientationFromYaw(item->rotation.x - 0.17453289f);
        Item_EaseScale(item, 1.5f * state->target->GetItemSizeFactor());
        state->vel.y += -0.1f;
        Vec3_Add_DestFirst(&state->anchor, &state->anchor, &state->vel);
        Vec3_Add_DestFirst(&item->position, &kart, &state->anchor);
        break;
    }
    }
}

static void OnchiSpeaker_TetherToKart(ItemObject *item, ItemWorkCommon *state) {
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_StopNoShadow(item);
        Item_StartSpriteAnim(item, 0);
        state->u14.height = 0.0f;
        state->u18.lift = item->scale;
        item->step++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(state->u18.lift, 0.087266445f, 0.087266445f, item, &state->u14.height)) {
        Item_Finish(item);
    }
}

/* DrawEffectItemFx.h declares these two, but it gives
 * DrawEffect_OnchiSoundWave_FollowItem the pointer form, against this
 * unit's by-value view further down. */
static void OnchiSpeaker_OrbitBack(ItemObject *item, ItemWorkCommon *state) {
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_StopNoShadow(item);
        Item_StartSpriteAnim(item, 0);
        Vec3_Subtract_DestFirst(&state->anchor, &item->position, &item->hitBy->position);
        state->timers[0] = 30;
        item->step++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    Item_EaseScale(item, 3.0f);
    if (Item_OrbitAnchorKart(item, &state->anchor, state->timers[0], 0.26179934f, 0.26179934f)) {
        Item_Finish(item);
    }
}
