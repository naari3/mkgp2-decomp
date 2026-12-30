/* 0x8011297C..0x80112BE4: the triple items (ITEM_TRIPLE_*) while held. */
#include "game/types/ItemObject.h"
#include "game/GameIds.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemTracker.h"

#include "game/ItemObjectManager.h"
#include "game/ItemTicks.h"

/* The triple items (ITEM_TRIPLE_SHELL .. ITEM_TRIPLE_KURO_KOURA). The item
 * itself is never thrown: it spawns the single item (`child`) the kart holds
 * next. A use (used) throws that one and spawns the next;
 * ITEM_LAUNCH_RELEASE throws it and ends, ITEM_LAUNCH_DISCARD takes it away
 * unused and ends. */
void Item_Tick_Triple(ItemObject *self) {
    ItemWorkCommon *work = &self->common;
    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->state++;
    case ITEM_STATE_ACTIVE:
        work->used = 0;
        work->child = 0;
        switch (self->kind) {
        case ITEM_TRIPLE_SHELL:
            work->child = ItemObject_SpawnWithAlias(ITEM_MIDORI_KOURA);
            break;
        case ITEM_TRIPLE_BANANA:
            work->child = ItemObject_SpawnWithAlias(ITEM_BANANA);
            break;
        case ITEM_TRIPLE_KINOKO:
            work->child = ItemObject_SpawnWithAlias(ITEM_DASH_KINOKO);
            break;
        case ITEM_TRIPLE_PIE:
            work->child = ItemObject_SpawnWithAlias(ITEM_PIE);
            break;
        case ITEM_TRIPLE_TARAI:
            work->child = ItemObject_SpawnWithAlias(ITEM_TARAI);
            break;
        case ITEM_TRIPLE_ENMAKU:
            work->child = ItemObject_SpawnWithAlias(ITEM_ENRAKU);
            break;
        case ITEM_TRIPLE_TERESA:
            work->child = ItemObject_SpawnWithAlias(ITEM_TERESA);
            break;
        case ITEM_TRIPLE_GABYOU:
            work->child = ItemObject_SpawnWithAlias(ITEM_GABYOU);
            break;
        case ITEM_TRIPLE_KAKUKAKU_TIYA:
            work->child = ItemObject_SpawnWithAlias(ITEM_KAKUKAKU_TIYA);
            break;
        case ITEM_TRIPLE_HARISENBON:
            work->child = ItemObject_SpawnWithAlias(ITEM_HARISENBON);
            break;
        case ITEM_TRIPLE_RAKUGAKI_PEN:
            work->child = ItemObject_SpawnWithAlias(ITEM_RAKUGAKI_PEN);
            break;
        case ITEM_TRIPLE_TATUMAKI:
            work->child = ItemObject_SpawnWithAlias(ITEM_TATUMAKI);
            break;
        case ITEM_TRIPLE_KURO_KOURA:
            work->child = ItemObject_SpawnWithAlias(ITEM_BLACK_KOURA);
            break;
        }
        if (work->child) {
            work->child->common.ownerSlot = work->ownerSlot;
            work->child->common.driver = work->driver;
        }
        self->state++;
    case ITEM_STATE_REACT:
        if (work->used || work->launch == ITEM_LAUNCH_RELEASE) {
            if (work->child) {
                ItemObject_SetLaunch(work->child, ITEM_LAUNCH_RELEASE);
                ItemObject_SetDirection(work->child, work->dir);
                ItemObject_SetHomingTarget(work->child, work->homing);
                work->child = 0;
            }
            if (!work->launch) {
                self->state = ITEM_STATE_ACTIVE;
                break;
            }
        }
        if (work->launch) {
            if (work->child) {
                ItemObject_SetLaunch(work->child, ITEM_LAUNCH_DISCARD);
                work->child = 0;
            }
            self->FreeToPool();
        }
        break;
    }
}
