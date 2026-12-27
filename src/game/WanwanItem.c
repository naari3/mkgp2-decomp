/* The wanwan (item 0x4D, it_l_05_wanwan.dat; this unit was TornadoItem.c,
 * built from tornado_fragments/ti_launch_fade, ti_active and ti_launch). */
#include "src/game/tornado_fragments/ti_shared.h"
#include "game/types/HSD_JObj.h"
#include "game/types/ItemObject.h"

#include "game/MathLib.h"
#include "game/Item.h"
/* The launch tick's tether and fade-out blocks. Plain static functions
 * defined ahead of WanwanItem_TickActive: they are generated (and their
 * constants pooled) first, then inlined into WanwanItem_Tick and dropped. */
extern signed char ItemObject_GetGroundTypeAt(void *, void *, int);

static void WanwanItem_Tether(ItemObject *self, ItemWorkCommon *work)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Vec3_Set(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        work->u14.tether = 0.0f;
        work->u18.tetherScale = self->scale;
        self->step++;
        /* fall through */
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(work->u18.tetherScale, 0.087266445f, 0.087266445f, self, &work->u14.tether) != 0) {
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
    }
}

static void FadeAlpha(ItemObject *self)
{
    self->sprite.alpha = self->sprite.alpha - 0.05f;
}

static void Fall(ItemObject *self)
{
    float gravity = -0.2f;

    self->velocity.y = self->velocity.y + gravity;
}

static float TipForward(float x)
{
    return BuildOrientationFromYaw(x - 0.10471973f);
}

static void Slow(ItemObject *self)
{
    Item_EaseScale(self, 1.5f);
}

static inline void WanwanItem_FadeOut(ItemObject *self, ItemWorkCommon *work)
{
    Vec initialPos;
    Vec pos;
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        initialPos = self->position;
        ItemObject_GetGroundTypeAt(&initialPos, &work->u14.groundY, 0);
        if (self->mode != 5) {
            work->timers[0] = 10;
        } else {
            work->timers[0] = 0;
        }
        self->step++;
        /* fall through */
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        FadeAlpha(self);
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = 0;
            return;
        }
    }
    Fall(self);
    pos = self->position;
    if (ItemObject_GetGroundTypeAt(&pos, &groundY, 0) != 0) {
        self->position.y = self->position.y + (groundY - work->u14.groundY);
        work->u14.groundY = groundY;
    }
    switch (self->mode) {
    case 4:
        self->rotation.x = TipForward(self->rotation.x);
        break;
    case 7:
        self->rotation.x = TipForward(self->rotation.x);
        break;
    case 9:
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, Vec3_ToPitch(&self->velocity), 0.087266445f);
        break;
    case 5:
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, Vec3_ToPitch(&self->velocity), 0.087266445f);
        break;
    }
    Slow(self);
}

#include "game/voice/RaceVoice.h"
#include "game/ItemTracker.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
extern void DrawEffect_ItemHitBurst_Spawn(Vec *pos, Vec *vel, signed char strength); /* the by-address view: passed by value (game/DrawEffectCallbacks.h) the compiler's copies take other stack slots */
extern unsigned char ItemObject_RaycastWallStub(); /* game/ItemObjectManager.h clashes with this unit's ItemObject_GetGroundTypeAt (void * view) */
extern void SoundMgr_PlaySE_Positional(); /* passed by value (game/SoundMgr_SE.h) the compiler's copies take other stack slots */

