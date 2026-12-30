/* The thrown kart parts (ITEM_KAKUKAKU_TIYA, ITEM_DEKATIBI_TIYA,
 * ITEM_ONBORO_HANDLE), which break into six pieces. */
#include "game/DegToRad.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemPlaceInline.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/types/DrawEffect.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ThrownItemWork.h"
#include "game/types/Vec.h"
#include "game/speed_curves.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"
#include "game/ItemObjectManager.h"
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectSpawn.h"
#include "game/ItemAlias.h"
#include "game/DrawEffectSmokeFx.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"
#include "game/DrawEffectScatter.h"
#include "game/ItemHitVoice.h"
#include "game/DrawEffectFreeInline.h"

/* The animations of the kart parts' models. */
enum KartPartAnim {
    PARTANIM_HELD = 0,
    PARTANIM_WIND_UP = 1,
    PARTANIM_FLY = 2
};

/* The part model's base scale; the anim keys below scale it per axis. */
struct KartPartScaleKeys {
    float t[12];
    float v[12];
};

/* Defined below. */
extern void Item_KartPart_HeldThrown(ItemObject *self, ThrownItemWork *work);

KartPartScaleKeys g_kartPartScaleKeys[3] = {
    { { 0.0f, 8.0f, 17.0f, 25.0f, 33.0f, 41.0f, 70.0f, 78.0f, 88.0f, 97.0f, 110.0f, 140.0f }, { 1.0f, 2.6036f, 1.5072f, 1.8807f, 1.6317f, 1.706f, 1.706f, 0.6193f, 1.0977f, 0.8751f, 0.999f, 1.0f } },
    { { 0.0f, 11.0f, 20.0f, 28.0f, 36.0f, 41.0f, 70.0f, 82.0f, 90.0f, 102.0f, 110.0f, 140.0f }, { 1.0f, 2.4396f, 1.381f, 1.7734f, 1.6317f, 1.6995f, 1.6995f, 0.5406f, 1.1039f, 0.8203f, 0.9998f, 1.0f } },
    { { 0.0f, 10.0f, 19.0f, 27.0f, 35.0f, 41.0f, 70.0f, 85.0f, 96.0f, 103.0f, 110.0f, 140.0f }, { 1.0f, 2.6036f, 1.381f, 1.8801f, 1.6317f, 1.7006f, 1.7006f, 0.5498f, 1.1018f, 0.8584f, 1.0002f, 1.0f } }
};

static void Item_KartPart_Explode(ItemObject *self, ThrownItemWork *work);
static void Item_KartPart_Whirl(ItemObject *self, ThrownItemWork *work);
static void Item_KartPart_TetherToKart(ItemObject *self, ThrownItemWork *work);
static void Item_KartPart_Rebound(ItemObject *self, ThrownItemWork *work);
static void Item_KartPart_GroundFade(ItemObject *self, ThrownItemWork *work);

/* Sets up the old steering wheel, the big and small tyre or the angular tyre,
 * with an effect that is told which one it is. */
static inline void Spawn(ItemObject *self, ThrownItemWork *work) {
    switch (self->kind) {
    case ITEM_ONBORO_HANDLE:
        self->sprite.Init(ITEMMODEL_IT_C_03_OLD_HANDLE);
        break;
    case ITEM_DEKATIBI_TIYA:
        self->sprite.Init(ITEMMODEL_IT_C_02_DEKACHIBI_TIRE);
        break;
    case ITEM_KAKUKAKU_TIYA:
        self->sprite.Init(ITEMMODEL_IT_C_01_KAKU_TIRE);
        break;
    }
    self->sprite.SetMatrixSourceEnabled(1);
    work->applyTransform = 1;
    self->sprite.flags = SPRITE_OWN_ANIM;
    self->hitPriority = ITEMPRI_LIGHT;
    self->hitState = ITEMHIT_OFF;
    work->frame = 0.0f;
    work->fx = DrawEffect_SpawnDirect(Effect_Kakukaku_SpawnChildren);
    if (work->fx != 0) {
        work->fx->variant = self->kind;
    }
    self->SetState(ITEM_STATE_ACTIVE);
}

