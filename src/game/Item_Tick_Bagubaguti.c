#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int a, float f);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void Item_Bagubaguti_Dropped(ItemObject *self, ItemWorkCommon *sub);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int Item_AdvanceFallingDrop(ItemObject *self, float f, int *out, int a);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern const float lbl_806D6D54;
extern const float lbl_806D6D7C;
extern const float lbl_806D6D80;
extern const float lbl_806D6D50;
extern const float lbl_806D6D58;

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_Bagubaguti(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;
    int landed;

    switch (self->state) {
    case 0:
        sub->active = 1;
        SpriteSlot_InitNonLoop(&self->sprite, 0x87);
        self->hitPriority = 0;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            switch (self->subStep) {
            case 0:
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, lbl_806D6D54);
                self->sprite.animated = 1;
                self->sprite.alpha = lbl_806D6D54;
                self->subStep++;
            case 1:
                GabyouItem_BuildLocalTransformFromHandJoint(lbl_806D6D54, lbl_806D6D7C, lbl_806D6D80, self, 1);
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
                    Item_InitLaunchFromKart(lbl_806D6D80, lbl_806D6D54, self, 0);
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
            break;
        case 1:
            Item_Bagubaguti_Dropped(self, sub);
            break;
        }
        break;
    case 2:
        switch (self->step) {
        case 0:
            self->step++;
        case 1:
            Item_DecayVelocityScalar(self, lbl_806D6D50);
            if (Item_AdvanceFallingDrop(self, lbl_806D6D54, &landed, 0) && landed) {
                self->velocity.y = lbl_806D6D54;
            }
            self->sprite.alpha = self->sprite.alpha - lbl_806D6D58;
            if (self->sprite.alpha < lbl_806D6D54) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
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
