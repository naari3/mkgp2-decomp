/* 0x80116120..0x801172D8: the gummy (ITEM_GUNYA_GUMMI,
 * it_w_05_gunya_gumi.dat). */
#include "game/DrawEffectCallbacks.h"
#include "game/ItemPlaceInline.h"
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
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
#include "game/types/BounceItemWork.h"
#include "game/types/Vec.h"
#include "game/types/AnimEntry.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"
#include "game/ItemFinish.h"
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectSpawn.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/SoundMgr_SE.h"
#include "game/types/math_fns.h"
#include "game/ItemAlias.h"
#include <dolphin/mtx.h>
#include "game/AnimState.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"
#include "game/ItemChaseInline.h"
#include "game/FloatStep.h"
#include "game/DrawEffectScatter.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"

/* The animations of the gummi's model that the item uses. */
enum GummiAnim {
    GUMMIANIM_HELD = 0,
    GUMMIANIM_BOUNCE = 1
};

/* The gunya gummi (ITEM_GUNYA_GUMMI, it_w_05_gunya_gumi.dat), a wobbly
 * jelly. Held in the hand, wobbling (g_gunyaGummiHeldAnim), then thrown and
 * homing for 300 frames (Item_GunyaGummi_Thrown); off a wall it bounces on
 * the spot (Item_GunyaGummi_BounceInPlace) until it lands or falls. A kart
 * it hits or that blocks it gets the hit as it bounces off
 * (Item_GunyaGummi_ReboundOffKart); an item, a wall, landing, a fall or the
 * end of its time squash it (Item_GunyaGummi_SquashOnLanding); pushed, it
 * circles the pusher. */

/* This unit's .data, 0x80421FE0..0x8042209C. */
int g_gunyaGummiHeldAnimCh8Keys[6] = { 0, 1, 12, 42, 60, -2 };
float g_gunyaGummiHeldAnimCh8Values[5] = { 0.6f, 0.55f, 0.33f, 1.15f, 0.6f };
int g_gunyaGummiHeldAnimCh9Keys[6] = { 0, 1, 15, 40, 60, -2 };
float g_gunyaGummiHeldAnimCh9Values[5] = { 0.8f, 0.86f, 1.16f, 0.4f, 0.8f };
int g_gunyaGummiHeldAnimCh10Keys[6] = { 0, 1, 21, 47, 60, -2 };
float g_gunyaGummiHeldAnimCh10Values[5] = { 0.56f, 0.56f, 0.88f, 0.36f, 0.56f };
AnimEntry g_gunyaGummiHeldAnim[7] = {
    { ANIMTRACK_KEYS, &g_gunyaGummiHeldAnimCh8Keys },
    { ANIMTRACK_SCALE_X, &g_gunyaGummiHeldAnimCh8Values },
    { ANIMTRACK_KEYS, &g_gunyaGummiHeldAnimCh9Keys },
    { ANIMTRACK_SCALE_Y, &g_gunyaGummiHeldAnimCh9Values },
    { ANIMTRACK_KEYS, &g_gunyaGummiHeldAnimCh10Keys },
    { ANIMTRACK_SCALE_Z, &g_gunyaGummiHeldAnimCh10Values },
    { ANIMTRACK_END, 0 }
};

/* Defined below. */
static void Item_GunyaGummi_OrbitBack(ItemObject *self, BounceItemWork *work);
void Item_GunyaGummi_SquashOnLanding(ItemObject *self, BounceItemWork *work);
void Item_GunyaGummi_ReboundOffKart(ItemObject *self, BounceItemWork *work);
void Item_GunyaGummi_BounceInPlace(ItemObject *self, BounceItemWork *work);
void Item_GunyaGummi_Thrown(ItemObject *self, BounceItemWork *work);
void Item_GunyaGummi_Held(ItemObject *self, BounceItemWork *work);

/* The gummy's active steps. */
enum GunyaStep {
    GUNYA_HELD = 0,
    GUNYA_THROWN = 1,
    GUNYA_BOUNCE = 2
};

