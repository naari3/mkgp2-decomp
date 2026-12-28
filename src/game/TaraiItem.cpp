#include "game/ItemTimer.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemMotionInline.h"
#include "game/GameIds.h"
#include "game/types/DrawEffect.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/clGame.h"

#include "game/DrawEffectSpawn.h"
#include "game/ItemAlias.h"
#include "game/KartItem.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/types/math_fns.h"
#include "game/DrawEffectItemFx.h"
#include "game/ItemTicks.h"

/* 0x800EBC00..0x800ED010: the tarai and the gold tarai (ITEM_TARAI,
 * it_b_03_tarai.dat; ITEM_GOLD_TARAI, it_b_05_gold_tarai.dat), wash basins. Held until used,
 * then thrown (variant != 0: put straight on the road) and homing for 300
 * frames (Item_Tarai_TickActive). The first kart within 30 units and 45
 * degrees of its heading gets it on the head (Item_Tarai_DropOnKart): it
 * rises above the kart, spinning, and drops on it once (three times for
 * the gold one), then slides off and fades; a kart that catches it pulls
 * it in. An item, a wall, a fall or the end of its time make it fall and
 * fade; pushed, it circles the pusher. */
static const Vec sBindOffset = { 0.0f, 0.0f, -0.8f };
static const Vec sBindRotation = { 1.9198618f, 0.0f, 0.0f };

/* Defined below. */
static void TaraiItem_OrbitBack(ItemObject *item, ItemWorkCommon *state);
void Item_Tarai_DropOnKart(ItemObject *item, ItemWorkCommon *state);
void Item_Tarai_TickActive(ItemObject *item, ItemWorkCommon *state);

/* The tub's end: it falls and tips over (unless it timed out, then it
 * stays put), following the ground's height, its scale easing to 3,
 * and after 10 frames fades out. */
static void TaraiItem_FallAndFade(ItemObject *item, ItemWorkCommon *state)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        {
            ItemObject_GetGroundTypeAt(item->position, &state->u14.groundY, 0);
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
        if (Item_FadeStep(item, 0.05f)) {
            Item_Finish(item);
            return;
        }
    }
    if (item->mode != ITEM_REACT_TIMEOUT) item->velocity.y += -0.1f;
    {
        float height;
        Vec pos = item->position;
        if (ItemObject_GetGroundTypeAt(pos, &height, 0)) {
            item->position.y += height - state->u14.groundY;
            state->u14.groundY = height;
        }
    }
    if (item->mode != ITEM_REACT_TIMEOUT) item->rotation.x = Angle_Wrap(0.052359864f + item->rotation.x);
    Item_EaseScale(item, 3.0f);
}

/* The tub's (and gold tub's) frame: TickActive while it is active; on a
 * kart it drops onto it, pushed it orbits back, anything else makes it
 * fall and fade. */
