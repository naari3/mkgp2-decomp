/* 0x8010A384..0x8010B664: the Boss Galaga item (ITEM_BOSS_GARAGA,
 * it_s_05_boss_gyaraga.dat). */
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemMotionInline.h"
#include "game/types/DrawEffect.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/Vec.h"
#include "game/types/CameraView.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"

#include "game/types/MtxTypes.h"

#include "game/DrawEffectSpawn.h"
#include "game/ItemFinish.h"
#include "game/DrawEffectFollowFx.h"

#include "game/DrawEffectPool.h"
#include "game/ItemAlias.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemTicks.h"

/* Held until used, then thrown (speed 5) and flying for 300 frames
 * (Item_BossGaraga_HeldThrown). A kart it hits is captured
 * (Item_BossGaraga_CaptureKart): the boss flies to 25 units above it with
 * its tractor beam (Effect_BossGaraga_Update) and holds it while the kart
 * spins and carries ITEMFX_BOSS_GARAGA, then lets go and fades; an item
 * striking the kart knocks it off. A blocking kart, an item, a wall, a fall
 * or the end of its time make it fade; pushed, it circles the pusher. */

static const Vec sHeldOffset = { 0.0f, 2.0f, 0.0f };
static const Vec sHeldRotation = { DEG_TO_RAD(45.0f), DEG_TO_RAD(135.0f), 0.0f };

/* Defined below. */
static void Item_BossGaraga_OrbitBack(ItemObject *self, ItemWorkCommon *sub);
static void Item_BossGaraga_TetherToKart(ItemObject *self, ItemWorkCommon *sub);
void Item_BossGaraga_CaptureKart(ItemObject *self, ItemWorkCommon *sub);
void Item_BossGaraga_StickAndFade(ItemObject *self, ItemWorkCommon *sub);
void Item_BossGaraga_HeldThrown(ItemObject *self, ItemWorkCommon *sub);

/* The boss's states, by the reaction its flight ends in. */
void Item_Tick_BossGaraga(ItemObject *self) {
    ItemWorkCommon *sub = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_S_05_BOSS_GYARAGA);
        Item_StartActiveWithPriority(self, 3);
    case ITEM_STATE_ACTIVE:
        Item_BossGaraga_HeldThrown(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_BossGaraga_CaptureKart(self, sub);
            break;
        case ITEM_REACT_BLOCKED:
            Item_BossGaraga_StickAndFade(self, sub);
            break;
        case ITEM_REACT_TETHER:
            Item_BossGaraga_TetherToKart(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_BossGaraga_StickAndFade(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            Item_BossGaraga_OrbitBack(self, sub);
            break;
        case ITEM_REACT_WALL:
            Item_BossGaraga_StickAndFade(self, sub);
            break;
        case ITEM_REACT_FELL:
            Item_BossGaraga_StickAndFade(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_BossGaraga_StickAndFade(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    ItemObject_TickTimers(sub->timers);
}

/* In the hand until thrown or dropped, then flies at its target, bouncing
 * off walls (sound 0xCB), and turns into the reaction its collision gives. */
void Item_BossGaraga_HeldThrown(ItemObject *self, ItemWorkCommon *sub) {
    Vec wallNormal;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(self);
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.SetMatrixSourceEnabled(1);
            self->sprite.animated = 1;
            self->sprite.alpha = 1.0f;
            self->scale = 0.0f;
            self->subStep++;
        case ITEM_STEP_RUN:
            self->HoldInHand(sHeldOffset, sHeldRotation, 2, 1.6f);
            Item_HideInFirstPerson(self, sub->driver);
            switch (sub->launch) {
            case ITEM_LAUNCH_RELEASE:
                Item_Throw(self, &sub->launch, 5.0f, 0.0f, &sub->anchor);
                break;
            case ITEM_LAUNCH_DISCARD:
                Item_Discard(self, &sub->launch);
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, KARTJOINT_HAND));
                break;
            }
            break;
        }
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(self);
            ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
            sub->u14.groundY = self->position.y - sub->u14.groundY;
            sub->timers[0] = 300;
            sub->timers[1] = 0;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        Item_AccelForClass(self, 17.0f, 22.0f);
        RaceVoice_OnItemMove(&self->position);
        self->EaseScale(3.0f);
        switch (self->CheckCollision()) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), 0);
            self->DispatchHit(0, 0, 0);
            Item_HitOffKeepTarget(self, &sub->target);
            Item_React(self, ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_BLOCKED:
            RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            Item_HitOffKeepTarget(self, &sub->target);
            Item_PopUp(self, 0.2f);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            Item_React(self, ITEM_REACT_BLOCKED);
            return;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            Item_FlyFreeFor(self, &sub->timers[1], 5);
            break;
        case ITEMCOLL_HELD:
            Item_ReportHitKeepTarget(self, &sub->driver, &sub->target);
            Item_React(self, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (sub->timers[1] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if (self->hitState == ITEMHIT_HIT) {
            Item_HitOff(self);
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                Item_KnockUp(self, 0.2f);
                self->rotation.y = Vec3_ToYaw(&self->velocity);
                SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position, 0);
                Item_React(self, ITEM_REACT_ITEM_HIT);
                return;
            }
            Item_React(self, ITEM_REACT_PUSHED);
            return;
        }
        if (self->CheckWallCollision(&wallNormal, 0)) {
            Item_BounceOffWall(0.1f, 1.0f, self, wallNormal, 0xCB, 2);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            Item_HitOffAndReact(self, ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY)) {
            Item_HitOffAndReact(self, ITEM_REACT_FELL);
            return;
        }
        if (sub->timers[0] == 0) {
            Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
        }
        break;
    }
}

