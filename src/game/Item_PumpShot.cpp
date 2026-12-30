/* 0x80113F30..0x80115474: the pump (ITEM_PUMP, it_w_09_pump.dat) and its
 * shot. */
#include "game/DegToRad.h"
#include "game/ItemPlaceInline.h"
#include "game/AngleTurnInline.h"
#include "game/SoundIds.h"
#include "game/ItemReactInline.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemOrbitInline.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/types/LauncherItemWork.h"
#include "game/types/DrawEffect.h"
#include "game/ItemEffectBusPrivate.h"

#include "game/ItemTracker.h"
#include "game/Item.h"
#include "game/ItemObjectManager.h"
#include "game/ItemAlias.h"
#include "game/DrawEffectSpawn.h"
#include "game/DrawEffectSpriteFx.h"
#include "game/SoundMgr_SE.h"
#include "game/clGame.h"
#include "game/DrawEffectFollowFx.h"
#include "game/DrawEffectHitFx.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/DrawEffectSmokeFx.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemTicks.h"
#include "game/AnimState.h"
#include "game/KartItem.h"
#include "game/types/AnimEntry.h"
#include "game/DrawEffectScatter.h"
#include "game/ItemHitVoice.h"
#include "game/RandAngleInline.h"

/* The animations of the pump's model. */
enum PumpAnim {
    PUMPANIM_READY = 0,
    PUMPANIM_SWING = 1,
    PUMPANIM_HELD = 2
};

/* The pump (ITEM_PUMP, it_w_09_pump.dat on its stand it_w_09_pump_dodai.dat).
 * Held in the hand (Item_Pump_Held), then mounted on the kart for 600
 * frames while the kart carries ITEMFX_PUMP (Item_Pump_MountedAimFire): it
 * swings from side to side and fires a ball 10 frames after each pump
 * stroke, aimed at the nearest kart within 100 units and 15 degrees of its
 * aim if there is one (ITEM_PUMP_HIT, Item_Tick_PumpShot;
 * it_w_09_pump_ball.dat), then fades. A ball flies
 * homing for 300 frames; it splats ink on a kart or an item it hits
 * (Item_PumpShot_InkSplat), bursts sideways at a wall, fades at the end of
 * its time and, pushed, circles the pusher. */

/* The unit's initialised small data (.sdata 0x806CF400..0x806CF428). */
int g_pumpModelIndex = ITEMMODEL_IT_W_09_PUMP;
float g_pumpHandHeight = 1.0f;
float g_pumpHandYaw = DEG_TO_RAD(-150.0f);
float g_pumpHandScale = 0.8f;
float g_pumpSwingStep = DEG_TO_RAD(4.0f);
float g_pumpSwingMax = DEG_TO_RAD(60.0f);
float g_pumpAimRadius = 100.0f;
float g_pumpAimCone = DEG_TO_RAD(15.0f);
int g_pumpStandModelIndex = ITEMMODEL_IT_W_09_PUMP_DODAI; /* the stand on the kart */
extern Vec g_pumpMountOffsets[CHARA_COUNT];

/* The pump's nozzle joint (where shots leave) and its body joint. */
static const char sNozzleJoint[] = "item_jnt26_1_joint";
static const char sBodyJoint[] = "item_jnt25_1_joint";

