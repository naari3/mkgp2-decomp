/* ISESlot, 0x80049940..0x80049EDC: one of KartItem's ten item spawn slots
 * (types/ISESlot.h). */
#include "game/ItemObjectAccess.h"
#include "game/GameIds.h"
#include "game/types/ISESlot.h"

#include "game/types/RaceContextSlot.h"
#include "game/clGame.h"
#include "game/RaceContext.h"
#include "game/types/KartDriver.h"
#include "game/types/operator_new.h"

#include "game/ItemObjectManager.h"

extern "C" void ItemSpawner_TimedRemapAndSpawn(ISESlot *slot);

/* The constructor, for KartItem's ten slots. */
ISESlot::ISESlot() {
    owner = 0;
    kartIdx = 0;
    item = 0;
    active = 0;
}

/* The destructor (__dt__7ISESlotFv): the slot lets go of its item as
 * ISESlot::Deactivate does; the deleting form frees it. */
ISESlot::~ISESlot() {
    if (active != 0) {
        if (typeId != ITEM_ONARA && item != 0) {
            ItemObject_SetLaunch(item, ITEM_LAUNCH_DISCARD);
        }
        item = 0;
        active = 0;
    }
}

/*
 * ISESlot lifecycle trio @ 0x80049D78..0x80049EDC.
 *
 *   ISESlot::Init      @ 0x80049D78 (size 0xC8) -- arm a slot. Refuses if
 *       already armed. For mode 6 the slot resolves a secondary race
 *       context slot via the +0x90 link index of the slot indexed by
 *       the owner; a negative link index aborts the init. On success fills
 *       the parameter fields, resets releaseMode to 5 and raises the armed
 *       flag.
 *   ISESlot::~ISESlot @ 0x80049E40 (size 0x84) -- deleting-dtor shaped
 *       teardown: same disarm sequence as ISESlot::Deactivate (notify
 *       the bound ItemObject with byte 2 unless type 0x51), then
 *       optionally operator delete(self) when the short flag
 *       is > 0. Returns self in r3.
 *   ISESlot::ISESlot @ 0x80049EC4 (size 0x18) -- zero the pointer/flag
 *       fields.
 */

/* Literal zero is externalized to 0.0f by postprocess_sdata2. */
int ISESlot::Init(KartDriver *owner, int kartSlot, int ownerSlot, int type) {
    if (this->active == 1) {
        return 0;
    }
    this->item = 0;
    this->active = 0;
    if (kartSlot == RACESLOT_CPU_KART) {
        RaceContextSlot *slot = GetRaceContextPtr()->GetIfAlive(ownerSlot);
        int index = slot->target;
        if (index < 0) {
            return 0;
        }
        this->target = GetRaceContextPtr()->GetIfAlive(index);
    } else {
        this->target = 0;
    }
    this->owner = owner;
    this->kartIdx = ownerSlot;
    this->typeId = type;
    this->timer = 0.0f;
    this->releaseRequested = 0;
    this->releaseMode = 5;
    this->active = 1;
    this->subState = 0;
    return 1;
}

/* An active slot releases its item unless it is ITEM_ONARA, which manages its own lifetime. */
int ISESlot::Deactivate() {
    if (this->active == 0) {
        return 0;
    }
    if (this->typeId != ITEM_ONARA && this->item != 0) {
        ItemObject_SetLaunch(this->item, ITEM_LAUNCH_DISCARD);
    }
    this->item = 0;
    this->active = 0;
    return 1;
}

int ISESlot::SetItemLaunch(char val) {
    ItemObject *item;
    if (this->active == 0) {
        return 0;
    }
    item = this->item;
    if (item != 0) {
        ItemObject_SetLaunch(item, val);
    }
    return 1;
}

/* ASSUMED: the file's constants (.sdata2 0x806D26C8..0x806D26DC) are 0.0,
 * 8.0, -1.0, 1.0, 10.0. The first three are the ones of the launch step of
 * ISESlot::FrameUpdate, in its order, and they come in front of the two of
 * ItemSpawner_TimedRemapAndSpawn, the first function of the text and of the
 * exception table. So a function with the launch step was generated here
 * and left no code: nobody calls it and the linker drops it. In the original
 * this was probably the same function FrameUpdate expands; under
 * -inline noauto no single definition is both expanded and generated here
 * (tried: inline, extern inline, __inline, a prototype in front, always_inline;
 * with auto-inlining on, FrameUpdate swallows TimedRemapAndSpawn too).
 * Both use AimItem, which FrameUpdate's stack layout needs: the item gets
 * its direction by value (a word copy of vec below vec's own slot). */
/* The launch step: aim the item along the kart's heading (reversed for
 * a backward throw, releaseMode 6). */
