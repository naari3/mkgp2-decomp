/* 0x800F7AFC..0x800F8FD8: the chomp item (ITEM_WANWAN, it_l_05_wanwan.dat). */
#include "game/ItemStateInline.h"
#include "game/ItemDispose.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemFinish.h"
#include "game/ItemHitInline.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemTimer.h"
#include "game/ItemObjectManager.h"
/* The wanwan (ITEM_WANWAN, it_l_05_wanwan.dat; this unit was TornadoItem.c,
 * built from tornado_fragments/ti_launch_fade, ti_active and ti_launch). */
#include "game/types/HSD_JObj.h"
#include "game/types/ItemObject.h"

#include "game/MathLib.h"
#include "game/Item.h"
#include "game/KartItem.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemTracker.h"
#include "game/GameIds.h"
#include "game/DrawEffectCallbacks.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemAlias.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/clGame.h"
#include "game/ItemTicks.h"

static void WanwanItem_Tether(ItemObject *self, ItemWorkCommon *work);
static void FadeAlpha(ItemObject *self);
static void Fall(ItemObject *self);
static float TipForward(float x);
static void Slow(ItemObject *self);
void WanwanItem_TickActive(ItemObject *self, ItemWorkCommon *work);

/* Falls and follows the ground, tipping over (hit by an item or a wall) or
 * pitching with its motion, slowing, and fades out once its delay is up. */
static inline void WanwanItem_FadeOut(ItemObject *self, ItemWorkCommon *work) {
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &work->u14.groundY, 0);
        Item_SetFadeDelay(self, &work->timers[0]);
        self->step++;
        /* fall through */
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        FadeAlpha(self);
        if (self->sprite.alpha < 0.0f) {
            Item_Finish(self);
            return;
        }
    }
    Fall(self);
    if (ItemObject_GetGroundTypeAt(self->position, &groundY, 0) != 0) {
        self->position.y = self->position.y + (groundY - work->u14.groundY);
        work->u14.groundY = groundY;
    }
    switch (self->mode) {
    case ITEM_REACT_ITEM_HIT:
        self->rotation.x = TipForward(self->rotation.x);
        break;
    case ITEM_REACT_WALL:
        self->rotation.x = TipForward(self->rotation.x);
        break;
    case ITEM_REACT_FELL:
        self->rotation.x =
            AngleStepTowards_Shortest(self->rotation.x, Vec3_ToPitch(&self->velocity), 0.087266445f);
        break;
    case ITEM_REACT_TIMEOUT:
        self->rotation.x =
            AngleStepTowards_Shortest(self->rotation.x, Vec3_ToPitch(&self->velocity), 0.087266445f);
        break;
    }
    Slow(self);
}

/* The chomp's tick: its run, then its reaction (fade out on an item, a wall,
 * a fall or the time-out). */
