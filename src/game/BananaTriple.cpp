/* 0x800E8818..0x800E9E94: the banana items 0x32..0x36 (ITEM_BANANA,
 * ITEM_GOLD_BANANA, ITEM_JUMBO_BANANA and the banana cannon shots' hit
 * forms): held, thrown, on the road and stuck on a kart. */
#include "game/ItemTimer.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemMotionInline.h"
#include "game/types/HSD_JObj.h"
#include "game/ItemTracker.h"
#include "game/KartItem.h"
#include "game/ItemObjectManager.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/speed_curves.h"
#include "game/types/Vec.h"
#include "game/Item.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemFinish.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemTicks.h"
#include "game/types/BananaWork.h"
#include "game/DrawEffectCallbacks.h"
#include "game/ItemAlias.h"
#include "game/ItemHitRegistry.h"
#include "game/clGame.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemSpriteInline.h"
#include "game/DrawEffectSpawn.h"
#include "game/DrawEffectHitFx.h"

extern unsigned char g_bananaTripleModelIndex[6];
extern const char g_bananaHitJointName[];
struct DrawEffect;
struct SpriteSlot;
struct ItemObject;

/* .rodata 0x8032EFF0..0x8032F440: after the shared speed table, the held
 * banana render offsets. */
static const Vec sHeldOffset = { -1.5f, 2.0f, 0.0f };
static const Vec sHeldRotation = { 0.0f, -1.7453289f, -1.7453289f };
static const Vec sJumboBananaHeldOffset = { -2.0f, 1.0f, 0.0f };
static const Vec sJumboBananaHeldRotation = { -2.356194f, 0.0f, -1.570796f };
const char g_bananaHitJointName[] = "it_a_01_banana_banana_atari_joint";
struct KartDriver;
/* The unit's initialised small data (.sdata 0x806CF3C0..0x806CF3C8). */
unsigned char g_bananaTripleModelIndex[] = { /* by variant */
    ITEMMODEL_IT_A_01_BANANA,
    ITEMMODEL_IT_A_06_BANANA_GOLD,
    ITEMMODEL_IT_R_03_JUMBO_BANANA,
    ITEMMODEL_IT_A_01_BANANA,
    ITEMMODEL_IT_A_04_DOKU_BANANA_HOU,
    0
};

extern "C" {
struct Vec;

/* The joints each variant shows and hides: the two banana bodies and the
 * hit joint (.data). */
char g_bananaTripleJointNames[5][3][0x40] = {
    { "it_a_01_banana_banana_01_obj_joint", "it_a_01_banana_banana_02_obj_joint", "it_a_01_banana_banana_atari_joint" },
    { "it_a_01_banana_banana_01_obj_joint", "it_a_01_banana_banana_02_obj_joint", "it_a_01_banana_banana_atari_joint" },
    { "it_r_03_jbanana_jbanana_01_obj_joint", "it_r_03_jbanana_jbanana_02_obj_joint", "it_r_03_jbanana_jbanana_center_joint" },
    { "it_a_01_banana_banana_01_obj_joint", "it_a_01_banana_banana_02_obj_joint", "it_a_01_banana_banana_atari_joint" },
    { "it_a_01_banana_banana_01_obj_joint", "it_a_01_banana_banana_02_obj_joint", "it_a_01_banana_banana_atari_joint" }
};
}

/* Defined below. */
static void BananaTriple_OrbitBack(ItemObject *item, BananaWork *state);
static void BananaTriple_TetherToKart(ItemObject *item, BananaWork *state);
void Item_BananaTriple_StuckOnDriverTick(ItemObject *item, BananaWork *state);
void Item_BananaTriple_OnImpactTick(ItemObject *item, ItemWorkCommon *state);
extern "C" void Item_BananaTriple_Tick_HeldAndHoming(ItemObject *self, BananaWork *w);

