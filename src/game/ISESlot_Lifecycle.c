/*
 * ISESlot lifecycle trio @ 0x80049D78..0x80049EDC.
 *
 *   ISESlot_Init      @ 0x80049D78 (size 0xC8) -- arm a slot. Refuses if
 *       already armed. For mode 6 the slot resolves a secondary race
 *       context slot via the +0x90 link index of the slot indexed by
 *       the owner; a negative link index aborts the init. On success fills
 *       the parameter fields, resets state to 5 and raises the armed
 *       flag.
 *   ISESlot_Dtor      @ 0x80049E40 (size 0x84) -- deleting-dtor shaped
 *       teardown: same disarm sequence as ISESlot_Deactivate (notify
 *       the bound ItemObject with byte 2 unless type 0x51), then
 *       optionally MemoryManager_TimedFree(self) when the short flag
 *       is > 0. Returns self in r3.
 *   ISESlot_Construct @ 0x80049EC4 (size 0x18) -- zero the pointer/flag
 *       fields (no extab entry, hence #pragma exceptions off).
 *
 * CW 1.3.2, -Cpp_exceptions on (extab entries for Init: 0x280A0000
 * r27-r31, Dtor: 0x10080000 r30-r31, Toggle), -use_lmw_stmw on
 * (Init prologue uses stmw r27/lmw r27).
 */

#include "game/types/ISESlot.h"
#include "game/types/RaceContextSlot.h"

extern RaceContextSlot *GetRaceContextPtr(void);
extern RaceContextSlot *RaceContextSlot_GetIfAlive(RaceContextSlot *slots, int idx);
extern void ItemObject_SetByte18c(struct ItemObject *item, int val);
extern void MemoryManager_TimedFree(void *);

void *ISESlot_Dtor(ISESlot *self, short freeFlag);
typedef struct CoinJumpFlasher_Partial CoinJumpFlasher_Partial;
void CoinJumpFlasher_Toggle(CoinJumpFlasher_Partial *self);

/* Literal zero is externalized to lbl_806D26C8 by postprocess_sdata2. */
int ISESlot_Init(ISESlot *self, struct KartDriver *owner, int mode, int ownerSlot, int type) {
    if (self->active == 1) {
        return 0;
    }
    self->item = 0;
    self->active = 0;
    if (mode == 6) {
        RaceContextSlot *slot = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), ownerSlot);
        int index = slot->target;
        if (index < 0) {
            return 0;
        }
        self->target = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), index);
    } else {
        self->target = 0;
    }
    self->owner = owner;
    self->kartIdx = ownerSlot;
    self->typeId = type;
    self->timer = 0.0f;
    self->pending = 0;
    self->state = 5;
    self->active = 1;
    self->subState = 0;
    return 1;
}

#pragma exceptions on
void *ISESlot_Dtor(ISESlot *self, short freeFlag) {
    if (self != 0) {
        if (self->active != 0) {
            if (self->typeId != 0x51 && self->item != 0) {
                ItemObject_SetByte18c(self->item, 2);
            }
            self->item = 0;
            self->active = 0;
        }
        if (freeFlag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}
#pragma exceptions reset

#pragma exceptions off
void ISESlot_Construct(ISESlot *self) {
    self->owner = 0;
    self->kartIdx = 0;
    self->item = 0;
    self->active = 0;
}
#pragma exceptions reset

struct CoinJumpFlasher_Partial {
    unsigned char pad_0x00[0x20];
    unsigned char armed;
    unsigned char pad_0x21[0x17];
    void *coinSystem;
    unsigned char pad_0x3c[0xc3];
    unsigned char togglePhase;
};

extern void FinalLapCoinJump_SetEnable(void *coinSystem, int enabled);

#pragma exceptions on
void CoinJumpFlasher_Toggle(CoinJumpFlasher_Partial *self) {
    if (self->armed != 0) {
        if (self->togglePhase == 1) {
            self->togglePhase = 0;
        } else {
            self->togglePhase = 1;
        }
        FinalLapCoinJump_SetEnable(self->coinSystem, self->togglePhase);
    }
}
#pragma exceptions reset

#pragma exceptions off
void CoinJumpFlasher_SetArmed(CoinJumpFlasher_Partial *self, unsigned char armed) {
    self->armed = armed;
}
#pragma exceptions reset
