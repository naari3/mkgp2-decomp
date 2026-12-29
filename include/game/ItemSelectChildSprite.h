#ifndef GAME_ITEMSELECTCHILDSPRITE_H
#define GAME_ITEMSELECTCHILDSPRITE_H

#include "game/SpriteHandle.h"

#include "game/ItemAliasSprite.h"

/* Private types of the item-selection child at 0x8023DCEC. */
struct ItemSelectChildEffect {
    unsigned char active;
    float x, y, scale;
    int handles[2];
    std::auto_ptr<clFloatCounter> fade;
    ItemSelectChildEffect();
    /* fakematch (scheduling): (y, x) and the copies; see
     * ItemAliasSprite::SetItemPos (ItemSelectChildSprite.cpp). */
    void SetPos(float y_, float x_) {
        float px = x_;
        float py = y_;
        x = px;
        y = py;
    }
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
    /* fakematch (scheduling): (y, x) and the copies; see
     * ItemAliasSprite::SetItemPos (ItemSelectChildSprite.cpp). */
    void SetPos(float y_, float x_) {
        float px = x_;
        float py = y_;
        x = px;
        y = py;
    }
    ~ItemSelectChildOverlay();

    void SetEnabled(unsigned char enabled);
};
struct ItemSelectChildSprite {
    /* state: the race HUD panel's steps, as in clRecDisp; this one slides
     * out when the race ends */
    enum State {
        STATE_WAIT = -1,       /* until the countdown reaches 3 */
        STATE_SLIDE_IN = 0,
        STATE_READY = 1,       /* until the countdown reaches 1 */
        STATE_POP_GROW = 2,
        STATE_POP_SHRINK = 3,
        STATE_SHOWN = 4,
        STATE_SLIDE_OUT = 5,
        STATE_HIDDEN = 6
    };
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
    void ApplyLayout(unsigned char active);
    void OnItemDecided();
    void OnRouletteStart();
    void SetItem(int item, unsigned char changed);
    void Draw();
    void Update(unsigned char active);
    void DrawEffect(unsigned char active);
    void DrawOverlay(unsigned char active);
    void SetWidgetPosition(float x, float y);
};
extern "C" {
struct ItemAliasSprite;
}

#endif
