/* 0x80113F30..0x80115474: the pump (ITEM_PUMP, it_w_09_pump.dat) and its
 * shot. */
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
struct Vec;
struct KartDriver;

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
int g_pumpModelIndex = 0x97; /* it_w_09_pump.dat */
float g_pumpHandHeight = 1.0f;
float g_pumpHandYaw = -2.6179934f;
float g_pumpHandScale = 0.8f;
float g_pumpSwingStep = 0.069813155f;
float g_pumpSwingMax = 1.0471973f;
float g_pumpAimRadius = 100.0f;
float g_pumpAimCone = 0.26179934f;
int g_pumpStandModelIndex = 0x98; /* it_w_09_pump_dodai.dat, the stand on the kart */
extern Vec g_pumpMountOffsets[CHARA_COUNT];

/* The pump's nozzle joint (where shots leave) and its body joint. */
static const char sNozzleJoint[] = "item_jnt26_1_joint";
static const char sBodyJoint[] = "item_jnt25_1_joint";

/* --- owned .data 0x80421DC8..0x80421F20 (tools/own_data.py) --- */
int g_pumpAnimACh8Keys[4] = { 0, 9, 15, -2 };
float g_pumpAnimACh8Values[3] = { 1.0f, 1.3f, 1.0f };
int g_pumpAnimACh9Keys[5] = { 0, 4, 10, 15, -2 };
float g_pumpAnimACh9Values[4] = { 1.0f, 2.0f, 1.0f, 1.0f };
int g_pumpAnimACh10Keys[6] = { 0, 6, 10, 13, 15, -2 };
float g_pumpAnimACh10Values[5] = { 1.0f, 2.0f, 1.2f, 1.0f, 1.0f };
AnimEntry g_pumpAnimA[7] = {
    { ANIMTRACK_KEYS, { 0, 0, 0 }, &g_pumpAnimACh8Keys },
    { ANIMTRACK_SCALE_X, { 0, 0, 0 }, &g_pumpAnimACh8Values },
    { ANIMTRACK_KEYS, { 0, 0, 0 }, &g_pumpAnimACh9Keys },
    { ANIMTRACK_SCALE_Y, { 0, 0, 0 }, &g_pumpAnimACh9Values },
    { ANIMTRACK_KEYS, { 0, 0, 0 }, &g_pumpAnimACh10Keys },
    { ANIMTRACK_SCALE_Z, { 0, 0, 0 }, &g_pumpAnimACh10Values },
    { ANIMTRACK_END, { 0, 0, 0 }, 0 }
};
int g_pumpAnimBCh8Keys[5] = { 0, 4, 9, 15, -2 };
float g_pumpAnimBCh8Values[4] = { 1.0f, 1.1f, 1.55f, 1.0f };
int g_pumpAnimBCh9Keys[6] = { 0, 5, 10, 12, 15, -2 };
float g_pumpAnimBCh9Values[5] = { 1.0f, 0.25f, 1.625f, 0.84f, 1.0f };
int g_pumpAnimBCh10Keys[6] = { 0, 5, 10, 12, 15, -2 };
float g_pumpAnimBCh10Values[5] = { 1.0f, 0.36f, 1.33f, 1.0f, 1.0f };
AnimEntry g_pumpAnimB[7] = {
    { ANIMTRACK_KEYS, { 0, 0, 0 }, &g_pumpAnimBCh8Keys },
    { ANIMTRACK_SCALE_X, { 0, 0, 0 }, &g_pumpAnimBCh8Values },
    { ANIMTRACK_KEYS, { 0, 0, 0 }, &g_pumpAnimBCh9Keys },
    { ANIMTRACK_SCALE_Y, { 0, 0, 0 }, &g_pumpAnimBCh9Values },
    { ANIMTRACK_KEYS, { 0, 0, 0 }, &g_pumpAnimBCh10Keys },
    { ANIMTRACK_SCALE_Z, { 0, 0, 0 }, &g_pumpAnimBCh10Values },
    { ANIMTRACK_END, { 0, 0, 0 }, 0 }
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
static void Item_PumpShot_GroundFade(ItemObject *self, ItemWorkCommon *sub);
static void Item_PumpShot_SideBurst(ItemObject *self, ItemWorkCommon *sub);
static void Item_PumpShot_OrbitBack(ItemObject *self, ItemWorkCommon *sub);
static void Item_PumpShot_InkSplat(ItemObject *self, ItemWorkCommon *sub);
void Item_PumpShot_Homing(ItemObject *self, ItemWorkCommon *sub);
void Item_Pump_MountedAimFire(ItemObject *self, LauncherItemWork *sub);
void Item_Pump_Held(ItemObject *self, LauncherItemWork *sub);

/* The pump: the pump and its stand (child), in the driver's hand until it
 * is used, then mounted on the kart and firing. */
void Item_Tick_Pump(ItemObject *self) {
    LauncherItemWork *sub = (LauncherItemWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init((unsigned char)g_pumpModelIndex);
        self->sprite.SetMatrixSourceEnabled(1);
        self->sprite.flags = 4;
        sub->child = ItemObject_AllocFromPool(ItemObject_NullTick);
        if (sub->child) {
            sub->child->sprite.Init((unsigned char)g_pumpStandModelIndex);
            sub->child->sprite.SetMatrixSourceEnabled(1);
        }
        sub->animA = AnimStatePool_Alloc(g_pumpAnimA);
        sub->animB = AnimStatePool_Alloc(g_pumpAnimB);
        Item_SetState(self, ITEM_STATE_ACTIVE);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            Item_Pump_Held(self, sub);
            break;
        case ITEM_STEP_RUN:
            Item_Pump_MountedAimFire(self, sub);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        break;
    case ITEM_STATE_DONE:
        if (sub->animA) {
            AnimStatePool_Free(sub->animA);
        }
        if (sub->animB) {
            AnimStatePool_Free(sub->animB);
        }
        if (sub->child) {
            ItemObject_FreeToPool(sub->child);
        }
        ItemObject_FreeToPool(self);
        return;
    }
    ItemObject_TickTimers(sub->timers);
}

/* The pump in the driver's hand: shows it when the driver uses it
 * (launch 1) and goes on to mounting, or drops it (launch 2). */
void Item_Pump_Held(ItemObject *self, LauncherItemWork *sub) {
    float rotMtx[4][4];
    float spriteMtx[4][4];
    ItemObject *o;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.SetAnim(2, 0.0f);
        self->sprite.alpha = 0.0f;
        self->subStep++;
    case ITEM_STEP_RUN:
        Item_BuildLocalTransformFromHandJoint(g_pumpHandHeight, g_pumpHandYaw, g_pumpHandScale, self, 1);
        switch (sub->launch) {
        case ITEM_LAUNCH_RELEASE:
            sub->launch = 0;
            self->sprite.alpha = 1.0f;
            Item_NextStep(self);
            break;
        case ITEM_LAUNCH_DISCARD:
            sub->launch = 0;
            Item_Finish(self);
            break;
        }
        break;
    }
    if (Kart_IsFirstPersonViewer(sub->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    Matrix4_Identity(rotMtx);
    Matrix4_PreMultiplyRotY(1.570796f, rotMtx, rotMtx);
    Mtx_TransposeToMtx44(spriteMtx, self->sprite.matrix);
    Matrix4_Multiply(spriteMtx, rotMtx, spriteMtx);
    Mtx_TransposeFromMtx44(self->sprite.matrix, spriteMtx);
    self->sprite.TickAnim();
    if (sub->child) {
        Mtx_Copy(sub->child->sprite.matrix, self->sprite.matrix);
        o = sub->child;
        Mtx44_GetTranslation_RowMajor(&o->position, o->sprite.matrix);
        sub->child->sprite.animated = self->sprite.animated;
        sub->child->sprite.alpha = self->sprite.alpha;
    }
}

/* Places an effect's matrix so that its origin sits on the pump's nozzle joint. */
inline void DrawEffect::PlaceAtNozzle(ItemObject *self) {
    float m[4][4];
    Vec jp;
    Vec tr;

    JointByName_GetWorldPosition(&jp, &self->sprite, sNozzleJoint);
    Mtx_TransposeToMtx44(m, self->sprite.matrix);
    Mtx44_GetTranslation_ColMajor(&tr, m);
    Matrix4_PreMultiplyTranslation(-tr.x + jp.x, -tr.y + jp.y, -tr.z + jp.z, m, m);
    Mtx_TransposeFromMtx44(slot.mtx, m);
}

/* Steps the two joint-scale animations and applies them to the item's joints. */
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

/* The sub steps of the mounted pump (0 is ITEM_STEP_SETUP). */
enum PumpMountSubStep {
    PUMP_MOUNT = 1,     /* moves from where it was onto the kart */
    PUMP_RELOAD = 2,    /* restarts the swing animation */
    PUMP_SWING = 3,     /* swings and aims; fires after 10 frames */
    PUMP_FIRE_ANIM = 4, /* until the firing animation ends */
    PUMP_FADE_OUT = 5
};

/* The pump mounted on the kart for 600 frames (or until ITEMFX_PUMP
 * ends): swings left and right, and every cycle fires a shot (ITEM_PUMP_HIT)
 * at the nearest kart in the cone, with the nozzle splash and sound 0xD0;
 * then fades out. */
void Item_Pump_MountedAimFire(ItemObject *self, LauncherItemWork *sub) {
    float joint[4][4];
    float m[4][4];
    float prev[4][4];
    float r[4][4];
    Vec pos;
    float yaw;
    ItemObject *it; /* also holds the burst effect below: a variable of its own allocates differently */

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        sub->timers[0] = 600;
        sub->swing = 0.0f;
        sub->swingRight = 0;
        sub->mount = 0.0f;
        sub->unk_01C = 0.0f;
        sub->fire = 0;
        sub->timers[2] = 60;
        self->subStep++;
    case PUMP_MOUNT:
        sub->mount += 0.1f;
        if (1.0f < sub->mount) {
            sub->mount = 1.0f;
            self->subStep++;
        }
        break;
    case PUMP_RELOAD:
        sub->timers[1] = 10;
        self->sprite.SetAnim(0, 0.0f);
        self->subStep++;
    case PUMP_SWING:
        if (sub->swingRight) {
            sub->swing += g_pumpSwingStep;
            if (g_pumpSwingMax < sub->swing) {
                sub->swing = g_pumpSwingMax;
                sub->swingRight = 0;
            }
        } else {
            sub->swing -= g_pumpSwingStep;
            if (sub->swing < -g_pumpSwingMax) {
                sub->swing = -g_pumpSwingMax;
                sub->swingRight = 1;
            }
        }
        if (sub->timers[1] == 0) {
            yaw = Mtx44_GetYawOfPosZ_Padded(sub->driver->GetKartRootMtx());
            yaw = Angle_Wrap(yaw + sub->swing);
            Mtx44_GetTranslation_RowMajor(&pos, sub->driver->GetKartRootMtx());
            sub->target = FindNearestDriverWithinConeAndRadius(pos, sub->driver, 1, yaw, g_pumpAimCone,
                                                               g_pumpAimRadius);
            if (sub->target != 0 && sub->target->itemBus->HasFlag(ITEMFX_UNHITTABLE)) {
                sub->target = 0;
            }
            sub->fire = 1;
            self->sprite.SetAnim(1, 0.0f);
            self->subStep++;
        } else if (sub->timers[0] == 0) {
            self->subStep = PUMP_FADE_OUT;
        }
        break;
    case PUMP_FIRE_ANIM:
        if (self->sprite.state == SPRITE_ANIM_DONE) {
            self->subStep = PUMP_RELOAD;
        }
        break;
    case PUMP_FADE_OUT:
        if (Item_FadeStep(self, 0.1f)) {
            Item_Finish(self);
            return;
        }
        break;
    }

    Item_HideInFirstPerson(self, sub->driver);
    if (sub->timers[2] == 0 && !sub->driver->itemBus->HasFlag(ITEMFX_PUMP)) {
        sub->timers[0] = 0;
    }

    Mtx_TransposeToMtx44(joint, KartDriver_GetJointByIdx(sub->driver, KARTJOINT_HEAD));
    Matrix4_Identity(m);
    Matrix4_PreMultiplyRotY(1.570796f, m, m);
    Mtx44_Translate(m, m, g_pumpMountOffsets[sub->driver->GetCharaIndex()]);
    Matrix4_Multiply(m, m, joint);
    if (self->subStep == PUMP_MOUNT) {
        if (sub->child != 0) {
            Mtx_TransposeToMtx44(prev, sub->child->sprite.matrix);
        } else {
            Mtx_TransposeToMtx44(prev, self->sprite.matrix);
        }
        Mtx44_Lerp(m, m, prev, sub->mount);
    }
    if (sub->child != 0) {
        Mtx_TransposeFromMtx44(sub->child->sprite.matrix, m);
        it = sub->child;
        Mtx44_GetTranslation_RowMajor(&it->position, it->sprite.matrix);
        sub->child->sprite.animated = self->sprite.animated;
        sub->child->sprite.alpha = self->sprite.alpha;
    }

    self->scale = Mtx44_GetZAxisScale(m);
    Vec3_Set(&self->position, 0.0f, 1.0f, 0.0f);
    Mtx44_TransformVec3(&self->position, m, self->position);
    self->rotation.x = Mtx44_GetPitchOfPosZ_Padded(sub->driver->GetKartRootMtx());
    self->rotation.y = Mtx44_GetYawOfPosZ_Padded(sub->driver->GetKartRootMtx());
    Matrix4_Identity(r);
    Matrix4_PreMultiplyTranslation(0.0f, -1.0f, 0.0f, r, r);
    Matrix4_PreMultiplyRotY(1.570796f, r, r);
    Matrix4_PreMultiplyRotY(sub->swing, r, r);
    Mtx44_Scale_Uniform(self->scale, r, r);
    Matrix4_PreMultiplyRotX(self->rotation.x, r, r);
    Matrix4_PreMultiplyRotY(self->rotation.y, r, r);
    Mtx44_Translate(r, r, self->position);
    Mtx_TransposeFromMtx44(self->sprite.matrix, r);

    /* The target tests both pointers as integers and loads them again below. */
    if (self->sprite.anim == 1 && *(unsigned int *)&sub->animA != 0 && *(unsigned int *)&sub->animB != 0) {
        AnimState *a = sub->animA;
        AnimState *b = sub->animB;

        ScaleJointsByAnim(self, a, b);
    }

    {
        int visible = self->sprite.animated;
        self->sprite.animated = 1;
        self->sprite.TickAnim();
        self->sprite.animated = visible;
    }

    if (sub->fire) {
        it = ItemObject_SpawnWithAlias(ITEM_PUMP_HIT, 0xFF);
        if (it != 0) {
            JointByName_GetWorldPosition(&it->position, &self->sprite, sNozzleJoint);
            it->rotation.y = Mtx44_GetYawOfPosZ_Padded(sub->driver->GetKartRootMtx());
            it->rotation.y = Angle_Wrap(it->rotation.y + sub->swing);
            it->common.owner = sub->owner;
            it->common.driver = sub->driver;
            it->common.homing = sub->target;
        }
        if (self->sprite.animated) {
            it = (ItemObject *)DrawEffect_SpawnDirect(Effect_PompSplat_Spawn);
            ((DrawEffect *)it)->PlaceAtNozzle(self);
            ((DrawEffect *)it)->work.driver = sub->driver;
            Effect_PompSplat_Spawn((DrawEffect *)it);
        }
        SoundMgr_PlaySE_Positional(0xD0, self->position, 0);
        sub->fire = 0;
    }
}

/* One pump shot (ITEM_PUMP_HIT, it_w_09_pump_ball.dat): homes in, and
 * splashes on a kart or an item, bounces round the kart that pushed it,
 * bursts on a wall or sinks when its time is up. */
void Item_Tick_PumpShot(ItemObject *self) {
    ItemWorkCommon *sub = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_W_09_PUMP_BALL);
        self->hitPriority = 2;
        self->hitState = ITEMHIT_OFF;
        self->scale = 3.0f;
        Item_SetState(self, ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        Item_PumpShot_Homing(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_PumpShot_InkSplat(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_PumpShot_InkSplat(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            Item_PumpShot_OrbitBack(self, sub);
            break;
        case ITEM_REACT_WALL:
            Item_PumpShot_SideBurst(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_PumpShot_GroundFade(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        ItemObject_FreeToPool(self);
        return;
    }
    Item_Move(self);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    ItemObject_TickTimers(sub->timers);
}

/* Flies at the target for 300 frames; a hit kart gets the ink drip
 * (Effect_PompInkDrip_Update). */
void Item_PumpShot_Homing(ItemObject *self, ItemWorkCommon *sub) {
    Vec wallN;
    Vec wallPos;
    float speedCap;
    int collision;
    DrawEffect *e;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        speedCap = (g_ccClass == CCCLASS_50) ? 12.0f : 17.0f;
        Item_BendVelocityByGroundProbe(&self->velocity, self->position, self->rotation.y, speedCap, 0.0f);
        Item_HitOnWithShadow(self);
        ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        sub->timers[0] = 300;
        sub->timers[1] = 0;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_HomingScanAndSteer(self, &self->rotation.y, 0);
    Item_AccelForClass(self, 12.0f, 17.0f);
    Item_EaseScale(self, 3.0f);
    collision = ItemCollision_Check(self);
    switch (collision) {
    case ITEMCOLL_HIT:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                                ItemAlias_HitRemapLookup(self->kind), 0);
    case ITEMCOLL_BLOCKED:
        if (collision == ITEMCOLL_BLOCKED) {
            RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        }
        sub->target = ItemTracker_GetTargetKart(self);
        if (collision == ITEMCOLL_HIT) {
            ItemHit_Dispatch(self, 0, 0, 0);
            if (sub->target->effectsEnabled != 0) {
                e = DrawEffect_SpawnDirect(Effect_PompInkDrip_Update);
                e->work.driver = sub->target;
            }
        }
        Item_HitOff(self);
        SoundMgr_PlaySE_Positional(0xd1, self->position, 0);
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
            Item_Stop(self);
            SoundMgr_PlaySE_Positional(0xd1, self->position, 0);
            Item_React(self, ITEM_REACT_ITEM_HIT);
            return;
        }
        Item_React(self, ITEM_REACT_PUSHED);
        return;
    }
    if (Item_CheckWallCollision(self, &wallN, &wallPos) != 0) {
        Item_HitOff(self);
        self->position.x = wallPos.x;
        self->position.z = wallPos.z;
        Item_Stop(self);
        self->rotation.y = Vec3_ToYaw(&wallN);
        SoundMgr_PlaySE_Positional(0xd1, self->position, 0);
        Item_React(self, ITEM_REACT_WALL);
        return;
    }
    if (Item_AdvanceProjectileSimple(15.0f, 1.0f, self, &sub->u14.groundY) == 0) {
        Item_HitOff(self);
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        return;
    }
    if (sub->timers[0] != 0) {
        return;
    }
    Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
}

/* Five ink blots flung up from the hit, then the shot is gone. */
static void Item_PumpShot_InkSplat(ItemObject *self, ItemWorkCommon *sub) {
    int i;
    DrawEffect *e;
    for (i = 0; i < 5; i++) {
        e = DrawEffect_SpawnDirect(Effect_InkSplat_Update);
        if (e) {
            e->variant = 2;
            Vec3_Copy(&e->pos, &self->position);
            Vec3_Set(&e->vel, 0.0f, 0.0f, Rand_RangeFloat(0.8f, 1.2f));
            Vec2_RotateX(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-90.0f, -30.0f));
            Vec2_RotateY(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            e->work.driver = sub->target;
        }
    }
    self->sprite.animated = 0;
    self->state = ITEM_STATE_DONE;
}

/* Pushed by a kart: splashes and circles that kart for 30 frames. */
static void Item_PumpShot_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP: {
        int i;
        DrawEffect *e;
        for (i = 0; i < 5; i++) {
            e = DrawEffect_SpawnDirect(Effect_HitSplash_Update);
            if (e) {
                e->variant = 2;
                Vec3_Copy(&e->pos, &self->position);
                e->work.target = self->hitBy;
            }
        }
        Item_BeginOrbitHitterFor(self, &sub->anchor, &sub->timers[0], 30);
        self->step++;
    }
    case ITEM_STEP_RUN:
        break;
    }
    Item_EaseScale(self, 3.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.5235987f, 0.26179934f)) {
        Item_Finish(self);
    }
}

