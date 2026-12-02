#ifndef OBJVIEW_ITEM_STATE_PRIVATE_H
#define OBJVIEW_ITEM_STATE_PRIVATE_H
#include "game/types/Vec3.h"
typedef struct Item {
    unsigned char pad0[8];
    int id;
    unsigned char padc[4];
    int variant;
    unsigned char sprite[0x14];
    unsigned char visible;
    unsigned char pad29[3];
    float scale;
    unsigned char pad30[0x3C - 0x30];
    unsigned char x3c;
    unsigned char pad3d[0x48 - 0x3D];
    float transform[3][4];
    unsigned char pad78[0x8C - 0x78];
    unsigned char flags8c;
    char tracking;
    char hit;
    unsigned char pad8f;
    Vec3 impulse;
    struct Item *anchor;
    Vec3 pos;
    Vec3 rotation;
    Vec3 velocity;
    float param;
    signed char phase, subphase, step, reason;
} Item;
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
    Vec3 delta;
    unsigned char pad40[0x7C - 0x40];
    int counter;  /* 0x7C: cleared when the Onchi Speaker is deflected */
    unsigned char pad80[0x98 - 0x80];
    void *owner;
    void *target;
    signed char action;
} State;
#endif
