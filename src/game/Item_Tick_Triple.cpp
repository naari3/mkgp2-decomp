/* 0x8011297C..0x80112BE4: the triple items (ITEM_TRIPLE_*) while held. */
#include "game/types/ItemObject.h"
#include "game/GameIds.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/ItemTracker.h"

#include "game/ItemObjectManager.h"
#include "game/ItemTicks.h"

/* Item_Tick_Triple: the triple items (ITEM_TRIPLE_SHELL ..
 * ITEM_TRIPLE_KURO_KOURA). The item itself is never thrown: it spawns the
 * single item (`child`) the kart holds next. A use (u00.directHit) throws
 * that one and spawns the next; launch 1 throws it and ends, any other
 * launch value drops it (launch 2) and ends. */
void Item_Tick_Triple(ItemObject *self) {
    ItemWorkCommon *w = &self->common;
    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->state++;
    case ITEM_STATE_ACTIVE:
        w->u00.directHit = 0;
        w->child = 0;
        switch (self->kind) {
        case ITEM_TRIPLE_SHELL:
            w->child = ItemObject_SpawnWithAlias(ITEM_MIDORI_KOURA, 0xFF);
            break;
        case ITEM_TRIPLE_BANANA:
            w->child = ItemObject_SpawnWithAlias(ITEM_BANANA, 0xFF);
            break;
        case ITEM_TRIPLE_KINOKO:
            w->child = ItemObject_SpawnWithAlias(ITEM_DASH_KINOKO, 0xFF);
            break;
        case ITEM_TRIPLE_PIE:
            w->child = ItemObject_SpawnWithAlias(ITEM_PIE, 0xFF);
            break;
        case ITEM_TRIPLE_TARAI:
            w->child = ItemObject_SpawnWithAlias(ITEM_TARAI, 0xFF);
            break;
        case ITEM_TRIPLE_ENMAKU:
            w->child = ItemObject_SpawnWithAlias(ITEM_ENRAKU, 0xFF);
            break;
        case ITEM_TRIPLE_TERESA:
            w->child = ItemObject_SpawnWithAlias(ITEM_TERESA, 0xFF);
            break;
        case ITEM_TRIPLE_GABYOU:
            w->child = ItemObject_SpawnWithAlias(ITEM_GABYOU, 0xFF);
            break;
        case ITEM_TRIPLE_KAKUKAKU_TIYA:
            w->child = ItemObject_SpawnWithAlias(ITEM_KAKUKAKU_TIYA, 0xFF);
            break;
        case ITEM_TRIPLE_HARISENBON:
            w->child = ItemObject_SpawnWithAlias(ITEM_HARISENBON, 0xFF);
            break;
        case ITEM_TRIPLE_RAKUGAKI_PEN:
            w->child = ItemObject_SpawnWithAlias(ITEM_RAKUGAKI_PEN, 0xFF);
            break;
        case ITEM_TRIPLE_TATUMAKI:
            w->child = ItemObject_SpawnWithAlias(ITEM_TATUMAKI, 0xFF);
            break;
        case ITEM_TRIPLE_KURO_KOURA:
            w->child = ItemObject_SpawnWithAlias(ITEM_BLACK_KOURA, 0xFF);
            break;
        }
        if (w->child) {
            w->child->common.owner = w->owner;
            w->child->common.driver = w->driver;
        }
        self->state++;
    case ITEM_STATE_REACT:
        if (w->u00.directHit || w->launch == ITEM_LAUNCH_RELEASE) {
            if (w->child) {
                ItemObject_SetLaunch(w->child, ITEM_LAUNCH_RELEASE);
                ItemObject_SetDirection(w->child, w->dir);
                ItemObject_SetHomingTarget(w->child, w->homing);
                w->child = 0;
            }
            if (!w->launch) {
                self->state = ITEM_STATE_ACTIVE;
                break;
            }
        }
        if (w->launch) {
            if (w->child) {
                ItemObject_SetLaunch(w->child, ITEM_LAUNCH_DISCARD);
                w->child = 0;
            }
            ItemObject_FreeToPool(self);
        }
        break;
    }
}
