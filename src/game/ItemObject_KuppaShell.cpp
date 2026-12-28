/* 0x800F17F4..0x800F2620: the Kuppa (Bowser) shell item
 * (ITEM_KUPPA_NO_KOURA, it_n_01_koopa_shell.dat). */
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemOrbitInline.h"
#include "game/types/HSD_JObj.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/KuppaShellWork.h"
#include "game/types/Vec.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/ItemObjectManager.h"
#include "game/MathLib.h"
#include "game/clGame.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/Item.h"
#include "game/ItemAlias.h"
#include "game/DrawEffectCallbacks.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ShellPile.h"
#include "game/ItemTicks.h"

struct SpriteSlot;
struct KartDriver;
struct Vec;

static void KuppaShell_TetherToKart(ItemObject *self, KuppaShellWork *w);
static void KuppaShell_RollFade(ItemObject *self, KuppaShellWork *w);
void KuppaShell_State1_Held(ItemObject *self, KuppaShellWork *w);

/* ItemObject_Tick_KuppaShell (0x800F1F84): per-frame tick of the
 * Kuppa (Bowser) shell. State 1 is held/flying, state 2 dispatches on how
 * it left the flying state: tether back to the kart, break into a shell
 * pile, or keep rolling while it fades out. */
void ItemObject_Tick_KuppaShell(ItemObject *self) {
    KuppaShellWork *w = (KuppaShellWork *)(self->work);

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(0x45); /* it_n_01_koopa_shell.dat */
        self->sprite.SetJointVisibilityByName("it_n_01_k_koura_null_joint", JOBJ_HIDDEN, 0);
        self->sprite.SetJointVisibilityByName("it_n_01_koware_joint", JOBJ_HIDDEN, 1);
        Item_StartActiveWithPriority(self, 4);
    case ITEM_STATE_ACTIVE:
        KuppaShell_State1_Held(self, w);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_TETHER:
            KuppaShell_TetherToKart(self, w);
            break;
        case ITEM_REACT_ITEM_HIT:
            ShellPile_Spawn(self, (ItemWorkCommon *)w);
            Item_Finish(self);
            break;
        case ITEM_REACT_WALL:
            ShellPile_Spawn(self, (ItemWorkCommon *)w);
            Item_Finish(self);
            break;
        case ITEM_REACT_FELL:
            KuppaShell_RollFade(self, w);
            break;
        case ITEM_REACT_TIMEOUT:
            KuppaShell_RollFade(self, w);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    ItemObject_TickTimers(w->timers);
}

static inline void KuppaShell_StopRollSE(KuppaShellWork *w) {
    if (w->seCh >= 0) {
        SoundMgr_StopSE_OrSpecial(0xB2, w->seCh);
        w->seCh = -1;
    }
}

/* KuppaShell_State1_Held: held and flying states of the Kuppa (Bowser)
 * shell. Sub-state 1 holds it in the kart's hand until it is thrown,
 * sub-state 2 rolls it forward, bouncing off walls a few times and hopping
 * along the ground, until a kart hit, a wall stop, a fall or a timeout ends
 * the flight. */
