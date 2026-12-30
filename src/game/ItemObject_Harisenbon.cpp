/* 0x800E5380..0x800E69E8: the harisenbon item (ITEM_HARISENBON,
 * it_c_04_harisenbon_A..C.dat). */
#include "game/DegToRad.h"
#include "game/ItemPlaceInline.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemReactInline.h"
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
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"
#include "game/DrawEffectFreeInline.h"

/* The animations of the porcupine fish's model. */
enum HarisenbonAnim {
    HARISENANIM_HELD = 0,
    HARISENANIM_WIND_UP = 1,
    HARISENANIM_PUFF_UP = 2,
    HARISENANIM_FLY = 3,
    HARISENANIM_FALL = 4,
    HARISENANIM_PLANTED = 5
};

/* Scale curves of the two child parts (.data). */
HarisenbonScaleKey g_harisenbonScaleKeys[2] = {
    { { 0.0f, 10.0f, 14.0f, 24.0f }, { 0.85f, 0.43f, 1.3f, 1.0f } },
    { { 0.0f, 12.0f, 18.0f, 28.0f }, { 0.85f, 0.4f, 1.25f, 1.0f } },
};

/* Defined below. */
static void Harisenbon_OrbitBack(ItemObject *self, HarisenbonWork *work);
static void Harisenbon_TetherToKart(ItemObject *self, HarisenbonWork *work);
void ItemObject_Harisenbon_BoundToVictimTick(ItemObject *self, HarisenbonWork *work);
void ItemObject_Harisenbon_Tick_HeldAndHoming(ItemObject *self, HarisenbonWork *work);

/* Fades out once the fade delay is up; unless it timed out, it falls,
 * follows the ground and tumbles (backwards when hit by an item, forwards
 * when it fell). */
static void Harisenbon_FallAndFade(ItemObject *self, HarisenbonWork *work) {
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        self->SetFadeDelay(&work->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        if (self->FadeStep(0.05f)) {
            self->Finish();
            return;
        }
    }
    self->EaseScale(1.0f);
    if (self->mode == ITEM_REACT_TIMEOUT) {
        return;
    }
    if (ItemObject_GetGroundTypeAt(self->position, &groundY)) {
        self->RideGround(groundY, work->groundY);
    }
    self->velocity.y += -0.1f;
    switch (self->mode) {
    case ITEM_REACT_ITEM_HIT:
        Angle_TurnBackBy(self->rotation.x, 3.0f);
        break;
    case ITEM_REACT_FELL:
        Angle_TurnBy(self->rotation.x, 3.0f);
        break;
    }
}

/* Harisenbon (it_c_04_harisenbon_A) with its two child parts (harisenbon_B
 * and _C). ITEM_STATE_ACTIVE runs ItemObject_Harisenbon_Tick_HeldAndHoming;
 * ITEM_STATE_REACT plays the ending picked by the ItemReaction in mode
 * (orbit the bound kart, tether back, fall and fade out). Every frame the
 * children follow the parent's null joint, scaled by a keyframe curve of
 * the parent's animation. */
