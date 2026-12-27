#ifndef GAME_TYPES_ITEMSHOWCASE_H
#define GAME_TYPES_ITEMSHOWCASE_H

#include "game/types/clCSAnim.h"
struct clCSModel;
#include "game/types/ItemHolders.h"

struct ItemShowcase {
    int timer;
    int itemId;
    clCSModel *model;
    bool loaded;
    float glow;
    float alpha;
    clCSAnim *anim;
    TripleHolder *triple; /* item 0x9B shows a triple holder, 0x9D a pair */
    PairHolder *pair;
    ItemShowcase(int t);
    ~ItemShowcase();
    void Draw();
    bool Update();
};

#endif /* GAME_TYPES_ITEMSHOWCASE_H */