/* The scale at this frame, between the two keys around it, times 0.7. */
static inline void GetWheelScale(float *out, KartPartScaleKeys *key, ThrownItemWork *work) {
    for (int k = 0; k < 11; k++) {
        if (key->t[k] <= work->frame && work->frame <= key->t[k + 1]) {
            *out = (work->frame - key->t[k]) * ((key->v[k + 1] - key->v[k]) / (key->t[k + 1] - key->t[k])) +
                   key->v[k];
            *out *= 0.7f;
        }
    }
}

/* The tyre swells and shrinks in a cycle of 70 frames (140 steps, two a frame),
 * but keeps its size while it winds up to fly. */
static inline void TickWheelFrame(ItemObject *self, ThrownItemWork *work) {
    if (self->sprite.anim != PARTANIM_WIND_UP) {
        work->frame += 2.0f;
        if (140.0f <= work->frame) {
            work->frame -= 140.0f;
        }
    } else {
        work->frame = 0.0f;
    }
}

/* A thrown kart part: held and thrown at its target; it rebounds off the kart
 * it hits, breaks up on an item or a wall, whirls round a tornado that catches
 * it, or falls and fades. Its effects (Effect_Kakukaku_SpawnChildren and, once
 * thrown, a glow trail) are placed at the part's joint. */
