#ifndef RANKING_SPRITE_OWNER_PRIVATE_H
#define RANKING_SPRITE_OWNER_PRIVATE_H
#include "game/FlowScene.h"
#include "dolphin/mtx.h"

struct RankingSprite {
    int field0, layer, field8;
    float x, y, sx, sy;
    char pad1C[4];
    float alpha;
    char pad24[0xC];
    RankingSprite(int, int, int);
    RankingSprite(int, int, float, float, float, float, float, float);
    ~RankingSprite();
    void SetPos(float px, float py) { x = px; y = py; }
};
struct RankingDriver {
    char data[0x384];
    RankingDriver(int, int, Mtx, int, int, int);
    ~RankingDriver();
};
extern "C" {
void Sprite_Destroy(RankingSprite *, int);
void KartDriver_Dtor(RankingDriver *, int);
}
struct RankingSpriteSlot {
    RankingSprite *p;
    RankingSpriteSlot() {}
    RankingSpriteSlot(RankingSprite *q) : p(q) {}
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
/* One animated value of a menu node. */
struct RankingTween {
    unsigned char active;
    char pad1[3];
    float from, to, speed, time, value;
    RankingTween() : speed(0.0f), time(0.0f) {}
};

#endif
