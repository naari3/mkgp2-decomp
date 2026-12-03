#ifndef CLASS_UPDATE_PRIVATE_H
#define CLASS_UPDATE_PRIVATE_H
#include "game/types/size_t.h"
void *operator new(size_t);
void operator delete(void *);
#include "game/types/Sprite.h"
struct ClassUpdate {
    void *vptr;
    unsigned char advance, mode, fading, pad7;
    int count, selection, unknown10, state, selectedSpecial, indicatorStarted;
    float timeLeft, elapsed;
    int result;
    Sprite *indicator, *sprites[3], *extra;
    int unknown40;
    Sprite *left, *right;
    int ticks; float startX,startY;
};
struct ClassInputState { char pad[0x14]; int delta; };
#include "game/types/clInputInterface.h"
struct ClassAnims { int ids[3]; };
#endif
