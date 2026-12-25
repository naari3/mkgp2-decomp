#include "game/types/ItemObject.h"
#include "game/ItemPlaceSprite.h"
#include "game/ItemMotionInline.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemOrbitInline.h"
#include "game/types/DrawEffect.h"
#include "game/Item.h"
#include "game/ItemTimer.h"
#include "game/types/OrbitItemWork.h"
#include "game/types/c_region.h"
#include "game/types/Vec.h"
#include "game/SpriteSlot.h"

C_REGION_BEGIN
/* Item_NezumiBakudan_CircleOnGround: state tick of an item that circles a fixed anchor point on
 * the ground: it orbits with a wobbling yaw, is pulled back onto a 100-unit
 * radius around the anchor, and leaves the tracking state on a kart hit, a
 * kart-held drop or when its hit-registry lifetime expires. A two-child
 * effect follows it and is released together with it.
 * Compiled as C++: the hit call's last parameter is a bool, and the int
 * ternary argument is normalised (neg/or/srwi) at the call. */
C_REGION_END
#pragma cplusplus on
#include "game/voice/RaceVoice.h"
#include "game/ItemTracker.h"
#include "game/ItemObjectManager.h"
#include "game/MathLib.h"

extern "C" {

#include "game/ItemHitRegistry.h"
#include "game/DrawEffectSpawn.h"
extern void Effect_TwoChild_Res8F_Update(struct DrawEffect *); /* with DrawEffectItemFx.h in place of this copy the unit does not build the same */
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/types/math_fns.h"

}

static void Item_NezumiBakudan_OrbitBack(ItemObject *self, OrbitItemWork *sub)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(self, &sub->anchor, &sub->timers[0], 30);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_DecayVelocityScalar(self, 3.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
        Item_Finish(self);
    }
}

static inline void PullToRadius(Vec *p, Vec *c, float d, float r)
{
    float dx = p->x - c->x;
    float dz = p->z - c->z;
    dx = r * (dx / d);
    dz = r * (dz / d);
    p->x = c->x + dx;
    p->z = c->z + dz;
}

extern "C" void Item_NezumiBakudan_CircleOnGround(ItemObject *self, OrbitItemWork *w)
{
    int landed;
    Vec normal;
    Vec pos;
    float dist;
    int hit;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        Item_HitOnWithShadow(self);
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
        w->fx = DrawEffect_SpawnDirect(Effect_TwoChild_Res8F_Update);
        w->timers[0] = 900;
        w->timers[1] = 0;
        w->timers[2] = 10;
        self->subStep++;
        ItemHitRegistry_AddEntry(self);
    case ITEM_STEP_RUN:
        if (w->timers[2] == 0) {
            w->yaw = 0.0f;
            w->wobble = 0.0f;
            w->anchor.x = self->position.x;
            w->anchor.z = self->position.z;
            self->subStep++;
        }
        break;
    case 2:
        w->yaw = BuildOrientationFromYaw(0.10471973f + w->yaw);
        w->wobble = BuildOrientationFromYaw(0.052359864f + w->wobble);
        self->rotation.y = 0.34906578f * (float)sin(w->wobble) + w->yaw;
        self->velocity.x = 3.0f * (float)sin(self->rotation.y);
        self->velocity.z = 3.0f * (float)cos(self->rotation.y);
        dist = Vec3_HorizontalDistance(&self->position, &w->anchor);
        if (100.0f < dist) {
            PullToRadius(&self->position, &w->anchor, dist, 100.0f);
            w->yaw = BuildOrientationFromYaw(1.570796f + w->yaw);
        }
        break;
    }
    self->velocity.y += -0.1f;
    Item_DecayVelocityScalar(self, 3.0f);
    hit = ItemCollision_Check(self);
    switch (hit) {
    case ITEMCOLL_HIT:
        RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind),
                    self->subStep == 2 ? 1 : 0);
    case ITEMCOLL_BLOCKED:
        if (hit == ITEMCOLL_BLOCKED) {
            RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
        }
        if (hit == ITEMCOLL_HIT) {
            ItemHit_Dispatch(self, 0, &self->position, 0);
        }
        Item_HitOffAndStop(self);
        Item_React(self, ITEM_REACT_HIT_KART);
        return;
    case ITEMCOLL_DEFLECTED:
        RaceVoice_OnItemDeflected(w->driver, ItemTracker_GetTargetKart(self));
        w->yaw = BuildOrientationFromYaw(3.141592f + w->yaw);
        ItemTracker_SetTrackPhase(self, 0);
        w->timers[1] = 5;
        break;
    case ITEMCOLL_NO_HIT:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    if (w->timers[1] == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if ((signed char)self->hitState == ITEMHIT_HIT) {
        Item_HitOffAndStop(self);
        if ((signed char)self->hitSource == ITEMHIT_SRC_ITEM) {
            Item_React(self, ITEM_REACT_ITEM_HIT);
            return;
        }
        Item_React(self, ITEM_REACT_PUSHED);
        return;
    }
    if (Item_CheckWallCollision(self, &normal, &pos)) {
        w->yaw = BuildOrientationFromYaw(0.17453289f + w->yaw);
        self->position.x = pos.x;
        self->position.z = pos.z;
    }
    if (Item_AdvanceFallingDrop(self, 0.0f, &landed, 0) && landed != 0) {
        self->velocity.y = 0.0f;
    }
    if (ItemHitRegistry_RemoveEntry(self, w->timers[0], 0)) {
        Item_HitOffAndStop(self);
        if (w->fx != 0) {
            w->fx->finished = 1;
        }
        w->fx = 0;
        Item_Dispose(self);
    }
}
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

