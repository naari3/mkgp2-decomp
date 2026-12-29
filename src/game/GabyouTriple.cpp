/*
 * GabyouTriple (0x800F3B20..0x800F4C28): ITEM_TRIPLE_GABYOU, three tacks
 * (it_c_06_gabyou.dat) held over the kart and thrown in a spread, each an
 * ITEM_GABYOU (Item_Tick_GabyouTriple at the end of the text).
 *
 * The thrown tack (Item_GabyouTripleChild_Update): per-frame state machines
 * for the homing phase (TickActive), the post-hit / anchored-follow resolve
 * (TickHitResolve) and the master dispatch (Update). The work area is
 * GabyouTripleWork.
 */
#include "game/DegToRad.h"
#include "game/ItemTimer.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemMotionInline.h"
#include "game/DrawEffectFreeInline.h"
#include "game/ItemTracker.h"
#include "game/ItemObjectManager.h"
#include "game/GameIds.h"
#include "game/types/Vec.h"
#include "game/types/FloatTriple.h"
#include "game/types/GabyouTripleWork.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/types/DrawEffect.h"

#include "game/types/MtxTypes.h"

#include "game/MathLib.h"
#include "game/Item.h"
#include "game/ItemHitRegistry.h"
#include "game/ItemAlias.h"
#include "game/types/math_fns.h"
#include "game/DrawEffectCallbacks.h"
#include "game/DrawEffectSpawn.h"
#include "game/DrawEffectPool.h"
#include "game/DrawEffectSmokeFx.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemTicks.h"
/* The definition takes three floats. Declaring `target` as double is what
 * makes MWCC pass the double pitch values below without rounding them first; on
 * PowerPC both travel in the same register, elsewhere they do not. */

/* Built with -inline deferred, which emits functions in reverse: written
 * Parent, Update, TickActive, TickHitResolve to come out in target order. */
void Item_GabyouTripleChild_Active(ItemObject *self, ItemWorkCommon *sub);
static void GabyouTriple_OrbitBack(ItemObject *self, ItemWorkCommon *sub);
static void GabyouTriple_TetherToKart(ItemObject *self, ItemWorkCommon *sub);

void Item_GabyouTripleChild_Update(ItemObject *self);
void Item_GabyouTripleChild_HitResolve(ItemObject *self, ItemWorkCommon *sub);

static ItemWorkCommon *Work(ItemObject *o) {
    return (ItemWorkCommon *)o->work;
}

/* Triple-gabyou (thumbtack) item held over the kart. It shows three sprite
 * children around a carried gabyou. When released (launch ==
 * ITEM_LAUNCH_RELEASE) it launches three ItemObject objects in a spread and
 * frees itself. */
void Item_Tick_GabyouTriple(ItemObject *self) {
    GabyouTripleWork *sub = (GabyouTripleWork *)self->work;
    int i;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->scale = 0.6f;
        self->sprite.alpha = 0.0f;
        for (i = 0; i < TRIPLE_ITEMS; i++) {
            sub->items[i] = ItemObject_AllocFromPool(Item_Tick_Null);
            if (sub->items[i] != 0) {
                sub->items[i]->sprite.Init(ITEMMODEL_IT_C_06_GABYOU);
                sub->items[i]->sprite.flags = SPRITE_OWN_ANIM;
                sub->items[i]->sprite.SetMatrixSourceEnabled(1);
                sub->items[i]->sprite.SetSpeed(0.0f);
                sub->items[i]->scale = self->scale;
            }
        }
        sub->held = ItemObject_AllocItemSetEffect();
        if (sub->held != 0) {
            sub->held->variant = 1;
        }
        self->state++;
    case ITEM_STATE_ACTIVE:
        self->HoldOnItemSetHand(sub->held, 1, -0.5f, 0.0f, 0.6f);
        if (sub->held != 0) {
            self->sprite.frame = sub->held->sprite.frame;
        }
        Item_HideInFirstPerson(self, sub->driver);
        for (i = 0; i < TRIPLE_ITEMS; i++) {
            if (sub->items[i] != 0) {
                sub->items[i]->sprite.animated = self->sprite.animated;
                sub->items[i]->sprite.alpha = self->sprite.alpha;
                Mtx_Copy(sub->items[i]->sprite.matrix, self->sprite.matrix);
                Vec3_Copy(&sub->items[i]->position, &self->position);
                sub->items[i]->sprite.SetAnim(i + 1, self->sprite.frame);
                sub->items[i]->sprite.TickAnim();
            }
        }
        if (sub->launch) {
            if (sub->launch == ITEM_LAUNCH_RELEASE) {
                for (i = 0; i < TRIPLE_ITEMS; i++) {
                    ItemObject *c = ItemObject_AllocFromPool(Item_GabyouTripleChild_Update);
                    if (c != 0) {
                        c->variant = i;
                        Work(c)->aliased = sub->aliased;
                        Work(c)->aliasKind = sub->aliasKind;
                        Mtx44_GetTranslation_RowMajor(&c->position,
                                                      KartDriver_GetJointByIdx(sub->driver, KARTJOINT_HAND));
                        Vec3_Copy(&Work(c)->dir, &sub->launchDir);
                        Work(c)->owner = sub->owner;
                        Work(c)->driver = sub->driver;
                        {
                            /* launch yaw and speed of each shell */
                            FloatTriple angles = { { DEG_TO_RAD(5.0f), DEG_TO_RAD(30.0f), DEG_TO_RAD(-30.0f) } };
                            FloatTriple speeds = { { 0.0f, DEG_TO_RAD(-5.0f), DEG_TO_RAD(-15.0f) } };

                            Item_InitLaunchFromKart(1.0f, speeds.v[self->variant], c, 0);
                            Vec2_RotateY(&c->velocity, &c->velocity, angles.v[c->variant]);
                        }
                    }
                }
            }
            for (i = 0; i < TRIPLE_ITEMS; i++) {
                sub->items[i]->FreeToPool();
                sub->items[i] = 0;
            }
            Item_FreeAndClear(&sub->held);
            self->FreeToPool();
        }
        break;
    }
}

