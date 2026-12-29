/* 0x800E3C30..0x800E4F18: the Teresa (Boo) item (ITEM_TERESA,
 * it_c_00_teresa.dat). */
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemReactInline.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemMotionInline.h"
#include "game/ItemSpriteAnim.h"
#include "game/JointByName.h"
#include "game/types/DrawEffect.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/TeresaWork.h"
#include "game/types/Vec.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/MathLib.h"
#include "game/clGame.h"
#include "game/types/SpriteSlot.h"
#include "game/SoundMgr_SE.h"
#include "game/DrawEffectSpawn.h"
#include "game/DrawEffectHitFx.h"
#include "game/ItemFinish.h"
#include "game/ItemAlias.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"

/* Defined below. */
static void Teresa_Burst(ItemObject *self, TeresaWork *sub);
static void Teresa_OrbitBack(ItemObject *self, TeresaWork *sub);
static void Teresa_TetherToKart(ItemObject *self, TeresaWork *sub);
void ItemObject_Teresa_BoundToVictimTick(ItemObject *self, TeresaWork *sub);
static void Teresa_Fade(ItemObject *self, TeresaWork *sub);
void ItemObject_Teresa_Tick_HeldAndHoming(ItemObject *self, TeresaWork *sub);

/* Teresa (Boo) item. State 1 runs the hold/throw/homing logic
 * (ItemObject_Teresa_Tick_HeldAndHoming); state 2 plays the ending picked by
 * the end code in mode: track the robbed kart, burst into pieces, tether back
 * to the owner, orbit the kart or fade away. */
