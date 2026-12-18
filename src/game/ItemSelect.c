/* ItemSelect, 0x8006012C..0x80061054: a kart's item roulette (three split
 * units joined; they still use three views of the object: ItemSelectView,
 * PickupState and raw offsets). */
/* Item roulette state of a kart: cancel a pending drop, hand over an item
 * (or queue it while one is held), and start a roulette spin. */
#include "game/ItemBoxProcessPickupPrivate.h"
#include "game/types/ItemSelectView.h"
typedef ItemSelectView ItemSelect;

#include "game/types/KartDriver.h"

extern int g_gameMode;
extern unsigned char g_isCommHost;
extern int BattleRoulette_TickAndGetCounter(void);
extern void KartItem_CancelAndQueueDefault(KartDriver *kart);
extern void ItemSelectChildSprite_OnRouletteStart(void *hud);
extern void ItemSelectChildSprite_SetItem(void *hud, int a, int b);

static inline unsigned char ItemSelect_IsBusy(ItemSelect *self, KartDriver *kart)
{
    if (KartMovement_GetCurrentItemId(kart) != -1) {
        return 1;
    }
    if (self->timer != 0) {
        return 1;
    }
    return 0;
}

static inline void ItemSelect_RollSlot(ItemSelect *self)
{
    self->slot = BattleRoulette_TickAndGetCounter() % 3;
    if (self->slot == self->lastSlot) {
        self->slot = (self->slot + 1) % 3;
    }
}

int ItemSelect_OnDropAllCancel(ItemSelect *self, KartDriver *kart)
{
    if (self->slot == -1) {
        return 0;
    }
    self->slot = -1;
    self->queuedItem = -1;
    self->state = 0;
    self->timer = 0;
    if (self->hud != 0) {
        ItemSelectChildSprite_SetItem(self->hud, -1, 0);
    }
    KartItem_CancelAndQueueDefault(kart);
    self->cooldown = 0x1e;
    self->dropped = 1;
    return 1;
}

int ItemSelect_GiveItemOrQueueDrop(ItemSelect *self, KartDriver *kart, int item, unsigned char queue)
{
    if (ItemSelect_IsBusy(self, kart) == 1) {
        if (queue == 1 && self->queuedItem == -1) {
            if (KartMovement_GetCurrentItemId(kart) == 0x7a || KartMovement_GetCurrentItemId(kart) == 0xef) {
                self->queuedItem = item;
            }
        }
        return 0;
    }
    self->itemId = item;
    self->hasItem = 1;
    self->slot = 3;
    self->lastSlot = 3;
    self->timer = 1;
    self->active = 1;
    self->state = 1;
    switch (self->itemId) {
    case 0x7b:
    case 0x7c:
    case 0x7d:
    case 0x7e:
    case 0x7f:
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x83:
    case 0x84:
    case 0x85:
    case 0x86:
    case 0x87:
        self->state = 3;
        break;
    }
    return 1;
}

int ItemSelect_StartRouletteSpin(ItemSelect *self, KartDriver *kart, int unused, int forced)
{
    if (self->queuedItem != -1) {
        return -1;
    }
    if (self->state != 0) {
        return -1;
    }
    if (ItemSelect_IsBusy(self, kart) == 1) {
        return -1;
    }
    if (kart->noItems == 1) {
        return -1;
    }
    if (g_gameMode == 2) {
        if (g_isCommHost == 1) {
            ItemSelect_RollSlot(self);
        } else if (forced > 0) {
            self->slot = forced - 1;
        } else {
            return -1;
        }
    } else {
        ItemSelect_RollSlot(self);
    }
    self->lastSlot = self->slot;
    self->result = -1;
    self->timer = 0x78;
    if (self->hud != 0) {
        ItemSelectChildSprite_OnRouletteStart(self->hud);
    }
    if (self->playSE != 0) {
        SoundMgr_PlaySE(0x4d);
    }
    self->state = -2;
    self->active = 1;
    self->spinning = 1;
    return self->slot;
}