void Item_Tick_Harisenbon(ItemObject *self) {
    float m[4][4];
    HarisenbonWork *work = (HarisenbonWork *)(self->work);
    int i;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_C_04_HARISENBON_A);
        self->sprite.flags = SPRITE_OWN_ANIM;
        for (i = 0; i < 2; i++) {
            work->children[i] = ItemObject_AllocFromPool(Item_Tick_Null);
            if (work->children[i] != 0) {
                if (i == 0) {
                    work->children[i]->sprite.Init(ITEMMODEL_IT_C_04_HARISENBON_B);
                } else {
                    work->children[i]->sprite.Init(ITEMMODEL_IT_C_04_HARISENBON_C);
                }
                work->children[i]->sprite.flags = SPRITE_OWN_ANIM;
                work->children[i]->sprite.SetMatrixSourceEnabled(1);
                work->children[i]->sprite.animated = 0;
            }
        }
        self->StartActiveWithPriority(ITEMPRI_MEDIUM);
    case ITEM_STATE_ACTIVE:
        ItemObject_Harisenbon_Tick_HeldAndHoming(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            ItemObject_Harisenbon_BoundToVictimTick(self, work);
            break;
        case ITEM_REACT_TETHER:
            Harisenbon_TetherToKart(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            Harisenbon_FallAndFade(self, work);
            break;
        case ITEM_REACT_PUSHED:
            Harisenbon_OrbitBack(self, work);
            break;
        case ITEM_REACT_FELL:
            Harisenbon_FallAndFade(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            Harisenbon_FallAndFade(self, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        for (i = 0; i < 2; i++) {
            work->children[i]->FreeToPool();
            work->children[i] = 0;
        }
        self->Dispose();
        return;
    }

    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    self->sprite.TickAnim();
    JointByName_GetMatrix4x4Transposed(m, &self->sprite, "item_null_joint_joint");
    for (i = 0; i < 2; i++) {
        if (work->children[i] != 0) {
            work->children[i]->sprite.animated = self->sprite.animated;
            if (work->children[i]->sprite.animated) {
                float scaled[4][4];
                HarisenbonScaleKey *k = &g_harisenbonScaleKeys[i];
                float size = 1.0f;
                switch (self->sprite.anim) {
                case HARISENANIM_HELD:
                case HARISENANIM_WIND_UP:
                    size = k->v[0];
                    break;
                case HARISENANIM_PUFF_UP:
                    if (self->sprite.frame <= k->t[0]) {
                        size = k->v[0];
                    } else if (k->t[3] <= self->sprite.frame) {
                        size = k->v[3];
                    } else {
                        for (int j = 0; j < 3; j++) {
                            if (k->t[j] <= self->sprite.frame && self->sprite.frame <= k->t[j + 1]) {
                                size = (self->sprite.frame - k->t[j]) *
                                        ((k->v[j + 1] - k->v[j]) / (k->t[j + 1] - k->t[j])) +
                                    k->v[j];
                            }
                        }
                    }
                    break;
                default:
                    size = k->v[3];
                    break;
                }
                size *= 1.2f;
                Matrix4_Identity(scaled);
                Mtx44_Scale_Uniform(size, scaled, scaled);
                Matrix4_Multiply(scaled, scaled, m);
                work->children[i]->sprite.SetMatrix(scaled);
                Vec3_Copy(&work->children[i]->position, &self->position);
                work->children[i]->scale = self->scale;
                work->children[i]->sprite.alpha = self->sprite.alpha;
                work->children[i]->sprite.TickAnim();
            }
        }
    }
    Timers_Tick(work->timers);
}

/* The sub steps of the thrown harisenbon (ITEM_STEP_THROWN; 0 is
 * ITEM_STEP_SETUP), kept beside work->phase. */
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

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, HarisenbonWork *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->ShowOnHand(HARISENANIM_HELD);
        self->subStep++;
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(work->driver, 0.0f, DEG_TO_RAD(-30.0f), 0.7f);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->Throw(&work->launch, 5.0f, 0.0f, &work->anchor);
            break;
        case ITEM_LAUNCH_DISCARD:
            self->Discard(&work->launch);
            break;
        default:
            work->driver->GetJointTranslation(KARTJOINT_HAND, &work->anchor);
        }
    }
}

/* Stuck in the ground for 900 frames under a ring of stars. */
static inline void TickPlanted(ItemObject *self, HarisenbonWork *work) {
    switch (self->mode) {
    case ITEM_STEP_SETUP:
        work->timers[0] = 900;
        work->phase = HARISENBON_PHASE_PLANTED;
        self->AddHitEntry();
        work->smoke = DrawEffect_SpawnDirect(Effect_StarRing_Update);
        if (work->smoke != 0) {
            Vec3_Copy(&work->smoke->pos, &self->position);
        }
        self->mode++;
    case ITEM_STEP_RUN:
        if (self->sprite.state == SPRITE_ANIM_DONE) {
            self->StartSpriteAnim(HARISENANIM_PLANTED);
        }
        break;
    }
}

