/* 0x800EADB4..0x800EBC00: the rolling egg (ITEM_GOROGOR_TAMAGO,
 * it_p_01_goro_egg.dat), a twin of the barrel and shell items. Held, then
 * thrown and rolling for 600 frames with its rolling sound (rollSeCh). A
 * kart hit rides along with the kart, hits it and breaks the egg into its
 * pieces (ShellPile_Spawn); an item or a wall break it at once; a fall or
 * the end of its time make it tumble on and fade. */

#include "game/ItemTimer.h"
#include "game/voice/RaceVoice.h"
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
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemTracker.h"
#include "game/ItemObjectManager.h"
#include "game/clGame.h"

#include "game/DrawEffectCallbacks.h"
#include "game/ItemAlias.h"
#include "game/KartItem.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ShellPile.h"
#include "game/ItemTicks.h"
struct ItemWorkCommon;

static void EggItem_TetherToKart(ItemObject *self, ItemWorkCommon *sub);
static void EggItem_ReboundHit(ItemObject *self, ItemWorkCommon *sub);
void EggItem_OnGroundDriftTick(ItemObject *self, ItemWorkCommon *sub);
void EggItem_Tick_HeldAndHoming(ItemObject *self, ItemWorkCommon *sub);

/* The egg's states, by the reaction its roll ends in. */
void EggItem_Dispatch(ItemObject *self) {
    ItemWorkCommon *sub = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_P_01_GORO_EGG);
        self->sprite.SetJointVisibilityByName("item_goro_egg_joint", JOBJ_HIDDEN, 0);
        self->sprite.SetJointVisibilityByName("item_goro_egg_hahen_joint", JOBJ_HIDDEN, 1);
        Item_StartActiveWithPriority(self, 4);
        /* fallthrough */
    case ITEM_STATE_ACTIVE:
        EggItem_Tick_HeldAndHoming(self, sub);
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
            EggItem_OnGroundDriftTick(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            EggItem_OnGroundDriftTick(self, sub);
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

inline void ItemWorkCommon::StopRollSE() {
    if (rollSeCh >= 0) {
        SoundMgr_StopSE_OrSpecial(200, rollSeCh);
        rollSeCh = -1;
    }
}

/* In the hand until thrown or dropped, then rolls at its target, bouncing
 * off walls (sound 0xCB), and turns into the reaction its collision gives;
 * the rolling sound stops when it does. */
void EggItem_Tick_HeldAndHoming(ItemObject *self, ItemWorkCommon *sub) {
    Vec wallResult;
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
            Item_BuildLocalTransformFromHandJoint(3.0f, 0.0f, 1.2f, self, 1);
            Item_HideInFirstPerson(self, sub->driver);
            switch (sub->launch) {
            case 1:
                self->sprite.animated = 1;
                sub->launch = 0;
                Item_DetachAndLaunch(self, 5.0f, -0.17453289f, &sub->anchor);
                self->step = (unsigned char)self->step + 1;
                self->subStep = 0;
                return;
            case 2:
                Item_Discard(self, &sub->launch);
                return;
            }
            Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, 0xc));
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
        Item_EaseScale(self, 3.0f);
        collision = ItemCollision_Check(self);
        switch (collision) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), 0);
            /* fallthrough */
        case ITEMCOLL_BLOCKED:
            if (collision == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
            Item_HitOffKeepTarget(self, &sub->target);
            sub->StopRollSE();
            if (collision == ITEMCOLL_HIT) {
                sub->u00.directHit = 1;
            } else {
                sub->u00.directHit = 0;
            }
            Item_React(self, ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            Item_FlyFreeFor(self, &sub->timers[2], 5);
            break;
        case ITEMCOLL_HELD:
            Item_ReportHitKeepTarget(self, &sub->driver, &sub->target);
            sub->StopRollSE();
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
            sub->StopRollSE();
            Item_React(self, ITEM_REACT_ITEM_HIT);
            return;
        }
        if (Item_CheckWallCollision(self, &wallResult, 0) != 0) {
            if (sub->u00.directHit != 0) {
                sub->u00.directHit = sub->u00.directHit - 1;
            }
            if (sub->u00.directHit != 0) {
                Item_BounceOffWall(0.5f, 0.0f, self, wallResult, 0xcb, 3);
            } else {
                Item_HitOffAndStop(self);
                sub->StopRollSE();
                Item_React(self, ITEM_REACT_WALL);
                return;
            }
        }
        ratio = FAbs_FloatAsDouble(BuildOrientationFromYaw(self->rotation.x)) / 0.017453289f;
        thr = 90.0f;
        if (Item_AdvanceFallingDrop(self, (ratio < thr) ? 3.0f : 0.20000005f * ((ratio - thr) / thr) + 3.0f,
                                    &landed, &groundY) != 0) {
            if (landed != 0) {
                if (sub->timers[1] == 0) {
                    DrawEffect_ItemHitOriented_Spawn(self->position, self->velocity, 3);
                    sub->timers[1] = 3;
                }
                self->velocity.y *= -0.1f;
                pitch = Item_ProbeLateralGroundPitch(self->position, self->rotation.y, 5.0f,
                                                     self->position.y - groundY);
                if (0.26179934f < FAbs_FloatAsDouble(pitch)) {
                    if (0.0f < pitch) {
                        Vec2_RotateY(&self->velocity, &self->velocity, 0.1f * -(pitch - 0.26179934f));
                    } else {
                        Vec2_RotateY(&self->velocity, &self->velocity, 0.1f * -(0.26179934f + pitch));
                    }
                }
                if (sub->rollSeCh < 0) {
                    sub->rollSeCh = SoundMgr_FindFreeSEChannel(200);
                    if (sub->rollSeCh >= 0) {
                        SoundMgr_PlaySE_Positional(200, self->position, sub->rollSeCh);
                    }
                } else {
                    SoundMgr_PlaySE_WithChannel(200, self->position, sub->rollSeCh);
                }
            } else {
                sub->StopRollSE();
            }
        } else {
            Item_HitOff(self);
            sub->StopRollSE();
            Item_React(self, ITEM_REACT_FELL);
            return;
        }
        if (sub->timers[0] != 0) {
            return;
        }
        Item_HitOff(self);
        sub->StopRollSE();
        Item_React(self, ITEM_REACT_TIMEOUT);
        return;
    }
}