/* This unit's .data, 0x80421DC8..0x80421F20. */
int g_pumpAnimACh8Keys[4] = { 0, 9, 15, -2 };
float g_pumpAnimACh8Values[3] = { 1.0f, 1.3f, 1.0f };
int g_pumpAnimACh9Keys[5] = { 0, 4, 10, 15, -2 };
float g_pumpAnimACh9Values[4] = { 1.0f, 2.0f, 1.0f, 1.0f };
int g_pumpAnimACh10Keys[6] = { 0, 6, 10, 13, 15, -2 };
float g_pumpAnimACh10Values[5] = { 1.0f, 2.0f, 1.2f, 1.0f, 1.0f };
AnimEntry g_pumpAnimA[7] = {
    { ANIMTRACK_KEYS, &g_pumpAnimACh8Keys },
    { ANIMTRACK_SCALE_X, &g_pumpAnimACh8Values },
    { ANIMTRACK_KEYS, &g_pumpAnimACh9Keys },
    { ANIMTRACK_SCALE_Y, &g_pumpAnimACh9Values },
    { ANIMTRACK_KEYS, &g_pumpAnimACh10Keys },
    { ANIMTRACK_SCALE_Z, &g_pumpAnimACh10Values },
    { ANIMTRACK_END, 0 }
};
int g_pumpAnimBCh8Keys[5] = { 0, 4, 9, 15, -2 };
float g_pumpAnimBCh8Values[4] = { 1.0f, 1.1f, 1.55f, 1.0f };
int g_pumpAnimBCh9Keys[6] = { 0, 5, 10, 12, 15, -2 };
float g_pumpAnimBCh9Values[5] = { 1.0f, 0.25f, 1.625f, 0.84f, 1.0f };
int g_pumpAnimBCh10Keys[6] = { 0, 5, 10, 12, 15, -2 };
float g_pumpAnimBCh10Values[5] = { 1.0f, 0.36f, 1.33f, 1.0f, 1.0f };
AnimEntry g_pumpAnimB[7] = {
    { ANIMTRACK_KEYS, &g_pumpAnimBCh8Keys },
    { ANIMTRACK_SCALE_X, &g_pumpAnimBCh8Values },
    { ANIMTRACK_KEYS, &g_pumpAnimBCh9Keys },
    { ANIMTRACK_SCALE_Y, &g_pumpAnimBCh9Values },
    { ANIMTRACK_KEYS, &g_pumpAnimBCh10Keys },
    { ANIMTRACK_SCALE_Z, &g_pumpAnimBCh10Values },
    { ANIMTRACK_END, 0 }
};

/* Where the pump sits on each kart, by KartDriver::GetCharaIndex. */
Vec g_pumpMountOffsets[CHARA_COUNT] = {
    { 0.0f, 3.0f, 0.0f }, { 0.0f, 4.0f, 0.0f }, { 0.0f, 2.0f, 0.0f },
    { 0.0f, 2.5f, 0.0f }, { 0.0f, 1.0f, -2.5f }, { 0.0f, 3.0f, 0.0f },
    { 0.0f, 1.5f, -0.5f }, { 0.0f, 3.0f, 0.0f }, { 0.0f, 4.0f, 0.0f },
    { 0.0f, 4.0f, 0.0f }, { 0.0f, 2.0f, 0.0f }, { 0.0f, 2.5f, 0.0f },
    { 0.0f, 1.5f, -1.0f }
};

/* Defined below. */
static void Item_PumpShot_GroundFade(ItemObject *self, ItemWorkCommon *work);
static void Item_PumpShot_SideBurst(ItemObject *self, ItemWorkCommon *work);
static void Item_PumpShot_OrbitBack(ItemObject *self, ItemWorkCommon *work);
static void Item_PumpShot_InkSplat(ItemObject *self, ItemWorkCommon *work);
void Item_PumpShot_Homing(ItemObject *self, ItemWorkCommon *work);
void Item_Pump_MountedAimFire(ItemObject *self, LauncherItemWork *work);
void Item_Pump_Held(ItemObject *self, LauncherItemWork *work);

/* The pump: the pump and its stand (child), in the driver's hand until it
 * is used, then mounted on the kart and firing. */
void Item_Tick_Pump(ItemObject *self) {
    LauncherItemWork *work = (LauncherItemWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(g_pumpModelIndex);
        self->sprite.SetMatrixSourceEnabled(1);
        self->sprite.flags = SPRITE_OWN_ANIM;
        work->child = ItemObject_AllocFromPool(Item_Tick_Null);
        if (work->child) {
            work->child->sprite.Init(g_pumpStandModelIndex);
            work->child->sprite.SetMatrixSourceEnabled(1);
        }
        work->animA = AnimStatePool_Alloc(g_pumpAnimA);
        work->animB = AnimStatePool_Alloc(g_pumpAnimB);
        self->SetState(ITEM_STATE_ACTIVE);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            Item_Pump_Held(self, work);
            break;
        case ITEM_STEP_RUN:
            Item_Pump_MountedAimFire(self, work);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        break;
    case ITEM_STATE_DONE:
        if (work->animA) {
            AnimStatePool_Free(work->animA);
        }
        if (work->animB) {
            AnimStatePool_Free(work->animB);
        }
        if (work->child) {
            work->child->FreeToPool();
        }
        self->FreeToPool();
        return;
    }
    Timers_Tick(work->timers);
}

