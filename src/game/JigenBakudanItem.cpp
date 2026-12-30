/* The two time bombs and the two viruses (steering and dizziness):
 * ITEM_JIGEN_BAKUDAN_SMALL .. ITEM_MEMAI_KIN (it_d_00_time_bomb_*.dat,
 * it_d_02_handle_virus_*.dat, ...). */
#include "game/ItemLaunchInline.h"
#include "game/DegToRad.h"
#include "game/ItemPlaceInline.h"
#include "game/SoundIds.h"
#include "game/ItemSpriteAnim.h"
#include "game/types/SpriteSlot.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemTimer.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/JointByName.h"
#include "game/GameIds.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemTracker.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/speed_curves.h"
#include "game/types/DrawEffect.h"
#include "game/types/ItemObject.h"
#include "game/types/Vec.h"
#include "game/ItemObjectManager.h"
#include "game/DrawEffectSpawn.h"
#include "game/DrawEffectPool.h"
#include "game/ItemFinish.h"
#include "game/ItemLeaveInline.h"
#include "game/ItemAlias.h"
#include "game/DrawEffectFollowFx.h"
#include "game/DrawEffectItemFx.h"
#include "game/KartItem.h"
#include "game/types/KartDriver.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/clGame.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemSmokeInline.h"
#include "game/ItemKartHoldInline.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"
#include "game/DrawEffectFreeInline.h"
#include "game/KeepWithin.h"

/* The animations of the models of the time bombs and the viruses. */
enum JigenAnim {
    JIGENANIM_HELD = 0,
    JIGENANIM_ON_KART = 1,
    JIGENANIM_DRIVER_IDLE = 2,
    JIGENANIM_PASS_LEFT = 3,
    JIGENANIM_PASS_RIGHT = 4,
    JIGENANIM_THROWN = 5
};

/* Defined below. */
void Item_JigenBakudan_HeldAndHoming(ItemObject *self, ItemWorkCommon *work);
static void JigenBakudanItem_OrbitBack(ItemObject *self, ItemWorkCommon *work);
static void JigenBakudanItem_TetherToKart(ItemObject *self, ItemWorkCommon *work);
void Item_JigenBakudan_GoOff(ItemObject *self, ItemWorkCommon *work);
void Item_JigenBakudan_FallAndFade(ItemObject *self, ItemWorkCommon *work);
static void SpawnSmallExplosion(ItemObject *self, ItemWorkCommon *work)
{
    self->LeaveItem(ITEM_SMALL_EXPLOSION, *work);
}

static void EaseToKindScale(ItemObject *self)
{
    switch (self->kind) {
    case ITEM_JIGEN_BAKUDAN_SMALL: self->EaseScale(1.0f); break;
    case ITEM_JIGEN_BAKUDAN_BIG: self->EaseScale(1.0f); break;
    case ITEM_HANDLE_KIN: self->EaseScale(0.6f); break;
    case ITEM_MEMAI_KIN: self->EaseScale(0.6f); break;
    }
}

