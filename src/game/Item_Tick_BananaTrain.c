/* --- owned .data 0x804220C8..0x80422188 (tools/own_data.py) --- */
char g_bananaTrainJointNames[3][64] = { 105, 116, 101, 109, 95, 98, 97, 110, 97, 110, 97, 95, 121, 117, 114, 97, 51, 95, 106, 111, 105, 110, 116, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 105, 116, 101, 109, 95, 98, 97, 110, 97, 110, 97, 95, 121, 117, 114, 97, 50, 95, 106, 111, 105, 110, 116, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 105, 116, 101, 109, 95, 98, 97, 110, 97, 110, 97, 95, 121, 117, 114, 97, 49, 95, 106, 111, 105, 110, 116, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
#include "game/types/GabyouTripleWork.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemEffectBusPrivate.h"
extern float lbl_806D6C0C; /* 25.0f, shared .sdata2 pool constant */
typedef float Mtx44[4][4];

extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void GetSpawnPosition(Vec *out, float x, float y, float z);
extern short ItemAlias_HitRemapLookup(int id);
extern int ItemCollision_Check(ItemObject *self);
extern void ItemEffectBus_OrMask(ItemEffectBus *bus, unsigned long long mask);
extern void ItemHit_Dispatch(ItemObject *self, int kind, void *pos, void *kart);
extern ItemObject *ItemObject_AllocFromPool(void *update);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern KartDriver *ItemTracker_GetTargetKart(ItemObject *self);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern int Item_AdvanceFallingDrop(ItemObject *self, float k, int *landed, int flag);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern void *KartDriver_GetKartRootMtx(void *kart);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(Vec *out, Mtx44 m, Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec *, Mtx44, Vec *);
static inline void Mtx44_TransformVec3_ByValue(Vec *out, Mtx44 m, Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern void Mtx_TransposeToMtx44(Mtx44 out, void *src);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif
extern void Vec3_Add_DestFirst(void *out, void *a, void *b);
extern void Vec3_Copy(void *dst, void *src);
extern float Vec3_HorizontalYawTo(void *from, void *to);
extern float Vec3_Magnitude_Wrapper(Vec *v);
extern void Vec3_Scale(float s, void *out, void *v);
extern void Vec3_Subtract_DestFirst(Vec *out, void *a, void *b);
extern void RaceVoice_OnItemResult3(void *kart, void *target);
extern void RaceVoice_OnItemBlocked(void *kart, void *target);
extern void RaceVoice_OnItemHitKart(void *kart, void *target, int alias, int flag);
extern unsigned int CourseInteractMover_Update[];
extern unsigned int KartAttachedSpin_Update[];
extern void GabyouItem_BuildLocalTransformFromHandJoint(float a, float b, float c, ItemObject *self, int flag);
#ifdef __MWERKS__
extern void Item_BendVelocityByGroundProbe(void *vel, Vec pos, float yaw, float a, float b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BendVelocityByGroundProbe(void *, Vec *, float, float, float);
static inline void Item_BendVelocityByGroundProbe_ByValue(void *vel, Vec pos, float yaw, float a, float b) { Item_BendVelocityByGroundProbe(vel, &pos, yaw, a, b); }
#define Item_BendVelocityByGroundProbe Item_BendVelocityByGroundProbe_ByValue
#endif
extern void JointByName_GetLocalMatrix4x3(void *out, void *slot, char *name);
extern void Mtx44_GetTranslation_RowMajor(void *out, void *m);
extern float Mtx44_GetYawOfPosZ(Mtx44 m);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, void *names, int count, int visible);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
extern void SpriteSlot_TickAnim(void *slot);
extern float Vec3_ToYaw(void *v);
extern float Mtx44_GetZAxisScale(Mtx44 m);
extern unsigned int lbl_803324F0[];
extern ItemObject *ItemObject_SpawnWithAlias(int kind, int alias);
extern void SpriteSlot_Container_Free(void *self);
extern void SpriteSlot_InitNonLoop(void *slot, int id);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);

#define ITEM(sub, i) ((sub)->items[i])
#define WORK(o) ((ItemWorkCommon *)(o)->work)

#pragma use_lmw_stmw on

void Item_BananaTrain_Thrown(ItemObject *self, GabyouTripleWork *sub)
{
    int landed;
    Vec tgt;
    Vec diff;
    Vec save;
    Mtx44 m;
    float dist;
    int i;
    int j;
    int hit;
    ItemObject *n;

    switch (self->subStep) {
    case 0:
        for (i = 0; i < 3; i++) {
            if (ITEM(sub, i) != 0) {
                ItemTracker_AcquireLock(ITEM(sub, i));
                ItemTracker_SetTrackPhase(ITEM(sub, i), 1);
                ITEM(sub, i)->hitState = 1;
                ITEM(sub, i)->sprite.castShadow = 1;
                WORK(ITEM(sub, i))->timers[0] = 0;
            }
        }
        sub->timers[0] = 600;
        sub->timers[1] = 60;
        self->subStep++;
    case 1:
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }

    for (i = 0; i < 3; i++) {
        if (ITEM(sub, i) == 0) {
            continue;
        }
        ITEM(sub, i)->sprite.animated = self->sprite.animated;
        hit = ItemCollision_Check(ITEM(sub, i));
        switch (hit) {
        case 1:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                        ItemAlias_HitRemapLookup(self->kind), 0);
        case 2:
            if (hit == 2) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
            sub->hitKart = ItemTracker_GetTargetKart(ITEM(sub, i));
            ItemHit_Dispatch(ITEM(sub, i), 0, 0, 0);
            for (j = 0; j < 3; j++) {
                if (ITEM(sub, j) != 0) {
                    n = ItemObject_AllocFromPool(KartAttachedSpin_Update);
                    if (n != 0) {
                        Vec3_Copy(&n->position, &ITEM(sub, j)->position);
                        Vec3_Copy(&n->rotation, &ITEM(sub, j)->rotation);
                        n->scale = ITEM(sub, j)->scale;
                        WORK(n)->target = sub->hitKart;
                    }
                    ItemTracker_ReleaseLock(ITEM(sub, j));
                    ITEM(sub, j)->hitState = 0;
                    ITEM(sub, j)->sprite.animated = 0;
                }
            }
            ItemEffectBus_OrMask(sub->driver->itemBus, 0x0400000000000000ULL);
            self->state = 3;
            return;
        case 3:
            RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
            ItemTracker_SetTrackPhase(ITEM(sub, i), 0);
            WORK(ITEM(sub, i))->timers[0] = 5;
            break;
        case 5:
            ItemTracker_SetTrackPhase(ITEM(sub, i), 1);
            break;
        }

        if (WORK(ITEM(sub, i))->timers[0] == 0) {
            ItemTracker_SetTrackPhase(ITEM(sub, i), 1);
        }
        if (WORK(ITEM(sub, i))->timers[0] != 0) {
            WORK(ITEM(sub, i))->timers[0]--;
        }

        if ((signed char)ITEM(sub, i)->hitState == 2) {
            for (j = 0; j < 3; j++) {
                if (ITEM(sub, j) != 0) {
                    if ((signed char)ITEM(sub, i)->hitSource == 1) {
                        n = ItemObject_AllocFromPool(KartAttachedSpin_Update);
                        if (n != 0) {
                            Vec3_Copy(&n->position, &ITEM(sub, j)->position);
                            Vec3_Copy(&n->rotation, &ITEM(sub, j)->rotation);
                            n->scale = ITEM(sub, j)->scale;
                        }
                    } else {
                        n = ItemObject_AllocFromPool(CourseInteractMover_Update);
                        if (n != 0) {
                            Vec3_Copy(&n->position, &ITEM(sub, j)->position);
                            Vec3_Copy(&n->rotation, &ITEM(sub, j)->rotation);
                            n->scale = ITEM(sub, j)->scale;
                            n->hitBy = ITEM(sub, i)->hitBy;
                        }
                    }
                    ItemTracker_ReleaseLock(ITEM(sub, j));
                    ITEM(sub, j)->hitState = 0;
                    ITEM(sub, j)->sprite.animated = 0;
                }
            }
            ItemEffectBus_OrMask(sub->driver->itemBus, 0x0400000000000000ULL);
            self->state = 3;
            return;
        }

        Item_DecayVelocityScalar(ITEM(sub, i), 2.5f);
        ITEM(sub, i)->velocity.x *= 0.95f;
        ITEM(sub, i)->velocity.z *= 0.95f;
        ITEM(sub, i)->velocity.y += -0.1f;
        if (Item_AdvanceFallingDrop(ITEM(sub, i), 0.0f, &landed, 0) && landed) {
            ITEM(sub, i)->velocity.y = 0.0f;
        }
        Vec3_Add_DestFirst(&ITEM(sub, i)->position, &ITEM(sub, i)->position, &ITEM(sub, i)->velocity);

        if (i != 0 && ITEM(sub, i - 1) != 0) {
            Vec3_Copy(&tgt, &ITEM(sub, i - 1)->position);
        } else {
            Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(sub->driver));
            GetSpawnPosition(&tgt, 0.0f, 0.0f, -3.0f);
            Mtx44_TransformVec3(&tgt, m, tgt);
        }

        Vec3_Subtract_DestFirst(&diff, &ITEM(sub, i)->position, &tgt);
        dist = Vec3_Magnitude_Wrapper(&diff);
        if (lbl_806D6C0C < dist) {
            Vec3_Copy(&save, &ITEM(sub, i)->position);

            Vec3_Scale((1.0f / dist) * lbl_806D6C0C, &ITEM(sub, i)->position, &diff);
            Vec3_Add_DestFirst(&ITEM(sub, i)->position, &ITEM(sub, i)->position, &tgt);
            if (26.0f < dist) {
                ITEM(sub, i)->rotation.y = Vec3_HorizontalYawTo(&save, &ITEM(sub, i)->position);
            }
            ITEM(sub, i)->velocity.y *= 0.8f;
        }

        SpriteSlot_SetTransform(&ITEM(sub, i)->sprite, ITEM(sub, i)->position,
                                ITEM(sub, i)->rotation, ITEM(sub, i)->scale);
    }

    if (sub->timers[1] == 0 &&
        (sub->driver->itemBus->mask &
         0x0000200000000000ULL) == 0) {
        sub->timers[0] = 0;
    }

    if (sub->timers[0] == 0) {
        for (j = 0; j < 3; j++) {
            if (ITEM(sub, j) != 0) {
                if (!FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
                    n = ItemObject_AllocFromPool(KartAttachedSpin_Update);
                    if (n != 0) {
                        Vec3_Copy(&n->position, &ITEM(sub, j)->position);
                        Vec3_Copy(&n->rotation, &ITEM(sub, j)->rotation);
                        n->scale = ITEM(sub, j)->scale;
                        WORK(n)->target = sub->driver;
                    }
                }
                ItemTracker_ReleaseLock(ITEM(sub, j));
                ITEM(sub, j)->hitState = 0;
                ITEM(sub, j)->sprite.animated = 0;
            }
        }
        self->state = 3;
    }
}

