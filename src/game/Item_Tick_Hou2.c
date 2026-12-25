#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/Item.h"
#include "game/ItemObjectManager.h"
#include "game/ItemDispose.h"

void Item_Tick_Hou2(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    if (w->launch) {
        Item_Dispose(self);
    }
}
