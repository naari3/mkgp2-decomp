#include "game/types/ItemObject.h"
#include "game/GameIds.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/ItemTracker.h"

extern ItemObject *ItemObject_SpawnWithAlias(int kind, int alias);
extern void ItemObject_SetLaunch(ItemObject *obj, int v);
#ifdef __MWERKS__
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
static inline void ItemObject_WriteVec3At0x190To_ByValue(void *obj, Vec v) { ItemObject_SetDirection(obj, &v); }
#define ItemObject_SetDirection ItemObject_WriteVec3At0x190To_ByValue
#endif
extern void SpriteSlot_Container_Free(ItemObject *self);

void Item_Tick_Triple(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->state++;
    case ITEM_STATE_ACTIVE:
        w->u00.directHit = 0;
        w->child = 0;
        switch (self->kind) {
        case ITEM_TRIPLE_SHELL:
            w->child = ItemObject_SpawnWithAlias(0x3D, 0xFF);
            break;
        case ITEM_TRIPLE_BANANA:
            w->child = ItemObject_SpawnWithAlias(0x32, 0xFF);
            break;
        case ITEM_TRIPLE_KINOKO:
            w->child = ItemObject_SpawnWithAlias(0x17, 0xFF);
            break;
        case ITEM_TRIPLE_PIE:
            w->child = ItemObject_SpawnWithAlias(0x50, 0xFF);
            break;
        case ITEM_TRIPLE_TARAI:
            w->child = ItemObject_SpawnWithAlias(0x39, 0xFF);
            break;
        case ITEM_TRIPLE_ENMAKU:
            w->child = ItemObject_SpawnWithAlias(0x40, 0xFF);
            break;
        case ITEM_TRIPLE_TERESA:
            w->child = ItemObject_SpawnWithAlias(0x2B, 0xFF);
            break;
        case ITEM_TRIPLE_GABYOU:
            w->child = ItemObject_SpawnWithAlias(0x46, 0xFF);
            break;
        case ITEM_TRIPLE_KAKUKAKU_TIYA:
            w->child = ItemObject_SpawnWithAlias(0x5D, 0xFF);
            break;
        case ITEM_TRIPLE_HARISENBON:
            w->child = ItemObject_SpawnWithAlias(0x2D, 0xFF);
            break;
        case ITEM_TRIPLE_RAKUGAKI_PEN:
            w->child = ItemObject_SpawnWithAlias(0x55, 0xFF);
            break;
        case ITEM_TRIPLE_TATUMAKI:
            w->child = ItemObject_SpawnWithAlias(0x4E, 0xFF);
            break;
        case ITEM_TRIPLE_KURO_KOURA:
            w->child = ItemObject_SpawnWithAlias(0x3E, 0xFF);
            break;
        }
        if (w->child) {
            w->child->common.owner = w->owner;
            w->child->common.driver = w->driver;
        }
        self->state++;
    case ITEM_STATE_REACT:
        if (w->u00.directHit || w->launch == 1) {
            if (w->child) {
                ItemObject_SetLaunch(w->child, 1);
                ItemObject_SetDirection(w->child, w->dir);
                ItemObject_SetHomingTarget(w->child, (int)w->homing);
                w->child = 0;
            }
            if (!w->launch) {
                self->state = ITEM_STATE_ACTIVE;
                break;
            }
        }
        if (w->launch) {
            if (w->child) {
                ItemObject_SetLaunch(w->child, 2);
                w->child = 0;
            }
            SpriteSlot_Container_Free(self);
        }
        break;
    }
}
