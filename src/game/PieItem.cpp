/* The cream pie (ITEM_PIE, it_b_02_pie.dat). Held until used, thrown it homes
 * in on karts, falls, and on landing flips face down and slides to a stop; a
 * kart it hits gets it in the face. */
#include "game/ItemLaunchInline.h"
#include "game/ItemHitVoice.h"
#include "game/ItemPlaceInline.h"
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

/* How a splash particle flies off. */
enum PieSplash {
    PIESPLASH_UP,      /* up, to any side */
    PIESPLASH_STILL,   /* stays with the item that hit the pie */
    PIESPLASH_BACK,    /* up and away from an angle */
    PIESPLASH_FORWARD  /* the way the pie faces */
};

static void InitializeParticle(DrawEffect *effect, ItemObject *self, ItemWorkCommon *work, int kind, float angle);
static void PieItem_SpinDown(ItemObject *self, ItemWorkCommon *work);
static void PieItem_OrbitBack(ItemObject *self, ItemWorkCommon *work);
static void PieItem_TetherToKart(ItemObject *self, ItemWorkCommon *work);
void Item_Pie_SplatOnFace(ItemObject *self, ItemWorkCommon *work);
void Item_Pie_FallRecovery(ItemObject *self, ItemWorkCommon *work);
void Item_Pie_FlightAndLockOn(ItemObject *self, ItemWorkCommon *work);

/* The pie's tick: thrown and locking on, then its reaction (in the face of
 * the kart it hit, spin down at a wall, circle back when pushed, else fall
 * and fade). */
void Item_Tick_Pie(ItemObject *self) {
    ItemWorkCommon *work = &self->common;
    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_B_02_PIE);
        self->StartActiveWithPriority(ITEMPRI_LIGHT);
    case ITEM_STATE_ACTIVE:
        Item_Pie_FlightAndLockOn(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART: Item_Pie_SplatOnFace(self, work); break;
        case ITEM_REACT_BLOCKED: Item_Pie_FallRecovery(self, work); break;
        case ITEM_REACT_TETHER:
            PieItem_TetherToKart(self, work);
            break;
        case ITEM_REACT_ITEM_HIT: Item_Pie_FallRecovery(self, work); break;
        case ITEM_REACT_PUSHED:
            PieItem_OrbitBack(self, work);
            break;
        case ITEM_REACT_WALL:
            PieItem_SpinDown(self, work);
            break;
        case ITEM_REACT_LANDED: Item_Pie_FallRecovery(self, work); break;
        case ITEM_REACT_FELL: Item_Pie_FallRecovery(self, work); break;
        }
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    Timers_Tick(work->timers);
}

static void PieItem_React(ItemObject *self, int mode)
{
    self->React(mode);
}

/* The sub steps of a thrown pie (0 is ITEM_STEP_SETUP). */
enum PieThrownSubStep {
    PIE_FLY = 1,  /* 30 frames homing */
    PIE_FALL = 2,
    PIE_FLIP = 3, /* landed: turns face down */
    PIE_SLIDE = 4 /* slides on until it stops (ITEM_REACT_LANDED) */
};

/* Cream flies in every direction. `direction`: PIESPLASH_*. */
static inline void SplashCream(ItemObject *self, ItemWorkCommon *work, int direction, float angle)
{
    for (int i = 0; i < 8; ++i) {
        DrawEffect *effect = DrawEffect_SpawnDirect(Effect_HitSplash_Update);
        if (effect) InitializeParticle(effect, self, work, direction, angle);
    }
}

static inline void PointAlongPath(ItemObject *self)
{
    self->rotation.x = AngleStepTowards_Shortest(self->rotation.x,
                                                 DEG_TO_RAD(90.0f) + Vec3_ToPitch(&self->velocity),
                                                 DEG_TO_RAD(10.0f));
}

static inline void SlideAhead(ItemObject *self, float speed)
{
    Vec3_Set(&self->velocity, 0.0f, 0.0f, speed);
    Vec2_RotateY(&self->velocity, &self->velocity, self->rotation.y);
}

