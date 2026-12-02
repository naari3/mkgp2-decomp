#include "game/types/ItemObject.h"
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

void fn_8011297C(ItemObject *self)
{
    switch (self->state) {
    case 0:
        self->state++;
    case 1:
        self->work[0x0] = 0;
        *(unsigned char **)(self->work + 0x5C) = 0;
        switch (self->kind) {
        case 0x7B:
            *(unsigned char **)(self->work + 0x5C) = ItemObject_SpawnWithAlias(0x3D, 0xFF);
            break;
        case 0x7C:
            *(unsigned char **)(self->work + 0x5C) = ItemObject_SpawnWithAlias(0x32, 0xFF);
            break;
        case 0x7D:
            *(unsigned char **)(self->work + 0x5C) = ItemObject_SpawnWithAlias(0x17, 0xFF);
            break;
        case 0x7E:
            *(unsigned char **)(self->work + 0x5C) = ItemObject_SpawnWithAlias(0x50, 0xFF);
            break;
        case 0x7F:
            *(unsigned char **)(self->work + 0x5C) = ItemObject_SpawnWithAlias(0x39, 0xFF);
            break;
        case 0x80:
            *(unsigned char **)(self->work + 0x5C) = ItemObject_SpawnWithAlias(0x40, 0xFF);
            break;
        case 0x81:
            *(unsigned char **)(self->work + 0x5C) = ItemObject_SpawnWithAlias(0x2B, 0xFF);
            break;
        case 0x82:
            *(unsigned char **)(self->work + 0x5C) = ItemObject_SpawnWithAlias(0x46, 0xFF);
            break;
        case 0x83:
            *(unsigned char **)(self->work + 0x5C) = ItemObject_SpawnWithAlias(0x5D, 0xFF);
            break;
        case 0x84:
            *(unsigned char **)(self->work + 0x5C) = ItemObject_SpawnWithAlias(0x2D, 0xFF);
            break;
        case 0x85:
            *(unsigned char **)(self->work + 0x5C) = ItemObject_SpawnWithAlias(0x55, 0xFF);
            break;
        case 0x86:
            *(unsigned char **)(self->work + 0x5C) = ItemObject_SpawnWithAlias(0x4E, 0xFF);
            break;
        case 0x87:
            *(unsigned char **)(self->work + 0x5C) = ItemObject_SpawnWithAlias(0x3E, 0xFF);
            break;
        }
        if (*(unsigned char **)(self->work + 0x5C)) {
            *(int *)(*(unsigned char **)(self->work + 0x5C) + 0x180) = *(int *)(self->work + 0x94);
            *(int *)(*(unsigned char **)(self->work + 0x5C) + 0x184) = *(int *)(self->work + 0x98);
        }
        self->state++;
    case 2:
        if (self->work[0x0] || *(char *)(self->work + 0xA0) == 1) {
            if (*(unsigned char **)(self->work + 0x5C)) {
                ItemObject_SetByte18c(*(unsigned char **)(self->work + 0x5C), 1);
                ItemObject_WriteVec3At0x190To(*(unsigned char **)(self->work + 0x5C), *(Vec *)(self->work + 0xA4));
                ItemObject_SetField168(*(unsigned char **)(self->work + 0x5C), *(int *)(self->work + 0x7C));
                *(unsigned char **)(self->work + 0x5C) = 0;
            }
            if (!*(signed char *)(self->work + 0xA0)) {
                self->state = 1;
                break;
            }
        }
        if (*(signed char *)(self->work + 0xA0)) {
            if (*(unsigned char **)(self->work + 0x5C)) {
                ItemObject_SetByte18c(*(unsigned char **)(self->work + 0x5C), 2);
                *(unsigned char **)(self->work + 0x5C) = 0;
            }
            SpriteSlot_Container_Free(self);
        }
        break;
    }
}