inline void ISESlot::AimItem() {
    Vec vec;
    ISE_ScaleColumnDirectionByMagnitude(GetRaceContextPtr()->GetIfAlive(kartIdx), target, &vec,
                                        8.0f);
    if (releaseMode == 6) {
        vec.x *= -1.0f;
        vec.y *= -1.0f;
        vec.z *= -1.0f;
    }
    ItemObject_SetDirection(item, vec);
}

/*
 * ISESlot::FrameUpdate @ 0x80049B70 (size 0x154)
 * ISESlot::SetItemLaunch  @ 0x80049CC4 (size 0x48)
 */
int ISESlot::FrameUpdate() {
    if (this->active == 0) {
        return 0;
    }
    switch (this->subState) {
    case 0:
        ItemSpawner_TimedRemapAndSpawn(this);
        break;
    case 1:
        if (this->releaseRequested != 0) {
            this->timer = 0.0f;
            if (this->typeId == ITEM_HONOO_NO_MOTO) {
                if (this->item != 0) {
                    ItemObject_SetLaunch(this->item, ITEM_LAUNCH_DISCARD);
                }
                this->item = ItemObject_SpawnWithAlias(ITEM_HONOO_NO_MOTO_HIT, 0xFF);
                ItemObject_SetOwner(this->item, this->kartIdx, this->owner);
            } else {
                AimItem();
                ItemObject_SetLaunch(this->item, ITEM_LAUNCH_RELEASE);
                this->item = 0;
                this->active = 0;
                this->subState++;
            }
        }
        break;
    }
    return 1;
}

unsigned char ISESlot::IsActive() {
    return this->active;
}

int ISESlot::RequestRelease(int mode) {
    if (this->active == 0) {
        return 0;
    }
    this->releaseRequested = 1;
    this->releaseMode = mode;
    return 1;
}

/* Forward an equipment-slot command to the bound item's work bytes. */
int ISESlot::StopEffect(int idx, unsigned char value) {
    ItemObject *item;
    if (this->active == 0) {
        return 0;
    }
    item = this->item;
    if (item != 0) {
        ItemObject_SetWorkByte(item, idx, value);
    }
    return 1;
}

/* Points the held item's homing at target; not for the kart in slot 6 in
 * versus mode. */
int ISESlot::SetHomingTarget(KartDriver *target, KartDriver *kart) {
    if (!this->active) {
        return 0;
    }
    if (kart != 0 && kart->slot == RACESLOT_CPU_KART && g_gameMode == GAMEMODE_VS) {
        return 0;
    }
    if (this->item != 0) {
        ItemObject_SetHomingTarget(this->item, target);
    }
    return 1;
}

/* The item chain stands in the function: that makes it long enough (over 30
 * statements) for the compiler to keep it as a call in FrameUpdate. */
extern "C" void ItemSpawner_TimedRemapAndSpawn(ISESlot *slot) {
    int itemId;
    int result;

    slot->timer += 1.0f;
    if (slot->timer <= 10.0f) {
        return;
    }
    itemId = slot->typeId;
    result = itemId;
    if (itemId == ITEM_TRIPLE_SHELL) {
        result = ITEM_MIDORI_KOURA;
    } else if (itemId == ITEM_TRIPLE_BANANA) {
        result = ITEM_BANANA;
    } else if (itemId == ITEM_TRIPLE_KINOKO) {
        result = ITEM_DASH_KINOKO;
    } else if (itemId == ITEM_TRIPLE_PIE) {
        result = ITEM_PIE;
    } else if (itemId == ITEM_TRIPLE_TARAI) {
        result = ITEM_TARAI;
    } else if (itemId == ITEM_TRIPLE_ENMAKU) {
        result = ITEM_ENRAKU;
    } else if (itemId == ITEM_TRIPLE_TERESA) {
        result = ITEM_TERESA;
    } else if (itemId == ITEM_TRIPLE_GABYOU) {
        result = ITEM_GABYOU;
    } else if (itemId == ITEM_TRIPLE_KAKUKAKU_TIYA) {
        result = ITEM_KAKUKAKU_TIYA;
    } else if (itemId == ITEM_TRIPLE_HARISENBON) {
        result = ITEM_HARISENBON;
    } else if (itemId == ITEM_TRIPLE_RAKUGAKI_PEN) {
        result = ITEM_RAKUGAKI_PEN;
    } else if (itemId == ITEM_TRIPLE_TATUMAKI) {
        result = ITEM_TATUMAKI;
    } else if (itemId == ITEM_TRIPLE_KURO_KOURA) {
        result = ITEM_BLACK_KOURA;
    }
    slot->timer = 0.0f;
    slot->item = ItemObject_SpawnWithAlias(result, 0xFF);
    ItemObject_SetOwner(slot->item, slot->kartIdx, slot->owner);
    slot->subState++;
}

void ISESlot::Launch() {
    this->timer = 0.0f;
    if (this->typeId != ITEM_HONOO_NO_MOTO) {
        AimItem();
    }
}
