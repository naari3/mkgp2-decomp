#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemMotionInline.h"
#include "game/GameIds.h"
#include "game/types/DrawEffect.h"
#include "game/SpriteSlot.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/clGame.h"

#include "game/DrawEffectSpawn.h"
#include "game/ItemAlias.h"
#include "game/KartItem.h"
#include "game/byvalue/Item_BounceOffWall.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/types/math_fns.h"
#include "game/DrawEffectItemFx.h"
#include "game/BananaTriple.h"
#ifdef __MWERKS__
#else /* this unit passes the two vectors as addresses of its own copies (ItemCharacterRender.c) */
#define Item_RenderCharacterScaledFromJoint12 Item_RenderCharacterScaledFromJoint12_ByAddress
#endif

/* Enter the retreat phase with the requested number of remaining tethers. */
static inline void MukadeItem_BeginRetreat(ItemObject *item, ItemWorkCommon *state, unsigned char count)
{
    Item_SetStep(item, 2);
    state->u00.count = count;
}

static void MukadeItem_OrbitBack(ItemObject *item, ItemWorkCommon *state)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(item, &state->anchor, &state->timers[0], 30);
        item->step++;
    case ITEM_STEP_RUN:
    default:
        break;
    }
    Item_DecayVelocityScalar(item, 3.0f);
    if (Item_OrbitAnchorKart(item, &state->anchor, state->timers[0], 0.26179934f, 0.26179934f)) {
        Item_Finish(item);
    }
}

void MukadeItem_Tick_HeldAndHoming_3839(ItemObject *item, ItemWorkCommon *state)
{
    struct Heights { float values[11]; } heights;
    Vec root, joint;
    Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(state->target));
    if (FinalLapCoinJump_CheckActiveForObject(state->target)) item->sprite.animated = 0;
    else item->sprite.animated = 1;
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_Stop(item);
        if (item->kind == ITEM_TARAI) state->u00.count = 1;
        else state->u00.count = 3;
        Item_NextStep(item);
    case ITEM_STEP_RUN:
        switch (item->subStep) {
        case ITEM_STEP_SETUP:
            state->timers[0] = 20;
            state->u14.groundY = 0.0f;
            state->u18.lift = 11.0f;
            state->u1C.gravity = 0.0f;
            state->wobble = 0.0f;
            item->subStep++;
        case ITEM_STEP_RUN:
            item->rotation.y = BuildOrientationFromYaw(0.34906578063964844f + item->rotation.y);
            state->wobble = BuildOrientationFromYaw(0.5235986709594727f + state->wobble);
            item->rotation.x = 0.26179933547973633f * (float)sin(state->wobble);
            if (state->timers[0] == 0) item->subStep++;
            break;
        case 2:
            item->rotation.x = AngleStepTowards_Shortest(item->rotation.x, 0.0f, 0.08726644515991211f);
            state->u1C.gravity += -0.10000000149011612f;
            break;
        }
        {
            state->u18.lift += state->u1C.gravity;
            if (state->u18.lift <= 0.0f) state->u18.lift = 0.0f;
        }
        heights = *(const struct Heights *)g_mukadeHeadHeights;
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(state->target, 15));
        joint.y += state->u18.lift + heights.values[KartCharacterParam_GetIdentityIndex(state->target)];
        state->u14.groundY += 0.20000000298023224f;
        if (1.0f < state->u14.groundY) state->u14.groundY = 1.0f;
        {
            Vec a, b = item->position;
            a = joint;
            Vec3_Lerp(&item->position, &a, &b, state->u14.groundY);
        }
        if (state->u18.lift <= 0.0f) {
            int effect = KartItem_QueryEffectStateFromIse(state->target);
            KartItem_ApplyEffectToTarget(item, state->target, effect);
            switch (effect) {
            case 1:
                RaceVoice_OnItemHitKart(state->driver, state->target, (short)ItemAlias_HitRemapLookup(item->kind), 0);
                ItemHit_Dispatch(item, 0, &item->position, state->target);
                {
                    Vec pos = item->position;
                    SoundMgr_PlaySE_Positional(0x85, pos, 0);
                }
                {
                    DrawEffect *fx = DrawEffect_SpawnDirect(Effect_KartJoint15_Res7B_Update);
                    if (fx != 0) {
                        Vec3_Copy(&fx->pos, &item->position);
                        fx->scale = item->scale;
                        fx->driver = state->target;
                    }
                }
                break;
            case 2:
                RaceVoice_OnItemBlocked(state->driver, state->target);
            case 3:
                if (effect == 3) RaceVoice_OnItemDeflected(state->driver, state->target);
                {
                    Vec pos = item->position;
                    SoundMgr_PlaySE_Positional(0x85, pos, 0);
                }
                break;
            case 4:
                RaceVoice_OnItemHeld(state->driver, state->target);
                Item_SetStep(item, 3);
                return;
            case 5:
                MukadeItem_BeginRetreat(item, state, 1);
                state->u14.groundY = state->u1C.gravity;
                Vec3_Subtract_DestFirst(&state->anchor, &item->position, &root);
                return;
            }
            if (state->u00.count != 0) state->u00.count--;
            if (state->u00.count != 0) item->subStep = 0;
            else {
                MukadeItem_BeginRetreat(item, state, 0);
                Vec3_Subtract_DestFirst(&state->anchor, &item->position, &root);
                return;
            }
        }
        Item_DecayVelocityScalar(item, 3.0f * KartFxParam_GetConst1p5(state->target));
        break;
    case 2:
        switch (item->subStep) {
        case ITEM_STEP_SETUP:
            if (state->u00.count == 0) state->u14.groundY = 2.0f;
            item->rotation.x = BuildOrientationFromYaw(0.17453289031982422f + item->rotation.x);
            state->timers[0] = 10;
            item->subStep++;
        case ITEM_STEP_RUN:
        default:
            break;
        }
        if (state->timers[0] == 0) {
            item->sprite.alpha -= 0.05000000074505806f;
            if (item->sprite.alpha < 0.0f) {
                Item_Finish(item);
                return;
            }
        }
        state->u14.groundY += -0.10000000149011612f;
        state->anchor.y += state->u14.groundY;
        Vec3_Add_DestFirst(&item->position, &root, &state->anchor);
        item->rotation.x = BuildOrientationFromYaw(0.05235986411571503f + item->rotation.x);
        Item_DecayVelocityScalar(item, 3.0f * KartFxParam_GetConst1p5(state->target));
        break;
    case 3:
        switch (item->subStep) {
        case ITEM_STEP_SETUP:
            Item_StopNoShadow(item);
            state->u14.groundY = 0.0f;
            state->u18.lift = item->scale;
            item->subStep++;
        case ITEM_STEP_RUN:
        default:
            break;
        }
        if (Item_AdvanceTetherToJoint13(state->u18.lift, 0.08726644515991211f, 0.08726644515991211f, item, &state->u14.groundY)) {
            Item_Finish(item);
        }
        break;
    }
}