/* One tack of the triple tacks after the throw: it flies (Active), circles
 * back when a kart pushes it, and otherwise ends through HitResolve (a kart
 * or item hit, a fall, its time running out; the tether case never comes).
 * The first tack (variant 0) gives its category budget back when done.
 * Each frame its matrix follows its scale, rotation and position, with the
 * trail effect 4 above it. */
void Item_GabyouTripleChild_Update(ItemObject *self) {
    Mtx44 m44;
    Mtx44 m44b;

    ItemWorkCommon *sub = &self->common;
    switch (self->state) {
    case ITEM_STATE_SPAWN:
        sub->active = 1;
        self->kind = ITEM_GABYOU;
        self->sprite.Init(ITEMMODEL_IT_C_06_GABYOU);
        self->sprite.SetMatrixSourceEnabled(1);
        sub->u00.flag = 1;
        Item_StartActiveWithPriority(self, 2);
        /* fall through */
    case ITEM_STATE_ACTIVE:
        Item_GabyouTripleChild_Active(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_GabyouTripleChild_HitResolve(self, sub);
            break;
        case ITEM_REACT_TETHER:
            GabyouTriple_TetherToKart(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_GabyouTripleChild_HitResolve(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            GabyouTriple_OrbitBack(self, sub);
            break;
        case ITEM_REACT_FELL:
            Item_GabyouTripleChild_HitResolve(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_GabyouTripleChild_HitResolve(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        DrawEffect_FreeAndClear(&sub->fx);
        if (self->variant == 0) {
            self->DecrementCategoryBudget();
        }
        self->FreeToPool();
        return;
    }
    Item_Move(self);
    if (sub->u00.flag != 0) {
        Matrix4_Identity(m44);
        Mtx44_Scale_Uniform(self->scale, m44, m44);
        Matrix4_RotateZXY(m44, self->rotation);
        Mtx44_Translate(m44, m44, self->position);
        Mtx_TransposeFromMtx44(self->sprite.matrix, m44);
    }
    if (sub->fx != 0) {
        /* The trail effect, 4 above the tack in its own space (the
         * initialiser comes after the parent's launch tables in .rodata:
         * deferred inlining emits those first). */
        Vec trail = { 0.0f, 4.0f, 0.0f };
        Mtx_TransposeToMtx44(m44b, self->sprite.matrix);
        Mtx44_TransformVec3(&sub->fx->pos, m44b, trail);
        sub->fx->scale = self->scale;
    }
    ItemObject_TickTimers(sub->timers);
}

/* The sub steps of a thrown tack (0 is ITEM_STEP_SETUP). */
enum GabyouSubStep {
    GABYOU_FALL = 1,     /* spins down to the ground */
    GABYOU_SETTLE = 2,   /* rolls level with the ground */
    GABYOU_STUCK = 3     /* stuck in the ground, sparkling */
};

/*
 * The empty `case 2: break;` in the state_ca switch gives the target's
 * second (dead) `b` after the compare tree. The hit callback is one call
 * with the args evaluated right to left (flag, remap, kart), which gives
 * hit/remap their target registers; `!!` makes the bool flag.
 */
void Item_GabyouTripleChild_Active(ItemObject *self, ItemWorkCommon *sub) {
    int hit;
    float groundY;
    float slope;
    float dpitch;
    float dpitchL;
    Vec wallNormal;
    Vec sum;
    float peak;
    float angle;
    float rise;
    float pitch;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->sprite.animated = 1;
        self->sprite.alpha = 1.0f;
        self->step++;
        self->subStep = 0;
        /* fall through */
    case ITEM_STEP_RUN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(self);
            Item_StartSpriteAnim(self, 0);
            sub->timers[0] = 0x384;
            sub->timers[1] = 0;
            sub->timers[2] = 0;
            self->subStep++;
            self->AddHitEntry();
            /* fall through */
        case GABYOU_FALL:
            self->velocity.y += -0.1f;
            self->HomingScanAndSteer(&self->rotation.y, 1);
            break;
        case GABYOU_SETTLE:
            break;
        }
        self->EaseScale(1.5f);
        hit = self->CheckCollision();
        switch (hit) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), !!(self->subStep == GABYOU_STUCK ? 1 : 0));
            /* fall through */
        case ITEMCOLL_BLOCKED:
        case ITEMCOLL_DEFLECTED:
            if (self->subStep != GABYOU_STUCK && hit == ITEMCOLL_DEFLECTED) {
                sub->counter = 0;
                Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                                self->position, self->velocity);
                Item_FlyFreeFor(self, &sub->timers[2], 5);
                break;
            }
            if (hit == ITEMCOLL_HIT) {
                self->DispatchHit(0, &self->position, 0);
            }
            Item_HitOffKeepTarget(self, &sub->target);
            self->velocity.y = 2.0f;
            DrawEffect_FreeAndClear(&sub->fx);
            Item_React(self, ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_HELD:
            Item_HitOffKeepTarget(self, &sub->target);
            DrawEffect_FreeAndClear(&sub->fx);
            Item_React(self, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (sub->timers[2] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if (self->hitState == ITEMHIT_HIT) {
            Item_HitOff(self);
            DrawEffect_FreeAndClear(&sub->fx);
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                Item_KnockUp(self, 0.2f);
                Item_React(self, ITEM_REACT_ITEM_HIT);
                return;
            }
            Item_React(self, ITEM_REACT_PUSHED);
            return;
        }
        if (self->subStep != GABYOU_STUCK) {
            if (self->CheckWallCollision(&wallNormal, 0) != 0) {
                Item_BounceOffWall(0.2f, 0.0f, self, wallNormal, 0, HITFX_SMALL);
                self->rotation.y = Vec3_ToYaw(&self->velocity);
            }
        }
        Vec3_Add_DestFirst(&sum, &self->position, &self->velocity);
        if (ItemObject_GetGroundTypeAt(sum, &groundY, 0) != 0) {
            switch (self->subStep) {
            case GABYOU_FALL:
                self->rotation.x = Angle_Wrap(DEG_TO_RAD(20.0f) + self->rotation.x);
                if (sum.y < groundY) {
                    self->position.y = groundY;
                    self->velocity.y = 0.0f;
                    Vec3_Scale(0.5f, &self->velocity, &self->velocity);
                    self->subStep++;
                }
                break;
            case GABYOU_SETTLE:
                if (sub->timers[1] == 0) {
                    DrawEffect_ItemHitOriented_Spawn(self->position, self->velocity, HITFX_SMALL);
                    sub->timers[1] = 3;
                }
                slope = 5.0f / 3.0f;
                slope = sinf(atanf(slope));
                peak = 3.0f * slope;
                angle = Math_FAbs(Angle_Wrap(self->rotation.x));
                if (angle < DEG_TO_RAD(90.0f)) {
                    rise = 3.0f * angle / DEG_TO_RAD(90.0f);
                } else if (angle < DEG_TO_RAD(135.0f)) {
                    rise = 3.0f + (angle - DEG_TO_RAD(90.0f)) * (peak - 3.0f) / DEG_TO_RAD(45.0f);
                } else {
                    rise = peak + (angle - DEG_TO_RAD(135.0f)) * (5.0f - peak) / DEG_TO_RAD(45.0f);
                }
                rise *= self->scale;
                self->position.y = groundY + rise;
                pitch = Item_ProbeForwardGroundPitch(self->position, self->rotation.y, 5.0f, rise);
                self->rotation.x = AngleStepForward_OrSnap(self->rotation.x, pitch, DEG_TO_RAD(10.0f));
                if (Math_FAbs(Angle_Wrap(self->rotation.x - pitch)) < DEG_TO_RAD(1.0f)) {
                    Item_Stop(self);
                    sub->fx = DrawEffect_SpawnDirect(Effect_Kira2_Update);
                    self->subStep++;
                }
                break;
            case GABYOU_STUCK:
                self->position.y = groundY;
                dpitch = Item_ProbeForwardGroundPitch(self->position, self->rotation.y, 5.0f, 0.0f);
                self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, dpitch, DEG_TO_RAD(5.0f));
                dpitchL = Item_ProbeLateralGroundPitch(self->position, self->rotation.y, 5.0f, 0.0f);
                self->rotation.z = AngleStepTowards_Shortest(self->rotation.z, dpitchL, DEG_TO_RAD(5.0f));
                break;
            }
        } else {
            Item_HitOff(self);
            DrawEffect_FreeAndClear(&sub->fx);
            Item_React(self, ITEM_REACT_FELL);
            return;
        }
        if (self->RemoveHitEntry(sub->timers[0], 0) != 0) {
            Item_HitOff(self);
            DrawEffect_FreeAndClear(&sub->fx);
            DrawEffect_FreeAndClear(&sub->fx);
            if (self->variant == 0) {
                self->DecrementCategoryBudget();
            }
            self->FreeToPool();
        }
    }
}

/* A tack after its reaction: stuck to the kart it hit (kept at its offset,
 * which falls), or on its own falling and following the ground; it tumbles
 * (forwards when it hit something, backwards when it fell), grows to 1.5,
 * and fades out once its delay is up. Hidden from the struck kart's
 * first-person view. */
void Item_GabyouTripleChild_HitResolve(ItemObject *self, ItemWorkCommon *sub) {
    Vec kartPos;
    Vec kartPos2;
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
        Item_SetFadeDelay(self, &sub->timers[0]);
        if (sub->target != 0) {
            Mtx44_GetTranslation_RowMajor(&kartPos, sub->target->GetKartRootMtx());
            Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &kartPos);
            Vec3_Copy(&sub->vel, &self->velocity);
            Item_Stop(self);
        }
        self->step++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    if (sub->timers[0] == 0) {
        if (Item_FadeStep(self, 0.05f)) {
            Item_Finish(self);
            return;
        }
    }
    self->EaseScale(1.5f);
    switch (self->mode) {
    case ITEM_REACT_HIT_KART:
        self->rotation.x = Angle_Wrap(self->rotation.x - DEG_TO_RAD(5.0f));
        break;
    case ITEM_REACT_ITEM_HIT:
        self->rotation.x = Angle_Wrap(self->rotation.x - DEG_TO_RAD(5.0f));
        break;
    case ITEM_REACT_TIMEOUT:
        break;
    case ITEM_REACT_FELL:
        self->rotation.x = Angle_Wrap(DEG_TO_RAD(5.0f) + self->rotation.x);
        break;
    }
    if ((unsigned char)sub->target->IsFirstPersonViewer() != 0) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    if (sub->target == 0) {
        if (self->mode != ITEM_REACT_TIMEOUT) {
            self->velocity.y += -0.1f;
        }
        if (ItemObject_GetGroundTypeAt(self->position, &groundY, 0) != 0) {
            self->position.y += (groundY - sub->u14.groundY);
            sub->u14.groundY = groundY;
        }
    } else {
        sub->vel.y += -0.1f;
        Vec3_Add_DestFirst(&sub->anchor, &sub->anchor, &sub->vel);
        Mtx44_GetTranslation_RowMajor(&kartPos2, sub->target->GetKartRootMtx());
        Vec3_Add_DestFirst(&self->position, &kartPos2, &sub->anchor);
    }
}

/* Flies back to the holder's teresa joint (KARTJOINT_TERESA) and ends there
 * (the ITEMCOLL_HELD reaction, which never happens). */
static void GabyouTriple_TetherToKart(ItemObject *self, ItemWorkCommon *sub) {
    Item_ReturnToOwner(self, &sub->u14.tether, &sub->u18.tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Pushed away: circles the kart that pushed it for 30 frames, then ends. */
static void GabyouTriple_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitter(self, &sub->anchor);
        sub->timers[0] = 0x1E;
        self->step++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    self->EaseScale(1.5f);
    if (self->OrbitAnchorKart(&sub->anchor, sub->timers[0], DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f)) != 0) {
        Item_Finish(self);
    }
}