/* Puffs up, then lunges at its target until its time is over. */
static inline void Chase(ItemObject *self, HarisenbonWork *work) {
    switch (self->sprite.anim) {
    case HARISENANIM_WIND_UP:
        if (self->sprite.state == SPRITE_ANIM_DONE) {
            self->StartSpriteAnim(HARISENANIM_PUFF_UP);
        }
        break;
    case HARISENANIM_PUFF_UP:
        if (self->sprite.state == SPRITE_ANIM_DONE) {
            self->StartSpriteAnim(HARISENANIM_FLY);
            work->phase = HARISENBON_PHASE_LUNGING;
        }
        break;
    }
    self->HomingScanAndSteer(&self->rotation.y, 0);
    if (work->phase == HARISENBON_PHASE_LUNGING) {
        self->AccelClampVelocity((g_ccClass == CCCLASS_50) ? 17.0f : 22.0f,
                                (g_ccClass == CCCLASS_50) ? 1.0f : 2.0f);
        RaceVoice_OnItemMove(&self->position);
    }
    if (work->timers[0] == 0) {
        self->SetSubStep(HARISENBON_FALL);
    }
}

/* Harisenbon held in the character's hand, then thrown. Thrown it homes in
 * and lunges; work->phase is its phase (0 thrown, 1 lunging, 2 falling, 3
 * planted with a smoke ring). Hits steal or knock the target per the
 * ItemCollision result, walls bounce it, and a planted one ends when its hit
 * entry expires. */
void ItemObject_Harisenbon_Tick_HeldAndHoming(ItemObject *self, HarisenbonWork *work) {
    Vec normal;
    int landed;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_HELD:
        TickHeld(self, work);
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->HitOnWithShadow();
            self->sprite.SetAnim(HARISENANIM_WIND_UP);
            self->sprite.SetSpeed(2.0f);
            ItemObject_GetGroundTypeAt(self->position, &work->height);
            work->height = self->position.y - work->height;
            Timers_Start(work->timers, 300);
            work->phase = HARISENBON_PHASE_THROWN;
            self->NextSubStep();
        case HARISENBON_HOMING:
            Chase(self, work);
            break;
        case HARISENBON_FALL:
            switch (self->mode) {
            case ITEM_STEP_SETUP:
                self->sprite.SetAnim(HARISENANIM_FALL);
                self->sprite.SetSpeed(2.0f);
                work->phase = HARISENBON_PHASE_FALLING;
                self->mode++;
            case ITEM_STEP_RUN:
                self->velocity.y += -0.1f;
                break;
            }
            break;
        case HARISENBON_PLANTED:
            TickPlanted(self, work);
            break;
        }

        self->EaseScale(1.0f);
        int result = self->CheckCollision();
        switch (result) {
        case ITEMCOLL_HIT:
            self->SayHit(work->driver);
        case ITEMCOLL_BLOCKED:
            if (result == ITEMCOLL_BLOCKED) {
                self->SayBlocked(work->driver);
            }
        case ITEMCOLL_DEFLECTED:
            if (result == ITEMCOLL_DEFLECTED) {
                self->SayDeflected(work->driver);
            }
            if ((work->phase == HARISENBON_PHASE_THROWN || work->phase == HARISENBON_PHASE_LUNGING) && result == ITEMCOLL_DEFLECTED) {
                work->homing = 0;
                Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                                self->position, self->velocity);
                self->FlyFreeFor(&work->timers[1], 5);
                break;
            }
            self->HitOffKeepTarget(&work->target);
            SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
            DrawEffect_FinishAndClear(&work->smoke);
            if (work->phase == HARISENBON_PHASE_THROWN || work->phase == HARISENBON_PHASE_LUNGING) {
                work->rebound = 1;
            } else {
                work->rebound = 0;
            }
            Item_NoteDirectHit(&work->phase, result);
            self->React(ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_HELD:
            self->ReportHitKeepTarget(&work->driver, &work->target);
            DrawEffect_FinishAndClear(&work->smoke);
            self->React(ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        self->BackOnTrackAfter(work->timers[1]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            DrawEffect_FinishAndClear(&work->smoke);
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
                self->KnockUp(0.2f);
                self->React(ITEM_REACT_ITEM_HIT);
            } else {
                self->React(ITEM_REACT_PUSHED);
            }
            return;
        }
        if (work->phase != HARISENBON_PHASE_PLANTED && self->CheckWallCollision(&normal) != 0) {
            Item_BounceOffWall(0.2f, 0.0f, self, normal, SE_ITEM_HIT, HITFX_MEDIUM);
            if (work->phase == HARISENBON_PHASE_THROWN || work->phase == HARISENBON_PHASE_LUNGING) {
                self->SetSubStep(HARISENBON_FALL);
                return;
            }
        }
        if (work->phase != HARISENBON_PHASE_PLANTED) {
            if (work->phase == HARISENBON_PHASE_THROWN || work->phase == HARISENBON_PHASE_LUNGING) {
                result = Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &work->height);
            } else {
                result = self->AdvanceFallingDrop(0.0f, &landed, 0);
                if (landed != 0) {
                    DrawEffect_ItemHitBurst_Spawn(self->position, self->velocity, HITFX_MEDIUM);
                    self->velocity.x *= 0.8f;
                    self->velocity.y *= -0.3f;
                    self->velocity.z *= 0.8f;
                    if (Vec3_Magnitude(&self->velocity) < 1.0f) {
                        self->Stop();
                        self->SetSubStep(HARISENBON_PLANTED);
                        return;
                    }
                }
            }
            if (result == ITEMCOLL_NONE && work->phase != HARISENBON_PHASE_THROWN) {
                self->HitOffAndReact(ITEM_REACT_FELL);
                return;
            }
        }
        if (work->phase == HARISENBON_PHASE_PLANTED) {
            if (self->RemoveHitEntry(work->timers[0])) {
                self->HitOff();
                DrawEffect_FinishAndClear(&work->smoke);
                self->SetState(ITEM_STATE_DONE);
                self->mode = ITEM_REACT_TIMEOUT;
            }
        }
        break;
    }
}

