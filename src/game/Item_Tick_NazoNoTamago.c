#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
typedef struct ItemPickTable { unsigned char b[9]; } ItemPickTable;

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int b);
extern int Rand_RangeIntMax(int max);
extern void Item_NazoNoTamago_HeldThrown(ItemObject *self, ItemWorkCommon *sub);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *kart);
extern unsigned char *ItemObject_SpawnWithAlias(int id, int alias);
extern void Vec3_Copy(void *dst, void *src);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_AdvanceTetherToJoint13(float b, float c, float d, ItemObject *self, void *a);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern float BuildOrientationFromYaw(float yaw);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);

extern char lbl_80332038[];
extern int g_gameMode;
extern int lbl_806D134C;

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void Item_ResolveHit(ItemObject *self, ItemWorkCommon *sub, const char *str)
{
    unsigned char *e;

    if (self->mode == 0 && sub->directHit != 0) {
        ItemHit_Dispatch(self, 0, &self->position, sub->target);
        switch (sub->u00.directHit) {
        case 0:
            SpriteSlot_SetJointVisibilityByName(&self->sprite, str + 0x408, 0x10, 1);
            break;
        case 1:
            SpriteSlot_SetJointVisibilityByName(&self->sprite, str + 0x408, 0x10, 1);
            e = ItemObject_SpawnWithAlias(0x2B, 0xFF);
            if (e != 0) {
                *(int *)(e + 0x10) = 1;
                Vec3_Copy(e + 0xA0, &self->position);
                *(void **)(e + 0x180) = sub->owner;
                *(void **)(e + 0x184) = sub->driver;
                *(void **)(e + 0x188) = sub->target;
            }
            break;
        case 2:
            e = ItemObject_SpawnWithAlias(0x63, 0xFF);
            if (e != 0) {
                e[0x1DC] = sub->aliased;
                *(int *)(e + 0x1E0) = sub->aliasKind;
                Vec3_Copy(e + 0xA0, &self->position);
                *(void **)(e + 0x180) = sub->owner;
                *(void **)(e + 0x184) = sub->driver;
            }
            break;
        }
    } else {
        SpriteSlot_SetJointVisibilityByName(&self->sprite, str + 0x408, 0x10, 1);
    }
    self->sprite.animated = 0;
    self->state = 3;
    self->step = 0;
}

static inline void Item_TickFall(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case 0:
        if (self->mode != 5) {
            sub->timers[0] = 10;
        } else {
            sub->timers[0] = 0;
        }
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
            return;
        }
    }
    if (self->mode == 9) {
        self->velocity.y += -0.1f;
    }
    if (self->mode == 9) {
        self->rotation.x = BuildOrientationFromYaw(0.087266445f + self->rotation.x);
    }
    Item_DecayVelocityScalar(self, 3.0f);
}

void Item_Tick_NazoNoTamago(ItemObject *self)
{
    char *str = lbl_80332038;
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    ItemPickTable tbl;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case 0:
        sub->active = 1;
        SpriteSlot_InitNonLoop(&self->sprite, 0x72);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, str + 0x408, 0x10, 0);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, str + 0x424, 0x10, 1);
        self->hitPriority = 3;
        self->hitState = 0;
        tbl = *(ItemPickTable *)(str + 0x3FC);
        if (g_gameMode == 2) {
            sub->u00.directHit = tbl.b[lbl_806D134C++ % 9];
        } else {
            sub->u00.directHit = Rand_RangeIntMax(15) % 3;
        }
        self->state = 1;
        self->step = 0;
    case 1:
        Item_NazoNoTamago_HeldThrown(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item_ResolveHit(self, sub, str);
            break;
        case 3:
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
            break;
        case 4:
            Item_ResolveHit(self, sub, str);
            break;
        case 6:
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
            Item_DecayVelocityScalar(self, 3.0f);
            if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 9:
            Item_TickFall(self, sub);
            break;
        case 5:
            Item_TickFall(self, sub);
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
