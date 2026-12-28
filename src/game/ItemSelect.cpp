/* ItemSelect, 0x8006012C..0x80061054: a kart's item roulette. */
/* Item roulette state of a kart: cancel a pending drop, hand over an item
 * (or queue it while one is held), and start a roulette spin. */
#include "game/ItemSelectChildSprite.h"
#include "game/types/StrPcb.h"
#include "game/ItemSelect.h"
#include "game/KartItem.h"
#include "game/types/clCarObject.h"

extern "C" {
#include "game/ItemBoxProcessPickupPrivate.h"
#include "game/GameIds.h"

#include "game/types/KartDriver.h"

/* The item a multi-item box gives for 1, 2 or 3 pieces, one row per
 * ITEM_TRIPLE_* box in id order: [box - ITEM_TRIPLE_SHELL][count - 1]. The
 * 2- and 3-piece ids lie past the item class table and have no names yet. */
int g_multiItemByCount[13][3] = {
    { ITEM_MIDORI_KOURA, 280, 281 },
    { ITEM_BANANA, 286, 287 },
    { ITEM_DASH_KINOKO, 278, 279 },
    { ITEM_PIE, 284, 285 },
    { ITEM_TARAI, 282, 283 },
    { ITEM_ENRAKU, 288, 289 },
    { ITEM_TERESA, 290, 291 },
    { ITEM_GABYOU, 292, 293 },
    { ITEM_KAKUKAKU_TIYA, 294, 295 },
    { ITEM_HARISENBON, 296, 297 },
    { ITEM_RAKUGAKI_PEN, 298, 299 },
    { ITEM_TATUMAKI_HIT, 300, 301 }, /* 0x4F: the hit form, where the other rows hold the item itself */
    { ITEM_BLACK_KOURA, 302, 303 }
};

#include "game/clGame.h"

#include "game/types/BackupData.h"

#include "game/types/operator_new.h"

} /* extern "C" */

static inline void ClearLights() {
    if (g_backupData.panel.itemButtonBlue == 1) {
        StrPcb_GetInstance()->ClearStatusBits(4);
    }
    if (g_backupData.panel.itemButtonRed == 1) {
        StrPcb_GetInstance()->ClearStatusBits(8);
    }
}

/* An empty selector for kart (its slots, 3 or 5 by the item choice mode,
 * cleared) and its HUD; the player's also turns the item lights off. */
ItemSelect::ItemSelect(int kart, int player) : kart(kart) {
    for (int i = 0; i < ((g_itemChoiceMode == ITEMCHOICE_THREE) ? 3 : 5) + 1; i++) {
        slots[i].itemId = 0;
    }
    slot = -1;
    lastSlot = -1;
    result = -1;
    timer = 0;
    unused68 = 0;
    usesLeft = 0;
    active = 1;
    spinning = 0;
    unused74 = 0;
    queuedItem = -1;
    hud = new ItemSelectChildSprite(player);
    isPlayer = player;
    cooldown = 0;
    if (isPlayer == 1) {
        ClearLights();
    }
}

ItemSelect::~ItemSelect() {
    delete hud;
    hud = 0;
    cooldown = 0;
    if (isPlayer == 1) {
        ClearLights();
    }
}

/* Sets isPlayer; a player's roulette that is reset first stops blinking
 * and clears the cabinet's item button lights (StrPcb). */
void ItemSelect::Reset(unsigned char newValue) {
    if (this->isPlayer == 1) {
        this->cooldown = 0;
        if (this->isPlayer == 1) {
            ClearLights();
        }
    }
    this->isPlayer = newValue;
}

int ItemSelect::AddSlotItem(int itemId, int uses) {
    for (int i = 0; i < ((g_itemChoiceMode == ITEMCHOICE_THREE) ? 3 : 5) + 1; i++) {
        if (this->slots[i].itemId == 0) {
            this->slots[i].itemId = itemId;
            this->slots[i].uses = uses;
            return 1;
        }
    }
    return 0;
}

/* The slot count depends on g_itemChoiceMode: 4 slots when it is ITEMCHOICE_THREE, 6
 * otherwise. Only a negative idx is checked against it. */
int ItemSelect::GetSlotItemId(int idx) {
    int maxSlot;
    if (idx <= -1) {
        maxSlot = (g_itemChoiceMode == ITEMCHOICE_THREE) ? 3 : 5;
        if (maxSlot + 1 <= idx) {
            return -1;
        }
    }
    return this->slots[idx].itemId;
}