extern void Item_NezumiBakudan_CircleOnGround(ItemObject *self, OrbitItemWork *w);
#ifdef __MWERKS__
extern void VfxEffect_UpdateTwoChildSpinAndSound_Helper(DrawEffect *self, Vec pos, float scale, float alpha); /* the MWCC callers' by-value view; the definition takes the address (docs/notes/port_abi.md) */
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void VfxEffect_UpdateTwoChildSpinAndSound_Helper(DrawEffect *, Vec *, float, float);
static inline void VfxEffect_UpdateTwoChildSpinAndSound_Helper_ByValue(DrawEffect *self, Vec pos, float scale, float alpha) { VfxEffect_UpdateTwoChildSpinAndSound_Helper(self, &pos, scale, alpha); }
#define VfxEffect_UpdateTwoChildSpinAndSound_Helper VfxEffect_UpdateTwoChildSpinAndSound_Helper_ByValue
#endif
extern void Effect_Burst_Res8F_Update(struct DrawEffect *); /* with DrawEffectItemFx.h in place of this copy the unit does not build the same */

void Item_Tick_NezumiBakudan(ItemObject *self)
{
    OrbitItemWork *sub = (OrbitItemWork *)self->work;
    ItemObject *o;
    DrawEffect *fx;
    Vec wp;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        sub->active = 1;
        SpriteSlot_InitNonLoop(&self->sprite, 0x8F);
        self->sprite.flags = 4;
        Item_StartActiveWithPriority(self, 3);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            switch (self->subStep) {
            case ITEM_STEP_SETUP:
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
                Item_BeginFadeIn(self);
                self->subStep++;
            case ITEM_STEP_RUN:
                GabyouItem_BuildLocalTransformFromHandJoint(0.5f, 2.0943947f, 1.0f, self, 1);
                Item_HideDuringCoinJump(self, sub->driver);
                switch (sub->launch) {
                case 1:
                    Item_Throw(self, &sub->launch, 1.0f, 0.0f, 0);
                    break;
                case 2:
                    Item_Discard(self, &sub->launch);
                    break;
                }
                break;
            }
            break;
        case ITEM_STEP_RUN:
            Item_NezumiBakudan_CircleOnGround(self, sub);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            o = ItemObject_SpawnWithAlias(0x64, 0xFF);
            if (o) {
                Vec3_Copy(&o->position, &self->position);
                o->common.owner = sub->owner;
                o->common.driver = sub->driver;
            }
            Item_Finish(self);
            break;
        case ITEM_REACT_ITEM_HIT:
            o = ItemObject_SpawnWithAlias(0x64, 0xFF);
            if (o) {
                Vec3_Copy(&o->position, &self->position);
                o->common.owner = sub->owner;
                o->common.driver = sub->driver;
            }
            Item_Finish(self);
            break;
        case ITEM_REACT_PUSHED:
            Item_NezumiBakudan_OrbitBack(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            o = ItemObject_SpawnWithAlias(0x64, 0xFF);
            if (o) {
                Vec3_Copy(&o->position, &self->position);
                o->common.owner = sub->owner;
                o->common.driver = sub->driver;
            }
            Item_Finish(self);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        if (sub->fx) {
            sub->fx->finished = 1;
        }
        sub->fx = 0;
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    Item_PlaceSpriteVia(self, &pos, &rot);
    SpriteSlot_TickAnim(&self->sprite);
    if (sub->fx) {
        JointByName_GetWorldPosition(&wp, &self->sprite, "item_spark_joint");
        VfxEffect_UpdateTwoChildSpinAndSound_Helper(sub->fx, wp, self->scale, self->sprite.alpha);
        fx = DrawEffect_SpawnDirect(Effect_Burst_Res8F_Update);
        Vec3_Copy(&fx->pos, &wp);
        Effect_Burst_Res8F_Update(fx);
    }
    ItemObject_TickTimers(sub->timers);
}
