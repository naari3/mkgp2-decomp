/* 0x8010BEE0..0x8010BF20: the held second shot of the banana, poison banana
 * and mushroom cannons (ITEM_*_HOU_2) and of ITEM_KILLER_2. */
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/Item.h"
#include "game/ItemObjectManager.h"
#include "game/ItemDispose.h"
#include "game/ItemTicks.h"

/* The held item of the second shot of the banana, poison banana and
 * mushroom cannons and of the second Bullet Bill (ITEM_BANANA_HOU_2,
 * ITEM_DOKU_BANANA_HOU_2, ITEM_KINOKO_HOU_2, ITEM_KILLER_2). It has no model
 * and does nothing until it is used or dropped (launch), then goes; the
 * shot is its hit form (g_itemAliasTable; Item_Tick_Killer2Shot.cpp). */
void Item_Tick_Hou2(ItemObject *self) {
    ItemWorkCommon *work = &self->common;
    if (work->launch) {
        self->Dispose();
    }
}
