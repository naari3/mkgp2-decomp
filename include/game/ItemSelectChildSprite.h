#ifndef GAME_ITEMSELECTCHILDSPRITE_H
#define GAME_ITEMSELECTCHILDSPRITE_H
#include "game/ItemAliasSprite.h"

/* Private observed layouts for the item-selection child at 0x8023DCEC. */
struct ItemSelectChildEffect {
    unsigned char active;
    float x, y, scale;
    int handles[2];
    std::auto_ptr<clFloatCounter> fade;
    ItemSelectChildEffect();
    ~ItemSelectChildEffect() {
        for (int i=0; i<2; ++i) SpriteHandle_Destroy(handles[i]);
    }
};
struct ItemSelectChildOverlay {
    unsigned char active;
    float x, y, scale;
    int handles[2];
    std::auto_ptr<clFloatCounter> fade;
    std::auto_ptr<clIntCounter> alpha, pulse;
    ItemSelectChildOverlay();
    ~ItemSelectChildOverlay();
};
struct ItemSelectChildSprite {
    ItemAliasSprite *item;
    ItemSelectChildEffect *effect;
    ItemSelectChildOverlay *overlay;
    std::auto_ptr<clFloatCounter> slide;
    std::auto_ptr<clIntCounter> timer;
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
    void ApplyLayout(int active);
    void OnItemDecided();
    void OnRouletteStart();
    void SetItem(int item, unsigned char changed);
    void Draw();
    void Update(int active);
};
extern "C" {
float Tween_GetValue(clCounterInterface *);
#include "game/types/tween_set_order.h"
void Tween_Set(clCounterInterface *, int, float, float);
void ItemAliasSprite_Render(ItemAliasSprite *);
void SpriteHandle_DrawSingleLayer(int);
}
#endif