void Item_BananaTrain_Held(ItemObject *self, GabyouTripleWork *sub)
{
    Mtx44 m;
    int i;

    switch (self->subStep) {
    case 0:
        self->sprite.alpha = 0.0f;
        for (i = 0; i < 3; i++) {
            if (ITEM(sub, i) != 0) {
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&ITEM(sub, i)->sprite, 1);
                if (i != 0) {
                    SpriteSlot_SetJointVisibilityByName(&ITEM(sub, i)->sprite, lbl_803324F0, 0x10, 1);
                }
            }
        }
        self->subStep++;
    case 1:
        GabyouItem_BuildLocalTransformFromHandJoint(0.0f, 2.9670591f, 1.0f, self, 1);
        self->sprite.animated = 1;
        SpriteSlot_TickAnim(&self->sprite);
        self->sprite.animated = 0;
        if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        for (i = 0; i < 3; i++) {
            if (ITEM(sub, i) != 0) {
                JointByName_GetLocalMatrix4x3(ITEM(sub, i)->sprite.matrix, &self->sprite, g_bananaTrainJointNames[i]);
                Mtx44_GetTranslation_RowMajor(&ITEM(sub, i)->position, ITEM(sub, i)->sprite.matrix);
                ITEM(sub, i)->sprite.alpha = self->sprite.alpha;
                ITEM(sub, i)->sprite.animated = self->sprite.animated;
            }
        }
        switch (sub->launch) {
        case 1:
            sub->launch = 0;
            self->rotation.y = Vec3_ToYaw(&sub->launchDir);
            for (i = 0; i < 3; i++) {
                if (ITEM(sub, i) != 0) {
                    SpriteSlot_SetMatrixSourceEnabled_WithReseed(&ITEM(sub, i)->sprite, 0);
                    SpriteSlot_SetJointVisibilityByName(&ITEM(sub, i)->sprite, lbl_803324F0, 0x10, 0);
                    ITEM(sub, i)->sprite.alpha = 1.0f;
                    Mtx_TransposeToMtx44(m, ITEM(sub, i)->sprite.matrix);
                    ITEM(sub, i)->rotation.y = Mtx44_GetYawOfPosZ(m);
                    ITEM(sub, i)->scale = Mtx44_GetZAxisScale(m);
                    Item_BendVelocityByGroundProbe(&ITEM(sub, i)->velocity, ITEM(sub, i)->position,
                                                   self->rotation.y, 5.0f, -0.5235987f);
                }
            }
            self->step++;
            self->subStep = 0;
            break;
        case 2:
            sub->launch = 0;
            self->state = 3;
            self->step = 0;
            break;
        }
        break;
    }
}


