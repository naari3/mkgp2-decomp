#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemOrbitInline.h"
#include "game/types/HSD_JObj.h"
#include "game/types/DrawEffect.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/types/ItemBendParam.h"
#include "game/SpriteSlot.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/MathLib.h"

#include "game/ItemHitRegistry.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
struct KartDriver;
struct Vec;
extern char ItemObject_GetGroundTypeAt(Vec *pos, float *y, Vec *n);
extern void Vec3_OrthoProjectThenScaleByLen(struct Vec *dst, Vec *v, Vec *n); /* MathLib.c defines it on Vec3f */
extern void SpriteSlot_Container_Free(struct ItemObject *); /* with ItemObjectManager.h in place of this copy the unit does not build the same */

ItemBendParam g_kannsyakuDamaPieceBends[7] = {
    { -0.12217302f, 0.20943946f, 0.0f },
    { -0.14835295f, 0.13962631f, 0.0f },
    { -0.17453289f, 0.069813155f, 0.0f },
    { -0.069813155f, 0.0f, 0.0f },
    { -0.017453289f, -0.069813155f, 0.0f },
    { -0.09599309f, -0.13962631f, 0.0f },
    { -0.043633223f, -0.20943946f, 0.0f }
};


static void Item_KannsyakuDama_OrbitBack(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(self, &sub->anchor, &sub->timers[0], 30);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_DecayVelocityScalar(self, 2.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.0f, 0.0f)) {
        Item_Finish(self);
    }
}

static void Item_KannsyakuDama_TetherToKart(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginReturnToOwner(self, &sub->u14.tether, &sub->u18.tetherScale);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.0f, 0.0f, self, &sub->u14.tether)) {
        Item_Finish(self);
    }
}

static void Item_KannsyakuDama_Fall(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        if (self->mode != 5) {
            sub->timers[0] = 10;
        } else {
            sub->timers[0] = 0;
        }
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
    Item_DecayVelocityScalar(self, 2.0f);
}

void Item_KannsyakuDama_PieceFlight(ItemObject *self, ItemWorkCommon *sub)
{
    Vec n;
    Vec local;
    Vec bend;
    Vec apPos;
    Vec apVel;
    Vec bias;
    Vec wall;
    Vec gpos;
    Vec ppos;
    Vec vel;
    Vec nrm2;
    float gy;
    int hit;
    float pitch;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(self);
    case ITEM_STEP_RUN:

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.animated = 1;
        self->sprite.alpha = 1.0f;
        self->scale = 0.8f * KartFxParam_GetConst1p5(sub->driver);
        Mtx44_GetTranslation_RowMajor(&self->position, KartDriver_GetJointByIdx(sub->driver, 0xC));
        local = self->position;
        KartDriver_TransformWorldToLocalY0(&self->position, &local, sub->driver);
        bend = self->position;
        Item_BendVelocityByGroundProbe(&self->velocity, &bend, Vec3_ToYaw(&sub->dir), 5.0f,
                                       g_kannsyakuDamaPieceBends[self->variant].pitch);
        Vec2_RotateY(&self->velocity, &self->velocity, g_kannsyakuDamaPieceBends[self->variant].yaw);
        self->rotation.y = Vec3_ToYaw(&self->velocity);
        Item_HitOnWithShadow(self);
        sub->timers[0] = 900;
        ItemHitRegistry_AddEntry(self);
        sub->timers[1] = 0;
        self->subStep++;
    case ITEM_STEP_RUN:
        self->velocity.y += -0.1f;
        Item_HomingScanAndSteer(self, &self->rotation.y, 1);
        break;
    case 2:
        break;
    }

    Item_DecayVelocityScalar(self, 2.0f);
    hit = ItemCollision_Check(self);
    switch (hit) {
    case ITEMCOLL_HIT:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind), 0);
    case ITEMCOLL_BLOCKED:
        if (hit == ITEMCOLL_BLOCKED) {
            RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        }
    case ITEMCOLL_DEFLECTED:
        if (hit == ITEMCOLL_DEFLECTED) {
            RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
        }
        if (self->subStep == 1 && hit == ITEMCOLL_DEFLECTED) {
            sub->homing = 0;
            apVel = self->velocity;
            apPos = self->position;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), &apPos, &apVel);
            ItemTracker_SetTrackPhase(self, 0);
            sub->timers[1] = 5;
            break;
        }
        if (hit == ITEMCOLL_HIT) {
            ItemHit_Dispatch(self, 0, 0, 0);
        }
        Item_HitOffKeepTarget(self, &sub->target);
        bias = self->position;
        Item_ComputeBiasedTargetPos(&self->position, &bias, sub->target);
        Item_Stop(self);
        Item_React(self, ITEM_REACT_HIT_KART);
        return;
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
    if ((signed char)self->hitState == ITEMHIT_HIT) {
        Item_HitOff(self);
        if ((signed char)self->hitSource == ITEMHIT_SRC_ITEM) {
            Item_Stop(self);
            Item_React(self, ITEM_REACT_ITEM_HIT);
            return;
        }
        Item_React(self, ITEM_REACT_PUSHED);
        return;
    }
    if (self->subStep == 1) {
        if (Item_CheckWallCollision(self, &n, 0)) {
            wall = n;
            Item_BounceOffWall(0.2f, 0.0f, self, &wall, 0, 0);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
        }
        gpos = self->position;
        if (ItemObject_GetGroundTypeAt(&gpos, &gy, &n)) {
            if (self->position.y < 1.5f * self->scale + gy) {
                self->position.y = 1.5f * self->scale + gy;
                ppos = self->position;
                pitch = Item_ProbeForwardGroundPitch(&ppos, self->rotation.y, 1.0f,
                                                     1.5f * self->scale);
                GetSpawnPosition(&n, 0.0f, 1.0f, 0.0f);
                Vec2_RotateX(&n, &n, pitch);
                Vec2_RotateY(&n, &n, self->rotation.y);
                nrm2 = n;
                vel = self->velocity;
                Vec3_OrthoProjectThenScaleByLen(&self->velocity, &vel, &nrm2);
                Vec3_Scale(0.5f, &self->velocity, &self->velocity);
                if (Vec3_Magnitude_Wrapper(&self->velocity) < 1.0f) {
                    Item_Stop(self);
                    self->subStep = 2;
                }
            }
        } else {
            Item_HitOffAndReact(self, ITEM_REACT_FELL);
            return;
        }
    }
    if (ItemHitRegistry_RemoveEntry(self, (int)sub->timers[0], 0)) {
        Item_HitOff(self);
        if (self->variant == 0) {
            ItemObject_DecrementCategoryBudget(self);
        }
        SpriteSlot_Container_Free(self);
    }
    }
}

