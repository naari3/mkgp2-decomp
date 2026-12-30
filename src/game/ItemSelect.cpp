/* ItemSelect: a kart's item roulette. */
/* Item roulette state of a kart: cancel a pending drop, hand over an item
 * (or queue it while one is held), and start a roulette spin. */
#include "game/SoundIds.h"
#include "game/ItemSelectChildSprite.h"
#include "game/types/StrPcb.h"
#include "game/KartItem.h"
#include "game/types/clCarObject.h"
#include "game/GameIds.h"
#include "game/types/KartDriver.h"
#include "game/clGame.h"
#include "game/types/BackupData.h"
#include "game/types/operator_new.h"
#include "game/RaceSound.h"
#include "game/StrPcbDevice.h"
#include "game/types/ItemSelect.h"

/* The item a multi-item box gives for 1, 2 or 3 pieces, one row per
 * ITEM_TRIPLE_* box in id order: [box - ITEM_TRIPLE_SHELL][count - 1]. */
int g_multiItemByCount[13][3] = {
    { ITEM_MIDORI_KOURA, ITEM_MIDORI_KOURA_X2, ITEM_MIDORI_KOURA_X3 },
    { ITEM_BANANA, ITEM_BANANA_X2, ITEM_BANANA_X3 },
    { ITEM_DASH_KINOKO, ITEM_DASH_KINOKO_X2, ITEM_DASH_KINOKO_X3 },
    { ITEM_PIE, ITEM_PIE_X2, ITEM_PIE_X3 },
    { ITEM_TARAI, ITEM_TARAI_X2, ITEM_TARAI_X3 },
    { ITEM_ENRAKU, ITEM_ENRAKU_X2, ITEM_ENRAKU_X3 },
    { ITEM_TERESA, ITEM_TERESA_X2, ITEM_TERESA_X3 },
    { ITEM_GABYOU, ITEM_GABYOU_X2, ITEM_GABYOU_X3 },
    { ITEM_KAKUKAKU_TIYA, ITEM_KAKUKAKU_TIYA_X2, ITEM_KAKUKAKU_TIYA_X3 },
    { ITEM_HARISENBON, ITEM_HARISENBON_X2, ITEM_HARISENBON_X3 },
    { ITEM_RAKUGAKI_PEN, ITEM_RAKUGAKI_PEN_X2, ITEM_RAKUGAKI_PEN_X3 },
    { ITEM_TATUMAKI_HIT, ITEM_TATUMAKI_HIT_X2, ITEM_TATUMAKI_HIT_X3 }, /* 0x4F: the hit form, where the other rows hold the item itself */
    { ITEM_BLACK_KOURA, ITEM_BLACK_KOURA_X2, ITEM_BLACK_KOURA_X3 }
};

static void ClearLights() {
    if (g_backupData.panel.itemButtonBlue == 1) {
        StrPcb_GetInstance()->ClearStatusBits(STRPCB_LAMP_BLUE);
    }
    if (g_backupData.panel.itemButtonRed == 1) {
        StrPcb_GetInstance()->ClearStatusBits(STRPCB_LAMP_RED);
    }
}

/* Ends the blinking and puts a player's item button lights out. */
inline void ItemSelect::StopBlinking() {
    blinkFrames = 0;
    if (isPlayer == 1) {
        ClearLights();
    }
}

/* An empty selector for kart (its 4 or 6 slots by the item choice mode, the
 * given item's included, cleared) and its HUD; the player's also turns the item
 * lights off. */
ItemSelect::ItemSelect(int kart, int player) : kart(kart) {
    for (int i = 0; i < ItemSelect_SlotCount() + 1; i++) {
        slots[i].itemId = 0;
    }
    slot = -1;
    lastSlot = -1;
    result = -1;
    timer = 0;
    unused68 = 0;
    usesLeft = 0;
    stopSoundDue = 1;
    spinning = 0;
    unused74 = 0;
    queuedItem = -1;
    hud = new ItemSelectChildSprite(player);
    isPlayer = player;
    StopBlinking();
}

ItemSelect::~ItemSelect() {
    delete hud;
    hud = 0;
    StopBlinking();
}

/* Sets isPlayer; a player's roulette that is reset first stops blinking
 * and clears the cabinet's item button lights (StrPcb). */
void ItemSelect::Reset(unsigned char newValue) {
    if (isPlayer == 1) {
        StopBlinking();
    }
    isPlayer = newValue;
}

