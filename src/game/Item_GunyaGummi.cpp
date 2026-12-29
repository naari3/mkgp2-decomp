/* 0x80116120..0x801172D8: the gummy (ITEM_GUNYA_GUMMI,
 * it_w_05_gunya_gumi.dat). */
#include "game/DrawEffectCallbacks.h"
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
#include "game/types/MtxTypes.h"
#include "game/AnimState.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"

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
    { ANIMTRACK_KEYS, { 0, 0, 0 }, &g_gunyaGummiHeldAnimCh8Keys },
    { ANIMTRACK_SCALE_X, { 0, 0, 0 }, &g_gunyaGummiHeldAnimCh8Values },
    { ANIMTRACK_KEYS, { 0, 0, 0 }, &g_gunyaGummiHeldAnimCh9Keys },
    { ANIMTRACK_SCALE_Y, { 0, 0, 0 }, &g_gunyaGummiHeldAnimCh9Values },
    { ANIMTRACK_KEYS, { 0, 0, 0 }, &g_gunyaGummiHeldAnimCh10Keys },
    { ANIMTRACK_SCALE_Z, { 0, 0, 0 }, &g_gunyaGummiHeldAnimCh10Values },
    { ANIMTRACK_END, { 0, 0, 0 }, 0 }
};

/* Defined below. */
static void Item_GunyaGummi_OrbitBack(ItemObject *self, BounceItemWork *sub);
void Item_GunyaGummi_SquashOnLanding(ItemObject *self, BounceItemWork *sub);
void Item_GunyaGummi_ReboundOffKart(ItemObject *self, BounceItemWork *sub);
void Item_GunyaGummi_BounceInPlace(ItemObject *self, BounceItemWork *w);
void Item_GunyaGummi_Thrown(ItemObject *self, BounceItemWork *sub);
void Item_GunyaGummi_Held(ItemObject *self, BounceItemWork *w);

/* The gummy's active steps. */
enum GunyaStep {
    GUNYA_HELD = 0,
    GUNYA_THROWN = 1,
    GUNYA_BOUNCE = 2
};

/* The gummy's states: thrown, then bouncing; it rebounds off the kart it
 * hits, circles a kart that pushes it, and else tips over flat and fades. */
void Item_Tick_GunyaGummi(ItemObject *self) {
    BounceItemWork *sub = (BounceItemWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_W_05_GUNYA_GUMI);
        Item_StartActiveWithPriority(self, 2);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case GUNYA_HELD:
            Item_GunyaGummi_Held(self, sub);
            break;
        case GUNYA_THROWN:
            Item_GunyaGummi_Thrown(self, sub);
            break;
        case GUNYA_BOUNCE:
            Item_GunyaGummi_BounceInPlace(self, sub);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_GunyaGummi_ReboundOffKart(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_GunyaGummi_SquashOnLanding(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            Item_GunyaGummi_OrbitBack(self, sub);
            break;
        case ITEM_REACT_FELL:
            Item_GunyaGummi_SquashOnLanding(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_GunyaGummi_SquashOnLanding(self, sub);
            break;
        case ITEM_REACT_WALL:
            Item_GunyaGummi_SquashOnLanding(self, sub);
            break;
        case ITEM_REACT_LANDED:
            Item_GunyaGummi_SquashOnLanding(self, sub);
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

/* Item held in the driver's hand: spawn its scaling anim state, follow the
 * hand joint while held, and either launch it (phase 1) or drop it (phase
 * 2). */
void Item_GunyaGummi_Held(ItemObject *self, BounceItemWork *w) {
    Mtx44 scale;
    Mtx44 m;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.SetAnim(0, 0.0f);
        self->sprite.SetMatrixSourceEnabled(1);
        w->anim = AnimStatePool_Alloc(g_gunyaGummiHeldAnim);
        w->anim->SetSpeed(1.5f);
        Item_BeginFadeIn(self);
        self->subStep++;
    case ITEM_STEP_RUN:
        Item_BuildLocalTransformFromHandJoint(0.0f, DEG_TO_RAD(160.0f), 1.5f, self, 1);
        if (w->anim) {
            float y;
            AnimState *const anim = w->anim;
            anim->Step();
            Matrix4_Identity(scale);
            float z = anim->GetTotalScaleZ();
            y = anim->GetTotalScaleY();
            Mtx44_Scale_PerAxis(scale, scale, anim->GetTotalScaleX(), y, z);
            Mtx_TransposeToMtx44(m, self->sprite.matrix);
            Matrix4_Multiply(m, scale, m);
            Mtx_TransposeFromMtx44(self->sprite.matrix, m);
        }
        Item_HideInFirstPerson(self, w->driver);
        switch (w->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->sprite.animated = 1;
            w->launch = 0;
            if (w->anim) {
                AnimStatePool_Free(w->anim);
            }
            w->anim = 0;
            Item_DetachAndLaunch(self, 5.0f, 0.0f, &w->anchor);
            Item_NextStep(self);
            return;
        case ITEM_LAUNCH_DISCARD:
            w->launch = 0;
            if (w->anim) {
                AnimStatePool_Free(w->anim);
            }
            w->anim = 0;
            Item_Finish(self);
            return;
        }
        break;
    }
    Mtx44_GetTranslation_RowMajor(&w->anchor, KartDriver_GetJointByIdx(w->driver, KARTJOINT_HAND));
}

/* Flies at its target, bouncing off walls (SE_ITEM_HIT), and turns into the
 * reaction its collision gives. */
void Item_GunyaGummi_Thrown(ItemObject *self, BounceItemWork *sub) {
    Vec wallResult;
    int collision;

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
    self->HomingScanAndSteer(&self->rotation.y, 0);
    Item_AccelForClass(self, 17.0f, 22.0f);
    RaceVoice_OnItemMove(&self->position.x);
    self->EaseScale(2.0f);
    collision = self->CheckCollision();
    switch (collision) {
    case ITEMCOLL_HIT:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                                ItemAlias_HitRemapLookup(self->kind), 0);
    case ITEMCOLL_BLOCKED:
        if (collision == ITEMCOLL_BLOCKED) {
            RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        }
        Item_HitOffKeepTarget(self, &sub->target);
        if (collision == ITEMCOLL_HIT) {
            sub->directHit = 1;
        } else {
            sub->directHit = 0;
        }
        Item_React(self, ITEM_REACT_HIT_KART);
        return;
    case ITEMCOLL_DEFLECTED:
        RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
        sub->homing = 0;
        Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                        self->velocity);
        Item_FlyFreeFor(self, &sub->timers[1], 5);
        break;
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
            Item_KnockUp(self, 0.05f);
            SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position, 0);
            Item_React(self, ITEM_REACT_ITEM_HIT);
            return;
        }
        Item_React(self, ITEM_REACT_PUSHED);
        return;
    }
    if (self->CheckWallCollision(&wallResult, 0) != 0) {
        Item_HitOff(self);
        Item_BounceOffWall(0.05f, 2.0f, self, wallResult, SE_ITEM_HIT, HITFX_MEDIUM);
        self->rotation.y = Vec3_ToYaw(&self->velocity);
        SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position, 0);
        Item_SetStep(self, GUNYA_BOUNCE);
        return;
    }
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY) == 0) {
        Item_HitOffAndReact(self, ITEM_REACT_FELL);
        return;
    }
    if (sub->timers[0] != 0) {
        return;
    }
    Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
}