/* Off the course or out of time: rolls on, tumbling and turning down
 * slopes, and fades after 10 frames (at once on a time-out). */
void EggItem_OnGroundDriftTick(ItemObject *self, ItemWorkCommon *sub) {
    Vec wallResult;
    int landed;
    float groundY;
    float pitch;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        if (self->mode != ITEM_REACT_TIMEOUT) {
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
    self->rotation.y = AngleStepTowards_Shortest(self->rotation.y, Vec3_ToYaw(&self->velocity), 0.17453289f);
    Item_EaseScale(self, 3.0f);
    if (Item_CheckWallCollision(self, &wallResult, 0) != 0) {
        Item_BounceOffWall(0.5f, 0.0f, self, wallResult, 0, 0);
    }
    FAbs_FloatAsDouble(BuildOrientationFromYaw(self->rotation.x));
    if (Item_AdvanceFallingDrop(self, 3.0f, &landed, &groundY) != 0 && landed != 0) {
        self->velocity.y *= -0.1f;
        pitch =
            Item_ProbeLateralGroundPitch(self->position, self->rotation.y, 5.0f, self->position.y - groundY);
        if (0.26179934f < FAbs_FloatAsDouble(pitch)) {
            if (0.0f < pitch) {
                Vec2_RotateY(&self->velocity, &self->velocity, 0.1f * -(pitch - 0.26179934f));
            } else {
                Vec2_RotateY(&self->velocity, &self->velocity, 0.1f * -(0.26179934f + pitch));
            }
        }
    }
}

/* After a kart hit: rides along with that kart for the rebound, then hits
 * it if it struck directly and breaks into its pieces. */
static void EggItem_ReboundHit(ItemObject *self, ItemWorkCommon *sub) {
    Vec kartPos;
    Mtx44_GetTranslation_RowMajor(&kartPos, sub->target->GetKartRootMtx());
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
        Item_EaseScale(self, 3.0f);
        self->rotation.x = BuildOrientationFromYaw(0.26179934f + self->rotation.x);
    }
}

/* Plain static helpers of EggItem_Dispatch, inlined there: defined
 * here, their constants open the unit's pool. */
static void EggItem_TetherToKart(ItemObject *self, ItemWorkCommon *sub) {
    int code;
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginReturnToOwner(self, &sub->u14.tether, &sub->u18.tetherScale);
        self->step = (unsigned char)self->step + 1;
        /* fallthrough */
    case ITEM_STEP_RUN:
        break;
    }
    code =
        Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.087266445f, 0.087266445f, self, &sub->u14.tether);
    if (code != 0) {
        Item_Finish(self);
    }
}
