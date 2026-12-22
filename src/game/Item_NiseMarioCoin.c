#include "game/types/ItemObject.h"
#include "game/types/BobItemWork.h"
#include "game/types/c_region.h"
#include "game/types/Vec.h"

C_REGION_BEGIN
/* Item_NiseMarioCoin_FloatSine: state tick of a floating item that bobs up and down on a
 * sine wave, spins slowly, and leaves the tracking state on a kart hit, a
 * kart-held drop or when its hit-registry lifetime expires.
 * Compiled as C++: the hit call's last parameter is a bool, and the int
 * ternary argument is normalised (neg/or/srwi) at the call. */
C_REGION_END
#pragma cplusplus on

extern "C" {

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
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);

}

static inline float Bob(BobItemWork *w)
{
    float s = (float)sin(0.017453289f * (720.0f * w->phase));
    return 5.0f + 5.0f * s;
}

#pragma use_lmw_stmw on

static void Item_NiseMarioCoin_BobFade(ItemObject *self, BobItemWork *sub)
{
    float s;

    Item_DecayVelocityScalar(self, 0.8f);
    s = sin(0.017453289f * (7.2e+02f * sub->phase));
    self->position.y = self->position.y - (5.0f * s + 5.0f);
    sub->phase += 0.004166667f;
    if (1.0f <= sub->phase) {
        sub->phase = 0.0f;
    }
    s = sin(0.017453289f * (7.2e+02f * sub->phase));
    self->position.y = self->position.y + (5.0f * s + 5.0f);
    s = sin(0.017453289f * (3.6e+02f * sub->phase));
    self->rotation.y = 0.2f * s + self->rotation.y;
    if (self->rotation.y < 6.283184f) {
        self->rotation.y += 6.283184f;
    }
    if (6.283184f <= self->rotation.y) {
        self->rotation.y -= 6.283184f;
    }
    self->sprite.alpha = self->sprite.alpha - 0.1f;
    if (self->sprite.alpha < 0.0f) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}

static void Item_NiseMarioCoin_OrbitBack(ItemObject *self, BobItemWork *sub)
{
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
        sub->timers[0] = 30;
        self->step++;
    case 1:
        break;
    }
    Item_DecayVelocityScalar(self, 0.8f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}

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
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern double sin(double);
extern void Mtx_TransposeToMtx44(float *dst, void *src);
extern void Matrix4_Identity(float *m);
extern void Matrix4_PreMultiplyRotY(float a, float *m, float *src);
extern void Matrix4_Multiply(float *a, float *b, float *dst);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float *src);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, int a);

void Item_NiseMarioCoin_Held(ItemObject *self, BobItemWork *sub)
{
    float m1[16];
    float m0[16];

    switch (self->subStep) {
    case 0:
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.animated = 1;
        self->sprite.alpha = 0.0f;
        sub->phase = 0.0f;
        self->subStep++;
    case 1:
        GabyouItem_BuildLocalTransformFromHandJoint(7.0f, 2.6179933547973633f, 0.30000001192092896f, self, 1);
        sub->phase += 0.004166666883975267f;
        if (1.0f <= sub->phase) {
            sub->phase = 0.0f;
        }
        self->rotation.y = 0.20000000298023224f * (float)sin(0.017453288659453392f * (360.0f * sub->phase)) + self->rotation.y;
        if (self->rotation.y < 6.283184051513672f) {
            self->rotation.y += 6.283184051513672f;
        }
        if (6.283184051513672f <= self->rotation.y) {
            self->rotation.y -= 6.283184051513672f;
        }
        Mtx_TransposeToMtx44(m1, self->sprite.matrix);
        Matrix4_Identity(m0);
        Matrix4_PreMultiplyRotY(self->rotation.y, m0, m0);
        Matrix4_Multiply(m1, m0, m1);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m1);
        if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        switch (sub->launch) {
        case 1:
            self->sprite.animated = 1;
            sub->launch = 0;
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
            Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
            self->step++;
            self->subStep = 0;
            break;
        case 2:
            sub->launch = 0;
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        }
        break;
    }
}

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void Item_NiseMarioCoin_Held(ItemObject *self, BobItemWork *sub);
extern void Item_NiseMarioCoin_FloatSine(ItemObject *self, BobItemWork *sub);
extern unsigned char *ItemObject_SpawnWithAlias(int id, int alias);
extern void Vec3_Copy(void *dst, void *src);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_NiseMarioCoin(ItemObject *self)
{
    BobItemWork *sub = (BobItemWork *)self->work;
    Vec pos;
    Vec rot;
    unsigned char *o;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x82);
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            Item_NiseMarioCoin_Held(self, sub);
            break;
        case 1:
            Item_NiseMarioCoin_FloatSine(self, sub);
            break;
        }
        break;
    case 2:
        switch (self->mode) {
        case 0:
            o = ItemObject_SpawnWithAlias(0x63, 0xFF);
            if (o) {
                Vec3_Copy(o + 0xA0, &self->position);
                *(int *)(o + 0x180) = (int)sub->owner;
                *(int *)(o + 0x184) = (int)sub->driver;
            }
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 4:
            o = ItemObject_SpawnWithAlias(0x63, 0xFF);
            if (o) {
                Vec3_Copy(o + 0xA0, &self->position);
                *(int *)(o + 0x180) = (int)sub->owner;
                *(int *)(o + 0x184) = (int)sub->driver;
            }
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 6:
            Item_NiseMarioCoin_OrbitBack(self, sub);
            break;
        case 5:
            Item_NiseMarioCoin_BobFade(self, sub);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}

