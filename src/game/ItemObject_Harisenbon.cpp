/* 0x800E5380..0x800E69E8: the harisenbon item (ITEM_HARISENBON,
 * it_c_04_harisenbon_A..C.dat). */
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemMotionInline.h"
#include "game/JointByName.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/DrawEffectAccess.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/HarisenbonWork.h"
#include "game/types/Vec.h"
#include "game/types/HarisenbonScaleKey.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"
#include "game/ItemFinish.h"
#include "game/types/SpriteSlot.h"
#include "game/ItemHitRegistry.h"
#include "game/DrawEffectSmokeFx.h"
#include "game/ItemAlias.h"
#include "game/types/DrawEffect.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/DrawEffectCallbacks.h"
#include "game/ItemTicks.h"

struct SpriteSlot;

/* Scale curves of the two child parts (.data). */
HarisenbonScaleKey g_harisenbonScaleKeys[2] = {
    { { 0.0f, 10.0f, 14.0f, 24.0f }, { 0.85f, 0.43f, 1.3f, 1.0f } },
    { { 0.0f, 12.0f, 18.0f, 28.0f }, { 0.85f, 0.4f, 1.25f, 1.0f } },
};

static void Harisenbon_OrbitBack(ItemObject *self, HarisenbonWork *sub);
static void Harisenbon_TetherToKart(ItemObject *self, HarisenbonWork *sub);
void ItemObject_Harisenbon_BoundToVictimTick(ItemObject *self, HarisenbonWork *w);
void ItemObject_Harisenbon_Tick_HeldAndHoming(ItemObject *self, HarisenbonWork *sub);

/* Fades out once the fade delay is up; unless it timed out, it falls,
 * follows the ground and tumbles (backwards when hit by an item, forwards
 * when it fell). */
static inline void Harisenbon_FallAndFade(ItemObject *self, HarisenbonWork *sub) {
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &sub->groundY, 0);
        Item_SetFadeDelay(self, &sub->timers[0]);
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
    Item_EaseScale(self, 1.0f);
    if (self->mode == ITEM_REACT_TIMEOUT) {
        return;
    }
    if (ItemObject_GetGroundTypeAt(self->position, &groundY, 0)) {
        self->position.y = self->position.y + (groundY - sub->groundY);
        sub->groundY = groundY;
    }
    self->velocity.y += -0.1f;
    switch (self->mode) {
    case ITEM_REACT_ITEM_HIT:
        self->rotation.x = Angle_Wrap(self->rotation.x - 0.052359864f);
        break;
    case ITEM_REACT_FELL:
        self->rotation.x = Angle_Wrap(0.052359864f + self->rotation.x);
        break;
    }
}

/* ItemObject_Tick_Harisenbon: harisenbon (it_c_04_harisenbon_A) with its two
 * child parts (harisenbon_B and _C). State 1 runs the hold/throw logic
 * (ItemObject_Harisenbon_Tick_HeldAndHoming); state 2 plays the ending
 * picked by the end code in 0xCB (orbit the bound kart, tether back, fall
 * and fade out). Every frame the children follow the parent's null joint,
 * scaled by a keyframe curve of the parent's animation. */
