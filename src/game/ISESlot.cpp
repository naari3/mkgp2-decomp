#include "game/ISESlot.h"
#include "game/ItemObjectAccess.h"
#include "game/GameIds.h"
#include "game/types/ISESlot.h"

#include "game/types/RaceContextSlot.h"
#include "game/clGame.h"
#include "game/RaceContext.h"
#include "game/types/KartDriver.h"
#include "game/MemoryManager_Alloc.h"
#include "game/types/clCarObject.h"
#include "game/types/ShadowBillboard.h"

extern "C" {
struct ItemObject *ItemObject_SpawnWithAlias(int id, int alias);
int ISE_ScaleColumnDirectionByMagnitude(RaceContextSlot *slot, RaceContextSlot *target,
                                        Vec *out, float magnitude);
void FinalLapCoinJump_SetEnable(ShadowBillboard *sb, int enabled);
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
 * a backward throw, state 6). */
static inline void AimItem(ISESlot *self) {
    Vec vec;
    ISE_ScaleColumnDirectionByMagnitude(
        RaceContextSlot_GetIfAlive(GetRaceContextPtr(), self->kartIdx),
        self->target, &vec, 8.0f);
    if (self->state == 6) {
        vec.x *= -1.0f;
        vec.y *= -1.0f;
        vec.z *= -1.0f;
    }
    ItemObject_SetDirection(self->item, vec);
}

void ISESlot::Launch() {
    this->timer = 0.0f;
    if (this->typeId != ITEM_HONOO_NO_MOTO) {
        AimItem(this);
    }
}

static inline int remap_item(int id) {
    int result = id;

    if (id == ITEM_TRIPLE_SHELL) {
        result = ITEM_MIDORI_KOURA;
    } else if (id == ITEM_TRIPLE_BANANA) {
        result = ITEM_BANANA;
    } else if (id == ITEM_TRIPLE_KINOKO) {
        result = ITEM_DASH_KINOKO;
    } else if (id == ITEM_TRIPLE_PIE) {
        result = ITEM_PIE;
    } else if (id == ITEM_TRIPLE_TARAI) {
        result = ITEM_TARAI;
    } else if (id == ITEM_TRIPLE_ENMAKU) {
        result = ITEM_ENRAKU;
    } else if (id == ITEM_TRIPLE_TERESA) {
        result = ITEM_TERESA;
    } else if (id == ITEM_TRIPLE_GABYOU) {
        result = ITEM_GABYOU;
    } else if (id == ITEM_TRIPLE_KAKUKAKU_TIYA) {
        result = ITEM_KAKUKAKU_TIYA;
    } else if (id == ITEM_TRIPLE_HARISENBON) {
        result = ITEM_HARISENBON;
    } else if (id == ITEM_TRIPLE_RAKUGAKI_PEN) {
        result = ITEM_RAKUGAKI_PEN;
    } else if (id == ITEM_TRIPLE_TATUMAKI) {
        result = ITEM_TATUMAKI;
    } else if (id == ITEM_TRIPLE_KURO_KOURA) {
        result = ITEM_BLACK_KOURA;
    }
    return result;
}

/* The unit is built with -inline noauto (configure.py): only functions
 * declared inline (remap_item) are expanded, so ISESlot::FrameUpdate keeps
 * its call to this one. */
extern "C" void ItemSpawner_TimedRemapAndSpawn(ISESlot *slot) {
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
        ItemObject_SetOwner(slot->item, slot->kartIdx, slot->owner);
        slot->subState++;
    }
}


int ISESlot::TickIfActiveNotBattle6(KartDriver *target, KartDriver *kart) {
    if (!this->active) {
        return 0;
    }
    if (kart != 0 && kart->slot == 6 && g_gameMode == GAMEMODE_VS) {
        return 0;
    }
    if (this->item != 0) {
        ItemObject_SetHomingTarget(this->item, target);
    }
    return 1;
}

/* Forward an equipment-slot command to the bound item's work bytes. */

int ISESlot::StopEffect(int idx, unsigned char value) {
    struct ItemObject *item;
    if (this->active == 0) {
        return 0;
    }
    item = this->item;
    if (item != 0) {
        ItemObject_SetWorkByte(item, idx, value);
    }
    return 1;
}


int ISESlot::StartCleanup(int mode) {
    if (this->active == 0) {
        return 0;
    }
    this->pending = 1;
    this->state = mode;
    return 1;
}

unsigned char ISESlot::IsActive() {
    return this->active;
}