static inline void FreeItemSet(ItemWorkCommon *work)
{
    work->child->FreeToPool();
    work->child = 0;
}

/* The pies in the hand, until they are thrown or taken away. */
static inline void TickInHand(ItemObject *self, ItemWorkCommon *work) {
    self->HoldOnItemSetHand(work->child, ITEMHOLD_FADE_IN, 0.0f, 0.0f, 0.9f);
    self->HideInFirstPerson(work->driver);
    switch (work->launch) {
    case ITEM_LAUNCH_RELEASE:
        self->LetGo(&work->launch);
        FreeItemSet(work);
        Item_InitLaunchFromKart(10.0f, 0.0f, self, 0);
        self->NextStep();
        break;
    case ITEM_LAUNCH_DISCARD:
        work->launch = 0;
        FreeItemSet(work);
        self->Finish();
        break;
    }
}

/* Held at the hand until used (with variant set it starts thrown); thrown, it
 * homes in on karts for 30 frames and falls. On the ground it turns face down
 * and slides to a stop. It splashes (SE_PIE_HIT) on a kart, a block, an item
 * hit or a wall, and reacts to each; a reflector shield turns it aside. */
void Item_Pie_FlightAndLockOn(ItemObject *self, ItemWorkCommon *work)
{
    Vec head, wallNormal;
    int alive, hitGround;
    float height, angle;
    switch (self->step) {
    case ITEM_STEP_SETUP:
        if (self->variant != ITEMORIGIN_HAND) {
            Item_BendVelocityByGroundProbe(&self->velocity, self->position, self->rotation.y, 10.0f, 0.0f);
            KartDriver_TransformWorldToLocalY0(&self->position, self->position, work->driver);
            self->scale = 2.0f;
            self->sprite.alpha = 1.0f;
            self->sprite.animated = 1;
            self->SetStep(ITEM_STEP_THROWN);
            return;
        }
        self->NextStep();
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.SetMatrixSourceEnabled(1);
            work->child = ItemObject_AllocItemSetEffect();
            self->BeginFadeIn();
            ++self->subStep;
        case ITEM_STEP_RUN:
            TickInHand(self, work);
        }
        return;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case PIE_FLIP:
        case PIE_SLIDE:
            break;
        case ITEM_STEP_SETUP:
            self->HitOnWithShadow();
            ItemObject_GetGroundTypeAt(self->position, &work->groundY);
            work->groundY = self->position.y - work->groundY;
            Timers_Start(work->timers, 30);
            work->timers[2] = 0;
            ++self->subStep;
        case PIE_FLY:
            self->AccelForClass(6.0f, 6.0f);
            RaceVoice_OnItemMove(&self->position);
            self->HomingScanAndSteer(&self->rotation.y, 1);
            if (work->timers[0] == 0) ++self->subStep;
            break;
        case PIE_FALL:
            self->velocity.y += -0.05f;
            self->HomingScanAndSteer(&self->rotation.y, 1);
            break;
        }
        self->EaseScale(2.0f);
        switch (self->CheckCollision()) {
        case ITEMCOLL_HIT: {
            self->SayHit(work->driver);
            self->DispatchHit(0, 0, 0);
            work->target = ItemTracker_GetTargetKart(self);
            self->HitOff();
            SoundMgr_PlaySE_Positional(SE_PIE_HIT, self->position);
            SplashCream(self, work, PIESPLASH_UP, 0.0f);
            work->target->GetJointTranslation(KARTJOINT_HEAD, &head);
            if (Vec3_Distance(&self->position, &head) < 20.0f) {
                PieItem_React(self, ITEM_REACT_HIT_KART);
                return;
            }
            self->PopUp(0.2f);
            PieItem_React(self, ITEM_REACT_BLOCKED);
            return;
        }
        case ITEMCOLL_BLOCKED:
            self->SayBlocked(work->driver);
            work->target = ItemTracker_GetTargetKart(self);
            self->HitOff();
            SoundMgr_PlaySE_Positional(SE_PIE_HIT, self->position);
            self->PopUp(0.2f);
            PieItem_React(self, ITEM_REACT_BLOCKED);
            return;
        case ITEMCOLL_DEFLECTED:
            self->SayDeflected(work->driver);
            work->homing = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                            self->position, self->velocity);
            self->FaceVelocityOffTrack();
            work->timers[2] = 5;
            break;
        case ITEMCOLL_HELD:
            self->SayHeld(work->driver);
            work->target = ItemTracker_GetTargetKart(self);
            self->HitOff();
            PieItem_React(self, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT: ItemTracker_SetTrackPhase(self, 1); break;
        }
        self->BackOnTrackAfter(work->timers[2]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                SoundMgr_PlaySE_Positional(SE_PIE_HIT, self->position);
                SplashCream(self, work, PIESPLASH_UP, 0.0f);
                self->KnockUp(0.1f);
                PieItem_React(self, ITEM_REACT_ITEM_HIT);
                return;
            }
            SplashCream(self, work, PIESPLASH_STILL, 0.0f);
            PieItem_React(self, ITEM_REACT_PUSHED);
            return;
        }
        if (self->CheckWallCollision(&wallNormal)) {
            self->Stop();
            if (self->subStep == PIE_FLY || self->subStep == PIE_FALL) {
                self->HitOff();
                work->wallYaw = Vec3_ToYaw(&wallNormal);
                SoundMgr_PlaySE_Positional(SE_PIE_HIT, self->position);
                angle = work->wallYaw;
                SplashCream(self, work, PIESPLASH_BACK, angle);
                PieItem_React(self, ITEM_REACT_WALL);
                return;
            }
        }
        if (self->subStep == PIE_FLY) {
            alive = Item_AdvanceProjectileSimple(15.0f, 15.0f, self, &work->groundY);
            PointAlongPath(self);
        } else {
            if (self->subStep != PIE_SLIDE)
                angle = 5.0f * sinf(self->rotation.x);
            else
                angle = 0.0f;
            alive = self->AdvanceFallingDrop(angle, &hitGround, &height);
            if (alive) switch (self->subStep) {
            case PIE_FALL:
                PointAlongPath(self);
                if (hitGround) {
                    SoundMgr_PlaySE_Positional(SE_PIE_HIT, self->position);
                    work->splatSpeed = Vec3_Magnitude(&self->velocity);
                    SlideAhead(self, 0.5f * work->splatSpeed);
                    ++self->subStep;
                    return;
                }
                break;
            case PIE_FLIP: {
                self->position.y = angle * self->scale + height;
                if (work->timers[1] == 0) {
                    DrawEffect_ItemHitOriented_Spawn(self->position, self->velocity, HITFX_MEDIUM);
                    work->timers[1] = 3;
                }
                float groundPitch = Angle_Wrap(DEG_TO_RAD(180.0f) +
                                               Item_ProbeForwardGroundPitch(self->position,
                                               self->rotation.y, 5.0f, self->position.y - height));
                self->rotation.x = AngleStepForward_OrSnap(self->rotation.x, groundPitch, DEG_TO_RAD(10.0f));
                if (self->rotation.x == groundPitch) {
                    SplashCream(self, work, PIESPLASH_FORWARD, 0.0f);
                    SlideAhead(self, 0.6f * work->splatSpeed);
                    ++self->subStep;
                    return;
                }
                break;
            }
            case PIE_SLIDE:
                self->position.y = height;
                if (work->timers[1] == 0) {
                    DrawEffect_ItemHitOriented_Spawn(self->position, self->velocity, HITFX_MEDIUM);
                    work->timers[1] = 3;
                }
                self->rotation.x = Angle_Wrap(DEG_TO_RAD(180.0f) +
                                              Item_ProbeForwardGroundPitch(self->position,
                                              self->rotation.y, 5.0f, 0.0f));
                Vec3_Scale(0.85f, &self->velocity, &self->velocity);
                self->velocity.y = 0.0f;
                if (Vec3_Magnitude(&self->velocity) < 0.3f) {
                    self->HitOffAndStop();
                    PieItem_React(self, ITEM_REACT_LANDED);
                    return;
                }
                break;
            }
        }
        if (!alive) {
            self->HitOff();
            PieItem_React(self, ITEM_REACT_FELL);
        }
        break;
    }
}