extern void ItemSelectChildSprite_Draw(void *);

void ItemSelect_DrawUIHelperIfActive(ItemSelect *self)
{
    if (self->hud != 0) {
        ItemSelectChildSprite_Draw(self->hud);
    }
}

#pragma push
#pragma use_lmw_stmw on
/* Queued pickups, selection, HUD feedback and item use.
 * The two switches intentionally retain the per-item presentation mapping. */

static inline unsigned char IsBusy(PickupState *self, void *car) {
    if (KartMovement_GetCurrentItemId(CarObject_GetRenderObj(car)) != -1) return 1;
    if (self->timer != 0) return 1;
    return 0;
}
static inline void ClearLights(void) {
    if (g_backupData.itemButton2000 == 1) StrPcb_ClearStatusBits(StrPcb_GetInstance(), 4);
    if (g_backupData.itemButton400 == 1) StrPcb_ClearStatusBits(StrPcb_GetInstance(), 8);
}
static inline void SetLights(void) {
    if (g_backupData.itemButton2000 == 1) StrPcb_SetStatusBits(StrPcb_GetInstance(), 4, 0);
    if (g_backupData.itemButton400 == 1) StrPcb_SetStatusBits(StrPcb_GetInstance(), 8, 0);
}
static inline void GiveItem(PickupState *self, void *car, int item) {
    if (IsBusy(self, car) == 1) return;
    self->slots[3].itemId = item;
    self->slots[4].uses = 1;
    self->slot = 3;
    self->lastSlot = 3;
    self->timer = 1;
    self->active = 1;
    self->state = 1;
    switch (self->slots[3].itemId) {
    case 0x7b: case 0x7c: case 0x7d: case 0x7e: case 0x7f: case 0x80:
    case 0x81: case 0x82: case 0x83: case 0x84: case 0x85: case 0x86: case 0x87:
        self->state = 3; break;
    }
}
static inline unsigned char UseItem(PickupState *self, void *car, int slot, float value) {
    if (self->slots[slot+1].uses <= 0) return 0;
    if (!ItemUse_Gateway(car, self->slots[slot].itemId, value)) return 0;
    self->cooldown = 30;
    self->visible = 1;
    return 1;
}