extern void Item_KannsyakuDama_PieceFlight(ItemObject *self, ItemWorkCommon *sub);
#include "game/DrawEffectSpawn.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemPlaceSprite.h"
#include "game/DrawEffectItemFx.h"
/* The unit's initialised small data (.sdata 0x806CF3E0..0x806CF3E8). */
unsigned char g_kannsyakuDamaSpriteAnims[] = "cdefgh";

void Item_KannsyakuDama_PieceTick(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;
    DrawEffect *e;
    int cb;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->kind = ITEM_KANNSYAKU_DAMA;
        SpriteSlot_InitNonLoop(&self->sprite, g_kannsyakuDamaSpriteAnims[self->variant]);
        sub->active = 1;
        Item_StartActiveWithPriority(self, 2);
    case ITEM_STATE_ACTIVE:
        Item_KannsyakuDama_PieceFlight(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (cb = (signed char)self->mode) {
        case ITEM_REACT_HIT_KART:
            SoundMgr_PlaySE_Positional(0x94, self->position, 0);
            e = DrawEffect_SpawnDirect(Effect_KartAttach_Res59_Update);
            if (e) {
                Vec3_Copy(&e->pos, &self->position);
                e->driver = sub->target;
                if (self->mode == 0) {
                    e->variant = 1;
                }
            }
            Item_Finish(self);
            break;
        case ITEM_REACT_TETHER:
            Item_KannsyakuDama_TetherToKart(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            SoundMgr_PlaySE_Positional(0x94, self->position, 0);
            e = DrawEffect_SpawnDirect(Effect_KartAttach_Res59_Update);
            if (e) {
                Vec3_Copy(&e->pos, &self->position);
                e->driver = sub->target;
                if (self->mode == 0) {
                    e->variant = 1;
                }
            }
            Item_Finish(self);
            break;
        case ITEM_REACT_PUSHED:
            Item_KannsyakuDama_OrbitBack(self, sub);
            break;
        case ITEM_REACT_FELL:
            Item_KannsyakuDama_Fall(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_KannsyakuDama_Fall(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        if (self->variant == 0) {
            ItemObject_DecrementCategoryBudget(self);
        }
        SpriteSlot_Container_Free(self);
        return;
    }
    Item_Move(self);
    Item_PlaceSpriteVia(self, &pos, &rot);
    ItemObject_TickTimers(sub->timers);
}

extern struct ItemObject *ItemObject_AllocFromPool(void (*fn)(struct ItemObject *)); /* with ItemObjectManager.h in place of this copy the unit does not build the same */
#include "game/Item_WaraiBukuro.h"

void Item_Tick_KannsyakuDama(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    int i;
    ItemObject *o;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, 0x62);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, g_kansakuPurpleJointName, JOBJ_HIDDEN, 1);
        Item_BeginFadeIn(self);
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 0.0f);
        w->child = ItemObject_AllocGabyou();
        if (w->child) {
            w->child->variant = 1;
        }
        Item_SetState(self, ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        Item_RenderFlyingFromKart(self, w->child, 1, (-0.5f), 0.0f, 0.8f);
        if (w->child) {
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, w->child->sprite.frame);
        }
        Item_HideDuringCoinJump(self, w->driver);
        if (w->launch) {
            self->sprite.animated = 1;
            if (w->launch == 1) {
                for (i = 0; i < 5; i++) {
                    o = ItemObject_AllocFromPool(Item_KannsyakuDama_PieceTick);
                    if (o) {
                        o->variant = (signed char)i;
                        *(unsigned char *)&o->common.aliased = w->aliased; /* stored as a plain byte: the target reloads after it */
                        o->common.aliasKind = w->aliasKind;
                        o->common.owner = w->owner;
                        o->common.driver = w->driver;
                        Vec3_Copy(&o->common.dir, &w->dir);
                    }
                }
            }
            Item_FreeAndClear(&w->child);
            w->launch = 0;
            self->sprite.animated = 0;
            SpriteSlot_Container_Free(self);
            return;
        }
        break;
    }
    Item_PlaceSprite(self);
    for (i = 0; i < 4; i++) {
        ItemObject_TickTimer((unsigned int *)(&w->timers[i]));
    }
}