void Item_Tick_JigenBakudan(ItemObject *self)
{
    unsigned int ones, tens;
    int childIndex;
    ItemWorkCommon *work = &self->common;
    float jointMatrix[4][4], rotationMatrix[4][4];
    Vec effectPosition, cameraEffectPosition, cameraOffset;
    switch (self->state) {
    case ITEM_STATE_SPAWN:
        switch (self->kind) {
        case ITEM_JIGEN_BAKUDAN_SMALL: self->sprite.Init(ITEMMODEL_IT_D_00_TIME_BOMB_S); break;
        case ITEM_JIGEN_BAKUDAN_BIG: self->sprite.Init(ITEMMODEL_IT_D_01_TIME_BOMB_L); break;
        case ITEM_HANDLE_KIN: self->sprite.Init(ITEMMODEL_IT_D_02_HANDLE_VIRUS); break;
        case ITEM_MEMAI_KIN: self->sprite.Init(ITEMMODEL_IT_D_03_MEMAI_VIRUS); break;
        }
        self->sprite.flags = SPRITE_OWN_ANIM;
        switch (self->kind) {
        case ITEM_JIGEN_BAKUDAN_SMALL:
        case ITEM_JIGEN_BAKUDAN_BIG:
            for (int i = 0; i < 2; ++i) {
                work->children[i] = ItemObject_AllocFromPool(Item_Tick_Null);
                if (work->children[i]) {
                    work->children[i]->sprite.Init(ITEMMODEL_IT_D_00_TIME_BOMB_S_TIME);
                    work->children[i]->sprite.SetMatrixSourceEnabled(1);
                    work->children[i]->sprite.flags = SPRITE_OWN_ANIM;
                }
            }
            break;
        case ITEM_HANDLE_KIN:
            work->children[0] = ItemObject_AllocFromPool(Item_Tick_Null);
            if (work->children[0]) {
                work->children[0]->sprite.Init(ITEMMODEL_IT_D_02_HANDLE_VIRUS_HANDOLE);
                work->children[0]->sprite.SetMatrixSourceEnabled(1);
                work->children[0]->sprite.flags = SPRITE_OWN_ANIM;
            }
            break;
        case ITEM_MEMAI_KIN:
            work->effect = DrawEffect_SpawnDirect(Effect_GuruSwirl_Init);
            if (work->effect) Effect_GuruSwirl_Init(work->effect);
            break;
        }
        self->StartActiveWithPriority(ITEMPRI_MEDIUM);
    case ITEM_STATE_ACTIVE:
        Item_JigenBakudan_HeldAndHoming(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_BLOCKED: Item_JigenBakudan_GoOff(self, work); break;
        case ITEM_REACT_TETHER: JigenBakudanItem_TetherToKart(self, work); break;
        case ITEM_REACT_ITEM_HIT: Item_JigenBakudan_GoOff(self, work); break;
        case ITEM_REACT_PUSHED: JigenBakudanItem_OrbitBack(self, work); break;
        case ITEM_REACT_WALL: Item_JigenBakudan_GoOff(self, work); break;
        case ITEM_REACT_FELL: Item_JigenBakudan_FallAndFade(self, work); break;
        case ITEM_REACT_TIMEOUT: Item_JigenBakudan_FallAndFade(self, work); break;
        case ITEM_REACT_HIT_KART:
            if (!work->attached) Item_JigenBakudan_GoOff(self, work);
            else if (self->kind == ITEM_JIGEN_BAKUDAN_SMALL || self->kind == ITEM_JIGEN_BAKUDAN_BIG)
                Item_JigenBakudan_FallAndFade(self, work);
            else Item_JigenBakudan_GoOff(self, work);
            break;
        case ITEM_REACT_UNUSED: break;
        case ITEM_REACT_LANDED: break;
        }
        break;
    case ITEM_STATE_DONE:
        switch (self->kind) {
        case ITEM_JIGEN_BAKUDAN_SMALL:
        case ITEM_JIGEN_BAKUDAN_BIG:
            work->children[0]->FreeToPool();
            work->children[1]->FreeToPool();
            work->children[0] = 0;
            work->children[1] = 0;
            DrawEffect_FinishAndClear(&work->effect);
            break;
        case ITEM_HANDLE_KIN:
            work->children[0]->FreeToPool();
            work->children[0] = 0;
            break;
        case ITEM_MEMAI_KIN:
            DrawEffect_FinishAndClear(&work->effect);
            break;
        }
        self->Dispose();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    self->sprite.TickAnim();
    switch (self->kind) {
    case ITEM_JIGEN_BAKUDAN_SMALL:
    case ITEM_JIGEN_BAKUDAN_BIG: {
        unsigned int seconds = work->timers[0] / 60;
        if (work->timers[0] != 0) ++seconds;
        ones = seconds % 10;
        tens = seconds / 10;
        for (childIndex = 0; childIndex < 2; ++childIndex) {
            if (work->children[childIndex]) {
                if (self->kind == ITEM_JIGEN_BAKUDAN_SMALL) {
                    if (childIndex == 0) JointByName_GetMatrix4x4Transposed(
                        jointMatrix, &self->sprite, "bom_small2_right_time_joint");
                    else JointByName_GetMatrix4x4Transposed(jointMatrix, &self->sprite, "bom_small2_left_time_joint");
                } else {
                    if (childIndex == 0) JointByName_GetMatrix4x4Transposed(
                        jointMatrix, &self->sprite, "item_right_time_joint");
                    else JointByName_GetMatrix4x4Transposed(jointMatrix, &self->sprite, "item_left_time_joint");
                }
                Matrix4_Identity(rotationMatrix);
                Matrix4_PreMultiplyRotY(DEG_TO_RAD(180.0f), rotationMatrix, rotationMatrix);
                Matrix4_Multiply(jointMatrix, rotationMatrix, jointMatrix);
                work->children[childIndex]->sprite.SetMatrix(jointMatrix);
                unsigned int digit = ones;
                if (childIndex != 0) digit = tens;
                if (work->children[childIndex]->sprite.anim != digit) {
                    work->children[childIndex]->sprite.SetAnim(digit);
                    if (childIndex == 0) SoundMgr_PlaySE_Positional(SE_TIME_BOMB_COUNT, self->position);
                }
                Vec3_Copy(&work->children[childIndex]->position, &self->position);
                work->children[childIndex]->scale = self->scale;
                work->children[childIndex]->sprite.alpha = self->sprite.alpha;
                work->children[childIndex]->sprite.animated = self->sprite.animated;
                work->children[childIndex]->sprite.TickAnim();
            }
        }
        if (work->effect) {
            if (self->kind == ITEM_JIGEN_BAKUDAN_SMALL)
                JointByName_GetWorldPosition(&effectPosition, &self->sprite, "bom_small2_effect_joint");
            else JointByName_GetWorldPosition(&effectPosition, &self->sprite, "item_null2_joint");
            if (self->sprite.animated)
                work->effect->TipSparkPair_FollowItem(effectPosition, self->scale, self->sprite.alpha);
            else work->effect->TipSparkPair_FollowItem(effectPosition, self->scale, 0.0f);
        }
        break;
    }
    case ITEM_HANDLE_KIN:
        if (work->children[0]) {
            JointByName_GetMatrix(work->children[0]->sprite.matrix, &self->sprite, "item_handle_joint");
            Vec3_Copy(&work->children[0]->position, &self->position);
            work->children[0]->scale = self->scale;
            work->children[0]->sprite.alpha = self->sprite.alpha;
            work->children[0]->sprite.animated = self->sprite.animated;
            work->children[0]->sprite.TickAnim();
        }
        break;
    case ITEM_MEMAI_KIN:
        if (work->effect) {
            JointByName_GetWorldPosition(&cameraEffectPosition, &self->sprite, "item_center_joint");
            Vec3_Subtract_DestFirst(&cameraOffset, &cameraEffectPosition, &g_drawEffectCamera.eye);
            Vec3_SetLength(&cameraOffset, &cameraOffset, 2.0f, self->scale);
            Vec3_Add_DestFirst(&cameraEffectPosition, &cameraEffectPosition, &cameraOffset);
            if (self->sprite.animated)
                work->effect->GuruSwirl_FollowItem(cameraEffectPosition, 1.2f * self->scale,
                                                   self->sprite.alpha);
            else work->effect->GuruSwirl_FollowItem(cameraEffectPosition, 1.2f * self->scale, 0.0f);
        }
        break;
    }
    Timers_Tick(work->timers);
}

static inline void ClearStuck(ItemObject *self, ItemEffectBus *bus) {
    if (self->kind == ITEM_MEMAI_KIN) bus->ClearMask(ITEMFX_MEMAI_KIN);
    if (self->kind == ITEM_HANDLE_KIN) bus->ClearMask(ITEMFX_HANDLE_KIN);
    bus->ClearMask(ITEMFX_KIN_STUCK);
}

static void Recover(ItemObject *self, int reaction)
{
    self->React(reaction);
}

/* The bomb's step after ITEM_STEP_THROWN: it hit a kart and rides it. */
enum JigenStep {
    JIGEN_ON_KART = 3
};

/* Where the item sits on the target's head. `heights`: per character, in y,
 * scaled by the size of the kart that threw it, not of the target. */
static inline void GetPlaceOnHead(ItemWorkCommon *work, const Vec *heights, Vec *at)
{
    work->target->GetJointTranslation(KARTJOINT_HEAD, at);
    at->y += work->driver->GetItemSizeFactor() * heights[work->target->GetCharaIndex()].y;
}

/* Turns red faster and faster as the time runs out. */
static inline void Blink(ItemObject *self, ItemWorkCommon *work)
{
    unsigned int interval = (work->timers[0] / 60) * 3 + 3;
    if (work->timers[0] % interval < 2) Vec3_Set(&self->sprite.color, 2.0f, 1.0f, 1.0f);
    else Vec3_Set(&self->sprite.color, 1.0f, 1.0f, 1.0f);
}

/* The speaker the race voice warns with. */
static inline void SayWarning(ItemObject *self, ItemWorkCommon *work, KartDriver *effectTarget) {
    if (self->kind == ITEM_JIGEN_BAKUDAN_SMALL || self->kind == ITEM_JIGEN_BAKUDAN_BIG) {
        if (effectTarget->GetItemCollision() == ITEMCOLL_BLOCKED)
            RaceVoice_SetSpeaker(work->target, work->timers[0], 1);
        else if (work->target->GetItemCollision() == ITEMCOLL_HELD)
            RaceVoice_SetSpeaker(work->target, work->timers[0], 1);
        else if (work->target->GetItemCollision() == ITEMCOLL_DEFLECTED)
            RaceVoice_SetSpeaker(work->target, work->timers[0], 1);
        else RaceVoice_SetSpeaker(work->target, work->timers[0], 0);
    }
}

/* The bombs turn to the way the hit kart faces, the viruses the other way. */
static inline void FaceWithKart(ItemObject *self, ItemWorkCommon *work, Vec &targetPosition) {
    float progress;
    if (0.9f < (progress = work->t)) {
        float targetValue;
        switch (self->kind) {
        case ITEM_JIGEN_BAKUDAN_SMALL:
            targetValue = Mtx_GetYawOfPosZ(work->target->GetKartRootMtx());
            break;
        case ITEM_JIGEN_BAKUDAN_BIG:
            targetValue = Mtx_GetYawOfPosZ(work->target->GetKartRootMtx());
            break;
        case ITEM_HANDLE_KIN:
            targetValue = Angle_Wrap(DEG_TO_RAD(180.0f) +
                                     Mtx_GetYawOfPosZ(work->target->GetKartRootMtx()));
            break;
        case ITEM_MEMAI_KIN:
            targetValue = Angle_Wrap(DEG_TO_RAD(180.0f) +
                                     Mtx_GetYawOfPosZ(work->target->GetKartRootMtx()));
            break;
        }
        self->rotation.y = AngleStepTowards_Shortest(self->rotation.y, targetValue, DEG_TO_RAD(5.0f));
    } else {
        progress = (1.0f - progress) * self->rotation.y +
            progress * Vec3_HorizontalYawTo(&self->position, &targetPosition);
        self->rotation.y = Angle_Wrap(progress);
    }
}

/* Held at the hand until used; thrown, it homes in on karts for 300
 * frames. The kart it hits carries it on its head for 900 frames: the
 * viruses set ITEMFX_HANDLE_KIN or ITEMFX_MEMAI_KIN and ITEMFX_KIN_STUCK on
 * it, the bombs blink faster over the last 300 frames and hit it at the
 * end. A kart that passes it on (itemBus->nextTarget) hands it to that
 * kart. */
void Item_JigenBakudan_HeldAndHoming(ItemObject *self, ItemWorkCommon *work)
{
    int collision;
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->ShowOnHand(JIGENANIM_HELD);
            if (self->kind == ITEM_MEMAI_KIN && work->effect) work->effect->work.gate.on = 1;
            work->timers[0] = 0;
            ++self->subStep;
        case ITEM_STEP_RUN:
            switch (self->kind) {
            case ITEM_JIGEN_BAKUDAN_SMALL:
                Item_BuildLocalTransformFromHandJoint(0.0f, DEG_TO_RAD(-15.0f), 1.0f, self, ITEMHOLD_FADE_IN);
                break;
            case ITEM_JIGEN_BAKUDAN_BIG:
                Item_BuildLocalTransformFromHandJoint(0.0f, DEG_TO_RAD(-15.0f), 1.0f, self, ITEMHOLD_FADE_IN);
                break;
            case ITEM_HANDLE_KIN:
                Item_BuildLocalTransformFromHandJoint(0.0f, DEG_TO_RAD(165.0f), 0.6f, self, ITEMHOLD_FADE_IN);
                break;
            case ITEM_MEMAI_KIN:
                Item_BuildLocalTransformFromHandJoint(0.0f, DEG_TO_RAD(165.0f), 0.6f, self, ITEMHOLD_FADE_IN);
                break;
            }
            self->HideInFirstPerson(work->driver);
            switch (work->launch) {
            case ITEM_LAUNCH_RELEASE:
                self->LetGo(&work->launch);
                self->sprite.alpha = 1.0f;
                if (self->kind == ITEM_MEMAI_KIN && work->effect) work->effect->work.gate.on = 0;
                self->Launch(5.0f, 0.0f, work->anchor);
                break;
            case ITEM_LAUNCH_DISCARD:
                work->launch = 0;
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                return;
            }
            work->driver->GetJointTranslation(KARTJOINT_HAND, &work->anchor);
            break;
        }
        break;
    case ITEM_STEP_THROWN: {
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->HitOnWithShadow();
            self->StartSpriteAnim(JIGENANIM_THROWN);
            ItemObject_GetGroundTypeAt(self->position, &work->t);
            work->t = self->position.y - work->t;
            work->timers[0] = 0;
            work->timers[1] = 300;
            work->timers[2] = 0;
            ++self->subStep;
            break;
        case ITEM_STEP_RUN: break;
        }
        self->RunOn();
        self->HomingScanAndSteer(&self->rotation.y, 0);
        self->EaseScale(1.0f);
        EaseToKindScale(self);
        collision = self->CheckCollision();
        switch (collision) {
        case ITEMCOLL_HIT: {
            self->SayHit(work->driver);
        }
        case ITEMCOLL_BLOCKED:
            if (collision == ITEMCOLL_BLOCKED) self->SayBlocked(work->driver);
        case ITEMCOLL_HELD:
            if (collision == ITEMCOLL_HELD) self->SayHeld(work->driver);
            self->HitOffKeepTarget(&work->target);
            if (collision == ITEMCOLL_HIT) { self->SetStep(JIGEN_ON_KART); return; }
            if (collision == ITEMCOLL_BLOCKED) { Recover(self, ITEM_REACT_BLOCKED); return; }
            Recover(self, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_DEFLECTED: {
            self->SayDeflected(work->driver);
            work->homing = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                            self->position, self->velocity);
            self->FlyFreeFor(&work->timers[2], 5);
            break;
        }
        case ITEMCOLL_NO_HIT: ItemTracker_SetTrackPhase(self, 1); break;
        }
        self->BackOnTrackAfter(work->timers[2]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            self->ReactToHitStopping();
            return;
        }
        if (self->CheckWallCollision()) {
            self->HitOffAndStop();
            Recover(self, ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &work->t)) {
            self->HitOff();
            Recover(self, ITEM_REACT_FELL);
            return;
        }
        if (work->timers[1] == 0) {
            self->HitOff();
            Recover(self, ITEM_REACT_TIMEOUT);
        }
        break;
    }
    case JIGEN_ON_KART: {
        /* Per character, in y. The last two characters have no entry
         * (docs/notes/original_bugs.md). */
        Vec headHeights[11] = {
            { 0.0f, 2.5f, 0.0f },
            { 0.0f, 3.0f, 0.0f },
            { 0.0f, 1.5f, 0.0f },
            { 0.0f, 2.0f, 0.0f },
            { 0.0f, 0.5f, 0.0f },
            { 0.0f, 2.0f, 0.0f },
            { 0.0f, 1.0f, 0.0f },
            { 0.0f, 2.0f, 0.0f },
            { 0.0f, 3.0f, 0.0f },
            { 0.0f, 3.0f, 0.0f },
            { 0.0f, 1.0f, 0.0f },
        };
        switch (self->subStep) {
        case ITEM_STEP_SETUP: {
            self->Stop();
            self->StartSpriteAnim(JIGENANIM_ON_KART);
            work->t = 0.0f;
            work->attached = 0;
            Vec initialPosition;
            GetPlaceOnHead(work, headHeights, &initialPosition);
            Vec3_Subtract_DestFirst(&work->anchor, &self->position, &initialPosition);
            switch (self->kind) {
            case ITEM_JIGEN_BAKUDAN_SMALL: work->timers[0] = 900; break;
            case ITEM_JIGEN_BAKUDAN_BIG: work->timers[0] = 900; break;
            case ITEM_HANDLE_KIN: work->timers[0] = 900; break;
            case ITEM_MEMAI_KIN: work->timers[0] = 900; break;
            }
            work->timers[1] = 10;
            if (self->kind == ITEM_JIGEN_BAKUDAN_SMALL || self->kind == ITEM_JIGEN_BAKUDAN_BIG)
                work->effect = DrawEffect_SpawnDirect(Effect_TipSparkPair_Update);
            SoundMgr_PlaySE_Positional(SE_TIME_BOMB_SET, self->position);
            ++self->subStep;
            self->mode = 0;
        }
        case ITEM_STEP_RUN: {
            switch (self->kind) {
            case ITEM_JIGEN_BAKUDAN_SMALL: self->EaseScale(0.7f * work->target->GetItemSizeFactor()); break;
            case ITEM_JIGEN_BAKUDAN_BIG: self->EaseScale(0.7f * work->target->GetItemSizeFactor()); break;
            case ITEM_HANDLE_KIN: self->EaseScale(0.5f * work->target->GetItemSizeFactor()); break;
            case ITEM_MEMAI_KIN: self->EaseScale(0.5f * work->target->GetItemSizeFactor()); break;
            }
            if (self->sprite.anim == JIGENANIM_ON_KART) work->t += 1.0f / 60.0f;
            else work->t += 1.0f / 30.0f;
            KeepAtMost(work->t, 1.0f);
            Vec targetPosition;
            GetPlaceOnHead(work, headHeights, &targetPosition);
            Vec scaledOffset;
            Vec3_Scale(1.0f - work->t, &scaledOffset, &work->anchor);
            Vec3_Add_DestFirst(&self->position, &targetPosition, &scaledOffset);
            FaceWithKart(self, work, targetPosition);
            if (work->t == 1.0f) {
                self->HideInFirstPerson(work->target);
            } else self->sprite.animated = 1;
            if (work->t == 1.0f) {
                if (work->attached == 0) {
                    work->attached = 1;
                    self->KnockOffStuckOnTarget(work->target);
                }
                if (work->launch != 0) {
                    work->launch = 0;
                    ClearStuck(self, work->target->itemBus);
                    Recover(self, ITEM_REACT_HIT_KART);
                    work->attached = 1;
                    return;
                }
                ItemEffectBus *bus = work->target->itemBus;
                if (self->kind == ITEM_MEMAI_KIN) bus->OrMask(ITEMFX_MEMAI_KIN);
                if (self->kind == ITEM_HANDLE_KIN) bus->OrMask(ITEMFX_HANDLE_KIN);
                bus->OrMask(ITEMFX_KIN_STUCK);
                bus->stuckItemKind = self->kind;
                KartDriver *effectTarget = work->target;
                SayWarning(self, work, effectTarget);
                if (work->timers[0] == 0) {
                    if (self->kind == ITEM_JIGEN_BAKUDAN_SMALL || self->kind == ITEM_JIGEN_BAKUDAN_BIG) {
                        int state = work->target->GetItemCollision();
                        if (state == ITEMCOLL_HIT || state == ITEMCOLL_BLOCKED)
                            self->DispatchHit(0, &self->position, work->target);
                    }
                    ClearStuck(self, work->target->itemBus);
                    Recover(self, ITEM_REACT_HIT_KART);
                    work->attached = 0;
                    return;
                }
                KartDriver *nextTarget = work->target->itemBus->nextTarget;
                if (nextTarget) {
                    ItemEffectBus *const previousBus = work->target->itemBus;
                    ClearStuck(self, previousBus);
                    work->target = nextTarget;
                    work->t = 0.0f;
                    work->attached = 0;
                    Vec newPosition;
                    GetPlaceOnHead(work, headHeights, &newPosition);
                    Vec3_Subtract_DestFirst(&work->anchor, &self->position, &newPosition);
                    work->target->GetRootPosition(&newPosition);
                    float difference = Angle_Wrap(Vec3_HorizontalYawTo(&self->position,
                        &newPosition) - self->rotation.y);
                    if (0.0f < difference) {
                        self->StartSpriteAnim(JIGENANIM_PASS_LEFT);
                    } else {
                        self->StartSpriteAnim(JIGENANIM_PASS_RIGHT);
                    }
                    SoundMgr_PlaySE_Positional(SE_TIME_BOMB_SET, self->position);
                }
                if (self->sprite.state == SPRITE_ANIM_DONE) {
                    self->StartSpriteAnim(JIGENANIM_DRIVER_IDLE);
                }
            }
            if ((self->kind == ITEM_JIGEN_BAKUDAN_SMALL || self->kind == ITEM_JIGEN_BAKUDAN_BIG) &&
                work->timers[0] < 300) {
                Blink(self, work);
            }
            break;
        }
        }
        break;
    }
    }
}

