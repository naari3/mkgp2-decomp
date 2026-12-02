#include "game/types/ItemObject.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void fn_8010ACF0(ItemObject *self, unsigned char *ctx);
extern void fn_8010A384(ItemObject *self, unsigned char *ctx);
extern void fn_8010AA54(ItemObject *self, unsigned char *ctx);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_AdvanceTetherToJoint13(ItemObject *self, void *a, float b, float c, float d);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern const float lbl_806D6788;
extern const float lbl_806D6794;
extern const float lbl_806D678C;
extern const float lbl_806D6790;

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void fn_8010B36C(ItemObject *self)
{
    unsigned char *sub = self->work;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x6A);
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        fn_8010ACF0(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            fn_8010A384(self, sub);
            break;
        case 1:
            fn_8010AA54(self, sub);
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, lbl_806D6788, lbl_806D6788, lbl_806D6788);
                self->sprite.castShadow = 0;
                *(float *)(sub + 0x14) = lbl_806D6788;
                *(float *)(sub + 0x18) = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(self, sub + 0x14, *(float *)(sub + 0x18), lbl_806D6794, lbl_806D6794)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            fn_8010AA54(self, sub);
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, lbl_806D6788, lbl_806D6788, lbl_806D6788);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(sub + 0x34, &self->position, &self->hitBy->position);
                *(unsigned int *)(sub + 0x4) = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, lbl_806D678C);
            if (Item_OrbitAnchorKart(self, sub + 0x34, *(unsigned int *)(sub + 0x4), lbl_806D6790, lbl_806D6790)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            fn_8010AA54(self, sub);
            break;
        case 9:
            fn_8010AA54(self, sub);
            break;
        case 5:
            fn_8010AA54(self, sub);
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
    ItemObject_TickTimer((unsigned int *)(sub + 0x4));
    ItemObject_TickTimer((unsigned int *)(sub + 0x8));
    ItemObject_TickTimer((unsigned int *)(sub + 0xC));
    ItemObject_TickTimer((unsigned int *)(sub + 0x10));
}