void MukadeItem_TickHeldOrSnake_3839(ItemObject *item, ItemWorkCommon *state)
{
    Vec bind;
    Vec wall;
    switch (item->step) {
    case ITEM_STEP_SETUP:
        if (item->variant != 0) {
            float speed = g_ccClass == CCCLASS_50 ? 17.0f : 22.0f;
            Vec probe = item->position;
            Item_BendVelocityByGroundProbe(&item->velocity, &probe, item->rotation.y,
                speed, 0.0f);
            {
                Vec pos = item->position;
                KartDriver_TransformWorldToLocalY0(&item->position, &pos, state->driver);
            }
            item->scale = 3.0f;
            item->sprite.alpha = 1.0f;
            item->sprite.animated = 1;
            Item_SetStep(item, 2);
            break;
        }
        Item_NextStep(item);
    case ITEM_STEP_RUN:
        switch (item->subStep) {
        case ITEM_STEP_SETUP:
            Item_ShowFadingIn(item);
            item->subStep++;
        case ITEM_STEP_RUN:
            if (FinalLapCoinJump_CheckActiveForObject(state->driver)) item->sprite.animated = 0;
            else item->sprite.animated = 1;
            bind = g_mukadeBindOffset;
            bind.x = 1.8f + KartCharacterParam_GetVfxBindHeightOffset(state->driver);
            {
                Vec offset;
                Vec rotation = g_mukadeBindRotation;
                offset = bind;
                Item_RenderCharacterScaledFromJoint12(item, &offset, &rotation, 1, 3.0f);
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
            item->hitState = ITEMHIT_ACTIVE;
            item->sprite.castShadow = 1;
            {
                Vec pos = item->position;
                ItemObject_GetGroundTypeAt(&pos, &state->u14.groundY, 0);
            }
            state->u14.groundY = item->position.y - state->u14.groundY;
            state->timers[0] = 300;
            state->u18.lift = 0.0f;
            item->subStep++;
            item->mode = 0;
        case ITEM_STEP_RUN:
        default:
            break;
        }
        Item_HomingScanAndSteer(item, 0, 0);
        Item_AccelClampVelocity(item, g_ccClass == CCCLASS_50 ? 17.0f : 22.0f,
            g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
        RaceVoice_OnItemMove(&item->position);
        item->rotation.y = BuildOrientationFromYaw(0.34906578f + item->rotation.y);
        state->u18.lift = BuildOrientationFromYaw(0.5235987f + state->u18.lift);
        item->rotation.x = 0.26179934f * (float)sin(state->u18.lift);
        Item_DecayVelocityScalar(item, 3.0f);
        {
            Vec pos = item->position;
            state->target = FindNearestDriverWithinConeAndRadius(&pos, state->driver, 0,
                Vec3_ToYaw(&item->velocity), 0.785398f, 30.0f);
        }
        if (state->target != 0) {
            item->hitState = ITEMHIT_OFF;
            Item_React(item, ITEM_REACT_HIT_KART);
            break;
        }
        if (item->hitState == ITEMHIT_HIT) {
            item->hitState = ITEMHIT_OFF;
            if (item->hitSource == ITEMHIT_SRC_ITEM) {
                Vec pos = item->position;
                SoundMgr_PlaySE_Positional(0x86, pos, 0);
                Item_KnockUp(item, 0.1f);
                Item_React(item, ITEM_REACT_ITEM_HIT);
            } else {
                Item_React(item, ITEM_REACT_PUSHED);
            }
            break;
        }
        if (Item_CheckWallCollision(item, &wall, 0)) {
            item->hitState = ITEMHIT_OFF;
            Item_BounceOffWall(0.2f, 2.0f, item, wall, 0x86, 2);
            item->rotation.x = BuildOrientationFromYaw(0.17453289f + item->rotation.x);
            Item_React(item, ITEM_REACT_WALL);
            break;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, item, &state->u14.groundY)) {
            item->hitState = ITEMHIT_OFF;
            Item_React(item, ITEM_REACT_FELL);
            break;
        }
        if (state->timers[0] == 0) {
            item->hitState = ITEMHIT_OFF;
            Item_React(item, ITEM_REACT_TIMEOUT);
        }
        break;
    }
}

static inline void MukadeItem_FallAndFade(ItemObject *item, ItemWorkCommon *state)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        {
            Vec pos = item->position;
            ItemObject_GetGroundTypeAt(&pos, &state->u14.groundY, 0);
        }
        if (item->mode != ITEM_REACT_TIMEOUT) state->timers[0] = 10;
        else state->timers[0] = 0;
        if (item->mode == ITEM_REACT_TIMEOUT) item->velocity.y = 0.0f;
        item->step++;
    case ITEM_STEP_RUN:
    default:
        break;
    }
    if (state->timers[0] == 0) {
        item->sprite.alpha -= 0.05f;
        if (item->sprite.alpha < 0.0f) {
            Item_Finish(item);
            return;
        }
    }
    if (item->mode != ITEM_REACT_TIMEOUT) item->velocity.y += (-0.1f);
    {
        float height;
        Vec pos = item->position;
        if (ItemObject_GetGroundTypeAt(&pos, &height, 0)) {
            item->position.y += height - state->u14.groundY;
            state->u14.groundY = height;
        }
    }
    if (item->mode != ITEM_REACT_TIMEOUT) item->rotation.x = BuildOrientationFromYaw(0.052359864f + item->rotation.x);
    Item_DecayVelocityScalar(item, 3.0f);
}

