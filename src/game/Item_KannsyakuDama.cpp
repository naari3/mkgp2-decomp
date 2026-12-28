/* 0x80108484..0x801092B0: the firecracker item (ITEM_KANNSYAKU_DAMA,
 * it_c_11_kansyakudama.dat). */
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
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/MathLib.h"

#include "game/ItemObjectManager.h"
#include "game/ItemHitRegistry.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/DrawEffectSpawn.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemSpriteInline.h"
#include "game/DrawEffectItemFx.h"
#include "game/ItemTicks.h"
struct KartDriver;

/* The kannsyaku dama (ITEM_KANNSYAKU_DAMA, it_c_11_kansyakudama.dat):
 * firecracker balls. The held item (Item_Tick_KannsyakuDama) shows over the
 * kart's item-set effect; used (launch 1), it splits into five pieces
 * (Item_KannsyakuDama_PieceTick, variant 0..4), each thrown from the kart's
 * joint 12 with its own bend (g_kannsyakuDamaPieceBends), falling and
 * steering by Item_HomingScanAndSteer. A piece that hits a kart or an item
 * bursts (Effect_Kansyakudama_Update); a kart that holds it off sends it
 * back; pushed, it circles the pusher; a fall or the hit registry dropping
 * it make it fall and fade. */
ItemBendParam g_kannsyakuDamaPieceBends[7] = {
    { -0.12217302f, 0.20943946f, 0.0f },
    { -0.14835295f, 0.13962631f, 0.0f },
    { -0.17453289f, 0.069813155f, 0.0f },
    { -0.069813155f, 0.0f, 0.0f },
    { -0.017453289f, -0.069813155f, 0.0f },
    { -0.09599309f, -0.13962631f, 0.0f },
    { -0.043633223f, -0.20943946f, 0.0f }
};

/* The unit's initialised small data (.sdata 0x806CF3E0..0x806CF3E8). */
unsigned char g_kannsyakuDamaModelIndex[] = { /* by variant: it_c_11_kansyaku_*.dat */
    0x63, /* aka, red */
    0x64, /* ki, yellow */
    0x65, /* ao, blue */
    0x66, /* orenge */
    0x67, /* midori, green */
    0x68, /* murasaki, purple */
    0
};

static void Item_KannsyakuDama_OrbitBack(ItemObject *self, ItemWorkCommon *sub);
static void Item_KannsyakuDama_TetherToKart(ItemObject *self, ItemWorkCommon *sub);
static void Item_KannsyakuDama_Fall(ItemObject *self, ItemWorkCommon *sub);
void Item_KannsyakuDama_PieceFlight(ItemObject *self, ItemWorkCommon *sub);
static void Item_KannsyakuDama_Burst(ItemObject *self, ItemWorkCommon *sub);
void Item_KannsyakuDama_PieceTick(ItemObject *self);

/* The firecracker bag in the hand: when used it throws five firecrackers
 * (Item_KannsyakuDama_PieceTick, variants 0..4) and is gone. */
