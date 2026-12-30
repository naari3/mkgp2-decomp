#ifndef GAME_TYPES_ITEMSHOWCASE_H
#define GAME_TYPES_ITEMSHOWCASE_H

#include "game/types/clCSAnim.h"
#include "game/types/ItemHolders.h"
struct clCSModel;

struct ItemShowcase {
    int timer;
    int itemId;
    clCSModel *model;
    bool loaded;
    float glow;
    float alpha;
    clCSAnim *anim;
    TripleHolder *triple; /* ITEM_BANANA_TRAIN shows a triple holder, ITEM_PUMP a pair */
    PairHolder *pair;
    ItemShowcase(int t);
    void CreateModel();
    ~ItemShowcase();
    void Draw();
    bool Update();
};

#endif /* GAME_TYPES_ITEMSHOWCASE_H */
