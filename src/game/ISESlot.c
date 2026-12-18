#include "game/ItemObjectAccess.h"
#include "game/types/ISESlot.h"

extern struct ItemObject *ItemObject_SpawnWithAlias(int id, int alias);

#include "game/types/RaceContextSlot.h"

extern void ItemObject_SetByte18c(struct ItemObject *item, int val);
extern RaceContextSlot *GetRaceContextPtr(void);
extern RaceContextSlot *RaceContextSlot_GetIfAlive(RaceContextSlot *slots, int idx);
extern int ISE_ScaleColumnDirectionByMagnitude(RaceContextSlot *slot, RaceContextSlot *target,
                                               Vec *out, float magnitude);

/* ASSUMED: the file's constants (.sdata2 0x806D26C8..0x806D26DC) are 0.0,
 * 8.0, -1.0, 1.0, 10.0. The first three are the ones of the launch step of
 * ISESlot_FrameUpdate, in its order, and they come in front of the two of
 * ItemSpawner_TimedRemapAndSpawn, the first function of the text and of the
 * exception table. So a function with the launch step was generated here
 * and left no code: nobody calls it and the linker drops it. In the original
 * this was probably the same function FrameUpdate expands; under
 * -inline noauto no single definition is both expanded and generated here
 * (tried: inline, extern inline, __inline, a prototype in front, always_inline;
 * with auto-inlining on, FrameUpdate swallows TimedRemapAndSpawn too). */
void ISESlot_Launch(ISESlot *self) {
    Vec tmp;
    Vec vec;

    self->timer = 0.0f;
    if (self->typeId != 0x12) {
        ISE_ScaleColumnDirectionByMagnitude(
            RaceContextSlot_GetIfAlive(GetRaceContextPtr(), self->kartIdx),
            self->target, &vec, 8.0f);
        if (self->state == 6) {
            vec.x *= -1.0f;
            vec.y *= -1.0f;
            vec.z *= -1.0f;
        }
        tmp = vec;
        ItemObject_WriteVec3At0x190To(self->item, &tmp);
    }
}

static inline int remap_item(int id) {
    int result = id;

    if (id == 0x7B) {
        result = 0x3D;
    } else if (id == 0x7C) {
        result = 0x32;
    } else if (id == 0x7D) {
        result = 0x17;
    } else if (id == 0x7E) {
        result = 0x50;
    } else if (id == 0x7F) {
        result = 0x39;
    } else if (id == 0x80) {
        result = 0x40;
    } else if (id == 0x81) {
        result = 0x2B;
    } else if (id == 0x82) {
        result = 0x46;
    } else if (id == 0x83) {
        result = 0x5D;
    } else if (id == 0x84) {
        result = 0x2D;
    } else if (id == 0x85) {
        result = 0x55;
    } else if (id == 0x86) {
        result = 0x4E;
    } else if (id == 0x87) {
        result = 0x3E;
    }
    return result;
}

/* The unit is built with -inline noauto (configure.py): only functions
 * declared inline (remap_item) are expanded, so ISESlot_FrameUpdate keeps
 * its call to this one. */
void ItemSpawner_TimedRemapAndSpawn(ISESlot *slot) {
    int itemId;

    slot->timer += 1.0f;
    if (slot->timer <= 10.0f) {
        return;
    }
    itemId = slot->typeId;
    {
        int id = remap_item(itemId);

        slot->timer = 0.0f;
        slot->item = ItemObject_SpawnWithAlias(id, 0xFF);
        ItemObject_SetPair180(slot->item, slot->kartIdx, slot->owner);
        slot->subState++;
    }
}

#include "game/types/KartDriver.h"

extern int g_gameMode;

int ISESlot_TickIfActiveNotBattle6(ISESlot *slot, KartDriver *target, KartDriver *kart) {
    if (!slot->active) {
        return 0;
    }
    if (kart != 0 && kart->slot == 6 && g_gameMode == 2) {
        return 0;
    }
    if (slot->item != 0) {
        ItemObject_SetField168(slot->item, target);
    }
    return 1;
}

