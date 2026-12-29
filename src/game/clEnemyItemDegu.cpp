/* clEnemyItemDegu's original file, 0x801E8CB8..0x801E93AC.
 * Deferred generation requires reverse method definitions. The item-selection
 * table precedes the compiler-emitted base list and vtable in .data. */
#include "game/types/clEnemyItemInterface.h"
#include "game/GameIds.h"
#include "game/types/Vec.h"
#include "game/types/RaceContextSlot.h"
#include "game/types/KartDriver.h"
#include "game/types/size_t.h"
#include "game/types/operator_new.h"
#include "game/types/clEnemyItemDegu.h"
#include "game/clNormal3D.h"
#include "game/AIItemSlot.h"
#include "game/clGame.h"
#include "game/RaceContext.h"
#include "game/KartItem.h"
extern "C" {
int g_deguItemIndex;
#include <dolphin/mtx.h>
}
static int g_deguItemCooldownSecs[10] = {6, 2, 3, 1, 5, 4, 2, 4, 1, 5};
/* Starts empty and finds the race slot that the kart owns. */
inline clEnemyItemInterface::clEnemyItemInterface(unsigned int o, int a, int b, int c) {
    kart = (KartDriver *)o;
    visual = a;
    kartId = b;
    characterId = c;
    targetId = -1;
    pendingItem = 0;
    state = STATE_EMPTY;
    grantedItem = 0;
    cooldown = 0;
    for (int i = 0; i < RACE_CONTEXT_SLOTS; i++) {
        RaceContextSlot *p = GetRaceContextPtr()->GetIfAlive(i);
        if (p != 0 && (unsigned int)p->ownerKart == o) {
            selfId = i;
            break;
        }
    }
}
extern "C" void EnemyItemDegu_ResetItemCycle() { g_deguItemIndex = 0; }

/* Once a frame after the start: tries to use the held item; once used and
 * the kart can take a new one, the item slot is free again and the target
 * lock released. grantedItem is the used item for this one frame. */
void clEnemyItemDegu::Tick() {
    RaceContextSlot *slot;
    RaceContextSlot *link;
    KartDriver *kart;

    if (IsRaceStarted()) {
        kart = this->kart;
        grantedItem = 0;
        Update();
        if (state == STATE_USED) {
            if (kart->CanReceiveItem(0)) {
                state = STATE_EMPTY;
                grantedItem = pendingItem;
                slot = GetRaceContextPtr()->GetIfAlive(selfId);
                if (slot->targetSlot != 0) {
                    slot->targetSlot->lockedBy = 0;
                    link = slot->targetSlot;
                    if (link->lockCount > 0) {
                        link->lockCount--;
                    }
                }
                slot->target = -1;
                slot->targetDist = 0.0f;
                slot->targetSlot = 0;
                slot->targetKart = 0;
                targetId = -1;
                pendingItem = 0;
            }
        } else if (cooldown > 0) {
            cooldown--;
        }
    }
}

unsigned char clEnemyItemDegu::IsIdle() { return state == STATE_EMPTY; }

/* Gives the kart an item: a versus client equips it at once, otherwise
 * only when empty and the kart can take one. */
void clEnemyItemDegu::SetItem(int item, unsigned char arg) {
    if (g_gameMode == GAMEMODE_VS && g_isCommHost == 0) {
        RaceContextSlot *slot = GetRaceContextPtr()->GetIfAlive(selfId);
        pendingItem = item;
        Equip(slot, item);
        return;
    }
    if (state == STATE_EMPTY) {
        pendingItem = item;
        if (kart->CanReceiveItem(arg) && item > 0 && item < ITEM_COUNT) {
            Equip(GetRaceContextPtr()->GetIfAlive(selfId), item);
        }
    }
}

/* Hands the item to the kart; once held, waits 60 frames before using it
 * (the cooldown table's value is overwritten, original_bugs.md). */
