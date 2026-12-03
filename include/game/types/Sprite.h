#ifndef GAME_TYPES_SPRITE_H
#define GAME_TYPES_SPRITE_H

/* The 0x30-byte animated 2D sprite. Constructors: Sprite_InitWithAnim
 * (anim, loop, params), SpriteAnim_Create (anim, loop, x, y) and
 * Sprite_CreateWithParams (anim, loop, x, y, scaleX, scaleY, rot, alpha);
 * the destructor is Sprite_Destroy. Same layout as SpriteAnim in the C
 * sprite code (c[0..5] = x, y, scaleX, scaleY, rot, alpha). */
struct Sprite {
    /* 0x00 */ int field0;
    /* 0x04 */ int layer;
    /* 0x08 */ float time;
    /* 0x0C */ float x;
    /* 0x10 */ float y;
    /* 0x14 */ float scaleX;
    /* 0x18 */ float scaleY;
    /* 0x1C */ float rot;
    /* 0x20 */ float alpha;
    /* 0x24 */ const char *name;
    /* 0x28 */ void *data;
    /* 0x2C */ int pad2C;
#ifdef __cplusplus
    Sprite(int anim, unsigned char loop, short *params); /* params: -1 terminated, or none */
    Sprite(int anim, int loop, float x, float y);
    Sprite(int anim, int loop, float x, float y, float scaleX, float scaleY, float rot, float alpha);
    ~Sprite();
    void SetPos(float px, float py) { x = px; y = py; }
    void SetScale(float s) { scaleX = s; scaleY = s; }
    void SetScale(float sx, float sy) { scaleX = sx; scaleY = sy; }
    void SetLayer(int l) { layer = l; }
    void SetAlpha(float a) { alpha = a; }
    void SetScaleY(float sy) { scaleY = sy; }
    void SetAnimParam(int key, short value);
#endif
};
#ifndef __cplusplus
typedef struct Sprite Sprite;
#endif

#endif /* GAME_TYPES_SPRITE_H */