/* The pump in the driver's hand: shows it when the driver uses it
 * (ITEM_LAUNCH_RELEASE) and goes on to mounting, or drops it when it is taken
 * away (ITEM_LAUNCH_DISCARD). */
void Item_Pump_Held(ItemObject *self, LauncherItemWork *work) {
    float rotMtx[4][4];
    float spriteMtx[4][4];

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.SetAnim(PUMPANIM_HELD);
        self->sprite.alpha = 0.0f;
        self->subStep++;
    case ITEM_STEP_RUN:
        Item_BuildLocalTransformFromHandJoint(g_pumpHandHeight, g_pumpHandYaw, g_pumpHandScale, self, ITEMHOLD_FADE_IN);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            work->launch = 0;
            self->sprite.alpha = 1.0f;
            self->NextStep();
            break;
        case ITEM_LAUNCH_DISCARD:
            work->launch = 0;
            self->Finish();
            break;
        }
        break;
    }
    if (work->driver->IsFirstPersonViewer()) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    Matrix4_Identity(rotMtx);
    Matrix4_PreMultiplyRotY(DEG_TO_RAD(90.0f), rotMtx, rotMtx);
    self->GetMatrix44(spriteMtx);
    Matrix4_Multiply(spriteMtx, rotMtx, spriteMtx);
    self->sprite.SetMatrix(spriteMtx);
    self->sprite.TickAnim();
    if (work->child) {
        Mtx_Copy(work->child->sprite.matrix, self->sprite.matrix);
        ItemObject *shot = work->child;
        shot->PositionFromMatrix();
        work->child->sprite.animated = self->sprite.animated;
        work->child->sprite.alpha = self->sprite.alpha;
    }
}

/* Places an effect's matrix so that its origin sits on the pump's nozzle
 * joint. */
inline void DrawEffect::PlaceAtNozzle(ItemObject *self) {
    float m[4][4];
    Vec jointPos;
    Vec tr;

    JointByName_GetWorldPosition(&jointPos, &self->sprite, sNozzleJoint);
    self->GetMatrix44(m);
    Mtx44_GetTranslation_ColMajor(&tr, m);
    Matrix4_PreMultiplyTranslation(-tr.x + jointPos.x, -tr.y + jointPos.y, -tr.z + jointPos.z, m, m);
    slot.SetMatrix(m);
}

/* Steps the two joint-scale animations and applies them to the item's
 * joints. */
static void ScaleJointsByAnim(ItemObject *self, AnimState *a, AnimState *b) {
    a->SetSpeed(0.0f);
    b->SetSpeed(0.0f);
    a->SetEnabledTimers(self->sprite.frame);
    b->SetEnabledTimers(self->sprite.frame);
    a->Step();
    b->Step();
    self->sprite.SetJointScaleByName(sBodyJoint, a->GetTotalScaleX(), a->GetTotalScaleY(),
                                     a->GetTotalScaleZ());
    self->sprite.SetJointScaleByName(sNozzleJoint, b->GetTotalScaleX(), b->GetTotalScaleY(),
                                     b->GetTotalScaleZ());
}

/* Fires a shot at the target from the pump's nozzle. */
static inline void FireShot(ItemObject *self, LauncherItemWork *work) {
    ItemObject *other = ItemObject_SpawnWithAlias(ITEM_PUMP_HIT);
    if (other != 0) {
        JointByName_GetWorldPosition(&other->position, &self->sprite, sNozzleJoint);
        other->rotation.y = Mtx_GetYawOfPosZ(work->driver->GetKartRootMtx());
        Angle_Turn(other->rotation.y, work->swing);
        other->common.SetUserFrom(*work);
        other->common.homing = work->target;
    }
}

/* The splash at the nozzle as it fires. */
static inline void SplashAtNozzle(ItemObject *self, LauncherItemWork *work) {
    DrawEffect *splat = DrawEffect_SpawnDirect(Effect_PompSplat_Spawn);
    splat->PlaceAtNozzle(self);
    splat->work.driver = work->driver;
    Effect_PompSplat_Spawn(splat);
}