#include "game/ItemSpriteInline.h"
#include "game/ItemAlias.h"
#include "game/SpriteSlot.h"
#include "game/clGame.h"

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
void WanwanItem_TickActive(ItemObject *self, ItemWorkCommon *work)
{
    Vec probes[2];
    Vec hitPos;
    Vec hitNormal;
    Vec mid;
    Vec ahead;
    Vec hit2;
    Vec side;
    Vec wallNormal;
    Vec sePos;
    Vec rayFrom;
    Vec rayTo;
    Vec lerpA;
    Vec lerpB;
    Vec rayFrom2;
    Vec rayTo2;
    Vec rayFrom3;
    Vec rayTo3;
    Vec pos;
    Vec vel;
    Vec sePos2;
    Vec bounce;
    Vec sePos3;
    Vec sePos4;
    Vec burstPos;
    Vec burstVel;
    Vec bendPos;
    Vec bendPos2;
    int landed;
    int hit;
    Vec *p;
    int i;
    float ang;
    float mag;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
        /* fall through */
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
            /* fall through */
        case 1:
            Item_BuildLocalTransformFromHandJoint((-2.0f), 0.5235987f, 0.2f, self, 1);
            if (FinalLapCoinJump_CheckActiveForObject(work->driver) != 0) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch (work->launch) {
            case 1:
                self->sprite.animated = 1;
                work->launch = 0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                Item_InitLaunchFromKart(5.0f, 0.0f, self, &work->anchor);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                work->launch = 0;
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = 0;
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&work->anchor, KartDriver_GetJointByIdx(work->driver, 12));
                break;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->hitState = 1;
            self->sprite.castShadow = 1;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 0.5f);
            work->timers[0] = 600;
            work->timers[1] = 30;
            work->timers[2] = 0;
            work->timers[3] = 0;
            work->u14.angle = Vec3_ToYaw(&self->velocity);
            work->u18.f = 0.0f;  /* blend toward the probed heading */
            self->subStep++;
            /* fall through */
        case 1:
            if (work->timers[0] == 0) {
                work->timers[0] = 180;
                self->subStep++;
            }
            break;
        case 2:
            if (work->timers[0] == 0) {
                self->subStep++;
            }
            break;
        case 3:
            break;
        }
        Fall(self);
        Item_AccelClampVelocity(self, g_ccClass == CCCLASS_50 ? 12.0f : 17.0f,
                                g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
        RaceVoice_OnItemMove(&self->position);
        self->rotation.y = AngleStepTowards_Shortest(self->rotation.y, work->u14.angle, 0.087266445f);
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, Vec3_ToPitch(&self->velocity), 0.087266445f);
        Item_EaseScale(self, 1.5f);
        if (self->sprite.anim == 1 && self->sprite.state == 1) {
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
        }
        if (work->timers[3] == 0) {
            sePos = self->position;
            SoundMgr_PlaySE_Positional(0xac, &sePos, 0);
            work->timers[3] = 30;
        }
        if (work->homing != 0) {
            Item_HomingScanAndSteer(self, &self->rotation.y, 0);
            work->u14.angle = self->rotation.y;
        } else if (self->subStep == 1) {
            if (work->timers[1] == 0) {
                for (i = 0, p = probes; i < 2; i++, p++) {
                    if (i != 0) {
                        ang = BuildOrientationFromYaw((-0.785398f) + work->u14.angle);
                    } else {
                        ang = BuildOrientationFromYaw(0.785398f + work->u14.angle);
                    }
                    Vec3_Set(p, 0.0f, 0.0f, 100.0f);
                    Vec2_RotateY(p, p, ang);
                    Vec3_Add_DestFirst(p, p, &self->position);
                    rayTo = *p;
                    rayFrom = self->position;
                    if (ItemObject_RaycastWallStub(&rayFrom, &rayTo, &hitPos, &hitNormal) != 0) {
                        p->x = hitPos.x;
                        p->z = hitPos.z;
                    }
                }
                lerpB = probes[1];
                lerpA = probes[0];
                Vec3_Lerp(&mid, &lerpA, &lerpB, 0.5f);
                work->u14.angle = Vec3_HorizontalYawTo(&self->position, &mid);
                Vec3_Set(&ahead, 0.0f, 0.0f, 100.0f);
                Vec2_RotateY(&ahead, &ahead, work->u14.angle);
                Vec3_Add_DestFirst(&ahead, &ahead, &self->position);
                rayTo2 = ahead;
                rayFrom2 = self->position;
                if (ItemObject_RaycastWallStub(&rayFrom2, &rayTo2, &hit2, &hit2) != 0) {
                    for (i = 0; i < 2; i++) {
                        if (i != 0) {
                            ang = BuildOrientationFromYaw((-1.570796f) + work->u14.angle);
                        } else {
                            ang = BuildOrientationFromYaw(1.570796f + work->u14.angle);
                        }
                        Vec3_Set(&side, 0.0f, 0.0f, 100.0f);
                        Vec2_RotateY(&side, &side, ang);
                        Vec3_Add_DestFirst(&side, &side, &self->position);
                        rayTo3 = side;
                        rayFrom3 = self->position;
                        if (ItemObject_RaycastWallStub(&rayFrom3, &rayTo3, &hit2, &hit2) != 0) {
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
                             work->u18.f * BuildOrientationFromYaw(work->u14.angle - Vec3_ToYaw(&self->velocity)));
            } else {
                work->u18.f = 0.0f;
            }
        }
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 1:
            RaceVoice_OnItemHitKart(work->driver, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind), 0);
            /* fall through */
        case 2:
            if (hit == 2) {
                RaceVoice_OnItemBlocked(work->driver, ItemTracker_GetTargetKart(self));
            }
            if (hit == 1) {
                ItemHit_Dispatch(self, 0, 0, 0);
            }
            ItemTracker_SetTrackPhase(self, 1);
            if (work->homing == ItemTracker_GetTargetKart(self)) {
                work->homing = 0;
                work->timers[1] = 30;
            }
            break;
        case 3:
            RaceVoice_OnItemDeflected(work->driver, ItemTracker_GetTargetKart(self));
            work->homing = 0;
            vel = self->velocity;
            pos = self->position;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), &pos, &vel);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            work->u14.angle = self->rotation.y;
            work->timers[1] = 30;
            ItemTracker_SetTrackPhase(self, 0);
            work->timers[2] = 5;
            break;
        case 4:
            RaceVoice_OnItemHeld(work->driver, ItemTracker_GetTargetKart(self));
            work->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 3;
            return;
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (work->timers[2] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if (self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            sePos2 = self->position;
            SoundMgr_PlaySE_Positional(0xcb, &sePos2, 0);
            Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
            self->velocity.y = 2.0f;
            {
                float damp = 0.2f;
                self->velocity.x = self->velocity.x * damp;
                self->velocity.z = self->velocity.z * damp;
            }
            self->rotation.y = BuildOrientationFromYaw(3.141592f + Vec3_ToYaw(&self->velocity));
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 4;
            return;
        }
        if (Item_CheckWallCollision(self, &wallNormal, 0) != 0) {
            bounce = wallNormal;
            Item_BounceOffWall(0.5f, 0.0f, self, &bounce, 0, 3);
            if (self->subStep == 1) {
                self->rotation.y = Vec3_ToYaw(&self->velocity);
                work->u14.angle = self->rotation.y;
                work->timers[1] = 0;
                return;
            }
            self->velocity.y = 2.0f;
            self->rotation.y = BuildOrientationFromYaw(3.141592f + Vec3_ToYaw(&self->velocity));
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 7;
            return;
        }
        if (Item_AdvanceFallingDrop(self, (-3.0f), &landed, 0) != 0) {
            if (landed != 0) {
                sePos3 = self->position;
                SoundMgr_PlaySE_Positional(0xad, &sePos3, 0);
                sePos4 = self->position;
                SoundMgr_PlaySE_Positional(0xb5, &sePos4, 0);
                burstVel = self->velocity;
                burstPos = self->position;
                DrawEffect_ItemHitBurst_Spawn(&burstPos, &burstVel, 3);
                if (self->subStep != 3) {
                    bendPos = self->position;
                    Item_BendVelocityByGroundProbe(&self->velocity, &bendPos, work->u14.angle, Vec3_Magnitude_Wrapper(&self->velocity), (-0.26179934f));
                    return;
                }
                bendPos2 = self->position;
                Item_BendVelocityByGroundProbe(&self->velocity, &bendPos2, Vec3_ToYaw(&self->velocity), Vec3_Magnitude_Wrapper(&self->velocity), (-0.5235987f));
                ItemTracker_ReleaseLock(self);
                self->hitState = 0;
                self->state = ITEM_STATE_REACT;
                self->step = 0;
                self->mode = 5;
                return;
            }
        } else {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 9;
        }
        break;
    }
}

