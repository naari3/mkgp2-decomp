/*
 * EggItem @ 0x800EADB4..0x800EBC00 (unit-claim #71, retrofit).
 *
 * Goro-Egg item (item kind 0x3B/0x3C): EggItem_OnGroundDriftTick_3B3C /
 * EggItem_Tick_HeldAndHoming_3B3C / EggItem_Dispatch_3B3C, promoted from the
 * asm_fn park to true C (automatic extab, -Cpp_exceptions on). Structural twin
 * of the Taru/Shell item units.
 *
 * Master state (unsigned char)self->state: 0 init, 1 active, 2 hit, 3 free.
 * Hit type (unsigned char)self->mode: 0 rebound, 3 tether, 4/7 shatter, 5/9 ground drift.
 * Work area sub = self->work (ItemWorkCommon; rollSeCh = SE 200 channel).
 */

#include "game/voice/RaceVoice.h"
#include "game/ItemPlaceSprite.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemMotionInline.h"
#include "game/types/HSD_JObj.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/SpriteSlot.h"
#include "game/ItemTracker.h"
#include "game/ItemObjectManager.h"
#include "game/clGame.h"

/* --- extern decls: callees --- */
extern void DrawEffect_ItemHitOriented_Spawn(float *pos, float *vel, int mode);
#include "game/ItemAlias.h"
#include "game/KartItem.h"
#include "game/SoundMgr_SE.h"
#include "game/byvalue/Vec3_AddNormalizedXZ.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
struct ItemWorkCommon;
#include "game/ShellPile.h"

/* --- extern decls: sdata2 float tuning bank --- */

/* --- extern decls: other data --- */
extern const char g_goroEggJointName[]; /* "item_goro_egg" joint name */
extern const char g_goroEggShardJointName[]; /* "item_goro_egg_hahen" joint name */

/* Plain static helpers of EggItem_Dispatch_3B3C, inlined there: defined
 * here, their constants open the unit's pool. */
static void EggItem_TetherToKart(ItemObject *self, ItemWorkCommon *sub)
{
    int code;
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginReturnToOwner(self, &sub->u14.tether, &sub->u18.tetherScale);
        self->step = (unsigned char)self->step + 1;
        /* fallthrough */
    case ITEM_STEP_RUN:
        break;
    }
    code = Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.087266445f, 0.087266445f, self, &sub->u14.tether);
    if (code != 0) {
        Item_Finish(self);
    }
}

static void EggItem_ReboundHit(ItemObject *self, ItemWorkCommon *sub)
{
    Vec kartPos;
    Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(sub->target));
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[0]);
        self->step = (unsigned char)self->step + 1;
        /* fallthrough */
    case ITEM_STEP_RUN:
        break;
    }
    if (sub->timers[0] == 0) {
        if (sub->u00.directHit != 0) {
            ItemHit_Dispatch(self, 0, &self->position, sub->target);
        }
        ShellPile_Spawn(self, sub);
        Item_Finish(self);
    } else {
        Vec3_AddNormalizedXZ(self, &sub->vel, sub->anchor);
        Vec3_Add_DestFirst(&self->position, &kartPos, &sub->vel);
        Item_DecayVelocityScalar(self, 3.0f);
        self->rotation.x = BuildOrientationFromYaw(0.26179934f + self->rotation.x);
    }
}

void EggItem_OnGroundDriftTick_3B3C(ItemObject *self, ItemWorkCommon *sub)
{
    Vec wallResult;
    Vec wallVec;
    Vec probePos;
    int landed;
    float groundY;
    float pitch;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        if ((int)(unsigned char)self->mode != ITEM_REACT_TIMEOUT) {
            sub->timers[0] = 10;
        } else {
            sub->timers[0] = 0;
        }
        self->step = (unsigned char)self->step + 1;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    if (sub->timers[0] == 0) {
        self->sprite.alpha = self->sprite.alpha - 0.05f;
        if (self->sprite.alpha < 0.0f) {
            Item_Finish(self);
            return;
        }
    }
    self->velocity.y += -0.2f;
    Item_AccelForClass(self, 12.0f, 17.0f);
    self->rotation.x = BuildOrientationFromYaw(0.26179934f + self->rotation.x);
    self->rotation.y =
        AngleStepTowards_Shortest(self->rotation.y, Vec3_ToYaw(&self->velocity), 0.17453289f);
    Item_DecayVelocityScalar(self, 3.0f);
    if (Item_CheckWallCollision(self, &wallResult, 0) != 0) {
        wallVec = wallResult;
        Item_BounceOffWall(0.5f, 0.0f, self, &wallVec, 0, 0);
    }
    FAbs_FloatAsDouble(BuildOrientationFromYaw(self->rotation.x));
    if (Item_AdvanceFallingDrop(self, 3.0f, &landed, &groundY) != 0 && landed != 0) {
        self->velocity.y *= -0.1f;
        probePos = self->position;
        pitch = Item_ProbeLateralGroundPitch(&probePos, self->rotation.y, 5.0f,
                                             self->position.y - groundY);
        if (0.26179934f < FAbs_FloatAsDouble(pitch)) {
            if (0.0f < pitch) {
                Vec2_RotateY(&self->velocity, &self->velocity,
                             0.1f * -(pitch - 0.26179934f));
            } else {
                Vec2_RotateY(&self->velocity, &self->velocity,
                             0.1f * -(0.26179934f + pitch));
            }
        }
    }
}