void Item_Tick_Teresa(ItemObject *self) {
    TeresaWork *sub = (TeresaWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_C_00_TERESA);
        Item_StartActiveWithPriority(self, 3);
    case ITEM_STATE_ACTIVE:
        ItemObject_Teresa_Tick_HeldAndHoming(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            ItemObject_Teresa_BoundToVictimTick(self, sub);
            break;
        case ITEM_REACT_BLOCKED:
            Teresa_Burst(self, sub);
            break;
        case ITEM_REACT_TETHER:
            Teresa_TetherToKart(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Teresa_Burst(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            Teresa_OrbitBack(self, sub);
            break;
        case ITEM_REACT_WALL:
            Teresa_Burst(self, sub);
            break;
        case ITEM_REACT_FELL:
            Teresa_Fade(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            Teresa_Fade(self, sub);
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

/* Teresa (Boo) item held in the character's hand, then thrown. Once thrown it
 * homes in on the tracked target and, on a hit, steals that kart's item (the
 * ItemCollision result picks the outcome) and switches to the track-to-kart
 * state. Wall hits, landing and timeouts end it with their own end codes in
 * mode. */
void ItemObject_Teresa_Tick_HeldAndHoming(ItemObject *self, TeresaWork *sub) {
    Vec kartPos;
    short alias;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        if (self->variant != 0) {
            Mtx44_GetTranslation_RowMajor(&kartPos, sub->target->GetKartRootMtx());
            self->rotation.y = Vec3_HorizontalYawTo(&self->position, &kartPos);
            self->scale = 1.0f;
            self->sprite.alpha = 1.0f;
            Item_React(self, ITEM_REACT_HIT_KART);
            return;
        }
        Item_NextStep(self);
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.SetMatrixSourceEnabled(1);
            Item_StartSpriteAnim(self, 5);
            Item_BeginFadeIn(self);
            self->subStep++;
        case ITEM_STEP_RUN:
            Item_BuildLocalTransformFromHandJoint(-0.5f, DEG_TO_RAD(-15.0f), 0.7f, self, 1);
            if (sub->driver->IsFirstPersonViewer()) {
                self->sprite.flags |= SPRITE_HIDDEN;
            } else {
                self->sprite.flags &= ~SPRITE_HIDDEN;
            }
            switch (sub->launch) {
            case ITEM_LAUNCH_RELEASE:
                sub->launch = 0;
                self->sprite.flags &= ~SPRITE_HIDDEN;
                Item_DetachAndLaunch(self, 5.0f, 0.0f, &sub->anchor);
                Item_NextStep(self);
                break;
            case ITEM_LAUNCH_DISCARD:
                Item_Discard(self, &sub->launch);
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, KARTJOINT_HAND));
            }
        }
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(self);
            self->sprite.SetAnim(0, 0.0f);
            self->sprite.SetSpeed(1.5f);
            ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
            sub->u14.groundY = self->position.y - sub->u14.groundY;
            sub->timers[0] = 300;
            sub->timers[1] = 0;
            self->subStep++;
        case ITEM_CHASE_WIND_UP:
            if (self->sprite.state == SPRITE_ANIM_DONE) {
                Item_StartSpriteAnim(self, 1);
                self->subStep++;
            }
            break;
        case ITEM_CHASE_RUN:
            self->AccelClampVelocity((g_ccClass == CCCLASS_50) ? 17.0f : 22.0f,
                                    (g_ccClass == CCCLASS_50) ? 1.0f : 2.0f);
            RaceVoice_OnItemMove(&self->position);
            break;
        }

        self->HomingScanAndSteer(&self->rotation.y, 0);
        self->EaseScale(1.0f);
        switch (self->CheckCollision()) {
        case ITEMCOLL_HIT:
            alias = ItemAlias_HitRemapLookup(self->kind);
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self), alias, 0);
            sub->target = ItemTracker_GetTargetKart(self);
            self->DispatchHit(0, 0, 0);
            Item_HitOffAndReact(self, ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_BLOCKED:
            RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            Item_HitOffKeepTarget(self, &sub->target);
            Item_React(self, ITEM_REACT_BLOCKED);
            return;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
            sub->homing = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            Item_FlyFreeFor(self, &sub->timers[1], 5);
            break;
        case ITEMCOLL_HELD:
            Item_ReportHitKeepTarget(self, &sub->driver, &sub->target);
            Item_React(self, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (sub->timers[1] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if (self->hitState == ITEMHIT_HIT) {
            Item_HitOffAndStop(self);
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                Item_React(self, ITEM_REACT_ITEM_HIT);
            } else {
                Item_React(self, ITEM_REACT_PUSHED);
            }
            return;
        }
        if (self->CheckWallCollision(0, 0) != 0) {
            Item_HitOffAndStop(self);
            Item_React(self, ITEM_REACT_WALL);
            return;
        }
        if (Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &sub->u14.groundY) == 0 && self->subStep == ITEM_CHASE_RUN) {
            Item_HitOffAndReact(self, ITEM_REACT_FELL);
            return;
        }
        if (sub->timers[0] == 0 && self->subStep == ITEM_CHASE_RUN) {
            Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
        }
        break;
    }
}

/* Plays animation 4, slows down, and fades out after 40 frames. */
static void Teresa_Fade(ItemObject *self, TeresaWork *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StartSpriteAnim(self, 4);
        sub->timers[0] = 40;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    self->EaseScale(1.0f);
    Vec3_Scale(0.9f, &self->velocity, &self->velocity);
    if (sub->timers[0] == 0) {
        Item_FadeOut(self, 0.05f);
    }
}

/* The steps of a Boo on the kart it hit (0 is ITEM_STEP_SETUP). */
enum TeresaBoundStep {
    TERESA_BOUND_LAUGH = 1, /* laughs for up to 1800 frames */
    TERESA_BOUND_FADE = 2   /* 40 frames, then fades out */
};

/* Teresa (Boo) item that flies to the target kart's teresa joint
 * (KARTJOINT_TERESA) and follows it. It plays its laugh animations, then
 * fades out. If the target becomes invincible (status flag 0x10000) it bursts
 * into six pieces and vanishes; while the target is not in the stolen state
 * its lifetime is cut short. */
