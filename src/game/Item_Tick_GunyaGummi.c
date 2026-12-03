#include "game/types/ItemObject.h"
#include "game/types/BounceItemWork.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void Item_GunyaGummi_Held(ItemObject *self, BounceItemWork *w);
extern void Item_GunyaGummi_Thrown(ItemObject *self, BounceItemWork *w);
extern void Item_GunyaGummi_BounceInPlace(ItemObject *self, BounceItemWork *w);
extern void Item_GunyaGummi_ReboundOffKart(ItemObject *self, BounceItemWork *w);
extern void Item_GunyaGummi_SquashOnLanding(ItemObject *self, BounceItemWork *w);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(void *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern const float lbl_806D6AC0;
extern const float lbl_806D6AC4;
extern const float lbl_806D6AC8;

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_GunyaGummi(ItemObject *self)
{
    BounceItemWork *sub = (BounceItemWork *)self->work;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x92);
        self->hitPriority = 2;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            Item_GunyaGummi_Held(self, sub);
            break;
        case 1:
            Item_GunyaGummi_Thrown(self, sub);
            break;
        case 2:
            Item_GunyaGummi_BounceInPlace(self, sub);
            break;
        }
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item_GunyaGummi_ReboundOffKart(self, sub);
            break;
        case 4:
            Item_GunyaGummi_SquashOnLanding(self, sub);
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, lbl_806D6AC0, lbl_806D6AC0, lbl_806D6AC0);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
                sub->timers[0] = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, lbl_806D6AC4);
            if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], lbl_806D6AC8, lbl_806D6AC8)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 9:
            Item_GunyaGummi_SquashOnLanding(self, sub);
            break;
        case 5:
            Item_GunyaGummi_SquashOnLanding(self, sub);
            break;
        case 7:
            Item_GunyaGummi_SquashOnLanding(self, sub);
            break;
        case 8:
            Item_GunyaGummi_SquashOnLanding(self, sub);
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