static inline void EggItem_StopRollSE(ItemWorkCommon *sub)
{
    if (sub->rollSeCh >= 0) {
        SoundMgr_StopSE_OrSpecial(200, sub->rollSeCh);
        sub->rollSeCh = -1;
    }
}

void EggItem_Tick_HeldAndHoming_3B3C(ItemObject *self, ItemWorkCommon *sub)
{
    Vec wallResult;
    Vec localPos;
    Vec localVel;
    Vec wallVec;
    Vec burstPos;
    Vec burstVel;
    Vec probePos;
    int landed;
    float groundY;
    int collision;
    float pitch;
    float ratio;
    float thr;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->step = (unsigned char)self->step + 1;
        self->subStep = 0;
        /* fallthrough */
    case ITEM_STEP_RUN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_ShowFadingIn(self);
            self->subStep = (unsigned char)self->subStep + 1;
            /* fallthrough */
        case ITEM_STEP_RUN:
            GabyouItem_BuildLocalTransformFromHandJoint(3.0f, 0.0f, 1.2f, self, 1);
            Item_HideDuringCoinJump(self, sub->driver);
            switch (sub->launch) {
            case 1:
                self->sprite.animated = 1;
                sub->launch = 0;
                Item_DetachAndLaunch(self, 5.0f, (-0.17453289f), &sub->anchor);
                self->step = (unsigned char)self->step + 1;
                self->subStep = 0;
                return;
            case 2:
                Item_Discard(self, &sub->launch);
                return;
            }
            Mtx44_GetTranslation_RowMajor(&sub->anchor,
                                          KartDriver_GetJointByIdx(sub->driver, 0xc));
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(self);
            sub->timers[0] = 600;
            sub->timers[2] = 0;
            sub->timers[1] = 0;
            sub->u00.directHit = 8;
            sub->rollSeCh = -1;
            self->subStep = (unsigned char)self->subStep + 1;
            /* fallthrough */
        case ITEM_STEP_RUN:
            break;
        }
        self->velocity.y += -0.2f;
        Item_AccelForClass(self, 12.0f, 17.0f);
        RaceVoice_OnItemMove(&self->position.x);
        self->rotation.x = BuildOrientationFromYaw(0.26179934f + self->rotation.x);
        self->rotation.y =
            AngleStepTowards_Shortest(self->rotation.y, Vec3_ToYaw(&self->velocity), 0.17453289f);
        Item_DecayVelocityScalar(self, 3.0f);
        collision = ItemCollision_Check(self);
        switch (collision) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                        (short)ItemAlias_HitRemapLookup(self->kind), 0);
            /* fallthrough */
        case ITEMCOLL_BLOCKED:
            if (collision == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
            Item_HitOffKeepTarget(self, &sub->target);
            EggItem_StopRollSE(sub);
            if (collision == ITEMCOLL_HIT) {
                sub->u00.directHit = 1;
            } else {
                sub->u00.directHit = 0;
            }
            Item_React(self, ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
            localVel = self->velocity;
            localPos = self->position;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                            &localPos, &localVel);
            Item_FlyFreeFor(self, &sub->timers[2], 5);
            break;
        case ITEMCOLL_HELD:
            Item_ReportHitKeepTarget(self, &sub->driver, &sub->target);
            EggItem_StopRollSE(sub);
            Item_React(self, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (sub->timers[2] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((int)self->hitState == ITEMHIT_HIT) {
            Item_HitOffAndStop(self);
            EggItem_StopRollSE(sub);
            Item_React(self, ITEM_REACT_ITEM_HIT);
            return;
        }
        if (Item_CheckWallCollision(self, &wallResult, 0) != 0) {
            if (sub->u00.directHit != 0) {
                sub->u00.directHit = sub->u00.directHit - 1;
            }
            if (sub->u00.directHit != 0) {
                wallVec = wallResult;
                Item_BounceOffWall(0.5f, 0.0f, self, &wallVec, 0xcb, 3);
            } else {
                Item_HitOffAndStop(self);
                EggItem_StopRollSE(sub);
                Item_React(self, ITEM_REACT_WALL);
                return;
            }
        }
        ratio = FAbs_FloatAsDouble(BuildOrientationFromYaw(self->rotation.x)) / 0.017453289f;
        thr = 90.0f;
        if (Item_AdvanceFallingDrop(self, (ratio < thr) ? 3.0f : 0.20000005f * ((ratio - thr) / thr) + 3.0f, &landed, &groundY) != 0) {
            if (landed != 0) {
                if (sub->timers[1] == 0) {
                    burstVel = self->velocity;
                    burstPos = self->position;
                    DrawEffect_ItemHitOriented_Spawn((float *)&burstPos, (float *)&burstVel, 3);
                    sub->timers[1] = 3;
                }
                self->velocity.y *= -0.1f;
                probePos = self->position;
                pitch = Item_ProbeLateralGroundPitch(&probePos, self->rotation.y, 5.0f,
                                                     self->position.y - groundY);
                if (0.26179934f < FAbs_FloatAsDouble(pitch)) {
                    if (0.0f < pitch) {
                        Vec2_RotateY(&self->velocity, &self->velocity,
                                     0.1f * -(pitch - 0.26179934f));
                    } else {
                        Vec2_RotateY(&self->velocity, &self->velocity,
                                     0.1f * -(0.26179934f + pitch));
                    }
                }
                if (sub->rollSeCh < 0) {
                    sub->rollSeCh = SoundMgr_CountActiveSEInstances(200);
                    if (sub->rollSeCh >= 0) {
                        SoundMgr_PlaySE_Positional(200, self->position, sub->rollSeCh);
                    }
                } else {
                    SoundMgr_PlaySE_WithChannel(200, self->position, sub->rollSeCh);
                }
            } else {
                EggItem_StopRollSE(sub);
            }
        } else {
            Item_HitOff(self);
            EggItem_StopRollSE(sub);
            Item_React(self, ITEM_REACT_FELL);
            return;
        }
        if (sub->timers[0] != 0) {
            return;
        }
        Item_HitOff(self);
        EggItem_StopRollSE(sub);
        Item_React(self, ITEM_REACT_TIMEOUT);
        return;
    }
}

void EggItem_Dispatch_3B3C(ItemObject *self)
{
    Vec pos;
    Vec rot;
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, 0x3c);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, g_goroEggJointName, JOBJ_HIDDEN, 0);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, g_goroEggShardJointName, JOBJ_HIDDEN, 1);
        Item_StartActiveWithPriority(self, 4);
        /* fallthrough */
    case ITEM_STATE_ACTIVE:
        EggItem_Tick_HeldAndHoming_3B3C(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            EggItem_ReboundHit(self, sub);
            break;
        case ITEM_REACT_TETHER:
            EggItem_TetherToKart(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            ShellPile_Spawn(self, sub);
            Item_Finish(self);
            break;
        case ITEM_REACT_WALL:
            ShellPile_Spawn(self, sub);
            Item_Finish(self);
            break;
        case ITEM_REACT_FELL:
            EggItem_OnGroundDriftTick_3B3C(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            EggItem_OnGroundDriftTick_3B3C(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    Item_PlaceSpriteVia(self, &pos, &rot);
    if (sub->timers[0] != 0) {
        sub->timers[0] = sub->timers[0] - 1;
    }
    if (sub->timers[1] != 0) {
        sub->timers[1] = sub->timers[1] - 1;
    }
    if (sub->timers[2] != 0) {
        sub->timers[2] = sub->timers[2] - 1;
    }
    if (sub->timers[3] != 0) {
        sub->timers[3] = sub->timers[3] - 1;
    }
}