#include "game/Item.h"
extern signed char ItemObject_GetGroundTypeAt(void *, void *, int);
extern void SpriteSlot_InitNonLoop(struct SpriteSlot *self, unsigned char modelIndex);
extern void SpriteSlot_SetTransform(struct SpriteSlot *slot, const struct Vec *pos, const struct Vec *rot, float scale);

void WanwanItem_Tick(ItemObject *self)
{
    Vec pos;
    Vec rot;
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, 0x4e);
        self->hitPriority = 4;
        self->hitState = 0;
        self->state = ITEM_STATE_ACTIVE;
        self->step = 0;
        /* fall through */
    case ITEM_STATE_ACTIVE:
        WanwanItem_TickActive(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case 3:
            WanwanItem_Tether(self, work);
            break;
        case 4:
            WanwanItem_FadeOut(self, work);
            break;
        case 7:
            WanwanItem_FadeOut(self, work);
            break;
        case 9:
            WanwanItem_FadeOut(self, work);
            break;
        case 5:
            WanwanItem_FadeOut(self, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        ItemObject_DecrementCategoryBudget(self);
        ItemObject_FreeToPool(self);
        return;
    }

    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, &pos, &rot, self->scale);
    if (work->timers[0] != 0) {
        work->timers[0]--;
    }
    if (work->timers[1] != 0) {
        work->timers[1]--;
    }
    if (work->timers[2] != 0) {
        work->timers[2]--;
    }
    if (work->timers[3] != 0) {
        work->timers[3]--;
    }
}

