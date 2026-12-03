#ifndef GAME_TYPES_ITEMSHOWCASE_H
#define GAME_TYPES_ITEMSHOWCASE_H

#include "game/types/ShowAnim.h"
struct clCSModel;
#include "game/types/ShowShellA.h"
#include "game/types/ShowShellB.h"

struct ItemShowcase {
    int timer;
    int itemId;
    clCSModel *model;
    bool loaded;
    float glow;
    float alpha;
    ShowAnim *anim;
    ShowShellA *shellA;
    ShowShellB *shellB;
    ItemShowcase(int t);
    ~ItemShowcase();
    void Draw();
    int Update();
};

#endif /* GAME_TYPES_ITEMSHOWCASE_H */