static void BeginImpact(ItemObject *self, ItemWorkCommon *work, float brightness)
{
    work->timers[0] = 0;
    Vec3_Set(&self->sprite.color, brightness, brightness, brightness);
}

/* The end of the four kinds without a bang: falls (off the kart it rode, if
 * any), tumbling, and fades out after 10 frames, at once on the time-out. The
 * ground and sound positions are passed by value. */
void Item_JigenBakudan_FallAndFade(ItemObject *self, ItemWorkCommon *work)
{
    Vec initialTranslation;
    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        if (self->mode != ITEM_REACT_TIMEOUT) work->timers[1] = 10;
        else work->timers[1] = 0;
        if (self->mode == ITEM_REACT_TIMEOUT) self->velocity.y = 0.0f;
        if (work->target) {
            self->Stop();
            Item_SetOffsetFromKart(self, work->target, work->anchor, initialTranslation);
            Vec3_Set(&work->vel, 0.0f, 2.0f, 0.0f);
            SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
        }
        BeginImpact(self, work, 1.0f);
        ++self->step;
        break;
    case ITEM_STEP_RUN:
    default:
        break;
    }
    if (work->timers[1] == 0 && self->FadeStep(0.05f)) {
        self->Finish();
        return;
    }
    if (!work->target) {
        float groundY;
        self->FallUnlessTimeout(-0.1f);
        self->FollowGround(groundY, work->groundY);
    } else {
        Vec currentTranslation;
        work->vel.y += -0.1f;
        self->MoveWithKart(work, &currentTranslation);
    }
    Angle_TurnBy(self->rotation.x, -3.0f);
    switch (self->mode) {
    case ITEM_REACT_FELL: Angle_TurnBy(self->rotation.x, 3.0f); break;
    case ITEM_REACT_HIT_KART: Angle_TurnBackBy(self->rotation.x, 3.0f); break;
    case ITEM_REACT_TIMEOUT: default: break;
    }
    EaseToKindScale(self);
}