/* Puts the item in the first empty slot. Returns 0 when all are taken. */
int ItemSelect::AddSlotItem(int itemId, int uses) {
    for (int i = 0; i < ItemSelect_SlotCount() + 1; i++) {
        if (slots[i].itemId == 0) {
            slots[i].itemId = itemId;
            slots[i].uses = uses;
            return 1;
        }
    }
    return 0;
}

/* The item in a slot. Original slip: the range check can never fail, as it asks
 * for an idx that is negative and past the last slot (original_bugs.md). */
int ItemSelect::GetSlotItemId(int idx) {
    if (idx <= -1) {
        int maxSlot = ItemSelect_SlotCount();
        if (maxSlot + 1 <= idx) {
            return -1;
        }
    }
    return slots[idx].itemId;
}

inline unsigned char ItemSelect::IsBusy(KartDriver *kart) {
    if (kart->GetCurrentItemId() != -1) {
        return 1;
    }
    if (timer != 0) {
        return 1;
    }
    return 0;
}

/* Lights the lamps of the item buttons the cabinet uses (the ITEM BUTTON
 * setting: blue, red or both). */
static void SetLights() {
    if (g_backupData.panel.itemButtonBlue == 1) {
        StrPcb_GetInstance()->SetStatusBits(STRPCB_LAMP_BLUE, 0);
    }
    if (g_backupData.panel.itemButtonRed == 1) {
        StrPcb_GetInstance()->SetStatusBits(STRPCB_LAMP_RED, 0);
    }
}

/* The item whose picture shows count uses of a triple item; any other item is
 * its own picture. */
static int MultiItemIcon(int item, int count) {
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
    return item;
}

/* The uses an item from the roulette comes with. */
static int UsesOf(int item) {
    switch (item) {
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
        return 3;
    default:
        return 1;
    }
}

/* One use of item in the given-item slot, three of a triple item. */
inline void ItemSelect::PutGivenItem(int item) {
    slots[ITEMSLOT_GIVEN].itemId = item;
    slots[ITEMSLOT_GIVEN].uses = 1;
    slot = ITEMSLOT_GIVEN;
    lastSlot = ITEMSLOT_GIVEN;
    timer = 1;
    stopSoundDue = 1;
    usesLeft = 1;
    switch (slots[ITEMSLOT_GIVEN].itemId) {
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
        usesLeft = 3;
        break;
    }
}

/* Puts item in the given-item slot unless the kart is busy: one use, or
 * three for a triple item. */
inline void ItemSelect::GiveItem(clCarObject *car, int item) {
    if (IsBusy(car->GetDriver()) == 1) {
        return;
    }
    PutGivenItem(item);
}

/* Uses the slot's item if it has uses left and the car can use it, and blinks
 * the display and the lights for 30 frames. Returns whether it was used. */
inline unsigned char ItemSelect::UseItem(clCarObject *car, int slot, float value) {
    if (slots[slot].uses <= 0) {
        return 0;
    }
    if (!car->UseItem(slots[slot].itemId, value)) {
        return 0;
    }
    blinkFrames = 30;
    visible = 1;
    return 1;
}

/* The button stops the roulette; on the other cabinet the host does. */
inline void ItemSelect::StopSpin(unsigned int buttons) {
    if (g_gameMode != GAMEMODE_VS || g_isCommHost != 0) {
        if (timer > 1 && spinning && Input_IsItemButtonPressed(buttons)) {
            lastSlot = (timer / 3) % ItemSelect_SlotCount();
            result = lastSlot;
            timer = 1;
            spinning = 0;
        }
    } else if (result >= 0) {
        lastSlot = result;
        timer = 1;
        spinning = 0;
    }
}

/* Blinks the display and the lights after an item was used or cancelled. */
inline void ItemSelect::TickBlink() {
    if (blinkFrames > 0) {
        blinkFrames--;
        if (!(blinkFrames & 1)) {
            visible = 1;
        } else {
            visible = 0;
        }
        if (blinkFrames <= 0) {
            StopBlinking();
        } else if (isPlayer != 0) {
            if (visible == 1) {
                SetLights();
            } else {
                ClearLights();
            }
        }
    }
}

/* The kart's item roulette each frame. A queued item is given once the
 * kart is free; the item lamps blink for a while after a use. While the
 * roulette spins (timer), the item button stops it on the slot shown (in
 * VS only the host decides; the others take its result); when the timer
 * reaches 0 the kart takes that slot's item with the stop sound and its
 * voice, and the HUD shows it with its uses. With no roulette running, the
 * item button uses the item (not in the air) and counts a use; the last
 * use empties the slot. */