/* Bounces, wobbling in size, until it touches the ground (ITEM_REACT_LANDED,
 * leaving at speed 1.5 upwards) or there is none (ITEM_REACT_FELL). */
void Item_GunyaGummi_BounceInPlace(ItemObject *self, BounceItemWork *w) {
    Vec n;
    float y;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.SetAnim(1, 0.0f);
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->sprite.castShadow = 1;
        w->timers[1] = 0;
        w->u14.groundY = 0.0f;
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }
    self->EaseScale(2.0f);
    self->velocity.y += -0.1f;
    {
        self->scale /= (0.2f * sinf(w->u14.groundY) + 1.0f);
    }
    w->u14.groundY = Angle_Wrap(DEG_TO_RAD(20.0f) + w->u14.groundY);
    {
        self->scale *= (0.1f * sinf(w->u14.groundY) + 1.0f);
    }

    int hit = self->CheckCollision();
    switch (hit) {
    case ITEMCOLL_NONE:
        break;
    case ITEMCOLL_HIT:
    case ITEMCOLL_BLOCKED:
        Item_HitOffKeepTarget(self, &w->target);
        if (hit == ITEMCOLL_HIT) {
            w->directHit = 1;
        } else {
            w->directHit = 0;
        }
        Item_React(self, ITEM_REACT_HIT_KART);
        return;
    case ITEMCOLL_DEFLECTED:
        w->homing = 0;
        Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                        self->velocity);
        Item_FlyFreeFor(self, &w->timers[1], 5);
        break;
    case ITEMCOLL_NO_HIT:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    if (w->timers[1] == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if (self->CheckWallCollision(&n, 0)) {
        Item_BounceOffWall(0.05f, 2.0f, self, n, SE_ITEM_HIT, HITFX_MEDIUM);
        self->rotation.y = Vec3_ToYaw(&self->velocity);
    }
    if (ItemObject_GetGroundTypeAt(self->position, &y, 0)) {
        if (self->position.y < y) {
            self->position.y = y;
            self->velocity.y = 1.5f;
            ItemTracker_ReleaseLock(self);
            Item_React(self, ITEM_REACT_LANDED);
        }
    } else {
        ItemTracker_ReleaseLock(self);
        Item_React(self, ITEM_REACT_FELL);
    }
}

/* After a kart hit: hits that kart (SE_ITEM_BURST, a puff of smoke), bounces
 * off it and fades. */