void ItemObject_Teresa_BoundToVictimTick(ItemObject *self, TeresaWork *sub) {
    float root[4][4];
    Vec trans;
    Vec target;
    Vec diff;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StopNoShadow(self);
        Item_StartSpriteAnim(self, 2);
        sub->timers[0] = 1800;
        sub->timers[2] = 10;
        sub->u14.groundY = 0.0f;
        SoundMgr_PlaySE_Positional(SE_TERESA_LAUGH, self->position, 0);
        self->step++;
    case TERESA_BOUND_LAUGH:
        if (self->sprite.state == SPRITE_ANIM_DONE) {
            Item_StartSpriteAnim(self, 3);
        }
        if (sub->timers[0] == 0 && self->sprite.state == SPRITE_ANIM_WRAP) {
            SoundMgr_PlaySE_Positional(SE_TERESA_LAUGH, self->position, 0);
            Item_StartSpriteAnim(self, 4);
            sub->timers[1] = 40;
            self->step++;
        }
        break;
    case TERESA_BOUND_FADE:
        if (sub->timers[1] == 0) {
            if (Item_FadeStep(self, 0.05f)) {
                Item_Finish(self);
                return;
            }
        }
        break;
    }

    if (sub->target->IsFirstPersonViewer()) {
        self->sprite.flags |= SPRITE_HIDDEN;
    } else {
        self->sprite.flags &= ~SPRITE_HIDDEN;
    }
    if (sub->target != 0 && sub->timers[2] == 0) {
        ItemEffectBus *st = sub->target->itemBus;
        if (st->HasFlag(ITEMFX_ITEM_STRUCK)) {
            Teresa_Burst(self, sub);
            return;
        } else if (!st->HasFlag(ITEMFX_TERESA)) {
            sub->timers[0] = 0;
        }
    }
    if (sub->target != 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetJointByIdx(sub->target, KARTJOINT_TERESA));
        Mtx44_GetTranslation_ColMajor(&trans, root);
        Vec3_Set(&target, 0.0f, 0.0f, -0.1f);
        Mtx44_TransformVec3(&target, root, target);
        sub->u14.groundY += 0.05f;
        if (1.0f < sub->u14.groundY) {
            sub->u14.groundY = 1.0f;
        }
        if (1.0f == sub->u14.groundY) {
            Vec3_Copy(&self->position, &target);
        } else {
            Vec3_Subtract_DestFirst(&diff, &target, &self->position);
            Vec3_Scale(sub->u14.groundY, &diff, &diff);
            Vec3_Add_DestFirst(&self->position, &self->position, &diff);
        }
        self->rotation.y = AngleStepTowards_Shortest(
            self->rotation.y, Vec3_HorizontalYawTo(&self->position, &trans), DEG_TO_RAD(45.0f));
    }
    self->EaseScale(0.6f * sub->target->GetItemSizeFactor());
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void Teresa_TetherToKart(ItemObject *self, TeresaWork *sub) {
    Item_ReturnToOwnerStopAnim(self, &sub->u14.groundY, &sub->tetherScale, 1, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Teresa_OrbitBack(ItemObject *self, TeresaWork *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StopNoShadow(self);
        Item_StartSpriteAnim(self, 1);
        Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
        sub->timers[0] = 30;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    self->EaseScale(1.0f);
    if (self->OrbitAnchorKart(&sub->anchor, sub->timers[0], 0.0f, DEG_TO_RAD(15.0f)) != 0) {
        Item_Finish(self);
    }
}

/* Bursts into six smoke puffs from the centre joint with SE_ITEM_BURST and
 * ends. */
static void Teresa_Burst(ItemObject *self, TeresaWork *sub) {
    Vec jpos;

    JointByName_GetWorldPosition(&jpos, &self->sprite, "teresa_4_center_joint");
    for (int i = 0; i < 6; i++) {
        DrawEffect *e = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
        if (e != 0) {
            Vec3_Copy(&e->pos, &jpos);
            Vec3_Set(&e->vel, 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
            Vec2_RotateX(&e->vel, &e->vel, DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f)));
            Vec2_RotateY(&e->vel, &e->vel, DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f)));
            e->work.smoke.grows = 1;
            e->work.smoke.size = SMOKE_NORMAL;
            e->work.smoke.kind = SMOKE_SIRATAMA;
            e->work.driver = sub->target;
            Vec3_Set(&e->work.offset, 1.0f, 1.0f, 1.0f);
            e->work.smoke.shade = SMOKE_FULL;
        }
    }
    SoundMgr_PlaySE_Positional(SE_ITEM_BURST, self->position, 0);
    Item_Finish(self);
}
