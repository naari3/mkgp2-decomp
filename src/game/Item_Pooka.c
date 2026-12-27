#include "game/voice/RaceVoice.h"
#include "game/ItemPlaceSprite.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemMotionInline.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemOrbitInline.h"
#include "game/JointByName.h"
#include "game/types/DrawEffect.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/speed_curves.h"
#include "game/MathLib.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"

struct SpriteSlot;
#include "game/SpriteSlot.h"
#include "game/ItemAlias.h"
#include "game/byvalue/Item_ComputeYawRelativeApproach.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemSpriteInline.h"



static inline void Item_GrowScale(ItemObject *self, ItemWorkCommon *sub, float *k)
{
    sub->u14.size += 0.3f;
    if (5.0f < sub->u14.size) {
        sub->u14.size = 5.0f;
    }
    *k = 0.9f * *k + 0.1f;
    self->scale = *k * sub->u14.size;
}

static inline void Item_CheckOpenAnim(ItemObject *self)
{
    if (self->sprite.state == SPRITE_ANIM_DONE) {
        Item_StartSpriteAnim(self, 2);
    }
}

static void Item_Pooka_OrbitBack(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(self, &sub->anchor, &sub->timers[0], 30);
        sub->u18.scaleRatio = self->scale / sub->u14.size;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
        Item_Finish(self);
        return;
    }
    Item_GrowScale(self, sub, &sub->u18.scaleRatio);
    Item_CheckOpenAnim(self);
}

static void Item_Pooka_TetherToKart(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StopNoShadow(self);
        sub->u18.tether = 0.0f;
        sub->u1C.scaleRatio = self->scale;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(sub->u1C.scaleRatio, 0.087266445f, 0.087266445f, self, &sub->u18.tether)) {
        Item_Finish(self);
        return;
    }
    Item_CheckOpenAnim(self);
}

static void Item_Pooka_TickFallFade(ItemObject *self, ItemWorkCommon *sub, Vec *startProbe, Vec *groundProbe)
{
    float gy;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        *startProbe = self->position;
        ItemObject_GetGroundTypeAt(startProbe, &sub->u18.groundY, 0);
        if (self->mode != 5) {
            sub->timers[0] = 10;
        } else {
            sub->timers[0] = 0;
        }
        if (self->mode == 5) {
            self->velocity.y = 0.0f;
        }
        sub->u1C.scaleRatio = self->scale / sub->u14.size;
        self->step++;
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
    if (self->mode != 5) {
        self->velocity.y += -0.1f;
    }
    if (sub->u00.directHit != 0) {
        *groundProbe = self->position;
        if (ItemObject_GetGroundTypeAt(groundProbe, &gy, 0)) {
            self->position.y = self->position.y + (gy - sub->u18.groundY);
            sub->u18.groundY = gy;
        }
    }
    Item_GrowScale(self, sub, &sub->u1C.scaleRatio);
}

void Item_Pooka_HeldThrown(ItemObject *self, ItemWorkCommon *sub)
{
    Vec g;
    int hit;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(self);
    case ITEM_STEP_RUN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_StartSpriteAnim(self, 0);
            Item_ShowFadingIn(self);
            self->subStep++;
        case ITEM_STEP_RUN:
            Item_BuildLocalTransformFromHandJoint(2.0f, 2.8797927f, 1.2f, self, 1);
            Item_HideDuringCoinJump(self, sub->driver);
            switch (sub->launch) {
            case 1:
                Item_Throw(self, &sub->launch, 5.0f, 0.0f, &sub->anchor);
                break;
            case 2:
                Item_Discard(self, &sub->launch);
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, 0xC));
                break;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(self);
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 2.0f);
            g = self->position;
            ItemObject_GetGroundTypeAt(&g, &sub->u18.groundY, 0);
            sub->u18.groundY = self->position.y - sub->u18.groundY;
            sub->u1C.scaleRatio = self->scale / sub->u14.size;
            sub->timers[0] = 300;
            sub->timers[1] = 0;
            self->subStep++;
        case ITEM_STEP_RUN:
            if (self->sprite.state == SPRITE_ANIM_DONE) {
                Item_StartSpriteAnim(self, 2);
                self->subStep++;
            }
            break;
        case 2:
            Item_AccelClampVelocity(self, g_ccClass == CCCLASS_50 ? 12.0f : 17.0f,
                                    g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
            RaceVoice_OnItemMove(&self->position);
            sub->u14.size += 0.3f;
            if (5.0f < sub->u14.size) {
                sub->u14.size = 5.0f;
            }
            break;
        }
        sub->u1C.scaleRatio = 0.9f * sub->u1C.scaleRatio + 0.1f;
        self->scale = sub->u1C.scaleRatio * sub->u14.size;
        hit = ItemCollision_Check(self);
        switch (hit) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                        ItemAlias_HitRemapLookup(self->kind), 0);
        case ITEMCOLL_BLOCKED:
            if (hit == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
        case ITEMCOLL_HELD:
            if (hit == ITEMCOLL_HELD) {
                RaceVoice_OnItemHeld(sub->driver, ItemTracker_GetTargetKart(self));
            }
            Item_HitOffKeepTarget(self, &sub->target);
            if (hit == ITEMCOLL_HIT) {
                sub->u00.directHit = 1;
            } else {
                sub->u00.directHit = 0;
            }
            if (hit != ITEMCOLL_HELD) {
                Item_React(self, ITEM_REACT_HIT_KART);
            } else {
                Item_React(self, ITEM_REACT_TETHER);
            }
            return;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position, self->velocity);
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
            if ((signed char)self->hitSource == ITEMHIT_SRC_ITEM) {
                Item_Stop(self);
                Item_React(self, ITEM_REACT_ITEM_HIT);
                return;
            }
            Item_React(self, ITEM_REACT_PUSHED);
            return;
        }
        if (Item_CheckWallCollision(self, 0, 0)) {
            Item_HitOffAndStop(self);
            Item_React(self, ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(2.0f * self->scale + 7.0f, 1.0f, self, &sub->u18.height) &&
            self->subStep == 2) {
            Item_HitOffAndReact(self, ITEM_REACT_FELL);
            return;
        }
        if (sub->timers[0] == 0 && self->subStep == 2) {
            Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
        }
        break;
    }
}


