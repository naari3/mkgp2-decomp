#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern unsigned char *ItemObject_SpawnWithAlias(int kind, int alias);
extern void ItemObject_SetByte18c(unsigned char *obj, int v);
#ifdef __MWERKS__
extern void ItemObject_WriteVec3At0x190To(unsigned char *obj, Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void ItemObject_WriteVec3At0x190To(void *, Vec *);
static inline void ItemObject_WriteVec3At0x190To_ByValue(void *obj, Vec v) { ItemObject_WriteVec3At0x190To(obj, &v); }
#define ItemObject_WriteVec3At0x190To ItemObject_WriteVec3At0x190To_ByValue
#endif
extern void ItemObject_SetField168(unsigned char *obj, int v);
extern void SpriteSlot_Container_Free(ItemObject *self);

void Item_Tick_Triple(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    switch (self->state) {
    case 0:
        self->state++;
    case 1:
        w->u00.directHit = 0;
        w->child = 0;
        switch (self->kind) {
        case 0x7B:
            w->child = ItemObject_SpawnWithAlias(0x3D, 0xFF);
            break;
        case 0x7C:
            w->child = ItemObject_SpawnWithAlias(0x32, 0xFF);
            break;
        case 0x7D:
            w->child = ItemObject_SpawnWithAlias(0x17, 0xFF);
            break;
        case 0x7E:
            w->child = ItemObject_SpawnWithAlias(0x50, 0xFF);
            break;
        case 0x7F:
            w->child = ItemObject_SpawnWithAlias(0x39, 0xFF);
            break;
        case 0x80:
            w->child = ItemObject_SpawnWithAlias(0x40, 0xFF);
            break;
        case 0x81:
            w->child = ItemObject_SpawnWithAlias(0x2B, 0xFF);
            break;
        case 0x82:
            w->child = ItemObject_SpawnWithAlias(0x46, 0xFF);
            break;
        case 0x83:
            w->child = ItemObject_SpawnWithAlias(0x5D, 0xFF);
            break;
        case 0x84:
            w->child = ItemObject_SpawnWithAlias(0x2D, 0xFF);
            break;
        case 0x85:
            w->child = ItemObject_SpawnWithAlias(0x55, 0xFF);
            break;
        case 0x86:
            w->child = ItemObject_SpawnWithAlias(0x4E, 0xFF);
            break;
        case 0x87:
            w->child = ItemObject_SpawnWithAlias(0x3E, 0xFF);
            break;
        }
        if (w->child) {
            *(int *)(w->child + 0x180) = (int)w->owner;
            *(int *)(w->child + 0x184) = (int)w->driver;
        }
        self->state++;
    case 2:
        if (w->u00.directHit || w->launch == 1) {
            if (w->child) {
                ItemObject_SetByte18c(w->child, 1);
                ItemObject_WriteVec3At0x190To(w->child, w->dir);
                ItemObject_SetField168(w->child, (int)w->homing);
                w->child = 0;
            }
            if (!w->launch) {
                self->state = 1;
                break;
            }
        }
        if (w->launch) {
            if (w->child) {
                ItemObject_SetByte18c(w->child, 2);
                w->child = 0;
            }
            SpriteSlot_Container_Free(self);
        }
        break;
    }
}
