#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/Item.h"
extern void SpriteSlot_Container_Free(ItemObject *self);

void Item_Tick_Hou2(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    if (w->launch) {
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
    }
}
