#ifndef GAME_TYPES_SPRITESLOT_H
#define GAME_TYPES_SPRITESLOT_H

/* An item or effect model with its animation state, colour, UV offset
 * and bound matrix (SpriteSlot.cpp). VfxSlot has the same first 0x64
 * bytes. */
struct clNormal3D;
typedef struct SpriteSlot SpriteSlot;

/* SpriteSlot::state, set by SpriteSlot_TickAnim when the frame reaches the
 * end of the animation row: a row whose `loop` is 0 goes to WRAP and starts
 * over on the next tick, any other row stops at its end (DONE). */
enum SpriteAnimState {
    SPRITE_ANIM_PLAYING = 0,
    SPRITE_ANIM_DONE = 1,
    SPRITE_ANIM_WRAP = 2
};
struct SpriteSlot {
    /* 0x000 */ unsigned char flags;
    /* 0x001 */ unsigned char mode;  /* 0 = SpriteSlot_InitLoop, 1 = SpriteSlot_InitNonLoop */
    /* 0x002 */ unsigned char pad_002[0x2];
    /* 0x004 */ struct clNormal3D *object;  /* the model */
    /* 0x008 */ unsigned char cls;
    /* 0x009 */ signed char anim;
    /* 0x00A */ signed char state;  /* SpriteAnimState */
    /* 0x00B */ unsigned char pad_00B[0x1];
    /* 0x00C */ float frame;
    /* 0x010 */ float speed;  /* also: scale */
    /* 0x014 */ signed char animated;  /* also: visible */
    /* 0x015 */ unsigned char pad_015[0x3];
    /* 0x018 */ float alpha;
    /* 0x01C */ float r;
    /* 0x020 */ float g;
    /* 0x024 */ float b;
    /* 0x028 */ signed char castShadow;  /* item objects: draw the ground shadow */
    /* 0x029 */ unsigned char pad_029[0x3];
    /* 0x02C */ float translate_dx;  /* also: u */
    /* 0x030 */ float translate_dy;  /* also: v */
    /* 0x034 */ float matrix[3][4];  /* bound by SpriteSlot_SetMatrixSourceEnabled */
};

#endif /* GAME_TYPES_SPRITESLOT_H */
