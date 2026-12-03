#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx_TransposeToMtx44(float *dst, void *src);
extern void Mtx44_Inverse_GaussJordan(float *dst, float *src);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(void *out, float *m, Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(void *, float *, Vec *);
static inline void Mtx44_TransformVec3_ByValue(void *out, float *m, Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern float Vec3_HorizontalMagnitude(void *v);
extern void Vec3_ScaleXZ(void *dst, void *src, float s);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern const float lbl_806D68C4;
extern const float lbl_806D68C8;
extern const float lbl_806D68C0;
extern const float lbl_806D68CC;
extern const float lbl_806D68D0;

void Item_HanakusoBakudan_StickAndFade(ItemObject *self, ItemWorkCommon *sub)
{
    float m1[16];
    float inv[16];
    float m[16];
    Vec pos;

    switch (self->step) {
    case 0:
        sub->timers[0] = 10;
        if (sub->target) {
            Vec3_Subtract_DestFirst(&self->position, &self->position, &self->velocity);
            Mtx_TransposeToMtx44(m1, KartDriver_GetKartRootMtx(sub->target));
            Mtx44_Inverse_GaussJordan(inv, m1);
            Mtx44_TransformVec3(&sub->anchor, inv, self->position);
            Vec3_ScaleXZ(&sub->anchor, &sub->anchor, lbl_806D68C8 * (lbl_806D68C4 / Vec3_HorizontalMagnitude(&sub->anchor)));
            GetSpawnPosition(&self->velocity, lbl_806D68C0, lbl_806D68C0, lbl_806D68C0);
        }
        self->step++;
    case 1:
        break;
    }
    if (sub->timers[0] == 0) {
        self->sprite.alpha = self->sprite.alpha - lbl_806D68CC;
        if (self->sprite.alpha < lbl_806D68C0) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    if (sub->target == 0) {
        if (self->mode == 4 || self->mode == 9) {
            self->velocity.y += lbl_806D68D0;
        }
    } else {
        if (FinalLapCoinJump_CheckActiveForObject(sub->target)) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(sub->target));
        Mtx44_TransformVec3(&self->position, m, sub->anchor);
    }
    Item_DecayVelocityScalar(self, lbl_806D68C4);
}

extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(void *out, void *mtx);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int enable);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern int ItemCollision_Check(ItemObject *self);
extern int ItemAlias_HitRemapLookup(int itemId);
extern void RaceVoice_OnItemHitKart(void *driver, void *target, int remap, int flag);
extern void RaceVoice_OnItemBlocked(void *driver, void *target);
extern void RaceVoice_OnItemResult4(void *driver, void *target);
extern void RaceVoice_OnItemResult3(void *driver, void *target);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
extern void Item_ComputeYawRelativeApproach(float *vel, void *target, float *pos, float *outVel);
extern int Item_CheckWallCollision(ItemObject *self, float *out, int flag);
extern int Item_AdvanceFallingDrop(ItemObject *self, float f, int *out, int a);

void Item_HanakusoBakudan_Dropped(ItemObject *self, ItemWorkCommon *sub)
{
    Vec localPos;
    Vec localVel;
    int landed;
    int collision;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            self->sprite.animated = 0;
            self->subStep++;
        case 1:
            switch (sub->launch) {
            case 1:
                sub->launch = 0;
                Mtx44_GetTranslation_RowMajor(&self->position, KartDriver_GetJointByIdx(sub->driver, 12));
                Item_InitLaunchFromKart(1e+01f, 0.0f, self, &sub->anchor);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                sub->launch = 0;
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, 12));
                break;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->hitState = 1;
            self->sprite.castShadow = 1;
            self->sprite.animated = 1;
            self->sprite.alpha = 1.0f;
            self->scale = 1.0f;
            sub->timers[0] = 0;
            self->subStep++;
        case 1:
            break;
        }
        self->velocity.y += -0.05f;
        collision = ItemCollision_Check(self);
        switch (collision) {
        case 1:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                        (short)ItemAlias_HitRemapLookup(self->kind), 0);
        case 2:
            if (collision == 2) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
        case 4:
            if (collision == 4) {
                RaceVoice_OnItemResult4(sub->driver, ItemTracker_GetTargetKart(self));
            }
            if (collision == 1) {
                ItemHit_Dispatch(self, 0, 0, 0);
            }
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if (collision != 4) {
                self->state = 2;
                self->step = 0;
                self->mode = 0;
                return;
            }
            self->state = 2;
            self->step = 0;
            self->mode = 3;
            return;
        case 3:
            RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
            localVel = self->velocity;
            localPos = self->position;
            Item_ComputeYawRelativeApproach(&self->velocity.x, ItemTracker_GetTargetKart(self),
                                            (float *)&localPos, (float *)&localVel);
            ItemTracker_SetTrackPhase(self, 0);
            sub->timers[0] = 5;
            break;
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (sub->timers[0] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((int)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if ((int)self->hitSource == 1) {
                GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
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
        if (Item_CheckWallCollision(self, 0, 0) != 0) {
            GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 7;
            return;
        }
        if (Item_AdvanceFallingDrop(self, 0.0f, &landed, 0)) {
            if (landed) {
                GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
                ItemTracker_ReleaseLock(self);
                self->hitState = 0;
                self->state = 2;
                self->step = 0;
                self->mode = 8;
            }
        } else {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 9;
        }
        break;
    }
}

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void Item_HanakusoBakudan_Dropped(ItemObject *self, ItemWorkCommon *sub);
extern void Item_HanakusoBakudan_StickAndFade(ItemObject *self, ItemWorkCommon *sub);
extern int Item_AdvanceTetherToJoint13(float b, float c, float d, ItemObject *self, void *a);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_HanakusoBakudan(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x70);
        self->hitPriority = 2;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        Item_HanakusoBakudan_Dropped(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item_HanakusoBakudan_StickAndFade(self, sub);
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, lbl_806D68C0, lbl_806D68C0, lbl_806D68C0);
                self->sprite.castShadow = 0;
                sub->u14.tether = lbl_806D68C0;
                sub->u18.tetherScale = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, lbl_806D68C0, lbl_806D68C0, self, &sub->u14.tether)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            Item_HanakusoBakudan_StickAndFade(self, sub);
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, lbl_806D68C0, lbl_806D68C0, lbl_806D68C0);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
                sub->timers[0] = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, lbl_806D68C4);
            if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], lbl_806D68C0, lbl_806D68C0)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            Item_HanakusoBakudan_StickAndFade(self, sub);
            break;
        case 8:
            Item_HanakusoBakudan_StickAndFade(self, sub);
            break;
        case 9:
            Item_HanakusoBakudan_StickAndFade(self, sub);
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