inline unsigned char ItemSelect::IsBusy(KartDriver *kart) {
    if (kart->GetCurrentItemId() != -1) {
        return 1;
    }
    if (this->timer != 0) {
        return 1;
    }
    return 0;
}

/* Queued pickups, selection, HUD feedback and item use.
 * The two switches intentionally retain the per-item presentation mapping. */
static inline unsigned char IsBusy(ItemSelect *self, clCarObject *car) {
    if (car->GetDriver()->GetCurrentItemId() != -1) {
        return 1;
    }
    if (self->timer != 0) {
        return 1;
    }
    return 0;
}

static inline void SetLights() {
    if (g_backupData.panel.itemButtonBlue == 1) {
        StrPcb_GetInstance()->SetStatusBits(4, 0);
    }
    if (g_backupData.panel.itemButtonRed == 1) {
        StrPcb_GetInstance()->SetStatusBits(8, 0);
    }
}

/* Puts item in the given-item slot (3) unless the kart is busy: one use, or
 * three for a triple item. */
static inline void GiveItem(ItemSelect *self, clCarObject *car, int item) {
    if (IsBusy(self, car) == 1) {
        return;
    }
    self->slots[3].itemId = item;
    self->slots[3].uses = 1;
    self->slot = 3;
    self->lastSlot = 3;
    self->timer = 1;
    self->active = 1;
    self->usesLeft = 1;
    switch (self->slots[3].itemId) {
    case ITEM_TRIPLE_SHELL:
    case ITEM_TRIPLE_BANANA:
    case ITEM_TRIPLE_KINOKO:
    case ITEM_TRIPLE_PIE:
    case ITEM_TRIPLE_TARAI:
    case ITEM_TRIPLE_ENMAKU:
    case ITEM_TRIPLE_TERESA:
    case ITEM_TRIPLE_GABYOU:
    case ITEM_TRIPLE_KAKUKAKU_TIYA:
    case ITEM_TRIPLE_HARISENBON:
    case ITEM_TRIPLE_RAKUGAKI_PEN:
    case ITEM_TRIPLE_TATUMAKI:
    case ITEM_TRIPLE_KURO_KOURA:
        self->usesLeft = 3;
        break;
    }
}

inline unsigned char ItemSelect::UseItem(clCarObject *car, int slot, float value) {
    if (slots[slot].uses <= 0) {
        return 0;
    }
    if (!car->UseItem(slots[slot].itemId, value)) {
        return 0;
    }
    cooldown = 30;
    visible = 1;
    return 1;
}