void ItemBox_ProcessPickup(PickupState *self, void *car, int unused, void *input, int frame, float value) {
    void *kart = CarObject_GetRenderObj(car);
    if (self->queuedItem >= 0 && !IsBusy(self, car)) {
        GiveItem(self, car, self->queuedItem);
        self->queuedItem = -1;
    }
    if (self->cooldown > 0) {
        self->cooldown--;
        if (!(self->cooldown & 1)) self->visible = 1;
        else self->visible = 0;
        if (self->cooldown <= 0) {
            self->cooldown = 0;
            if (self->playSE == 1) ClearLights();
        } else if (self->playSE != 0) {
            if (self->visible == 1) SetLights();
            else ClearLights();
        }
    }
    if (self->hud) ItemSelectChildSprite_Update(self->hud, frame);
    if (self->timer > 0) {
        if (g_gameMode != 2 || g_isCommHost != 0) {
            if (self->timer > 1 && self->spinning && Input_IsItemButtonPressed(input)) {
                self->lastSlot = (self->timer / 3) % (g_itemChoiceMode == 1 ? 3 : 5);
                self->result = self->lastSlot;
                self->timer = 1;
                self->spinning = 0;
            }
        } else if (self->result >= 0) {
            self->lastSlot = self->result;
            self->timer = 1;
            self->spinning = 0;
        }
        if (--self->timer == 0) {
            int item;
            int count;
            self->slot = self->lastSlot;
            if (self->state == -2) {
                switch (self->slots[self->slot].itemId) {
                case 0x7b: case 0x7c: case 0x7d: case 0x7e: case 0x7f: case 0x80:
                case 0x81: case 0x82: case 0x83: case 0x84: case 0x85: case 0x86: case 0x87:
                    count = 3; break;
                default: count = 1; break;
                }
                self->state = count;
            }
            if (KartMovement_EquipItem(kart, self->slots[self->slot].itemId) == 1) {
                self->cooldown = 0;
                if (self->playSE == 1) ClearLights();
                self->visible = 1;
                if (self->playSE == 1) SetLights();
                KartItem_PlaySE_0x09(car);
            } else self->timer = 1;
            if (self->hud) {
                ItemSelectChildSprite_OnItemDecided(self->hud);
                item = self->slots[self->slot].itemId;
                count = self->state;
                switch (item) {
                case 0x7b: item = g_multiItemByCount[count + -1]; break;
                case 0x7c: item = g_multiItemByCount[count + 2]; break;
                case 0x7d: item = g_multiItemByCount[count + 5]; break;
                case 0x7e: item = g_multiItemByCount[count + 8]; break;
                case 0x7f: item = g_multiItemByCount[count + 11]; break;
                case 0x80: item = g_multiItemByCount[count + 14]; break;
                case 0x81: item = g_multiItemByCount[count + 17]; break;
                case 0x82: item = g_multiItemByCount[count + 20]; break;
                case 0x83: item = g_multiItemByCount[count + 23]; break;
                case 0x84: item = g_multiItemByCount[count + 26]; break;
                case 0x85: item = g_multiItemByCount[count + 29]; break;
                case 0x86: item = g_multiItemByCount[count + 32]; break;
                case 0x87: item = g_multiItemByCount[count + 35]; break;
                }
                ItemSelectChildSprite_SetItem(self->hud, item, 0);
            }
            if (self->playSE && self->active) {
                SoundMgr_Stop(0x4d);
                SoundMgr_PlaySE(0x4e);
                self->active = 0;
            }
            self->spinning = 0;
        } else {
            int slot = (self->timer / 3) % (g_itemChoiceMode == 1 ? 3 : 5);
            if (self->hud) {
                int item = self->slots[slot].itemId;
                switch (item) {
                case 0x7b: item = g_multiItemByCount[2]; break;
                case 0x7c: item = g_multiItemByCount[5]; break;
                case 0x7d: item = g_multiItemByCount[8]; break;
                case 0x7e: item = g_multiItemByCount[11]; break;
                case 0x7f: item = g_multiItemByCount[14]; break;
                case 0x80: item = g_multiItemByCount[17]; break;
                case 0x81: item = g_multiItemByCount[20]; break;
                case 0x82: item = g_multiItemByCount[23]; break;
                case 0x83: item = g_multiItemByCount[26]; break;
                case 0x84: item = g_multiItemByCount[29]; break;
                case 0x85: item = g_multiItemByCount[32]; break;
                case 0x86: item = g_multiItemByCount[35]; break;
                case 0x87: item = g_multiItemByCount[38]; break;
                }
                ItemSelectChildSprite_SetItem(self->hud, item, 0);
            }
        }
    } else {
        self->result = -1;
        if (KartItem_GetCarObjectState_2bc(car) != 1 && self->slot >= 0 && Input_IsItemButtonPressed(input)) {
            if (UseItem(self, car, self->slot, value) == 1) {
                self->state--;
                if (self->state <= 0) {
                    self->slot = -1;
                    if (self->hud) ItemSelectChildSprite_SetItem(self->hud, -1, 0);
                } else self->timer = 1;
            }
        }
    }
}
#pragma pop