void ItemObject_Tick_Harisenbon(ItemObject *self) {
    float m[4][4];
    float s44[4][4];
    HarisenbonWork *sub = (HarisenbonWork *)(self->work);
    HarisenbonScaleKey *k;
    float s;
    int i;
    int j;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_C_04_HARISENBON_A);
        self->sprite.flags = 4;
        for (i = 0; i < 2; i++) {
            sub->children[i] = ItemObject_AllocFromPool(ItemObject_NullTick);
            if (sub->children[i] != 0) {
                if (i == 0) {
                    sub->children[i]->sprite.Init(ITEMMODEL_IT_C_04_HARISENBON_B);
                } else {
                    sub->children[i]->sprite.Init(ITEMMODEL_IT_C_04_HARISENBON_C);
                }
                sub->children[i]->sprite.flags = 4;
                sub->children[i]->sprite.SetMatrixSourceEnabled(1);
                sub->children[i]->sprite.animated = 0;
            }
        }
        Item_StartActiveWithPriority(self, 3);
    case ITEM_STATE_ACTIVE:
        ItemObject_Harisenbon_Tick_HeldAndHoming(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            ItemObject_Harisenbon_BoundToVictimTick(self, sub);
            break;
        case ITEM_REACT_TETHER:
            Harisenbon_TetherToKart(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Harisenbon_FallAndFade(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            Harisenbon_OrbitBack(self, sub);
            break;
        case ITEM_REACT_FELL:
            Harisenbon_FallAndFade(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            Harisenbon_FallAndFade(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        for (i = 0; i < 2; i++) {
            ItemObject_FreeToPool(sub->children[i]);
            sub->children[i] = 0;
        }
        Item_Dispose(self);
        return;
    }

    Item_Move(self);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    self->sprite.TickAnim();
    JointByName_GetMatrix4x4Transposed(m, &self->sprite, "item_null_joint_joint");
    for (i = 0; i < 2; i++) {
        if (sub->children[i] != 0) {
            sub->children[i]->sprite.animated = self->sprite.animated;
            if (sub->children[i]->sprite.animated) {
                k = &g_harisenbonScaleKeys[i];
                s = 1.0f;
                switch (self->sprite.anim) {
                case 0:
                case 1:
                    s = k->v[0];
                    break;
                case 2:
                    if (self->sprite.frame <= k->t[0]) {
                        s = k->v[0];
                    } else if (k->t[3] <= self->sprite.frame) {
                        s = k->v[3];
                    } else {
                        for (j = 0; j < 3; j++) {
                            if (k->t[j] <= self->sprite.frame && self->sprite.frame <= k->t[j + 1]) {
                                s = (self->sprite.frame - k->t[j]) *
                                        ((k->v[j + 1] - k->v[j]) / (k->t[j + 1] - k->t[j])) +
                                    k->v[j];
                            }
                        }
                    }
                    break;
                default:
                    s = k->v[3];
                    break;
                }
                s *= 1.2f;
                Matrix4_Identity(s44);
                Mtx44_Scale_Uniform(s, s44, s44);
                Matrix4_Multiply(s44, s44, m);
                Mtx_TransposeFromMtx44(sub->children[i]->sprite.matrix, s44);
                Vec3_Copy(&sub->children[i]->position, &self->position);
                sub->children[i]->scale = self->scale;
                sub->children[i]->sprite.alpha = self->sprite.alpha;
                sub->children[i]->sprite.TickAnim();
            }
        }
    }
    ItemObject_TickTimers(sub->timers);
}

/* The steps of the harisenbon's active state (0 is ITEM_STEP_SETUP) and of
 * the thrown one; the thrown sub steps keep sub->phase beside them. */
enum HarisenbonStep {
    HARISENBON_HELD = 1,
    HARISENBON_THROWN = 2
};
enum HarisenbonThrownSubStep {
    HARISENBON_HOMING = 1,  /* homes in, lunging once its run-up animation ends */
    HARISENBON_FALL = 2,    /* after 300 frames or a wall: drops and bounces */
    HARISENBON_PLANTED = 3  /* at rest with a star ring until its hit entry goes */
};
/* The steps of a harisenbon stuck to the kart it hit. */
enum HarisenbonBoundStep {
    HARISENBON_BOUND_START = 0,
    HARISENBON_BOUND_REBOUND = 1, /* slides off along the hit for a while */
    HARISENBON_BOUND_FALL_OFF = 2 /* hops up and fades out after 10 frames */
};

/* ItemObject_Harisenbon_Tick_HeldAndHoming (0x800E55E4): harisenbon
 * held in the character's hand, then thrown. Thrown it homes in and lunges;
 * sub->phase is its phase (0 thrown, 1 lunging, 2 falling, 3 planted with a
 * smoke ring). Hits steal or knock the target per the ItemCollision result,
 * walls bounce it, and a planted one ends when its hit entry expires. */
void ItemObject_Harisenbon_Tick_HeldAndHoming(ItemObject *self, HarisenbonWork *sub) {
    Vec normal;
    int landed;
    int res;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(self);
    case HARISENBON_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.SetMatrixSourceEnabled(1);
            Item_StartSpriteAnim(self, 0);
            Item_BeginFadeIn(self);
            self->subStep++;
        case ITEM_STEP_RUN:
            Item_BuildLocalTransformFromHandJoint(0.0f, -0.5235987f, 0.7f, self, 1);
            Item_HideInFirstPerson(self, sub->driver);
            switch (sub->launch) {
            case 1:
                Item_Throw(self, &sub->launch, 5.0f, 0.0f, &sub->u34.anchor);
                break;
            case 2:
                Item_Discard(self, &sub->launch);
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&sub->u34.anchor, KartDriver_GetJointByIdx(sub->driver, 12));
            }
        }
        break;
    case HARISENBON_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(self);
            self->sprite.SetAnim(1, 0.0f);
            self->sprite.SetSpeed(2.0f);
            ItemObject_GetGroundTypeAt(self->position, &sub->u18.height, 0);
            sub->u18.height = self->position.y - sub->u18.height;
            sub->timers[0] = 300;
            sub->timers[1] = 0;
            sub->phase = 0;
            self->subStep++;
            self->mode = 0;
        case HARISENBON_HOMING:
            switch (self->sprite.anim) {
            case 1:
                if (self->sprite.state == SPRITE_ANIM_DONE) {
                    Item_StartSpriteAnim(self, 2);
                }
                break;
            case 2:
                if (self->sprite.state == SPRITE_ANIM_DONE) {
                    Item_StartSpriteAnim(self, 3);
                    sub->phase = 1;
                }
                break;
            }
            Item_HomingScanAndSteer(self, &self->rotation.y, 0);
            if (sub->phase == 1) {
                Item_AccelClampVelocity(self, (g_ccClass == CCCLASS_50) ? 17.0f : 22.0f,
                                        (g_ccClass == CCCLASS_50) ? 1.0f : 2.0f);
                RaceVoice_OnItemMove(&self->position);
            }
            if (sub->timers[0] == 0) {
                self->subStep = HARISENBON_FALL;
                self->mode = 0;
            }
            break;
        case HARISENBON_FALL:
            switch (self->mode) {
            case 0:
                self->sprite.SetAnim(4, 0.0f);
                self->sprite.SetSpeed(2.0f);
                sub->phase = 2;
                self->mode++;
            case 1:
                self->velocity.y += -0.1f;
                break;
            }
            break;
        case HARISENBON_PLANTED:
            switch (self->mode) {
            case 0:
                sub->timers[0] = 900;
                sub->phase = 3;
                ItemHitRegistry_AddEntry(self);
                sub->smoke = DrawEffect_SpawnDirect(Effect_StarRing_Update);
                if (sub->smoke != 0) {
                    Vec3_Copy(&sub->smoke->pos, &self->position);
                }
                self->mode++;
            case 1:
                if (self->sprite.state == SPRITE_ANIM_DONE) {
                    Item_StartSpriteAnim(self, 5);
                }
                break;
            }
            break;
        }

        Item_EaseScale(self, 1.0f);
        res = ItemCollision_Check(self);
        switch (res) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), 0);
        case ITEMCOLL_BLOCKED:
            if (res == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
        case ITEMCOLL_DEFLECTED:
            if (res == ITEMCOLL_DEFLECTED) {
                RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
            }
            if ((sub->phase == 0 || sub->phase == 1) && res == ITEMCOLL_DEFLECTED) {
                sub->homing = 0;
                Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                                self->position, self->velocity);
                Item_FlyFreeFor(self, &sub->timers[1], 5);
                break;
            }
            Item_HitOffKeepTarget(self, &sub->target);
            SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
            if (sub->smoke != 0) {
                sub->smoke->finished = 1;
            }
            sub->smoke = 0;
            if (sub->phase == 0 || sub->phase == 1) {
                sub->rebound = 1;
            } else {
                sub->rebound = 0;
            }
            if (res == ITEMCOLL_HIT) {
                sub->phase = 1;
            } else {
                sub->phase = 0;
            }
            Item_React(self, ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_HELD:
            Item_ReportHitKeepTarget(self, &sub->driver, &sub->target);
            if (sub->smoke != 0) {
                sub->smoke->finished = 1;
            }
            sub->smoke = 0;
            Item_React(self, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (sub->timers[1] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((int)self->hitState == ITEMHIT_HIT) {
            Item_HitOff(self);
            if (sub->smoke != 0) {
                sub->smoke->finished = 1;
            }
            sub->smoke = 0;
            if ((int)self->hitSource == ITEMHIT_SRC_ITEM) {
                SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
                Item_KnockUp(self, 0.2f);
                Item_React(self, ITEM_REACT_ITEM_HIT);
            } else {
                Item_React(self, ITEM_REACT_PUSHED);
            }
            return;
        }
        if (sub->phase != 3 && Item_CheckWallCollision(self, &normal, 0) != 0) {
            Item_BounceOffWall(0.2f, 0.0f, self, normal, 0xCB, 2);
            if (sub->phase == 0 || sub->phase == 1) {
                self->subStep = HARISENBON_FALL;
                self->mode = 0;
                return;
            }
        }
        if (sub->phase != 3) {
            if (sub->phase == 0 || sub->phase == 1) {
                res = Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &sub->u18.height);
            } else {
                res = Item_AdvanceFallingDrop(self, 0.0f, &landed, 0);
                if (landed != 0) {
                    Vec vel = self->velocity;
                    DrawEffect_ItemHitBurst_Spawn(self->position, vel, 2);
                    self->velocity.x *= 0.8f;
                    self->velocity.y *= -0.3f;
                    self->velocity.z *= 0.8f;
                    if (Vec3_Magnitude(&self->velocity) < 1.0f) {
                        Item_Stop(self);
                        self->subStep = HARISENBON_PLANTED;
                        self->mode = 0;
                        return;
                    }
                }
            }
            if (res == ITEMCOLL_NONE && sub->phase != 0) {
                Item_HitOffAndReact(self, ITEM_REACT_FELL);
                return;
            }
        }
        if (sub->phase == 3) {
            if (ItemHitRegistry_RemoveEntry(self, sub->timers[0], 0)) {
                Item_HitOff(self);
                if (sub->smoke != 0) {
                    sub->smoke->finished = 1;
                }
                sub->smoke = 0;
                Item_SetState(self, ITEM_STATE_DONE);
                self->mode = ITEM_REACT_TIMEOUT;
            }
        }
        break;
    }
}

