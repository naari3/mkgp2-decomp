#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void Item_PetitMonster_HeldThrown(ItemObject *self, ItemWorkCommon *sub);
extern void Item_PetitMonster_HitRebound(ItemObject *self, ItemWorkCommon *sub);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_AdvanceTetherToJoint13(float b, float c, float d, ItemObject *self, void *a);
extern char ItemObject_GetGroundTypeAt(Vec *pos, float *y, void *n);
extern float BuildOrientationFromYaw(float yaw);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int b);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);

extern const char lbl_80331648[];
extern const char lbl_80331658[];

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void Item_TickFallFade(ItemObject *self, ItemWorkCommon *sub)
{
    Vec g1;
    Vec g2;
    float gy;

    switch (self->step) {
    case 0:
        g1 = self->position;
        ItemObject_GetGroundTypeAt(&g1, &sub->u14.f, 0);
        if (self->mode != 5) {
            sub->timers[1] = 10;
        } else {
            sub->timers[1] = 0;
        }
        if (self->mode == 5) {
            self->velocity.y = 0.0f;
        }
        self->step++;
    case 1:
        break;
    }
    if (sub->timers[1] == 0) {
        self->sprite.alpha = self->sprite.alpha - 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    if (self->mode != 5) {
        self->velocity.y += -0.1f;
    }
    g2 = self->position;
    if (ItemObject_GetGroundTypeAt(&g2, &gy, 0)) {
        self->position.y = self->position.y + (gy - sub->u14.f);
        sub->u14.f = gy;
    }
    self->rotation.y = BuildOrientationFromYaw(0.34906578f + self->rotation.y);
    Item_DecayVelocityScalar(self, 5.0f);
}

void Item_Tick_PetitMonster(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x69);
        self->hitPriority = 3;
        self->hitState = 0;
        self->rotation.y = 0.0f;
        sub->timers[0] = 0;
        sub->u00.directHit = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        Item_PetitMonster_HeldThrown(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item_PetitMonster_HitRebound(self, sub);
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                sub->u14.f = 0.0f;
                sub->u18.tetherScale = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.0f, 0.34906578f, self, &sub->u14.f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            Item_TickFallFade(self, sub);
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
                sub->timers[1] = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 5.0f);
            if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[1], 0.0f, 0.34906578f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            Item_TickFallFade(self, sub);
            break;
        case 9:
            Item_TickFallFade(self, sub);
            break;
        case 5:
            Item_TickFallFade(self, sub);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    if (sub->timers[0] == 0) {
        sub->u00.directHit ^= 1;
        if (sub->u00.directHit) {
            SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_80331648, 0x10, 0);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_80331658, 0x10, 1);
        } else {
            SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_80331648, 0x10, 1);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_80331658, 0x10, 0);
        }
        sub->timers[0] = 30;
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