/* The bananas (ITEM_BANANA, ITEM_GOLD_BANANA, ITEM_JUMBO_BANANA and the
 * banana cannon's two shots): set up, then run the state, then place the
 * model. */
void Item_Tick_BananaTriple(ItemObject *item) {
    float matrix[4][4];
    Vec position;
    BananaWork *state = (BananaWork *)item->work;
    switch (item->state) {
    case ITEM_STATE_SPAWN:
        state->active = 1;
        switch (item->kind) {
        case ITEM_BANANA:
            state->variant = 0;
            break;
        case ITEM_GOLD_BANANA:
            state->variant = 1;
            break;
        case ITEM_JUMBO_BANANA:
            state->variant = 2;
            break;
        case ITEM_BANANA_HOU_2_HIT:
            state->variant = 3;
            break;
        case ITEM_DOKU_BANANA_HOU_2_HIT:
            state->variant = 4;
            break;
        }
        item->sprite.Init(g_bananaTripleModelIndex[state->variant]);
        item->sprite.flags = 4;
        item->sprite.SetMatrixSourceEnabled(1);
        state->applyTransform = 1;
        item->sprite.SetJointVisibilityByName(g_bananaTripleJointNames[state->variant][0], JOBJ_HIDDEN, 1);
        item->sprite.SetJointVisibilityByName(g_bananaTripleJointNames[state->variant][1], JOBJ_HIDDEN, 0);
        switch (item->kind) {
        case ITEM_BANANA:
        case ITEM_GOLD_BANANA:
        case ITEM_BANANA_HOU_2_HIT:
            item->hitPriority = 2;
            item->hitState = ITEMHIT_OFF;
            break;
        case ITEM_JUMBO_BANANA:
        case ITEM_DOKU_BANANA_HOU_2_HIT:
            item->hitPriority = 3;
            item->hitState = ITEMHIT_OFF;
            break;
        }
        if (item->kind == ITEM_GOLD_BANANA) {
            state->chained = DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Update);
        }
        Item_SetState(item, ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        Item_BananaTriple_Tick_HeldAndHoming(item, state);
        break;
    case ITEM_STATE_REACT:
        switch (item->mode) {
        case ITEM_REACT_HIT_KART:
            Item_BananaTriple_StuckOnDriverTick(item, state);
            break;
        case ITEM_REACT_TETHER:
            BananaTriple_TetherToKart(item, state);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_BananaTriple_OnImpactTick(item, (ItemWorkCommon *)state);
            break;
        case ITEM_REACT_PUSHED:
            BananaTriple_OrbitBack(item, state);
            break;
        case ITEM_REACT_FELL:
            Item_BananaTriple_OnImpactTick(item, (ItemWorkCommon *)state);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_BananaTriple_OnImpactTick(item, (ItemWorkCommon *)state);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        if (item->kind == ITEM_GOLD_BANANA) {
            if (state->chained) {
                state->chained->finished = 1;
            }
            state->chained = 0;
        }
        if (item->kind != ITEM_BANANA_HOU_2_HIT && item->kind != ITEM_DOKU_BANANA_HOU_2_HIT) {
            ItemObject_DecrementCategoryBudget(item);
        }
        ItemObject_FreeToPool(item);
        return;
    }
    Item_Move(item);
    if (state->applyTransform) {
        Matrix4_Identity(matrix);
        Mtx44_Scale_Uniform(item->scale, matrix, matrix);
        Matrix4_PreMultiplyRotZ(item->rotation.z, matrix, matrix);
        Matrix4_PreMultiplyRotX(item->rotation.x, matrix, matrix);
        Matrix4_PreMultiplyRotY(item->rotation.y, matrix, matrix);
        Mtx44_Translate(matrix, matrix, item->position);
        Mtx_TransposeFromMtx44(item->sprite.matrix, matrix);
    }
    item->sprite.TickAnim();
    if (item->kind == ITEM_GOLD_BANANA) {
        JointByName_GetWorldPosition(&position, &item->sprite, g_bananaHitJointName);
        /* This dispatcher consumes the visibility flag as a signed byte. */
        if (item->sprite.animated) {
            Effect_SparkSpray_PlaceChildren(state->chained, position, 1.5f * item->scale, item->sprite.alpha);
        } else {
            Effect_SparkSpray_PlaceChildren(state->chained, position, 1.5f * item->scale, 0.0f);
        }
    }
    ItemObject_TickTimers(state->timers);
}

static void BananaTriple_Fall(ItemObject *self, float g) {
    self->velocity.y += g;
}

static void BananaTriple_SetIdleAnim(ItemObject *self) {
    if (self->sprite.anim != 4) {
        Item_StartSpriteAnim(self, 4);
    }
}

/* The sub steps of a thrown banana (0 is ITEM_STEP_SETUP). */
enum BananaThrownSubStep {
    BANANA_SHOT_FLY = 1, /* from the banana cannon's second hit: homes for 300 frames */
    BANANA_FALL = 2,
    BANANA_ON_GROUND = 3 /* lies there for 900 frames */
};

/* Item_BananaTriple_Tick_HeldAndHoming: banana variants 0x32..0x36 while held on
 * the kart (ITEM_STEP_HELD) and while thrown/homing or lying on the ground
 * (ITEM_STEP_THROWN). w is the item's work area (BananaWork). The hit call's last parameter
 * is a bool, so the int ternary argument is normalised (neg/or/srwi) at the
 * call. */
void Item_BananaTriple_Tick_HeldAndHoming(ItemObject *self, BananaWork *w) {
    Vec n;
    int landed;
    float groundY;
    float pitch;
    float roll;
    int result;
    DrawEffect *chained;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        if (self->kind == ITEM_BANANA_HOU_2_HIT || self->kind == ITEM_DOKU_BANANA_HOU_2_HIT || self->variant != 0) {
            if (self->kind == ITEM_BANANA_HOU_2_HIT || self->kind == ITEM_DOKU_BANANA_HOU_2_HIT) {
                Item_SpawnGroundExplosionAndFX(self);
            } else {
                Item_BendVelocityByGroundProbe(&self->velocity, self->position, self->rotation.y, 1.0f, 0.0f);
                KartDriver_TransformWorldToLocalY0(&self->position, self->position, w->driver);
            }
            self->scale = 2.5f;
            self->sprite.alpha = 1.0f;
            self->sprite.animated = 0;
            Item_SetStep(self, ITEM_STEP_THROWN);
            break;
        }
        Item_NextStep(self);
        /* fallthrough */
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            w->applyTransform = 0;
            if (self->kind != ITEM_JUMBO_BANANA) {
                self->sprite.SetAnim(5, 0.0f);
                self->sprite.SetSpeed(0.0f);
            } else {
                self->sprite.SetAnim(0, 0.0f);
                self->sprite.SetSpeed(0.0f);
            }
            Item_BeginFadeIn(self);
            self->subStep++;
            /* fallthrough */
        case ITEM_STEP_RUN:
            if (self->kind != ITEM_JUMBO_BANANA) {
                Item_HoldInHandEuler(self, sHeldOffset, sHeldRotation, 1, 1.7f);
            } else {
                Item_HoldInHandEuler(self, sJumboBananaHeldOffset, sJumboBananaHeldRotation, 1, 3.5f);
            }
            Item_HideInFirstPerson(self, w->driver);
            switch (w->launch) {
            case ITEM_LAUNCH_RELEASE:
                self->sprite.animated = 1;
                w->launch = 0;
                w->applyTransform = 1;
                Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
                Item_NextStep(self);
                break;
            case ITEM_LAUNCH_DISCARD:
                Item_Discard(self, &w->launch);
                break;
            }
            break;
        }
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.animated = 1;
            Item_HitOnWithShadow(self);
            self->sprite.SetJointVisibilityByName(g_bananaTripleJointNames[w->variant][0], JOBJ_HIDDEN, 0);
            self->sprite.SetJointVisibilityByName(g_bananaTripleJointNames[w->variant][1], JOBJ_HIDDEN, 1);
            ItemObject_GetGroundTypeAt(self->position, &w->u18.groundY, 0);
            w->u18.groundY = self->position.y - w->u18.groundY;
            w->timers[2] = 0;
            if (self->kind == ITEM_BANANA_HOU_2_HIT || self->kind == ITEM_DOKU_BANANA_HOU_2_HIT) {
                Item_StartSpriteAnim(self, 1);
                w->timers[0] = 300;
                w->timers[1] = 60;
                self->subStep = BANANA_SHOT_FLY;
            } else {
                Item_StartSpriteAnim(self, 4);
                w->timers[0] = 0;
                w->timers[1] = 0;
                self->subStep = BANANA_FALL;
            }
            break;
        case BANANA_SHOT_FLY:
            Item_HomingScanAndSteer(self, &self->rotation.y, 0);
            Item_AccelClampVelocity(self, g_ccClass == CCCLASS_50 ? 17.0f : 22.0f,
                                    g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
            if (w->timers[0] == 0) {
                self->subStep++;
            }
            break;
        case BANANA_FALL:
            BananaTriple_Fall(self, -0.1f);
            if (self->kind == ITEM_BANANA || self->kind == ITEM_GOLD_BANANA ||
                self->kind == ITEM_JUMBO_BANANA) {
                Item_HomingScanAndSteer(self, &self->rotation.y, 1);
            }
            break;
        case BANANA_ON_GROUND:
            BananaTriple_Fall(self, -0.1f);
            break;
        }
        if (w->timers[1] == 0) {
            BananaTriple_SetIdleAnim(self);
        }
        if (self->kind != ITEM_JUMBO_BANANA) {
            Item_EaseScale(self, 2.5f);
        } else {
            Item_EaseScale(self, 8.0f);
        }
        result = ItemCollision_Check(self);
        switch (result) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), self->subStep == BANANA_ON_GROUND ? 1 : 0);
            /* fallthrough */
        case ITEMCOLL_BLOCKED:
            if (result == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
            }
            /* fallthrough */
        case ITEMCOLL_DEFLECTED:
            if (result == ITEMCOLL_DEFLECTED) {
                RaceVoice_OnItemDeflected(w->driver, ItemTracker_GetTargetKart(self));
            }
            RaceVoice_OnItemHeld(w->driver, ItemTracker_GetTargetKart(self));
            if (self->subStep != BANANA_ON_GROUND && result == ITEMCOLL_DEFLECTED) {
                w->homing = 0;
                Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                                self->position, self->velocity);
                Item_FlyFreeFor(self, &w->timers[2], 5);
                break;
            }
            Item_HitOffKeepTarget(self, &w->target);
            BananaTriple_SetIdleAnim(self);
            if (self->subStep == BANANA_SHOT_FLY) {
                w->landed = 1;
            } else {
                w->landed = 0;
            }
            if (result == ITEMCOLL_HIT) {
                w->directHit = 1;
            } else {
                w->directHit = 0;
            }
            Item_React(self, ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_HELD:
            Item_ReportHitKeepTarget(self, &w->driver, &w->target);
            BananaTriple_SetIdleAnim(self);
            Item_React(self, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (w->timers[2] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if (self->hitState == ITEMHIT_HIT) {
            Item_HitOff(self);
            BananaTriple_SetIdleAnim(self);
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                Item_KnockUp(self, 0.1f);
                Item_React(self, ITEM_REACT_ITEM_HIT);
                return;
            }
            Item_React(self, ITEM_REACT_PUSHED);
            return;
        }
        if (self->subStep != BANANA_ON_GROUND && Item_CheckWallCollision(self, &n, 0)) {
            if (self->kind != ITEM_JUMBO_BANANA) {
                Item_BounceOffWall(0.1f, 0.0f, self, n, 0, 2);
            } else {
                Item_BounceOffWall(0.1f, 0.0f, self, n, 0, 3);
            }
            BananaTriple_SetIdleAnim(self);
            if (self->subStep == BANANA_SHOT_FLY) {
                w->timers[0] = 0;
            }
        }
        if (self->subStep == ITEM_STEP_SETUP || self->subStep == BANANA_SHOT_FLY) {
            result = Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &w->u18.groundY);
            if (self->kind == ITEM_BANANA_HOU_2_HIT || self->kind == ITEM_DOKU_BANANA_HOU_2_HIT) {
                self->rotation.x = Angle_Wrap(1.570796f + Vec3_ToPitch(&self->velocity));
            } else {
                self->rotation.x = Vec3_ToPitch(&self->velocity);
            }
        } else {
            if (self->kind != ITEM_JUMBO_BANANA) {
                result = Item_AdvanceFallingDrop(self, -2.0f, &landed, &groundY);
            } else {
                result = Item_AdvanceFallingDrop(self, -2.0f, &landed, &groundY);
            }
            if (landed != 0) {
                if (self->subStep == BANANA_FALL) {
                    if (self->kind != ITEM_JUMBO_BANANA) {
                        DrawEffect_ItemHitBurst_Spawn(self->position, self->velocity, 2);
                    } else {
                        DrawEffect_ItemHitBurst_Spawn(self->position, self->velocity, 3);
                    }
                    w->timers[0] = 900;
                    self->subStep = BANANA_ON_GROUND;
                    ItemHitRegistry_AddEntry(self);
                }
                BananaTriple_SetIdleAnim(self);
                Item_Stop(self);
            }
            pitch = Item_ProbeForwardGroundPitch(self->position, self->rotation.y, 5.0f,
                                                 self->position.y - groundY);
            self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, pitch, 0.087266445f);
            roll = Item_ProbeLateralGroundPitch(self->position, self->rotation.y, 5.0f,
                                                self->position.y - groundY);
            self->rotation.z = AngleStepTowards_Shortest(self->rotation.z, roll, 0.087266445f);
        }
        if (result == ITEMCOLL_NONE) {
            Item_HitOff(self);
            BananaTriple_SetIdleAnim(self);
            Item_React(self, ITEM_REACT_FELL);
            return;
        }
        if (self->subStep == BANANA_ON_GROUND && ItemHitRegistry_RemoveEntry(self, w->timers[0], 0)) {
            Item_HitOff(self);
            chained = w->chained;
            if (chained != 0) {
                chained->finished = 1;
            }
            w->chained = 0;
            if (self->kind != ITEM_BANANA_HOU_2_HIT && self->kind != ITEM_DOKU_BANANA_HOU_2_HIT) {
                ItemObject_DecrementCategoryBudget(self);
            }
            ItemObject_FreeToPool(self);
        }
        break;
    }
}