#include "game/types/c_region.h"
C_REGION_BEGIN
/*
 * game/ItemSelect.c
 *
 * Player-side item-selection state: slot table helpers + lifecycle.
 *
 * Slot table (used by ItemSelect_GetSlotItemId, ItemSelect_AddSlotItem,
 * ItemSelect_Init):
 *
 *   struct SlotEntry {   // 8 bytes
 *       int pad_0;     // +0x0  (unread in helpers; written by AddSlotItem
 *                        //         via next entry's "slot8")
 *       int itemId;      // +0x4  (compared / written)
 *   };
 *
 * The number of usable slots depends on a global mode flag at
 * g_itemChoiceMode (sdata): when == 1, the loop bound is 4 (maxSlot=3);
 * otherwise the loop bound is 6 (maxSlot=5).
 *
 * Field offsets in the wider ItemSelect state object (the `self` arg of
 * Reset/Dtor/Init):
 *   +0x00     vtable / first slot entry
 *   +0x04..0x50  SlotEntry[N] (N=4 or 6, see above)
 *   +0x54..0x60  three -1 sentinels + three zero words (init-cleared block)
 *   +0x60     byte_0x60 (init to 0)
 *   +0x61     byte_0x61 (init to 1)
 *   +0x64..0x6C  three zero words
 *   +0x70     word_0x70 (init to -1)
 *   +0x74     word_0x74 (init to 0)
 *   +0x78     child object pointer (Alloc(0x44) result; freed in Dtor)
 *   +0x7C     mode byte (mirrors Init `mode` arg; controls PCB-sync side effects)
 *   +0x80     word_0x80 (init to 0; zeroed in Reset/Dtor on state==1)
 *
 * PCB-sync side effect (when self->mode == 1): if the corresponding
 * debounce-enable flag (g_backupData+0x44 or +0x45) is 1, clear the
 * matching status bit (4 for slot44, 8 for slot45) on the StrPcb
 * singleton (StrPcb_GetInstance = StrPcb_GetInstance, StrPcb_ClearStatusBits =
 * StrPcb_ClearStatusBits).
 *
 * The TU is wired as `extab_padding=b"\x00\x00"` + `extra_cflags=
 * ["-Cpp_exceptions on"]` because ItemSelect_Reset/Dtor/Init each have a
 * target extab/extabindex entry (Saved-GPR-range r30-r31 / r29-r31).
 * All three tables are compiler-generated. Init uses a C++ island and
 * a genuine child new expression, with TU-local symbol bridges for the
 * observed constructor and allocator ABI. Its DELETEPOINTER action
 * covers constructor failure without manually encoding exception data.
 *
 * Function addresses / sizes (verified vs target asm):
 *   ItemSelect_GetSlotItemId @ 0x80060D40 (size 0x40)  no extab
 *   ItemSelect_AddSlotItem   @ 0x80060D80 (size 0x64)  no extab
 *   ItemSelect_Reset         @ 0x80060DE4 (size 0x98)  extab @0x80007DE8 (8B)
 *   ItemSelect_Dtor          @ 0x80060E7C (size 0xB0)  extab @0x80007DF0 (8B)
 *   ItemSelect_Init          @ 0x80060F2C (size 0x128) extab @0x80007DF8 (0x18B)
 */

typedef struct SlotEntry {
    int pad_0;
    int itemId;
} SlotEntry;

extern int g_itemChoiceMode;
#include "game/types/BackupData.h"
extern BackupData g_backupData;

/* StrPcb-side helpers (renamed in Ghidra; not yet promoted in symbols.txt) */
extern void *StrPcb_GetInstance(void);
extern void StrPcb_ClearStatusBits(void *pcb, int mask);

/* Heap / child-object helpers */
extern void *Alloc(int size);
extern void __dt__21ItemSelectChildSpriteFv(void *child, int flag);   /* child-obj free */
extern void __ct__21ItemSelectChildSpriteFi(void *child, int mode);   /* child-obj init  */
extern void MemoryManager_TimedFree(void *self);            /* MemoryManager_TimedFree */

/* Init retains the ordinary three-argument C ABI. */
void *ItemSelect_Init(void *self, void *vtable, int mode);


