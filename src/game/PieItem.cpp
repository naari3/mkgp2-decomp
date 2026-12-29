/* 0x800FA3D8..0x800FBBD4: the cream pie (ITEM_PIE, it_b_02_pie.dat).
 * Held until used, thrown it homes in on karts, falls, and on landing
 * flips face down and slides to a stop; a kart it hits gets it in the face. */
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/types/Matrix44.h"
#include "game/ItemTimer.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/GameIds.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemTracker.h"
#include "game/ItemObjectManager.h"
#include "game/MathLib.h"
#include "game/types/DrawEffect.h"
#include "game/types/ItemObject.h"
#include "game/types/Vec.h"
#include "game/KartItem.h"
#include "game/clGame.h"
#include "game/Item.h"
#include "game/ItemAlias.h"
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectSpawn.h"
#include "game/types/math_fns.h"
#include "game/DrawEffectCallbacks.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemKartHoldInline.h"
#include "game/AngleTurnInline.h"
#include "game/RandAngleInline.h"
struct PieReturnTable { float value[11]; };
extern "C" {
extern const PieReturnTable g_gabyouReturnRadius = { { 3.5f, 4.0f, 2.5f, 3.0f, 3.5f, 3.0f, 3.0f, 3.0f, 4.0f, 4.0f, 2.0f } };

/* The flight / lock-on state machine. Vec value arguments use the native
 * C++ ABI and compiler-owned copies. */

}

/* Defined below. */
static void InitializeParticle(DrawEffect *effect, ItemObject *item, ItemWorkCommon *context, int kind, float angle);
static void PieItem_SpinDown(ItemObject *item, ItemWorkCommon *context);
static void PieItem_OrbitBack(ItemObject *item, ItemWorkCommon *context);
static void PieItem_TetherToKart(ItemObject *item, ItemWorkCommon *context);
extern "C" void Item_Pie_SplatOnFace(ItemObject *item, ItemWorkCommon *context);
extern "C" void Item_Pie_FallRecovery(ItemObject *item, ItemWorkCommon *context);
extern "C" void Item_Pie_FlightAndLockOn(ItemObject *item,ItemWorkCommon *context);

/* The pie's tick: thrown and locking on, then its reaction (in the face of
 * the kart it hit, spin down at a wall, circle back when pushed, else fall
 * and fade). */
