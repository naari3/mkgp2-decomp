#include "game/types/ItemObject.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void fn_801094E4(ItemObject *self, unsigned char *sub);
extern void fn_801092B0(ItemObject *self, unsigned char *sub);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_AdvanceTetherToJoint13(ItemObject *self, void *a, float b, float c, float d);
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

static inline void Item_TickFallFade(ItemObject *self, unsigned char *sub)
{
    Vec g1;
    Vec g2;
    float gy;

    switch (self->step) {
    case 0:
        g1 = self->position;
        ItemObject_GetGroundTypeAt(&g1, (float *)(sub + 0x14), 0);
        if (self->mode != 5) {
            *(unsigned int *)(sub + 0x8) = 10;
        } else {
            *(unsigned int *)(sub + 0x8) = 0;
        }
        if (self->mode == 5) {
            self->velocity.y = 0.0f;
        }
        self->step++;
    case 1:
        break;
    }
    if (*(unsigned int *)(sub + 0x8) == 0) {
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
        self->position.y = self->position.y + (gy - *(float *)(sub + 0x14));
        *(float *)(sub + 0x14) = gy;
    }
    self->rotation.y = BuildOrientationFromYaw(0.34906578f + self->rotation.y);
    Item_DecayVelocityScalar(self, 5.0f);
}

void fn_80109AB8(ItemObject *self)
{
    unsigned char *sub = self->work;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x69);
        self->hitPriority = 3;
        self->hitState = 0;
        self->rotation.y = 0.0f;
        *(unsigned int *)(sub + 0x4) = 0;
        sub[0x0] = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        fn_801094E4(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            fn_801092B0(self, sub);
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                *(float *)(sub + 0x14) = 0.0f;
                *(float *)(sub + 0x18) = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(self, sub + 0x14, *(float *)(sub + 0x18), 0.0f, 0.34906578f)) {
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
                Vec3_Subtract_DestFirst(sub + 0x34, &self->position, &self->hitBy->position);
                *(unsigned int *)(sub + 0x8) = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 5.0f);
            if (Item_OrbitAnchorKart(self, sub + 0x34, *(unsigned int *)(sub + 0x8), 0.0f, 0.34906578f)) {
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
    if (*(unsigned int *)(sub + 0x4) == 0) {
        sub[0x0] ^= 1;
        if (sub[0x0]) {
            SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_80331648, 0x10, 0);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_80331658, 0x10, 1);
        } else {
            SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_80331648, 0x10, 1);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_80331658, 0x10, 0);
        }
        *(unsigned int *)(sub + 0x4) = 30;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    ItemObject_TickTimer((unsigned int *)(sub + 0x4));
    ItemObject_TickTimer((unsigned int *)(sub + 0x8));
    ItemObject_TickTimer((unsigned int *)(sub + 0xC));
    ItemObject_TickTimer((unsigned int *)(sub + 0x10));
}