void MukadeItem_Dispatch_3839(ItemObject *item)
{
    ItemWorkCommon *state = &item->common;
    switch (item->state) {
    case ITEM_STATE_SPAWN:
        if (item->kind == ITEM_TARAI) SpriteSlot_InitNonLoop(&item->sprite, 0x3d);
        else SpriteSlot_InitNonLoop(&item->sprite, 0x3e);
        Item_StartActiveWithPriority(item, 3);
    case ITEM_STATE_ACTIVE:
        MukadeItem_TickHeldOrSnake_3839(item, state);
        break;
    case ITEM_STATE_REACT:
        switch (item->mode) {
        case ITEM_REACT_HIT_KART:
            MukadeItem_Tick_HeldAndHoming_3839(item, state);
            break;
        case ITEM_REACT_ITEM_HIT:
            MukadeItem_FallAndFade(item, state);
            break;
        case ITEM_REACT_PUSHED:
            MukadeItem_OrbitBack(item, state);
            break;
        case ITEM_REACT_WALL:
            MukadeItem_FallAndFade(item, state);
            break;
        case ITEM_REACT_FELL:
            MukadeItem_FallAndFade(item, state);
            break;
        case ITEM_REACT_TIMEOUT:
            MukadeItem_FallAndFade(item, state);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(item);
        return;
    }
    Item_Move(item);
    {
        Vec pos;
        Vec rotation = item->rotation;
        pos = item->position;
        SpriteSlot_SetTransform(&item->sprite, &pos, &rotation, item->scale);
    }
    if (state->timers[0]) state->timers[0]--;
    if (state->timers[1]) state->timers[1]--;
    if (state->timers[2]) state->timers[2]--;
    if (state->timers[3]) state->timers[3]--;
}
