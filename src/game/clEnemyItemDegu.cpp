/* clEnemyItemDegu's original file, 0x801E8CB8..0x801E93AC.
 * Deferred generation requires reverse method definitions. The item-selection
 * table precedes the compiler-emitted base list and vtable in .data. */
#include "game/types/clEnemyItemInterface.h"
#include "game/GameIds.h"
#include "game/types/Vec3.h"
#include "game/types/RaceContextSlot.h"
#include "game/types/KartDriver.h"
#include "game/types/size_t.h"
#include "game/types/operator_new.h"
extern "C" {
#include "game/RaceContext.h"
int g_deguItemIndex;
#include "game/KartItem.h"
/* PhysicsCollisionPrivate.h declares it with const void * parameters. */
float Vec3_Distance(Vec3 *, Vec3 *);
}
static int g_deguItemCooldownSecs[10] = {6, 2, 3, 1, 5, 4, 2, 4, 1, 5};
#include "game/types/clEnemyItemDegu.h"
#include "game/clNormal3D.h"
#include "game/AIItemSlot.h"
#include "game/clGame.h"
inline clEnemyItemInterface::clEnemyItemInterface(unsigned int o, int a, int b, int c) {
    kart = (KartDriver *)o;
    tornado = a;
    kartId = b;
    characterId = c;
    targetId = -1;
    pendingItem = 0;
    state = STATE_EMPTY;
    grantedItem = 0;
    cooldown = 0;
    for (int i = 0; i < 0x80; i++) {
        RaceContextSlot *p = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), i);
        if (p != 0 && (unsigned int)p->ownerKart == o) {
            selfId = i;
            break;
        }
    }
}
extern "C" void EnemyItemDegu_ResetItemCycle() { g_deguItemIndex = 0; }

void clEnemyItemDegu::Tick() {
    RaceContextSlot *slot;
    RaceContextSlot *link;
    KartDriver *kart;

    if (IsRaceStarted()) {
        kart = this->kart;
        grantedItem = 0;
        Update();
        if (state == STATE_USED) {
            if (KartMovement_CanReceiveItem(kart, 0)) {
                state = STATE_EMPTY;
                grantedItem = pendingItem;
                slot = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), selfId);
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

void clEnemyItemDegu::SetItem(int item, int arg) {
    if (g_gameMode == GAMEMODE_VS && g_isCommHost == 0) {
        /* Equip's body written out: the slot is fetched before pendingItem is
         * stored, and calling Equip after the store does not match. */
        RaceContextSlot *slot = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), selfId);
        pendingItem = item;
        slot->target = 0;
        if (KartMovement_EquipItem(kart, item)) {
            state = STATE_HELD;
            g_deguItemIndex++;
            g_deguItemIndex %= 10;
            cooldown = g_deguItemCooldownSecs[g_deguItemIndex] * 60 + 120;
            cooldown = 60;
        }
        slot->target = -1;
        return;
    }
    if (state == STATE_EMPTY) {
        pendingItem = item;
        if (KartMovement_CanReceiveItem(kart, arg) && item > 0 && item < 0x115) {
            Equip(item);
        }
    }
}

inline void clEnemyItemDegu::Equip(int item) {
    RaceContextSlot *slot = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), selfId);
    slot->target = 0;
    if (KartMovement_EquipItem(kart, item)) {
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
        KartItem_CancelIfNotForced(kart);
        KartItem_CancelAndQueueDefault(kart);
        state = STATE_EMPTY;
    }
}

unsigned int clEnemyItemDegu::GetEffectCategory() { return grantedItem; }

unsigned int clEnemyItemDegu::HasItem() { return state == STATE_HELD ? 1 : 0; }

int clEnemyItemDegu::GetItemType() { return pendingItem; }

clEnemyItemDegu::clEnemyItemDegu(KartDriver *o, TornadoEffect *a, int b, int c)
    : clEnemyItemInterface((unsigned int)o, (int)a, b, c) {}

clEnemyItemDegu::~clEnemyItemDegu() {}

void clEnemyItemDegu::Update() {
    RaceContextSlot *src;
    RaceContextSlot *dst;
    KartDriver *dstDriver;
    int link;
    int target;
    KartDriver *k;
    k = kart;
    link = k->raceSlot;
    if (g_gameMode == GAMEMODE_VS) {
        if (g_isCommHost == 1) {
            AIItemSlot_SetItemTarget(link, -1);
            if (CanUse() && GetAnimState(k) == 0 && targetId >= 0 && RenderObj_UseItem(k, 0, 0)) {
                state = STATE_USED;
                AIItemSlot_SetItemTarget(link, targetId);
            }
        } else {
            targetId = AIItemSlot_GetItemTarget(link);
            if (targetId != -1 && RenderObj_UseItem(k, 1, 0)) {
                state = STATE_USED;
            }
        }
    } else if (CanUse() && GetAnimState(k) == 0) {
        target = targetId;
        if (target >= 0) {
            src = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), selfId);
            dst = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), target);
            dstDriver = dst->ownerKart;
            Vec3 b, a;
            Object_GetJObjPositionVec(KartDriver_GetJObjRootIfReady(kart), &a);
            Object_GetJObjPositionVec(KartDriver_GetJObjRootIfReady(dstDriver), &b);
            src->target = target;
            src->targetSlot = dst;
            src->targetKart = dst->ownerKart;
            src->targetDist = Vec3_Distance(&b, &a);
            dst->lockedBy = selfId;
            dst->lockCount++;
            if (RenderObj_UseItem(k, 0, 0)) {
                state = STATE_USED;
            }
        }
    }
}

void clEnemyItemDegu::SetTarget(unsigned int id) {
    int i;
    RaceContextSlot *slot;

    if (state == STATE_HELD) {
        targetId = -1;
        for (i = 0; i < 0x80; i++) {
            slot = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), i);
            if (slot != 0 && (unsigned int)slot->ownerKart == id) {
                targetId = i;
                return;
            }
        }
    }
}

void clEnemyItemDegu::ResetTarget() { targetId = -1; }

bool clEnemyItemDegu::CanUse() {
    if (cooldown > 0) {
        return 0;
    }
    if (pendingItem <= 0 || pendingItem >= 0x115) {
        return 0;
    }
    return state == STATE_HELD;
}

int clEnemyItemDegu::IsEnabled() { return 1; }