/* Blocked, hit by an item, against a wall, off the course or out of time:
 * fades after 10 frames (at once on a time-out), riding along with the kart
 * that blocked it, tumbling (forwards on a fall, backwards otherwise). */
void Item_BossGaraga_StickAndFade(ItemObject *self, ItemWorkCommon *sub) {
    Vec kpos;
    Vec root;
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
        Item_SetFadeDelay(self, &sub->timers[0]);
        if (self->mode == ITEM_REACT_TIMEOUT) {
            self->velocity.y = 0.0f;
        }
        if (sub->target) {
            Mtx44_GetTranslation_RowMajor(&kpos, sub->target->GetKartRootMtx());
            Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &kpos);
            Vec3_Copy(&sub->vel, &self->velocity);
            Item_Stop(self);
        }
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (sub->timers[0] == 0) {
        if (Item_FadeStep(self, 0.05f)) {
            Item_Finish(self);
            return;
        }
    }
    if (sub->target == 0) {
        if (self->mode != ITEM_REACT_TIMEOUT) {
            self->velocity.y += -0.1f;
        }
        if (ItemObject_GetGroundTypeAt(self->position, &groundY, 0)) {
            self->position.y += (groundY - sub->u14.groundY);
            sub->u14.groundY = groundY;
        }
    } else {
        sub->vel.y += -0.1f;
        Vec3_Add_DestFirst(&sub->anchor, &sub->anchor, &sub->vel);
        Mtx44_GetTranslation_RowMajor(&root, sub->target->GetKartRootMtx());
        Vec3_Add_DestFirst(&self->position, &root, &sub->anchor);
    }
    switch (self->mode) {
    case ITEM_REACT_BLOCKED:
        self->rotation.x = Angle_Wrap(self->rotation.x - DEG_TO_RAD(10.0f));
        break;
    case ITEM_REACT_ITEM_HIT:
        self->rotation.x = Angle_Wrap(self->rotation.x - DEG_TO_RAD(10.0f));
        break;
    case ITEM_REACT_WALL:
        self->rotation.x = Angle_Wrap(self->rotation.x - DEG_TO_RAD(10.0f));
        break;
    case ITEM_REACT_FELL:
        self->rotation.x = Angle_Wrap(DEG_TO_RAD(10.0f) + self->rotation.x);
        break;
    }
    self->EaseScale(3.0f);
}

static unsigned char Kart_IsSpinning(KartDriver *kart) {
    unsigned char result;
    if ((kart->itemBus->mask & ITEMFX_SPIN) == 0) {
        result = 0;
    } else {
        result = 1;
    }
    return result;
}

/* The sub steps of the capture (0 is ITEM_STEP_SETUP). */
enum GaragaCaptureSubStep {
    GARAGA_RISE = 1, /* moves 25 above the kart until it spins */
    GARAGA_BEAM = 2, /* beams it while ITEMFX_SPIN lasts */
    GARAGA_LET_GO = 3 /* winds the beam down and fades */
};

/* On the kart it hit: rises above it, beams it up and holds it while it
 * spins under ITEMFX_BOSS_GARAGA; lets go and fades when that ends or an
 * item strikes the kart (ITEMFX_ITEM_STRUCK). */