/* What the end of the flight looks like, by its cause (self->mode). */
static inline void TickReact(ItemObject *self, BounceItemWork *work) {
    switch (self->mode) {
    case ITEM_REACT_HIT_KART:
        Item_GunyaGummi_ReboundOffKart(self, work);
        break;
    case ITEM_REACT_ITEM_HIT:
        Item_GunyaGummi_SquashOnLanding(self, work);
        break;
    case ITEM_REACT_PUSHED:
        Item_GunyaGummi_OrbitBack(self, work);
        break;
    case ITEM_REACT_FELL:
        Item_GunyaGummi_SquashOnLanding(self, work);
        break;
    case ITEM_REACT_TIMEOUT:
        Item_GunyaGummi_SquashOnLanding(self, work);
        break;
    case ITEM_REACT_WALL:
        Item_GunyaGummi_SquashOnLanding(self, work);
        break;
    case ITEM_REACT_LANDED:
        Item_GunyaGummi_SquashOnLanding(self, work);
        break;
    }
}

/* The gummy's states: thrown, then bouncing; it rebounds off the kart it
 * hits, circles a kart that pushes it, and else tips over flat and fades. */
void Item_Tick_GunyaGummi(ItemObject *self) {
    BounceItemWork *work = (BounceItemWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_W_05_GUNYA_GUMI);
        self->StartActiveWithPriority(ITEMPRI_LIGHT);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case GUNYA_HELD:
            Item_GunyaGummi_Held(self, work);
            break;
        case GUNYA_THROWN:
            Item_GunyaGummi_Thrown(self, work);
            break;
        case GUNYA_BOUNCE:
            Item_GunyaGummi_BounceInPlace(self, work);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        TickReact(self, work);
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    Timers_Tick(work->timers);
}

static inline void FreeAnim(BounceItemWork *work) {
    if (work->anim) {
        AnimStatePool_Free(work->anim);
    }
    work->anim = 0;
}

/* Item held in the driver's hand: spawn its scaling anim state, follow the
 * hand joint while held, and either launch it (phase 1) or drop it (phase
 * 2). */
void Item_GunyaGummi_Held(ItemObject *self, BounceItemWork *work) {
    Mtx44 scale;
    Mtx44 m;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.SetAnim(GUMMIANIM_HELD);
        self->sprite.SetMatrixSourceEnabled(1);
        work->anim = AnimStatePool_Alloc(g_gunyaGummiHeldAnim);
        work->anim->SetSpeed(1.5f);
        self->BeginFadeIn();
        self->subStep++;
    case ITEM_STEP_RUN:
        Item_BuildLocalTransformFromHandJoint(0.0f, DEG_TO_RAD(160.0f), 1.5f, self, ITEMHOLD_FADE_IN);
        if (work->anim) {
            float y;
            AnimState *const anim = work->anim;
            anim->Step();
            Matrix4_Identity(scale);
            float depth = anim->GetTotalScaleZ();
            y = anim->GetTotalScaleY();
            Mtx44_Scale_PerAxis(scale, scale, anim->GetTotalScaleX(), y, depth);
            self->GetMatrix44(m);
            Matrix4_Multiply(m, scale, m);
            self->sprite.SetMatrix(m);
        }
        self->HideInFirstPerson(work->driver);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->sprite.animated = 1;
            work->launch = 0;
            FreeAnim(work);
            self->DetachAndLaunch(5.0f, 0.0f, &work->anchor);
            self->NextStep();
            return;
        case ITEM_LAUNCH_DISCARD:
            work->launch = 0;
            FreeAnim(work);
            self->Finish();
            return;
        }
        break;
    }
    work->driver->GetJointTranslation(KARTJOINT_HAND, &work->anchor);
}

/* Flies at its target, bouncing off walls (SE_ITEM_HIT), and turns into the
 * reaction its collision gives. */
