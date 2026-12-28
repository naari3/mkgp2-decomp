#ifndef GAME_TYPES_CLMRRITEM_H
#define GAME_TYPES_CLMRRITEM_H
#include "game/FlowScene.h"

/* The item-use gauge and its transient marker. Both own their tween objects. */
#include "game/types/ItemUseStats.h"
#include "game/types/KartDriver.h"
extern "C" {
int Item_GetResourceId(int itemDestId);
}
struct clMrrItemEffect;
struct clMrrItem {
    /* state: APPEAR grows the marker in, POP and PULSE follow an item use
     * (Trigger), GONE tells clMrrDisp2 to delete it. 4 is never set. */
    enum State {
        STATE_APPEAR = 0,
        STATE_IDLE = 1,
        STATE_POP = 2,
        STATE_PULSE = 3,
        STATE_UNUSED4 = 4,
        STATE_GONE = 5
    };
    virtual ~clMrrItem();
    KartDriver *owner;
    int layer;
    /* last*: the kart's ItemUseStats counts when last looked at; category:
     * which group went up (1 thrown, 2 dropped, 3 hammer or self-use, 4 gone). */
    int state, item, lastThrown, lastDropped, lastHammer, lastSelfUse, category;
    float x,y,scale;
    std::auto_ptr<clFloatCounter> fade;
    std::auto_ptr<clIntCounter> alpha;
    std::auto_ptr<clFloatCounter> size;
    std::auto_ptr<clIntCounter> color, flash;
    std::auto_ptr<clFloatCounter> offset;
    clMrrItemEffect *burst;
    clMrrItem(KartDriver *owner, int id, int layer);
    void SetPos(float px, float py) { x=px; y=py; }
    void Draw(unsigned char);
    void Update();
    void Trigger();
    void CheckUsed();
};
#endif
