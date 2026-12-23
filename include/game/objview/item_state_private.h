#ifndef OBJVIEW_ITEM_STATE_PRIVATE_H
#define OBJVIEW_ITEM_STATE_PRIVATE_H
#include "game/types/ItemObject.h"
#include "game/types/Vec.h"
typedef struct State {
    unsigned char count;
    unsigned char pad1[3];
    unsigned int timer;
    unsigned int x8, xc, x10;
    float height;
    float lift;
    float gravity;
    float wobble;  /* swing phase, MukadeItem */
    unsigned char pad24[0x34 - 0x24];
    Vec delta;
    unsigned char pad40[0x7C - 0x40];
    int counter;  /* 0x7C: cleared when the Onchi Speaker is deflected */
    unsigned char pad80[0x98 - 0x80];
    void *owner;
    void *target;
    signed char action;
} State;
#endif