/* The sub steps of the mounted pump (0 is ITEM_STEP_SETUP). */
enum PumpMountSubStep {
    PUMP_MOUNT = 1,     /* moves from where it was onto the kart */
    PUMP_RELOAD = 2,    /* restarts the swing animation */
    PUMP_SWING = 3,     /* swings and aims; fires after 10 frames */
    PUMP_FIRE_ANIM = 4, /* until the firing animation ends */
    PUMP_FADE_OUT = 5
};

/* The nozzle turns from side to side. */
static inline void Swing(LauncherItemWork *work) {
    if (work->swingRight) {
        work->swing += g_pumpSwingStep;
        if (g_pumpSwingMax < work->swing) {
            work->swing = g_pumpSwingMax;
            work->swingRight = 0;
        }
    } else {
        work->swing -= g_pumpSwingStep;
        if (work->swing < -g_pumpSwingMax) {
            work->swing = -g_pumpSwingMax;
            work->swingRight = 1;
        }
    }
}

/* The pump mounted on the kart for 600 frames (or until ITEMFX_PUMP
 * ends): swings left and right, and every cycle fires a shot (ITEM_PUMP_HIT)
 * at the nearest kart in the cone, with the nozzle splash and SE_PUMP_FIRE;
 * then fades out. */
void Item_Pump_MountedAimFire(ItemObject *self, LauncherItemWork *work) {
    float joint[4][4];
    float m[4][4];
    float prev[4][4];
    float r[4][4];
    Vec pos;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        work->timers[0] = 600;
        work->swing = 0.0f;
        work->swingRight = 0;
        work->mount = 0.0f;
        work->unk_01C = 0.0f;
        work->fire = 0;
        work->timers[2] = 60;
        self->subStep++;
    case PUMP_MOUNT:
        work->mount += 0.1f;
        if (1.0f < work->mount) {
            work->mount = 1.0f;
            self->subStep++;
        }
        break;
    case PUMP_RELOAD:
        work->timers[1] = 10;
        self->sprite.SetAnim(PUMPANIM_READY);
        self->subStep++;
    case PUMP_SWING:
        Swing(work);
        if (work->timers[1] == 0) {
            float yaw = Mtx_GetYawOfPosZ(work->driver->GetKartRootMtx());
            Angle_Turn(yaw, work->swing);
            work->driver->GetRootPosition(&pos);
            work->target = FindNearestDriverWithinConeAndRadius(pos, work->driver, 1, yaw, g_pumpAimCone,
                                                                g_pumpAimRadius);
            if (work->target != 0 && work->target->itemBus->HasFlag(ITEMFX_UNHITTABLE)) {
                work->target = 0;
            }
            work->fire = 1;
            self->sprite.SetAnim(PUMPANIM_SWING);
            self->subStep++;
        } else if (work->timers[0] == 0) {
            self->subStep = PUMP_FADE_OUT;
        }
        break;
    case PUMP_FIRE_ANIM:
        if (self->sprite.state == SPRITE_ANIM_DONE) {
            self->subStep = PUMP_RELOAD;
        }
        break;
    case PUMP_FADE_OUT:
        if (self->FadeStep(0.1f)) {
            self->Finish();
            return;
        }
        break;
    }

    self->HideInFirstPerson(work->driver);
    if (work->timers[2] == 0 && !work->driver->itemBus->HasFlag(ITEMFX_PUMP)) {
        work->timers[0] = 0;
    }

    work->driver->GetJointMatrix44(KARTJOINT_HEAD, joint);
    Matrix4_Identity(m);
    Matrix4_PreMultiplyRotY(DEG_TO_RAD(90.0f), m, m);
    Mtx44_Translate(m, m, g_pumpMountOffsets[work->driver->GetCharaIndex()]);
    Matrix4_Multiply(m, m, joint);
    if (self->subStep == PUMP_MOUNT) {
        if (work->child != 0) {
            work->child->GetMatrix44(prev);
        } else {
            self->GetMatrix44(prev);
        }
        Mtx44_Lerp(m, m, prev, work->mount);
    }
    if (work->child != 0) {
        work->child->sprite.SetMatrix(m);
        work->child->PositionFromMatrix();
        work->child->sprite.animated = self->sprite.animated;
        work->child->sprite.alpha = self->sprite.alpha;
    }

    self->scale = Mtx44_GetZAxisScale(m);
    Vec3_Set(&self->position, 0.0f, 1.0f, 0.0f);
    Mtx44_TransformVec3(&self->position, m, self->position);
    self->rotation.x = Mtx_GetPitchOfPosZ(work->driver->GetKartRootMtx());
    self->rotation.y = Mtx_GetYawOfPosZ(work->driver->GetKartRootMtx());
    Matrix4_Identity(r);
    Matrix4_PreMultiplyTranslation(0.0f, -1.0f, 0.0f, r, r);
    Matrix4_PreMultiplyRotY(DEG_TO_RAD(90.0f), r, r);
    Matrix4_PreMultiplyRotY(work->swing, r, r);
    Mtx44_Scale_Uniform(self->scale, r, r);
    Matrix4_PreMultiplyRotX(self->rotation.x, r, r);
    Matrix4_PreMultiplyRotY(self->rotation.y, r, r);
    Mtx44_Translate(r, r, self->position);
    self->sprite.SetMatrix(r);

    if (self->sprite.anim == PUMPANIM_SWING && work->animA && work->animB) {
        AnimState *const a = work->animA;
        AnimState *const b = work->animB;
        ScaleJointsByAnim(self, a, b);
    }

    int visible = self->sprite.animated;
    self->sprite.animated = 1;
    self->sprite.TickAnim();
    self->sprite.animated = visible;

    if (work->fire) {
        FireShot(self, work);
        if (self->sprite.animated) {
            SplashAtNozzle(self, work);
        }
        SoundMgr_PlaySE_Positional(SE_PUMP_FIRE, self->position);
        work->fire = 0;
    }
}

