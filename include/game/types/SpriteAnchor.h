#ifndef GAME_TYPES_SPRITEANCHOR_H
#define GAME_TYPES_SPRITEANCHOR_H

/* Which point of a 2D sprite lies on its position (ResourceTable_GetAnchor,
 * SpriteHandle::UpdateCorners). */
enum SpriteAnchor {
    SPRITE_ANCHOR_TOP_LEFT,
    SPRITE_ANCHOR_TOP,
    SPRITE_ANCHOR_TOP_RIGHT,
    SPRITE_ANCHOR_LEFT,
    SPRITE_ANCHOR_CENTER,
    SPRITE_ANCHOR_RIGHT,
    SPRITE_ANCHOR_BOTTOM_LEFT,
    SPRITE_ANCHOR_BOTTOM,
    SPRITE_ANCHOR_BOTTOM_RIGHT,
    SPRITE_ANCHOR_PIVOT /* turns about its centre; ResCtrl::centered says whether the position is that centre */
};

#endif /* GAME_TYPES_SPRITEANCHOR_H */
