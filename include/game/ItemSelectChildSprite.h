#ifndef GAME_ITEMSELECTCHILDSPRITE_H
#define GAME_ITEMSELECTCHILDSPRITE_H
#include "game/ItemAliasSprite.h"

/* Private observed layouts for the item-selection child at 0x8023DCEC. */
struct ItemSelectChildEffect {
    unsigned char active;
    float x, y, scale;
    int handles[2];
    VHolder<clFloatCounter> fade;
    ItemSelectChildEffect();
    ~ItemSelectChildEffect() {
        for (int i=0; i<2; ++i) SpriteHandle_Destroy(handles[i]);
    }
};
struct ItemSelectChildOverlay {
    unsigned char active;
    float x, y, scale;
    int handles[2];
    VHolder<clFloatCounter> fade;
    VHolder<clIntCounter> alpha, pulse;
    ItemSelectChildOverlay();
    ~ItemSelectChildOverlay();
};
struct ItemSelectChildSprite {
    ItemAliasSprite *item;
    ItemSelectChildEffect *effect;
    ItemSelectChildOverlay *overlay;
    VHolder<clFloatCounter> slide;
    VHolder<clIntCounter> timer;
    int state, phase;
    float y, scale;
    int color;
    unsigned char mode;
    int handle, variant;
    clFloatCounter *fade;
    int countdown;
    float x, baseY;
    ItemSelectChildSprite(int mode);
    ~ItemSelectChildSprite();
};
extern "C" {
extern const float lbl_806DBDA8, lbl_806DBDB0, lbl_806DBDB4;
float Tween_GetValue(clCounterInterface *);
#include "game/types/tween_set_order.h"
void Tween_Set(clCounterInterface *, int, float, float);
void TweenI_Set(clCounterInterface *, int, int, int);
void ItemAliasSprite_SetItem(ItemAliasSprite *, int);
void ItemAliasSprite_Render(ItemAliasSprite *);
void SpriteHandle_DrawSingleLayer(int);
}
#endif
