#ifndef GAME_FLOWGPPLEASEPAYLOAD_H
#define GAME_FLOWGPPLEASEPAYLOAD_H
struct GpSpriteSlot {
    struct Sprite *sprite;
    ~GpSpriteSlot() throw() { delete sprite; }
};
#define KARTINFOPANEL_SPRITE GpSpriteSlot
#include "game/types/KartInfoPanel.h"

#endif