/* Blocked, hit by an item, off the course, out of time or come to rest:
 * falls (off the kart it struck, if any; not once at rest), turning over,
 * and fades after 10 frames (at once on the time-out). */
void Item_Pie_FallRecovery(ItemObject *self, ItemWorkCommon *work)
{
    Vec initialKartPosition;
    switch (self->step) {
    case ITEM_STEP_SETUP: {
        ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        if (self->mode != ITEM_REACT_TIMEOUT)
            work->timers[0] = 10;
        else
            work->timers[0] = 0;
        if (self->mode == ITEM_REACT_LANDED)
            self->velocity.y = 0.0f;
        if (work->target) {
            self->HoldToKart(work, &initialKartPosition);
        }
        ++self->step;
        break;
    }
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0 && self->FadeStep(0.05f)) {
        self->Finish();
        return;
    }
    if (!work->target) {
        float height;
        if (self->mode != ITEM_REACT_LANDED)
            self->velocity.y += -0.1f;
        self->FollowGround(height, work->groundY);
    } else {
        Vec currentKartPosition;
        work->vel.y += -0.1f;
        self->MoveWithKart(work, &currentKartPosition);
    }
    switch (self->mode) {
    case ITEM_REACT_BLOCKED:
        Angle_TurnBackBy(self->rotation.x, 10.0f);
        break;
    case ITEM_REACT_ITEM_HIT:
        Angle_TurnBackBy(self->rotation.x, 10.0f);
        break;
    case ITEM_REACT_FELL:
        Angle_TurnBy(self->rotation.x, 10.0f);
        break;
    case ITEM_REACT_LANDED:
    default:
        break;
    }
    self->EaseScale(2.0f);
    self->HideInFirstPerson(work->target);
}

