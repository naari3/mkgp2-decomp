class ItemBehavior {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int GetState();
    virtual void Dispatch(int id, int arg);
};

#include "game/types/KartDriver.h"

extern "C" {
int ItemAlias_DestToSource(int, int);
unsigned char ItemAliasTable_LookupSlotIndex(unsigned char);

void ItemObject_DispatchVtable1C_IfBoundedItem(KartDriver *kart, int id, int arg) {
    if (kart != 0 && id != -1) {
        if (ItemAliasTable_LookupSlotIndex(ItemAlias_DestToSource(id, 0)) < 0x44) {
            kart->itemBehavior->Dispatch(id, arg);
        }
    }
}

int ItemObject_DispatchVtable18_GetState(KartDriver *kart) {
    if (kart != 0) {
        return kart->itemBehavior->GetState();
    }
    return -1;
}
}