void Item_Tick_Tarai(ItemObject *item)
{
    ItemWorkCommon *state = &item->common;
    switch (item->state) {
    case ITEM_STATE_SPAWN:
        if (item->kind == ITEM_TARAI) item->sprite.Init(ITEMMODEL_IT_B_03_TARAI);
        else item->sprite.Init(ITEMMODEL_IT_B_05_GOLD_TARAI);
        Item_StartActiveWithPriority(item, 3);
    case ITEM_STATE_ACTIVE:
        Item_Tarai_TickActive(item, state);
        break;
    case ITEM_STATE_REACT:
        switch (item->mode) {
        case ITEM_REACT_HIT_KART:
            Item_Tarai_DropOnKart(item, state);
            break;
        case ITEM_REACT_ITEM_HIT:
            TaraiItem_FallAndFade(item, state);
            break;
        case ITEM_REACT_PUSHED:
            TaraiItem_OrbitBack(item, state);
            break;
        case ITEM_REACT_WALL:
            TaraiItem_FallAndFade(item, state);
            break;
        case ITEM_REACT_FELL:
            TaraiItem_FallAndFade(item, state);
            break;
        case ITEM_REACT_TIMEOUT:
            TaraiItem_FallAndFade(item, state);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(item);
        return;
    }
    Item_Move(item);
    {
        item->sprite.SetTransform(item->position, item->rotation, item->scale);
    }
    ItemObject_TickTimers(state->timers);
}

/* Held at the hand until used (with variant set it skips the hand and
 * starts running); thrown, it homes in on karts for 300 frames
 * (17 at 50cc, else 22) and reacts to a kart hit, an item, a push, a wall,
 * falling off the course or the time-out. */
void Item_Tarai_TickActive(ItemObject *item, ItemWorkCommon *state)
{
    Vec bind;
    Vec wall;
    switch (item->step) {
    case ITEM_STEP_SETUP:
        if (item->variant != 0) {
            float speed = g_ccClass == CCCLASS_50 ? 17.0f : 22.0f;
            Item_BendVelocityByGroundProbe(&item->velocity, item->position, item->rotation.y,
                speed, 0.0f);
            {
                KartDriver_TransformWorldToLocalY0(&item->position, item->position, state->driver);
            }
            item->scale = 3.0f;
            item->sprite.alpha = 1.0f;
            item->sprite.animated = 1;
            Item_SetStep(item, ITEM_STEP_THROWN);
            break;
        }
        Item_NextStep(item);
    case ITEM_STEP_HELD:
        switch (item->subStep) {
        case ITEM_STEP_SETUP:
            Item_ShowFadingIn(item);
            item->subStep++;
        case ITEM_STEP_RUN: {
            if (Kart_IsFirstPersonViewer(state->driver)) item->sprite.animated = 0;
            else item->sprite.animated = 1;
            Vec bind = sBindOffset;
            bind.x = 1.8f + state->driver->GetVfxBindHeightOffset();
            {
                Item_HoldInHandEuler(item, bind, sBindRotation, 1, 3.0f);
            }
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
        }
        break;
    case ITEM_STEP_THROWN: {
        switch (item->subStep) {
        case ITEM_STEP_SETUP:
            item->hitState = ITEMHIT_ACTIVE;
            item->sprite.castShadow = 1;
            {
                ItemObject_GetGroundTypeAt(item->position, &state->u14.groundY, 0);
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
        item->rotation.y = Angle_Wrap(0.34906578f + item->rotation.y);
        state->u18.lift = Angle_Wrap(0.5235987f + state->u18.lift);
        item->rotation.x = 0.26179934f * sinf(state->u18.lift);
        Item_EaseScale(item, 3.0f);
        {
            state->target = FindNearestDriverWithinConeAndRadius(item->position, state->driver, 0,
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
        Vec wall;
        if (Item_CheckWallCollision(item, &wall, 0)) {
            item->hitState = ITEMHIT_OFF;
            Item_BounceOffWall(0.2f, 2.0f, item, wall, 0x86, 2);
            item->rotation.x = Angle_Wrap(0.17453289f + item->rotation.x);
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
}

/* The steps of the washtub on the kart it hit after ITEM_STEP_RUN, and the
 * sub steps of that one (0 is ITEM_STEP_SETUP in both). */
enum TaraiStep {
    TARAI_RETREAT = 2, /* falls off the kart and fades */
    TARAI_TETHER = 3   /* ITEMCOLL_HELD: shrinks into the kart's teresa joint (KARTJOINT_TERESA) */
};
enum TaraiDropSubStep {
    TARAI_WOBBLE = 1, /* 20 frames over the head */
    TARAI_DROP = 2    /* falls onto it */
};

/* Enter the retreat phase with the requested number of remaining drops. */
static void TaraiItem_BeginRetreat(ItemObject *item, ItemWorkCommon *state, unsigned char count)
{
    Item_SetStep(item, TARAI_RETREAT);
    state->u00.count = count;
}

/* On the kart it hit: wobbles over the driver's head for 20 frames and
 * drops on it; at the bottom the hit is applied (voice, sound 0x85, the
 * ring effect on a hit). The tarai drops once, the gold tarai three times,
 * unless one misses (ITEMCOLL_NO_HIT); then it falls off the kart and
 * fades. ITEMCOLL_HELD shrinks it into the kart instead. */
void Item_Tarai_DropOnKart(ItemObject *item, ItemWorkCommon *state)
{
    Vec root, joint;
    Mtx44_GetTranslation_RowMajor(&root, state->target->GetKartRootMtx());
    if (Kart_IsFirstPersonViewer(state->target)) item->sprite.animated = 0;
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
        case TARAI_WOBBLE:
            item->rotation.y = Angle_Wrap(0.34906578063964844f + item->rotation.y);
            state->wobble = Angle_Wrap(0.5235986709594727f + state->wobble);
            item->rotation.x = 0.26179933547973633f * sinf(state->wobble);
            if (state->timers[0] == 0) item->subStep++;
            break;
        case TARAI_DROP:
            item->rotation.x = AngleStepTowards_Shortest(item->rotation.x, 0.0f, 0.08726644515991211f);
            state->u1C.gravity += -0.10000000149011612f;
            break;
        }
        {
            state->u18.lift += state->u1C.gravity;
            if (state->u18.lift <= 0.0f) state->u18.lift = 0.0f;
        }
        {
            /* How far above the head joint it rides, by character. */
            float heights[11] = {
                2.5f, 3.0f, 1.5f, 2.0f, 0.5f, 2.0f, 1.0f, 2.0f, 3.0f, 3.0f, 1.0f
            };
            Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(state->target, KARTJOINT_HEAD));
            joint.y += state->u18.lift + heights[state->target->GetCharaIndex()];
        }
        state->u14.groundY += 0.20000000298023224f;
        if (1.0f < state->u14.groundY) state->u14.groundY = 1.0f;
        {
            Vec b = item->position;
            Vec a = joint;
            Vec3_Lerp(&item->position, a, b, state->u14.groundY);
        }
        if (state->u18.lift <= 0.0f) {
            int effect = state->target->GetItemCollision();
            KartItem_ApplyEffectToTarget(item, state->target, effect);
            switch (effect) {
            case ITEMCOLL_HIT:
                RaceVoice_OnItemHitKart(state->driver, state->target, ItemAlias_HitRemapLookup(item->kind), 0);
                ItemHit_Dispatch(item, 0, &item->position, state->target);
                {
                    SoundMgr_PlaySE_Positional(0x85, item->position, 0);
                }
                {
                    DrawEffect *fx = DrawEffect_SpawnDirect(Effect_BombRing_Update);
                    if (fx != 0) {
                        Vec3_Copy(&fx->pos, &item->position);
                        fx->scale = item->scale;
                        fx->work.driver = state->target;
                    }
                }
                break;
            case ITEMCOLL_BLOCKED:
                RaceVoice_OnItemBlocked(state->driver, state->target);
            case ITEMCOLL_DEFLECTED:
                if (effect == ITEMCOLL_DEFLECTED) RaceVoice_OnItemDeflected(state->driver, state->target);
                {
                    SoundMgr_PlaySE_Positional(0x85, item->position, 0);
                }
                break;
            case ITEMCOLL_HELD:
                RaceVoice_OnItemHeld(state->driver, state->target);
                Item_SetStep(item, TARAI_TETHER);
                return;
            case ITEMCOLL_NO_HIT:
                TaraiItem_BeginRetreat(item, state, 1);
                state->u14.groundY = state->u1C.gravity;
                Vec3_Subtract_DestFirst(&state->anchor, &item->position, &root);
                return;
            }
            if (state->u00.count != 0) state->u00.count--;
            if (state->u00.count != 0) item->subStep = 0;
            else {
                TaraiItem_BeginRetreat(item, state, 0);
                Vec3_Subtract_DestFirst(&state->anchor, &item->position, &root);
                return;
            }
        }
        Item_EaseScale(item, 3.0f * state->target->GetItemSizeFactor());
        break;
    case TARAI_RETREAT:
        switch (item->subStep) {
        case ITEM_STEP_SETUP:
            if (state->u00.count == 0) state->u14.groundY = 2.0f;
            item->rotation.x = Angle_Wrap(0.17453289031982422f + item->rotation.x);
            state->timers[0] = 10;
            item->subStep++;
        case ITEM_STEP_RUN:
        default:
            break;
        }
        if (state->timers[0] == 0) {
            if (Item_FadeStep(item, 0.05000000074505806f)) {
                Item_Finish(item);
                return;
            }
        }
        state->u14.groundY += -0.10000000149011612f;
        state->anchor.y += state->u14.groundY;
        Vec3_Add_DestFirst(&item->position, &root, &state->anchor);
        item->rotation.x = Angle_Wrap(0.05235986411571503f + item->rotation.x);
        Item_EaseScale(item, 3.0f * state->target->GetItemSizeFactor());
        break;
    case TARAI_TETHER:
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

static void TaraiItem_OrbitBack(ItemObject *item, ItemWorkCommon *state)
{
    Item_OrbitHitter(item, &state->anchor, &state->timers[0], 3.0f, 0.26179934f, 0.26179934f);
}