/* ITEM_REACT_HIT_KART: the pie sits in the face of the kart it hit (its
 * KARTJOINT_HEAD), backed up along its path to where it met the kart, turned
 * to face the head, and fades after 30 frames. The chosen radius stays in
 * the scale expression, so it is a temporary across the magnitude call. */
void Item_Pie_SplatOnFace(ItemObject *self, ItemWorkCommon *work)
{
    Matrix44 world;
    Matrix44 inverse;
    Vec head;
    work->target->GetJointMatrix44(KARTJOINT_HEAD, world.m);
    Mtx44_GetTranslation_ColMajor(&head, world.m);
    switch (self->step) {
    case ITEM_STEP_SETUP: {
        float yaw = Vec3_ToYaw(&self->velocity);
        for (;;) {
            if (Math_FAbs(Vec3_HorizontalYawTo(&self->position, &head) - yaw) < DEG_TO_RAD(90.0f))
                break;
            Vec3_Subtract_DestFirst(&self->position, &self->position, &self->velocity);
        }
        Mtx44_Inverse_GaussJordan(inverse.m, world.m);
        Mtx44_TransformVec3(&work->anchor, inverse.m, self->position);
        if (work->anchor.y < 0.0f)
            work->anchor.y = 0.0f;
        Vec3_SetLength(&work->anchor, &work->anchor, 5.0f);
        self->Stop();
        work->timers[0] = 30;
        self->sprite.castShadow = 0;
        ++self->step;
        break;
    }
    case ITEM_STEP_RUN: break;
    }
    /* How far from the head joint, per character; the last two have no entry
     * (docs/notes/original_bugs.md). */
    float radius[11] = { 3.5f, 4.0f, 2.5f, 3.0f, 3.5f, 3.0f, 3.0f, 3.0f, 4.0f, 4.0f, 2.0f };
    Vec3_Scale((1.0f / Vec3_Magnitude(&work->anchor)) *
        radius[work->target->GetCharaIndex()], &work->anchor, &work->anchor);
    if (work->timers[0] == 0 && self->FadeStep(0.05f)) {
        self->Finish();
        return;
    }
    self->EaseScale(work->target->GetItemSizeFactor());
    Mtx44_TransformVec3(&self->position, world.m, work->anchor);
    self->rotation.y = AngleStepTowards_Shortest(self->rotation.y,
        Vec3_HorizontalYawTo(&self->position, &head), DEG_TO_RAD(10.0f));
    self->rotation.x = AngleStepTowards_Shortest(self->rotation.x,
        Angle_Wrap(DEG_TO_RAD(90.0f) + Vec3_PitchTo(&self->position, &head)), DEG_TO_RAD(10.0f));
    self->HideInFirstPerson(work->target);
}