/*
 * ISESlot::FrameUpdate @ 0x80049B70 (size 0x154)
 * ISESlot::SetItemLaunch  @ 0x80049CC4 (size 0x48)
 *
 * Two adjacent single-fn reversed-extab groups merged into one TU
 * (extab 0x800068A0..0x800068B0, extabindex 0x8002015C..0x80020174,
 * .text 0x80049B70..0x80049D0C). Built with CW 1.3.2 +
 * `-Cpp_exceptions on` so both extab/extabindex pairs are auto-emitted.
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
        if (this->pending != 0) {
            this->timer = 0.0f;
            if (this->typeId == ITEM_HONOO_NO_MOTO) {
                if (this->item != 0) {
                    ItemObject_SetLaunch(this->item, 2);
                }
                this->item = ItemObject_SpawnWithAlias(0x45, 0xFF);
                ItemObject_SetOwner(this->item, this->kartIdx, this->owner);
            } else {
                AimItem(this);
                ItemObject_SetLaunch(this->item, 1);
                this->item = 0;
                this->active = 0;
                this->subState += 1;
            }
        }
        break;
    }
    return 1;
}

int ISESlot::SetItemLaunch(char val) {
    struct ItemObject *item;
    if (this->active == 0) {
        return 0;
    }
    item = this->item;
    if (item != 0) {
        ItemObject_SetLaunch(item, val);
    }
    return 1;
}

/* An active slot releases its item unless kind 0x51 manages its own lifetime. */

int ISESlot::Deactivate() {
    if (this->active == 0) {
        return 0;
    }
    if (this->typeId != ITEM_ONARA && this->item != 0) {
        ItemObject_SetLaunch(this->item, 2);
    }
    this->item = 0;
    this->active = 0;
    return 1;
}

/*
 * ISESlot lifecycle trio @ 0x80049D78..0x80049EDC.
 *
 *   ISESlot::Init      @ 0x80049D78 (size 0xC8) -- arm a slot. Refuses if
 *       already armed. For mode 6 the slot resolves a secondary race
 *       context slot via the +0x90 link index of the slot indexed by
 *       the owner; a negative link index aborts the init. On success fills
 *       the parameter fields, resets state to 5 and raises the armed
 *       flag.
 *   ISESlot_Dtor      @ 0x80049E40 (size 0x84) -- deleting-dtor shaped
 *       teardown: same disarm sequence as ISESlot::Deactivate (notify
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

/* Literal zero is externalized to 0.0f by postprocess_sdata2. */
int ISESlot::Init(struct KartDriver *owner, int mode, int ownerSlot, int type) {
    if (this->active == 1) {
        return 0;
    }
    this->item = 0;
    this->active = 0;
    if (mode == 6) {
        RaceContextSlot *slot = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), ownerSlot);
        int index = slot->target;
        if (index < 0) {
            return 0;
        }
        this->target = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), index);
    } else {
        this->target = 0;
    }
    this->owner = owner;
    this->kartIdx = ownerSlot;
    this->typeId = type;
    this->timer = 0.0f;
    this->pending = 0;
    this->state = 5;
    this->active = 1;
    this->subState = 0;
    return 1;
}

/* The destructor (__dt__7ISESlotFv): the slot lets go of its item as
 * ISESlot::Deactivate does; the deleting form frees it. */
ISESlot::~ISESlot() {
    if (active != 0) {
        if (typeId != ITEM_ONARA && item != 0) {
            ItemObject_SetLaunch(item, 2);
        }
        item = 0;
        active = 0;
    }
}

/* The constructor (ISESlot_Construct), for KartItem's ten slots. */
ISESlot::ISESlot() {
    owner = 0;
    kartIdx = 0;
    item = 0;
    active = 0;
}

/* The final-lap coin jump on the player's kart: the camera shows it every
 * other call while it is armed. (camera.p, not camera.get(): a call to an
 * inline member moves this function after CoinJumpFlasher_SetArmed.) */
extern "C" void CoinJumpFlasher_Toggle(clCarObject *self) {
    if (self->isPlayer != 0) {
        if (self->coinJumpEnabled == 1) {
            self->coinJumpEnabled = 0;
        } else {
            self->coinJumpEnabled = 1;
        }
        FinalLapCoinJump_SetEnable((ShadowBillboard *)self->camera.p, self->coinJumpEnabled);
    }
}

extern "C" void CoinJumpFlasher_SetArmed(clCarObject *self, unsigned char armed) {
    self->isPlayer = armed;
}