void Item_GunyaGummi_ReboundOffKart(ItemObject *self, BounceItemWork *sub) {
    Vec root;
    Vec kpos;

    Mtx44_GetTranslation_RowMajor(&root, sub->target->GetKartRootMtx());
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->PrepareHitRebound(&sub->offset, &sub->anchor, &sub->timers[0]);
        self->step++;
    case ITEM_REBOUND_SLIDE:
        if (sub->timers[0] == 0) {
            if (sub->directHit) {
                self->DispatchHit(0, &self->position, sub->target);
            }
            Mtx44_GetTranslation_RowMajor(&kpos, sub->target->GetKartRootMtx());
            for (int i = 0; i < 3; i++) {
                DrawEffect *e = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
                if (e) {
                    Vec3_Copy(&e->pos, &kpos);
                    Vec3_Set(&e->vel, 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
                    Vec2_RotateX(&e->vel, &e->vel, DEG_TO_RAD(Rand_RangeFloat(-60.0f, 0.0f)));
                    Vec2_RotateY(&e->vel, &e->vel, DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f)));
                    e->work.smoke.grows = 1;
                    e->work.smoke.size = SMOKE_LARGE;
                    e->work.driver = sub->target;
                    e->work.smoke.kind = SMOKE_WHITE;
                    Vec3_Set(&e->work.offset, 1.0f, 0.0f, 0.5f);
                    e->work.smoke.shade = SMOKE_FULL;
                }
            }
            SoundMgr_PlaySE_Positional(SE_ITEM_BURST, self->position, 0);
            self->step++;
        }
        break;
    case ITEM_REBOUND_FADE:
        if (Item_FadeStep(self, 0.1f)) {
            Item_Finish(self);
            return;
        }
        break;
    }
    Vec3_AddNormalizedXZ(self, &sub->offset, sub->anchor);
    Vec3_Add_DestFirst(&self->position, &root, &sub->offset);
    self->EaseScale(2.0f);
    Item_HideInFirstPerson(self, sub->target);
}

/* The steps of the squash (0 is ITEM_STEP_SETUP). */
enum GunyaSquashStep {
    GUNYA_TIP_OVER = 1, /* tips over flat as it falls */
    GUNYA_SQUASH = 2,   /* on the ground: squashes and fades */
    GUNYA_FALL_AWAY = 3 /* no ground under it: fades as it falls */
};

/* Tips over flat as it falls; on the ground it squashes and fades, with
 * no ground under it it fades as it falls. */
void Item_GunyaGummi_SquashOnLanding(ItemObject *self, BounceItemWork *sub) {
    float m[4][4];
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->sprite.SetMatrixSourceEnabled(1);
        sub->u14.groundY = 0.0f;
        self->step++;
    case GUNYA_TIP_OVER:
        self->velocity.y += -0.1f;
        self->rotation.x += DEG_TO_RAD(2.0f);
        if (DEG_TO_RAD(90.0f) < self->rotation.x) {
            self->rotation.x = DEG_TO_RAD(90.0f);
        }
        if (ItemObject_GetGroundTypeAt(self->position, &groundY, 0)) {
            if (self->position.y < groundY) {
                self->rotation.x = DEG_TO_RAD(90.0f);
                self->position.y = 1.0f + groundY;
                Item_Stop(self);
                self->step++;
            }
        } else {
            self->step = GUNYA_FALL_AWAY;
        }
        break;
    case GUNYA_SQUASH:
        sub->u14.groundY += 0.3f;
        if (0.99f < sub->u14.groundY) {
            sub->u14.groundY = 0.99f;
        }
        if (Item_FadeStep(self, 0.05f)) {
            Item_Finish(self);
            return;
        }
        break;
    case GUNYA_FALL_AWAY:
        self->velocity.y += -0.1f;
        self->rotation.x += DEG_TO_RAD(2.0f);
        if (DEG_TO_RAD(90.0f) < self->rotation.x) {
            self->rotation.x = DEG_TO_RAD(90.0f);
        }
        if (Item_FadeStep(self, 0.1f)) {
            Item_Finish(self);
            return;
        }
        break;
    }
    self->EaseScale(2.0f);
    Matrix4_Identity(m);
    Mtx44_Scale_PerAxis(m, m, self->scale, self->scale, self->scale);
    Matrix4_PreMultiplyRotX(self->rotation.x, m, m);
    Mtx44_Scale_PerAxis(m, m, 1.0f + sub->u14.groundY, 1.0f - sub->u14.groundY, 1.0f + sub->u14.groundY);
    Matrix4_PreMultiplyRotY(self->rotation.y, m, m);
    Mtx44_Translate(m, m, self->position);
    Mtx_TransposeFromMtx44(self->sprite.matrix, m);
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_GunyaGummi_OrbitBack(ItemObject *self, BounceItemWork *sub) {
    Item_OrbitHitter(self, &sub->anchor, &sub->timers[0], 2.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}