static void PieItem_TetherToKart(ItemObject *self, ItemWorkCommon *work)
{
    self->ReturnToOwner(&work->angle, &work->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

static void PieItem_OrbitBack(ItemObject *self, ItemWorkCommon *work)
{
    self->OrbitHitter(&work->anchor, &work->timers[0], 2.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}

/* Against a wall: it tips onto its side and turns to the way the wall faces
 * more and more slowly, its scale easing to 2, and fades after 10 frames. */
static void PieItem_SpinDown(ItemObject *self, ItemWorkCommon *work)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        work->timers[0] = 10;
        work->turnRate = DEG_TO_RAD(20.0f);
        self->sprite.castShadow = 0;
        ++self->step;
        break;
    case ITEM_STEP_RUN: break;
    }
    if (work->timers[0] == 0 && self->FadeStep(0.05f)) {
        self->Finish();
        return;
    }
    work->turnRate *= 0.8f;
    self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, DEG_TO_RAD(90.0f), DEG_TO_RAD(10.0f));
    self->rotation.y = AngleStepTowards_Shortest(self->rotation.y, work->wallYaw, work->turnRate);
    self->EaseScale(2.0f);
}

/* One splash particle of the pie at its position, thrown as `kind`
 * (PieSplash) says; `angle` is for PIESPLASH_BACK. */
static void InitializeParticle(DrawEffect *effect, ItemObject *self, ItemWorkCommon *work, int kind, float angle)
{
    Vec velocity;
    effect->variant = HITSPLASH_PIE;
    Vec3_Copy(&effect->pos, &self->position);
    Vec3_Set(&velocity, 0.0f, 0.0f, Rand_RangeFloat(1.0f, 1.5f));
    if (kind == PIESPLASH_UP) {
        Vec2_RotateX(&velocity, &velocity, Rand_Angle(-90.0f, -30.0f));
        Vec2_RotateY(&velocity, &velocity, Rand_Angle(-180.0f, 180.0f));
    } else if (kind == PIESPLASH_STILL) {
        Vec3_Set(&velocity, 0.0f, 0.0f, 0.0f);
    } else if (kind == PIESPLASH_BACK) {
        Vec2_RotateX(&velocity, &velocity, Rand_Angle(-90.0f, -30.0f));
        Vec2_RotateY(&velocity, &velocity, Angle_Wrap(DEG_TO_RAD(Rand_RangeFloat(90.0f, 270.0f)) + angle));
    } else {
        Vec2_RotateY(&velocity, &velocity, Rand_Angle(-180.0f, 180.0f));
        Vec2_RotateX(&velocity, &velocity, Angle_Wrap(DEG_TO_RAD(Rand_RangeFloat(30.0f, 90.0f)) + self->rotation.x));
        Vec2_RotateY(&velocity, &velocity, self->rotation.y);
    }
    Vec3_Copy(&effect->vel, &velocity);
    effect->work.driver = work->target;
    if (kind == PIESPLASH_STILL) effect->work.item = self->hitBy;
}