extern "C" void Item_Tick_Pie(ItemObject *item) {
    ItemWorkCommon *context = &item->common;
    switch (item->state) {
    case ITEM_STATE_SPAWN:
        item->sprite.Init(ITEMMODEL_IT_B_02_PIE);
        Item_StartActiveWithPriority(item, 2);
    case ITEM_STATE_ACTIVE:
        Item_Pie_FlightAndLockOn(item, context);
        break;
    case ITEM_STATE_REACT:
        switch (item->mode) {
        case ITEM_REACT_HIT_KART: Item_Pie_SplatOnFace(item, context); break;
        case ITEM_REACT_BLOCKED: Item_Pie_FallRecovery(item, context); break;
        case ITEM_REACT_TETHER:
            PieItem_TetherToKart(item, context);
            break;
        case ITEM_REACT_ITEM_HIT: Item_Pie_FallRecovery(item, context); break;
        case ITEM_REACT_PUSHED:
            PieItem_OrbitBack(item, context);
            break;
        case ITEM_REACT_WALL:
            PieItem_SpinDown(item, context);
            break;
        case ITEM_REACT_LANDED: Item_Pie_FallRecovery(item, context); break;
        case ITEM_REACT_FELL: Item_Pie_FallRecovery(item, context); break;
        default: break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(item);
        return;
    }
    Item_Move(item);
    item->sprite.SetTransform(item->position, item->rotation, item->scale);
    ItemObject_TickTimers(context->timers);
}

static void PieItem_React(ItemObject *item, int mode)
{
    Item_React(item, mode);
}

/* The sub steps of a thrown pie (0 is ITEM_STEP_SETUP). */
enum PieThrownSubStep {
    PIE_FLY = 1,  /* 30 frames homing */
    PIE_FALL = 2,
    PIE_FLIP = 3, /* landed: turns face down */
    PIE_SLIDE = 4 /* slides on until it stops (ITEM_REACT_LANDED) */
};

/* Held at the hand until used (with variant set it starts thrown); thrown, it
 * homes in on karts for 30 frames and falls. On the ground it turns face down
 * and slides to a stop. It splashes (SE_PIE_HIT) on a kart, a block, an item
 * hit or a wall, and reacts to each; a reflector shield turns it aside. */
extern "C" void Item_Pie_FlightAndLockOn(ItemObject *item,ItemWorkCommon *context)
{
    Vec hand,wall;
    int alive,hitGround,i;
    float height,angle;
    switch (item->step) {
    case ITEM_STEP_SETUP:
        if (item->variant) {
            Item_BendVelocityByGroundProbe(&item->velocity,item->position,item->rotation.y,10.0f,0.0f);
            KartDriver_TransformWorldToLocalY0(&item->position,item->position,context->driver);
            item->scale = 2.0f;
            item->sprite.alpha = 1.0f;
            item->sprite.animated = 1;
            Item_SetStep(item, ITEM_STEP_THROWN);
            return;
        }
        ++item->step;
        item->subStep = 0;
    case ITEM_STEP_HELD:
        switch (item->subStep) {
        case ITEM_STEP_SETUP:
            item->sprite.SetMatrixSourceEnabled(1);
            context->child = ItemObject_AllocItemSetEffect();
            Item_BeginFadeIn(item);
            ++item->subStep;
        case ITEM_STEP_RUN:
            item->HoldOnItemSetHand(context->child,ITEMHOLD_FADE_IN,0.0f,0.0f,0.9f);
            if (context->driver->IsFirstPersonViewer())
                item->sprite.animated = 0;
            else
                item->sprite.animated = 1;
            switch (context->launch) {
            case ITEM_LAUNCH_RELEASE:
                item->sprite.animated = 1;
                context->launch = 0;
                item->sprite.SetMatrixSourceEnabled(0);
                context->child->FreeToPool();
                context->child = 0;
                Item_InitLaunchFromKart(10.0f, 0.0f, item, 0);
                ++item->step;
                item->subStep = 0;
                break;
            case ITEM_LAUNCH_DISCARD:
                context->launch = 0;
                context->child->FreeToPool();
                context->child = 0;
                Item_Finish(item);
                break;
            }
        }
        return;
    case ITEM_STEP_THROWN:
        switch (item->subStep) {
        case PIE_FLIP:
        case PIE_SLIDE:
            break;
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(item);
            ItemObject_GetGroundTypeAt(item->position,&context->u14.groundY);
            context->u14.groundY = item->position.y - context->u14.groundY;
            context->timers[0] = 30;
            context->timers[1] = 0;
            context->timers[2] = 0;
            ++item->subStep;
        case PIE_FLY:
            item->AccelClampVelocity(g_ccClass == CCCLASS_50 ? 6.0f : 6.0f, g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
            RaceVoice_OnItemMove(&item->position);
            item->HomingScanAndSteer(&item->rotation.y,1);
            if (context->timers[0] == 0) ++item->subStep;
            break;
        case PIE_FALL:
            item->velocity.y += -0.05f;
            item->HomingScanAndSteer(&item->rotation.y,1);
            break;
        }
        item->EaseScale(2.0f);
        switch (item->CheckCollision()) {
        case ITEMCOLL_HIT: {
            RaceVoice_OnItemHitKart(context->driver,ItemTracker_GetTargetKart(item),ItemAlias_HitRemapLookup(item->kind));
            item->DispatchHit(0,0,0);
            context->target = ItemTracker_GetTargetKart(item);
            Item_HitOff(item);
            SoundMgr_PlaySE_Positional(SE_PIE_HIT,item->position);
            for (i = 0; i < 8; ++i) {
                DrawEffect *effect = DrawEffect_SpawnDirect(Effect_HitSplash_Update);
                if (effect) {
                    InitializeParticle(effect, item, context, 0, 0.0f);
                }
            }
            Mtx44_GetTranslation_RowMajor(&hand,KartDriver_GetJointByIdx(context->target,KARTJOINT_HEAD));
            if (Vec3_Distance(&item->position, &hand) < 20.0f) {
                PieItem_React(item, ITEM_REACT_HIT_KART);
                return;
            }
            Item_PopUp(item, 0.2f);
            PieItem_React(item, ITEM_REACT_BLOCKED);
            return;
        }
        case ITEMCOLL_BLOCKED:
            RaceVoice_OnItemBlocked(context->driver,ItemTracker_GetTargetKart(item));
            context->target = ItemTracker_GetTargetKart(item);
            Item_HitOff(item);
            SoundMgr_PlaySE_Positional(SE_PIE_HIT,item->position);
            Item_PopUp(item, 0.2f);
            PieItem_React(item, ITEM_REACT_BLOCKED);
            return;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(context->driver,ItemTracker_GetTargetKart(item));
            context->homing = 0;
            Item_ComputeYawRelativeApproach(&item->velocity,ItemTracker_GetTargetKart(item),item->position,item->velocity);
            Item_FaceVelocityOffTrack(item);
            context->timers[2] = 5;
            break;
        case ITEMCOLL_HELD:
            RaceVoice_OnItemHeld(context->driver,ItemTracker_GetTargetKart(item));
            context->target = ItemTracker_GetTargetKart(item);
            Item_HitOff(item);
            PieItem_React(item, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT: ItemTracker_SetTrackPhase(item,1); break;
        }
        if (context->timers[2] == 0) ItemTracker_SetTrackPhase(item, 1);
        if (item->hitState == ITEMHIT_HIT) {
            ItemTracker_ReleaseLock(item);
            i = 0;
            item->hitState = ITEMHIT_OFF;
            if (item->hitSource == ITEMHIT_SRC_ITEM) {
                SoundMgr_PlaySE_Positional(SE_PIE_HIT,item->position);
                for (i = 0; i < 8; ++i) {
                    DrawEffect *effect = DrawEffect_SpawnDirect(Effect_HitSplash_Update);
                    if (effect) {
                        InitializeParticle(effect, item, context, 0, 0.0f);
                    }
                }
                Item_ApplyHitImpulse(item);
                Item_PopUp(item, 0.1f);
                PieItem_React(item, ITEM_REACT_ITEM_HIT);
                return;
            }
            for (; i < 8; ++i) {
                DrawEffect *effect = DrawEffect_SpawnDirect(Effect_HitSplash_Update);
                if (effect) InitializeParticle(effect, item, context, 1, 0.0f);
            }
            PieItem_React(item, ITEM_REACT_PUSHED);
            return;
        }
        if (item->CheckWallCollision(&wall)) {
            Item_Stop(item);
            if (item->subStep == PIE_FLY || item->subStep == PIE_FALL) {
                Item_HitOff(item);
                context->u14.groundY = Vec3_ToYaw(&wall);
                SoundMgr_PlaySE_Positional(SE_PIE_HIT,item->position);
                angle = context->u14.groundY;
                for (i = 0; i < 8; ++i) {
                    DrawEffect *effect = DrawEffect_SpawnDirect(Effect_HitSplash_Update);
                    if (effect) {
                        InitializeParticle(effect, item, context, 2, angle);
                    }
                }
                PieItem_React(item, ITEM_REACT_WALL);
                return;
            }
        }
        if (item->subStep == PIE_FLY) {
            alive = Item_AdvanceProjectileSimple(15.0f, 15.0f, item, &context->u14.groundY);
            item->rotation.x = AngleStepTowards_Shortest(item->rotation.x, DEG_TO_RAD(90.0f) + Vec3_ToPitch(&item->velocity), DEG_TO_RAD(10.0f));
        } else {
            if (item->subStep != PIE_SLIDE)
                angle = 5.0f * sinf(item->rotation.x);
            else
                angle = 0.0f;
            alive = item->AdvanceFallingDrop(angle, &hitGround, &height);
            if (alive) switch (item->subStep) {
                case PIE_FALL:
                    item->rotation.x = AngleStepTowards_Shortest(item->rotation.x, DEG_TO_RAD(90.0f) + Vec3_ToPitch(&item->velocity), DEG_TO_RAD(10.0f));
                    if (hitGround) {
                        SoundMgr_PlaySE_Positional(SE_PIE_HIT, item->position);
                        context->u14.groundY = Vec3_Magnitude(&item->velocity);
                        Vec3_Set(&item->velocity, 0.0f, 0.0f, 0.5f * context->u14.groundY);
                        Vec2_RotateY(&item->velocity, &item->velocity, item->rotation.y);
                        ++item->subStep;
                        return;
                    }
                    break;
                case PIE_FLIP: {
                    float groundPitch;
                    item->position.y = angle * item->scale + height;
                    if (context->timers[1] == 0) {
                        DrawEffect_ItemHitOriented_Spawn(item->position, item->velocity, 2);
                        context->timers[1] = 3;
                    }
                    groundPitch = Angle_Wrap(DEG_TO_RAD(180.0f) + Item_ProbeForwardGroundPitch(item->position, item->rotation.y, 5.0f, item->position.y - height));
                    item->rotation.x = AngleStepForward_OrSnap(item->rotation.x, groundPitch, DEG_TO_RAD(10.0f));
                    if (item->rotation.x == groundPitch) {
                        for (i = 0; i < 8; ++i) {
                            DrawEffect *effect = DrawEffect_SpawnDirect(Effect_HitSplash_Update);
                            if (effect) {
                                InitializeParticle(effect, item, context, 3, 0.0f);
                            }
                        }
                        Vec3_Set(&item->velocity, 0.0f, 0.0f, 0.6f * context->u14.groundY);
                        Vec2_RotateY(&item->velocity, &item->velocity, item->rotation.y);
                        ++item->subStep;
                        return;
                    }
                    break;
                }
                case PIE_SLIDE:
                    item->position.y = height;
                    if (context->timers[1] == 0) {
                        DrawEffect_ItemHitOriented_Spawn(item->position, item->velocity, 2);
                        context->timers[1] = 3;
                    }
                    item->rotation.x = Angle_Wrap(DEG_TO_RAD(180.0f) + Item_ProbeForwardGroundPitch(item->position, item->rotation.y, 5.0f, 0.0f));
                    Vec3_Scale(0.85f, &item->velocity, &item->velocity);
                    item->velocity.y = 0.0f;
                    if (Vec3_Magnitude(&item->velocity) < 0.3f) {
                        Item_HitOff(item);
                        Item_Stop(item);
                        PieItem_React(item, ITEM_REACT_LANDED);
                        return;
                    }
                    break;
                }
        }
        if (!alive) {
            Item_HitOff(item);
            PieItem_React(item, ITEM_REACT_FELL);
        }
        break;
    }
}

/* Blocked, hit by an item, off the course, out of time or come to rest:
 * falls (off the kart it struck, if any; not once at rest), turning over,
 * and fades after 10 frames (at once on the time-out). */
void Item_Pie_FallRecovery(ItemObject *item, ItemWorkCommon *context)
{
    Vec initialKartPosition;
    Vec currentKartPosition;
    float height;
    switch (item->step) {
    case ITEM_STEP_SETUP: {
        ItemObject_GetGroundTypeAt(item->position, &context->u14.groundY);
        if (item->mode != ITEM_REACT_TIMEOUT)
            context->timers[0] = 10;
        else
            context->timers[0] = 0;
        if (item->mode == ITEM_REACT_LANDED)
            item->velocity.y = 0.0f;
        if (context->target) {
            Item_HoldToKart(item, context, &initialKartPosition);
        }
        ++item->step;
        break;
    }
    case ITEM_STEP_RUN:
        break;
    }
    if (context->timers[0] == 0) {
        if (Item_FadeStep(item, 0.05f)) {
            Item_Finish(item);
            return;
        }
    }
    if (!context->target) {
        if (item->mode != ITEM_REACT_LANDED)
            item->velocity.y += -0.1f;
        if (ItemObject_GetGroundTypeAt(item->position, &height) != 0) {
            item->position.y += height - context->u14.groundY;
            context->u14.groundY = height;
        }
    } else {
        context->vel.y += -0.1f;
        Item_MoveWithKart(item, context, &currentKartPosition);
    }
    switch (item->mode) {
    case ITEM_REACT_BLOCKED:
        Angle_TurnBackBy(item->rotation.x, 10.0f);
        break;
    case ITEM_REACT_ITEM_HIT:
        Angle_TurnBackBy(item->rotation.x, 10.0f);
        break;
    case ITEM_REACT_FELL:
        Angle_TurnBy(item->rotation.x, 10.0f);
        break;
    case ITEM_REACT_LANDED:
    default:
        break;
    }
    item->EaseScale(2.0f);
    if (context->target->IsFirstPersonViewer())
        item->sprite.animated = 0;
    else
        item->sprite.animated = 1;
}

/* ITEM_REACT_HIT_KART: the pie sits in the face of the kart it hit (its
 * KARTJOINT_HEAD), backed up along its path to where it met the kart, turned
 * to face the head, and fades after 30 frames. The chosen radius stays in
 * the scale expression, so it is a temporary across the magnitude call. */
void Item_Pie_SplatOnFace(ItemObject *item, ItemWorkCommon *context)
{
    Matrix44 world;
    Matrix44 inverse;
    Vec hand;
    Mtx_TransposeToMtx44(world.m, KartDriver_GetJointByIdx(context->target, KARTJOINT_HEAD));
    Mtx44_GetTranslation_ColMajor(&hand, world.m);
    switch (item->step) {
    case ITEM_STEP_SETUP: {
        float yaw = Vec3_ToYaw(&item->velocity);
        for (;;) {
            if (Math_FAbs(Vec3_HorizontalYawTo(&item->position, &hand) - yaw) < DEG_TO_RAD(90.0f))
                break;
            Vec3_Subtract_DestFirst(&item->position, &item->position, &item->velocity);
        }
        Mtx44_Inverse_GaussJordan(inverse.m, world.m);
        Mtx44_TransformVec3(&context->anchor, inverse.m, item->position);
        if (context->anchor.y < 0.0f)
            context->anchor.y = 0.0f;
        Vec3_SetLength(&context->anchor, &context->anchor, 5.0f);
        Item_Stop(item);
        context->timers[0] = 30;
        item->sprite.castShadow = 0;
        ++item->step;
        break;
    }
    case ITEM_STEP_RUN: break;
    }
    PieReturnTable radius = g_gabyouReturnRadius;
    Vec3_Scale((1.0f / Vec3_Magnitude(&context->anchor)) *
        radius.value[context->target->GetCharaIndex()], &context->anchor, &context->anchor);
    if (context->timers[0] == 0) {
        if (Item_FadeStep(item, 0.05f)) {
            Item_Finish(item);
            return;
        }
    }
    item->EaseScale(context->target->GetItemSizeFactor());
    Mtx44_TransformVec3(&item->position, world.m, context->anchor);
    item->rotation.y = AngleStepTowards_Shortest(item->rotation.y,
        Vec3_HorizontalYawTo(&item->position, &hand), DEG_TO_RAD(10.0f));
    item->rotation.x = AngleStepTowards_Shortest(item->rotation.x,
        Angle_Wrap(DEG_TO_RAD(90.0f) + Vec3_PitchTo(&item->position, &hand)), DEG_TO_RAD(10.0f));
    if (context->target->IsFirstPersonViewer()) item->sprite.animated = 0;
    else item->sprite.animated = 1;
}

static void PieItem_TetherToKart(ItemObject *item, ItemWorkCommon *context)
{
    Item_ReturnToOwner(item, &context->u14.angle, &context->u18.tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

static void PieItem_OrbitBack(ItemObject *item, ItemWorkCommon *context)
{
    Item_OrbitHitter(item, &context->anchor, &context->timers[0], 2.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}

/* The pie's end: it tips onto its side and turns towards u14.angle more
 * and more slowly, its scale easing to 2, and fades after 10 frames. */
static void PieItem_SpinDown(ItemObject *item, ItemWorkCommon *context)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        context->timers[0] = 10;
        context->u18.spin = DEG_TO_RAD(20.0f);
        item->sprite.castShadow = 0;
        ++item->step;
        break;
    case ITEM_STEP_RUN: break;
    }
    if (context->timers[0] == 0) {
        if (Item_FadeStep(item, 0.05f)) {
            Item_Finish(item);
            return;
        }
    }
    context->u18.spin *= 0.8f;
    item->rotation.x = AngleStepTowards_Shortest(item->rotation.x, DEG_TO_RAD(90.0f), DEG_TO_RAD(10.0f));
    item->rotation.y = AngleStepTowards_Shortest(item->rotation.y, context->u14.angle, context->u18.spin);
    item->EaseScale(2.0f);
}

/* One splash particle of the pie at its position: kind 0 thrown up in a
 * random direction, 1 still (work.target: the item that hit the pie), 2
 * thrown back from `angle` and then turned with the pie. */
static void InitializeParticle(DrawEffect *effect, ItemObject *item, ItemWorkCommon *context, int kind, float angle)
{
    Vec velocity;
    effect->variant = HITSPLASH_PIE;
    Vec3_Copy(&effect->pos,&item->position);
    Vec3_Set(&velocity,0.0f,0.0f,Rand_RangeFloat(1.0f,1.5f));
    if (kind == 0) {
        Vec2_RotateX(&velocity,&velocity,Rand_Angle(-90.0f,-30.0f));
        Vec2_RotateY(&velocity,&velocity,Rand_Angle(-180.0f,180.0f));
    } else if (kind == 1) {
        Vec3_Set(&velocity,0.0f,0.0f,0.0f);
    } else if (kind == 2) {
        Vec2_RotateX(&velocity,&velocity,Rand_Angle(-90.0f,-30.0f));
        Vec2_RotateY(&velocity, &velocity, Angle_Wrap(DEG_TO_RAD(Rand_RangeFloat(90.0f, 270.0f)) + angle));
    } else {
        Vec2_RotateY(&velocity,&velocity,Rand_Angle(-180.0f,180.0f));
        Vec2_RotateX(&velocity, &velocity, Angle_Wrap(DEG_TO_RAD(Rand_RangeFloat(30.0f, 90.0f)) + item->rotation.x));
        Vec2_RotateY(&velocity,&velocity,item->rotation.y);
    }
    Vec3_Copy(&effect->vel,&velocity);
    effect->work.driver = context->target;
    if (kind == 1) effect->work.target = item->hitBy;
}
