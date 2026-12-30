/* The Kuppa (Bowser) shell item (ITEM_KUPPA_NO_KOURA,
 * it_n_01_koopa_shell.dat). */
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemReactInline.h"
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
#include "game/ItemChaseInline.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"

/* Defined below. */
static void KuppaShell_TetherToKart(ItemObject *self, KuppaShellWork *work);
static void KuppaShell_RollFade(ItemObject *self, KuppaShellWork *work);
void Item_KuppaShell_Held(ItemObject *self, KuppaShellWork *work);

/* Per-frame tick of the Kuppa (Bowser) shell. While ITEM_STATE_ACTIVE it is
 * held or flying; ITEM_STATE_REACT goes by how it stopped flying: tether
 * back to the kart, break into a shell pile, or keep rolling while it fades
 * out. */
void Item_Tick_KuppaShell(ItemObject *self) {
    KuppaShellWork *work = (KuppaShellWork *)(self->work);

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_N_01_KOOPA_SHELL);
        self->sprite.ShowJoint("it_n_01_k_koura_null_joint");
        self->sprite.HideJoint("it_n_01_koware_joint");
        self->StartActiveWithPriority(ITEMPRI_HEAVY);
    case ITEM_STATE_ACTIVE:
        Item_KuppaShell_Held(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_TETHER:
            KuppaShell_TetherToKart(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_ShellPile_Spawn(self, (ItemWorkCommon *)work);
            self->Finish();
            break;
        case ITEM_REACT_WALL:
            Item_ShellPile_Spawn(self, (ItemWorkCommon *)work);
            self->Finish();
            break;
        case ITEM_REACT_FELL:
            KuppaShell_RollFade(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            KuppaShell_RollFade(self, work);
            break;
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

inline void KuppaShellWork::StopRollSE() {
    SoundMgr_EndSE(SE_KUPPA_SHELL_ROLL, seCh);
}

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, KuppaShellWork *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->ShowFadingIn();
        self->subStep++;
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(work->driver, 1.5f, DEG_TO_RAD(10.0f), 1.4f);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->Throw(&work->launch, 5.0f, DEG_TO_RAD(-10.0f), &work->launchPos);
            break;
        case ITEM_LAUNCH_DISCARD:
            self->Discard(&work->launch);
            break;
        default:
            work->driver->GetJointTranslation(KARTJOINT_HAND, &work->launchPos);
            break;
        }
        break;
    }
}

/* The Kuppa (Bowser) shell held and flying. ITEM_STEP_HELD keeps it in the
 * kart's hand until it is thrown; ITEM_STEP_THROWN rolls it forward, bouncing
 * off seven walls (the eighth breaks it) and hopping along the ground, until
 * another item hits it, a wall stops it, it falls or 600 frames are up. It
 * rolls on over the karts it hits. */
void Item_KuppaShell_Held(ItemObject *self, KuppaShellWork *work) {
    Vec normal;
    int hit;
    int landed;
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_HELD:
        TickHeld(self, work);
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->HitOnWithShadow();
            work->timers[0] = 600;
            work->timers[2] = 0;
            work->timers[1] = 0;
            work->bounces = 8;
            work->seCh = -1;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        self->velocity.y += -0.2f;
        self->AccelForClass(12.0f, 17.0f);
        RaceVoice_OnItemMove(&self->position);
        Angle_TurnBy(self->rotation.y, 15.0f);
        self->EaseScale(8.0f);
        hit = self->CheckCollision();
        switch (hit) {
        case ITEMCOLL_HIT:
            self->SayHit(work->driver);
        case ITEMCOLL_BLOCKED:
            self->HitOrBlocked(work->driver, hit, 0);
            ItemTracker_SetTrackPhase(self, 1);
            break;
        case ITEMCOLL_DEFLECTED:
            self->SayDeflected(work->driver);
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            work->timers[2] = 5;
            break;
        case ITEMCOLL_HELD:
            self->ReportHitKeepTarget(&work->driver, &work->target);
            work->StopRollSE();
            self->React(ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        self->BackOnTrackAfter(work->timers[2]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOffAndStop();
            work->StopRollSE();
            self->React(ITEM_REACT_ITEM_HIT);
            return;
        }
        if (self->CheckWallCollision(&normal)) {
            Item_UseBounce(work->bounces);
            if (work->bounces != 0) {
                Item_BounceOffWall(0.5f, 0.0f, self, normal, SE_ITEM_HIT, HITFX_LARGE);
            } else {
                self->HitOffAndStop();
                work->StopRollSE();
                self->React(ITEM_REACT_WALL);
                return;
            }
        }
        if (self->AdvanceFallingDrop(2.5f, &landed, &groundY)) {
            if (landed != 0) {
                if (work->timers[1] == 0) {
                    DrawEffect_ItemHitOriented_Spawn(self->position, self->velocity, HITFX_LARGE);
                    work->timers[1] = 3;
                }
                self->velocity.y *= -0.1f;
                Item_ProbeLateralGroundPitch(self->position, Vec3_ToYaw(&self->velocity), 5.0f,
                                             self->position.y - groundY);
                self->TurnWithLean();
            }
        } else {
            self->StopRolling(work, ITEM_REACT_FELL);
            return;
        }
        if (work->timers[0] == 0) {
            self->StopRolling(work, ITEM_REACT_TIMEOUT);
            return;
        }
        SoundMgr_LoopSE(SE_KUPPA_SHELL_ROLL, self->position, work->seCh);
        break;
    }
}

/* Rolls on, spinning, bouncing off walls and turning down slopes, and
 * fades out once the fade delay is up. */
static void KuppaShell_RollFade(ItemObject *self, KuppaShellWork *work) {
    Vec normal;
    int landed;
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->SetFadeDelay(&work->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0 && self->FadeStep(0.05f)) {
        self->Finish();
        return;
    }
    self->velocity.y += -0.2f;
    self->AccelForClass(12.0f, 17.0f);
    Angle_TurnBy(self->rotation.y, 15.0f);
    self->EaseScale(8.0f);
    if (self->CheckWallCollision(&normal)) {
        Item_BounceOffWall(0.5f, 0.0f, self, normal, 0, HITFX_NONE);
    }
    if (self->AdvanceFallingDrop(2.5f, &landed, &groundY) && landed != 0) {
        self->velocity.y *= 0.1f;
        self->rotation.z =
            Item_ProbeLateralGroundPitch(self->position, self->rotation.y, 5.0f, self->position.y - groundY);
        self->TurnWithLean();
    }
}

/* Plain static helpers of Item_Tick_KuppaShell, inlined there:
 * defined here, their constants open the unit's pool. */
static void KuppaShell_TetherToKart(ItemObject *self, KuppaShellWork *work) {
    self->ReturnToOwner(&work->tether, &work->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}