void Item_GunyaGummi_Thrown(ItemObject *self, BounceItemWork *work) {
    Vec wallResult;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->HitOnWithShadow();
        ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        work->groundY = self->position.y - work->groundY;
        Timers_Start(work->timers, 300);
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }
    self->ChaseKart(17.0f, 22.0f);
    self->EaseScale(2.0f);
    int collision = self->CheckCollision();
    switch (collision) {
    case ITEMCOLL_HIT:
        self->SayHit(work->driver);
    case ITEMCOLL_BLOCKED:
        self->EndKartHit(work, collision);
        return;
    case ITEMCOLL_DEFLECTED:
        self->SayDeflected(work->driver);
        work->homing = 0;
        Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                        self->velocity);
        self->FlyFreeFor(&work->timers[1], 5);
        break;
    case ITEMCOLL_NO_HIT:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    self->BackOnTrackAfter(work->timers[1]);
    if (self->hitState == ITEMHIT_HIT) {
        self->HitOff();
        if (self->hitSource == ITEMHIT_SRC_ITEM) {
            self->KnockUp(0.05f);
            SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
            self->React(ITEM_REACT_ITEM_HIT);
            return;
        }
        self->React(ITEM_REACT_PUSHED);
        return;
    }
    if (self->CheckWallCollision(&wallResult) != 0) {
        self->HitOff();
        Item_BounceOffWall(0.05f, 2.0f, self, wallResult, SE_ITEM_HIT, HITFX_MEDIUM);
        self->FaceVelocity();
        SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
        self->SetStep(GUNYA_BOUNCE);
        return;
    }
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &work->groundY) == 0) {
        self->HitOffAndReact(ITEM_REACT_FELL);
        return;
    }
    if (work->timers[0] != 0) {
        return;
    }
    self->HitOffAndReact(ITEM_REACT_TIMEOUT);
}

/* Bounces, wobbling in size, until it touches the ground (ITEM_REACT_LANDED,
 * leaving at speed 1.5 upwards) or there is none (ITEM_REACT_FELL). */
void Item_GunyaGummi_BounceInPlace(ItemObject *self, BounceItemWork *work) {
    Vec normal;
    float y;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.SetAnim(GUMMIANIM_BOUNCE);
        self->BeginTracking();
        self->sprite.castShadow = 1;
        work->timers[1] = 0;
        work->angle = 0.0f;
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }
    self->EaseScale(2.0f);
    self->velocity.y += -0.1f;
    self->scale /= 0.2f * sinf(work->angle) + 1.0f;
    Angle_TurnBy(work->angle, 20.0f);
    self->scale *= 0.1f * sinf(work->angle) + 1.0f;

    int hit = self->CheckCollision();
    switch (hit) {
    case ITEMCOLL_NONE:
        break;
    case ITEMCOLL_HIT:
    case ITEMCOLL_BLOCKED:
        self->EndHit(&work->target, &work->directHit, hit);
        self->React(ITEM_REACT_HIT_KART);
        return;
    case ITEMCOLL_DEFLECTED:
        work->homing = 0;
        Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                        self->velocity);
        self->FlyFreeFor(&work->timers[1], 5);
        break;
    case ITEMCOLL_NO_HIT:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    self->BackOnTrackAfter(work->timers[1]);
    if (self->CheckWallCollision(&normal)) {
        Item_BounceOffWall(0.05f, 2.0f, self, normal, SE_ITEM_HIT, HITFX_MEDIUM);
        self->FaceVelocity();
    }
    if (ItemObject_GetGroundTypeAt(self->position, &y)) {
        if (self->position.y < y) {
            self->position.y = y;
            self->velocity.y = 1.5f;
            ItemTracker_ReleaseLock(self);
            self->React(ITEM_REACT_LANDED);
        }
    } else {
        ItemTracker_ReleaseLock(self);
        self->React(ITEM_REACT_FELL);
    }
}

/* After a kart hit: hits that kart (SE_ITEM_BURST, a puff of smoke), bounces
 * off it and fades. */