void ItemSelect::ProcessPickup(clCarObject *car, int unused, unsigned int buttons, unsigned char active,
                               float value) {
    KartDriver *kart = car->GetDriver();
    if (this->queuedItem >= 0 && !::IsBusy(this, car)) {
        GiveItem(this, car, this->queuedItem);
        this->queuedItem = -1;
    }
    if (this->cooldown > 0) {
        this->cooldown--;
        if (!(this->cooldown & 1)) {
            this->visible = 1;
        } else {
            this->visible = 0;
        }
        if (this->cooldown <= 0) {
            this->cooldown = 0;
            if (this->isPlayer == 1) {
                ClearLights();
            }
        } else if (this->isPlayer != 0) {
            if (this->visible == 1) {
                SetLights();
            } else {
                ClearLights();
            }
        }
    }
    if (this->hud) {
        this->hud->Update(active);
    }
    if (this->timer > 0) {
        if (g_gameMode != GAMEMODE_VS || g_isCommHost != 0) {
            if (this->timer > 1 && this->spinning && Input_IsItemButtonPressed(buttons)) {
                this->lastSlot = (this->timer / 3) % (g_itemChoiceMode == ITEMCHOICE_THREE ? 3 : 5);
                this->result = this->lastSlot;
                this->timer = 1;
                this->spinning = 0;
            }
        } else if (this->result >= 0) {
            this->lastSlot = this->result;
            this->timer = 1;
            this->spinning = 0;
        }
        if (--this->timer == 0) {
            int item;
            int count;
            this->slot = this->lastSlot;
            if (this->usesLeft == ITEMSELECT_USES_PENDING) {
                switch (this->slots[this->slot].itemId) {
                case ITEM_TRIPLE_SHELL:
                case ITEM_TRIPLE_BANANA:
                case ITEM_TRIPLE_KINOKO:
                case ITEM_TRIPLE_PIE:
                case ITEM_TRIPLE_TARAI:
                case ITEM_TRIPLE_ENMAKU:
                case ITEM_TRIPLE_TERESA:
                case ITEM_TRIPLE_GABYOU:
                case ITEM_TRIPLE_KAKUKAKU_TIYA:
                case ITEM_TRIPLE_HARISENBON:
                case ITEM_TRIPLE_RAKUGAKI_PEN:
                case ITEM_TRIPLE_TATUMAKI:
                case ITEM_TRIPLE_KURO_KOURA:
                    count = 3;
                    break;
                default:
                    count = 1;
                    break;
                }
                this->usesLeft = count;
            }
            if (kart->EquipItem(this->slots[this->slot].itemId) == 1) {
                this->cooldown = 0;
                if (this->isPlayer == 1) {
                    ClearLights();
                }
                this->visible = 1;
                if (this->isPlayer == 1) {
                    SetLights();
                }
                car->PlayItemDecidedVoice();
            } else {
                this->timer = 1;
            }
            if (this->hud) {
                this->hud->OnItemDecided();
                item = this->slots[this->slot].itemId;
                count = this->usesLeft;
                switch (item) {
                case ITEM_TRIPLE_SHELL:
                    item = g_multiItemByCount[0][count - 1];
                    break;
                case ITEM_TRIPLE_BANANA:
                    item = g_multiItemByCount[1][count - 1];
                    break;
                case ITEM_TRIPLE_KINOKO:
                    item = g_multiItemByCount[2][count - 1];
                    break;
                case ITEM_TRIPLE_PIE:
                    item = g_multiItemByCount[3][count - 1];
                    break;
                case ITEM_TRIPLE_TARAI:
                    item = g_multiItemByCount[4][count - 1];
                    break;
                case ITEM_TRIPLE_ENMAKU:
                    item = g_multiItemByCount[5][count - 1];
                    break;
                case ITEM_TRIPLE_TERESA:
                    item = g_multiItemByCount[6][count - 1];
                    break;
                case ITEM_TRIPLE_GABYOU:
                    item = g_multiItemByCount[7][count - 1];
                    break;
                case ITEM_TRIPLE_KAKUKAKU_TIYA:
                    item = g_multiItemByCount[8][count - 1];
                    break;
                case ITEM_TRIPLE_HARISENBON:
                    item = g_multiItemByCount[9][count - 1];
                    break;
                case ITEM_TRIPLE_RAKUGAKI_PEN:
                    item = g_multiItemByCount[10][count - 1];
                    break;
                case ITEM_TRIPLE_TATUMAKI:
                    item = g_multiItemByCount[11][count - 1];
                    break;
                case ITEM_TRIPLE_KURO_KOURA:
                    item = g_multiItemByCount[12][count - 1];
                    break;
                }
                this->hud->SetItem(item, 0);
            }
            if (this->isPlayer && this->active) {
                SoundMgr_Stop(0x4d);
                SoundMgr_PlaySE(0x4e);
                this->active = 0;
            }
            this->spinning = 0;
        } else {
            int slot = (this->timer / 3) % (g_itemChoiceMode == ITEMCHOICE_THREE ? 3 : 5);
            if (this->hud) {
                int item = this->slots[slot].itemId;
                switch (item) {
                case ITEM_TRIPLE_SHELL:
                    item = g_multiItemByCount[0][2];
                    break;
                case ITEM_TRIPLE_BANANA:
                    item = g_multiItemByCount[1][2];
                    break;
                case ITEM_TRIPLE_KINOKO:
                    item = g_multiItemByCount[2][2];
                    break;
                case ITEM_TRIPLE_PIE:
                    item = g_multiItemByCount[3][2];
                    break;
                case ITEM_TRIPLE_TARAI:
                    item = g_multiItemByCount[4][2];
                    break;
                case ITEM_TRIPLE_ENMAKU:
                    item = g_multiItemByCount[5][2];
                    break;
                case ITEM_TRIPLE_TERESA:
                    item = g_multiItemByCount[6][2];
                    break;
                case ITEM_TRIPLE_GABYOU:
                    item = g_multiItemByCount[7][2];
                    break;
                case ITEM_TRIPLE_KAKUKAKU_TIYA:
                    item = g_multiItemByCount[8][2];
                    break;
                case ITEM_TRIPLE_HARISENBON:
                    item = g_multiItemByCount[9][2];
                    break;
                case ITEM_TRIPLE_RAKUGAKI_PEN:
                    item = g_multiItemByCount[10][2];
                    break;
                case ITEM_TRIPLE_TATUMAKI:
                    item = g_multiItemByCount[11][2];
                    break;
                case ITEM_TRIPLE_KURO_KOURA:
                    item = g_multiItemByCount[12][2];
                    break;
                }
                this->hud->SetItem(item, 0);
            }
        }
    } else {
        this->result = -1;
        if (car->IsJumping() != 1 && this->slot >= 0 && Input_IsItemButtonPressed(buttons)) {
            if (UseItem(car, this->slot, value) == 1) {
                this->usesLeft--;
                if (this->usesLeft <= 0) {
                    this->slot = -1;
                    if (this->hud) {
                        this->hud->SetItem(-1, 0);
                    }
                } else {
                    this->timer = 1;
                }
            }
        }
    }
}

