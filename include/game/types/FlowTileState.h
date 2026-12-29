#ifndef GAME_TYPES_FLOWTILESTATE_H
#define GAME_TYPES_FLOWTILESTATE_H

#include "game/sprite/Sprite.h"

/* The selectable tiles of the cup and round screens
 * (clFlowCup::SetTileState, clFlowRound::SetTileState): each state starts
 * an animation of the tile's sprite. */
enum FlowTileState {
    TILE_NONE = 0,       /* no sprite */
    TILE_APPEAR = 1,     /* slides in */
    TILE_UNSELECTED = 2, /* the cursor left it */
    TILE_DISMISS = 3,    /* another tile was chosen: goes away */
    TILE_SELECTED = 4,   /* under the cursor */
    TILE_CHOSEN = 5,
    TILE_LEAVE = 6       /* the chosen tile leaves with the screen */
};

/* Draws a tile's sprite if it has one. */
static inline void DrawTile(Sprite *sprite) {
    if (sprite != 0) {
        sprite->Draw();
    }
}

#endif /* GAME_TYPES_FLOWTILESTATE_H */