void Item_Tick_BananaTrain(ItemObject *self)
{
    GabyouTripleWork *sub = (GabyouTripleWork *)self->work;
    int i;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x95);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
        self->sprite.flags = 4;
        self->sprite.animated = 0;
        for (i = 0; i < 3; i++) {
            ITEM(sub, i) = ItemObject_SpawnWithAlias(0x9C, 0xFF);
            if (ITEM(sub, i) != 0) {
                WORK(ITEM(sub, i))->owner = sub->owner;
                WORK(ITEM(sub, i))->driver = sub->driver;
                ITEM(sub, i)->parent = self;
                SpriteSlot_InitNonLoop(&ITEM(sub, i)->sprite, 0x96);
                ITEM(sub, i)->sprite.flags = 4;
                ITEM(sub, i)->hitPriority = 3;
                ITEM(sub, i)->hitState = 0;
            }
        }
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            Item_BananaTrain_Held(self, sub);
            break;
        case 1:
            Item_BananaTrain_Thrown(self, sub);
            break;
        }
        break;
    case 2:
        break;
    case 3:
        for (i = 0; i < 3; i++) {
            if (ITEM(sub, i) != 0) {
                SpriteSlot_Container_Free(ITEM(sub, i));
            }
            ITEM(sub, i) = 0;
        }
        SpriteSlot_Container_Free(self);
        return;
    }

    for (i = 0; i < 3; i++) {
        if (ITEM(sub, i) != 0) {
            SpriteSlot_TickAnim(&ITEM(sub, i)->sprite);
        }
    }
    if (sub->timers[0] != 0) {
        sub->timers[0]--;
    }
    if (sub->timers[1] != 0) {
        sub->timers[1]--;
    }
    if (sub->timers[2] != 0) {
        sub->timers[2]--;
    }
    if (sub->timers[3] != 0) {
        sub->timers[3]--;
    }
}