void ItemSelect::Update(clCarObject *car, int unused, unsigned int buttons, unsigned char active,
                               float value) {
    KartDriver *kart = car->GetDriver();
    if (queuedItem >= 0 && !IsBusy(car->GetDriver())) {
        GiveItem(car, queuedItem);
        queuedItem = -1;
    }
    TickBlink();
    if (hud) {
        hud->Update(active);
    }
    if (timer > 0) {
        StopSpin(buttons);
        if (--timer == 0) {
            slot = lastSlot;
            if (usesLeft == ITEMSELECT_USES_PENDING) {
                usesLeft = UsesOf(slots[slot].itemId);
            }
            if (kart->EquipItem(slots[slot].itemId) == 1) {
                StopBlinking();
                visible = 1;
                if (isPlayer == 1) {
                    SetLights();
                }
                car->PlayItemDecidedVoice();
            } else {
                timer = 1;
            }
            if (hud) {
                hud->OnItemDecided();
                hud->SetItem(MultiItemIcon(slots[slot].itemId, usesLeft), 0);
            }
            if (isPlayer && stopSoundDue) {
                SoundMgr_Stop(SE_ROULETTE_SPIN);
                SoundMgr_PlaySE(SE_ROULETTE_STOP);
                stopSoundDue = 0;
            }
            spinning = 0;
        } else {
            int slot = (timer / 3) % ItemSelect_SlotCount();
            if (hud) {
                hud->SetItem(MultiItemIcon(slots[slot].itemId, 3), 0);
            }
        }
    } else {
        result = -1;
        if (car->IsJumping() != 1 && slot >= 0 && Input_IsItemButtonPressed(buttons)) {
            if (UseItem(car, slot, value) == 1) {
                usesLeft--;
                if (usesLeft <= 0) {
                    slot = -1;
                    if (hud) {
                        hud->SetItem(-1, 0);
                    }
                } else {
                    timer = 1;
                }
            }
        }
    }
}

void ItemSelect::DrawHud() {
    if (hud != 0) {
        hud->Draw();
    }
}

/* Original slip: % 3 even with five choices (original_bugs.md). */
inline void ItemSelect::RollSlot() {
    slot = ItemRoulette_TickAndGetCounter() % 3;
    if (slot == lastSlot) {
        slot = (slot + 1) % 3;
    }
}

/* Starts the item roulette; -1 while an item is held, queued or still
 * rolling. In versus the host rolls the slot and the other cabinet takes
 * hostSlot (the host's slot + 1; 0: not received yet). */
int ItemSelect::StartRouletteSpin(KartDriver *kart, int unused, int hostSlot) {
    if (queuedItem != -1) {
        return -1;
    }
    if (usesLeft != 0) {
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
            slot = hostSlot - 1;
        } else {
            return -1;
        }
    } else {
        RollSlot();
    }
    lastSlot = slot;
    result = -1;
    timer = 120;
    if (hud != 0) {
        hud->OnRouletteStart();
    }
    if (isPlayer != 0) {
        SoundMgr_PlaySE(SE_ROULETTE_SPIN);
    }
    usesLeft = ITEMSELECT_USES_PENDING;
    stopSoundDue = 1;
    spinning = 1;
    return slot;
}

/* GiveItem for a kart: 1 when given. A busy kart that holds the tongue
 * (ITEM_BERO, or its alias 239) keeps item queued instead when queue is 1
 * and nothing is queued yet. */
unsigned char ItemSelect::GiveItemOrQueueDrop(KartDriver *kart, int item, unsigned char queue) {
    if (IsBusy(kart) == 1) {
        if (queue == 1 && queuedItem == -1) {
            if (kart->GetCurrentItemId() == ITEM_BERO || kart->GetCurrentItemId() == ITEM_BERO_ALIAS) {
                queuedItem = item;
            }
        }
        return 0;
    }
    PutGivenItem(item);
    return 1;
}

/* Empties the item slot (and the queued item), puts the kart's hands down
 * and blinks the item display for 30 frames; 0 when the slot was empty. */
unsigned char ItemSelect::CancelItem(KartDriver *kart) {
    if (slot == -1) {
        return 0;
    }
    slot = -1;
    queuedItem = -1;
    usesLeft = 0;
    timer = 0;
    if (hud != 0) {
        hud->SetItem(-1, 0);
    }
    kart->ResetHoldPose();
    blinkFrames = 30;
    visible = 1;
    return 1;
}