/* ItemObject_Harisenbon_BoundToVictimTick: per-frame motion of a harisenbon
 * bound to a kart. State 0 picks a hit rebound or captures the launch
 * offset, state 1 slides along the bound direction, state 2 bounces up once
 * and then fades out. The world position is always the kart position plus
 * the stored offset. */
void ItemObject_Harisenbon_BoundToVictimTick(ItemObject *self, HarisenbonWork *w) {
    Vec kartPos;

    Mtx44_GetTranslation_RowMajor(&kartPos, w->target->GetKartRootMtx());
    switch (self->step) {
    case HARISENBON_BOUND_START:
        if (w->rebound) {
            Item_PrepareHitRebound(self, &w->offset, &w->u34.vel, &w->timers[0]);
            self->step = HARISENBON_BOUND_REBOUND;
            self->subStep = 0;
        } else {
            Vec3_Copy(&w->u34.vel, &self->velocity);
            Item_Stop(self);
            Vec3_Subtract_DestFirst(&w->offset, &self->position, &kartPos);
            self->step = HARISENBON_BOUND_FALL_OFF;
            self->subStep = 0;
        }
        break;
    case HARISENBON_BOUND_REBOUND: {
        Vec3_AddNormalizedXZ(self, &w->offset, w->u34.vel);
        if (w->timers[0] == 0) {
            self->step = HARISENBON_BOUND_FALL_OFF;
            self->subStep = 0;
        }
        break;
    }
    case HARISENBON_BOUND_FALL_OFF:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            if (w->phase) {
                ItemHit_Dispatch(self, 0, &self->position, w->target);
            }
            w->u34.vel.y = 2.0f;
            w->u34.vel.x *= 0.02f;
            w->u34.vel.z *= 0.02f;
            w->timers[0] = 10;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        if (w->timers[0] == 0) {
            if (Item_FadeStep(self, 0.05f)) {
                Item_Finish(self);
                return;
            }
        }
        w->u34.vel.y += -0.1f;
        Vec3_Add_DestFirst(&w->offset, &w->offset, &w->u34.vel);
        self->rotation.x = Angle_Wrap(0.052359864f + self->rotation.x);
        break;
    }
    Vec3_Add_DestFirst(&self->position, &kartPos, &w->offset);
    Item_EaseScale(self, 1.0f);
    Item_HideInFirstPerson(self, w->target);
}

/* ITEMCOLL_HELD (never returned by ItemCollision_Check): shrinks into the
 * target's joint 13, and the target gets the item. */
static void Harisenbon_TetherToKart(ItemObject *self, HarisenbonWork *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StopNoShadow(self);
        Item_StartSpriteAnim(self, 3);
        sub->groundY = 0.0f;
        sub->u18.tetherScale = self->scale;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.087266445f, 0.087266445f, self, &sub->groundY) !=
        0) {
        Item_Finish(self);
    }
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Harisenbon_OrbitBack(ItemObject *self, HarisenbonWork *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StopNoShadow(self);
        Item_StartSpriteAnim(self, 3);
        Vec3_Subtract_DestFirst(&sub->u34.anchor, &self->position, &self->hitBy->position);
        sub->timers[0] = 30;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_EaseScale(self, 1.0f);
    if (Item_OrbitAnchorKart(self, &sub->u34.anchor, sub->timers[0], 0.5235987f, 0.26179934f) != 0) {
        Item_Finish(self);
    }
}
