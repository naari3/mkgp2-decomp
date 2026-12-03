
#include "game/types/KartInfoPanel.h"

extern int Item_GetDescriptorField8(int item);
extern int Item_GetDescriptorFieldC(int item);
extern int Item_GetDescriptorField0(int item, int variant);
extern void Sprite_SetAnimParam(void *sprite, short id, short value);
extern const char *Item_GetLocalizedName(int item);
extern const char *Item_GetLocalizedAsset(int id, int variant);

void ItemInfoPanel_SetItem(KartInfoPanel *self, int item, unsigned char loadText)
{
    short v;
    int a;
    int i;

    v = Item_GetDescriptorField8(item);
    if (v >= 0) {
        a = v + 0x17A3;
        Sprite_SetAnimParam(self->sprite, self->params[0], a);
        self->params[0] = a;
    }
    v = Item_GetDescriptorFieldC(item);
    if (v >= 0) {
        a = v + 0x1E1D;
        Sprite_SetAnimParam(self->sprite, self->params[1], a);
        self->params[1] = a;
    }
    if (Item_GetDescriptorField0(item, 0) >= 0) {
        a = (short)Item_GetDescriptorField0(item, 0);
        Sprite_SetAnimParam(self->sprite, self->params[2], a);
        self->params[2] = a;
    }
    if (loadText) {
        self->name.text = Item_GetLocalizedName(item);
        for (i = 0; i < 3; i++) {
            self->subs[i].text = Item_GetLocalizedAsset(item, i);
        }
    }
}
