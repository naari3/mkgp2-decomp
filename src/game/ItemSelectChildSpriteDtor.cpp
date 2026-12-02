#include "game/ItemSelectChildSprite.h"
extern "C" {
extern unsigned char g_roundItemChoices[3];
int Item_GetDescriptorField0(int, void *);
void ReleaseResource(int);
}
inline ItemSelectChildOverlay::~ItemSelectChildOverlay() {
    for (int i=0; i<2; ++i) SpriteHandle_Destroy(handles[i]);
    ReleaseResource(0x13b7);
}
ItemSelectChildSprite::~ItemSelectChildSprite() {
    SpriteHandle_Destroy(handle);
    for (int i=0; i<3; ++i)
        ReleaseResource(Item_GetDescriptorField0(g_roundItemChoices[i], 0));
    delete overlay;
    delete effect;
    delete item;
    delete fade;
}
