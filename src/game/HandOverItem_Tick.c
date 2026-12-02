#include "game/types/ItemObject.h"
#include "game/types/HandOverWork.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void HandOverItem_HandToHandTick(ItemObject *self, HandOverWork *sub);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(void *self);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void HandOverItem_Tick(ItemObject *self)
{
    HandOverWork *sub = (HandOverWork *)self->work;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x53);
        self->state = 1;
        self->step = 0;
    case 1:
        HandOverItem_HandToHandTick(self, sub);
        break;
    case 2:
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        sub->driver->noItems = 0;
        SpriteSlot_Container_Free(self);
        return;
    }
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}