void ItemSelect::DrawHud() {
    if (this->hud != 0) {
        this->hud->Draw();
    }
}

inline void ItemSelect::RollSlot() {
    this->slot = BattleRoulette_TickAndGetCounter() % 3;
    if (this->slot == this->lastSlot) {
        this->slot = (this->slot + 1) % 3;
    }
}

/* Starts the item roulette; -1 while an item is held, queued or still
 * rolling. In versus the host rolls the slot and the other cabinet takes
 * hostSlot (the host's slot + 1; 0: not received yet). */
int ItemSelect::StartRouletteSpin(KartDriver *kart, int unused, int hostSlot) {
    if (this->queuedItem != -1) {
        return -1;
    }
    if (this->usesLeft != 0) {
        return -1;
    }
    if (IsBusy(kart) == 1) {
        return -1;
    }
    if (kart->noItems == 1) {
        return -1;
    }
    if (g_gameMode == GAMEMODE_VS) {
        if (g_isCommHost == 1) {
            RollSlot();
        } else if (hostSlot > 0) {
            this->slot = hostSlot - 1;
        } else {
            return -1;
        }
    } else {
        RollSlot();
    }
    this->lastSlot = this->slot;
    this->result = -1;
    this->timer = 0x78;
    if (this->hud != 0) {
        this->hud->OnRouletteStart();
    }
    if (this->isPlayer != 0) {
        SoundMgr_PlaySE(0x4d);
    }
    this->usesLeft = ITEMSELECT_USES_PENDING;
    this->active = 1;
    this->spinning = 1;
    return this->slot;
}

/* GiveItem for a kart: 1 when given. A busy kart that holds the tongue
 * (ITEM_BERO, or its alias 239) keeps item queued instead when queue is 1
 * and nothing is queued yet. */
unsigned char ItemSelect::GiveItemOrQueueDrop(KartDriver *kart, int item, unsigned char queue) {
    if (IsBusy(kart) == 1) {
        if (queue == 1 && this->queuedItem == -1) {
            if (kart->GetCurrentItemId() == ITEM_BERO || kart->GetCurrentItemId() == 0xef) {
                this->queuedItem = item;
            }
        }
        return 0;
    }
    this->slots[3].itemId = item;
    this->slots[3].uses = 1;
    this->slot = 3;
    this->lastSlot = 3;
    this->timer = 1;
    this->active = 1;
    this->usesLeft = 1;
    switch (this->slots[3].itemId) {
    case ITEM_TRIPLE_SHELL:
    case ITEM_TRIPLE_BANANA:
    case ITEM_TRIPLE_KINOKO:
    case ITEM_TRIPLE_PIE:
    case ITEM_TRIPLE_TARAI:
    case ITEM_TRIPLE_ENMAKU:
    case ITEM_TRIPLE_TERESA:
    case ITEM_TRIPLE_GABYOU:
    case ITEM_TRIPLE_KAKUKAKU_TIYA:
    case ITEM_TRIPLE_HARISENBON:
    case ITEM_TRIPLE_RAKUGAKI_PEN:
    case ITEM_TRIPLE_TATUMAKI:
    case ITEM_TRIPLE_KURO_KOURA:
        this->usesLeft = 3;
        break;
    }
    return 1;
}

/* Empties the item slot (and the queued item), puts the kart's hands down
 * and blinks the item display for 30 frames; 0 when the slot was empty. */
unsigned char ItemSelect::CancelItem(KartDriver *kart) {
    if (this->slot == -1) {
        return 0;
    }
    this->slot = -1;
    this->queuedItem = -1;
    this->usesLeft = 0;
    this->timer = 0;
    if (this->hud != 0) {
        this->hud->SetItem(-1, 0);
    }
    kart->ResetHoldPose();
    this->cooldown = 0x1e;
    this->visible = 1;
    return 1;
}