/* Goes off where it is and is gone: the small bomb explodes in place, the
 * big one spawns ITEM_BOMB_EXPLOSION; a virus puffs smoke (SE_ITEM_BURST), or
 * when aliased explodes like the small bomb and hits its kart. */
void Item_JigenBakudan_GoOff(ItemObject *self, ItemWorkCommon *work)
{
    switch (self->kind) {
    case ITEM_JIGEN_BAKUDAN_SMALL: {
        SpawnSmallExplosion(self, work);
        break;
    }
    case ITEM_JIGEN_BAKUDAN_BIG: {
        self->LeaveHit(ITEM_BOMB_EXPLOSION, *work);
        break;
    }
    case ITEM_HANDLE_KIN: case ITEM_MEMAI_KIN:
        if (work->aliased == 0) {
            Item_SmokeBurst(3, self, -60.0f, 0.0f, SMOKE_SMALL, SMOKE_SIRATAMA, work, 0.5f, 0.5f, 1.0f);
            SoundMgr_PlaySE_Positional(SE_ITEM_BURST, self->position);
        } else {
            SpawnSmallExplosion(self, work);
            if (work->target && work->target->GetItemCollision() == ITEMCOLL_HIT) {
                ItemObject hit;
                memset(&hit, 0, sizeof(hit));
                hit.kind = ITEM_JIGEN_BAKUDAN_SMALL;
                hit.common.driver = work->driver;
                hit.DispatchHit(0, &self->position, work->target);
            }
        }
        break;
    }
    self->Finish();
}

static void JigenBakudanItem_TetherToKart(ItemObject *self, ItemWorkCommon *work)
{
    self->ReturnToOwner(&work->angle, &work->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Pushed by a kart: it stays beside that kart, spinning, and fades out
 * once its timer (30) runs out (ItemObject::OrbitAnchorKart). */
static void JigenBakudanItem_OrbitBack(ItemObject *self, ItemWorkCommon *work)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->BeginOrbitHitterFor(&work->anchor, &work->timers[0], 30);
        ++self->step;
        break;
    case ITEM_STEP_RUN: break;
    }
    self->EaseScale(1.0f);
    if (self->OrbitAnchorKart(&work->anchor, work->timers[0], DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f))) {
        self->Finish();
        return;
    }
    EaseToKindScale(self);
}