/* On a wall: five ink blots flung back from it and an ink mark on the
 * wall (Effect_RakugakiInk_Update). */
static void Item_PumpShot_SideBurst(ItemObject *self, ItemWorkCommon *sub) {
    int i;
    DrawEffect *e;
    for (i = 0; i < 5; i++) {
        e = DrawEffect_SpawnDirect(Effect_InkSplat_Update);
        if (e) {
            e->variant = 2;
            Vec3_Copy(&e->pos, &self->position);
            Vec3_Set(&e->vel, 0.0f, 0.0f, Rand_RangeFloat(0.8f, 1.2f));
            Vec2_RotateX(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-90.0f, -30.0f));
            Vec2_RotateY(
                &e->vel, &e->vel,
                Angle_Wrap(0.017453289f * Rand_RangeFloat(90.0f, 270.0f) + self->rotation.y));
        }
    }
    e = DrawEffect_SpawnDirect(Effect_RakugakiInk_Update);
    if (e) {
        Vec3_Copy(&e->pos, &self->position);
        Vec3_Set(&e->rot, 0.0f, 3.141592f + self->rotation.y, 0.0f);
    }
    self->sprite.animated = 0;
    self->state = ITEM_STATE_DONE;
}

/* Time is up: drops to the ground and fades. */
static void Item_PumpShot_GroundFade(ItemObject *self, ItemWorkCommon *sub) {
    Item_DropAndFade(self, &sub->u14.groundY, 3.0f, 15.0f);
}
