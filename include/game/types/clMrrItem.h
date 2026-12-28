#ifndef GAME_TYPES_CLMRRITEM_H
#define GAME_TYPES_CLMRRITEM_H
#include "game/FlowScene.h"

/* The item-use gauge and its transient marker. Both own their tween objects. */
#include "game/types/ItemUseStats.h"
#include "game/types/KartDriver.h"
extern "C" {
int Item_GetResourceId(int itemDestId);
int ItemUseStats_GetUsedItemId(ItemUseStats *);
int ItemUseStats_GetCountCat5_6_8(ItemUseStats *);
int ItemUseStats_GetCountCat7_9(ItemUseStats *);
int ItemUseStats_GetCountBanana(ItemUseStats *);
int ItemUseStats_GetCountShell(ItemUseStats *);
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
    int state, item, cat568, cat79, bananas, shells, category;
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
};
#endif
