#include "game/types/ItemObject.h"
#include "game/types/BounceItemWork.h"
#include "game/types/Vec.h"

extern double sin(double);
extern float BuildOrientationFromYaw(float yaw);
extern int ItemCollision_Check(ItemObject *self);
#ifdef __MWERKS__
extern char ItemObject_GetGroundTypeAt(Vec pos, float *y, void *n);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern char ItemObject_GetGroundTypeAt(Vec *, float *, void *);
static inline char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *y, void *n) { return ItemObject_GetGroundTypeAt(&pos, y, n); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
#ifdef __MWERKS__
extern void Item_BounceOffWall(ItemObject *self, Vec n, int se, int flag, float k1, float k2);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BounceOffWall(ItemObject *, Vec *, int, int, float, float);
static inline void Item_BounceOffWall_ByValue(ItemObject *self, Vec n, int se, int flag, float k1, float k2) { Item_BounceOffWall(self, &n, se, flag, k1, k2); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#endif
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
#ifdef __MWERKS__
extern void Item_ComputeYawRelativeApproach(void *vel, void *target, Vec pos, Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_ComputeYawRelativeApproach(void *, void *, Vec *, Vec *);
static inline void Item_ComputeYawRelativeApproach_ByValue(void *vel, void *target, Vec pos, Vec v) { Item_ComputeYawRelativeApproach(vel, target, &pos, &v); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
#endif
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern float Vec3_ToYaw(void *v);


#pragma exceptions on
void fn_80116640(ItemObject *self, BounceItemWork *w)
{
    Vec n;
    float y;
    int hit;

    switch (self->subStep) {
    case 0:
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->sprite.castShadow = 1;
        w->timers[1] = 0;
        w->u14.groundY = 0.0f;
        self->subStep++;
    case 1:
        break;
    }
    Item_DecayVelocityScalar(self, 2.0f);
    self->velocity.y += -0.1f;
    {
        float s = sin(w->u14.groundY);
        self->scale = self->scale / (0.2f * s + 1.0f);
    }
    w->u14.groundY = BuildOrientationFromYaw(0.34906578f + w->u14.groundY);
    {
        float s = sin(w->u14.groundY);
        self->scale = self->scale * (0.1f * s + 1.0f);
    }

    hit = ItemCollision_Check(self);
    switch (hit) {
    case 0:
        break;
    case 1:
    case 2:
        w->target = ItemTracker_GetTargetKart(self);
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        if (hit == 1) {
            w->directHit = 1;
        } else {
            w->directHit = 0;
        }
        self->state = 2;
        self->step = 0;
        self->mode = 0;
        return;
    case 3:
        w->approach = 0;
        Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                        self->position, self->velocity);
        self->rotation.y = Vec3_ToYaw(&self->velocity);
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
    if (Item_CheckWallCollision(self, &n, 0)) {
        Item_BounceOffWall(self, n, 0xCB, 2, 0.05f, 2.0f);
        self->rotation.y = Vec3_ToYaw(&self->velocity);
    }
    if (ItemObject_GetGroundTypeAt(self->position, &y, 0)) {
        if (self->position.y < y) {
            self->position.y = y;
            self->velocity.y = 1.5f;
            ItemTracker_ReleaseLock(self);
            self->state = 2;
            self->step = 0;
            self->mode = 8;
        }
    } else {
        ItemTracker_ReleaseLock(self);
        self->state = 2;
        self->step = 0;
        self->mode = 9;
    }
}
#pragma exceptions reset
