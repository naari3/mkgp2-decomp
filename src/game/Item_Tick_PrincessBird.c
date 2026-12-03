#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void Item_PrincessBird_HeldThrown(ItemObject *self, ItemWorkCommon *sub);
extern void Item_PrincessBird_HitRebound(ItemObject *self, ItemWorkCommon *sub);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_AdvanceTetherToJoint13(float b, float c, float d, ItemObject *self, void *a);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int b);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int a, float f);
extern void SpriteSlot_SetScale(void *slot, float s);
extern char lbl_80332470[];
extern char lbl_80332484[];
extern const float lbl_806D6948;
extern const float lbl_806D694C;
extern const float lbl_806D6950;
extern const float lbl_806D6954;

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_PrincessBird(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x73);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_80332470, 0x10, 0);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_80332484, 0x10, 1);
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        Item_PrincessBird_HeldThrown(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item_PrincessBird_HitRebound(self, sub);
            break;
        case 3:
            switch (self->step) {
            case 0:
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, lbl_806D6948);
                SpriteSlot_SetScale(&self->sprite, lbl_806D694C);
                GetSpawnPosition(&self->velocity, lbl_806D6948, lbl_806D6948, lbl_806D6948);
                self->sprite.castShadow = 0;
                sub->u14.tether = lbl_806D6948;
                sub->u18.tetherScale = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, lbl_806D6954, lbl_806D6954, self, &sub->u14.tether)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            Item_PrincessBird_HitRebound(self, sub);
            break;
        case 6:
            switch (self->step) {
            case 0:
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, lbl_806D6948);
                SpriteSlot_SetScale(&self->sprite, lbl_806D694C);
                GetSpawnPosition(&self->velocity, lbl_806D6948, lbl_806D6948, lbl_806D6948);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
                sub->timers[0] = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, lbl_806D6950);
            if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], lbl_806D6954, lbl_806D6954)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            Item_PrincessBird_HitRebound(self, sub);
            break;
        case 9:
            Item_PrincessBird_HitRebound(self, sub);
            break;
        case 5:
            Item_PrincessBird_HitRebound(self, sub);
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
