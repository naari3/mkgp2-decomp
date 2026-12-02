/*
 * ISESlot_FrameUpdate @ 0x80049B70 (size 0x154)
 * ISESlot_SetByte18c  @ 0x80049CC4 (size 0x48)
 *
 * Two adjacent single-fn reversed-extab groups merged into one TU
 * (extab 0x800068A0..0x800068B0, extabindex 0x8002015C..0x80020174,
 * .text 0x80049B70..0x80049D0C). Built with CW 1.3.2 +
 * `-Cpp_exceptions on` so both extab/extabindex pairs are auto-emitted.
 */

#include "game/ItemObjectAccess.h"
#include "game/types/ISESlot.h"
#include "game/types/RaceContextSlot.h"

extern const float lbl_806D26C8;
extern const float lbl_806D26CC;
extern const float lbl_806D26D0;

extern void ItemSpawner_TimedRemapAndSpawn(ISESlot *slot);
extern void ItemObject_SetByte18c(struct ItemObject *item, int val);
extern struct ItemObject *ItemObject_SpawnWithAlias(int kind, int alias);
extern RaceContextSlot *GetRaceContextPtr(void);
extern RaceContextSlot *RaceContextSlot_GetIfAlive(RaceContextSlot *slots, int idx);
extern int ISE_ScaleColumnDirectionByMagnitude(RaceContextSlot *slot, RaceContextSlot *target,
                                               Vec *out, float magnitude);

#pragma exceptions on
int ISESlot_FrameUpdate(ISESlot *self) {
    Vec tmp;
    Vec vec;

    if (self->active == 0) {
        return 0;
    }
    switch (self->subState) {
    case 0:
        ItemSpawner_TimedRemapAndSpawn(self);
        break;
    case 1:
        if (self->pending != 0) {
            self->timer = lbl_806D26C8;
            if (self->typeId == 0x12) {
                if (self->item != 0) {
                    ItemObject_SetByte18c(self->item, 2);
                }
                self->item = ItemObject_SpawnWithAlias(0x45, 0xFF);
                ItemObject_SetPair180(self->item, self->kartIdx, self->owner);
            } else {
                ISE_ScaleColumnDirectionByMagnitude(
                    RaceContextSlot_GetIfAlive(GetRaceContextPtr(), self->kartIdx),
                    self->target, &vec, lbl_806D26CC);
                if (self->state == 6) {
                    vec.x *= lbl_806D26D0;
                    vec.y *= lbl_806D26D0;
                    vec.z *= lbl_806D26D0;
                }
                tmp = vec;
                ItemObject_WriteVec3At0x190To(self->item, &tmp);
                ItemObject_SetByte18c(self->item, 1);
                self->item = 0;
                self->active = 0;
                self->subState += 1;
            }
        }
        break;
    }
    return 1;
}

int ISESlot_SetByte18c(ISESlot *self, char val) {
    struct ItemObject *item;
    if (self->active == 0) {
        return 0;
    }
    item = self->item;
    if (item != 0) {
        ItemObject_SetByte18c(item, val);
    }
    return 1;
}
#pragma exceptions reset