inline void clEnemyItemDegu::Equip(RaceContextSlot *slot, int item) {
    slot->target = 0;
    if (kart->EquipItem(item)) {
        state = STATE_HELD;
        g_deguItemIndex++;
        g_deguItemIndex %= 10;
        cooldown = g_deguItemCooldownSecs[g_deguItemIndex] * 60 + 120;
        cooldown = 60; /* overrides the table value; the binary stores both */
    }
    slot->target = -1;
}

void clEnemyItemDegu::Cancel() {
    if (state == STATE_HELD) {
        kart->CancelHeldItem();
        kart->ResetHoldPose();
        state = STATE_EMPTY;
    }
}

unsigned int clEnemyItemDegu::GetGrantedItem() { return grantedItem; }

bool clEnemyItemDegu::HasItem() { return state == STATE_HELD; }

int clEnemyItemDegu::GetItemType() { return pendingItem; }

clEnemyItemDegu::clEnemyItemDegu(KartDriver *o, KartVisual *a, int b, int c)
    : clEnemyItemInterface((unsigned int)o, (int)a, b, c) {}

clEnemyItemDegu::~clEnemyItemDegu() {}

/* Uses the held item on targetId when the kart can. In versus the host
 * decides and passes the target to the guests through the item slot, and a
 * guest fires when it sees one. Outside versus the target is locked first. */
void clEnemyItemDegu::Update() {
    RaceContextSlot *src;
    RaceContextSlot *dst;
    KartDriver *dstDriver;
    int link;
    int target;
    KartDriver *k = kart;
    link = k->raceSlot;
    if (g_gameMode == GAMEMODE_VS) {
        if (g_isCommHost == 1) {
            AIItemSlot_SetItemTarget(link, -1);
            if (CanUse() && k->GetAnimState() == 0 && targetId >= 0 && k->UseItem(0, 0)) {
                state = STATE_USED;
                AIItemSlot_SetItemTarget(link, targetId);
            }
        } else {
            targetId = AIItemSlot_GetItemTarget(link);
            if (targetId != -1 && k->UseItem(1, 0)) {
                state = STATE_USED;
            }
        }
    } else if (CanUse() && k->GetAnimState() == 0) {
        target = targetId;
        if (target >= 0) {
            src = GetRaceContextPtr()->GetIfAlive(selfId);
            dst = GetRaceContextPtr()->GetIfAlive(target);
            dstDriver = dst->ownerKart;
            Vec b, a;
            kart->GetJObjRootIfReady()->GetJObjPositionVec(&a);
            dstDriver->GetJObjRootIfReady()->GetJObjPositionVec(&b);
            src->target = target;
            src->targetSlot = dst;
            src->targetKart = dst->ownerKart;
            src->targetDist = PSVECDistance(&b, &a);
            dst->lockedBy = selfId;
            dst->lockCount++;
            if (k->UseItem(0, 0)) {
                state = STATE_USED;
            }
        }
    }
}

/* While an item is held, aims it at the race slot that kart id owns. */
void clEnemyItemDegu::SetTarget(unsigned int id) {
    RaceContextSlot *slot;

    if (state == STATE_HELD) {
        targetId = -1;
        for (int i = 0; i < RACE_CONTEXT_SLOTS; i++) {
            slot = GetRaceContextPtr()->GetIfAlive(i);
            if (slot != 0 && (unsigned int)slot->ownerKart == id) {
                targetId = i;
                return;
            }
        }
    }
}

void clEnemyItemDegu::ResetTarget() { targetId = -1; }

/* Whether the held item may be used now: cooldown over and a real item. */
bool clEnemyItemDegu::CanUse() {
    if (cooldown > 0) {
        return 0;
    }
    if (pendingItem <= 0 || pendingItem >= ITEM_COUNT) {
        return 0;
    }
    return state == STATE_HELD;
}

int clEnemyItemDegu::IsEnabled() { return 1; }