void KuppaShell_State1_Held(ItemObject *self, KuppaShellWork *w) {
    Vec n;
    int hit;
    int landed;
    float gy;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(self);
    case ITEM_STEP_RUN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_ShowFadingIn(self);
            self->subStep++;
        case ITEM_STEP_RUN:
            Item_BuildLocalTransformFromHandJoint(1.5f, 0.17453289f, 1.4f, self, 1);
            Item_HideInFirstPerson(self, w->driver);
            switch (w->launch) {
            case 1:
                Item_Throw(self, &w->launch, 5.0f, -0.17453289f, &w->launchPos);
                break;
            case 2:
                Item_Discard(self, &w->launch);
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&w->launchPos, KartDriver_GetJointByIdx(w->driver, 12));
                break;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(self);
            w->timers[0] = 600;
            w->timers[2] = 0;
            w->timers[1] = 0;
            w->bounces = 8;
            w->seCh = -1;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        self->velocity.y += -0.2f;
        Item_AccelClampVelocity(self, g_ccClass == CCCLASS_50 ? 12.0f : 17.0f,
                                g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
        RaceVoice_OnItemMove(&self->position);
        self->rotation.y = BuildOrientationFromYaw(0.26179934f + self->rotation.y);
        Item_EaseScale(self, 8.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), 0);
        case ITEMCOLL_BLOCKED:
            if (hit == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
            }
            if (hit == ITEMCOLL_HIT) {
                ItemHit_Dispatch(self, 0, 0, 0);
            }
            ItemTracker_SetTrackPhase(self, 1);
            break;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(w->driver, ItemTracker_GetTargetKart(self));
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            w->timers[2] = 5;
            break;
        case ITEMCOLL_HELD:
            Item_ReportHitKeepTarget(self, &w->driver, &w->target);
            KuppaShell_StopRollSE(w);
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
            Item_HitOffAndStop(self);
            KuppaShell_StopRollSE(w);
            Item_React(self, ITEM_REACT_ITEM_HIT);
            return;
        }
        if (Item_CheckWallCollision(self, &n, 0)) {
            if (w->bounces != 0) {
                w->bounces--;
            }
            if (w->bounces != 0) {
                Item_BounceOffWall(0.5f, 0.0f, self, n, 0xCB, 3);
            } else {
                Item_HitOffAndStop(self);
                KuppaShell_StopRollSE(w);
                Item_React(self, ITEM_REACT_WALL);
                return;
            }
        }
        if (Item_AdvanceFallingDrop(self, 2.5f, &landed, &gy)) {
            if (landed != 0) {
                if (w->timers[1] == 0) {
                    DrawEffect_ItemHitOriented_Spawn(self->position, self->velocity, 3);
                    w->timers[1] = 3;
                }
                self->velocity.y *= -0.1f;
                Item_ProbeLateralGroundPitch(self->position, Vec3_ToYaw(&self->velocity), 5.0f,
                                             self->position.y - gy);
                if (0.26179934f < FAbs_FloatAsDouble(self->rotation.z)) {
                    if (0.0f < self->rotation.z) {
                        Vec2_RotateY(&self->velocity, &self->velocity,
                                     0.1f * -(self->rotation.z - 0.26179934f));
                    } else {
                        Vec2_RotateY(&self->velocity, &self->velocity,
                                     0.1f * -(0.26179934f + self->rotation.z));
                    }
                }
            }
        } else {
            Item_HitOff(self);
            KuppaShell_StopRollSE(w);
            Item_React(self, ITEM_REACT_FELL);
            return;
        }
        if (w->timers[0] == 0) {
            Item_HitOff(self);
            KuppaShell_StopRollSE(w);
            Item_React(self, ITEM_REACT_TIMEOUT);
            return;
        }
        if (w->seCh < 0) {
            w->seCh = SoundMgr_FindFreeSEChannel(0xB2);
            if (w->seCh >= 0) {
                SoundMgr_PlaySE_Positional(0xB2, self->position, w->seCh);
            }
        } else {
            SoundMgr_PlaySE_WithChannel(0xB2, self->position, w->seCh);
        }
        break;
    }
}

static void KuppaShell_RollFade(ItemObject *self, KuppaShellWork *w) {
    Vec n;
    int landed;
    float gy;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        if (self->mode != ITEM_REACT_TIMEOUT) {
            w->timers[0] = 10;
        } else {
            w->timers[0] = 0;
        }
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (w->timers[0] == 0) {
        if (Item_FadeStep(self, 0.05f)) {
            Item_Finish(self);
            return;
        }
    }
    self->velocity.y += -0.2f;
    Item_AccelClampVelocity(self, g_ccClass == CCCLASS_50 ? 12.0f : 17.0f,
                            g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
    self->rotation.y = BuildOrientationFromYaw(0.26179934f + self->rotation.y);
    Item_EaseScale(self, 8.0f);
    if (Item_CheckWallCollision(self, &n, 0)) {
        Item_BounceOffWall(0.5f, 0.0f, self, n, 0, 0);
    }
    if (Item_AdvanceFallingDrop(self, 2.5f, &landed, &gy) && landed != 0) {
        self->velocity.y *= 0.1f;
        self->rotation.z =
            Item_ProbeLateralGroundPitch(self->position, self->rotation.y, 5.0f, self->position.y - gy);
        if (0.26179934f < FAbs_FloatAsDouble(self->rotation.z)) {
            if (0.0f < self->rotation.z) {
                Vec2_RotateY(&self->velocity, &self->velocity, 0.1f * -(self->rotation.z - 0.26179934f));
            } else {
                Vec2_RotateY(&self->velocity, &self->velocity, 0.1f * -(0.26179934f + self->rotation.z));
            }
        }
    }
}

/* Plain static helpers of ItemObject_Tick_KuppaShell, inlined there:
 * defined here, their constants open the unit's pool. */
static void KuppaShell_TetherToKart(ItemObject *self, KuppaShellWork *w) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StopNoShadow(self);
        w->tether = 0.0f;
        w->tetherScale = self->scale;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(w->tetherScale, 0.087266445f, 0.087266445f, self, &w->tether)) {
        Item_Finish(self);
    }
}
