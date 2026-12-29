/* 0x800EE120..0x800EF2DC: the tone-deaf speaker item (ITEM_ONCHI_SPEAKER,
 * it_j_02_onchi_speaker.dat). */
#include "game/DrawEffectCallbacks.h"
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/ItemTimer.h"
#include "game/ItemReactInline.h"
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

/* Defined below. */
static void OnchiSpeaker_OrbitBack(ItemObject *item, ItemWorkCommon *state);
static void OnchiSpeaker_TetherToKart(ItemObject *item, ItemWorkCommon *state);
void Item_OnchiSpeaker_HauntHitKart(ItemObject *item, ItemWorkCommon *state);
void Item_OnchiSpeaker_StickAndFade(ItemObject *item, ItemWorkCommon *state);
void Item_OnchiSpeaker_HeldThrown(ItemObject *item, ItemWorkCommon *state);

/* The speaker's states: held, then thrown and homing; on the kart it hits
 * it stays and blares (Item_OnchiSpeaker_HauntHitKart), pushed it circles the
 * pusher, and else it fades (Item_OnchiSpeaker_StickAndFade). */
void Item_Tick_OnchiSpeaker(ItemObject *item) {
    ItemWorkCommon *state = &item->common;
    switch (item->state) {
    case ITEM_STATE_SPAWN:
        item->sprite.Init(ITEMMODEL_IT_J_02_ONCHI_SPEAKER);
        item->sprite.flags = SPRITE_OWN_ANIM;
        Item_StartActiveWithPriority(item, 3);
    case ITEM_STATE_ACTIVE:
        Item_OnchiSpeaker_HeldThrown(item, state);
        break;
    case ITEM_STATE_REACT:
        switch (item->mode) {
        case ITEM_REACT_HIT_KART:
            Item_OnchiSpeaker_HauntHitKart(item, state);
            break;
        case ITEM_REACT_BLOCKED:
            Item_OnchiSpeaker_StickAndFade(item, state);
            break;
        case ITEM_REACT_TETHER:
            OnchiSpeaker_TetherToKart(item, state);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_OnchiSpeaker_StickAndFade(item, state);
            break;
        case ITEM_REACT_PUSHED:
            OnchiSpeaker_OrbitBack(item, state);
            break;
        case ITEM_REACT_WALL:
            Item_OnchiSpeaker_StickAndFade(item, state);
            break;
        case ITEM_REACT_FELL:
            Item_OnchiSpeaker_StickAndFade(item, state);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_OnchiSpeaker_StickAndFade(item, state);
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
        state->effect->OnchiSoundWave_FollowItem(item->position, item->scale, item->sprite.alpha);
    } else {
        state->effect->OnchiSoundWave_FollowItem(item->position, item->scale, 0.0f);
    }
    ItemObject_TickTimers(state->timers);
}

/* Held/launch/homing state for the Onchi Speaker item. */
static void PlayImpactSound(ItemObject *item) {
    SoundMgr_PlaySE_Positional(SE_ITEM_HIT, item->position, 0);
}

static void BounceSpeaker(ItemObject *item, Vec *wall) {
    Item_BounceOffWall(0.2f, 2.0f, item, *wall, SE_ITEM_HIT, HITFX_MEDIUM);
}

/* In the hand until thrown or dropped, then flies at its target, bouncing
 * off walls, and turns into the reaction its collision gives. */
void Item_OnchiSpeaker_HeldThrown(ItemObject *item, ItemWorkCommon *state) {
    Vec wall;
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(item);
    case ITEM_STEP_HELD:
        switch (item->subStep) {
        case ITEM_STEP_SETUP:
            item->sprite.SetMatrixSourceEnabled(1);
            Item_StartSpriteAnim(item, 0);
            Item_BeginFadeIn(item);
            item->subStep++;
        case ITEM_STEP_RUN:
            Item_BuildLocalTransformFromHandJoint(3.0f, DEG_TO_RAD(165.0f), 1.2f, item, 1);
            Item_HideInFirstPerson(item, state->driver);
            switch (state->launch) {
            case ITEM_LAUNCH_RELEASE:
                Item_Throw(item, &state->launch, 5.0f, 0.0f, &state->anchor);
                break;
            case ITEM_LAUNCH_DISCARD:
                Item_Discard(item, &state->launch);
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&state->anchor, KartDriver_GetJointByIdx(state->driver, KARTJOINT_HAND));
                break;
            }
            break;
        }
        break;
    case ITEM_STEP_THROWN:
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
        item->HomingScanAndSteer(&item->rotation.y, 0);
        item->AccelClampVelocity(g_ccClass == CCCLASS_50 ? 17.0f : 22.0f,
                                g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
        item->EaseScale(3.0f);
        switch (item->CheckCollision()) {
        case ITEMCOLL_HIT: {
            short hit = ItemAlias_HitRemapLookup(item->kind);
            RaceVoice_OnItemHitKart(state->driver, ItemTracker_GetTargetKart(item), hit, 0);
            state->target = ItemTracker_GetTargetKart(item);
            item->DispatchHit(0, 0, 0);
            Item_HitOffAndReact(item, ITEM_REACT_HIT_KART);
            return;
        }
        case ITEMCOLL_BLOCKED:
            RaceVoice_OnItemBlocked(state->driver, ItemTracker_GetTargetKart(item));
            Item_HitOffKeepTarget(item, &state->target);
            Item_PopUp(item, 0.1f);
            Item_React(item, ITEM_REACT_BLOCKED);
            return;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(state->driver, ItemTracker_GetTargetKart(item));
            state->counter = 0;
            Item_ComputeYawRelativeApproach(&item->velocity, ItemTracker_GetTargetKart(item), item->position,
                                            item->velocity);
            Item_FlyFreeFor(item, &state->timers[1], 5);
            break;
        case ITEMCOLL_HELD:
            Item_ReportHitKeepTarget(item, &state->driver, &state->target);
            Item_React(item, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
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
        if (item->CheckWallCollision(&wall, 0)) {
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

/* Blocked, hit by an item, against a wall, off the course or out of time:
 * fades after 10 frames (at once on a time-out), riding along with the kart
 * that blocked it, tumbling (forwards on a fall, backwards otherwise). */
void Item_OnchiSpeaker_StickAndFade(ItemObject *item, ItemWorkCommon *state) {
    Vec initialRoot;
    Vec root;
    float height;
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_StartSpriteAnim(item, 0);
        ItemObject_GetGroundTypeAt(item->position, &state->u14.height, 0);
        Item_SetFadeDelay(item, &state->timers[0]);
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
        if (Item_FadeStep(item, 0.05f)) {
            Item_Finish(item);
            return;
        }
    }
    item->EaseScale(3.0f);
    switch (item->mode) {
    case ITEM_REACT_BLOCKED:
        item->rotation.x = Angle_Wrap(item->rotation.x - DEG_TO_RAD(10.0f));
        break;
    case ITEM_REACT_ITEM_HIT:
        item->rotation.x = Angle_Wrap(item->rotation.x - DEG_TO_RAD(10.0f));
        break;
    case ITEM_REACT_WALL:
        item->rotation.x = Angle_Wrap(item->rotation.x - DEG_TO_RAD(10.0f));
        break;
    case ITEM_REACT_FELL:
        item->rotation.x = Angle_Wrap(DEG_TO_RAD(3.0f) + item->rotation.x);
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

static float OnchiSpeaker_Blend(float a, float b, float t) {
    return a * t + b * (1.0f - t);
}

/* On the kart it hit: moves to (0, 20, 15) in kart space, swaying 60
 * degrees each way, with its sound waves (Effect_OnchiSoundWave_Update)
 * and a note every 10 frames, for up to 1800 frames or until
 * ITEMFX_ONCHI_HIT ends; an item striking the kart knocks it off. */
void Item_OnchiSpeaker_HauntHitKart(ItemObject *item, ItemWorkCommon *state) {
    float m[4][4];
    Vec root;
    Vec kart;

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
            state->effect = DrawEffect_SpawnDirect(Effect_OnchiSoundWave_Update);
            if (state->effect) {
                state->effect->work.driver = state->target;
                state->effect->work.target = item;
            }
            item->subStep++;
            break;
        case ITEM_STEP_RUN:
            break;
        }
        Item_HideInFirstPerson(item, state->target);
        if (state->timers[0] == 0) {
            if (Item_FadeStep(item, 0.05f)) {
                item->sprite.animated = 0;
                DrawEffect_FreeAndClear(&state->effect);
                Item_SetState(item, ITEM_STATE_DONE);
                break;
            }
        } else if (state->timers[2] == 0) {
            DrawEffect *smoke = DrawEffect_SpawnDirect(Effect_KlaxonNote_Update);
            if (smoke) {
                JointByName_GetWorldPosition(&smoke->pos, &item->sprite, "item_speaker2_joint");
                smoke->work.driver = state->target;
            }
            state->timers[2] = 10;
        }
        item->EaseScale(1.5f * state->target->GetItemSizeFactor());
        state->u14.t += 0.05f;
        if (1.0f < state->u14.t) {
            state->u14.t = 1.0f;
        }
        state->u18.angle = Angle_Wrap(DEG_TO_RAD(2.0f) + state->u18.angle);
        Mtx_TransposeToMtx44(m, state->target->GetKartRootMtx());
        Mtx44_GetTranslation_ColMajor(&root, m);
        Vec local = { 0.0f, 20.0f, 15.0f };
        Vec2_RotateY(&local, &local, DEG_TO_RAD(60.0f) * sinf(state->u18.angle));
        Mtx44_TransformVec3(&local, m, local);
        float yaw = Vec3_HorizontalYawTo(&item->position, &root);
        Vec3_Lerp(&item->position, local, item->position, state->u14.t);
        item->rotation.x = Angle_Wrap(OnchiSpeaker_Blend(0.0f, item->rotation.x, state->u14.t));
        item->rotation.y =
            Angle_Wrap(OnchiSpeaker_Blend(yaw, item->rotation.y, state->u14.t));
        if (state->timers[1] == 0) {
            ItemEffectBus *input = state->target->itemBus;
            if (!input->HasFlag(ITEMFX_ONCHI_HIT)) {
                state->timers[0] = 0;
            }
            if (input->HasFlag(ITEMFX_ITEM_STRUCK)) {
                DrawEffect_FreeAndClear(&state->effect);
                Item_SetStep(item, ITEM_CLING_KNOCKED_OFF);
            }
        }
        break;
    }
    case ITEM_CLING_KNOCKED_OFF: {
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
        if (Item_FadeStep(item, 0.05f)) {
            Item_Finish(item);
            break;
        }
        item->rotation.x = Angle_Wrap(item->rotation.x - DEG_TO_RAD(10.0f));
        item->EaseScale(1.5f * state->target->GetItemSizeFactor());
        state->vel.y += -0.1f;
        Vec3_Add_DestFirst(&state->anchor, &state->anchor, &state->vel);
        Vec3_Add_DestFirst(&item->position, &kart, &state->anchor);
        break;
    }
    }
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void OnchiSpeaker_TetherToKart(ItemObject *item, ItemWorkCommon *state) {
    Item_ReturnToOwnerStopAnim(item, &state->u14.height, &state->u18.lift, 0, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* DrawEffectItemFx.h declares these two, but it gives
 * DrawEffect::OnchiSoundWave_FollowItem the pointer form, against this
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
    item->EaseScale(3.0f);
    if (item->OrbitAnchorKart(&state->anchor, state->timers[0], DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f))) {
        Item_Finish(item);
    }
}