/* Forward an equipment-slot command to the bound item's work bytes. */

int ISESlot_StopEffect(ISESlot *self, int idx, unsigned char value) {
    struct ItemObject *item;
    if (self->active == 0) {
        return 0;
    }
    item = self->item;
    if (item != 0) {
        ItemObject_SetByteAt0xEC(item, idx, value);
    }
    return 1;
}


int ISESlot_StartCleanup(ISESlot *slot, int mode)
{
    if (slot->active == 0) {
        return 0;
    }
    slot->pending = 1;
    slot->state = mode;
    return 1;
}

unsigned char ISESlot_IsActive(ISESlot *slot)
{
    return slot->active;
}

/*
 * ISESlot_FrameUpdate @ 0x80049B70 (size 0x154)
 * ISESlot_SetByte18c  @ 0x80049CC4 (size 0x48)
 *
 * Two adjacent single-fn reversed-extab groups merged into one TU
 * (extab 0x800068A0..0x800068B0, extabindex 0x8002015C..0x80020174,
 * .text 0x80049B70..0x80049D0C). Built with CW 1.3.2 +
 * `-Cpp_exceptions on` so both extab/extabindex pairs are auto-emitted.
 */

#include "game/types/RaceContextSlot.h"


extern void ItemSpawner_TimedRemapAndSpawn(ISESlot *slot);
extern void ItemObject_SetByte18c(struct ItemObject *item, int val);
extern struct ItemObject *ItemObject_SpawnWithAlias(int kind, int alias);
extern RaceContextSlot *GetRaceContextPtr(void);
extern RaceContextSlot *RaceContextSlot_GetIfAlive(RaceContextSlot *slots, int idx);
extern int ISE_ScaleColumnDirectionByMagnitude(RaceContextSlot *slot, RaceContextSlot *target,
                                               Vec *out, float magnitude);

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
            self->timer = 0.0f;
            if (self->typeId == 0x12) {
                if (self->item != 0) {
                    ItemObject_SetByte18c(self->item, 2);
                }
                self->item = ItemObject_SpawnWithAlias(0x45, 0xFF);
                ItemObject_SetPair180(self->item, self->kartIdx, self->owner);
            } else {
                ISE_ScaleColumnDirectionByMagnitude(
                    RaceContextSlot_GetIfAlive(GetRaceContextPtr(), self->kartIdx),
                    self->target, &vec, 8.0f);
                if (self->state == 6) {
                    vec.x *= -1.0f;
                    vec.y *= -1.0f;
                    vec.z *= -1.0f;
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

/* An active slot releases its item unless kind 0x51 manages its own lifetime. */

int ISESlot_Deactivate(ISESlot *slot) {
    if (slot->active == 0) {
        return 0;
    }
    if (slot->typeId != 0x51 && slot->item != 0) {
        ItemObject_SetByte18c(slot->item, 2);
    }
    slot->item = 0;
    slot->active = 0;
    return 1;
}

#pragma push
#pragma use_lmw_stmw on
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

extern void MemoryManager_TimedFree(void *);

void *ISESlot_Dtor(ISESlot *self, short freeFlag);
typedef struct CoinJumpFlasher_Partial CoinJumpFlasher_Partial;
void CoinJumpFlasher_Toggle(CoinJumpFlasher_Partial *self);

/* Literal zero is externalized to 0.0f by postprocess_sdata2. */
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

void ISESlot_Construct(ISESlot *self) {
    self->owner = 0;
    self->kartIdx = 0;
    self->item = 0;
    self->active = 0;
}

struct CoinJumpFlasher_Partial {
    unsigned char pad_0x00[0x20];
    unsigned char armed;
    unsigned char pad_0x21[0x17];
    void *coinSystem;
    unsigned char pad_0x3c[0xc3];
    unsigned char togglePhase;
};

extern void FinalLapCoinJump_SetEnable(void *coinSystem, int enabled);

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

void CoinJumpFlasher_SetArmed(CoinJumpFlasher_Partial *self, unsigned char armed) {
    self->armed = armed;
}
#pragma pop

