#ifndef GAME_TYPES_COINJUMPEFFECT_H
#define GAME_TYPES_COINJUMPEFFECT_H

/* Narrow target-observed layout of the coin-jump effect. */
#include "game/types/CoinJumpVec.h"
struct CoinJumpEffect;
#include "game/types/CoinJumpGroup.h"
struct CoinJumpEffect {
    char pad00[0x10]; int extra;
    char slot[0x14]; unsigned char visible; char pad29[3]; float alpha;
    char pad30[0x5C]; CoinJumpVec position;
    char pad98[8]; float rotation; char padA4[0xC]; float scale;
    signed char state; char padB5[0x14]; signed char cleanup; char padCA[2];
    CoinJumpGroup group;
};

#endif /* GAME_TYPES_COINJUMPEFFECT_H */
