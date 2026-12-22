/* Item class 112: the shot "killer 2" (class 111, Item_Tick_Hou2) turns into
 * when fired (g_itemAliasTable {111, 112}). Item_Killer2Shot_Fly is its homing
 * flight step: lock on, fly at 30 (40 above class 0), report the hit. */
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern signed char ItemObject_GetGroundTypeAt(Vec *pos, float *outY, int a);
extern void Item_ComputeYawRelativeApproach(void *vel, void *target, Vec *pos, Vec *v);
extern unsigned char *DrawEffect_SpawnDirect(void *fn);
extern short ItemAlias_HitRemapLookup(int id);
extern int Item_AdvanceProjectileSimple(float a, float b, ItemObject *self, void *y);
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
extern float Vec3_ToYaw(void *v);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int enable);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void Item_SpawnGroundExplosionAndFX(ItemObject *self);
extern float Vec3_Magnitude_Wrapper(void *v);
extern void Vec3_Scale(float s, void *dst, void *src);
extern void Effect_Res76_MatrixSource_Init(void);
extern float Vec3_ToPitch(void *v);
extern int ItemCollision_Check(ItemObject *self);
extern void RaceVoice_OnItemHitKart(void *driver, void *target, int remap, int flag);
extern void RaceVoice_OnItemBlocked(void *driver, void *target);
extern void RaceVoice_OnItemResult4(void *driver, void *target);
extern void RaceVoice_OnItemResult3(void *driver, void *target);
extern void GetSpawnPosition(void *, float x, float y, float z);
extern int g_ccClass;

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

extern int Item_AdvanceTetherToJoint13(float b, float c, float d, ItemObject *self, void *a);

static void Item_Killer2Shot_TetherToKart(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        sub->u14.tether = 0.0f;
        sub->u18.tetherScale = self->scale;
        self->step++;
    case 1:
        break;
    }
    if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.087266445f, 0.087266445f, self, &sub->u14.tether)) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}

static void Item_Killer2Shot_Fade(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case 0:
        sub->timers[0] = 10;
        self->step++;
    case 1:
        break;
    }
    if (sub->timers[0] == 0) {
        self->sprite.alpha = self->sprite.alpha - 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
        }
    }
}

void Item_Killer2Shot_Fly(ItemObject *self, ItemWorkCommon *sub)
{
    Vec posCopy;
    Vec localPos;
    Vec localVel;
    float speed;
    float mag;
    int collision;

    switch (self->step) {
    case 0:
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->hitState = 0;
        self->sprite.castShadow = 1;
        Item_SpawnGroundExplosionAndFX(self);
        speed = (g_ccClass == 0) ? 3e+01f : 4e+01f;
        mag = 1.0f / Vec3_Magnitude_Wrapper(&self->velocity);
        Vec3_Scale(mag * speed, &self->velocity, &self->velocity);
        self->sprite.animated = 1;
        self->sprite.alpha = 1.0f;
        self->scale = 1.5f;
        posCopy = self->position;
        ItemObject_GetGroundTypeAt(&posCopy, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        sub->timers[0] = 0;
        sub->timers[1] = 3;
        sub->fx = DrawEffect_SpawnDirect(Effect_Res76_MatrixSource_Init);
        self->step++;
    case 1:
        break;
    }
    self->rotation.x = Vec3_ToPitch(&self->velocity);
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
        sub->target = ItemTracker_GetTargetKart(self);
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        if (collision == 1) {
            sub->u00.directHit = 1;
        } else {
            sub->u00.directHit = 0;
        }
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
                                        &localPos, &localVel);
        self->rotation.y = Vec3_ToYaw(&self->velocity.x);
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
    if (sub->timers[1] == 0 && (signed char)self->hitState == 0) {
        self->hitState = 1;
    }
    if ((int)self->hitState == 2) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
        self->state = 2;
        self->step = 0;
        self->mode = 4;
        return;
    }
    if (Item_CheckWallCollision(self, 0, 0) != 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
        self->state = 2;
        self->step = 0;
        self->mode = 7;
        return;
    }
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY) == 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->state = 2;
        self->step = 0;
        self->mode = 9;
    }
}

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void Item_Killer2Shot_Fly(ItemObject *self, ItemWorkCommon *sub);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern void Item_PrepareHitRebound(ItemObject *self, void *pos, void *vel, void *timer);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *target);
extern unsigned char *ItemObject_SpawnWithAlias(int id, int alias);
extern void Vec3_Copy(void *dst, void *src);
extern void Vec3_AddNormalizedXZ(void *self, void *a, void *b);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_GetTranslation_RowMajor(void *out, void *mtx);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern int Item_AdvanceTetherToJoint13(float b, float c, float d, ItemObject *self, void *a);
extern void DrawEffect_Free(void *e);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern void SpriteSlot_TickAnim(void *slot);
extern void JointByName_GetLocalMatrix4x3(void *out, void *slot, const char *name);
extern void VfxEffect_UpdateChildSpinMatrix_Helper(void *e, void *m);
extern char lbl_80331680[];

void Item_Tick_Killer2Shot(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    float m[3][4];
    Vec pos;
    Vec rot;
    Vec hitVel;
    Vec kartPos;
    unsigned char *o;

    switch (self->state) {
    case 0:
        self->kind = 0x70;
        SpriteSlot_InitNonLoop(&self->sprite, 0x6B);
        self->sprite.flags = 4;
        self->hitPriority = 4;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        Item_Killer2Shot_Fly(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            switch (self->step) {
            case 0:
                Vec3_Subtract_DestFirst(&self->position, &self->position, &self->velocity);
                Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[0]);
                self->step++;
            case 1:
                break;
            }
            if (sub->timers[0] == 0) {
                if (sub->u00.directHit != 0) {
                    ItemHit_Dispatch(self, 0, &self->position, sub->target);
                }
                o = ItemObject_SpawnWithAlias(0x64, 0xFF);
                if (o) {
                    Vec3_Copy(o + 0xA0, &self->position);
                    *(int *)(o + 0x180) = (int)sub->owner;
                    *(int *)(o + 0x184) = (int)sub->driver;
                }
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            } else {
                hitVel = sub->anchor;
                Vec3_AddNormalizedXZ(self, &sub->vel, &hitVel);
                Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(sub->target));
                Vec3_Add_DestFirst(&self->position, &kartPos, &sub->vel);
            }
            break;
        case 3:
            Item_Killer2Shot_TetherToKart(self, sub);
            break;
        case 4:
            o = ItemObject_SpawnWithAlias(0x64, 0xFF);
            if (o) {
                Vec3_Copy(o + 0xA0, &self->position);
                *(int *)(o + 0x180) = (int)sub->owner;
                *(int *)(o + 0x184) = (int)sub->driver;
            }
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 7:
            o = ItemObject_SpawnWithAlias(0x64, 0xFF);
            if (o) {
                Vec3_Copy(o + 0xA0, &self->position);
                *(int *)(o + 0x180) = (int)sub->owner;
                *(int *)(o + 0x184) = (int)sub->driver;
            }
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 9:
            Item_Killer2Shot_Fade(self, sub);
            break;
        }
        break;
    case 3:
        DrawEffect_Free(sub->fx);
        sub->fx = 0;
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    SpriteSlot_TickAnim(&self->sprite);
    JointByName_GetLocalMatrix4x3(m, &self->sprite, lbl_80331680);
    VfxEffect_UpdateChildSpinMatrix_Helper(sub->fx, m);
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}
