#ifndef RANKING_SPRITE_OWNER_PRIVATE_H
#define RANKING_SPRITE_OWNER_PRIVATE_H
#include "game/FlowScene.h"
#include "dolphin/mtx.h"

#include "game/types/Sprite.h"
struct RankingDriver {
    char data[0x384];
    RankingDriver(int, int, Mtx, int, int, int);
    ~RankingDriver();
};
extern "C" {
void Sprite_Destroy(Sprite *, int);
void KartDriver_Dtor(RankingDriver *, int);
}
struct RankingSpriteSlot {
    Sprite *p;
    RankingSpriteSlot() {}
    RankingSpriteSlot(Sprite *q) : p(q) {}
    ~RankingSpriteSlot() throw() { Sprite_Destroy(p, 1); }
};
struct RankingDriverSlot {
    RankingDriver *p;
    RankingDriverSlot() {}
    RankingDriverSlot(RankingDriver *q) : p(q) {}
    ~RankingDriverSlot() throw() { KartDriver_Dtor(p, 1); }
};
struct RankingPlacement {
    float x, y, z, start, field10, field14, rx, ry;
};
#include "game/types/FadeTrack.h"

#endif
