#include "game/types/ItemObject.h"
#include "game/types/BobItemWork.h"
#include "game/types/c_region.h"
C_REGION_BEGIN
/* Item_NiseMarioCoin_FloatSine: state tick of a floating item that bobs up and down on a
 * sine wave, spins slowly, and leaves the tracking state on a kart hit, a
 * kart-held drop or when its hit-registry lifetime expires.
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

}


static inline float Bob(BobItemWork *w)
{
    float s = (float)sin(0.017453289f * (720.0f * w->phase));
    return 5.0f + 5.0f * s;
}

#pragma use_lmw_stmw on

extern "C" void Item_NiseMarioCoin_FloatSine(ItemObject *self, BobItemWork *w)
{
    float groundY;
    Vec normal;
    Vec pos;
    int hit;

    switch (self->subStep) {
    case 0:
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->hitState = 1;
        self->sprite.castShadow = 1;
        w->timers[0] = 900;
        w->timers[1] = 0;
        w->timers[2] = 10;
        w->phase = 0.0f;
        self->subStep++;
        ItemHitRegistry_AddEntry(self);
    case 1:
        if (w->timers[2] == 0) {
            self->velocity.x = 0.0f;
            self->velocity.z = 0.0f;
            self->subStep++;
        }
        break;
    case 2:
        break;
    }
    self->velocity.y = -1.0f;
    Item_DecayVelocityScalar(self, 0.8f);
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
        self->position.x = pos.x;
        self->position.z = pos.z;
    }
    Item_AdvanceFallingDrop(self, 0.0f, 0, &groundY);
    self->position.y -= Bob(w);
    if (self->position.y + self->velocity.y < 8.0f + groundY) {
        self->position.y = 8.0f + groundY;
        self->velocity.y = 0.0f;
    }
    w->phase += 0.004166667f;
    if (1.0f <= w->phase) {
        w->phase = 0.0f;
    }
    self->position.y += Bob(w);
    self->rotation.y += 0.2f * (float)sin(0.017453289f * (360.0f * w->phase));
    if (self->rotation.y < 6.283184f) {
        self->rotation.y += 6.283184f;
    }
    if (6.283184f <= self->rotation.y) {
        self->rotation.y -= 6.283184f;
    }
    if (ItemHitRegistry_RemoveEntry(self, w->timers[0], 0)) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
    }
}