extern void Item_Pooka_HeldThrown(ItemObject *self, ItemWorkCommon *sub);
#include "game/DrawEffectCoinFx.h"
#include "game/DrawEffectSpawn.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemDispose.h"

void Item_Tick_Pooka(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;
    Vec c;
    Vec t;
    Vec fellGroundProbe;
    Vec fellStartProbe;
    Vec timeoutGroundProbe;
    Vec timeoutStartProbe;
    float s;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, 0x71);
        self->hitPriority = 2;
        self->hitState = ITEMHIT_OFF;
        sub->u14.size = 1.0f;
        Item_SetState(self, ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        Item_Pooka_HeldThrown(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            switch (self->step) {
            case ITEM_STEP_SETUP:
                Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[0]);
                sub->u18.scaleRatio = self->scale / sub->u14.size;
                self->step++;
            case ITEM_STEP_RUN:
                break;
            }
            if (sub->timers[0] == 0) {
                if (sub->u00.directHit != 0) {
                    ItemHit_Dispatch(self, 0, &self->position, sub->target);
                }
                {
                    DrawEffect *e;
                    Vec snd;

                    e = DrawEffect_SpawnDirect(Effect_FourSpark_Res65_68_Update);
                    if (e != 0) {
                        JointByName_GetWorldPosition(&e->pos, &self->sprite, "item_center_joint");
                        e->scale = self->scale;
                        e->driver = sub->target;
                    }
                    SoundMgr_PlaySE_Positional(0xBB, self->position, 0);
                    Item_Finish(self);
                }
                break;
            }
            Item_CheckOpenAnim(self);
            c = sub->anchor;
            Vec3_AddNormalizedXZ(self, &sub->vel, &c);
            Mtx44_GetTranslation_RowMajor(&t, KartDriver_GetKartRootMtx(sub->target));
            Vec3_Add_DestFirst(&self->position, &t, &sub->vel);
            Item_GrowScale(self, sub, &sub->u18.scaleRatio);
            break;
        case ITEM_REACT_TETHER:
            Item_Pooka_TetherToKart(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            {
                DrawEffect *e;
                Vec snd;

                e = DrawEffect_SpawnDirect(Effect_FourSpark_Res65_68_Update);
                if (e != 0) {
                    JointByName_GetWorldPosition(&e->pos, &self->sprite, "item_center_joint");
                    e->scale = self->scale;
                    e->driver = sub->target;
                }
                SoundMgr_PlaySE_Positional(0xBB, self->position, 0);
                Item_Finish(self);
            }
            break;
        case ITEM_REACT_PUSHED:
            Item_Pooka_OrbitBack(self, sub);
            break;
        case ITEM_REACT_WALL:
            {
                DrawEffect *e;

                e = DrawEffect_SpawnDirect(Effect_FourSpark_Res65_68_Update);
                if (e != 0) {
                    JointByName_GetWorldPosition(&e->pos, &self->sprite, "item_center_joint");
                    e->scale = self->scale;
                    e->driver = sub->target;
                }
                SoundMgr_PlaySE_Positional(0xBB, self->position, 0);
                Item_Finish(self);
            }
            break;
        case ITEM_REACT_FELL:
            Item_Pooka_TickFallFade(self, sub, &fellStartProbe, &fellGroundProbe);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_Pooka_TickFallFade(self, sub, &timeoutStartProbe, &timeoutGroundProbe);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    Item_PlaceSpriteVia(self, &pos, &rot);
    s = 1.0f / sub->u14.size;
    SpriteSlot_SetJointScaleByName(&self->sprite, "item_left_reg_chn2_joint", s, s, s);
    SpriteSlot_SetJointScaleByName(&self->sprite, "item_light_reg_chn3_joint", s, s, s);
    SpriteSlot_SetJointScaleByName(&self->sprite, "item_tail_chn1_joint", s, s, s);
    ItemObject_TickTimers(sub->timers);
}

