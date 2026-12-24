#ifndef CUP_TILE_STATE_PRIVATE_H
#define CUP_TILE_STATE_PRIVATE_H

#include "game/sprite/Sprite.h"

#include "game/types/Sprite.h"

extern "C" {
#include "game/clGame.h"
}

struct CupTileInfo { short id, sub; float x, y; };

struct RoundTileSlot {
    int state, variant, timer, frame;
    Sprite *sprite;
};
struct RoundTileOwner { char opaque[0x2C]; RoundTileSlot slots[5]; };
struct RoundTileParams { short id, alternate; };
struct RoundTileTable {
    CupTileInfo positions[4];
    RoundTileParams params[9][4];
    int animations[7][3];
    char gap114[8];
    short cups[2];
};
extern "C" RoundTileTable g_roundTilePos;
#endif
