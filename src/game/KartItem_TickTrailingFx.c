/* KartItem_TickTrailingFx @ 0x8003EF20: steps the held item effect and keeps
 * its trailing sound effect following the kart until the item is cleared. */


#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"

void ISESlot_Deactivate(void *slot);
void ISESlot_StopEffect(void *slot, int a, int b);
void ItemEffectState_Init(void *state, int id);
void HomingMarker_SetTarget(void *p, int v);
void HomingMarker_Stop(void *p);

static inline void ClearCurrentItem(KartDriver *kart)
{
    if (kart->iseActive == 1) {
        ISESlot_Deactivate(kart->seSlots[kart->currentISESlot]);
    }
    kart->refusesItems = 0;
    kart->iseActive = 0;
    kart->effectPhase = 0;
    kart->currentISESlot = -1;
    kart->currentItemId = -1;
    kart->flag205 = 0;
    if (kart->effectState != 0) {
        ItemEffectState_Init(kart->effectState, -1);
    }
    kart->showAccessory = 0;
    HomingMarker_SetTarget(kart->driver_29C, 0);
    HomingMarker_Stop(kart->driver_29C);
    if (kart->fAllDisp != 0) {
        kart->fAllDisp->active = 0;
    }
    if (kart->mslDisp != 0) {
        kart->mslDisp->active = 0;
    }
    HomingMarker_Stop(kart->driver_29C);
}

#include "game/types/Vec3f.h"

extern const float lbl_806D25A8;
extern const float lbl_806D25AC;
extern const float lbl_806D25B0;
void ISESlot_StartCleanup(void *slot, int arg);
void ISESlot_SetByte18c(void *slot, int value);
unsigned char SoundMgr_IsActive(int se);
int SoundMgr_PlaySE(int id);
float *Object_GetJObjLocalMatrix(void *object);
void SoundMgr_SetPos(int se, Vec3f *pos);
void SoundMgr_Stop(int se);

int KartItem_TickTrailingFx(KartDriver *kart)
{
    int slot = kart->currentISESlot;
    int se;

    if (slot == -1) {
        return 0;
    }
    if (kart->effectPhase == 0 && kart->animFrame >= lbl_806D25A8) {
        ISESlot_StartCleanup(kart->seSlots[slot], 5);
        kart->effectPhase = 1;
    }
    se = (((int)kart->raceSlot & 0xF) << 27) | 0xB3;
    if (kart->effectPhase == 1) {
        float *mtx;
        Vec3f pos;

        if (!SoundMgr_IsActive(se)) {
            SoundMgr_PlaySE(se);
        }
        if (kart->model == 0 || kart->driver == 0) {
            mtx = 0;
        } else {
            mtx = Object_GetJObjLocalMatrix(kart->model);
        }
        pos.x = mtx[3];
        pos.y = mtx[7];
        pos.z = mtx[11];
        SoundMgr_SetPos(se, &pos);
    }
    if (kart->itemResult != 0 && kart->animFrame >= lbl_806D25AC) {
        kart->animFrame = lbl_806D25B0;
        kart->itemResult--;
    }
    if (kart->effectPhase == 1 && kart->animFrame >= lbl_806D25AC) {
        ISESlot_SetByte18c(kart->seSlots[kart->currentISESlot], 1);
        kart->effectPhase = 2;
        ClearCurrentItem(kart);
        SoundMgr_Stop(se);
    }
    return 1;
}
