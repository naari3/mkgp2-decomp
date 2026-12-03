#ifndef GAME_TYPES_CAROBJECT_H
#define GAME_TYPES_CAROBJECT_H

/* A race kart: CarObject_Init (0x8004E618, auto_ONKARTHIT_block.c) is its
 * constructor. Only the members some user reads are named. */
struct CarObject {
    char data[0x104];
    void *itemSelect;  /* the kart's ItemSelect (VS mode links them after creation) */
    char data108[0x10];
    CarObject(int disp, int chara, float x, float z, float yaw, int cc, int a,
              unsigned char isPlayer, int pathId, int camArg, unsigned char flag);
};

#endif /* GAME_TYPES_CAROBJECT_H */