int ItemSelect_GetSlotItemId(SlotEntry *arr, int idx) {
    int maxSlot;
    if (idx <= -1) {
        maxSlot = (g_itemChoiceMode == 1) ? 3 : 5;
        if (maxSlot + 1 <= idx) {
            return -1;
        }
    }
    return arr[idx].itemId;
}

int ItemSelect_AddSlotItem(SlotEntry *arr, int itemId, int slot8) {
    SlotEntry *cursor = arr;
    int mode = g_itemChoiceMode;
    int i = 0;
    while (i < ((mode == 1) ? 3 : 5) + 1) {
        if (cursor->itemId == 0) {
            arr[i].itemId = itemId;
            (&arr[i].itemId)[1] = slot8;
            return 1;
        }
        cursor++;
        i++;
    }
    return 0;
}


void ItemSelect_Reset(unsigned char *self, unsigned char newValue) {
    void *pcb;
    if (self[0x7c] == 1) {
        *(int *)(self + 0x80) = 0;
        if (self[0x7c] == 1) {
            if (g_backupData.itemButton2000 == 1) {
                pcb = StrPcb_GetInstance();
                StrPcb_ClearStatusBits(pcb, 4);
            }
            if (g_backupData.itemButton400 == 1) {
                pcb = StrPcb_GetInstance();
                StrPcb_ClearStatusBits(pcb, 8);
            }
        }
    }
    self[0x7c] = newValue;
}

void *ItemSelect_Dtor(unsigned char *self, short freeSelf) {
    void *pcb;
    if (self != 0) {
        __dt__21ItemSelectChildSpriteFv(*(void **)(self + 0x78), 1);
        *(int *)(self + 0x78) = 0;
        *(int *)(self + 0x80) = 0;
        if (self[0x7c] == 1) {
            if (g_backupData.itemButton2000 == 1) {
                pcb = StrPcb_GetInstance();
                StrPcb_ClearStatusBits(pcb, 4);
            }
            if (g_backupData.itemButton400 == 1) {
                pcb = StrPcb_GetInstance();
                StrPcb_ClearStatusBits(pcb, 8);
            }
        }
        if (freeSelf > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}


/* The child constructor's observed ABI is (self, mode), and its layout
 * reaches +0x40. A real new expression supplies allocation-failure cleanup. */
C_REGION_END
#pragma cplusplus on
class ItemSelectChild {
    unsigned char storage[0x44];
public:
    ItemSelectChild(int mode);
};

extern "C" void *ItemSelect_Init(void *selfArg, void *vtable, int mode) {
    unsigned char *self = (unsigned char *)selfArg;
    SlotEntry *cursor = (SlotEntry *)self;
    int i = 0;
    *(void **)self = vtable;
    while (i < ((g_itemChoiceMode == 1) ? 3 : 5) + 1) {
        cursor->itemId = 0;
        cursor++;
        i++;
    }
    *(int *)(self + 0x54) = -1;
    *(int *)(self + 0x58) = -1;
    *(int *)(self + 0x5c) = -1;
    *(int *)(self + 0x64) = 0;
    *(int *)(self + 0x68) = 0;
    *(int *)(self + 0x6c) = 0;
    self[0x61] = 1;
    self[0x60] = 0;
    *(int *)(self + 0x74) = 0;
    *(int *)(self + 0x70) = -1;
    *(ItemSelectChild **)(self + 0x78) = new ItemSelectChild(mode);
    self[0x7c] = mode;
    *(int *)(self + 0x80) = 0;
    if (self[0x7c] == 1) {
        if (g_backupData.itemButton2000 == 1) {
            StrPcb_ClearStatusBits(StrPcb_GetInstance(), 4);
        }
        if (g_backupData.itemButton400 == 1) {
            StrPcb_ClearStatusBits(StrPcb_GetInstance(), 8);
        }
    }
    return self;
}