/* Hit by an item, off the course or out of time: falls (not on a time-out),
 * tumbling, and fades after 10 frames (at once on a time-out). */
void Item_BananaTriple_OnImpactTick(ItemObject *item, ItemWorkCommon *state) {
    float height;
    switch (item->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(item->position, &state->u14.groundY, 0);
        if (item->mode != ITEM_REACT_TIMEOUT) {
            state->timers[0] = 10;
        } else {
            state->timers[0] = 0;
        }
        if (item->mode == ITEM_REACT_ITEM_HIT) {
            item->sprite.SetAnim(6, 0.0f);
            item->sprite.SetSpeed(1.0f);
        }
        item->step++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    if (state->timers[0] == 0) {
        item->sprite.alpha -= 0.05f;
        if (item->sprite.alpha < 0.0f) {
            Item_Finish(item);
            return;
        }
    }
    if (item->kind != ITEM_JUMBO_BANANA) {
        Item_EaseScale(item, 2.5f);
    } else {
        Item_EaseScale(item, 8.0f);
    }
    if (item->mode != ITEM_REACT_TIMEOUT) {
        if (ItemObject_GetGroundTypeAt(item->position, &height, 0)) {
            item->position.y += height - state->u14.groundY;
            state->u14.groundY = height;
        }
        item->velocity.y += -0.1f;
        if (item->mode == ITEM_REACT_ITEM_HIT) {
            item->rotation.x = Angle_Wrap(item->rotation.x - 0.087266445f);
        } else {
            item->rotation.x = Angle_Wrap(0.087266445f + item->rotation.x);
        }
    }
}

/* After a kart hit: rides along with that kart (for the rebound when it
 * bounced off), then hits it if it struck directly, pops up and fades. */
void Item_BananaTriple_StuckOnDriverTick(ItemObject *item, BananaWork *state) {
    Vec root;
    Mtx44_GetTranslation_RowMajor(&root, state->target->GetKartRootMtx());
    switch (item->step) {
    case ITEM_STEP_SETUP:
        if (state->rebound) {
            Item_PrepareHitRebound(item, &state->offset, &state->delta, &state->timers[0]);
            item->step = ITEM_STEP_RUN;
            item->subStep = 0;
        } else {
            Vec3_Copy(&state->delta, &item->velocity);
            Item_Stop(item);
            Vec3_Subtract_DestFirst(&state->offset, &item->position, &root);
            item->step = ITEM_REBOUND_FADE;
            item->subStep = 0;
        }
        break;
    case ITEM_REBOUND_SLIDE:
        Vec3_AddNormalizedXZ(item, &state->offset, state->delta);
        if (state->timers[0] == 0) {
            item->step = ITEM_REBOUND_FADE;
            item->subStep = 0;
        }
        break;
    case ITEM_REBOUND_FADE:
        switch (item->subStep) {
        case ITEM_STEP_SETUP:
            if (state->directHit) {
                ItemHit_Dispatch(item, 0, &item->position, state->target);
            }
            state->delta.y = 2.0f;
            state->delta.x *= 0.5f;
            state->delta.z *= 0.5f;
            state->timers[0] = 10;
            if (item->mode == ITEM_REACT_HIT_KART || item->mode == ITEM_REACT_ITEM_HIT) {
                Item_StartSpriteAnim(item, 6);
            }
            item->subStep++;
            break;
        case ITEM_STEP_RUN:
            break;
        }
        if (state->timers[0] == 0) {
            if (Item_FadeStep(item, 0.05f)) {
                Item_Finish(item);
                return;
            }
        }
        state->delta.y += -0.1f;
        Vec3_Add_DestFirst(&state->offset, &state->offset, &state->delta);
        item->rotation.x = Angle_Wrap(item->rotation.x - 0.087266445f);
        break;
    }
    Vec3_Add_DestFirst(&item->position, &root, &state->offset);
    if (item->kind != ITEM_JUMBO_BANANA) {
        Item_EaseScale(item, 2.5f);
    } else {
        Item_EaseScale(item, 8.0f);
    }
    Item_HideInFirstPerson(item, state->target);
}

/* ITEMCOLL_HELD (never returned by ItemCollision_Check): shrinks into the
 * target's teresa joint (KARTJOINT_TERESA), and the target gets the item. */
static void BananaTriple_TetherToKart(ItemObject *item, BananaWork *state) {
    Item_ReturnToOwner(item, &state->height, &state->u18.lift, 0.087266445f, 0.087266445f);
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void BananaTriple_OrbitBack(ItemObject *item, BananaWork *state) {
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitter(item, &state->delta);
        state->timers[0] = 30;
        item->step++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    if (item->kind != ITEM_JUMBO_BANANA) {
        Item_EaseScale(item, 2.5f);
    } else {
        Item_EaseScale(item, 8.0f);
    }
    if (Item_OrbitAnchorKart(item, &state->delta, state->timers[0], 0.26179934f, 0.26179934f)) {
        Item_Finish(item);
    }
}