void Item_Tick_KannsyakuDama(ItemObject *self) {
    ItemWorkCommon *w = &self->common;
    int i;
    ItemObject *o;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_C_11_KANSYAKUDAMA);
        self->sprite.SetMatrixSourceEnabled(1);
        self->sprite.SetJointVisibilityByName("kansaku_motion_80f_purple_joint", JOBJ_HIDDEN, 1);
        Item_BeginFadeIn(self);
        self->sprite.SetAnim(1, 0.0f);
        self->sprite.SetSpeed(0.0f);
        w->child = ItemObject_AllocItemSetEffect();
        if (w->child) {
            w->child->variant = 1;
        }
        Item_SetState(self, ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        Item_RenderFlyingFromKart(self, w->child, 1, -0.5f, 0.0f, 0.8f);
        if (w->child) {
            self->sprite.SetAnim(1, w->child->sprite.frame);
        }
        Item_HideInFirstPerson(self, w->driver);
        if (w->launch) {
            self->sprite.animated = 1;
            if (w->launch == 1) {
                for (i = 0; i < 5; i++) {
                    o = ItemObject_AllocFromPool(Item_KannsyakuDama_PieceTick);
                    if (o) {
                        o->variant = (signed char)i;
                        *(unsigned char *)&o->common.aliased =
                            w->aliased; /* stored as a plain byte: the target reloads after it */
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
            ItemObject_FreeToPool(self);
            return;
        }
        break;
    }
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    for (i = 0; i < 4; i++) {
        ItemObject_TickTimer(&w->timers[i]);
    }
}

/* One firecracker: flies and homes; a kart or item hit or a push make it
 * pop, a fall or a time-out make it fall and fade. */
void Item_KannsyakuDama_PieceTick(ItemObject *self) {
    ItemWorkCommon *sub = &self->common;
    DrawEffect *e;
    int cb;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->kind = ITEM_KANNSYAKU_DAMA;
        self->sprite.Init(g_kannsyakuDamaModelIndex[self->variant]);
        sub->active = 1;
        Item_StartActiveWithPriority(self, 2);
    case ITEM_STATE_ACTIVE:
        Item_KannsyakuDama_PieceFlight(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (cb = (signed char)self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_KannsyakuDama_Burst(self, sub);
            break;
        case ITEM_REACT_TETHER:
            Item_KannsyakuDama_TetherToKart(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_KannsyakuDama_Burst(self, sub);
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
        ItemObject_FreeToPool(self);
        return;
    }
    Item_Move(self);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    ItemObject_TickTimers(sub->timers);
}

/* Pops (Effect_Kansyakudama_Update, variant 1 on a kart) with sound 0x94
 * and is gone. */
static void Item_KannsyakuDama_Burst(ItemObject *self, ItemWorkCommon *sub) {
    DrawEffect *e;

    SoundMgr_PlaySE_Positional(0x94, self->position, 0);
    e = DrawEffect_SpawnDirect(Effect_Kansyakudama_Update);
    if (e) {
        Vec3_Copy(&e->pos, &self->position);
        e->work.driver = sub->target;
        if (self->mode == ITEM_REACT_HIT_KART) {
            e->variant = 1;
        }
    }
    Item_Finish(self);
}

/* Flies at its target near the ground, bouncing off walls, and turns into
 * the reaction its collision gives. */
void Item_KannsyakuDama_PieceFlight(ItemObject *self, ItemWorkCommon *sub) {
    Vec n;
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
            self->scale = 0.8f * sub->driver->GetItemSizeFactor();
            Mtx44_GetTranslation_RowMajor(&self->position, KartDriver_GetJointByIdx(sub->driver, 0xC));
            KartDriver_TransformWorldToLocalY0(&self->position, self->position, sub->driver);
            Item_BendVelocityByGroundProbe(&self->velocity, self->position, Vec3_ToYaw(&sub->dir), 5.0f,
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

        Item_EaseScale(self, 2.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), 0);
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
                Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                                self->position, self->velocity);
                ItemTracker_SetTrackPhase(self, 0);
                sub->timers[1] = 5;
                break;
            }
            if (hit == ITEMCOLL_HIT) {
                ItemHit_Dispatch(self, 0, 0, 0);
            }
            Item_HitOffKeepTarget(self, &sub->target);
            Item_ComputeBiasedTargetPos(&self->position, self->position, sub->target);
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
        if (self->subStep == 1) {
            if (Item_CheckWallCollision(self, &n, 0)) {
                Item_BounceOffWall(0.2f, 0.0f, self, n, 0, 0);
                self->rotation.y = Vec3_ToYaw(&self->velocity);
            }
            if (ItemObject_GetGroundTypeAt(self->position, &gy, &n)) {
                if (self->position.y < 1.5f * self->scale + gy) {
                    self->position.y = 1.5f * self->scale + gy;
                    pitch = Item_ProbeForwardGroundPitch(self->position, self->rotation.y, 1.0f,
                                                         1.5f * self->scale);
                    Vec3_Set(&n, 0.0f, 1.0f, 0.0f);
                    Vec2_RotateX(&n, &n, pitch);
                    Vec2_RotateY(&n, &n, self->rotation.y);
                    Vec3_OrthoProjectThenScaleByLen(&self->velocity, self->velocity, n);
                    Vec3_Scale(0.5f, &self->velocity, &self->velocity);
                    if (Vec3_Magnitude(&self->velocity) < 1.0f) {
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
            ItemObject_FreeToPool(self);
        }
    }
}

/* Off the course or out of time: falls (not on a time-out) and fades. */
static void Item_KannsyakuDama_Fall(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        if (self->mode != ITEM_REACT_TIMEOUT) {
            sub->timers[0] = 10;
        } else {
            sub->timers[0] = 0;
        }
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (sub->timers[0] == 0) {
        if (Item_FadeStep(self, 0.05f)) {
            Item_Finish(self);
            return;
        }
    }
    if (self->mode != ITEM_REACT_TIMEOUT) {
        self->velocity.y += -0.1f;
    }
    Item_EaseScale(self, 2.0f);
}

static void Item_KannsyakuDama_TetherToKart(ItemObject *self, ItemWorkCommon *sub) {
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

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_KannsyakuDama_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(self, &sub->anchor, &sub->timers[0], 30);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_EaseScale(self, 2.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.0f, 0.0f)) {
        Item_Finish(self);
    }
}