void Item_BossGaraga_CaptureKart(ItemObject *self, ItemWorkCommon *sub) {
    Mtx44 m;
    Vec riseTarget;
    Vec hoverTarget;
    Vec kartPos;
    Vec carriedKartPos;
    float faceWeight;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        sub->timers[1] = 10;
        Item_StopNoShadow(self);
        Item_NextStep(self);
    case ITEM_STEP_RUN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            sub->u14.t = 0.0f;
            sub->fx = DrawEffect_SpawnDirect(Effect_BossGaraga_Update);
            sub->u18.animSpeed = 0.0f;
            Vec3_Copy(&sub->anchor, &self->position);
            Mtx44_GetTranslation_RowMajor(&riseTarget, sub->target->GetKartRootMtx());
            riseTarget.y += 25.0f;
            Vec3_Copy(&sub->anchor, &riseTarget);
            self->subStep++;
        case GARAGA_RISE:
            sub->u14.t += 0.05f;
            if (1.0f < sub->u14.t) {
                sub->u14.t = 1.0f;
            }
            if (1.0f == sub->u14.t && Kart_IsSpinning(sub->target) == 1) {
                self->subStep++;
            }
            if (!sub->target->itemBus->HasFlag(ITEMFX_BOSS_GARAGA)) {
                self->subStep = GARAGA_LET_GO;
            }
            break;
        case GARAGA_BEAM:
            sub->u18.animSpeed += 0.016666668f;
            if (1.0f < sub->u18.animSpeed) {
                sub->u18.animSpeed = 1.0f;
            }
            if (!sub->target->itemBus->HasFlag(ITEMFX_SPIN)) {
                sub->u14.t = 0.0f;
                self->subStep++;
            }
            break;
        case GARAGA_LET_GO:
            sub->u14.t += 0.05f;
            if (1.0f < sub->u14.t) {
                sub->u14.t = 1.0f;
            }
            sub->u18.animSpeed -= 0.016666668f;
            if (sub->u18.animSpeed < 0.0f) {
                sub->u18.animSpeed = 0.0f;
                if (Item_FadeStep(self, 0.05f)) {
                    if (sub->fx) {
                        sub->fx->finished = 1;
                    }
                    sub->fx = 0;
                    Item_Finish(self);
                    return;
                }
            }
            break;
        }
        if (!Kart_IsSpinning(sub->target)) {
            Mtx44_GetTranslation_RowMajor(&hoverTarget, sub->target->GetKartRootMtx());
            hoverTarget.y += 25.0f;
            Vec3_Copy(&sub->anchor, &hoverTarget);
        }
        if (1.0f != sub->u14.t || !sub->target->itemBus->HasFlag(ITEMFX_SPIN)) {
            Vec3_Lerp(&self->position, sub->anchor, self->position, sub->u14.t);
        }
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, DEG_TO_RAD(90.0f), DEG_TO_RAD(10.0f));
        faceWeight = sub->u14.t;
        self->rotation.y = self->rotation.y * (1.0f - faceWeight) +
                           faceWeight * Vec3_HorizontalYawTo(&self->position, &g_drawEffectCamera.eye);
        self->EaseScale(sub->target->GetItemSizeFactor());
        if (sub->target && sub->timers[1] == 0) {
            ItemEffectBus *fl = sub->target->itemBus;
            if (!(fl->mask & ITEMFX_BOSS_GARAGA)) {
                sub->timers[0] = 0;
            }
            if (fl->HasFlag(ITEMFX_ITEM_STRUCK)) {
                if (sub->fx) {
                    sub->fx->finished = 1;
                }
                sub->fx = 0;
                Mtx44_GetTranslation_RowMajor(&kartPos, sub->target->GetKartRootMtx());
                Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &kartPos);
                Vec3_Set(&sub->vel, 0.0f, 1.0f, 1.0f);
                Vec2_RotateY(&sub->vel, &sub->vel, Angle_Wrap(3.141592f + self->rotation.y));
                self->step = ITEM_CLING_KNOCKED_OFF;
                self->subStep = 0;
                return;
            }
        }
        Item_HideInFirstPerson(self, sub->target);
        if (sub->fx) {
            Matrix4_Identity(m);
            Matrix4_PreMultiplyRotX(DEG_TO_RAD(-90.0f), m, m);
            Matrix4_PreMultiplyTranslation(0.0f, 0.0f, 1.0f, m, m);
            Mtx44_Scale_Uniform(1.8f * self->scale, m, m);
            Matrix4_PreMultiplyRotZ(self->rotation.z, m, m);
            Matrix4_PreMultiplyRotX(self->rotation.x, m, m);
            Matrix4_PreMultiplyRotY(self->rotation.y, m, m);
            Mtx44_Translate(m, m, self->position);
            if (self->sprite.animated != 0) {
                sub->fx->BossGaraga_FollowItem(m, sub->u18.animSpeed);
            } else {
                sub->fx->BossGaraga_FollowItem(m, 0.0f);
            }
        }
        break;
    case ITEM_CLING_KNOCKED_OFF:
        self->sprite.animated = 1;
        if (Item_FadeStep(self, 0.05f)) {
            Item_Finish(self);
            break;
        }
        sub->vel.y += -0.1f;
        Vec3_Add_DestFirst(&sub->anchor, &sub->anchor, &sub->vel);
        Mtx44_GetTranslation_RowMajor(&carriedKartPos, sub->target->GetKartRootMtx());
        Vec3_Add_DestFirst(&self->position, &carriedKartPos, &sub->anchor);
        self->rotation.x = Angle_Wrap(self->rotation.x - DEG_TO_RAD(10.0f));
        break;
    }
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void Item_BossGaraga_TetherToKart(ItemObject *self, ItemWorkCommon *sub) {
    Item_ReturnToOwner(self, &sub->u14.tether, &sub->u18.tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_BossGaraga_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
    Item_OrbitHitter(self, &sub->anchor, &sub->timers[0], 3.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}
