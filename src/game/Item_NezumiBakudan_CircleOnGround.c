#include "game/types/ItemObject.h"
#include "game/types/OrbitItemWork.h"
#include "game/types/c_region.h"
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

extern "C" {

#include "game/types/Vec.h"

extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void ItemHitRegistry_AddEntry(ItemObject *self);
extern unsigned char ItemHitRegistry_RemoveEntry(ItemObject *self, unsigned int id, int flag);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void Effect_TwoChild_Res8F_Update(unsigned char *self);
extern float BuildOrientationFromYaw(float yaw);
extern float Vec3_HorizontalDistance(void *a, void *b);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(int id);
extern void RaceVoice_OnItemHitKart(void *kart, void *target, int alias, bool flag);
extern void RaceVoice_OnItemBlocked(void *kart, void *target);
extern void RaceVoice_OnItemResult3(void *kart, void *target);
extern void ItemHit_Dispatch(void *self, int kind, void *pos, void *kart);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_CheckWallCollision(ItemObject *self, Vec *normal, Vec *pos);
extern int Item_AdvanceFallingDrop(ItemObject *self, float f, int *landed, float *groundY);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern double sin(double);
extern double cos(double);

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

#pragma use_lmw_stmw on

extern "C" void Item_NezumiBakudan_CircleOnGround(ItemObject *self, OrbitItemWork *w)
{
    int landed;
    Vec normal;
    Vec pos;
    float dist;
    int hit;

    switch (self->subStep) {
    case 0:
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->hitState = 1;
        self->sprite.castShadow = 1;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
        w->fx = DrawEffect_SpawnDirect(Effect_TwoChild_Res8F_Update);
        w->timers[0] = 900;
        w->timers[1] = 0;
        w->timers[2] = 10;
        self->subStep++;
        ItemHitRegistry_AddEntry(self);
    case 1:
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
    case 1:
        RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind),
                    self->subStep == 2 ? 1 : 0);
    case 2:
        if (hit == 2) {
            RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
        }
        if (hit == 1) {
            ItemHit_Dispatch(self, 0, &self->position, 0);
        }
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->state = 2;
        self->step = 0;
        self->mode = 0;
        return;
    case 3:
        RaceVoice_OnItemResult3(w->driver, ItemTracker_GetTargetKart(self));
        w->yaw = BuildOrientationFromYaw(3.141592f + w->yaw);
        ItemTracker_SetTrackPhase(self, 0);
        w->timers[1] = 5;
        break;
    case 5:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    if (w->timers[1] == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if ((signed char)self->hitState == 2) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        if ((signed char)self->hitSource == 1) {
            self->state = 2;
            self->step = 0;
            self->mode = 4;
            return;
        }
        self->state = 2;
        self->step = 0;
        self->mode = 6;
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
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        if (w->fx != 0) {
            w->fx[0xC9] = 1;
        }
        w->fx = 0;
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
    }
}