void Item_GunyaGummi_ReboundOffKart(ItemObject *self, BounceItemWork *work) {
    Vec root;
    Vec kpos;

    work->target->GetRootPosition(&root);
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->PrepareHitRebound(&work->offset, &work->anchor, &work->timers[0]);
        self->step++;
    case ITEM_REBOUND_SLIDE:
        if (work->timers[0] == 0) {
            self->HitIfDirect(work);
            work->target->GetRootPosition(&kpos);
            for (int i = 0; i < 3; i++) {
                DrawEffect *smoke = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
                if (smoke) {
                    smoke->ThrowFrom(&kpos, 0.6f, -60.0f, 0.0f);
                    smoke->work.smoke.grows = 1;
                    smoke->work.smoke.size = SMOKE_LARGE;
                    smoke->work.driver = work->target;
                    smoke->work.smoke.kind = SMOKE_WHITE;
                    Vec3_Set(&smoke->work.offset, 1.0f, 0.0f, 0.5f);
                    smoke->work.smoke.shade = SMOKE_FULL;
                }
            }
            SoundMgr_PlaySE_Positional(SE_ITEM_BURST, self->position);
            self->step++;
        }
        break;
    case ITEM_REBOUND_FADE:
        if (self->FadeStep(0.1f)) {
            self->Finish();
            return;
        }
        break;
    }
    Vec3_AddNormalizedXZ(self, &work->offset, work->anchor);
    Vec3_Add_DestFirst(&self->position, &root, &work->offset);
    self->EaseScale(2.0f);
    self->HideInFirstPerson(work->target);
}

/* The steps of the squash (0 is ITEM_STEP_SETUP). */
enum GunyaSquashStep {
    GUNYA_TIP_OVER = 1, /* tips over flat as it falls */
    GUNYA_SQUASH = 2,   /* on the ground: squashes and fades */
    GUNYA_FALL_AWAY = 3 /* no ground under it: fades as it falls */
};

/* Tips over flat as it falls; on the ground it squashes and fades, with
 * no ground under it it fades as it falls. */
void Item_GunyaGummi_SquashOnLanding(ItemObject *self, BounceItemWork *work) {
    float m[4][4];
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->sprite.SetMatrixSourceEnabled(1);
        work->squash = 0.0f;
        self->step++;
    case GUNYA_TIP_OVER:
        self->velocity.y += -0.1f;
        Float_StepUp(&self->rotation.x, DEG_TO_RAD(2.0f), DEG_TO_RAD(90.0f));
        if (ItemObject_GetGroundTypeAt(self->position, &groundY)) {
            if (self->position.y < groundY) {
                self->rotation.x = DEG_TO_RAD(90.0f);
                self->position.y = 1.0f + groundY;
                self->Stop();
                self->step++;
            }
        } else {
            self->step = GUNYA_FALL_AWAY;
        }
        break;
    case GUNYA_SQUASH:
        Float_StepUp(&work->squash, 0.3f, 0.99f);
        if (self->FadeStep(0.05f)) {
            self->Finish();
            return;
        }
        break;
    case GUNYA_FALL_AWAY:
        self->velocity.y += -0.1f;
        Float_StepUp(&self->rotation.x, DEG_TO_RAD(2.0f), DEG_TO_RAD(90.0f));
        if (self->FadeStep(0.1f)) {
            self->Finish();
            return;
        }
        break;
    }
    self->EaseScale(2.0f);
    Matrix4_Identity(m);
    Mtx44_Scale_PerAxis(m, m, self->scale, self->scale, self->scale);
    Matrix4_PreMultiplyRotX(self->rotation.x, m, m);
    Mtx44_Scale_PerAxis(m, m, 1.0f + work->squash, 1.0f - work->squash, 1.0f + work->squash);
    Matrix4_PreMultiplyRotY(self->rotation.y, m, m);
    Mtx44_Translate(m, m, self->position);
    self->sprite.SetMatrix(m);
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_GunyaGummi_OrbitBack(ItemObject *self, BounceItemWork *work) {
    self->OrbitHitter(&work->anchor, &work->timers[0], 2.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}