void WanwanItem_Tick(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_L_05_WANWAN);
        self->hitPriority = 4;
        self->hitState = ITEMHIT_OFF;
        self->state = ITEM_STATE_ACTIVE;
        self->step = ITEM_STEP_SETUP;
        /* fall through */
    case ITEM_STATE_ACTIVE:
        WanwanItem_TickActive(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_TETHER:
            WanwanItem_Tether(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            WanwanItem_FadeOut(self, work);
            break;
        case ITEM_REACT_WALL:
            WanwanItem_FadeOut(self, work);
            break;
        case ITEM_REACT_FELL:
            WanwanItem_FadeOut(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            WanwanItem_FadeOut(self, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(self);
        return;
    }

    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    ItemObject_TickTimers(work->timers);
}

/* The steps of the chomp's active state (0 is ITEM_STEP_SETUP), and the sub
 * steps of its run. */
enum WanwanStep {
    WANWAN_HELD = 1,
    WANWAN_RUN = 2
};
enum WanwanRunSubStep {
    WANWAN_RUN_STEER = 1,    /* 600 frames, steering between the walls */
    WANWAN_RUN_STRAIGHT = 2, /* 180 frames on its heading */
    WANWAN_RUN_LAST_HOP = 3  /* its next landing ends the run */
};

/* The chomp (wanwan) while held and once let go. Step 1 holds it at the
 * kart's hand until the item is launched (work->launch 1) or dropped (2).
 * Step 2 runs on the ground. It homes on work->homing when it has one;
 * otherwise, for the first 600 frames and once work->timers[1] has run
 * out, it steers each frame towards the middle of two wall probes 45
 * degrees either side and turns away from walls straight ahead. The next
 * 180 frames it keeps its heading, and after that its next landing ends
 * the run. Hitting a
 * kart, being hit, a wall, the last landing or falling off ends the run:
 * the item moves to ITEM_STATE_REACT with a mode saying which. */
void WanwanItem_TickActive(ItemObject *self, ItemWorkCommon *work) {
    Vec probes[2];
    Vec hitPos;
    Vec hitNormal;
    Vec mid;
    Vec ahead;
    Vec hit2;
    Vec side;
    Vec wallNormal;
    int landed;
    int hit;
    Vec *p;
    int i;
    float ang;
    float mag;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(self);
        /* fall through */
    case WANWAN_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.SetMatrixSourceEnabled(1);
            Item_StartSpriteAnim(self, 0);
            Item_BeginFadeIn(self);
            self->subStep++;
            /* fall through */
        case ITEM_STEP_RUN:
            Item_BuildLocalTransformFromHandJoint((-2.0f), 0.5235987f, 0.2f, self, 1);
            Item_HideInFirstPerson(self, work->driver);
            switch (work->launch) {
            case 1:
                self->sprite.animated = 1;
                work->launch = 0;
                Item_DetachAndLaunch(self, 5.0f, 0.0f, &work->anchor);
                Item_NextStep(self);
                break;
            case 2:
                work->launch = 0;
                Item_Finish(self);
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&work->anchor, KartDriver_GetJointByIdx(work->driver, 12));
                break;
            }
            break;
        }
        break;
    case WANWAN_RUN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(self);
            self->sprite.SetAnim(1, 0.0f);
            self->sprite.SetSpeed(0.5f);
            work->timers[0] = 600;
            work->timers[1] = 30;
            work->timers[2] = 0;
            work->timers[3] = 0;
            work->u14.angle = Vec3_ToYaw(&self->velocity);
            work->u18.f = 0.0f; /* blend toward the probed heading */
            self->subStep++;
            /* fall through */
        case WANWAN_RUN_STEER:
            if (work->timers[0] == 0) {
                work->timers[0] = 180;
                self->subStep++;
            }
            break;
        case WANWAN_RUN_STRAIGHT:
            if (work->timers[0] == 0) {
                self->subStep++;
            }
            break;
        case WANWAN_RUN_LAST_HOP:
            break;
        }
        Fall(self);
        Item_AccelClampVelocity(self, g_ccClass == CCCLASS_50 ? 12.0f : 17.0f,
                                g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
        RaceVoice_OnItemMove(&self->position);
        self->rotation.y = AngleStepTowards_Shortest(self->rotation.y, work->u14.angle, 0.087266445f);
        self->rotation.x =
            AngleStepTowards_Shortest(self->rotation.x, Vec3_ToPitch(&self->velocity), 0.087266445f);
        Item_EaseScale(self, 1.5f);
        if (self->sprite.anim == 1 && self->sprite.state == 1) {
            Item_StartSpriteAnim(self, 2);
        }
        if (work->timers[3] == 0) {
            SoundMgr_PlaySE_Positional(0xac, self->position, 0);
            work->timers[3] = 30;
        }
        if (work->homing != 0) {
            Item_HomingScanAndSteer(self, &self->rotation.y, 0);
            work->u14.angle = self->rotation.y;
        } else if (self->subStep == WANWAN_RUN_STEER) {
            if (work->timers[1] == 0) {
                for (i = 0, p = probes; i < 2; i++, p++) {
                    if (i != 0) {
                        ang = Angle_Wrap((-0.785398f) + work->u14.angle);
                    } else {
                        ang = Angle_Wrap(0.785398f + work->u14.angle);
                    }
                    Vec3_Set(p, 0.0f, 0.0f, 100.0f);
                    Vec2_RotateY(p, p, ang);
                    Vec3_Add_DestFirst(p, p, &self->position);
                    if (ItemObject_RaycastWall(self->position, *p, &hitPos, &hitNormal) != 0) {
                        p->x = hitPos.x;
                        p->z = hitPos.z;
                    }
                }
                Vec3_Lerp(&mid, probes[0], probes[1], 0.5f);
                work->u14.angle = Vec3_HorizontalYawTo(&self->position, &mid);
                Vec3_Set(&ahead, 0.0f, 0.0f, 100.0f);
                Vec2_RotateY(&ahead, &ahead, work->u14.angle);
                Vec3_Add_DestFirst(&ahead, &ahead, &self->position);
                if (ItemObject_RaycastWall(self->position, ahead, &hit2, &hit2) != 0) {
                    for (i = 0; i < 2; i++) {
                        if (i != 0) {
                            ang = Angle_Wrap((-1.570796f) + work->u14.angle);
                        } else {
                            ang = Angle_Wrap(1.570796f + work->u14.angle);
                        }
                        Vec3_Set(&side, 0.0f, 0.0f, 100.0f);
                        Vec2_RotateY(&side, &side, ang);
                        Vec3_Add_DestFirst(&side, &side, &self->position);
                        if (ItemObject_RaycastWall(self->position, side, &hit2, &hit2) != 0) {
                            if (i == 0) {
                                Vec2_RotateY(&self->velocity, &self->velocity, (-0.17453289f));
                            } else {
                                Vec2_RotateY(&self->velocity, &self->velocity, 0.17453289f);
                            }
                        }
                    }
                }
                work->u18.f += 0.033333335f;
                if (1.0f < work->u18.f) {
                    work->u18.f = 1.0f;
                }
                Vec2_RotateY(&self->velocity, &self->velocity,
                             work->u18.f *
                                 Angle_Wrap(work->u14.angle - Vec3_ToYaw(&self->velocity)));
            } else {
                work->u18.f = 0.0f;
            }
        }
        hit = ItemCollision_Check(self);
        switch (hit) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(work->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), 0);
            /* fall through */
        case ITEMCOLL_BLOCKED:
            if (hit == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(work->driver, ItemTracker_GetTargetKart(self));
            }
            if (hit == ITEMCOLL_HIT) {
                ItemHit_Dispatch(self, 0, 0, 0);
            }
            ItemTracker_SetTrackPhase(self, 1);
            if (work->homing == ItemTracker_GetTargetKart(self)) {
                work->homing = 0;
                work->timers[1] = 30;
            }
            break;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(work->driver, ItemTracker_GetTargetKart(self));
            work->homing = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            work->u14.angle = self->rotation.y;
            work->timers[1] = 30;
            ItemTracker_SetTrackPhase(self, 0);
            work->timers[2] = 5;
            break;
        case ITEMCOLL_HELD:
            RaceVoice_OnItemHeld(work->driver, ItemTracker_GetTargetKart(self));
            work->target = ItemTracker_GetTargetKart(self);
            Item_HitOff(self);
            self->state = ITEM_STATE_REACT;
            self->step = ITEM_STEP_SETUP;
            self->mode = ITEM_REACT_TETHER;
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (work->timers[2] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if (self->hitState == ITEMHIT_HIT) {
            Item_HitOff(self);
            SoundMgr_PlaySE_Positional(0xcb, self->position, 0);
            Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
            self->velocity.y = 2.0f;
            {
                float damp = 0.2f;
                self->velocity.x = self->velocity.x * damp;
                self->velocity.z = self->velocity.z * damp;
            }
            self->rotation.y = Angle_Wrap(3.141592f + Vec3_ToYaw(&self->velocity));
            self->state = ITEM_STATE_REACT;
            self->step = ITEM_STEP_SETUP;
            self->mode = ITEM_REACT_ITEM_HIT;
            return;
        }
        if (Item_CheckWallCollision(self, &wallNormal, 0) != 0) {
            Item_BounceOffWall(0.5f, 0.0f, self, wallNormal, 0, 3);
            if (self->subStep == WANWAN_RUN_STEER) {
                self->rotation.y = Vec3_ToYaw(&self->velocity);
                work->u14.angle = self->rotation.y;
                work->timers[1] = 0;
                return;
            }
            self->velocity.y = 2.0f;
            self->rotation.y = Angle_Wrap(3.141592f + Vec3_ToYaw(&self->velocity));
            Item_HitOff(self);
            self->state = ITEM_STATE_REACT;
            self->step = ITEM_STEP_SETUP;
            self->mode = ITEM_REACT_WALL;
            return;
        }
        if (Item_AdvanceFallingDrop(self, (-3.0f), &landed, 0) != 0) {
            if (landed != 0) {
                SoundMgr_PlaySE_Positional(0xad, self->position, 0);
                SoundMgr_PlaySE_Positional(0xb5, self->position, 0);
                DrawEffect_ItemHitBurst_Spawn(self->position, self->velocity, 3);
                if (self->subStep != WANWAN_RUN_LAST_HOP) {
                    Item_BendVelocityByGroundProbe(&self->velocity, self->position, work->u14.angle,
                                                   Vec3_Magnitude(&self->velocity), (-0.26179934f));
                    return;
                }
                Item_BendVelocityByGroundProbe(&self->velocity, self->position, Vec3_ToYaw(&self->velocity),
                                               Vec3_Magnitude(&self->velocity), (-0.5235987f));
                Item_HitOff(self);
                self->state = ITEM_STATE_REACT;
                self->step = ITEM_STEP_SETUP;
                self->mode = ITEM_REACT_TIMEOUT;
                return;
            }
        } else {
            Item_HitOff(self);
            self->state = ITEM_STATE_REACT;
            self->step = ITEM_STEP_SETUP;
            self->mode = ITEM_REACT_FELL;
        }
        break;
    }
}

static void Slow(ItemObject *self) {
    Item_EaseScale(self, 1.5f);
}

static float TipForward(float x) {
    return Angle_Wrap(x - 0.10471973f);
}

static void Fall(ItemObject *self) {
    float gravity = -0.2f;

    self->velocity.y = self->velocity.y + gravity;
}

static void FadeAlpha(ItemObject *self) {
    self->sprite.alpha = self->sprite.alpha - 0.05f;
}

/* The launch tick's tether and fade-out blocks. Plain static functions
 * defined ahead of WanwanItem_TickActive: they are generated (and their
 * constants pooled) first, then inlined into WanwanItem_Tick and dropped. */
static void WanwanItem_Tether(ItemObject *self, ItemWorkCommon *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StopNoShadow(self);
        work->u14.tether = 0.0f;
        work->u18.tetherScale = self->scale;
        self->step++;
        /* fall through */
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(work->u18.tetherScale, 0.087266445f, 0.087266445f, self,
                                    &work->u14.tether) != 0) {
        Item_Finish(self);
    }
}