void Item_Tick_KartPart(ItemObject *self) {
    ThrownItemWork *work = (ThrownItemWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        Spawn(self, work);
    case ITEM_STATE_ACTIVE:
        Item_KartPart_HeldThrown(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_KartPart_Rebound(self, work);
            break;
        case ITEM_REACT_TETHER:
            Item_KartPart_TetherToKart(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_KartPart_Explode(self, work);
            break;
        case ITEM_REACT_TORNADO:
            Item_KartPart_Whirl(self, work);
            break;
        case ITEM_REACT_WALL:
            Item_KartPart_Explode(self, work);
            break;
        case ITEM_REACT_FELL:
            Item_KartPart_GroundFade(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_KartPart_GroundFade(self, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        DrawEffect_FinishAndClear(&work->fx);
        DrawEffect_FinishAndClear(&work->fx2);
        self->Dispose();
        return;
    }
    self->Move();
    if (work->applyTransform) {
        float m[4][4];
        Matrix4_FromScale(m, self->scale);
        Matrix4_RotateZXY(m, self->rotation);
        Mtx44_Translate(m, m, self->position);
        self->sprite.SetMatrix(m);
    }
    if (self->kind == ITEM_DEKATIBI_TIYA) {
        float base[4][4];
        float scaled[4][4];
        TickWheelFrame(self, work);
        float scale[3] = { 1.0f, 1.0f, 1.0f };
        for (int j = 0; j < 3; j++) {
            GetWheelScale(&scale[j], &g_kartPartScaleKeys[j], work);
        }
        self->Stretch(base, scaled, scale);
    }
    self->sprite.TickAnim();
    Vec jointPos;
    switch (self->kind) {
    case ITEM_ONBORO_HANDLE:
        JointByName_GetWorldPosition(&jointPos, &self->sprite, "handle_motion_4_motion_joint");
        break;
    case ITEM_DEKATIBI_TIYA:
        JointByName_GetWorldPosition(&jointPos, &self->sprite, "taiya_5_center_joint");
        break;
    case ITEM_KAKUKAKU_TIYA:
        JointByName_GetWorldPosition(&jointPos, &self->sprite, "kaku_taiya_motion_motion_joint");
        break;
    }
    if (work->fx != 0) {
        if (self->kind == ITEM_DEKATIBI_TIYA) {
            work->fx->work.ramp.t = work->frame / 140.0f;
        } else {
            work->fx->work.ramp.t += 1.0f / 140.0f;
            if (1.0f < work->fx->work.ramp.t) {
                work->fx->work.ramp.t -= 1.0f;
            }
        }
        if (self->sprite.animated) {
            work->fx->Kakukaku_FollowItem(jointPos, self->scale, self->sprite.alpha);
        } else {
            work->fx->Kakukaku_FollowItem(jointPos, self->scale, 0.0f);
        }
    }
    work->fx2->GlowTrail_FollowItem(jointPos, self->scale, self->sprite.alpha);
    Timers_Tick(work->timers);
}

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, ThrownItemWork *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        work->applyTransform = 0;
        self->sprite.SetAnim(PARTANIM_HELD);
        self->BeginFadeIn();
        self->subStep++;
    case ITEM_STEP_RUN:
        if (self->kind != ITEM_ONBORO_HANDLE) {
            Item_BuildLocalTransformFromHandJoint(3.0f, DEG_TO_RAD(-45.0f), 1.2f, self, ITEMHOLD_FADE_IN);
        } else {
            Item_BuildLocalTransformFromHandJoint(3.0f, DEG_TO_RAD(-15.0f), 1.2f, self, ITEMHOLD_FADE_IN);
        }
        self->HideInFirstPerson(work->driver);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->sprite.animated = 1;
            work->launch = 0;
            work->applyTransform = 1;
            self->Launch(5.0f, 0.0f, work->anchor);
            break;
        case ITEM_LAUNCH_DISCARD:
            work->launch = 0;
            self->sprite.alpha = 0.0f;
            self->SetState(ITEM_STATE_DONE);
            break;
        default:
            work->driver->GetJointTranslation(KARTJOINT_HAND, &work->anchor);
            break;
        }
        break;
    }
}

/* In the hand until thrown or dropped, then rolls at its target and turns
 * into the reaction its collision gives. */
void Item_KartPart_HeldThrown(ItemObject *self, ThrownItemWork *work) {
    int hit;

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
            ItemObject_GetGroundTypeAt(self->position, &work->groundY);
            work->groundY = self->position.y - work->groundY;
            Timers_Start(work->timers, 300);
            self->sprite.SetAnim(PARTANIM_WIND_UP);
            work->fx2 = DrawEffect_SpawnDirect(Effect_GlowTrail_Update);
            work->fx2->GlowTrail_SetVariantAndColor(GLOWTRAIL_BLUR, 0.5f, 0.0f, 0.8f);
            self->subStep++;
        case ITEM_CHASE_WIND_UP:
            if (self->sprite.state == SPRITE_ANIM_DONE) {
                self->sprite.SetAnim(PARTANIM_FLY);
                self->subStep++;
            }
            break;
        case ITEM_CHASE_RUN:
            self->RunOn();
            break;
        }
        self->HomingScanAndSteer(&self->rotation.y, 0);
        self->EaseScale(2.0f);
        hit = self->CheckCollision();
        switch (hit) {
        case ITEMCOLL_HIT:
            self->SayHit(work->driver);
        case ITEMCOLL_BLOCKED:
            self->SayIfBlocked(work, hit);
            self->EndHit(&work->target, &work->directHit, hit);
            self->React(ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_DEFLECTED:
            self->SayDeflected(work->driver);
            work->homing = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            self->FlyFreeFor(&work->timers[1], 5);
            break;
        case ITEMCOLL_HELD:
            self->TetherToKart(work);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        self->BackOnTrackAfter(work->timers[1]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            self->ReactToHit();
            return;
        }
        if (self->CheckWallCollision()) {
            self->StopAndReact(ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &work->groundY) && self->subStep == ITEM_CHASE_RUN) {
            self->HitOffAndReact(ITEM_REACT_FELL);
            return;
        }
        self->TimeOutChase(work->timers[0]);
        break;
    }
}

/* Off the course or out of time: falls (not on a time-out) and fades. */
static void Item_KartPart_GroundFade(ItemObject *self, ThrownItemWork *work) {
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        self->BeginFallFade(&work->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0 && self->FadeStep(0.05f)) {
        self->sprite.alpha = 0.0f;
        self->SetState(ITEM_STATE_DONE);
        return;
    }
    self->FallUnlessTimeout(-0.1f);
    if (ItemObject_GetGroundTypeAt(self->position, &groundY)) {
        self->RideGround(groundY, work->groundY);
    }
    self->EaseScale(2.0f);
}

/* The part breaks into six puffs of smoke. pieceShapes says which row of
 * shapeScales each puff takes, by the kind of the part (steering wheel,
 * uneven tyres, angular tyre); row 0 is also the purple one. */
static inline void Item_KartPart_SpawnPieces(ItemObject *self, ThrownItemWork *work) {
    unsigned char pieceShapes[3][6] = { { 0, 0, 1, 1, 2, 2 }, { 0, 0, 1, 1, 1, 1 }, { 0, 0, 5, 5, 5, 5 } };
    Vec shapeScales[6] = { { 1.5f, 1.5f, 1.5f },
                       { 0.3f, 0.2f, 0.3f },
                       { 0.5f, 0.0f, 1.0f },
                       { 1.0f, 1.0f, 1.0f },
                       { 1.0f, 1.0f, 0.0f },
                       { 0.4f, 0.4f, 0.8f } };

    for (int i = 0; i < 6; i++) {
        DrawEffect *smoke = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
        if (smoke != 0) {
            unsigned char shape;
            smoke->ThrowFrom(&self->position, 0.6f, -180.0f, 180.0f);
            smoke->work.smoke.grows = 1;
            smoke->work.smoke.size = SMOKE_NORMAL;
            smoke->work.driver = work->target;
            switch (self->kind) {
            case ITEM_ONBORO_HANDLE:
                shape = pieceShapes[0][i];
                break;
            case ITEM_DEKATIBI_TIYA:
                shape = pieceShapes[1][i];
                break;
            case ITEM_KAKUKAKU_TIYA:
                shape = pieceShapes[2][i];
                break;
            }
            if (shape == 0) {
                smoke->work.smoke.kind = SMOKE_CURSE;
            } else {
                smoke->work.smoke.kind = SMOKE_WHITE;
            }
            Vec3_Copy(&smoke->work.offset, &shapeScales[shape]);
            smoke->work.smoke.shade = SMOKE_FULL;
        }
    }
    SoundMgr_PlaySE_Positional(SE_ITEM_BURST, self->position);
    self->SetState(ITEM_STATE_DONE);
}

static void Item_KartPart_Burst(ItemObject *self, ThrownItemWork *work) {
    self->sprite.animated = 0;
    Item_KartPart_SpawnPieces(self, work);
}

/* After a kart hit: bounces off that kart; if it struck it, hits it and fades,
 * else breaks up. */
static void Item_KartPart_Rebound(ItemObject *self, ThrownItemWork *work) {
    Vec kartPos;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->PrepareHitRebound(&work->offset, &work->anchor, &work->timers[0]);
        self->step++;
    case ITEM_REBOUND_SLIDE:
        Vec3_AddNormalizedXZ(self, &work->offset, work->anchor);
        if (work->timers[0] == 0) {
            if (work->directHit) {
                self->DispatchHit(0, &self->position, work->target);
            }
            if (work->directHit) {
                self->step++;
            } else {
                Item_KartPart_Burst(self, work);
                return;
            }
        }
        break;
    case ITEM_REBOUND_FADE:
        Vec3_Scale(0.9f, &work->offset, &work->offset);
        if (self->FadeStep(0.05f)) {
            self->Finish();
            return;
        }
        break;
    }
    Item_StayBesideKart(self, work->target, work->offset, kartPos);
    self->EaseScale(2.0f);
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void Item_KartPart_TetherToKart(ItemObject *self, ThrownItemWork *work) {
    self->ReturnToOwner(&work->groundY, &work->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Caught by a tornado (ITEM_REACT_TORNADO): whirls round it for 30 frames. */
static void Item_KartPart_Whirl(ItemObject *self, ThrownItemWork *work) {
    self->WhirlReaction(&work->anchor, &work->timers[0], 2.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}

static void Item_KartPart_Explode(ItemObject *self, ThrownItemWork *work) {
    Item_KartPart_Burst(self, work);
}
