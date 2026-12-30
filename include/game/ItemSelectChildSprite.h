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
    void SetPos(float x_, float y_) {
        x = x_;
        y = y_;
    }
    void Draw(unsigned char shown);
    void Show();
    void Hide();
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
    void SetPos(float x_, float y_) {
        x = x_;
        y = y_;
    }
    ~ItemSelectChildOverlay();

    void SetEnabled(unsigned char enabled);
    void Place(int &handle, float size, std::auto_ptr<clIntCounter> &alpha, unsigned char shown);
    void Draw(unsigned char shown);
};
struct ItemSelectChildSprite {
    /* state: the race HUD panel's steps, as in clRecDisp; this one slides
     * out when the race ends */
    enum State {
        STATE_WAIT = -1,       /* until the countdown reaches 3 */
        STATE_SLIDE_IN = 0,
        STATE_READY = 1,       /* until the countdown reaches 2 */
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
    int state;
    int blink; /* 1 to 3: which blink of a new item runs, 0 none */
    float y, scale;
    int color;
    unsigned char mode;
    int handle, place; /* place: g_gameMode or CHILD_PLACE_DN_CHALLENGE */
    clFloatCounter *grow; /* added to the scale */
    /* Counts up: 10 to 19 after the roulette starts (the panel grows), 30 to
     * 39 after an item is decided (it shrinks back); else 0 or 1. */
    int growStep;
    float x, baseY;
    ItemSelectChildSprite(int mode);
    ~ItemSelectChildSprite();
    void GetPosition(int part, float x, float y, float &outX, float &outY) const;
    void ApplyLayout(unsigned char active);
    void OnItemDecided();
    void OnRouletteStart();
    void SetItem(int item, unsigned char changed);
    void Draw();
    void Update(unsigned char active);
    void TickGlow();
    void TickGrow();
    void SetWidgetPosition(float x, float y);
};
extern "C" {
struct ItemAliasSprite;
}

#endif