/* Per-frame motion of a harisenbon bound to a kart. It starts with a hit
 * rebound or from where it is on the kart (HARISENBON_BOUND_START), slides
 * along the bound direction (HARISENBON_BOUND_REBOUND), then bounces up
 * once and fades out (HARISENBON_BOUND_FALL_OFF). The world position is
 * always the kart position plus the stored offset. */
void ItemObject_Harisenbon_BoundToVictimTick(ItemObject *self, HarisenbonWork *work) {
    Vec kartPos;

    work->target->GetRootPosition(&kartPos);
    switch (self->step) {
    case HARISENBON_BOUND_START:
        if (work->rebound) {
            self->PrepareHitRebound(&work->offset, &work->vel, &work->timers[0]);
            self->SetStep(HARISENBON_BOUND_REBOUND);
        } else {
            Vec3_Copy(&work->vel, &self->velocity);
            self->Stop();
            Vec3_Subtract_DestFirst(&work->offset, &self->position, &kartPos);
            self->SetStep(HARISENBON_BOUND_FALL_OFF);
        }
        break;
    case HARISENBON_BOUND_REBOUND: {
        Vec3_AddNormalizedXZ(self, &work->offset, work->vel);
        if (work->timers[0] == 0) {
            self->SetStep(HARISENBON_BOUND_FALL_OFF);
        }
        break;
    }
    case HARISENBON_BOUND_FALL_OFF:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            if (work->phase) {
                self->DispatchHit(0, &self->position, work->target);
            }
            work->vel.y = 2.0f;
            work->vel.x *= 0.02f;
            work->vel.z *= 0.02f;
            work->timers[0] = 10;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        if (work->timers[0] == 0) {
            if (self->FadeStep(0.05f)) {
                self->Finish();
                return;
            }
        }
        work->vel.y += -0.1f;
        Vec3_Add_DestFirst(&work->offset, &work->offset, &work->vel);
        Angle_TurnBy(self->rotation.x, 3.0f);
        break;
    }
    Vec3_Add_DestFirst(&self->position, &kartPos, &work->offset);
    self->EaseScale(1.0f);
    self->HideInFirstPerson(work->target);
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void Harisenbon_TetherToKart(ItemObject *self, HarisenbonWork *work) {
    self->ReturnToOwnerStopAnim(&work->groundY, &work->tetherScale, 3, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Harisenbon_OrbitBack(ItemObject *self, HarisenbonWork *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->StopNoShadow();
        self->StartSpriteAnim(HARISENANIM_FLY);
        Vec3_Subtract_DestFirst(&work->anchor, &self->position, &self->hitBy->position);
        work->timers[0] = 30;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    self->EaseScale(1.0f);
    self->OrbitThenFinish(&work->anchor, work->timers[0], DEG_TO_RAD(30.0f), DEG_TO_RAD(15.0f));
}
