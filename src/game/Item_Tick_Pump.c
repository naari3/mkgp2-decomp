#include "game/types/ItemObject.h"
#include "game/types/LauncherItemWork.h"
#include "game/types/AnimEntry.h"
/* --- owned .data 0x80421DC8..0x80421F20 (tools/own_data.py) --- */
unsigned int lbl_80421DC8[4] = { 0x00000000, 0x00000009, 0x0000000F, 0xFFFFFFFE };
unsigned int lbl_80421DD8[3] = { 0x3F800000, 0x3FA66666, 0x3F800000 };
unsigned int lbl_80421DE4[5] = { 0x00000000, 0x00000004, 0x0000000A, 0x0000000F, 0xFFFFFFFE };
unsigned int lbl_80421DF8[4] = { 0x3F800000, 0x40000000, 0x3F800000, 0x3F800000 };
unsigned int lbl_80421E08[6] = { 0x00000000, 0x00000006, 0x0000000A, 0x0000000D, 0x0000000F, 0xFFFFFFFE };
unsigned int lbl_80421E20[5] = { 0x3F800000, 0x40000000, 0x3F99999A, 0x3F800000, 0x3F800000 };
AnimEntry lbl_80421E34[7] = {
    { 0, { 0, 0, 0 }, &lbl_80421DC8 },
    { 8, { 0, 0, 0 }, &lbl_80421DD8 },
    { 0, { 0, 0, 0 }, &lbl_80421DE4 },
    { 9, { 0, 0, 0 }, &lbl_80421DF8 },
    { 0, { 0, 0, 0 }, &lbl_80421E08 },
    { 10, { 0, 0, 0 }, &lbl_80421E20 },
    { 13, { 0, 0, 0 }, 0 }
};
unsigned int lbl_80421E6C[5] = { 0x00000000, 0x00000004, 0x00000009, 0x0000000F, 0xFFFFFFFE };
unsigned int lbl_80421E80[4] = { 0x3F800000, 0x3F8CCCCD, 0x3FC66666, 0x3F800000 };
unsigned int lbl_80421E90[6] = { 0x00000000, 0x00000005, 0x0000000A, 0x0000000C, 0x0000000F, 0xFFFFFFFE };
unsigned int lbl_80421EA8[5] = { 0x3F800000, 0x3E800000, 0x3FD00000, 0x3F570A3D, 0x3F800000 };
unsigned int lbl_80421EBC[6] = { 0x00000000, 0x00000005, 0x0000000A, 0x0000000C, 0x0000000F, 0xFFFFFFFE };
unsigned int lbl_80421ED4[5] = { 0x3F800000, 0x3EB851EC, 0x3FAA3D71, 0x3F800000, 0x3F800000 };
AnimEntry lbl_80421EE8[7] = {
    { 0, { 0, 0, 0 }, &lbl_80421E6C },
    { 8, { 0, 0, 0 }, &lbl_80421E80 },
    { 0, { 0, 0, 0 }, &lbl_80421E90 },
    { 9, { 0, 0, 0 }, &lbl_80421EA8 },
    { 0, { 0, 0, 0 }, &lbl_80421EBC },
    { 10, { 0, 0, 0 }, &lbl_80421ED4 },
    { 13, { 0, 0, 0 }, 0 }
};
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void ItemObject_NullTick(ItemObject *self);
extern ItemObject *ItemObject_AllocFromPool(void (*fn)(ItemObject *));
extern void *AnimStatePool_Alloc(void *pool);
extern void AnimStatePool_Free(void *p);
extern void SpriteSlot_Container_Free(void *self);
extern void Item_Pump_Held(ItemObject *self, LauncherItemWork *sub);
extern void Item_Pump_MountedAimFire(ItemObject *self, LauncherItemWork *sub);
extern int g_pumpSpriteClass;
extern int g_pumpChildSpriteClass;

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_Pump(ItemObject *self)
{
    LauncherItemWork *sub = (LauncherItemWork *)self->work;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, (unsigned char)g_pumpSpriteClass);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.flags = 4;
        sub->child = ItemObject_AllocFromPool(ItemObject_NullTick);
        if (sub->child) {
            SpriteSlot_InitNonLoop(&sub->child->sprite, (unsigned char)g_pumpChildSpriteClass);
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&sub->child->sprite, 1);
        }
        sub->animA = AnimStatePool_Alloc(lbl_80421E34);
        sub->animB = AnimStatePool_Alloc(lbl_80421EE8);
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            Item_Pump_Held(self, sub);
            break;
        case 1:
            Item_Pump_MountedAimFire(self, sub);
            break;
        }
        break;
    case 2:
        break;
    case 3:
        if (sub->animA) {
            AnimStatePool_Free(sub->animA);
        }
        if (sub->animB) {
            AnimStatePool_Free(sub->animB);
        }
        if (sub->child) {
            SpriteSlot_Container_Free(sub->child);
        }
        SpriteSlot_Container_Free(self);
        return;
    }
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}
