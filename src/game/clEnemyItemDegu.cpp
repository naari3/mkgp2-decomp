/* clEnemyItemDegu's original file, 0x801E8CB8..0x801E93AC.
 * Deferred generation requires reverse method definitions. The item-selection
 * table precedes the compiler-emitted base list and vtable in .data. */
#include "game/types/clEnemyItemInterface.h"
#include "game/GameIds.h"
#include "game/types/Vec3.h"
#include "game/types/RaceContextSlot.h"
#include "game/types/KartDriver.h"
#include "game/types/size_t.h"
void operator delete(void *) throw();
extern "C" {
RaceContextSlot *RaceContextSlot_GetIfAlive(RaceContextSlot *slots, int index);
int g_deguItemIndex;
int GetAnimState(KartDriver *);
unsigned char RenderObj_UseItem(KartDriver *, int, int);
struct clNormal3D *KartDriver_GetJObjRootIfReady(struct KartDriver *);
float Vec3_Distance(Vec3 *, Vec3 *);
unsigned char KartMovement_CanReceiveItem(int, int);
unsigned char KartMovement_EquipItem(int, int);
int KartItem_CancelAndQueueDefault(int);
int KartItem_CancelIfNotForced(int);
}
static int g_deguItemCooldownSecs[10] = {6, 2, 3, 1, 5, 4, 2, 4, 1, 5};
#include "game/types/clEnemyItemDegu.h"
#include "game/clNormal3D.h"
#include "game/AIItemSlot.h"
#include "game/clGame.h"
inline clEnemyItemInterface::clEnemyItemInterface(unsigned int o, int a, int b, int c) {
    kart = (KartDriver *)o; x8=a; xC=b; x10=c;
    targetId=-1; pendingItem=0; state=0; grantedItem=0; cooldown=0;
    for (int i=0; i<0x80; i++) {
        RaceContextSlot *p=RaceContextSlot_GetIfAlive(GetRaceContextPtr(),i);
        if (p != 0 && (unsigned int)p->ownerKart==o) { selfId=i; break; }
    }
}
extern "C" void EnemyItemDegu_ResetItemCycle() { g_deguItemIndex=0; }

void clEnemyItemDegu::Tick() {
    RaceContextSlot *obj;
    RaceContextSlot *link;
    int kart;

    if (IsRaceStarted()) {
        kart = (int)this->kart;
        grantedItem = 0;
        Update();
        if (state == 2) {
            if (KartMovement_CanReceiveItem(kart, 0)) {
                state = 0;
                grantedItem = pendingItem;
                obj = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), selfId);
                if (obj->targetSlot != 0) {
                    obj->targetSlot->index94 = 0;
                    link = obj->targetSlot;
                    if (link->lockCount > 0) {
                        link->lockCount--;
                    }
                }
                obj->target = -1;
                obj->targetDist = 0.0f;
                obj->targetSlot = 0;
                obj->targetKart = 0;
                targetId = -1;
                pendingItem = 0;
            }
        } else if (cooldown > 0) {
            cooldown--;
        }
    }
}

unsigned char clEnemyItemDegu::IsIdle() { return state==0; }

void clEnemyItemDegu::SetItem(int item, int arg) {
    if (g_gameMode == GAMEMODE_VS && g_isCommHost == 0) {
        RaceContextSlot *obj = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), selfId);
        pendingItem = item;
        obj->target = 0;
        if (KartMovement_EquipItem((int)kart, item)) {
            state = 1;
            g_deguItemIndex++;
            g_deguItemIndex %= 10;
            cooldown = g_deguItemCooldownSecs[g_deguItemIndex] * 60 + 120;
            cooldown = 60;
        }
        obj->target = -1;
        return;
    }
    if (state == 0) {
        pendingItem = item;
        if (KartMovement_CanReceiveItem((int)kart, arg) && item > 0 && item < 0x115) {
            Equip(item);
        }
    }
}

inline void clEnemyItemDegu::Equip(int item) {
    RaceContextSlot *obj = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), selfId);
    obj->target = 0;
    if (KartMovement_EquipItem((int)kart, item)) {
        state = 1;
        g_deguItemIndex++;
        g_deguItemIndex %= 10;
        cooldown = g_deguItemCooldownSecs[g_deguItemIndex] * 60 + 120;
        cooldown = 60;
    }
    obj->target = -1;
}

void clEnemyItemDegu::Cancel() { if (state==1) { KartItem_CancelIfNotForced((int)kart); KartItem_CancelAndQueueDefault((int)kart); state=0; } }

unsigned int clEnemyItemDegu::GetEffectCategory() { return grantedItem; }

unsigned int clEnemyItemDegu::HasItem() { return state==1 ? 1 : 0; }

int clEnemyItemDegu::GetItemType() { return pendingItem; }

clEnemyItemDegu::clEnemyItemDegu(KartDriver *o,TornadoEffect *a,int b,int c) : clEnemyItemInterface((unsigned int)o,(int)a,b,c) {}

clEnemyItemDegu::~clEnemyItemDegu() {}

void clEnemyItemDegu::Update()
{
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
                state = 2;
                AIItemSlot_SetItemTarget(link, targetId);
            }
        } else {
            targetId = AIItemSlot_GetItemTarget(link);
            if (targetId != -1 && RenderObj_UseItem(k, 1, 0)) {
                state = 2;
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
            dst->index94 = selfId;
            dst->lockCount++;
            if (RenderObj_UseItem(k, 0, 0)) {
                state = 2;
            }
        }
    }
}

void clEnemyItemDegu::SetTarget(unsigned int id) {
    int i;
    RaceContextSlot *obj;

    if (state == 1) {
        targetId = -1;
        for (i = 0; i < 0x80; i++) {
            obj = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), i);
            if (obj != 0 && (unsigned int)obj->ownerKart == id) {
                targetId = i;
                return;
            }
        }
    }
}

void clEnemyItemDegu::ResetTarget() { targetId=-1; }

bool clEnemyItemDegu::CanUse() { if (cooldown>0) return 0; if (pendingItem<=0 || pendingItem>=0x115) return 0; return state==1; }

int clEnemyItemDegu::IsEnabled() { return 1; }
