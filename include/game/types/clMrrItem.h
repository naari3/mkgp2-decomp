#ifndef GAME_TYPES_CLMRRITEM_H
#define GAME_TYPES_CLMRRITEM_H
#include "game/FlowScene.h"

/* The item-use gauge and its transient marker. Both own their tween objects. */
struct ItemUseStats;
struct ItemUseOwner { char pad[0x344]; ItemUseStats *stats; };
extern "C" {
int Item_GetResourceId(int);
int ItemUseStats_GetItemIdIfFlag14(ItemUseStats *);
int ItemUseStats_GetCountCat5_6_8(ItemUseStats *);
int ItemUseStats_GetCountCat7_9(ItemUseStats *);
int ItemUseStats_GetCountBanana(ItemUseStats *);
int ItemUseStats_GetCountShell(ItemUseStats *);
extern const float lbl_806DBE64, lbl_806DBE90, lbl_806DBEC4;
extern const float lbl_806DBEC0;
extern const float lbl_806DBEC8, lbl_806DBECC, lbl_806DBED0, lbl_806DBED4;
}
struct clMrrItemEffect;
struct clMrrItem {
    virtual ~clMrrItem();
    ItemUseOwner *owner;
    void *context;
    int state, item, cat568, cat79, bananas, shells, category;
    float x,y,scale;
    VHolder<clFloatCounter> fade;
    VHolder<clIntCounter> alpha;
    VHolder<clFloatCounter> size;
    VHolder<clIntCounter> color, flash;
    VHolder<clFloatCounter> offset;
    clMrrItemEffect *burst;
    clMrrItem(ItemUseOwner *, int, void *);
    void SetPos(float px, float py) { x=px; y=py; }
    void Draw(unsigned char);
    void Update();
    void Trigger();
};
#endif
