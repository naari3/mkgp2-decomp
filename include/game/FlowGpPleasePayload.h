#ifndef GAME_FLOWGPPLEASEPAYLOAD_H
#define GAME_FLOWGPPLEASEPAYLOAD_H
struct GpSpriteSlot {
    struct Sprite *sprite;
    ~GpSpriteSlot() throw() { Sprite_Destroy(sprite, 1); }
};
#define KARTINFOPANEL_SPRITE GpSpriteSlot
#include "game/types/KartInfoPanel.h"

#endif
