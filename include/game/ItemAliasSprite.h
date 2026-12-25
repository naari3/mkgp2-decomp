#ifndef GAME_ITEMALIASSPRITE_H
#define GAME_ITEMALIASSPRITE_H
#include "game/SpritePairOwner.h"
#include "game/types/ItemDescriptor.h"
#include "game/ItemAlias.h"
#include "game/ItemUnlockGrid.h"
struct ItemAliasSprite {
    int style, layer;
    float x,y,scaleX,scaleY;
    unsigned int color;
    unsigned char active;
    char pad1D[3];
    int item, resource;
    signed char alias;
    char pad29[3];
    int handles[2];
    ItemAliasSprite(int style, int layer);
    ~ItemAliasSprite();
    void Draw();
    void SetItem(int item);
};
extern "C" {
void SpriteLayer_SetResource(int,int);
void SpriteHandle_SetScale(int,float,float);
void SpriteHandle_SetRGB(int,int,int,int);
extern unsigned int g_itemIdToIndexTable[0x148];
extern const ItemDescriptor g_itemDescriptors[];
}
#endif
