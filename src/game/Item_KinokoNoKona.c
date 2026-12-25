#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemOrbitInline.h"
#include "game/Item.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/ItemTracker.h"
#include "game/ItemObjectManager.h"
#include "game/MathLib.h"

struct SpriteSlot;
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(struct SpriteSlot *slot, signed char enabled);
extern void SpriteSlot_SetScale(struct SpriteSlot *slot, float s);
extern void SpriteSlot_SetAnimFrameAndApplyScale(struct SpriteSlot *slot, int anim, float frame);
#include "game/ItemAlias.h"
#include "game/byvalue/Item_ComputeYawRelativeApproach.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"


static void Item_KinokoNoKona_OrbitBack(ItemObject *self, ItemWorkCommon *w)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(self, &w->anchor, &w->timers[0], 30);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_DecayVelocityScalar(self, 2.0f);
    if (Item_OrbitAnchorKart(self, &w->anchor, w->timers[0], 0.26179934f, 0.26179934f)) {
        Item_Finish(self);
    }
}

static void Item_KinokoNoKona_TetherToKart(ItemObject *self, ItemWorkCommon *w)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginReturnToOwner(self, &w->u14.tether, &w->u18.tetherScale);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(w->u18.tetherScale, 0.087266445f, 0.087266445f, self, &w->u14.tether)) {
        Item_Finish(self);
    }
}

static void Item80100828_SpawnAndFade(ItemObject *self, ItemWorkCommon *w)
{
    ItemObject *p;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        p = ItemObject_SpawnWithAlias(0x66, 0xFF);
        if (p != 0) {
            *(unsigned char *)&p->common.aliased = w->aliased; /* stored as a plain byte: the target reloads after it */
            p->common.aliasKind = w->aliasKind;
            Vec3_Copy(&p->position, &self->position);
            Vec3_Copy(&p->velocity, &self->velocity);
            p->common.owner = w->owner;
            p->common.driver = w->driver;
        }
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Vec3_Scale(0.5f, &self->velocity, &self->velocity);
    Item_FadeOut(self, 0.1f);
}

static void Item_KinokoNoKona_Fall(ItemObject *self, ItemWorkCommon *w)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        w->timers[0] = 10;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    self->velocity.y += -0.1f;
    self->rotation.x = BuildOrientationFromYaw(0.087266445f + self->rotation.x);
    Item_DecayVelocityScalar(self, 2.0f);
    if (w->timers[0] == 0) {
        Item_FadeOut(self, 0.05f);
    }
}

void Item_KinokoNoKona_HeldThrown(ItemObject *self, ItemWorkCommon *sub)
{
    int landed;
    int hit;
    ItemObject *g;

    switch (self->step) {
    case 0:
        Item_NextStep(self);
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            sub->child = ItemObject_AllocGabyou();
            SpriteSlot_SetScale(&self->sprite, 0.0f);
            Item_BeginFadeIn(self);
            self->subStep++;
        case 1:
            Item_RenderFlyingFromKart(self, sub->child, 1, -0.8f, 2.356194f, 1.2f);
            g = (ItemObject *)sub->child;
            if (g != 0) {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, (unsigned char)self->sprite.anim, g->sprite.frame);
            }
            Item_HideDuringCoinJump(self, sub->driver);
            switch (sub->launch) {
            case 1:
                self->sprite.animated = 1;
                sub->launch = 0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                Item_FreeAndClear(&sub->child);
                Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                Item_NextStep(self);
                break;
            case 2:
                sub->launch = 0;
                Item_FreeAndClear(&sub->child);
                Item_Finish(self);
                break;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(self);
            sub->timers[0] = 10;
            sub->timers[1] = 0;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        self->velocity.y += -0.1f;
        Item_HomingScanAndSteer(self, &self->rotation.y, 1);
        self->rotation.x = BuildOrientationFromYaw(0.087266445f + self->rotation.x);
        Item_DecayVelocityScalar(self, 2.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                        ItemAlias_HitRemapLookup(self->kind), 0);
        case ITEMCOLL_BLOCKED:
            if (hit == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
            if (hit == ITEMCOLL_HIT) {
                ItemHit_Dispatch(self, 0, &self->position, 0);
            }
            Item_HitOffAndReact(self, ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
            sub->homing = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position, self->velocity);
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
        if ((signed char)self->hitState == ITEMHIT_HIT) {
            Item_HitOff(self);
            if ((signed char)self->hitSource == ITEMHIT_SRC_ITEM) {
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
        if (Item_AdvanceFallingDrop(self, 0.0f, &landed, 0)) {
            if (landed) {
                Item_HitOffAndStop(self);
                Item_React(self, ITEM_REACT_LANDED);
                return;
            }
        } else {
            Item_HitOffAndReact(self, ITEM_REACT_FELL);
            return;
        }
        if (sub->timers[0] == 0) {
            Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
        }
        break;
    }
}

extern void SpriteSlot_InitNonLoop(struct SpriteSlot *self, unsigned char modelIndex);
extern void Item_KinokoNoKona_HeldThrown(ItemObject *self, ItemWorkCommon *w);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(struct SpriteSlot *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(struct SpriteSlot *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif

void Item_Tick_KinokoNoKona(ItemObject *self)
{
    int i;
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, 0x57);
        Item_StartSpriteAnim(self, 8);
        Item_StartActiveWithPriority(self, 2);
    case ITEM_STATE_ACTIVE:
        Item_KinokoNoKona_HeldThrown(self, w);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item80100828_SpawnAndFade(self, w);
            break;
        case ITEM_REACT_TETHER:
            Item_KinokoNoKona_TetherToKart(self, w);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item80100828_SpawnAndFade(self, w);
            break;
        case ITEM_REACT_PUSHED:
            Item_KinokoNoKona_OrbitBack(self, w);
            break;
        case ITEM_REACT_WALL:
            Item80100828_SpawnAndFade(self, w);
            break;
        case ITEM_REACT_LANDED:
            Item80100828_SpawnAndFade(self, w);
            break;
        case ITEM_REACT_FELL:
            Item_KinokoNoKona_Fall(self, w);
            break;
        case ITEM_REACT_TIMEOUT:
            Item80100828_SpawnAndFade(self, w);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    for (i = 0; i < 4; i++) {
        ItemObject_TickTimer(&w->timers[i]);
    }
}

