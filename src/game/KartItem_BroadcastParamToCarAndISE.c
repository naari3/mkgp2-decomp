#include "game/types/KartDriver.h"

extern void *GetPlayerCarObject(void *item);
extern KartDriver *CarObject_GetRenderObj(void *car);
extern void clRubStar_OnItem(void *target, int param, void *item);
extern void Show__9clRubDispFi(void *ise, int param);

typedef struct KartItemBroadcast {
    unsigned char pad_0[0x2D0];
    unsigned char hasIse;
    unsigned char pad_2D1[0xA3];
    int param;
    void *ise;
} KartItemBroadcast;

/* 0x8003F2D8: pass a parameter to the player car's render object and ISE. */
void KartItem_BroadcastParamToCarAndISE(KartItemBroadcast *item, int param)
{
    void *car = GetPlayerCarObject(item);
    void *target;

    if (car != 0) {
        target = CarObject_GetRenderObj(car)->helper380;
        if (target != 0) {
            clRubStar_OnItem(target, param, item);
        }
    }
    if (item->hasIse && item->ise != 0) {
        if (item->param == -1) {
            Show__9clRubDispFi(item->ise, param);
        }
        item->param = param;
    }
}
