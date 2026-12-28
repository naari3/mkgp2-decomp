#ifndef GAME_TYPES_SHELLPILECONFIG_H
#define GAME_TYPES_SHELLPILECONFIG_H

#include "game/types/Vec.h"

/* One piece of a shell pile: its joint and its rest pose in the item. */
typedef struct ShellPilePieceDef ShellPilePieceDef;
struct ShellPilePieceDef {
    /* 0x000 */ char joint[0x40];
    /* 0x040 */ Vec offset;
    /* 0x04C */ float rotX;  /* degrees */
    /* 0x050 */ unsigned char pad_050[0x8];
};

/* How a shell-type item breaks into pieces (Item_ShellPile_Spawn,
 * Item_ShellPilePiece_Tick); one per item kind in ShellPile.cpp (sPile37...). */
typedef struct ShellPileConfig ShellPileConfig;
struct ShellPileConfig {
    /* 0x000 */ unsigned char modelIndex;  /* g_itemDescriptorTable row of the whole item */
    /* 0x001 */ char rootJoint[0x40];   /* matrix the pieces start from, if fromJoint */
    /* 0x041 */ char mainJoint[0x40];
    /* 0x081 */ signed char count;
    /* 0x082 */ signed char fromJoint;
    /* 0x083 */ unsigned char pad_083[0x1];
    /* 0x084 */ ShellPilePieceDef *pieces;
    /* 0x088 */ float scale;
};

#endif /* GAME_TYPES_SHELLPILECONFIG_H */