/* One pump shot (ITEM_PUMP_HIT, it_w_09_pump_ball.dat): homes in, and
 * splashes on a kart or an item, bounces round the kart that pushed it,
 * bursts on a wall or sinks when its time is up. */
void Item_Tick_PumpShot(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_W_09_PUMP_BALL);
        self->hitPriority = ITEMPRI_LIGHT;
        self->hitState = ITEMHIT_OFF;
        self->scale = 3.0f;
        self->SetState(ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        Item_PumpShot_Homing(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_PumpShot_InkSplat(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_PumpShot_InkSplat(self, work);
            break;
        case ITEM_REACT_PUSHED:
            Item_PumpShot_OrbitBack(self, work);
            break;
        case ITEM_REACT_WALL:
            Item_PumpShot_SideBurst(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_PumpShot_GroundFade(self, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        self->FreeToPool();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    Timers_Tick(work->timers);
}

/* Flies at the target for 300 frames; a hit kart gets the ink drip
 * (Effect_PompInkDrip_Update). */
void Item_PumpShot_Homing(ItemObject *self, ItemWorkCommon *work) {
    Vec wallN;
    Vec wallPos;
    float speedCap;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        speedCap = (g_ccClass == CCCLASS_50) ? 12.0f : 17.0f;
        Item_BendVelocityByGroundProbe(&self->velocity, self->position, self->rotation.y, speedCap, 0.0f);
        self->HitOnWithShadow();
        ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        work->groundY = self->position.y - work->groundY;
        Timers_Start(work->timers, 300);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    self->HomingScanAndSteer(&self->rotation.y, 0);
    self->AccelForClass(12.0f, 17.0f);
    self->EaseScale(3.0f);
    int collision = self->CheckCollision();
    switch (collision) {
    case ITEMCOLL_HIT:
        self->SayHit(work->driver);
    case ITEMCOLL_BLOCKED:
        self->SayIfBlocked(work, collision);
        work->target = ItemTracker_GetTargetKart(self);
        if (collision == ITEMCOLL_HIT) {
            self->DispatchHit(0, 0, 0);
            if (work->target->effectsEnabled != 0) {
                DrawEffect *drip = DrawEffect_SpawnDirect(Effect_PompInkDrip_Update);
                drip->work.driver = work->target;
            }
        }
        self->HitOff();
        SoundMgr_PlaySE_Positional(SE_PUMP_SPLASH, self->position);
        self->React(ITEM_REACT_HIT_KART);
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
            self->Stop();
            SoundMgr_PlaySE_Positional(SE_PUMP_SPLASH, self->position);
            self->React(ITEM_REACT_ITEM_HIT);
            return;
        }
        self->React(ITEM_REACT_PUSHED);
        return;
    }
    if (self->CheckWallCollision(&wallN, &wallPos) != 0) {
        self->HitOff();
        self->position.x = wallPos.x;
        self->position.z = wallPos.z;
        self->Stop();
        self->rotation.y = Vec3_ToYaw(&wallN);
        SoundMgr_PlaySE_Positional(SE_PUMP_SPLASH, self->position);
        self->React(ITEM_REACT_WALL);
        return;
    }
    if (Item_AdvanceProjectileSimple(15.0f, 1.0f, self, &work->groundY) == 0) {
        self->HitOff();
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        return;
    }
    if (work->timers[0] != 0) {
        return;
    }
    self->HitOffAndReact(ITEM_REACT_TIMEOUT);
}

/* Five ink blots flung up from the hit, then the shot is gone. */
static void Item_PumpShot_InkSplat(ItemObject *self, ItemWorkCommon *work) {
    for (int i = 0; i < 5; i++) {
        DrawEffect *splat = DrawEffect_SpawnDirect(Effect_InkSplat_Update);
        if (splat) {
            splat->variant = HITSPLASH_INK;
            Vec3_Copy(&splat->pos, &self->position);
            Vec3_Set(&splat->vel, 0.0f, 0.0f, Rand_RangeFloat(0.8f, 1.2f));
            splat->Scatter(-90.0f, -30.0f);
            splat->work.driver = work->target;
        }
    }
    self->sprite.animated = 0;
    self->state = ITEM_STATE_DONE;
}

/* Pushed by a kart: splashes and circles that kart for 30 frames. */
static void Item_PumpShot_OrbitBack(ItemObject *self, ItemWorkCommon *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP: {
        for (int i = 0; i < 5; i++) {
            DrawEffect *splash = DrawEffect_SpawnDirect(Effect_HitSplash_Update);
            if (splash) {
                splash->variant = HITSPLASH_INK;
                Vec3_Copy(&splash->pos, &self->position);
                splash->work.item = self->hitBy;
            }
        }
        self->BeginOrbitHitterFor(&work->anchor, &work->timers[0], 30);
        self->step++;
    }
    case ITEM_STEP_RUN:
        break;
    }
    self->EaseScale(3.0f);
    self->OrbitThenFinish(&work->anchor, work->timers[0], DEG_TO_RAD(30.0f), DEG_TO_RAD(15.0f));
}

/* On a wall: five ink blots flung back from it and an ink mark on the
 * wall (Effect_RakugakiInk_Update). */
static void Item_PumpShot_SideBurst(ItemObject *self, ItemWorkCommon *work) {
    DrawEffect *splat;
    for (int i = 0; i < 5; i++) {
        splat = DrawEffect_SpawnDirect(Effect_InkSplat_Update);
        if (splat) {
            splat->variant = HITSPLASH_INK;
            Vec3_Copy(&splat->pos, &self->position);
            Vec3_Set(&splat->vel, 0.0f, 0.0f, Rand_RangeFloat(0.8f, 1.2f));
            Vec2_RotateX(&splat->vel, &splat->vel, Rand_Angle(-90.0f, -30.0f));
            Vec2_RotateY(
                &splat->vel, &splat->vel,
                Angle_Wrap(DEG_TO_RAD(Rand_RangeFloat(90.0f, 270.0f)) + self->rotation.y));
        }
    }
    splat = DrawEffect_SpawnDirect(Effect_RakugakiInk_Update);
    if (splat) {
        Vec3_Copy(&splat->pos, &self->position);
        Vec3_Set(&splat->rot, 0.0f, DEG_TO_RAD(180.0f) + self->rotation.y, 0.0f);
    }
    self->sprite.animated = 0;
    self->state = ITEM_STATE_DONE;
}

/* Time is up: drops to the ground and fades. */
static void Item_PumpShot_GroundFade(ItemObject *self, ItemWorkCommon *work) {
    self->DropAndFade(&work->groundY, 3.0f, 15.0f);
}
